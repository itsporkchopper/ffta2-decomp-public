typedef struct { char pad[0xe]; signed char t; } N;
extern int func_02034e48(N *);
extern int Efx_ReadTextureResourcePayload(N *);
extern int func_02033f08(N *);
extern int func_020372e4(N *);
extern int func_02040c88(N *);
extern int func_02041af8(N *);
extern int Efx_ReadBg3ResourcePayload(N *);

int func_02036be4(N *n, int r) {
    switch (n->t) {
    case 0x54: r = func_02034e48(n); break;
    case 0x52: r = Efx_ReadTextureResourcePayload(n); break;
    case 0x50: r = func_02033f08(n); break;
    case 0x51: r = func_020372e4(n); break;
    case 0x5b: r = func_02040c88(n); break;
    case 0x5c: r = func_02041af8(n); break;
    case 0x5d: r = Efx_ReadBg3ResourcePayload(n); break;
    default: break;
    }
    return r;
}
