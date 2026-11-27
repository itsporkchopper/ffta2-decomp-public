#include "types.h"
typedef struct { u32 p0[7]; void (*f1c)(); } S;
extern s32 func_02097a24(void);
extern void Battle_AreResourceAndActorQueuesEmpty();
s32 func_0209ecb8(S *s) {
 if (func_02097a24() != 0) { s->f1c = Battle_AreResourceAndActorQueuesEmpty; return 0x15; }
 return 0x10;
}
