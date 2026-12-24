#include "techbin.h"

int TechBinDatabase::GetPartitionIndex(vector<uint8_t> header)
{
    auto partit = find_if(partitions.begin(),partitions.end(),
    [header](const PartitionDefinition partfind)
    {
        return partfind.header == header;
    });
    int partindex;
    if (partit != partitions.end())
        partindex = distance(partitions.begin(), partit);
    else 
        throw runtime_error("Couldn't find partition with header.");
    //
    return partindex;
}
uint64_t TechBinDatabase::GetEstimatedSize(bool useRemovedPartitions)
{
    uint64_t estimatedFileSize = mainHeaderSize + 4;
    for(int i = 0; i < partitions.size(); i++)
    {
        if(!any_of(queuedPartitionRemoval.begin(),queuedPartitionRemoval.end(),[this,i](QueuedPartitionRemoval a){
            return partitions[i].header == a.header;
        }) || useRemovedPartitions)
        {
            estimatedFileSize += partitions[i].header.size() + partitions[i].size + partitionDefinitionSize + 4;
        }
    }
    for(int i = 0; i < queuedPartitions.size(); i++)
    {
        estimatedFileSize += queuedPartitions[i].allocSize + queuedPartitions[i].header.size() + partitionDefinitionSize + 4;
    }
    return estimatedFileSize;
}
uint64_t TechBinDatabase::GetEstimatedSize_InitializedOnly()
{
    uint64_t estimatedFileSize = mainHeaderSize + 4;
    for(int i = 0; i < partitions.size(); i++)
    {
        estimatedFileSize += partitions[i].header.size() + partitions[i].size + partitionDefinitionSize + 4;
    }
    return estimatedFileSize;
}
uint64_t TechBinDatabase::GetFullHeaderSize()
{
    uint64_t size = mainHeaderSize + 4;
    for(int i = 0; i < partitions.size(); i++)
    {
        if(!any_of(queuedPartitionRemoval.begin(),queuedPartitionRemoval.end(),[this,i](QueuedPartitionRemoval a){
            return partitions[i].header == a.header;
        }))
        {
            size += partitions[i].header.size() + partitionDefinitionSize + 4;
        }
    }
    for(int i = 0; i < queuedPartitions.size(); i++)
    {
        size += queuedPartitions[i].header.size() + partitionDefinitionSize + 4;
    }
    return size;
}
uint64_t TechBinDatabase::GetHeaderSize_InitializedOnly()
{
    uint64_t size = mainHeaderSize + 4;
    for(int i = 0; i < partitions.size(); i++)
    {
        size += partitions[i].header.size() + partitionDefinitionSize + 4;
    }
    return size;
}
void TechBinDatabase::UpdateHeaderData()
{
    dataStream->seekp(dataStream->beg);
    dataStream->write(reinterpret_cast<char *>(&header),header.size());
    dataStream->write(reinterpret_cast<const char *>(&fileID),sizeof(fileID));

    array<uint8_t, 8> libVersionData = thisVer.GetBytes();
    dataStream->write(reinterpret_cast<char *>(&libVersionData),sizeof(thisVer));

    array<uint8_t, 8> customVersionData = customVersion.GetBytes();
    dataStream->write(reinterpret_cast<char *>(&customVersionData),sizeof(customVersion));
    dataStream->flush();
}
void TechBinDatabase::UpdateRVAsInternal()
{
    uint64_t rva = GetFullHeaderSize();
    for(int i = 0; i < partitions.size(); i++)
    {
        partitions[i].rva = rva;
        rva += partitions[i].size;
    }
}
void TechBinDatabase::UpdatePartitionData()
{
    uint64_t estimatedFileSize = GetEstimatedSize(false);
    uint64_t estimatedFileSizeWithRemoved = GetEstimatedSize();
    dataStream->seekg(0, std::ios::end);
    cout << dataStream->tellg() << "\n";
    dataStream->seekp(0, std::ios::end);
    uint64_t size = dataStream->tellg();
    char filler;
    if(estimatedFileSize > size)
    {
        for(int i = 0; i<estimatedFileSize-size; i++)
        {
            dataStream->write(reinterpret_cast<char *>(&filler),1);
        }
    }
    uint64_t rva = GetFullHeaderSize();
    if(partitions.size()!=0 && (queuedPartitions.size()>0 || queuedPartitionRemoval.size()>0))
    {
        streamoff acopy = GetHeaderSize_InitializedOnly();
        streamoff apaste = rva;
        streamoff datasize = GetEstimatedSize_InitializedOnly() - acopy;
        StreamCopyRange(*dataStream,acopy,apaste,datasize,0x1000);
    }
    for(int i = 0; i < queuedPartitions.size(); i++)
    {
        PartitionDefinition definition(queuedPartitions[i].header,rva,queuedPartitions[i].allocSize);
        rva += queuedPartitions[i].allocSize;
        vector<uint8_t> header = queuedPartitions[i].header;
        partitions.push_back(definition);
    }
    for(int i = 0; i < queuedPartitionRemoval.size(); i++)
    {
        int pi = GetPartitionIndex(queuedPartitionRemoval[i].header);
        uint64_t cpyadd = partitions[pi].rva + partitions[pi].size;
        uint64_t destadd = partitions[pi].rva;
        uint64_t size = estimatedFileSizeWithRemoved-(partitions[pi].rva+partitions[pi].size);
        StreamCopyRange(*dataStream,cpyadd,destadd,size,8192);
        partitions.erase(partitions.begin()+pi);
    }
    queuedPartitions.clear();
    queuedPartitionRemoval.clear();
    UpdateRVAsInternal();
    dataStream->seekp(mainHeaderSize,std::ios::beg);
    cout << dataStream->good() << "\n";
    writeUintTStream(*dataStream,partitions.size(),false);
    for(int i = 0; i < partitions.size(); i++)
    {
        writeSmartBytesToStream(partitions[i].header,*dataStream,0,partitions[i].header.size());
        writeUlongTStream(*dataStream,partitions[i].rva,false);
        writeUlongTStream(*dataStream,partitions[i].size,false);
    }
    // for(int i = 0; i < queuedPartitions.size(); i++)
    // {
    //     rva += partitionDefinitionSize + (i>0 ? partitions[i-1].header.size() + partitions[i-1].size : 0);
    //     PartitionDefinition definition(queuedPartitions[i].header,0x00,queuedPartitions[i].allocSize);
    // }
    // for(int i = 0; i < partitions.size(); i++)
    // {
        
    // }
    // array<uint8_t, sizeof(uint32_t)> partitionAmountData;
    // bytesFuint(partitions.size(),partitionAmountData.data(),false);
    // dataStream->write(reinterpret_cast<char *>(&partitionAmountData),sizeof(partitionAmountData));
    dataStream->flush();
}
void TechBinDatabase::AddPartition(vector<uint8_t> header, uint64_t initialSize)
{
    if(initialSize <= 0)
    {
        throw invalid_argument("Block of size 0 or lower is not allowed");
    }
    QueuedPartition qp(header,initialSize);
    queuedPartitions.push_back(qp);
}
void TechBinDatabase::RemovePartition(vector<uint8_t> header)
{
    QueuedPartitionRemoval qpr(header);
    queuedPartitionRemoval.push_back(qpr);
}
void TechBinDatabase::WriteToPartition(vector<uint8_t> header, uint8_t *data, uint64_t size)
{
    auto partit = find_if(partitions.begin(),partitions.end(),
    [header](const PartitionDefinition partfind)
    {
        return partfind.header == header;
    });
    int partindex;
    if (partit != partitions.end())
        partindex = distance(partitions.begin(), partit);
    else
        throw runtime_error("Couldn't find partition with header.");
    //

    uint64_t rva = partitions[partindex].rva;
    uint64_t relative = partitions[partindex].padd;
    dataStream->seekp(rva+relative);
    // cout << "Writing: " << dataStream->tellp() << "\n";
    dataStream->write(reinterpret_cast<char*>(data),size);
    partitions[partindex].padd += size;
}
void TechBinDatabase::ReadFromPartition(vector<uint8_t> header, uint8_t *data, uint32_t size)
{
    auto partit = find_if(partitions.begin(),partitions.end(),
    [header](const PartitionDefinition partfind)
    {
        return partfind.header == header;
    });
    int partindex;
    if (partit != partitions.end())
        partindex = distance(partitions.begin(), partit);
    else 
        throw runtime_error("Couldn't find partition with header.");
    //

    uint64_t rva = partitions[partindex].rva;
    uint64_t relative = partitions[partindex].gadd;
    dataStream->seekg(rva+relative);
    // cout << "Reading: " << dataStream->tellg() << "\n";
    dataStream->read(reinterpret_cast<char*>(data),size);
    partitions[partindex].gadd += size;
}
void TechBinDatabase::Flush()
{
    dataStream->flush();
}
void TechBinDatabase::PartitionSeekG(vector<uint8_t> header, long address, ios_base::seekdir dir)
{
    int partindex = GetPartitionIndex(header);
    uint64_t dirOffset = 0;
    switch(dir)
    {
        case ios::beg :
            dirOffset = 0;
            break;
        case ios::end :
            dirOffset = partitions[partindex].size-1;
            break;
        case ios::cur :
            dirOffset = partitions[partindex].gadd;
    }
    partitions[partindex].gadd = address+dirOffset;
}
void TechBinDatabase::PartitionSeekP(vector<uint8_t> header, long address, ios_base::seekdir dir)
{
    int partindex = GetPartitionIndex(header);
    uint64_t dirOffset = 0;
    switch(dir)
    {
        case ios::beg :
            dirOffset = 0;
            break;
        case ios::end :
            dirOffset = partitions[partindex].size-1;
            break;
        case ios::cur :
            dirOffset = partitions[partindex].gadd;
    }
    partitions[partindex].padd = address+dirOffset;
}
void TechBinDatabase::ResizePartition(vector<uint8_t> header, uint64_t size)
{
    auto partit = find_if(partitions.begin(),partitions.end(),
    [header](const PartitionDefinition partfind)
    {
        return partfind.header == header;
    });
    int partindex;
    if (partit != partitions.end())
        partindex = distance(partitions.begin(), partit);
    else 
        throw runtime_error("Couldn't find partition with header.");
    //
    uint64_t partsize = partitions[partindex].size;
    uint64_t partrva = partitions[partindex].rva;
    const size_t bufferSize = 4096;

    partitions[partindex].size = size;
    uint64_t estimatedFileSize = GetEstimatedSize();
    dataStream->seekg(0, std::ios::end);
    dataStream->seekp(0, std::ios::end);
    uint64_t originalSize = dataStream->tellg();
    char filler;
    if(estimatedFileSize > originalSize)
    {
        for(int i = 0; i<estimatedFileSize-originalSize; i++)
        {
            dataStream->write(reinterpret_cast<char *>(&filler),1);
        }
    }

    partitions[partindex].size = size;
    StreamCopyRange(*dataStream,partrva+partsize,(partrva+partsize)+(size-partsize),estimatedFileSize-((partrva+partsize)+(size-partsize)),0x1000);
    UpdatePartitionData();
}
uint64_t TechBinDatabase::GetPartitionSize(vector<uint8_t> header)
{
    return partitions[GetPartitionIndex(header)].size;
}
void TechBinDatabase::ClearErrorState()
{
    dataStream->clear();
}
int TechBinDatabase::AttemptHookToStream(DatabaseStorageMode storageMode, iostream &stream, array<uint8_t,32> header, Version version)
{
    dataStream = &stream;
    array<uint8_t,16> libMagicNumber;
    dataStream->seekg(0x20);
    dataStream->read(reinterpret_cast<char*>(libMagicNumber.data()),libMagicNumber.size());
    if(libMagicNumber != fileID)
        throw runtime_error("The stream data is invalid. (Library Magic Number at 0x20 doesn't match.)");
    //
    array<uint8_t,32> customHeader;
    dataStream->seekg(0x0);
    dataStream->read(reinterpret_cast<char*>(customHeader.data()),customHeader.size());
    if(customHeader != header)
        throw runtime_error("The specified header doesn't match the stream data header at 0x0.");
    //
    dataStream->seekg(0x30);
    Version readLibVer(0,0,0,0);
    Version customVer(0,0,0,0);
    readLibVer.GetFromStream(stream);
    customVer.GetFromStream(stream);
    if(!CompareVersions(customVer,version))
        throw runtime_error("The specified custom version doesn't match the stream data version.");
    //
    auto Version_1_0_0_0_Interpreter = [this]()
    {
        uint64_t partCount = uintFStream(*dataStream,0,false);
        PartitionDefinition part;
        vector<uint8_t> headerData;
        for(int i = 0; i<partCount; i++)
        {
            headerData = smartBytesFStream(*dataStream);
            part.header = headerData;
            part.rva = ulongFStream(*dataStream,0,false);
            part.size = ulongFStream(*dataStream,0,false);
            partitions.push_back(part);
        }
    };
    if(CompareVersions(readLibVer,libVer_1_0_0_0))
        Version_1_0_0_0_Interpreter();
    return 0;
}
void TechBinDatabase::DebugListPartitionData()
{
    array<uint8_t,sizeof(int)> partitionCountData;
    bytesFint(partitions.size(),partitionCountData.data(),false);
    char seperator = ' ';
    int _Label_Width = 25;
    int _Literal_Width = 20;
    int _Raw_Width = 20;
    cout << "====================DATABASE_STATIC_PARTITION_DATA====================" << "\n";
    cout << left << setw(_Label_Width) << setfill(seperator) << "_Label_" << left << setw(_Literal_Width) << setfill(seperator) << "_Literal_" << left << setw(_Raw_Width) << setfill(seperator) << "_Raw_";
    cout << "\n";
    cout << left << setw(_Label_Width) << setfill(seperator) << "Partition Count:";
    cout << left << setw(_Literal_Width) << setfill(seperator) << "0x" + to_string(partitions.size());
    cout << left << setw(_Raw_Width) << setfill(seperator) << "0x" + toolBytesToString16(partitionCountData.data(),partitionCountData.size());
    cout << "\n";
    
    auto largestPartHeader = max_element(partitions.begin(),partitions.end(),
    [](const PartitionDefinition &a,const PartitionDefinition &b){
        return a.header.size() < b.header.size();
    });
    int largestHeader = (largestPartHeader->header.size()*2)+4;

    cout << "===================DATABASE_DYNAMIC_PARTITION_DATA ===================" << "\n";
    cout << left << setw(largestHeader) << setfill(seperator) << "_Header_" << left << setw(20) << setfill(seperator) << "_RVA_" << left << setw(20) << setfill(seperator) << "_Size_";
    cout << "\n";
    array<uint8_t,sizeof(uint64_t)> size;
    array<uint8_t,sizeof(uint64_t)> rva;
    for(int i = 0; i < partitions.size(); i++)
    {
        bytesFulong(partitions[i].size,size.data(),false);
        bytesFulong(partitions[i].rva,rva.data(),false);
        cout << left << setw(largestHeader) << setfill(seperator) << ("0x" + toolBytesToString16(partitions[i].header.data(),partitions[i].header.size()));
        cout << left << setw(20) << setfill(seperator) << ("0x" + toolBytesToString16(rva.data(),rva.size()));
        cout << left << setw(20) << setfill(seperator) << ("0x" + toolBytesToString16(size.data(),size.size()));
        cout << "\n";
    }
}
