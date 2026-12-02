#include "types.h"

extern void *Mem_AllocHeap5Tail(u32 size);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void *List_Append(void *list, void *node);

typedef struct { u32 flags; u32 w4; u32 w8; u32 wc; u32 pad[7]; } E;
typedef struct { u8 pad[0x10]; union { u32 w; u16 h; } v; u8 pad2[8]; u8 kind; u8 pad3[3]; } ActionNotificationNode;
typedef struct { u8 pad[0x18]; void *notificationList; } ResultListOwnerView;

#pragma opt_strength_reduction off
#pragma opt_common_subs off

void Battle_AppendResultNotifications(ResultListOwnerView *resultListOwner, u8 *effectResults, s32 effectResultCount, u32 z, u32 targetUnit)
{
    s32 i;
    s32 resultOffset;
    ActionNotificationNode *notification;

    i = 0;
    goto cond;
body:
    resultOffset = i * 0x2c;
    if (*(u32 *)(effectResults + resultOffset) & 0x80) {
        notification = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(notification, 0, 0x20);
        notification->v.w = targetUnit;
        if (*(u32 *)(effectResults + resultOffset + 0xc) == 0x93) notification->kind = 2;
        else notification->kind = 3;
        resultListOwner->notificationList = List_Append(resultListOwner->notificationList, notification);
    }
    if (*(u32 *)(effectResults + resultOffset) & 0x40) {
        notification = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(notification, 0, 0x20);
        notification->v.h = *(u32 *)(effectResults + resultOffset + 8);
        notification->kind = 0;
        resultListOwner->notificationList = List_Append(resultListOwner->notificationList, notification);
    }
    if (*(u32 *)(effectResults + resultOffset) & 0x20000) {
        notification = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(notification, 0, 0x20);
        notification->v.h = *(u32 *)(effectResults + resultOffset + 8);
        notification->kind = 5;
        resultListOwner->notificationList = List_Append(resultListOwner->notificationList, notification);
    }
    if (*(u32 *)(effectResults + resultOffset) & 0x10000) {
        notification = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(notification, 0, 0x20);
        notification->v.h = *(u32 *)(effectResults + resultOffset + 8);
        notification->kind = 1;
        resultListOwner->notificationList = List_Append(resultListOwner->notificationList, notification);
    }
    if (*(u32 *)(effectResults + resultOffset) & 0x40000) {
        notification = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(notification, 0, 0x20);
        notification->kind = 4;
        resultListOwner->notificationList = List_Append(resultListOwner->notificationList, notification);
    }
    if (*(u32 *)(effectResults + resultOffset) & 0x1000000) {
        notification = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(notification, 0, 0x20);
        notification->kind = 6;
        resultListOwner->notificationList = List_Append(resultListOwner->notificationList, notification);
    }
    if (*(u32 *)(effectResults + resultOffset) & 0x2000000) {
        notification = Mem_AllocHeap5Tail(0x20);
        MI_CpuFill8(notification, 0, 0x20);
        notification->kind = 7;
        resultListOwner->notificationList = List_Append(resultListOwner->notificationList, notification);
    }
    i++;
cond:
    if (i < effectResultCount) goto body;
}
