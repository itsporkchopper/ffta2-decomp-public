typedef struct { char pad[0xe]; signed char t; } N;
extern void Efx_ReleaseMeshResourcePayloadThunk(N *);
extern void Efx_ReleaseTextureResourcePayloadThunk(N *);
extern void Efx_ReleaseSpriteResourcePayloadThunk(N *);
extern void Efx_ReleaseSpriteSequenceResourcePayloadThunk(N *);
extern void Color_ReleaseTransferResourcePayloadThunk(N *);
extern void Efx_ReleaseOamSpriteResourcePayloadThunk(N *);
extern void Efx_ClearBg3Resource(N *);
extern void Mem_FreeAny(N *);

void Efx_DestroyResourceNode(N *n) {
    switch (n->t) {
    case 0x54: Efx_ReleaseMeshResourcePayloadThunk(n); break;
    case 0x52: Efx_ReleaseTextureResourcePayloadThunk(n); break;
    case 0x50: Efx_ReleaseSpriteResourcePayloadThunk(n); break;
    case 0x51: Efx_ReleaseSpriteSequenceResourcePayloadThunk(n); break;
    case 0x5b: Color_ReleaseTransferResourcePayloadThunk(n); break;
    case 0x5c: Efx_ReleaseOamSpriteResourcePayloadThunk(n); break;
    case 0x5d: Efx_ClearBg3Resource(n); break;
    case 0x53: case 0x55: case 0x57: case 0x5a: break;
    default: return;
    }
    Mem_FreeAny(n);
}
