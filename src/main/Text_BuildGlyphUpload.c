#include "types.h"

extern u32 Text_CountExpandedUnits(u8 *p);
extern u8 *Mem_AllocSigned(s32 n, s32 size);
extern s32 Text_IsControlCode(s32 c);
extern s32 Text_ControlCodeEquals(s32 c, s32 k);
extern u8 *Text_GetControlArgument(u8 *p);
extern u8 *func_020fa2ac(u8 *p, s32 v);
extern u32 Text_GetLineLength(void);
extern s32 func_020845c8(void);
extern void func_020845e8(s32 c, u8 *dst, s32 n, s32 h);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_02083460(s32 v);
extern void TransferQueue_Push(s32 a, void *b, void *c, s32 d);
extern void Mem_FreeThunk(void *p);
extern void GraphicsTransfer_QueueBuffer(void *a, void *b, s32 n, s32 f);

u8 *Text_BuildGlyphUpload(void *destination, u8 *text, s32 unused, s32 immediateUpload)
{
    u32 j;
    s32 encodedByte;
    s32 i;
    s32 size;
    u32 processedRecords;
    u8 *dst;
    u8 *glyphBuffer;
    s32 glyphTable;
    u8 *resolvedText;
    u32 unitCount;
    u32 resolvedByteLength;
    unitCount = Text_CountExpandedUnits(text);
    size = unitCount << 6;
    glyphBuffer = Mem_AllocSigned(5, size);
    dst = glyphBuffer;
    processedRecords = 0;
    i = 0;
    goto cond;
body:
    encodedByte = text[i];
    if (Text_IsControlCode(encodedByte) != 0) {
        if (Text_ControlCodeEquals(encodedByte, 10) != 0) {
            resolvedText = func_020fa2ac(Text_GetControlArgument(text + i), 0);
            resolvedByteLength = Text_GetLineLength();
            glyphTable = func_020845c8();
            j = 0;
            goto jc;
        jb:
            func_020845e8(resolvedText[j], dst, 0x40, glyphTable);
            dst += 0x40;
            processedRecords++;
            j++;
        jc:
            if (j < resolvedByteLength) goto jb;
        } else if (Text_ControlCodeEquals(encodedByte, 11) != 0) {
            MI_CpuFill8(dst, 0, 0x40);
            processedRecords++;
        }
        i++;
    } else {
        func_020845e8(encodedByte, dst, 0x40, func_020845c8());
        processedRecords++;
        dst += 0x40;
    }
    i++;
cond:
    if (processedRecords < unitCount) goto body;
    if (immediateUpload != 0) {
        func_02083460(1);
        TransferQueue_Push(0, destination, glyphBuffer, size);
        func_02083460(0);
        Mem_FreeThunk(glyphBuffer);
    } else {
        GraphicsTransfer_QueueBuffer(glyphBuffer, destination, size, 1);
    }
    return glyphBuffer;
}
