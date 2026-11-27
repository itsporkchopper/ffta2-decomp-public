typedef struct { char pad[0xe]; signed char t; } N;
extern int Efx_ReadMeshResourcePayload(N *);
extern int Efx_ReadTextureResourcePayload(N *);
extern int Efx_ReadSpriteResourcePayload(N *);
extern int Efx_ReadSpriteSequenceResourcePayload(N *);
extern int Color_ReadTransferResourcePayload(N *);
extern int Efx_ReadOamSpriteResourcePayload(N *);
extern int Efx_ReadBg3ResourcePayload(N *);

int Efx_ReadResourcePayloadByKind(N *n, int r) {
    switch (n->t) {
    case 0x54: r = Efx_ReadMeshResourcePayload(n); break;
    case 0x52: r = Efx_ReadTextureResourcePayload(n); break;
    case 0x50: r = Efx_ReadSpriteResourcePayload(n); break;
    case 0x51: r = Efx_ReadSpriteSequenceResourcePayload(n); break;
    case 0x5b: r = Color_ReadTransferResourcePayload(n); break;
    case 0x5c: r = Efx_ReadOamSpriteResourcePayload(n); break;
    case 0x5d: r = Efx_ReadBg3ResourcePayload(n); break;
    default: break;
    }
    return r;
}
