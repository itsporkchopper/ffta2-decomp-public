#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern void (*khdays_route_SpriteAnim_Update)(khdays_ref manager, khdays_ref animation);
extern void khdays_impl_SpriteAnim_Update(khdays_ref manager, khdays_ref animation);
extern khdays_ref Battle_GetContext(void);

enum {
    BATTLE_SPRITE_MANAGER = 0x3dec, MANAGER_FLAGS = 0x5fa8, ACTION_PRESENTATION = 8,
    LAYERS = 0x30, LAYER_SIZE = 0x44, LAYER_LIMIT = 4,
    CURRENT_COMMAND = 0x08, GRAPHICS_REQUEST = 0x0c,
    COMMAND_ELAPSED = 0x32, COMMAND_DURATION = 0x34, LAYER_FLAGS = 0x36,
    LAYER_COUNT = 0x140, ANIMATION_FLAGS = 0x144,
    ENABLED = 0x1, FINISHED = 0x80, FRAME_LOADED = 0x100, PAUSED = 0x200, LOOPING = 0x400,
    RESOURCES_READY = 0x1000, DOUBLE_STEP = 0x04000000, ALTERNATE_STEP = 0x08000000,
    LAYER_PAUSED = 0x1, LAYER_UPLOAD_PENDING = 0x10,
};

static uint32_t read_word(khdays_ref address)
{
    return *(const uint32_t *)window_host(address, sizeof(uint32_t));
}

static int16_t read_halfword(khdays_ref address)
{
    return *(const int16_t *)window_host(address, sizeof(int16_t));
}

static int can_speed_up_animation(khdays_ref animation, uint32_t flags)
{
    const uint32_t required = ENABLED | FRAME_LOADED | RESOURCES_READY;
    const uint32_t excluded = FINISHED | PAUSED | LOOPING | DOUBLE_STEP | ALTERNATE_STEP;
    if ((flags & required) != required || (flags & excluded))
        return 0;

    int count = read_halfword(animation + LAYER_COUNT);
    if (count < 1 || count > LAYER_LIMIT)
        return 0;

    for (int i = 0; i < count; ++i) {
        khdays_ref layer = animation + LAYERS + i * LAYER_SIZE;
        int elapsed = read_halfword(layer + COMMAND_ELAPSED);
        int duration = read_halfword(layer + COMMAND_DURATION);
        int layer_flags = read_halfword(layer + LAYER_FLAGS);
        /* Stock event readers must still observe the duration-minus-one frame. */
        if (!read_word(layer + CURRENT_COMMAND) || read_word(layer + GRAPHICS_REQUEST) ||
            elapsed < 0 || duration - elapsed < 3 ||
            (layer_flags & (LAYER_PAUSED | LAYER_UPLOAD_PENDING)))
            return 0;
    }
    return 1;
}

static void update_battle_animation(khdays_ref manager, khdays_ref animation)
{
    khdays_ref battle = Battle_GetContext();
    if (battle && manager == battle + BATTLE_SPRITE_MANAGER &&
        (read_word(manager + MANAGER_FLAGS) & ACTION_PRESENTATION)) {
        uint32_t *flags = window_host(animation + ANIMATION_FLAGS, sizeof(*flags));
        if (can_speed_up_animation(animation, *flags)) {
            *flags |= DOUBLE_STEP;
            khdays_impl_SpriteAnim_Update(manager, animation);
            *flags &= ~DOUBLE_STEP;
            return;
        }
    }
    khdays_impl_SpriteAnim_Update(manager, animation);
}

void gameplay_install_faster_battle_animations(void)
{
    khdays_route_SpriteAnim_Update = update_battle_animation;
}
