#ifndef PORT_RARE_CONSUMABLES_H
#define PORT_RARE_CONSUMABLES_H

#include <stdint.h>

static inline int is_shop_excluded_consumable(uint32_t item)
{
    /* ItemMenu_IsItemListed permanently excludes these consumables. */
    return (item >= 0x19f && item <= 0x1a0) || (item >= 0x1ab && item <= 0x1ae);
}

#endif
