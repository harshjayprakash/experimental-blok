#ifndef GH_H_
#define GH_H_

#include <Windows.h>
#include <windowsx.h>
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

#define BLOK_ASSERT(x)         assert(x)
#define BLOK_UNREACHABLE()     assert(false)
#define BLOK_TODO(message)     assert(message)

#define BLOK_SOK               ( 0x0)
#define BLOK_EFAIL             (-0x1)
#define BLOK_ESTOP             (-0x2)
#define BLOK_EIMPL             (-0x3)
#define BLOK_EARG              (-0x4)
#define BLOK_EUNEXPECTED       (-0x5)
#define BLOK_EPOINTER          (-0x6)
#define BLOK_EACCESS           (-0x7)
#define BLOK_EMEMORY           (-0x8)

#define BLOK_FAILED(x)         (x <  BLOK_SOK)
#define BLOK_SUCCEEDED(x)      (x >= BLOK_SOK)

#endif /* GH_H_ */