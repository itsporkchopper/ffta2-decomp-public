#include "types.h"

extern void func_02030454(void *p);
extern void func_02028e50(void);

typedef struct { u32 f0 : 8; } B;
typedef struct { u8 pad0[3]; u8 flag : 1; u8 pad1[0x240]; void *h244; } A;
typedef struct { void *tab; } G;
extern A *data_021289d8;
extern G *data_02128b64;

void func_02028df0(void)
{
    if (data_021289d8->flag) {
        if (data_021289d8->h244 != 0) {
            func_02030454(data_021289d8->h244);
            data_021289d8->h244 = 0;
        }
    } else {
        func_02028e50();
    }
    func_02030454(data_02128b64->tab);
}
