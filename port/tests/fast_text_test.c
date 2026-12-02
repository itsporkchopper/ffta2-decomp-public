#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "gameplay_qol.h"
#include "window.h"

enum { OPTIONS = 0x0212b0a4, WINDOW = 1, STATE = 2, TEXT = 3, LENGTH = 4, SLOW = 2 };
static uint32_t options = 0x17, seen_options;
static khdays_ref option_address = OPTIONS;
static int calls, build_first_page;

khdays_ref SaveData_GetMenuOptionFlags(void) { return option_address; }

void *window_host(khdays_ref address, size_t size)
{
    assert(address == OPTIONS && size == sizeof(options));
    return &options;
}

void khdays_impl_Obj_BuildWindowTextPage(khdays_ref window, khdays_ref state, khdays_ref text,
                                        uint32_t length, int initialize, int use_heap)
{
    assert(window == WINDOW && state == STATE && text == TEXT && length == LENGTH);
    assert(initialize == build_first_page && use_heap == 1);
    seen_options = options;
    ++calls;
}

void (*khdays_route_Obj_BuildWindowTextPage)(khdays_ref, khdays_ref, khdays_ref, uint32_t, int, int) =
    khdays_impl_Obj_BuildWindowTextPage;

static void build_page(uint32_t expected)
{
    int before = calls;
    uint32_t original_options = options;
    khdays_route_Obj_BuildWindowTextPage(WINDOW, STATE, TEXT, LENGTH, build_first_page, 1);
    assert(calls == before + 1 && seen_options == expected && options == original_options);
}

int main(void)
{
    build_first_page = 1;
    build_page(options);
    gameplay_install_fast_text();
    build_page(options & ~SLOW);
    build_first_page = 0;
    build_page(options & ~SLOW);
    options &= ~SLOW;
    build_page(options);
    options |= SLOW;
    option_address = 4;
    build_page(options);
    puts("Fast text: OK");
    return 0;
}
