#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 b7c;
    u8 pad7d[3];
    void *f80;
} O;

typedef struct {
    u32 f0;
    u32 f4;
} Msg;

typedef struct { u32 pad[3]; void *fc; } G1;

extern G1 gUiWindows;
extern const u8 gUiWindowSavedCounterLoadDescriptor[];

extern void *ResourceLoad_Start(const void *a, s32 b, void *c);
extern void ResourceLoad_RequestDestroy(void *p);
extern void UiObj_RequestDestroy(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);
extern s32 SaveData_SetCounterAdjustmentRecordId(u32 v);
extern void *SystemData_GetAdjustmentRecord(u32 v);
extern void UiWindow_ApplySavedCounterAdjustment(void *p, u32 i);

u32 UiWindow_HandleSavedCounterAdjustmentMessage(O *o, Msg *m)
{
    switch (m->f0) {
    case 1:
        o->b7c = m->f4;
        o->f80 = ResourceLoad_Start(gUiWindowSavedCounterLoadDescriptor, 1, o);
        gUiWindows.fc = o;
        break;
    case 7:
        if (SaveData_SetCounterAdjustmentRecordId(o->b7c) != 0) {
            void *p = SystemData_GetAdjustmentRecord(o->b7c);
            u8 i = 0;
            goto cond;
        body:
            UiWindow_ApplySavedCounterAdjustment(p, i);
            i++;
        cond:
            if (i < 4) goto body;
        }
        UiObj_RequestDestroy(o);
        break;
    case 2:
        if (o->f80 != 0) {
            ResourceLoad_RequestDestroy(o->f80);
            o->f80 = 0;
        }
        gUiWindows.fc = 0;
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
