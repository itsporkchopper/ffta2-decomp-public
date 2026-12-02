#include "battle_wide.h"

#include <stdint.h>
#include <string.h>

static int active, keep_hud = 1, widen_culling = 1;
static BattleGeometry scope;
static unsigned int admitted_tiles, last_admitted_tiles;

enum { COMMAND_SLOTS = 4096 };
static struct {
    uint32_t address;
    BattleGeometry scope;
} commands[COMMAND_SLOTS];

static unsigned int command_hash(uint32_t address)
{
    return ((address >> 2) * 2654435761u) >> 20;
}

void battle_wide_tag_command(unsigned int address)
{
    if (!active)
        return;
    unsigned int start = command_hash(address), slot = start;
    while (commands[slot].address && commands[slot].address != address) {
        slot = (slot + 1) % COMMAND_SLOTS;
        if (slot == start)
            return;
    }
    commands[slot].address = address;
    commands[slot].scope = scope;
}

void battle_wide_enable(int enabled)
{
    if (active && !enabled)
        battle_wide_swap();
    active = enabled;
}

int battle_wide_active(void) { return active; }
void battle_wide_keep_hud(int keep) { keep_hud = keep; }
int battle_wide_keeps_hud(void) { return keep_hud; }
void battle_wide_widen_culling(int widen) { widen_culling = widen; }
int battle_wide_widens_culling(void) { return widen_culling; }
BattleGeometry battle_wide_scope(void) { return scope; }

BattleGeometry battle_wide_dma_begin(unsigned int source)
{
    BattleGeometry previous = scope;
    unsigned int start = command_hash(source), slot = start;
    while (commands[slot].address) {
        if (commands[slot].address == source) {
            scope = commands[slot].scope;
            break;
        }
        slot = (slot + 1) % COMMAND_SLOTS;
        if (slot == start)
            break;
    }
    return previous;
}

BattleGeometry battle_wide_set_scope(BattleGeometry next)
{
    BattleGeometry previous = scope;
    scope = next;
    return previous;
}

void battle_wide_admit_tile(void) { admitted_tiles++; }

void battle_wide_swap(void)
{
    memset(commands, 0, sizeof commands);
    last_admitted_tiles = admitted_tiles;
    admitted_tiles = 0;
}

unsigned int battle_wide_admitted_tiles(void) { return last_admitted_tiles; }
