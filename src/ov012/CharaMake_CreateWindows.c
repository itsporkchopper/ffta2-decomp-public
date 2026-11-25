#include "types.h"

typedef struct { s32 k; s32 f4; s32 f8; s32 fc; void *f10; void *f14; } A;
typedef struct { s32 z; u32 v; A *a; } B;

extern void CharaMake_HandleSharedImageWindowMessage(void);
extern void CharaMake_HandleChoiceStepWindowMessage(void);
extern void CharaMake_UpdateChoiceRowImages(void);
extern void CharaMake_HandleChoiceListWindowMessage(void);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 UiObj_Create(s32, s32, void *, void *);
extern void UiObj_ShowTree(u32);

void CharaMake_CreateWindows(u32 *self) {
    B b;
    A a;
    MI_CpuFill8(&a, 0, 0x18);
    b.z = 0;
    b.v = self[0];
    b.a = &a;
    a.f14 = self;
    a.k = 1;
    a.f4 = 0;
    a.f8 = -1;
    self[1] = UiObj_Create(0, 0x88, CharaMake_HandleSharedImageWindowMessage, &b);
    a.k = 2;
    a.f8 = -1;
    self[2] = UiObj_Create(0, 0x88, CharaMake_HandleChoiceStepWindowMessage, &b);
    a.k = 3;
    a.f4 = 0;
    a.f8 = -1;
    self[3] = UiObj_Create(0, 0x88, CharaMake_HandleSharedImageWindowMessage, &b);
    a.k = 4;
    a.fc = 0;
    a.f10 = CharaMake_UpdateChoiceRowImages;
    a.f4 = -1;
    a.f8 = -1;
    self[4] = UiObj_Create(0, 0x1c8, CharaMake_HandleChoiceListWindowMessage, &b);
    a.k = 6;
    a.f4 = 0;
    a.f8 = 0xc;
    self[6] = UiObj_Create(0, 0x88, CharaMake_HandleSharedImageWindowMessage, &b);
    UiObj_ShowTree(self[1]);
    UiObj_ShowTree(self[2]);
    UiObj_ShowTree(self[3]);
    UiObj_ShowTree(self[4]);
}
