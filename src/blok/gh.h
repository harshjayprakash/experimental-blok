#ifndef GH_H_
#define GH_H_

#include <Windows.h>
#include <strsafe.h>
#include <sal.h>

#include <assert.h>

#define BLOK_NAMEA "Blok"
#define BLOK_NAMEW TEXT(BLOK_NAMEA)

#if (defined(UNICODE) || defined(_UNICODE))
#define BLOK_NAME BLOK_NAMEW
#else
#define BLOK_NAME BLOK_NAMEA
#endif

#define BLOK_ASSERT(x) assert(x)

#define BLOK_SOK 0x0
#define BLOK_EFAIL 0x1

#endif /* GH_H_ */