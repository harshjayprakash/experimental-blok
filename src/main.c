#include "blok/gh.h"
#include "blok/core/context.h"
#include "blok/core/args.h"

int PASCAL wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
                    _In_ LPWSTR lpCmdLine, _In_ int nShowCmd)
{
    int result = 0;
    TContext *pContext = NULL;
    TProcessedArgs config = {0};
    TVector2 scale = {0};
    UNREFERENCED_PARAMETER(hPrevInstance);

    /* 
     * Preparing the context, assuming that it is always available. If
     * it is not then stack allocation failed and the program has to
     * quit.
     */
    pContext = BlokContextGet();
    if (!pContext)
    {
        result = BLOK_EFAIL;
        MessageBoxW(NULL, L"Error: could not retrieve context.", BLOK_NAMEW,
                    MB_ICONERROR | MB_OK);
        goto cleanup;
    }
    ZeroMemory(pContext, sizeof(TContext));
    pContext->hInstance = hInstance;
    pContext->showFlag = nShowCmd;

    /*
     * For some strange reason, I decided to come up with the idea of
     * defaulting separately. Though, without setting the defaults the
     * scale is set to 0 ... divide by zero error.
     */
    BlokProcessArguments(&config, NULL);
    result = BlokProcessArguments(&config, lpCmdLine);
    if (BLOK_FAILED(result))
        MessageBoxW(NULL, L"Warning: error processing arguments.", BLOK_NAMEW,
                    MB_ICONERROR | MB_OK);

    scale.x = (long)config.objectScale;
    scale.y = (long)config.objectScale;
    result = BlokStateInit(&pContext->state, scale);
    if (!result)
    {
        MessageBoxW(NULL, L"Error: could not initialise state manager.", BLOK_NAMEW,
                    MB_ICONERROR | MB_OK);
        goto cleanup;
    }

    result = BlokGraphicsInit(&pContext->graphics, config.startTheme);
    if (!result)
    {
        MessageBoxW(NULL, L"Error: could not initialise gdi graphics.", BLOK_NAMEW,
                    MB_ICONERROR | MB_OK);
        goto cleanup;
    }

    result = BlokViewportInit(&pContext->viewport, hInstance);
    if (!result)
    {
        MessageBoxW(NULL, L"Error: could not initialise viewport.", BLOK_NAMEW,
                    MB_ICONERROR | MB_OK);
        goto cleanup;
    }

    result = BlokViewportShow(&pContext->viewport, nShowCmd);

cleanup:
    BlokViewportFree(&pContext->viewport, hInstance);
    BlokGraphicsFree(&pContext->graphics);
    BlokStateFree(&pContext->state);

    return result;
}