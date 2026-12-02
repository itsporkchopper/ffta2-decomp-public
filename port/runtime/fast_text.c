#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern void (*khdays_route_Obj_BuildWindowTextPage)(khdays_ref, khdays_ref, khdays_ref, uint32_t, int, int);
extern void khdays_impl_Obj_BuildWindowTextPage(khdays_ref window, khdays_ref state, khdays_ref text,
                                               uint32_t length, int initialize, int use_heap);
extern khdays_ref SaveData_GetMenuOptionFlags(void);

enum { SLOW_TEXT_OPTION = 1u << 1 };

static void build_fast_text_page(khdays_ref window, khdays_ref state, khdays_ref text,
                                 uint32_t length, int initialize, int use_heap)
{
    khdays_ref options_address = SaveData_GetMenuOptionFlags();
    uint32_t *options = options_address >= MAIN_RAM ? window_host(options_address, sizeof(*options)) : NULL;
    uint32_t slow_text = options ? *options & SLOW_TEXT_OPTION : 0;
    if (slow_text)
        *options &= ~SLOW_TEXT_OPTION;
    /* Page construction is synchronous. Stock parsing and page waits keep their normal behavior. */
    khdays_impl_Obj_BuildWindowTextPage(window, state, text, length, initialize, use_heap);
    if (slow_text)
        *options |= slow_text;
}

void gameplay_install_fast_text(void)
{
    khdays_route_Obj_BuildWindowTextPage = build_fast_text_page;
}
