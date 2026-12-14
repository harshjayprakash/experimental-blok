#ifndef BLOK_ARGS_H
#define BLOK_ARGS_H

#include "../gh.h"

#define BLOK_ARGS_SCALE_DEFAULT         15
#define BLOK_ARGS_STARTMODE_HWND        (0x1)
#define BLOK_ARGS_STARTMODE_CONHOST     (0x2)
#define BLOK_ARGS_STARTMODE_DEFAULT     BLOK_ARGS_STARTMODE_HWND

typedef struct _ProcessedArgs
{
    unsigned int startTheme;
    unsigned int objectScale;
    unsigned int makeConfig;
    unsigned int startModeFlag;
    unsigned int showVersionInfo;
} TProcessedArgs;

int BlokProcessArguments(_Out_ TProcessedArgs *pArgs, _In_opt_ LPCWSTR pCommandLine);

#endif /* BLOK_ARGS_H */