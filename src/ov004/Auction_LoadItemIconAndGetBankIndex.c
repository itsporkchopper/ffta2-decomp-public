#include "types.h"

typedef struct { u32 a[3]; void (*yieldCallback)(int); } S;
extern int ItemIcon_GetBankIndex(int);
extern int Text_LoadInlineItemIcon(int, int);

int Auction_LoadItemIconAndGetBankIndex(S *task, int itemId)
{
    int bankIndex = -1;
    if (itemId != 0) {
        bankIndex = ItemIcon_GetBankIndex(itemId);
        goto cond;
body:
        task->yieldCallback(1);
cond:
        if (Text_LoadInlineItemIcon(itemId, 0) == 0) goto body;
    }
    return bankIndex;
}
