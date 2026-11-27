#include "types.h"
extern s8 data_02129a68[];
void Wireless_RequestOverlayCommand(s32 r)
{
    if (data_02129a68[0] == 0) {
        data_02129a68[2] = -1;
        return;
    }
    if (data_02129a68[3] != 0) {
        data_02129a68[2] = -1;
    } else {
        data_02129a68[3] = r;
    }
}
