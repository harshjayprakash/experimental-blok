#include "args.h"

#define BLOK_ARGUMENT_MAXLEN 260
#define BLOK_MATCH_ARGUMENTW(lpszArg, lpszTarget) \
    _wcsnicmp(lpszArg, lpszTarget, wcsnlen(lpszArg, BLOK_ARGUMENT_MAXLEN)) == 0

int BlokProcessArguments(_Out_ TProcessedArgs *pArgs, _In_opt_ LPCWSTR lpCommandLine)
{
    int mode = 0;
    int argc = 0;
    LPWSTR *ppArgv = NULL;

    if (!pArgs)
        return BLOK_EARG;

noCommandLine:
    /*
     * If the command line is not provided, the function will decide to
     * return the default set of arguments via the outptr.
     */
    if (!lpCommandLine)
    {
        pArgs->startModeFlag = BLOK_ARGS_STARTMODE_DEFAULT;
        pArgs->showVersionInfo = FALSE;
        pArgs->makeConfig = FALSE;
        pArgs->startTheme = 0;
        pArgs->objectScale = BLOK_ARGS_SCALE_DEFAULT;
        return BLOK_SOK;
    }

    ppArgv = CommandLineToArgvW(lpCommandLine, &argc);
    if (!ppArgv)
    {
        OutputDebugStringA("Warning: could not get argument vector. ");
        OutputDebugStringA("Using default arguments instead.\n");
        goto noCommandLine;
    }

    for (int index = 0; index < argc; ++index)
    {
        /*
         * I'm just going to ignore any uncalled for arguments. No
         * point erroring out or providing a warning.
         * 
         * Though if I decide to do this, should I check for duplicate
         * arguments called?
         */
        if (BLOK_MATCH_ARGUMENTW(ppArgv[index], L"-v") ||
            BLOK_MATCH_ARGUMENTW(ppArgv[index], L"--version"))
            pArgs->showVersionInfo = TRUE;
        
        if (BLOK_MATCH_ARGUMENTW(ppArgv[index], L"-mc") ||
            BLOK_MATCH_ARGUMENTW(ppArgv[index], L"--make-config"))
            pArgs->makeConfig = TRUE;

        if (BLOK_MATCH_ARGUMENTW(ppArgv[index], L"-cli") ||
            BLOK_MATCH_ARGUMENTW(ppArgv[index], L"--conhost-mode"))
            pArgs->startModeFlag = BLOK_ARGS_STARTMODE_CONHOST;

        if (BLOK_MATCH_ARGUMENTW(ppArgv[index], L"-gui") ||
            BLOK_MATCH_ARGUMENTW(ppArgv[index], L"--hwnd-mode"))
            pArgs->startModeFlag = BLOK_ARGS_STARTMODE_HWND;

        /*
         * TODO: Move the arguments below to a configuration file,
         * since a user can customise more features instead of entering
         * about ten arguments.
         */
        if (BLOK_MATCH_ARGUMENTW(ppArgv[index], L"-t=dark") ||
            BLOK_MATCH_ARGUMENTW(ppArgv[index], L"--dark-theme"))
            pArgs->startTheme = 1;

        if (BLOK_MATCH_ARGUMENTW(ppArgv[index], L"-t=light") ||
            BLOK_MATCH_ARGUMENTW(ppArgv[index], L"--light-theme"))
            pArgs->startTheme = 2;

        if (BLOK_MATCH_ARGUMENTW(ppArgv[index], L"-s") ||
            BLOK_MATCH_ARGUMENTW(ppArgv[index], L"--scale"))
        {
            if (index + 1 < argc) index++;
            else break;

            int scale = abs(_wtoi(ppArgv[index]));
            pArgs->objectScale = scale != 0 ? scale : 15;
        }
    }

    if (ppArgv)
    {
        LocalFree(ppArgv);
        ppArgv = NULL;
    }

    return BLOK_SOK;
}