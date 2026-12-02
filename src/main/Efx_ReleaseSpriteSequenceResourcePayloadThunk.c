struct EfxSpriteSequenceReleaseView;
extern void Efx_ClearSpriteSequenceResourcePayload(struct EfxSpriteSequenceReleaseView *sequenceResource);

void Efx_ReleaseSpriteSequenceResourcePayloadThunk(struct EfxSpriteSequenceReleaseView *sequenceResource)
{
    Efx_ClearSpriteSequenceResourcePayload(sequenceResource);
}
