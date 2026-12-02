#include "types.h"

typedef struct {
    u8 pad0[0x14];
    s32 allocationAddress;
    u8 pad18[0x11c - 0x18];
    s32 encodedText;
    u8 pad120[0x148 - 0x120];
    u32 b0 : 4;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
} TextObject;

typedef struct {
    TextObject *head;
    TextObject *head2;
    u8 primaryCount;
    u8 c9;
} TextObjectLists;

extern TextObjectLists gTextObjectLists;
extern void Heap_FreeById(s32 heapIndex, s32 *address);
extern void Mem_FreeThunk(s32 ptr);
extern void DList_RemoveAndFree(TextObject *n, TextObjectLists *l);

void TextObject_Destroy(TextObject *textObject)
{
    if (textObject == 0) return;
    if (textObject->allocationAddress != -1) {
        if (textObject->b7 == 0) {
            if (textObject->b6 == 0) {
                Heap_FreeById(1, &textObject->allocationAddress);
            } else {
                Heap_FreeById(8, &textObject->allocationAddress);
            }
        }
    }
    if (textObject->b4 != 0) {
        Mem_FreeThunk(textObject->encodedText);
        textObject->encodedText = 0;
    }
    DList_RemoveAndFree(textObject, &gTextObjectLists);
    gTextObjectLists.primaryCount--;
}
