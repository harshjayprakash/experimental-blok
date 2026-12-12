#include "blok/gh.h"
#include "blok/core/context.h"
#include "blok/core/args.h"

int PASCAL wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
                    _In_ LPWSTR lpCmdLine, _In_ int nShowCmd)
{
    int ok = 0;
    TContext *pContext = NULL;
    TParsedArgs config = {0};
    TVector2 scale = {0};
    UNREFERENCED_PARAMETER(hPrevInstance);

    //
    // Preparing the context. Assumption that it is always available. If not available
    // stack allocation failed and the program cannot continue.
    //
    pContext = BlokContextGet();
    if (!pContext)
    {
        ok = BLOK_EFAIL;
        MessageBoxW(NULL, L"ERROR: Could not retrieve context.", BLOK_NAMEW,
                    MB_ICONERROR | MB_OK);
        goto cleanup;
    }
    ZeroMemory(pContext, sizeof(TContext));
    pContext->hInstance = hInstance;
    pContext->showFlag = nShowCmd;

    BLOK_ARGS_SET_DEFAULT(config);
    ok = BlokArgsParse(&config, lpCmdLine);

    if (!ok)
        MessageBoxW(NULL, L"WARNING: Error processing arguments.", BLOK_NAMEW,
                    MB_ICONERROR | MB_OK);

    scale.x = (long)config.scaleX;
    scale.y = (long)config.scaleY;
    ok = BlokStateInit(&pContext->state, scale);
    if (!ok)
    {
        MessageBoxW(NULL, L"ERROR: Could not initialise state manager.", BLOK_NAMEW,
                    MB_ICONERROR | MB_OK);
        goto cleanup;
    }

    ok = BlokGraphicsInit(&pContext->graphics, config.theme);
    if (!ok)
    {
        MessageBoxW(NULL, L"ERROR: Could not initialise gdi graphics.", BLOK_NAMEW,
                    MB_ICONERROR | MB_OK);
        goto cleanup;
    }

    ok = BlokViewportInit(&pContext->viewport, hInstance);
    if (!ok)
    {
        MessageBoxW(NULL, L"ERROR: Could not initialise viewport.", BLOK_NAMEW,
                    MB_ICONERROR | MB_OK);
        goto cleanup;
    }

    ok = BlokViewportShow(&pContext->viewport, nShowCmd);

cleanup:
    BlokViewportFree(&pContext->viewport, hInstance);
    BlokGraphicsFree(&pContext->graphics);
    BlokStateFree(&pContext->state);

    return ok;
}