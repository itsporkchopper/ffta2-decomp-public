#include "types.h"

extern struct { u8 pad[0xa]; u8 fa; u8 fb; } data_0212ee1e;
extern s32 func_020894c8(void);
extern void func_020894b8(s32);
extern s32 Map_IsInitialized(void);
extern void func_02088a54(void);
extern s32 func_02088ac0(void);
extern void func_02088b00(void);
extern s32 FileEntry_AreAllDone(void);
extern void func_02020070(s32);
extern void func_02088b30(void);
extern s32 func_0208f268(void);
extern s32 func_020917ec(void);
extern s32 SystemData_GetTable(s32);
extern void SystemData_LoadTable(s32, s32);
extern s32 SystemData_PollLoads(void);
extern void func_020f5514(s32, s32);
extern s32 func_020cb248(s32);
extern s32 func_020cb288(s32);
extern void func_02093a8c(s32, s32, s32);
extern void func_0209180c(void);
extern void EventScript_Enqueue(void);
extern void SystemData_FreeTable(s32);
extern s32 func_0206f084(void);
extern void func_020891c4(void);
extern void func_0206f810(void);
extern void MapCursor_DisableGlobal(void);
extern void Map_ReleaseContext(void);
extern void Sound_UnloadCommonBanks(s32);
extern void Sound_RequestCommonBanks(s32);
extern s32 Map_IsContextMissing(void);
extern s32 Sound_FinishCommonBankLoads(s32);

s32 func_02088b58(void)
{
    s32 a, b, h;
    switch (func_020894c8()) {
    case 1:
        if (Map_IsInitialized() != 0) {
            func_02088a54();
            func_020894b8(2);
        }
        break;
    case 2:
        if (func_02088ac0() != 0) {
            func_02088b00();
            func_020894b8(3);
        }
        break;
    case 3:
        if (FileEntry_AreAllDone() != 0) {
            func_02020070(0x800);
            func_020894b8(0);
        }
        break;
    case 4:
        func_02088b30();
        func_020894b8(5);
        break;
    case 5:
        if (func_0208f268() != 0) {
            func_020894b8(0);
        }
        break;
    case 7:
        if (func_020917ec() != 0) {
            if (SystemData_GetTable(10) == 0) {
                SystemData_LoadTable(10, 10 - 0xb);
                data_0212ee1e.fb = 1;
            }
            if (SystemData_GetTable(11) == 0) {
                SystemData_LoadTable(11, 11 - 0xc);
                data_0212ee1e.fa = 1;
            }
            func_020894b8(8);
        } else {
            func_020894b8(6);
        }
        break;
    case 8:
        if (SystemData_PollLoads() != 0) {
            h = func_020917ec();
            func_020f5514(h, 1);
            a = func_020cb248(h);
            b = func_020cb288(h);
            func_02093a8c(h, a, b);
            func_0209180c();
            EventScript_Enqueue();
            if (data_0212ee1e.fb != 0) {
                SystemData_FreeTable(10);
                data_0212ee1e.fb = 0;
            }
            if (data_0212ee1e.fa != 0) {
                SystemData_FreeTable(11);
                data_0212ee1e.fa = 0;
            }
            func_020894b8(6);
        }
        break;
    case 6:
        if (FileEntry_AreAllDone() != 0) {
            if (func_0206f084() != 0) {
                func_02020070(0x800);
                func_020891c4();
                func_0206f810();
                MapCursor_DisableGlobal();
                Map_ReleaseContext();
                Sound_UnloadCommonBanks(10);
                Sound_RequestCommonBanks(4);
                func_020894b8(0xb);
            }
        }
        break;
    case 11:
        if (Map_IsContextMissing() != 0) {
            if (Sound_FinishCommonBankLoads(4) != 0) {
                func_020894b8(0xc);
                return 3;
            }
        }
        break;
    }
    return 2;
}
