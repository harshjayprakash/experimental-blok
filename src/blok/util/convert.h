#ifndef BLOK_CONVERT_H
#define BLOK_CONVERT_H

#include "../gh.h"
#include "../model/vector.h"

TVector2 BlokW32PointToVector2(_In_ POINT point);
POINT    BlokVector2ToW32Point(_In_ TVector2 v);
SIZE     BlokVector2ToW32Size(_In_ TVector2 v);
RECT     BlokVector2ToW32Rect(_In_ TVector2 vPosition, _In_ TVector2 vSize);
TVector2 BlokW32RectToPositionVector2(_In_ RECT rect);
TVector2 BlokW32RectToSizeVector2(_In_ RECT rect);

#endif /* BLOK_CONVERT_H */