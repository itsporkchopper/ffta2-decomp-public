extern void Efx_ClearSpriteSequenceResourcePayload(void);

void Efx_ReleaseSpriteSequenceResourcePayloadThunk(void) {
    Efx_ClearSpriteSequenceResourcePayload();
}
