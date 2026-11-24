#include "types.h"
typedef struct { u8 pad[0x832]; u16 f; } O;
void Obj_SetChoiceIndicatorsVisible(O *o, s32 v) { switch (v) { default: o->f = 1; break; case 0: o->f = 0; } }
