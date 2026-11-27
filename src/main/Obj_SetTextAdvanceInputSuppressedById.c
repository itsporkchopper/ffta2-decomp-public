#include "types.h"
typedef struct TextAdvanceSuppressionWindowPrefixView TextAdvanceSuppressionWindowPrefixView;
typedef struct { TextAdvanceSuppressionWindowPrefixView *head; u16 n; } List;
typedef struct { u32 f0; List *list; TextAdvanceSuppressionWindowPrefixView *cur; } G;
extern G gObjManager;
extern TextAdvanceSuppressionWindowPrefixView *Obj_FindById(s32 objectId);

struct TextAdvanceSuppressionWindowPrefixView { u8 pad0[0xc]; s32 objectKind; u8 pad[0x350 - 0x10]; u32 : 1; u32 textAdvanceInputSuppressed : 1; };
void Obj_SetTextAdvanceInputSuppressedById(s32 objectId, u32 suppressionBitValue)
{
    TextAdvanceSuppressionWindowPrefixView *window = Obj_FindById(objectId);
    if (window == 0) return;
    switch (window->objectKind) {
    case 0: window->textAdvanceInputSuppressed = suppressionBitValue; break;
    case 1: window->textAdvanceInputSuppressed = suppressionBitValue; break;
    case 2: break;
    }
}
