#include "types.h"

extern u8 *SaveData_GetMetadata(void);
extern u8 *func_02091a8c(void);
extern u8 *func_02091b10(void);
extern u8 *func_02096ef0(s32 a);
extern u8 *func_020978ac(u8 *a);
extern u8 *Msg_GetString(u32 a, s32 b, s32 c);
extern void func_020fa74c(void *a, void *b);
extern void func_0204b3c0(void *a, void *b);
extern u8 data_02131cbc[], data_02131bb2[], data_02131bb0[], data_02131ba6[], data_02131ba4[];
extern u8 data_02131ba2[], data_02131ba0[], data_02131b86[], data_02131b84[];
extern u8 data_02131cd6[], data_02131cd4[];
extern u8 data_02131bac[], data_02131ba8[], data_02131b9c[], data_02131b98[], data_02131b94[];
extern u8 data_02131b90[], data_02131b8c[], data_02131b88[], data_02131cd8[], data_02131cd0[], data_02131ccc[];
extern u8 data_02131cc8[], data_02131c90[], data_02131cc4[], data_02131cc0[], data_02131c7c[];

u8 *func_020fa2ac(u32 id, s32 arg)
{
    switch (id) {
    default:
        return SaveData_GetMetadata() + 0x2c;
    case 0:
        return SaveData_GetMetadata() + 0x2c;
    case 1:
        return SaveData_GetMetadata() + 0x18;
    case 2:
        return func_02096ef0(1);
    case 3:
        return func_02096ef0(0);
    case 18:
        return Msg_GetString(*(u16 *)data_02131cbc, 0, arg);
    case 45:
        return Msg_GetString((u16)((s32)func_02091a8c() + 0x2ee0), 0, 0);
    case 19:
    case 25:
    case 29:
        return func_020978ac(func_02091a8c());
    case 20:
    case 21:
    case 22:
    case 23:
        return Msg_GetString((u16)((s32)func_02091a8c() + 0x2af8), 0, arg);
    case 24:
        return Msg_GetString((u16)((s32)func_02091a8c() + 0x3e8), 0, arg);
    case 26:
        return func_020978ac(func_02091b10());
    case 34:
        return Msg_GetString((u16)((s32)func_02091a8c() + 0xbb8), 0, arg);
    case 35:
        return Msg_GetString((u16)((s32)func_02091b10() + 0xbb8), 0, arg);
    case 40:
        return Msg_GetString((u16)(s32)func_02091a8c(), 0, arg);
    case 4:
        return Msg_GetString(*(u16 *)data_02131bb2, 0, arg);
    case 5:
        func_020fa74c(data_02131bac, data_02131c7c);
        return data_02131c7c;
    case 6:
        return Msg_GetString(*(u16 *)data_02131bb0, 0, arg);
    case 7:
        func_020fa74c(data_02131ba8, data_02131c7c);
        return data_02131c7c;
    case 8:
        return Msg_GetString(*(u16 *)data_02131ba6, 0, arg);
    case 9:
        func_020fa74c(data_02131b9c, data_02131c7c);
        return data_02131c7c;
    case 10:
        return Msg_GetString(*(u16 *)data_02131ba4, 0, arg);
    case 11:
        func_020fa74c(data_02131b98, data_02131c7c);
        return data_02131c7c;
    case 41:
        return Msg_GetString(*(u16 *)data_02131ba2, 0, arg);
    case 42:
        func_020fa74c(data_02131b94, data_02131c7c);
        return data_02131c7c;
    case 43:
        return Msg_GetString(*(u16 *)data_02131ba0, 0, arg);
    case 44:
        func_020fa74c(data_02131b90, data_02131c7c);
        return data_02131c7c;
    case 12:
        func_020fa74c(data_02131b8c, data_02131c7c);
        return data_02131c7c;
    case 37:
        func_020fa74c(data_02131b88, data_02131c7c);
        return data_02131c7c;
    case 17:
        return Msg_GetString(*(u16 *)data_02131b86, 0, arg);
    case 36:
        return Msg_GetString(*(u16 *)data_02131b84, 0, arg);
    case 13:
        return Msg_GetString(*(u16 *)data_02131cd6, 0, 0);
    case 14:
    case 31:
        func_020fa74c(data_02131cd8, data_02131c7c);
        return data_02131c7c;
    case 15:
        return Msg_GetString(*(u16 *)data_02131cd4, 0, 0);
    case 16:
        func_020fa74c(data_02131cd0, data_02131c7c);
        return data_02131c7c;
    case 27:
        func_020fa74c(data_02131ccc, data_02131c7c);
        return data_02131c7c;
    case 28:
        func_020fa74c(data_02131cc8, data_02131c90);
        return data_02131c90;
    case 32:
        return Msg_GetString((u16)*(u32 *)data_02131cc4, 0, 0);
    case 33:
        func_0204b3c0(data_02131c7c, Msg_GetString((u16)*(u32 *)data_02131cc0, 0, 0));
        return data_02131c7c;
    }
}
