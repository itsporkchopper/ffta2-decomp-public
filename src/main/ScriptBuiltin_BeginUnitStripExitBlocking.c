#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; u8 pad2[0x30]; u8 *f940; } G;
extern G *Battle_GetContext(void);
extern s32 MenuGraphics_BeginUnitStripExit(void);
s32 ScriptBuiltin_BeginUnitStripExitBlocking(void *vmContext, u32 functionId)
{
    for (;;) {
        if (MenuGraphics_BeginUnitStripExit() != 0) break;
        Battle_GetContext()->vt->f(1);
    }
    return 2;
}
