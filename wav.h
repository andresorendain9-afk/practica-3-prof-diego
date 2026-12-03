//
//  wav.h
//  WavMaker
//
//  Created by Flavio Everardo on 7/10/20.
//  Copyright © 2020 com.flavioeverardo.ios. All rights reserved.
//
using namespace std;
namespace littleEndianIO
{
    template <typename Word>
    std::ostream& writeWord(std::ostream& outs, Word value, unsigned size = sizeof(Word))
    {
        for (; size; --size, value >>= 8)
            outs.put(static_cast <char> (value & 0xFF));
        return outs;
    }
}
using namespace littleEndianIO;

void write_wav(const string filename, int bufferSize, double* buffer, int sampleRate) {
    ofstream f(filename, ios::binary);
    unsigned int numberChannels = 2;
    unsigned int byteRate = sampleRate * numberChannels * 2;
    unsigned int bitDepth = 16;
    unsigned int bytesPerSample = 2;
    unsigned int blockSize = bytesPerSample * numberChannels;
    
    // Write the file headers
    f << "RIFF----WAVEfmt ";     // (chunk size to be filled in later)
    writeWord(f, 16, 4);  // no extension data
    writeWord(f, 1, 2);  // PCM - integer samples
    if (numberChannels == 2)
        writeWord(f, numberChannels, 2);  // two channels (stereo file)
    else
        writeWord(f, numberChannels, 1);  // one channel (mono file)
    writeWord(f, sampleRate, 4);  // samples per second (Hz)
    writeWord(f, byteRate, 4);  // (Sample Rate * BitsPerSample * Channels) / 8
    writeWord(f, blockSize, 2);  // data block size (size of two integer samples, one for each channel, in bytes)
    writeWord(f, bitDepth, 2);  // number of bits per sample (use a multiple of 8)
    
    // Write the data chunk header
    size_t dataChunkPosition = f.tellp();
    f << "data----";  // (chunk size to be filled in later)
    
    // Write buffer to wav file. Same buffer to both channels for now
    for (int i = 0; i < bufferSize; i++) {
        writeWord(f, (int)buffer[i], 2); // Left Channel
        writeWord(f, (int)buffer[i], 2); // Right Channel
    }
    
    // (We'll need the final file size to fix the chunk sizes above)
    size_t fileLength = f.tellp();
    // Fix the data chunk header to contain the data size
    f.seekp(dataChunkPosition + 4);
    writeWord(f, fileLength - dataChunkPosition + 8);
    
    // Fix the file header to contain the proper RIFF chunk size, which is (file size - 8) bytes
    f.seekp(0 + 4);
    writeWord(f, fileLength - 8, 4);
}
