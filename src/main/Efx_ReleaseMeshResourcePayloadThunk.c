extern void Efx_ClearMeshResourcePayload();
void Efx_ReleaseMeshResourcePayloadThunk(void *meshResource) {
    Efx_ClearMeshResourcePayload(meshResource);
}
