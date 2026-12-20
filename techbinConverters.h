#pragma once

#include "techbinIncludes.h"

#ifdef _WIN32
  #define DLL_EXPORT __declspec(dllexport)
#else
  #define DLL_EXPORT __attribute__((visibility("default")))
#endif


#ifdef __cplusplus
extern "C" {
#endif
DLL_EXPORT bool sysLittleEndian();
DLL_EXPORT float swapFloat( const float inFloat );
DLL_EXPORT double swapDouble( const double inDouble );
DLL_EXPORT string toolBytesToString16(const uint8_t *v, const size_t s);
DLL_EXPORT uint16_t ushortFBytes(const uint8_t *bytes, int index, bool bigEndian);
DLL_EXPORT uint32_t uintFBytes(const uint8_t *bytes, int index, bool bigEndian);
DLL_EXPORT uint64_t ulongFBytes(const uint8_t *bytes, int index, bool bigEndian);
DLL_EXPORT unsigned long long ulongLongFBytes(const uint8_t *bytes, int index, bool bigEndian);
DLL_EXPORT int16_t shortFBytes(const uint8_t *bytes, int index, bool bigEndian);
DLL_EXPORT int32_t intFBytes(const uint8_t *bytes, int index, bool bigEndian);
DLL_EXPORT int64_t longFBytes(const uint8_t *bytes, int index, bool bigEndian);
DLL_EXPORT long long longLongFBytes(const uint8_t *bytes, int index, bool bigEndian);
DLL_EXPORT float floatFBytes(const uint8_t *bytes, int index, bool bigEndian);
DLL_EXPORT double doubleFBytes(const uint8_t *bytes, int index, bool bigEndian);

DLL_EXPORT void bytesFushort(const uint16_t val, uint8_t *outBuffer, bool bigEndian);
DLL_EXPORT void bytesFuint(const uint32_t val, uint8_t *outBuffer, bool bigEndian);
DLL_EXPORT void bytesFulong(const uint64_t val, uint8_t *outBuffer, bool bigEndian);
DLL_EXPORT void bytesFulonglong(const unsigned long long val, uint8_t *outBuffer, bool bigEndian);
DLL_EXPORT void bytesFshort(const int16_t val, uint8_t *outBuffer, bool bigEndian);
DLL_EXPORT void bytesFint(const int32_t val, uint8_t *outBuffer, bool bigEndian);
DLL_EXPORT void bytesFlong(const int64_t val, uint8_t *outBuffer, bool bigEndian);
DLL_EXPORT void bytesFlonglong(const long long val, uint8_t *outBuffer, bool bigEndian);
DLL_EXPORT void bytesFfloat(const float val, uint8_t *outBuffer, bool bigEndian);
DLL_EXPORT void bytesFdouble(const double val, uint8_t *outBuffer, bool bigEndian);


uint16_t ushortFStream(iostream& stream, int offset, bool bigEndian);
uint32_t uintFStream(iostream& stream, int offset, bool bigEndian);
uint64_t ulongFStream(iostream& stream, int offset, bool bigEndian);
unsigned long long ulonglongFStream(iostream& stream, int offset, bool bigEndian);
int16_t shortFStream(iostream& stream, int offset, bool bigEndian);
int32_t intFStream(iostream& stream, int offset, bool bigEndian);
int64_t longFStream(iostream& stream, int offset, bool bigEndian);
long long longlongFStream(iostream& stream, int offset, bool bigEndian);
float floatFStream(iostream& stream, int offset, bool bigEndian);
double doubleFStream(iostream& stream, int offset, bool bigEndian);

void writeUshortTStream(iostream& stream, uint16_t val, bool bigEndian);
void writeUintTStream(iostream& stream, uint32_t val, bool bigEndian);
void writeUlongTStream(iostream& stream, uint64_t val, bool bigEndian);
void writeUlonglongTStream(iostream& stream, unsigned long long val, bool bigEndian);
void writeShortTStream(iostream& stream, int16_t val, bool bigEndian);
void writeIntTStream(iostream& stream, int32_t val, bool bigEndian);
void writeLongTStream(iostream& stream, int64_t val, bool bigEndian);
void writeLonglongTStream(iostream& stream, long long val, bool bigEndian);
void writeFloatTStream(iostream& stream, float val, bool bigEndian);
void writeDoubleTStream(iostream& stream, double val, bool bigEndian);


enum class UIntegral
{
    UINT16,UINT32,UINT64,ULONGLONG
};

constexpr int getSizeOfUIntegral(UIntegral uintegral)
{
    switch(uintegral)
    {
      case UIntegral::UINT16 :
        return 2;
      case UIntegral::UINT32 :
        return 4;
      case UIntegral::UINT64 :
        return 8;
      case UIntegral::ULONGLONG :
        return 16;
      default :
        return 0;
    }
}

#ifdef __cplusplus
}
#endif

vector<uint8_t> getSmartBytes(const vector<uint8_t> bytes, const int start = 0, const int end = NULL, UIntegral integralType = UIntegral::UINT32, const bool bigEndian = false);
void writeSmartBytesToStream(const vector<uint8_t> bytes, iostream &stream, const int start = 0, const int end = NULL, UIntegral integralType = UIntegral::UINT32, const bool bigEndian = false);
vector<uint8_t> smartBytesFStream(iostream &stream, const int offset = 0, const UIntegral integralType = UIntegral::UINT32, const bool bigEndian = false);
vector<uint8_t> bytesFSmartBytes(const vector<uint8_t> bytes, UIntegral integralType = UIntegral::UINT32, const bool bigEndian = false);
vector<uint8_t> bytesFStream(iostream &stream, int offset = 0, UIntegral integralType = UIntegral::UINT32, const bool bigEndian = false);