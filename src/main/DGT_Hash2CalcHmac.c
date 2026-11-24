#include "types.h"

typedef struct {
    u32 w0, w1;
    void *p1, *p2;
    void *init, *upd, *fin;
} S;

extern S gDgtHash2HmacDescriptorTemplates;
extern void DGT_Hash2Reset(void);
extern void DGT_Hash2SetSource(void);
extern void DGT_Hash2GetDigest(void);
extern void Dgt_ComputeHmac(u32, u32, u32, u32, u32, S *);

void DGT_Hash2CalcHmac(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u8 ctx[0x68];
    u8 digest[0x14];
    S s = gDgtHash2HmacDescriptorTemplates;

    s.p1 = ctx;
    s.p2 = digest;
    s.init = (void *)DGT_Hash2Reset;
    s.upd = (void *)DGT_Hash2SetSource;
    s.fin = (void *)DGT_Hash2GetDigest;
    Dgt_ComputeHmac(a, b, c, d, e, &s);
}
