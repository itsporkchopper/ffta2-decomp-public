#include "types.h"

extern void *data_0212f28c;
extern void *data_0212f280;
extern void func_020dff30(s32);
extern void UiResource_FreeLoadedData(void *);
extern void func_02088864(void);

void func_ov011_02142e90(void) {
    func_020dff30(0);
    UiResource_FreeLoadedData(data_0212f28c);
    data_0212f28c = 0;
    UiResource_FreeLoadedData(data_0212f280);
    data_0212f280 = 0;
    func_02088864();
}
