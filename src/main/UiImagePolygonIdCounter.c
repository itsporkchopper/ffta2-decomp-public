#include "types.h"


typedef struct {
    u8 nextPolygonId;
    u8 reserved[3];
} UiImagePolygonIdCounter;

UiImagePolygonIdCounter gUiImageNextPolygonIdStorage = { 5, { 0, 0, 0 } };
