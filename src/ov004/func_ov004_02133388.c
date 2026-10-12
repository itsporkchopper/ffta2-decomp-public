#include "types.h"
typedef struct Node Node;
struct Node { Node *next; u32 pad4; u32 used; u32 kind; u8 *obj; };
typedef struct { u8 pad[0x90]; Node *list; Node *head94; Node *head; } Ctx;
extern Node *func_020415ec(Node *l, void *k);
extern BOOL func_ov004_0213314c(u8 *a, Ctx *c, Node *n);
extern BOOL func_0203ebf4(u8 *o);
extern BOOL func_0203ec1c(u8 *o);
void func_ov004_02133388(u8 *a, Ctx *c) {
    Node *n = c->list;
    Node *next;
    goto cond;
body:
    next = n->next;
    switch (n->kind) {
    case 0:
        if (func_ov004_0213314c(a, c, n) == 0) return;
        break;
    case 1:
        if (c->head != 0) {
            if (func_0203ebf4(c->head->obj) != 0) {
                *(u32 *)(c->head->obj + 0x144) &= ~0x400;
            }
            if (func_0203ec1c(c->head->obj) == 0) return;
        }
        break;
    }
    n->used = 0;
    c->list = func_020415ec(c->list, n);
    n = next;
cond:
    if (n != 0) goto body;
}
