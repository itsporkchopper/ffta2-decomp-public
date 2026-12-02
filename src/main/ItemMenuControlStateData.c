#include "types.h"

typedef struct ItemMenuListState ItemMenuListState;

typedef struct {
    s32 equipmentPermissionViewShown;
    u32 layoutResource;
    ItemMenuListState *listState;
    void *selectedUnit;
    u8 equipmentSlot;
    u8 savedFirstVisibleIndex;
    u8 savedSelectedIndex;
    u32 equipmentListInputEnabled;
    void *quantitySelector;
    u8 pollCount;
    u32 equipmentListState;
    u32 equipmentStateResetFlag;
    u32 equipmentCostTotal;
} ItemMenuControlState;

ItemMenuControlState gItemMenuControlStateStorage;
