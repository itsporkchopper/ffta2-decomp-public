#include "types.h"
typedef struct { u64 s; u64 m; u64 a; } R;
extern R gRandLcgState;
s32 Rand_NextBelowForEffects(s32 n){ R *r; u64 s; u64 x; if(n==0) return 0; r=&gRandLcgState; s = r->m*r->s + r->a; x = s >> 32; r->s = s; return ((s32)((x<<12)>>32) * n) >> 12; }
