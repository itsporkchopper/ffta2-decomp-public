/* The shell and story readers behind the one-screen moments between
 * scenes (port/ui/read_shell.c name_loading and save_read's shown flag,
 * port/ui/read_story.c scion_phase, port/ui/scene.c's loading, map-event
 * and Scion map states) against main-RAM dumps (--ram-dump), through
 * port/ui/ram.c over a fake window_host. The expected states were read off
 * the same frames' DS screenshots and --layout-check traces
 * (docs/native/views/shell.md section 7).
 *   shell_reader_test QUEST_DIR SCION_DIR   each holds ram-FRAME.bin */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "read_shell.h"
#include "read_story.h"
#include "scene.h"

void *window_host(unsigned int r, size_t size);
int gpu2d_top_engine(void);

static int failures;
#define CHECK(cond) do { if (!(cond)) { fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

enum { BASE = 0x02000000, SIZE = 0x400000 };
static unsigned char ram[SIZE];

void *window_host(unsigned int r, size_t size)
{
    if (r < BASE || r - BASE > SIZE - size) {
        fprintf(stderr, "read outside main RAM at 0x%08x\n", r);
        abort();
    }
    return ram + (r - BASE);
}
/* engine B on top: POWCNT1 bit 15 clear in every frame used here */
int gpu2d_top_engine(void) { return 1; }

static int load(const char *dir, int frame)
{
    char path[512];
    snprintf(path, sizeof path, "%s/ram-%d.bin", dir, frame);
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "missing %s\n", path);
        failures++;
        return 0;
    }
    size_t n = fread(ram, 1, SIZE, f);
    fclose(f);
    if (n != SIZE) {
        fprintf(stderr, "short %s\n", path);
        failures++;
        return 0;
    }
    return 1;
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "usage: shell_reader_test QUEST_DIR SCION_DIR\n");
        return 2;
    }
    const char *quest = argv[1], *scion = argv[2];
    SaveSnapshot s;
    NameSnapshot n;
    SceneState sc;

    /* 1999: the character's name entry loading after the prologue (DS
     * black; its children not made yet) */
    if (load(quest, 1999)) {
        CHECK(name_loading() == 1);
        CHECK(name_read(&n) == 0);
        sc = scene_read();
        CHECK(sc.sub == UI_SUB_NAME);
    }
    /* 2001: opening, the children made: no longer loading */
    if (load(quest, 2001)) {
        CHECK(name_loading() == 0);
        CHECK(name_read(&n) == 1 && n.state == 1 && n.mode == 0);
    }
    /* 45260: the clan's name entry loading over the pub's room */
    if (load(quest, 45260)) {
        CHECK(name_loading() == 2);
        sc = scene_read();
        CHECK(sc.sub == UI_SUB_NAME && scene_map_loaded(&sc));
    }
    /* 39763: scene 4 before its world map exists */
    if (load(quest, 39763)) {
        sc = scene_read();
        CHECK(sc.scene == 4 && sc.sub == UI_SUB_LOADING);
    }
    /* 40200: the map tutorial's script over Targ Wood's area */
    if (load(quest, 40200)) {
        sc = scene_read();
        CHECK(sc.scene == 4 && sc.sub == UI_SUB_EVENT && sc.event_queue == 3);
    }
    /* 40640: scene 8 before the save menu's window is made */
    if (load(quest, 40640)) {
        sc = scene_read();
        CHECK(sc.sub == UI_SUB_SAVE);
        CHECK(save_read(&s) == 0);
    }
    /* 40700: the save menu's slots, shown */
    if (load(quest, 40700)) {
        CHECK(save_read(&s) == 1 && s.shown == 1 && s.mode == 1);
    }
    /* 41044: cancelled (status 3), the window hidden for the exit */
    if (load(quest, 41044)) {
        CHECK(save_read(&s) == 1 && s.shown == 0);
    }

    /* the Belias replay: fading out, blacked out, running, restoring, done */
    if (load(scion, 22400)) {
        CHECK(scion_phase() == SCION_FADING);
        sc = scene_read();
        CHECK(sc.sub == UI_SUB_DUAL_EFFECT && scene_map_loaded(&sc));
    }
    if (load(scion, 22506)) {
        CHECK(scion_phase() == SCION_BLACK);
        sc = scene_read();
        CHECK(!scene_map_loaded(&sc));
    }
    if (load(scion, 22700)) {
        CHECK(scion_phase() == SCION_RUNNING);
        sc = scene_read();
        CHECK(sc.sub == UI_SUB_SCION && !scene_map_loaded(&sc));
    }
    if (load(scion, 23081)) {
        CHECK(scion_phase() == SCION_RESTORING);
        sc = scene_read();
        CHECK(sc.sub == UI_SUB_BATTLE);
    }
    if (load(scion, 23300))
        CHECK(scion_phase() == SCION_NONE);

    if (failures) {
        fprintf(stderr, "shell_reader_test: %d failures\n", failures);
        return 1;
    }
    printf("shell_reader_test: ok\n");
    return 0;
}
