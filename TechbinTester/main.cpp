#include "techbin.h"
#include <QCoreApplication>
#include <QDebug>
#include <fstream>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    
    array<uint8_t,4> array1 = {0x0f,0x41,0x63,0x62};
    vector<uint8_t> array2 = {0x62,0xf5,0xab,0xb7};
    vector<uint8_t> array3;
    vector<uint8_t> array4;
    vector<uint8_t> array5 = {0x00,0x00,0x00,0x04,0x62,0xf5,0xab,0xb7,0x99};
    vector<uint8_t> array6;
    array<uint8_t,32> header = {0xff,0x05,0x05,0xff};
    vector<uint8_t> partitionHeader1 = {0x10,0x20,0x30,0x40,0x50,0x60,0x70,0x80};
    vector<uint8_t> partitionHeader2 = {0x80,0x70,0x60,0x50,0x40,0x30,0x20,0x10};
    vector<uint8_t> partitionHeader3 = {0xaa,0xbb,0xcc,0xdd,0xee,0xff,0x00};

    uint8_t bytesFushortVal[sizeof(uint16_t)];

    array3 = getSmartBytes(array2,0,array2.size(),UIntegral::UINT32,true);
    bytesFushort(251,bytesFushortVal,true);

    fstream fileout("data.bin", std::ios::binary | std::ios::in | std::ios::out);
    fileout.seekg(0, std::ios::beg);
    
    writeSmartBytesToStream(array2,fileout,0,array2.size(),UIntegral::UINT32,false);
    array4 = bytesFSmartBytes(array5,UIntegral::UINT32,true);
    fileout.seekg(0);
    array6 = bytesFStream(fileout,0,UIntegral::UINT32,false);

    qInfo() << array1.data();
    qInfo() << floatFBytes(array1.data(),0,true);
    qInfo() << ushortFStream(fileout,3,true);
    qInfo() << QString::fromStdString(toolBytesToString16(array1.data(),array1.size()));
    qInfo() << QString::fromStdString(toolBytesToString16(bytesFushortVal,2));
    qInfo() << QString::fromStdString(toolBytesToString16(array3.data(),array3.size()));
    qInfo() << QString::fromStdString(toolBytesToString16(array4.data(),array4.size()));
    qInfo() << QString::fromStdString(toolBytesToString16(array6.data(),array6.size()));


    fstream datasetFile;
    datasetFile.open("dataset.bin",std::ios::binary | std::ios::in | std::ios::out);
    if(!datasetFile.is_open()) cout << "Error opening dataset.bin" << "\n";
    bool openFile = true;
    if(openFile)
    {
        TechBinDatabase database(DatabaseOpenMode::Open,DatabaseStorageMode::Disk,datasetFile,header,Version(1,0,0,0));
        database.DebugListPartitionData();
    } else 
    {
        TechBinDatabase database(DatabaseOpenMode::Create,DatabaseStorageMode::Disk,datasetFile,header,Version(1,0,0,0));
        database.AddPartition(partitionHeader1,0x205021);
        database.AddPartition(partitionHeader2,0x302031);
        database.UpdateHeaderData();
        database.UpdatePartitionData();

        for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader1)/4); i++)
        {
            array<uint8_t,4> v;
            bytesFint(pow(i,1.3),v.data(),false);
            database.WriteToPartition(partitionHeader1,v.data(),v.size());
        }
        for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader2)/4); i++)
        {
            array<uint8_t,4> v;
            bytesFint(i%128 <= 64 ? pow(i,1.5) : sin(i/10)*sqrt(i),v.data(),false);
            database.WriteToPartition(partitionHeader2,v.data(),v.size());
        }

        database.PartitionSeekP(partitionHeader1,(-partitionHeader1.size())+1,ios::end);
        database.WriteToPartition(partitionHeader1,partitionHeader1.data(),partitionHeader1.size());

        database.PartitionSeekP(partitionHeader1,0,ios::beg);
        database.WriteToPartition(partitionHeader1,partitionHeader1.data(),partitionHeader1.size());

        database.PartitionSeekP(partitionHeader2,(-partitionHeader2.size())+1,ios::end);
        database.WriteToPartition(partitionHeader2,partitionHeader2.data(),partitionHeader2.size());

        database.PartitionSeekP(partitionHeader2,0,ios::beg);
        database.WriteToPartition(partitionHeader2,partitionHeader2.data(),partitionHeader2.size());
        
        database.AddPartition(partitionHeader3,0x10000);
        database.UpdatePartitionData();

        for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader3)/4); i++)
        {
            array<uint8_t,4> v;
            bytesFint(cos(i/10)*255,v.data(),false);
            database.WriteToPartition(partitionHeader3,v.data(),v.size());
        }

        database.PartitionSeekP(partitionHeader3,(-partitionHeader3.size())+1,ios::end);
        database.WriteToPartition(partitionHeader3,partitionHeader3.data(),partitionHeader3.size());

        database.PartitionSeekP(partitionHeader3,0,ios::beg);
        database.WriteToPartition(partitionHeader3,partitionHeader3.data(),partitionHeader3.size());

        database.Flush();
        database.ClearErrorState();
        database.ResizePartition(partitionHeader1,0x10A100);
        database.ResizePartition(partitionHeader3,0x100000);

        database.PartitionSeekP(partitionHeader1,(-partitionHeader1.size())+1,ios::end);
        database.WriteToPartition(partitionHeader1,partitionHeader1.data(),partitionHeader1.size());

        database.PartitionSeekP(partitionHeader3,0x0,ios::beg);

        for(int i = 0; i < database.GetPartitionSize(partitionHeader3); i++)
        {
            uint8_t val = tan(i/3)*i;
            database.WriteToPartition(partitionHeader3,&val,1);
        }
        database.PartitionSeekP(partitionHeader3,(-partitionHeader3.size())+1,ios::end);
        database.WriteToPartition(partitionHeader3,partitionHeader3.data(),partitionHeader3.size());

        database.PartitionSeekP(partitionHeader3,0,ios::beg);
        database.WriteToPartition(partitionHeader3,partitionHeader3.data(),partitionHeader3.size());
        database.Flush();
        //0x53, 0x54, 0x52, 0x45, 0x53, 0x53, 0x5F, 0x54, 0x45, 0x53, 0x54, 0x5F, 0x42, 0x4C, 0x4F, 0x43, 
        //0x4B, 0x5F
        database.RemovePartition(partitionHeader2);
        database.UpdatePartitionData();
        constexpr std::array<uint8_t, 1> partHeaderID = {
            0x53
        };
        array<uint8_t,4> partIndex;
        vector<uint8_t> fullPartHeader(partHeaderID.size()+4);
        memcpy(fullPartHeader.data(),partHeaderID.data(),fullPartHeader.size());
        for(int i = 0; i<0x4000; i++)
        {
            bytesFulong(i,partIndex.data(),false);
            memcpy(fullPartHeader.data()+partHeaderID.size(),partIndex.data(),4);
            database.AddPartition(fullPartHeader,ceil(1*(i/10000))+1);
        }
        database.UpdateHeaderData();
        database.UpdatePartitionData();
        for(int i = 0; i<0x4000; i++)
        {
            bytesFulong(i,partIndex.data(),false);
            memcpy(fullPartHeader.data()+partHeaderID.size(),partIndex.data(),4);
            vector<uint8_t> fillData(database.GetPartitionSize(fullPartHeader),0xff);
            database.WriteToPartition(fullPartHeader,fillData.data(),fillData.size());
            database.PartitionSeekP(fullPartHeader,0);
            if(database.GetPartitionSize(fullPartHeader) >= 2)
            {
                uint16_t dataVal = sin(i/3)*i;
                array<uint8_t,2> data;
                bytesFushort(dataVal,data.data(),false);
                database.WriteToPartition(fullPartHeader,data.data(),2);
            } else
            {
                uint8_t data = sin(i/3)*i;
                database.WriteToPartition(fullPartHeader,&data,1);
            }
        }
        vector<uint8_t> readData(8);
        database.PartitionSeekG(partitionHeader3,0);
        for(int i = 0; i<0x100; i++)
        {
            database.ReadFromPartition(partitionHeader3,readData.data(),8);
            cout << "Itteration: " << i << " : " << toolBytesToString16(readData.data(),8) << "\n";
        }
    }
    

    return 0;
}
// for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader1)/4); i++)
// {
//     array<uint8_t,4> v;
//     bytesFint(i%2==true?0x55555555:0xaaaaaaaa,v.data(),false);
//     database.WriteToPartition(partitionHeader1,v.data(),v.size());
// }
// for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader2)/4); i++)
// {
//     array<uint8_t,4> v;
//     bytesFint(i%2==true?0x77777777:0x33333333,v.data(),false);
//     database.WriteToPartition(partitionHeader2,v.data(),v.size());
// }
// database.ClearErrorState();
// database.ResizePartition(partitionHeader1,0x2A100);
// database.PartitionSeekP(partitionHeader1,0);
// cout << floor(database.GetPartitionSize(partitionHeader1)/4) << "\n";
// for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader1)/4); i++)
// {
//     array<uint8_t,4> v;
//     bytesFint(i%2==true?0xffffffff:0x99999999,v.data(),false);
//     database.WriteToPartition(partitionHeader1,v.data(),v.size());
// }

//     for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader1)/4); i++)
//     {
//         array<uint8_t,4> v;
//         bytesFint(pow(i,2),v.data(),false);
//         database.WriteToPartition(partitionHeader1,v.data(),v.size());
//     }
//     for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader2)/4); i++)
//     {
//         array<uint8_t,4> v;
//         bytesFint(pow(i,2),v.data(),false);
//         database.WriteToPartition(partitionHeader2,v.data(),v.size());
//     }
//     database.ClearErrorState();
//     database.ResizePartition(partitionHeader1,0x2000);
//     for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader1)/4); i++)
//     {
//         array<uint8_t,4> v;
//         bytesFint(pow(i,2),v.data(),false);
//         database.WriteToPartition(partitionHeader1,v.data(),v.size());
//     }

//     for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader1)/4); i++)
//     {
//         array<uint8_t,4> v;
//         bytesFint((int)ceil((sin(i)+1)*255),v.data(),false);
//         database.WriteToPartition(partitionHeader1,v.data(),v.size());
//     }
//     for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader2)/4); i++)
//     {
//         array<uint8_t,4> v;
//         bytesFint((int)ceil((sin(i)+1)*255*255),v.data(),false);
//         database.WriteToPartition(partitionHeader2,v.data(),v.size());
//     }
//     database.ClearErrorState();
//     database.ResizePartition(partitionHeader1,0x2000);
//     for(int i = 0; i < floor(database.GetPartitionSize(partitionHeader1)/4); i++)
//     {
//         array<uint8_t,4> v;
//         bytesFint((int)ceil((sin(i)+1)*255*255*255),v.data(),false);
//         database.WriteToPartition(partitionHeader1,v.data(),v.size());
//     }
