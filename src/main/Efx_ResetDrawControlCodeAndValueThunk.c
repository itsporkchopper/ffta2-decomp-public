#include "types.h"

extern void Efx_ResetDrawControlCodeAndValue(void);

void Efx_ResetDrawControlCodeAndValueThunk(void)
{
    Efx_ResetDrawControlCodeAndValue();
}
