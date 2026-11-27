typedef struct { char pad[0xe]; signed char t; } N;
extern void func_02034d08(N *);
extern void func_02036d04(N *);
extern void func_02033e84(N *);
extern void func_0203728c(N *);
extern void func_02040c0c(N *);
extern void func_02041a5c(N *);
extern void Efx_ClearBg3Resource(N *);
extern void Mem_FreeAny(N *);

void Efx_DestroyResourceNode(N *n) {
    switch (n->t) {
    case 0x54: func_02034d08(n); break;
    case 0x52: func_02036d04(n); break;
    case 0x50: func_02033e84(n); break;
    case 0x51: func_0203728c(n); break;
    case 0x5b: func_02040c0c(n); break;
    case 0x5c: func_02041a5c(n); break;
    case 0x5d: Efx_ClearBg3Resource(n); break;
    case 0x53: case 0x55: case 0x57: case 0x5a: break;
    default: return;
    }
    Mem_FreeAny(n);
}
