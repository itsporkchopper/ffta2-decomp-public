#include "types.h"

typedef struct {
    u32 registeredObjects[28];
    u32 orderedObjects[28];
    u32 objectCount;
} UiObjectRegistry;

UiObjectRegistry gUiObjectRegistry;
