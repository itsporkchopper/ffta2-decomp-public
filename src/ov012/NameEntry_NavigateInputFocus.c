#include "types.h"

typedef struct { u8 a; u8 b; u8 c; } E3;
typedef struct { E3 e[2]; } L6;
typedef struct { u8 t[3]; } L3;
typedef struct { u8 b[16]; } B16;

typedef struct {
    u8 pad[0x86];
    u8 f86;
    u8 pad2[0x90 - 0x87];
    u8 f90;
    u8 pad3[3];
    u16 f94;
    u16 f96;
    u8 pad4[0x1e4 - 0x98];
    void *a;
    u32 pad5[3];
    void *d;
} O;

extern u8 gNameEntryFirstActionVisualVariantCount[];
extern B16 gNameEntryTextSlotFocusKeyboardColumns;
extern void NameEntry_GetKeyboardGridDimensions(void *, s32 *, s32 *);
extern s32 NameEntry_GetTextCursorIndex(void *);
extern void NameEntry_SetInputFocus(O *, u32, s32);
extern void Sound_PlayMenuEffect(u32);

#pragma opt_strength_reduction off
u32 NameEntry_NavigateInputFocus(O *window, u32 destinationGroup, u32 sourceGroup, u32 direction, s32 sourceFocus)
{
    B16 tab;
    s32 rowCount, columnCount;
    L6 l;
    L3 m;
    s32 destinationFocus, keyboardRow, keyboardColumn;
    u8 *pa, *pb;

    l = *(L6 *)(gNameEntryFirstActionVisualVariantCount + 0xd0);
    m = *(L3 *)(gNameEntryFirstActionVisualVariantCount + 0xd6);
    tab = gNameEntryTextSlotFocusKeyboardColumns;
    if (destinationGroup == sourceGroup) return 0;
    NameEntry_GetKeyboardGridDimensions(window->a, &rowCount, &columnCount);
    switch (destinationGroup) {
    case 0:
        if (sourceGroup == 2) {
            if (sourceFocus < 0 || sourceFocus >= 2) return 0;
            if (window->f90 == 0) {
                keyboardRow = window->f94;
                window->f90 = 5;
            } else {
                keyboardRow = l.e[sourceFocus].c;
                if (keyboardRow >= rowCount) keyboardRow = rowCount - 1;
            }
            switch (direction) {
            case 2:
                keyboardColumn = columnCount - 1;
                break;
            case 3:
                keyboardColumn = 0;
                break;
            default:
                return 0;
            }
        } else if (sourceGroup == 1) {
            if (sourceFocus < 0 || sourceFocus >= 3) return 0;
            if (window->f90 == 0) {
                keyboardColumn = window->f96;
                window->f90 = 5;
            } else {
                keyboardColumn = m.t[sourceFocus];
                if (keyboardColumn >= columnCount) keyboardColumn = columnCount - 1;
            }
            switch (direction) {
            case 0:
                keyboardRow = rowCount - 1;
                break;
            case 1:
                keyboardRow = 0;
                break;
            default:
                return 0;
            }
        } else if (sourceGroup == 3) {
            if (window->f90 == 0) {
                keyboardColumn = window->f96;
                window->f90 = 5;
            } else {
                keyboardColumn = tab.b[sourceFocus];
                if (keyboardColumn >= columnCount) keyboardColumn = columnCount - 1;
            }
            switch (direction) {
            case 0:
                keyboardRow = rowCount - 1;
                break;
            case 1:
                keyboardRow = 0;
                break;
            default:
                return 0;
            }
        }
        destinationFocus = keyboardRow | (keyboardColumn << 16);
        break;
    case 1:
        destinationFocus = window->f86;
        switch (sourceGroup) {
        case 0:
            window->f94 = sourceFocus;
            window->f96 = sourceFocus >> 16;
            window->f90 = sourceGroup;
            break;
        case 2:
            *(s32 *)&window->f94 = sourceFocus;
            window->f90 = sourceGroup;
            break;
        }
        break;
    case 2:
        switch (sourceGroup) {
        case 0:
            keyboardRow = (u16)sourceFocus;
            keyboardColumn = (u16)(sourceFocus >> 16);
            destinationFocus = -1;
            sourceFocus = 0;
            goto cond;
        body:
            if (keyboardRow >= l.e[sourceFocus].a && keyboardRow <= ((E3 *)&l.e[0].b)[sourceFocus].a) {
                destinationFocus = sourceFocus;
                goto done;
            }
            sourceFocus++;
        cond:
            if (sourceFocus < 2) goto body;
        done:
            if (destinationFocus == -1) return 0;
            window->f90 = 0;
            window->f94 = keyboardRow & 0xff;
            window->f96 = keyboardColumn & 0xff;
            break;
        case 1:
        case 3:
            switch (direction) {
            case 0:
                destinationFocus = 1;
                break;
            case 1:
                destinationFocus = 0;
                break;
            case 2:
            case 3:
                return 0;
            }
            window->f90 = 5;
            break;
        }
        break;
    case 3:
        destinationFocus = NameEntry_GetTextCursorIndex(window->d);
        switch (sourceGroup) {
        case 0:
            window->f94 = sourceFocus;
            window->f96 = sourceFocus >> 16;
            window->f90 = sourceGroup;
            break;
        case 2:
            *(s32 *)&window->f94 = sourceFocus;
            window->f90 = sourceGroup;
            break;
        }
        break;
    default:
        return 0;
    }
    NameEntry_SetInputFocus(window, destinationGroup, destinationFocus);
    Sound_PlayMenuEffect(8);
    return 1;
}
#pragma opt_strength_reduction reset
