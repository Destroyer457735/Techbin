#pragma once
#include "techbinConverters.h"

enum DatabaseStorageMode
{
    Memory,Disk
};
enum DatabaseOpenMode
{
    Create,Open
};
class PartitionDefinition
{
    public:
        vector<uint8_t> header;
        uint64_t rva;
        uint64_t size;
        /// @brief read address relative to this partition.
        long gadd = 0;
        /// @brief write address relative to this partition.
        long padd = 0;
        ios_base::seekdir dir = ios::beg;
        PartitionDefinition(vector<uint8_t> header = vector<uint8_t>(8), uint64_t rva = 0, uint64_t size = 1) :
            header(header), rva(rva), size(size){};
};
class QueuedPartition
{
    public:
        vector<uint8_t> header;
        uint64_t allocSize;
        QueuedPartition(vector<uint8_t> header, uint64_t allocatedSize) :
            header(header), allocSize(allocatedSize){};
};
class QueuedPartitionRemoval
{
    public:
        vector<uint8_t> header;
        QueuedPartitionRemoval(vector<uint8_t> header) :
            header(header){};
};
struct Version
{
    uint16_t major,minor,patch,build;
    Version(uint16_t major = 1,uint16_t minor = 0,uint16_t patch = 0,uint16_t build = 0) : 
        major(major), minor(minor), patch(patch), build(build){};
    array<uint8_t,8> GetBytes() const
    {
        array<uint8_t,8> ret;
        bytesFushort(major,ret.data(),false);
        bytesFushort(minor,ret.data()+2,false);
        bytesFushort(patch,ret.data()+4,false);
        bytesFushort(build,ret.data()+6,false);
        return ret;
    }
    void GetFromStream(iostream &stream)
    {
        major = ushortFStream(stream,0,false);
        minor = ushortFStream(stream,0,false);
        patch = ushortFStream(stream,0,false);
        build = ushortFStream(stream,0,false);
    }
};
inline bool CompareVersions(Version ver1,Version ver2)
{
    return (ver1.build==ver2.build)&&
        (ver1.patch==ver2.patch)&&
        (ver1.minor==ver2.minor)&&
        (ver1.major==ver2.major);
}