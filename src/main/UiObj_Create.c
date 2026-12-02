#include "types.h"

extern void *UiObj_ReservePoolSlot(void);
extern void *Mem_AllocFromHeap(s32 heapId, s32 byteCount, s32 unusedParameter, s32 fromFront);
extern void UiObj_InitRecord(void *object, u32 size, u32 handlerAddress, void *initMessage, u32 releaseStorage, u32 pooledRecord);

void *UiObj_Create(void *objectStorage, u32 size, u32 handlerAddress, void *initMessage)
{
    void *object;
    s32 pooledRecord = 0;
    u32 releaseStorage;

    if (objectStorage != 0) {
        object = objectStorage;
    } else {
        if (size <= 0xc0) {
            object = UiObj_ReservePoolSlot();
            if (object != 0) {
                pooledRecord = 1;
            }
        }
        if (pooledRecord == 0) {
            object = Mem_AllocFromHeap(3, (s32)size >= 0 ? (s32)size : -(s32)size, 2, 0);
        }
    }
    switch ((u32)objectStorage) {
    default:
        releaseStorage = 0;
        break;
    case 0:
        releaseStorage = 1;
    }
    UiObj_InitRecord(object, size, handlerAddress, initMessage, releaseStorage, pooledRecord);
    return object;
}
