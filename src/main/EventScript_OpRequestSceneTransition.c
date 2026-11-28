#include "event_script_opcode.h"
typedef struct { u32 pad : 9; s32 f : 1; } B;
typedef struct { u8 b0, b1, b2, b3, b4, b5, b6, b7; u16 h8; u16 ha; } T;
typedef struct { u8 pad[0x42]; u8 b42; } W;
extern T *SaveData_GetSceneLoadParameters(void);
extern u8 SaveData_GetByteVariable(u32 a);
extern B *SaveData_GetSecondaryBlockThunk(void);
extern void Map_ResetSavedAnimationStates(void);
extern W *SaveData_GetMetadata(void);
extern void EventScript_SetSelectedMapId(u16 a);
extern void EventScript_SetSceneLoadParameters(u8 a, u8 b, u8 c, u8 d);
extern void EventScript_SetSceneTransitionState(s16 a);
s32 EventScript_OpRequestSceneTransition(EventScriptContext *self, u8 *opcodeCommand)
{
    u32 commandView = (u32)opcodeCommand;
    T *t;
    u16 id;
    u8 c;
    u8 hi;
    u8 w;
    u8 lo;
    t = SaveData_GetSceneLoadParameters();
    id = (u16)(((u8 *)commandView)[2] | (((u8 *)commandView)[3] << 8));
    lo = ((u8 *)commandView)[5] & 0xf;
    c = ((u8 *)commandView)[4];
    hi = (((u8 *)commandView)[5] >> 4) & 1;
    w = SaveData_GetByteVariable(0x16);
    if (SaveData_GetSecondaryBlockThunk()->f == 0) Map_ResetSavedAnimationStates();
    if (id == 0xffff) {
        if (SaveData_GetSecondaryBlockThunk()->f != 0) {
            id = t->ha;
            c = t->b5;
            hi = t->b4;
            lo = t->b7;
            w = t->b6;
        } else {
            id = t->h8;
            c = t->b1;
            hi = t->b0;
            lo = t->b3;
        }
        if (c == 0xff) {
            c = SaveData_GetMetadata()->b42;
            lo = 0;
            switch (c) {
            case 1: lo = 1; break;
            case 2: lo = 1; break;
            case 3: lo = 2; break;
            case 4: lo = 1; break;
            }
        }
    }
    EventScript_SetSelectedMapId(id);
    EventScript_SetSceneLoadParameters(c, lo, hi, w);
    EventScript_SetSceneTransitionState(1);
    return 0x1a;
}
