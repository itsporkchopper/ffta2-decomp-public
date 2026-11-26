#include "types.h"

extern void Efx_ClearSequenceContexts(void);

void Efx_ClearCurrentSequenceContexts(void)
{
    Efx_ClearSequenceContexts();
}
