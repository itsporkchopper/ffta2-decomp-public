extern void Efx_ClearMeshResourcePayload();
void Efx_ReleaseMeshResourcePayloadThunk(void *p) {
    Efx_ClearMeshResourcePayload(p);
}
