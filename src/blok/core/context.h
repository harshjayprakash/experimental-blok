#ifndef BLOK_CONTEXT_H
#define BLOK_CONTEXT_H

#include "../gh.h"
#include "../gdi/graphics.h"
#include "../state/state.h"
#include "../ui/viewport.h"

typedef struct _Context
{
    HINSTANCE hInstance;
    int showFlag;
    TGraphics graphics;
    TViewport viewport;
    TObjectState state;
} TContext;

TContext     *BlokGetContext(void);
TGraphics    *BlokGetGraphicsResources(void);
TViewport    *BlokGetUserInterface(void);
TObjectState *BlokGetObjectState(void);

#endif /* BLOK_CONTEXT_H */