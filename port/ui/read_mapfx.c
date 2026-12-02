#include "read_mapfx.h"

#include <stdint.h>
#include <string.h>

#include "ram.h"

/* include/world_map_state.h (WST) and include/efx_*.h:
 *   MAP = gWorldMap (ov003 0x0213f0a0); slots WorldMapEffectSlot (0x58):
 *   +0 active, +4 / +8 position fx12, +0x10 effect handle, +0x50 playing
 *   and drawn, +0x54 horizontal multiplier;
 *   the handle table gEfxCommonFirstHandleKey (0x02127d0c): 32 entries
 *   {handle, -, instance, -} up to the first handle 0
 *   (EfxCommon_FindHandleEntry.c);
 *   the instance's node context at +0x88 (EfxInstanceResourceRuntime.c:223),
 *   its node list head at +0x8c (EfxNodeContext +4); node +4 next, +0xf8
 *   the active elements (EfxNode_DrawElements.c:9); element +0 kind (2 =
 *   sprite), +0x10 its resource, +0x18 next, +0x28 evaluation index,
 *   +0x238 draw position, +0x258 frame index offset, +0x259 the sequence
 *   playback state (include/efx_element.h:152-160); element resource +0x12c flags (bit 3
 *   loop, bit 11 the frame from the tick), +0x130 sprite, +0x131 sequence
 *   (include/efx_element_resource.h). */
enum {
    WORLD_MAP = 0x0213f0a0, HANDLES = 0x02127d0c, HANDLE_COUNT = 32,
    MAP_SIZE = 0x8dc4, SLOT_SIZE = 0x58, NODE_SIZE = 0x13c, ELEMENT_SIZE = 0x260,
    WALK = 64,
};

static uint32_t instance_of(uint32_t handle)
{
    for (int i = 0; i < HANDLE_COUNT; i++) {
        uint32_t e = HANDLES + 16 * (uint32_t)i;
        uint32_t h = ui_read32(e);
        if (h == 0)
            break;
        if (h == handle)
            return ui_read32(e + 8);
    }
    return 0;
}

static uint32_t seen[2 + 16 + 16 + 32];
static int nseen;

static int read_slot(uint32_t slot, MapFxKind kind, MapSprite *out, int n, int max)
{
    if (!ui_in_main_ram(slot, SLOT_SIZE) || !ui_read16(slot) || !ui_read32(slot + 0x50))
        return n;
    /* a slot listed twice (in the area view the marker is area slot 0,
     * travel fixture frame 4200) is drawn once */
    for (int i = 0; i < nseen; i++)
        if (seen[i] == slot)
            return n;
    if (nseen < (int)(sizeof seen / sizeof *seen))
        seen[nseen++] = slot;
    uint32_t handle = ui_read32(slot + 0x10), instance = handle ? instance_of(handle) : 0;
    if (!ui_in_main_ram(instance, 0x90))
        return n;
    uint32_t node = ui_read32(instance + 0x8c);
    for (int i = 0; ui_in_main_ram(node, NODE_SIZE) && i < WALK; i++, node = ui_read32(node + 4)) {
        uint32_t element = ui_read32(node + 0xf8);
        for (int k = 0; ui_in_main_ram(element, ELEMENT_SIZE) && k < WALK && n < max; k++, element = ui_read32(element + 0x18)) {
            uint32_t resource = ui_read32(element + 0x10);
            if (ui_read8(element) != 2 || !ui_in_main_ram(resource, 0x134) || !ui_read8(resource + 0x130))
                continue;
            MapSprite *s = &out[n++];
            memset(s, 0, sizeof *s);
            s->kind = kind;
            s->x = (int32_t)ui_read32(slot + 4) >> 12;
            s->y = (int32_t)ui_read32(slot + 8) >> 12;
            s->dx = (int32_t)ui_read32(element + 0x238);
            s->dy = (int32_t)ui_read32(element + 0x23c);
            s->sprite = ui_read8(resource + 0x130);
            s->sequence = ui_read8(resource + 0x131);
            for (int b = 0; b < 4; b++)
                s->playback[b] = ui_read8(element + 0x259 + (uint32_t)b);
            int flags = ui_read16(resource + 0x12c), from_tick = (flags >> 11) & 1, offset = ui_read8(element + 0x258);
            s->loop = (flags >> 3) & 1;
            s->frame = (from_tick ? (int)(ui_read32(element + 0x28) >> 1) : 0) + (offset != 0xff ? offset : 0);
            s->mirror = (int32_t)ui_read32(slot + 0x54) < 0;
        }
    }
    return n;
}

int mapfx_read(int area, MapSprite *out, int max)
{
    uint32_t map = ui_read32(WORLD_MAP);
    if (!ui_in_main_ram(map, MAP_SIZE))
        return 0;
    int n = 0;
    nseen = 0;
    if (area) {
        for (int i = 0; i < 16; i++)
            n = read_slot(ui_read32(map + 0x1c4 + 4 * (uint32_t)i), MAPFX_NODE, out, n, max);
        for (int i = 0; i < 16; i++)
            n = read_slot(ui_read32(map + 0x204 + 4 * (uint32_t)i), MAPFX_NODE_STATE, out, n, max);
    } else {
        int count = (int)ui_read32(map + 0x2d4);
        for (int i = 0; i < count && i < 32; i++)
            n = read_slot(ui_read32(map + 0x254 + 4 * (uint32_t)i), MAPFX_PLACE, out, n, max);
    }
    n = read_slot(ui_read32(map + 0x1c0), MAPFX_MARKER, out, n, max);
    n = read_slot(ui_read32(map + 0x1bc), MAPFX_CURSOR, out, n, max);
    return n;
}
