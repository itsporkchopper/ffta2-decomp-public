#include "kit_sound.h"

#include <stddef.h>

static KitSoundPlayer player;
static void *player_user;

void kit_sound_set_player(KitSoundPlayer play, void *user)
{
    player = play;
    player_user = user;
}

int kit_sound(int id)
{
    if (!player || id < 0)
        return 0;
    player(player_user, id);
    return 1;
}

int kit_sound_list_action(int action)
{
    /* UiList_Create.c:31-34: confirm 1, cancel 4, nonzero result 0xa, navigate 8 */
    static const int ids[4] = {KIT_SOUND_CONFIRM, KIT_SOUND_CANCEL, KIT_SOUND_ERROR, KIT_SOUND_MOVE};
    return action >= 0 && action < 4 ? kit_sound(ids[action]) : 0;
}
