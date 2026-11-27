#include "types.h"
typedef struct { u8 pad[0x2f2]; u8 f2f2 : 1; u8 pad2[0x2f4 - 0x2f3]; } B;
typedef struct { u8 e[0x90]; B b[0x18]; } G;
extern G *gMenuGraphicsUnitResourceState;
extern char gMenuGraphicsSubDisplayTransitionOffsetX[];
extern char gAtlPakPath[];
extern char abs_00000101[];
extern char abs_00000102[];
extern char abs_00000103[];
extern u32 Unit_GetProperty(void *o, u32 b);
extern s32 Unit_TestFlagSafe(void *o, u32 b);
extern s32 Unit_GetDataProperty(void *o, u32 b);
extern u32 MenuGraphics_FindUnitResourceBufferIndex(void *o);
extern void FileEntry_Close(void *p);
extern void *FileEntry_OpenPacked(void *a, void *b, s32 c, s32 d);
extern u32 FileEntry_GetSize(void);
extern s32 Mem_AllocSigned(s32 a, s32 b);
extern void FileEntry_StartRead(void *a, s32 b, s32 c);
static inline s32 f80(void *o) { return (Unit_GetProperty(o, 8) & 0x80) != 0; }
static inline s32 f1(void *o) { return (Unit_GetProperty(o, 8) & 1) != 0; }
s32 MenuGraphics_BeginUnitResourceRead(void *o, void **hp, s32 *szp, s32 a3)
{
    s32 r4;
    if (!f80(o)) return 0;
    if (f1(o)) {
        r4 = Unit_GetDataProperty(o, 0xb4);
    } else {
        r4 = Unit_GetDataProperty(o, 0xb3);
    }
    if (r4 != 0) r4--;
    if (Unit_TestFlagSafe(o, 2) != 0) {
        switch (Unit_GetProperty(o, 6)) {
        case 0x68: r4 = 0xfe; break;
        case 0x69: r4 = 0xff; break;
        case 0x6a: r4 = (s32)abs_00000101; break;
        case 0x6b: r4 = (s32)abs_00000102; break;
        case 0x6c: r4 = (s32)abs_00000103; break;
        case 0x6d: r4 = 0x104; break;
        }
    } else if (Unit_TestFlagSafe(o, 0xb) != 0) {
        r4 = f1(o) ? 0xfa : 0xf9;
    } else if (Unit_TestFlagSafe(o, 0xe) != 0) {
        if (Unit_GetDataProperty(o, 0x7e) == 0) {
            r4 = 0xfc;
        } else if (Unit_GetDataProperty(o, 0x7e) == 1) {
            r4 = 0xfd;
        }
    }
    if (Unit_TestFlagSafe(o, 3) != 0) {
        gMenuGraphicsUnitResourceState->b[MenuGraphics_FindUnitResourceBufferIndex(o)].f2f2 = 1;
    } else {
        gMenuGraphicsUnitResourceState->b[MenuGraphics_FindUnitResourceBufferIndex(o)].f2f2 = 0;
    }
    if (*hp != 0) {
        FileEntry_Close(*hp);
        *hp = 0;
    }
    *hp = FileEntry_OpenPacked(*(void **)(gMenuGraphicsSubDisplayTransitionOffsetX + 8), gAtlPakPath, r4, 1);
    *szp = FileEntry_GetSize();
    if (a3 == 0) {
        a3 = Mem_AllocSigned(5, *szp);
    }
    FileEntry_StartRead(*hp, a3, *szp);
    return a3;
}
