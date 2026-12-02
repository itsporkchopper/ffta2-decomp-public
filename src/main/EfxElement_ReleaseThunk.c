#include "efx_node.h"
extern void EfxElement_Release(EfxElement *element, EfxNode *node);
void EfxElement_ReleaseThunk(EfxElement *element, EfxNode *node) { EfxElement_Release(element, node); }
