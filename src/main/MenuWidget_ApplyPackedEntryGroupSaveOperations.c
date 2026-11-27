#include "types.h"
typedef struct { u32 a : 12; u32 c : 10; u32 d : 2; u32 e : 8; } B;
typedef struct { u8 p[0x10]; B b[4]; } O;
extern void SaveData_ApplyFlagAndByteVariableOperation(u16 a, u32 b, u16 c, u8 d, u8 e);
void MenuWidget_ApplyPackedEntryGroupSaveOperations(O *o, s32 flag)
{
    if (flag != 0) {
        SaveData_ApplyFlagAndByteVariableOperation(o->b[0].a, 1, o->b[0].c, o->b[0].d, o->b[0].e);
        SaveData_ApplyFlagAndByteVariableOperation(o->b[1].a, 1, o->b[1].c, o->b[1].d, o->b[1].e);
    } else {
        SaveData_ApplyFlagAndByteVariableOperation(o->b[2].a, 1, o->b[2].c, o->b[2].d, o->b[2].e);
        SaveData_ApplyFlagAndByteVariableOperation(o->b[3].a, 0, o->b[3].c, o->b[3].d, o->b[3].e);
    }
}
