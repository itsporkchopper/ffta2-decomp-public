#include "types.h"
typedef struct { u64 s; u64 m; u64 a; } R;
extern R data_027e12d0;
s32 func_ov000_01ffe35c(s32 n){ R *r; u64 s; u64 x; if(n==0) return 0; r=&data_027e12d0; s = r->m*r->s + r->a; x = s >> 32; r->s = s; return ((s32)((x<<12)>>32) * n) >> 12; }
