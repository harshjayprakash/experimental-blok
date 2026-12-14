#include "convert.h"

TVector2 BlokW32PointToVector2(_In_ POINT point)
{
    return (TVector2){point.x, point.y};
}

POINT BlokVector2ToW32Point(_In_ TVector2 v)
{
    return (POINT){v.x, v.y};
}

SIZE BlokVector2ToW32Size(_In_ TVector2 v)
{
    return (SIZE){v.x, v.y};
}

RECT BlokVector2ToW32Rect(_In_ TVector2 vPosition, _In_ TVector2 vSize)
{
    return (RECT){vPosition.x, vPosition.y, vPosition.x + vSize.x, vPosition.y + vSize.y};
}

TVector2 BlokW32RectToPositionVector2(_In_ RECT rect)
{
    return (TVector2){rect.top, rect.left};
}

TVector2 BlokW32RectToSizeVector2(_In_ RECT rect)
{
    return (TVector2){rect.right - rect.left, rect.bottom - rect.top};
}