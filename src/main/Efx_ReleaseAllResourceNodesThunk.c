extern void Efx_ReleaseAllResourceNodes(void);

void Efx_ReleaseAllResourceNodesThunk(void) {
    Efx_ReleaseAllResourceNodes();
}
