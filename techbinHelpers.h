#pragma once
#include "techbinIncludes.h"

void StreamCopyRange(iostream& stream, streamoff source, streamoff destination, streamoff length, size_t bufferSize = 4096);