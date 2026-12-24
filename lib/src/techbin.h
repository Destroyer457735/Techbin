#pragma once

#include "techbinConverters.h"
#include "techbinConstants.h"
#include "techbinHelpers.h"
class TechBinDatabase
{
    DatabaseStorageMode storageMode;
    iostream *dataStream;
    array<uint8_t, 32> header;
    Version customVersion;
    vector<PartitionDefinition> partitions;
    vector<QueuedPartition> queuedPartitions;
    vector<QueuedPartitionRemoval> queuedPartitionRemoval;
    int GetPartitionIndex(vector<uint8_t> header);
    void UpdateRVAsInternal();
    public:
        TechBinDatabase(DatabaseOpenMode openMode, DatabaseStorageMode storageMode, iostream &stream, array<uint8_t, 32> header, Version customVersion)
        {
            if(openMode == DatabaseOpenMode::Open)
            {
                AttemptHookToStream(storageMode,stream,header,customVersion);
            } else
            {
                this->storageMode = storageMode;
                this->dataStream = &stream;
                this->header = header;
                this->customVersion = customVersion; 
            }
        }
        uint64_t GetEstimatedSize(bool useRemovedPartitions = true);
        uint64_t GetEstimatedSize_InitializedOnly();
        uint64_t GetFullHeaderSize();
        uint64_t GetHeaderSize_InitializedOnly();
        void UpdateHeaderData();
        void UpdatePartitionData();
        void AddPartition(vector<uint8_t> header, uint64_t initialSize);
        void RemovePartition(vector<uint8_t> header);
        void WriteToPartition(vector<uint8_t> header, uint8_t *data, uint64_t size);
        void ReadFromPartition(vector<uint8_t> header, uint8_t *data, uint32_t size);
        void Flush();
        void PartitionSeekG(vector<uint8_t> header, long address, ios_base::seekdir dir = ios::beg);
        void PartitionSeekP(vector<uint8_t> header, long address, ios_base::seekdir dir = ios::beg);
        void ResizePartition(vector<uint8_t> header, uint64_t size);
        uint64_t GetPartitionSize(vector<uint8_t> header);
        void ClearErrorState();
        int AttemptHookToStream(DatabaseStorageMode storageMode, iostream &stream, array<uint8_t,32> header, Version version);
        void DebugListPartitionData();
};
