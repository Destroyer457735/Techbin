#include "techbinHelpers.h"

void StreamCopyRange(iostream& stream, streamoff source, streamoff destination, streamoff length, size_t bufferSize)
{
    cout << "Buffer Size: " << bufferSize << "\n";
    vector<uint8_t> buffer(bufferSize);
    //vector<uint8_t> unevenBuffer;

    stream.clear();
    if(source<destination) // is destination to right
    {
        streamoff readAdd = source+length;
        streamoff writeAdd = destination+length;
        for(int i = 0; i < length/bufferSize; i++)
        {
            readAdd -= bufferSize;
            writeAdd -= bufferSize;
            stream.seekg(readAdd,ios::beg);
            cout << "Reading: " << stream.tellg() << "\n";
            stream.read(reinterpret_cast<char*>(buffer.data()),bufferSize);
            stream.seekp(writeAdd,ios::beg);
            cout << "Writing: " << writeAdd << "\n";
            stream.write(reinterpret_cast<char*>(buffer.data()),bufferSize);
        }
        uint64_t remainder = length % bufferSize;
        if(remainder>0)
        {
            readAdd -= remainder;
            writeAdd -= remainder;
            vector<uint8_t> remainderBuffer(remainder);
            stream.seekg(readAdd);
            cout << "Reading: " << stream.tellg() << "\n";
            stream.read(reinterpret_cast<char*>(remainderBuffer.data()),remainder);
            stream.seekp(writeAdd,ios::beg);
            cout << "Writing: " << writeAdd << "\n";
            stream.write(reinterpret_cast<char*>(remainderBuffer.data()),remainder);
        }
    } else // otherwise it's to the left 
    {
        streamoff readAdd = source;
        streamoff writeAdd = destination;
        for(int i = 0; i < length/bufferSize; i++)
        {
            stream.seekg(readAdd,ios::beg);
            cout << "Reading: " << stream.tellg() << "\n";
            stream.read(reinterpret_cast<char*>(buffer.data()),bufferSize);
            stream.seekp(writeAdd,ios::beg);
            cout << "Writing: " << stream.tellp() << "\n";
            stream.write(reinterpret_cast<char*>(buffer.data()),bufferSize);
            readAdd += bufferSize;
            writeAdd += bufferSize;
        }
        uint64_t remainder = length % bufferSize;
        if(remainder>0)
        {
            vector<uint8_t> remainderBuffer(remainder);
            stream.seekg(readAdd);
            cout << "Reading: " << stream.tellg() << "\n";
            stream.read(reinterpret_cast<char*>(remainderBuffer.data()),remainder);
            stream.seekp(writeAdd,ios::beg);
            cout << "Writing: " << writeAdd << "\n";
            stream.write(reinterpret_cast<char*>(remainderBuffer.data()),remainder);
            readAdd += remainder;
            writeAdd += remainder;
        }
    }
}