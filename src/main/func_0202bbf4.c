#include "types.h"

extern void func_02030454(void *p);
extern void func_0202bc64(void);

typedef struct { u8 pad0[2]; u8 f2_0 : 1; u8 f2_1 : 1; u8 f2_2 : 1; u8 pad2 : 5; u8 flag : 1; u8 pad1[0x23c]; void *h240; } A;
typedef struct { void *tab; } G;
extern A *data_021289d8;
extern G *data_02128b74;

void func_0202bbf4(void)
{
    if (data_021289d8->flag) {
        if (!data_021289d8->f2_2) {
            if (data_021289d8->h240 != 0) {
                func_02030454(data_021289d8->h240);
            }
        }
        data_021289d8->h240 = 0;
    } else {
        func_0202bc64();
    }
    func_02030454(data_02128b74->tab);
}
