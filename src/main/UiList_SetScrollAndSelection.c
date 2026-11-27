#include "types.h"

typedef struct O {
    u8 pad0[0x7c];
    u8 *f7c;
} O;

extern void UiElements_ClearTextUploadMarks(void *p);
extern s32 UiList_SetCursorAndScrollFromIndices(O *o, s32 a, s32 b);
extern s32 UiList_UpdateScrollOffset(O *o, s32 a, s32 b);
extern void UiList_SendIndexedControlEvent(O *o, s32 a);

void UiList_SetScrollAndSelection(O *o, s32 a, s32 b, s32 flag)
{
    if (o == 0) {
        return;
    }
    if (o != 0 && o->f7c != 0) {
        UiElements_ClearTextUploadMarks(o->f7c + 0x24);
    }
    if (UiList_SetCursorAndScrollFromIndices(o, a, b) != 0) {
        UiList_UpdateScrollOffset(o, 0, 0);
    }
    if (flag != 0) {
        UiList_SendIndexedControlEvent(o, 0x8000);
    }
}
