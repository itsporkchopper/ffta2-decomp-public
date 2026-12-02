/* Function references (DS addresses) to native functions, through the
 * table tools/native/functions.py generates. Where several overlays share
 * an address, the loaded one's function (overlays.c, Phase 2); until then
 * the first entry. */
#include <stdio.h>
#include <stdlib.h>

#include "khdays_references.h"
#include "ds_functions.h"

/* the overlays' code as the ROM holds it (functions_init), to tell which
 * one is in RAM where several share an address: the one whose bytes are there */
#include <string.h>
#include "card.h"
#include "window.h"

#define MAX_OVERLAYS 64
static struct { unsigned int ram, size; const unsigned char *code; } overlays[MAX_OVERLAYS];

void functions_init(void)
{
    unsigned int rom_size;
    const unsigned char *rom = card_rom(&rom_size);
    unsigned int ovt, ovt_size, fat;
    memcpy(&ovt, rom + 0x50, 4);
    memcpy(&ovt_size, rom + 0x54, 4);
    memcpy(&fat, rom + 0x48, 4);
    for (unsigned int o = 0; o + 32 <= ovt_size; o += 32) {
        unsigned int e[8], start;
        memcpy(e, rom + ovt + o, 32);
        if (e[0] >= MAX_OVERLAYS)
            continue;
        memcpy(&start, rom + fat + 8 * e[6], 4);
        overlays[e[0]].ram = e[1];
        overlays[e[0]].size = e[2];
        overlays[e[0]].code = start < rom_size ? rom + start : 0;
    }
}

/* whether overlay `module`'s code is what RAM holds at `address` */
static int overlay_present(int module, unsigned int address)
{
    if (module < 0 || module >= MAX_OVERLAYS || !overlays[module].code)
        return module < 0;
    unsigned int off = address - overlays[module].ram, n = 32;
    if (off >= overlays[module].size)
        return 0;
    if (off + n > overlays[module].size)
        n = overlays[module].size - off;
    return memcmp(window_host(address, n), overlays[module].code + off, n) == 0;
}

khdays_function_pointer khdays_function(khdays_ref reference)
{
    unsigned int want = reference & ~1u;
    unsigned int lo = 0, hi = khdays_ds_function_count;
    while (lo < hi) {
        unsigned int mid = (lo + hi) / 2;
        if ((khdays_ds_functions[mid].address & ~1u) < want)
            lo = mid + 1;
        else
            hi = mid;
    }
    const struct khdays_ds_function *pick = 0, *first = 0;
    for (unsigned int i = lo; i < khdays_ds_function_count && (khdays_ds_functions[i].address & ~1u) == want; i++) {
        const struct khdays_ds_function *e = &khdays_ds_functions[i];
        if (!first)
            first = e;
        if (overlay_present(e->module, want)) {
            pick = e;
            break;
        }
    }
    if (!pick && first && first->module < 0)
        pick = first;
    if (!pick && first) {
        fprintf(stderr, "khdays_function: 0x%08x is in no loaded overlay (%s)\n", reference, first->name);
        abort();
    }
    if (!pick || !pick->native) {
        fprintf(stderr, "khdays_function: no native function at 0x%08x%s%s\n", reference,
                pick ? " " : "", pick ? pick->name : "");
        abort();
    }
    return pick->native;
}
