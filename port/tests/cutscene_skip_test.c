#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "gameplay_qol.h"
#include "window.h"

enum {
    BASE = 0x02120000, MANAGER = BASE + 0x10000, THREAD = BASE + 0x10100,
    PARENT = BASE + 0x10200, TASK = BASE + 0x10300, CHILD = BASE + 0x10400,
    WINDOW = BASE + 0x10600, TEXT = WINDOW + 0x274, OTHER_WINDOW = BASE + 0x10c00,
    OTHER_TEXT = OTHER_WINDOW + 0x274, SCENE = 0x02126160, MODE = 0x0212615c,
    PHASE = 0x0212ef06, EVENT = 0x0212eec8, CURRENT = 0x021299f0, LIST = 0x021299ec,
    A = 1, START = 8, B = 2, WAIT_CHILD = 0x13, WAIT_FRAMES = 0x12, WAIT_PREDICATE = 0x15,
    CAMERA = 0x020956f4, MESSAGE = 0x0209a114, ARGUMENT = 0x0209a46c, SLIDING = 0x02099f1c,
};

static uint8_t memory[0x12000];
static uint32_t held = START, pressed = B, observed, observed_again;
static int step_calls, pressed_calls;
void *window_host(khdays_ref address, size_t size)
{
    assert(address >= BASE && address - BASE + size <= sizeof(memory));
    return memory + (address - BASE);
}

static uint8_t *byte(khdays_ref address) { return window_host(address, 1); }
static uint16_t *halfword(khdays_ref address) { return window_host(address, 2); }
static uint32_t *word(khdays_ref address) { return window_host(address, 4); }

uint32_t Pad_GetHeld(void) { return held; }

uint32_t khdays_impl_Pad_GetPressed(void)
{
    ++pressed_calls;
    return pressed;
}

uint32_t (*khdays_route_Pad_GetPressed)(void) = khdays_impl_Pad_GetPressed;

khdays_ref Obj_FindById(int id)
{
    return id == 0 ? WINDOW : 0;
}

int khdays_impl_Obj_StepWindowTextAndChoiceState(khdays_ref text)
{
    assert(text == TEXT || text == OTHER_TEXT);
    ++step_calls;
    observed = khdays_route_Pad_GetPressed();
    observed_again = khdays_route_Pad_GetPressed();
    return 7;
}

int (*khdays_route_Obj_StepWindowTextAndChoiceState)(khdays_ref) = khdays_impl_Obj_StepWindowTextAndChoiceState;

static void step(khdays_ref text, uint32_t expected)
{
    int previous_step = step_calls, previous_press = pressed_calls;
    assert(khdays_route_Obj_StepWindowTextAndChoiceState(text) == 7);
    assert(step_calls == previous_step + 1 && pressed_calls == previous_press + 2);
    assert(observed == expected && observed_again == pressed);
    assert(khdays_route_Pad_GetPressed() == pressed);
}

static void configure(void)
{
    *halfword(SCENE) = 7;
    *halfword(MODE) = 0;
    *byte(PHASE) = 3;
    *word(EVENT) = MANAGER;
    for (int i = 0; i < 13; ++i)
        *word(MANAGER + i * 4) = UINT32_MAX;
    *word(MANAGER) = THREAD;
    *word(THREAD + 8) = PARENT;
    *word(PARENT + 8) = TASK;
    *byte(PARENT + 0x0d) = WAIT_CHILD;
    *word(TASK + 8) = CHILD;
    *word(TASK + 0x10) = MESSAGE;
    *word(CHILD) = PARENT;
    *word(CHILD + 4) = TASK;
    *word(CHILD + 8) = 0;
    *byte(CHILD + 0x0d) = 2;
    *word(CURRENT) = WINDOW;
    *word(LIST) = WINDOW;
    *word(WINDOW + 0xc) = 1;
    *word(TEXT) = WINDOW;
    *word(TEXT + 0x14) = 1;
    *word(OTHER_WINDOW + 8) = 3;
    *word(OTHER_TEXT) = OTHER_WINDOW;
    *word(OTHER_TEXT + 0x14) = 1;
}

int main(void)
{
    configure();
    step(TEXT, B);
    assert(!gameplay_cutscene_fast_forward_active());

    gameplay_install_skip_cutscenes();
    held = 0;
    step(TEXT, B);
    assert(!gameplay_cutscene_fast_forward_active());
    held = START;
    step(TEXT, B | A);
    assert(gameplay_cutscene_fast_forward_active());
    step(OTHER_TEXT, B);
    *word(CURRENT) = OTHER_WINDOW;
    *word(OTHER_WINDOW + 0xc) = 2;
    step(TEXT, B);
    assert(!gameplay_cutscene_fast_forward_active());
    *word(CURRENT) = WINDOW;
    *word(MANAGER) = 0;
    step(TEXT, B);
    assert(!gameplay_cutscene_fast_forward_active());
    *word(MANAGER) = THREAD;

    *word(TEXT + 0x14) = 2;
    step(TEXT, B | A);
    *byte(TEXT + 0xa4) = 2;
    step(TEXT, B);
    assert(!gameplay_cutscene_fast_forward_active());
    *byte(TEXT + 0xa4) = 0;
    *word(TEXT + 0x14) = 7;
    step(TEXT, B);
    assert(!gameplay_cutscene_fast_forward_active());
    *word(TEXT + 0x14) = 8;
    step(TEXT, B);
    assert(!gameplay_cutscene_fast_forward_active());
    *word(TEXT + 0x14) = 5;
    step(TEXT, B);
    assert(gameplay_cutscene_fast_forward_active());
    *word(TEXT + 0x14) = 1;

    *word(TEXT + 0xdc) = 2;
    step(TEXT, B);
    assert(!gameplay_cutscene_fast_forward_active());
    *word(TEXT + 0xdc) = 0;
    *word(TASK + 0x10) = ARGUMENT;
    step(TEXT, B);
    *halfword(CHILD + 0x10) = 0x400;
    step(TEXT, B | A);
    *word(TASK + 0x10) = SLIDING;
    *word(WINDOW + 0xc) = 0;
    step(TEXT, B | A);
    *byte(PARENT + 0x0c) = 1;
    step(TEXT, B);
    *byte(PARENT + 0x0c) = 0;

    *halfword(SCENE) = 2;
    step(TEXT, B | A);
    *halfword(MODE) = 3;
    step(TEXT, B);
    *halfword(MODE) = 0;
    *byte(PHASE) = 4;
    step(TEXT, B);
    *byte(PHASE) = 3;
    held = START | 0x10;
    step(TEXT, B);
    held = START;

    *byte(PARENT + 0x0d) = WAIT_FRAMES;
    *word(PARENT + 8) = 12;
    step(TEXT, B);
    assert(gameplay_cutscene_fast_forward_active());
    *word(PARENT + 8) = 0;
    assert(!gameplay_cutscene_fast_forward_active());
    *word(PARENT + 8) = UINT32_MAX;
    assert(!gameplay_cutscene_fast_forward_active());
    *byte(PARENT + 0x0d) = WAIT_PREDICATE;
    *word(PARENT + 0x1c) = CAMERA;
    assert(gameplay_cutscene_fast_forward_active());
    *word(PARENT + 0x1c) = 0x02113380;
    assert(!gameplay_cutscene_fast_forward_active());
    *word(PARENT + 0x1c) = CAMERA;
    *word(WINDOW + 0xc) = 2;
    assert(!gameplay_cutscene_fast_forward_active());

    puts("Skippable cutscenes: OK");
    return 0;
}
