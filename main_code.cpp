#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <filesystem>
#include "wav.h"   // Encabezado proporcionado en la práctica (write_wav)
using namespace std;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int main()
{
    // ---------- Variables que puedes modificar ----------
    constexpr int seconds = 2;          // Duración del audio
    constexpr int sampleRate = 44100;   // Frecuencia de muestreo
    double cyclesPerSecond = 261.63;    // Frecuencia a elegir (Do central, C4)
    double linearAmplitude = 0.5;       // Amplitud lineal (0.5 = -6 dBFS)

    // ---------- Variables que NO debes modificar ----------
    const double twoPI = 2 * M_PI;
    const int maxAmplitude = 32767;                       // 16 bits
    double amplitude = linearAmplitude * maxAmplitude;    // Amplitud normalizada
    constexpr int bufferSize = sampleRate * seconds;      // Tamaño del buffer
    static double buffer[bufferSize];                     // static: evita desbordar la pila
    double angleDelta = cyclesPerSecond * twoPI / sampleRate; // Frecuencia en radianes
    double currentAngle = 0;

    // Los audios se guardan en la carpeta "audios" junto al programa.
    // Se crea sola, así no hay que ajustar rutas de macOS / Windows / OneDrive.
    // (Si prefieres el Escritorio, cambia path por tu ruta, terminada en "/")
    string path = "audios/";
    filesystem::create_directories(path);

    // ---------- 1. Sinusoidal ----------
    currentAngle = 0;
    for (int sample = 0; sample < bufferSize; sample++) {
        currentAngle += angleDelta;
        buffer[sample] = (double)(sin(currentAngle) * amplitude);
    }
    write_wav(path + "sine.wav", bufferSize, buffer, sampleRate);

    // ---------- 2. Sierra ----------
    currentAngle = 0;
    for (int sample = 0; sample < bufferSize; sample++) {
        currentAngle += angleDelta;
        if (currentAngle > twoPI) {
            currentAngle = angleDelta;
        }
        buffer[sample] = (double)amplitude * (currentAngle / twoPI * 2.0 - 1.0);
    }
    write_wav(path + "saw.wav", bufferSize, buffer, sampleRate);

    // ---------- 3. Cuadrada ----------
    currentAngle = 0;
    for (int sample = 0; sample < bufferSize; sample++) {
        currentAngle += angleDelta;
        if (currentAngle > twoPI) {
            currentAngle = angleDelta;
        }
        if (currentAngle > twoPI * 0.5) {
            buffer[sample] = (double)amplitude * 1;
        } else {
            buffer[sample] = (double)amplitude * -1;
        }
    }
    write_wav(path + "square.wav", bufferSize, buffer, sampleRate);

    // ---------- 4. Triangular ----------
    currentAngle = 0;
    for (int sample = 0; sample < bufferSize; sample++) {
        currentAngle += angleDelta;
        if (currentAngle > twoPI) {
            currentAngle = angleDelta;
        }
        if (currentAngle > twoPI * 0.5) {
            buffer[sample] = (double)amplitude * ((1.0 - (2 * currentAngle / twoPI)) * 2 + 1);
        } else {
            buffer[sample] = (double)amplitude * ((1.0 + (2 * currentAngle / twoPI)) * 2 - 3);
        }
    }
    write_wav(path + "triangle.wav", bufferSize, buffer, sampleRate);

    // ---------- 5. Síntesis aditiva ----------
    // Se suman las 4 formas de onda. Cada una se escala por 1/4 para que
    // la suma nunca pase de 0 dBFS (evita distorsión / clipping).
    const double mix = 1.0 / 4.0;
    double mixAmplitude = amplitude * mix;

    // Limpiar el buffer antes de sumar
    for (int sample = 0; sample < bufferSize; sample++) {
        buffer[sample] = 0;
    }

    // Sinusoidal
    currentAngle = 0;
    for (int sample = 0; sample < bufferSize; sample++) {
        currentAngle += angleDelta;
        buffer[sample] += (double)(sin(currentAngle) * mixAmplitude);
    }

    // Sierra
    currentAngle = 0;
    for (int sample = 0; sample < bufferSize; sample++) {
        currentAngle += angleDelta;
        if (currentAngle > twoPI) {
            currentAngle = angleDelta;
        }
        buffer[sample] += (double)mixAmplitude * (currentAngle / twoPI * 2.0 - 1.0);
    }

    // Cuadrada
    currentAngle = 0;
    for (int sample = 0; sample < bufferSize; sample++) {
        currentAngle += angleDelta;
        if (currentAngle > twoPI) {
            currentAngle = angleDelta;
        }
        if (currentAngle > twoPI * 0.5) {
            buffer[sample] += (double)mixAmplitude * 1;
        } else {
            buffer[sample] += (double)mixAmplitude * -1;
        }
    }

    // Triangular
    currentAngle = 0;
    for (int sample = 0; sample < bufferSize; sample++) {
        currentAngle += angleDelta;
        if (currentAngle > twoPI) {
            currentAngle = angleDelta;
        }
        if (currentAngle > twoPI * 0.5) {
            buffer[sample] += (double)mixAmplitude * ((1.0 - (2 * currentAngle / twoPI)) * 2 + 1);
        } else {
            buffer[sample] += (double)mixAmplitude * ((1.0 + (2 * currentAngle / twoPI)) * 2 - 3);
        }
    }
    write_wav(path + "additive.wav", bufferSize, buffer, sampleRate);

    cout << "Listo: sine.wav, saw.wav, square.wav, triangle.wav y additive.wav generados." << endl;
    return 0;
}
