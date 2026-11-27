#include "types.h"
void Obj_SetChoiceFlags(u8 *o, s32 i, u8 v) { (o + i)[0x79c] = v; }
