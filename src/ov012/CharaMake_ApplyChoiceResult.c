#include "types.h"

extern const u16 data_ov012_0213745c[];
extern const u16 data_ov012_0213745e[];
extern void UiObj_ShowTree(u32);
extern u8 *CharaMake_GetChoiceResultData(s32);
extern void func_020bd3a0(u32);
extern void func_020bd3c0(u32);
extern void func_020bd3e0(u32);
extern void func_020bd400(u32);
extern void SaveData_SetFlag(u32, s32);

#pragma opt_propagation off
void CharaMake_ApplyChoiceResult(u8 *self) {
    s32 key;
    s32 i;
    s32 z;
    u8 *resultRecord;
    u16 firstMessageId, secondMessageId;
    z = 0;
    *(u32 *)(self + 0x14) = *(u32 *)(self + 0x18);
    *(u32 *)(self + 0x18) = z;
    UiObj_ShowTree(*(u32 *)(self + 0x14));
    firstMessageId = data_ov012_0213745c[self[0x24] * 2];
    secondMessageId = data_ov012_0213745e[self[0x24] * 2];
    *(u16 *)(self + 0x1c) = firstMessageId;
    *(u16 *)(self + 0x1e) = secondMessageId;
    *(u16 *)(self + 0x20) = 0xffff;
    key = z + self[0x22] * 100;
    key += self[0x23] * 10;
    key += self[0x24];
    i = 0;
    goto cond;
body:
    resultRecord = CharaMake_GetChoiceResultData(i);
    if (resultRecord[0] == key) {
        func_020bd3a0(resultRecord[3]);
        func_020bd3c0(resultRecord[4]);
        func_020bd3e0(resultRecord[1]);
        func_020bd400(resultRecord[2]);
        if (*(u16 *)(resultRecord + 6) != 0) SaveData_SetFlag(*(u16 *)(resultRecord + 6), 1);
        if (*(u16 *)(resultRecord + 8) != 0) SaveData_SetFlag(*(u16 *)(resultRecord + 8), 1);
        if (*(u16 *)(resultRecord + 0xa) != 0) SaveData_SetFlag(*(u16 *)(resultRecord + 0xa), 1);
        if (*(u16 *)(resultRecord + 0xc) != 0) SaveData_SetFlag(*(u16 *)(resultRecord + 0xc), 1);
        if (*(u16 *)(resultRecord + 0xe) != 0) SaveData_SetFlag(*(u16 *)(resultRecord + 0xe), 1);
        return;
    }
    i++;
cond:
    if (i < 0x1b) goto body;
}
