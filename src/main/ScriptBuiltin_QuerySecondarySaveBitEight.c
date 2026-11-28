#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
typedef struct { u32 pad : 8; u32 f : 1; } B;
extern B *SaveData_GetSecondaryBlockThunk(void);
s32 ScriptBuiltin_QuerySecondarySaveBitEight(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = SaveData_GetSecondaryBlockThunk()->f;
    return 2;
}
