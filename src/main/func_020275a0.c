#include "types.h"

typedef struct A { u8 type; u8 pad1[7]; struct A *next; struct A *prev; } A;
extern A *data_021289e0[4];
extern void *data_021289d8;
extern void *data_02128f1c;
extern void *data_02128f34;
extern void *data_02128b64;
extern void *data_02128b84;
extern void *data_02128b74;
extern void func_02036774(void);
extern void func_020388bc(void);
extern void func_02028df0(void);
extern void func_0202f3f4(void);
extern void func_0202bbf4(void);
extern void func_020277c8(A *n);
extern void func_02030454(A *n);

void func_020275a0(A *n)
{
    if (n == 0) return;
    if (n->prev != 0) {
        n->prev->next = n->next;
    } else {
        data_021289e0[n->type] = n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    data_021289d8 = n;
    data_02128f1c = (u8 *)n + 0x10;
    func_02036774();
    data_02128f34 = (u8 *)n + 0x1c;
    func_020388bc();
    data_02128b64 = (u8 *)n + 0x220;
    func_02028df0();
    data_02128b84 = (u8 *)n + 0x224;
    func_0202f3f4();
    data_02128b74 = (u8 *)n + 0x228;
    func_0202bbf4();
    func_020277c8(n);
    func_02030454(n);
}
