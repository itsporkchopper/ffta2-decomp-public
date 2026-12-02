#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "gameplay_qol.h"
#include "window.h"

enum {
    BATTLE = 0x1000, MANAGER = BATTLE + 0x3dec, NONBATTLE = 0x20000,
    ANIMATION = MANAGER + 0x100, FLAGS = 0x144, SECOND_LAYER = 0x44,
    READY_SPRITE = 0x1101, DOUBLE_STEP = 0x04000000, ALTERNATE_STEP = 0x08000000, PARITY = 0x10000000,
};

static uint8_t store[0x6100];
static khdays_ref battle = BATTLE;
static int override, calls, seen_double_step;

khdays_ref Battle_GetContext(void) { return battle; }

void *window_host(khdays_ref address, size_t size)
{
    assert(address >= MANAGER && address - MANAGER + size <= sizeof(store));
    return store + address - MANAGER;
}

static uint32_t *word(khdays_ref address) { return window_host(address, 4); }
static int16_t *halfword(khdays_ref address) { return window_host(address, 2); }

void khdays_impl_SpriteAnim_Update(khdays_ref manager, khdays_ref animation)
{
    assert((manager == MANAGER || manager == NONBATTLE) && animation == ANIMATION);
    ++calls;
    uint32_t *flags = word(animation + FLAGS);
    seen_double_step = (*flags & DOUBLE_STEP) != 0;
    *flags ^= PARITY;
    *halfword(animation + 0x62) += seen_double_step && !override ? 2 : 1;
}

void (*khdays_route_SpriteAnim_Update)(khdays_ref, khdays_ref) = khdays_impl_SpriteAnim_Update;

static void update(khdays_ref manager, int elapsed, int steps, int doubled)
{
    uint32_t previous_flags = *word(ANIMATION + FLAGS);
    *halfword(ANIMATION + 0x62) = elapsed;
    int before = calls;
    khdays_route_SpriteAnim_Update(manager, ANIMATION);
    assert(calls == before + 1 && *word(ANIMATION + FLAGS) == (previous_flags ^ PARITY));
    assert(*halfword(ANIMATION + 0x62) == elapsed + steps && seen_double_step == doubled);
}

int main(void)
{
    *word(MANAGER + 0x5fa8) = 8;
    *word(ANIMATION + FLAGS) = READY_SPRITE;
    *halfword(ANIMATION + 0x140) = 1;
    *word(ANIMATION + 0x38) = 0x9000;
    *halfword(ANIMATION + 0x64) = 16;
    update(MANAGER, 4, 1, 0);
    gameplay_install_faster_battle_animations();
    update(MANAGER, 4, 2, 1);
    update(MANAGER, 13, 2, 1);
    update(MANAGER, 14, 1, 0);
    update(NONBATTLE, 4, 1, 0);
    battle = 0;
    update(MANAGER, 4, 1, 0);
    battle = BATTLE;
    *word(MANAGER + 0x5fa8) = 0;
    update(MANAGER, 4, 1, 0);
    *word(MANAGER + 0x5fa8) = 8;

    override = 1;
    update(MANAGER, 4, 1, 1);
    override = 0;
    *word(ANIMATION + FLAGS) = READY_SPRITE | DOUBLE_STEP;
    update(MANAGER, 4, 2, 1);
    *word(ANIMATION + FLAGS) = READY_SPRITE | ALTERNATE_STEP;
    update(MANAGER, 4, 1, 0);
    *word(ANIMATION + FLAGS) = READY_SPRITE | 0x400;
    update(MANAGER, 4, 1, 0);
    *word(ANIMATION + FLAGS) = READY_SPRITE;
    *halfword(ANIMATION + 0x66) = 0x10;
    update(MANAGER, 4, 1, 0);
    *halfword(ANIMATION + 0x66) = 0;
    *word(ANIMATION + 0x3c) = 0x9010;
    update(MANAGER, 4, 1, 0);
    *word(ANIMATION + 0x3c) = 0;

    *halfword(ANIMATION + 0x140) = 2;
    *word(ANIMATION + 0x38 + SECOND_LAYER) = 0x9004;
    *halfword(ANIMATION + 0x62 + SECOND_LAYER) = 8;
    *halfword(ANIMATION + 0x64 + SECOND_LAYER) = 16;
    update(MANAGER, 4, 2, 1);
    *halfword(ANIMATION + 0x62 + SECOND_LAYER) = 15;
    update(MANAGER, 4, 1, 0);
    puts("Faster battle animations: OK");
    return 0;
}
