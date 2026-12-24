#pragma once

#include "techbinGenericTypes.h"

static const Version libVer_1_0_0_0(1,0,0,0);
static const Version thisVer = libVer_1_0_0_0;
static const array<uint8_t, 16> fileID = {
    0x54, 0x45, 0x43, 0x48, 0x42, 0x49, 0x4E, 0x5F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 
};
static const int verSize = 8;
static const int fileIDsize = 16;
static const int fileHeaderSize = 32;
static const int mainHeaderSize = fileHeaderSize+fileIDsize+(verSize*2);
static const int partitionDefinitionSize = 8+8;