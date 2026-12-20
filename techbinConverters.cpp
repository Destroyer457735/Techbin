#include "techbinConverters.h"

extern "C" DLL_EXPORT
bool sysLittleEndian()
{
    int n = 1;
    return *(char *)&n == 1;
}
extern "C" DLL_EXPORT
float swapFloat( const float inFloat )
{
   float retVal;
   char *floatToConvert = ( char* ) & inFloat;
   char *returnFloat = ( char* ) & retVal;

   returnFloat[0] = floatToConvert[3];
   returnFloat[1] = floatToConvert[2];
   returnFloat[2] = floatToConvert[1];
   returnFloat[3] = floatToConvert[0];

   return retVal;
}
extern "C" DLL_EXPORT
double swapDouble( const double inDouble )
{
   double retVal;
   char *doubleToConvert = ( char* ) & inDouble;
   char *returnDouble = ( char* ) & retVal;

   returnDouble[0] = doubleToConvert[3];
   returnDouble[1] = doubleToConvert[2];
   returnDouble[2] = doubleToConvert[1];
   returnDouble[3] = doubleToConvert[0];

   return retVal;
}
extern "C" DLL_EXPORT
string toolBytesToString16(const uint8_t *v, const size_t s) {
  stringstream ss;

  ss << hex << setfill('0');

  for (int i = 0; i < s; i++) {
    ss << hex << setw(2) << static_cast<int>(v[i]);
  }

  return ss.str();
}
#pragma region To_Val_Converters
extern "C" DLL_EXPORT
uint16_t ushortFBytes(const uint8_t *bytes, int index, bool bigEndian)
{
    uint16_t val;
    memcpy(&val,bytes + index,sizeof(val));
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        val = byteswap(val);
    return val;
}
extern "C" DLL_EXPORT
uint32_t uintFBytes(const uint8_t *bytes, int index, bool bigEndian)
{
    uint32_t val;
    memcpy(&val,bytes + index,sizeof(val));
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        val = byteswap(val);
    return val;
}
extern "C" DLL_EXPORT
uint64_t ulongFBytes(const uint8_t *bytes, int index, bool bigEndian)
{
    uint64_t val;
    memcpy(&val,bytes + index,sizeof(val));
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        val = byteswap(val);
    return val;
}
extern "C" DLL_EXPORT
unsigned long long ulongLongFBytes(const uint8_t *bytes, int index, bool bigEndian)
{
    unsigned long long val;
    memcpy(&val,bytes + index,sizeof(val));
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        val = byteswap(val);
    return val;
}
extern "C" DLL_EXPORT
int16_t shortFBytes(const uint8_t *bytes, int index, bool bigEndian)
{
    int16_t val;
    memcpy(&val,bytes + index,sizeof(val));
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        val = byteswap(val);
    return val;
}
extern "C" DLL_EXPORT
int32_t intFBytes(const uint8_t *bytes, int index, bool bigEndian)
{
    int32_t val;
    memcpy(&val,bytes + index,sizeof(val));
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        val = byteswap(val);
    return val;
}
extern "C" DLL_EXPORT
int64_t longFBytes(const uint8_t *bytes, int index, bool bigEndian)
{
    int64_t val;
    memcpy(&val,bytes + index,sizeof(val));
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        val = byteswap(val);
    return val;
}
extern "C" DLL_EXPORT
long long longLongFBytes(const uint8_t *bytes, int index, bool bigEndian)
{
    long long val;
    memcpy(&val,bytes + index,sizeof(val));
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        val = byteswap(val);
    return val;
}
extern "C" DLL_EXPORT
float floatFBytes(const uint8_t *bytes, int index, bool bigEndian)
{
    float val;
    memcpy(&val,bytes + index,sizeof(val));
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        val = swapFloat(val);
    return val;
}
extern "C" DLL_EXPORT
double doubleFBytes(const uint8_t *bytes, int index, bool bigEndian)
{
    double val;
    memcpy(&val,bytes + index,sizeof(val));
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        val = swapDouble(val);
    return val;
}
#pragma endregion
#pragma region To_Byte_Converters
extern "C" DLL_EXPORT
void bytesFushort(const uint16_t val, uint8_t *outBuffer, bool bigEndian)
{
    uint16_t valdup = val;
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        valdup = byteswap(valdup);
    memcpy(outBuffer,&valdup,sizeof(valdup));
}
extern "C" DLL_EXPORT
void bytesFuint(const uint32_t val, uint8_t *outBuffer, bool bigEndian)
{
    uint32_t valdup = val;
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        valdup = byteswap(valdup);
    memcpy(outBuffer,&valdup,sizeof(valdup));
}
extern "C" DLL_EXPORT
void bytesFulong(const uint64_t val, uint8_t *outBuffer, bool bigEndian)
{
    uint64_t valdup = val;
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        valdup = byteswap(valdup);
    memcpy(outBuffer,&valdup,sizeof(valdup));
}
extern "C" DLL_EXPORT
void bytesFulonglong(const unsigned long long val, uint8_t *outBuffer, bool bigEndian)
{
    unsigned long long valdup = val;
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        valdup = byteswap(valdup);
    memcpy(outBuffer,&valdup,sizeof(valdup));
}
extern "C" DLL_EXPORT
void bytesFshort(const int16_t val, uint8_t *outBuffer, bool bigEndian)
{
    int16_t valdup = val;
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        valdup = byteswap(valdup);
    memcpy(outBuffer,&valdup,sizeof(valdup));
}
extern "C" DLL_EXPORT
void bytesFint(const int32_t val, uint8_t *outBuffer, bool bigEndian)
{
    int32_t valdup = val;
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        valdup = byteswap(valdup);
    memcpy(outBuffer,&valdup,sizeof(valdup));
}
extern "C" DLL_EXPORT
void bytesFlong(const int64_t val, uint8_t *outBuffer, bool bigEndian)
{
    int64_t valdup = val;
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        valdup = byteswap(valdup);
    memcpy(outBuffer,&valdup,sizeof(valdup));
}
extern "C" DLL_EXPORT
void bytesFlonglong(const long long val, uint8_t *outBuffer, bool bigEndian)
{
    long long valdup = val;
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        valdup = byteswap(valdup);
    memcpy(outBuffer,&valdup,sizeof(valdup));
}
extern "C" DLL_EXPORT
void bytesFfloat(const float val, uint8_t *outBuffer, bool bigEndian)
{
    float valdup = val;
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        valdup = swapFloat(valdup);
    memcpy(outBuffer,&valdup,sizeof(valdup));
}
extern "C" DLL_EXPORT
void bytesFdouble(const double val, uint8_t *outBuffer, bool bigEndian)
{
    double valdup = val;
    if((sysLittleEndian() && bigEndian) || (!sysLittleEndian() && !bigEndian))
        valdup = swapDouble(valdup);
    memcpy(outBuffer,&valdup,sizeof(valdup));
}
#pragma endregion
#pragma region Stream_Converters

uint16_t ushortFStream(iostream& stream, int offset, bool bigEndian)
{
    uint16_t val;
    uint8_t bytes[sizeof(val)];
    stream.seekg(offset,ios::cur);
    stream.read(reinterpret_cast<char*>(bytes),sizeof(val));
    stream.seekg(-offset,ios::cur);
    val = ushortFBytes(bytes,0,bigEndian);
    return val;
}
uint32_t uintFStream(iostream& stream, int offset, bool bigEndian)
{
    uint32_t val;
    uint8_t bytes[sizeof(val)];
    stream.seekg(offset,ios::cur);
    stream.read(reinterpret_cast<char*>(bytes),sizeof(val));
    stream.seekg(-offset,ios::cur);
    val = uintFBytes(bytes,0,bigEndian);
    return val;
}
uint64_t ulongFStream(iostream& stream, int offset, bool bigEndian)
{
    uint64_t val;
    uint8_t bytes[sizeof(val)];
    stream.seekg(offset,ios::cur);
    stream.read(reinterpret_cast<char*>(bytes),sizeof(val));
    stream.seekg(-offset,ios::cur);
    val = ulongFBytes(bytes,0,bigEndian);
    return val;
}
unsigned long long ulonglongFStream(iostream& stream, int offset, bool bigEndian)
{
    unsigned long long val;
    uint8_t bytes[sizeof(val)];
    stream.seekg(offset,ios::cur);
    stream.read(reinterpret_cast<char*>(bytes),sizeof(val));
    stream.seekg(-offset,ios::cur);
    val = ulongLongFBytes(bytes,0,bigEndian);
    return val;
}
int16_t shortFStream(iostream& stream, int offset, bool bigEndian)
{
    int16_t val;
    uint8_t bytes[sizeof(val)];
    stream.seekg(offset,ios::cur);
    stream.read(reinterpret_cast<char*>(bytes),sizeof(val));
    stream.seekg(-offset,ios::cur);
    val = shortFBytes(bytes,0,bigEndian);
    return val;
}
int32_t intFStream(iostream& stream, int offset, bool bigEndian)
{
    int32_t val;
    uint8_t bytes[sizeof(val)];
    stream.seekg(offset,ios::cur);
    stream.read(reinterpret_cast<char*>(bytes),sizeof(val));
    stream.seekg(-offset,ios::cur);
    val = intFBytes(bytes,0,bigEndian);
    return val;
}
int64_t longFStream(iostream& stream, int offset, bool bigEndian)
{
    int64_t val;
    uint8_t bytes[sizeof(val)];
    stream.seekg(offset,ios::cur);
    stream.read(reinterpret_cast<char*>(bytes),sizeof(val));
    stream.seekg(-offset,ios::cur);
    val = longFBytes(bytes,0,bigEndian);
    return val;
}
long long longlongFStream(iostream& stream, int offset, bool bigEndian)
{
    long long val;
    uint8_t bytes[sizeof(val)];
    stream.seekg(offset,ios::cur);
    stream.read(reinterpret_cast<char*>(bytes),sizeof(val));
    stream.seekg(-offset,ios::cur);
    val = longLongFBytes(bytes,0,bigEndian);
    return val;
}
float floatFStream(iostream& stream, int offset, bool bigEndian)
{
    float val;
    uint8_t bytes[sizeof(val)];
    stream.seekg(offset,ios::cur);
    stream.read(reinterpret_cast<char*>(bytes),sizeof(val));
    stream.seekg(-offset,ios::cur);
    val = ushortFBytes(bytes,0,bigEndian);
    return val;
}
double doubleFStream(iostream& stream, int offset, bool bigEndian)
{
    double val;
    uint8_t bytes[sizeof(val)];
    stream.seekg(offset,ios::cur);
    stream.read(reinterpret_cast<char*>(bytes),sizeof(val));
    stream.seekg(-offset,ios::cur);
    val = ushortFBytes(bytes,0,bigEndian);
    return val;
}
#pragma endregion
#pragma region Stream_Writers

void writeUshortTStream(iostream& stream, uint16_t val, bool bigEndian)
{
    array<uint8_t, sizeof(val)> data;
    bytesFushort(val,data.data(),bigEndian);
    stream.write(reinterpret_cast<char *>(&data),sizeof(data));
}
void writeUintTStream(iostream& stream, uint32_t val, bool bigEndian)
{
    array<uint8_t, sizeof(val)> data;
    bytesFuint(val,data.data(),bigEndian);
    stream.write(reinterpret_cast<char *>(&data),sizeof(data));
}
void writeUlongTStream(iostream& stream, uint64_t val, bool bigEndian)
{
    array<uint8_t, sizeof(val)> data;
    bytesFulong(val,data.data(),bigEndian);
    stream.write(reinterpret_cast<char *>(&data),sizeof(data));
}
void writeUlonglongTStream(iostream& stream, unsigned long long val, bool bigEndian)
{
    array<uint8_t, sizeof(val)> data;
    bytesFulonglong(val,data.data(),bigEndian);
    stream.write(reinterpret_cast<char *>(&data),sizeof(data));
}
void writeShortTStream(iostream& stream, int16_t val, bool bigEndian)
{
    array<uint8_t, sizeof(val)> data;
    bytesFshort(val,data.data(),bigEndian);
    stream.write(reinterpret_cast<char *>(&data),sizeof(data));
}
void writeIntTStream(iostream& stream, int32_t val, bool bigEndian)
{
    array<uint8_t, sizeof(val)> data;
    bytesFint(val,data.data(),bigEndian);
    stream.write(reinterpret_cast<char *>(&data),sizeof(data));
}
void writeLongTStream(iostream& stream, int64_t val, bool bigEndian)
{
    array<uint8_t, sizeof(val)> data;
    bytesFlong(val,data.data(),bigEndian);
    stream.write(reinterpret_cast<char *>(&data),sizeof(data));
}
void writeLonglongTStream(iostream& stream, long long val, bool bigEndian)
{
    array<uint8_t, sizeof(val)> data;
    bytesFlonglong(val,data.data(),bigEndian);
    stream.write(reinterpret_cast<char *>(&data),sizeof(data));
}
void writeFloatTStream(iostream& stream, float val, bool bigEndian)
{
    array<uint8_t, sizeof(val)> data;
    bytesFfloat(val,data.data(),bigEndian);
    stream.write(reinterpret_cast<char *>(&data),sizeof(data));
}
void writeDoubleTStream(iostream& stream, double val, bool bigEndian)
{
    array<uint8_t, sizeof(val)> data;
    bytesFdouble(val,data.data(),bigEndian);
    stream.write(reinterpret_cast<char *>(&data),sizeof(data));
}

#pragma endregion
vector<uint8_t> bytesFStream(iostream &stream, int offset, UIntegral integralType, const bool bigEndian)
{
  int integralSize = getSizeOfUIntegral(integralType);
  vector<uint8_t> ret;
  vector<uint8_t> size;
  size.resize(integralSize);
  stream.read(reinterpret_cast<char*>(size.data()),size.size());
  unsigned long long sizeInt;
  switch(integralType)
  {
    case UIntegral::UINT16 :
      sizeInt = ushortFBytes(size.data(),0,bigEndian);
      break;
    case UIntegral::UINT32 :
      sizeInt = uintFBytes(size.data(),0,bigEndian);
      break;
    case UIntegral::UINT64 :
      sizeInt = ulongFBytes(size.data(),0,bigEndian);
      break;
    case UIntegral::ULONGLONG :
      sizeInt = ulongLongFBytes(size.data(),0,bigEndian);
      break;
  }
  ret.resize(sizeInt);
  stream.read(reinterpret_cast<char*>(ret.data()),ret.size());
  return ret;
}
vector<uint8_t> getSmartBytes(const vector<uint8_t> bytes, const int start, const int end, UIntegral integralType, const bool bigEndian)
{
  vector<uint8_t> sizeOutBuffer;
  vector<uint8_t> outBytes;
  sizeOutBuffer.resize(bytes.size());
  outBytes.resize(bytes.size() + getSizeOfUIntegral(integralType));
  switch(integralType)
  {
      case UIntegral::UINT16 :
        bytesFushort(bytes.size(),sizeOutBuffer.data(),bigEndian);
        break;
      case UIntegral::UINT32 :
        bytesFuint(bytes.size(),sizeOutBuffer.data(),bigEndian);
        break;
      case UIntegral::UINT64 :
        bytesFulong(bytes.size(),sizeOutBuffer.data(),bigEndian);
        break;
      case UIntegral::ULONGLONG :
        bytesFulonglong(bytes.size(),sizeOutBuffer.data(),bigEndian);
        break;
      default:
        throw invalid_argument("Unknown UIntegral was passed");
  }
  
  copy(sizeOutBuffer.begin(),sizeOutBuffer.end(),outBytes.begin());
  copy(bytes.begin(),bytes.end(),outBytes.begin()+getSizeOfUIntegral(integralType));
  return outBytes;
}
void writeSmartBytesToStream(const vector<uint8_t> bytes, iostream &stream, const int start, const int end, UIntegral integralType, const bool bigEndian)
{
  vector<uint8_t> data = getSmartBytes(bytes,start,end,integralType,bigEndian);
  stream.write(reinterpret_cast<const char*>(data.data()),data.size());
}
vector<uint8_t> smartBytesFStream(iostream &stream, const int offset, const UIntegral integralType, const bool bigEndian)
{
    unsigned long long size;
    switch(integralType)
    {
        case UIntegral::UINT16 :
            size = ushortFStream(stream,offset,bigEndian);
            break;
        case UIntegral::UINT32 :
            size = uintFStream(stream,offset,bigEndian);
            break;
        case UIntegral::UINT64 :
            size = ulongFStream(stream,offset,bigEndian);
            break;
        case UIntegral::ULONGLONG :
            size = ulonglongFStream(stream,offset,bigEndian);
            break;
        default:
            throw invalid_argument("Unknown UIntegral was passed");
    }
    vector<uint8_t> outBytes(size);
    stream.read(reinterpret_cast<char*>(outBytes.data()),size);
    return outBytes;
}
vector<uint8_t> bytesFSmartBytes(const vector<uint8_t> bytes, UIntegral integralType, const bool bigEndian)
{
  int integralSize = getSizeOfUIntegral(integralType);
  vector<uint8_t> ret;
  vector<uint8_t> size;
  size.resize(integralSize);
  copy(bytes.begin(),bytes.begin()+integralSize,size.begin());
  unsigned long long sizeInt;
  switch(integralType)
  {
    case UIntegral::UINT16 :
      sizeInt = ushortFBytes(size.data(),0,bigEndian);
      break;
    case UIntegral::UINT32 :
      sizeInt = uintFBytes(size.data(),0,bigEndian);
      break;
    case UIntegral::UINT64 :
      sizeInt = ulongFBytes(size.data(),0,bigEndian);
      break;
    case UIntegral::ULONGLONG :
      sizeInt = ulongLongFBytes(size.data(),0,bigEndian);
      break;
  }
  ret.resize(sizeInt);
  copy(bytes.begin()+integralSize,bytes.begin()+integralSize+sizeInt,ret.begin());
  return ret;
}