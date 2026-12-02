#include "ram.h"

#include "gpu2d.h"
#include "window.h"

uint32_t ui_read32(uint32_t address) { return *(const uint32_t *)window_host(address, 4); }
uint16_t ui_read16(uint32_t address) { return *(const uint16_t *)window_host(address, 2); }
uint8_t ui_read8(uint32_t address) { return *(const uint8_t *)window_host(address, 1); }

int ui_in_main_ram(uint32_t address, unsigned int offset)
{
    return address >= 0x02000000 && address <= 0x02400000 - 4 - offset;
}

int ui_top_engine(void) { return gpu2d_top_engine(); }

const uint32_t ui_common_roots[] = {
    0x020deb14, /* UiTextPanel_HandleMessage */
    0x020def9c, /* UiTextPanel_HandleGroupMessage */
    0x020e34a4, /* UiWindow_HandleNumericWindowMessage */
    0x020e40bc, /* ResourceLoad_HandleMessage */
};
const int ui_common_root_count = sizeof ui_common_roots / sizeof *ui_common_roots;

int ui_roots_only(const uint32_t *allowed, int count, uint32_t required)
{
    enum { REGISTRY = 0x02130fc8, ROOTS = 0x1c };
    int found = !required;
    for (int i = 0; i < ROOTS; i++) {
        uint32_t object = ui_read32(REGISTRY + 4 * i);
        if (!ui_in_main_ram(object, 0x7c) || !(ui_read32(object + 0x78) & 4))
            continue;
        uint32_t handler = ui_read32(object) & ~1u;
        if (handler == required)
            found = 1;
        int known = 0;
        for (int k = 0; k < count && !known; k++)
            known = handler == allowed[k];
        for (int k = 0; k < ui_common_root_count && !known; k++)
            known = handler == ui_common_roots[k];
        if (!known)
            return 0;
    }
    return found;
}
