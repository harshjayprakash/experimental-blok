#include "context.h"

TContext *BlokGetContext(void)
{
    static TContext ctx;
    return &ctx;
}

TGraphics *BlokGetGraphicsResources(void)
{
    return &BlokGetContext()->graphics;
}

TViewport *BlokGetUserInterface()
{
    return &BlokGetContext()->viewport;
}

TObjectState *BlokGetObjectState()
{
    return &BlokGetContext()->state;
}