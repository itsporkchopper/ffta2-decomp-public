#include <SDL3/SDL.h>
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>

#include "gameplay_options.h"
#include "launcher_sdl.h"

static GameplayOptions installed;
static int rom_loads;
static bool reject_rom;
static int picker_calls;
static bool picker_fails;
static const char *picker_path;
static int message_calls;
static const char *last_message_title;

bool SDLCALL SDL_ShowSimpleMessageBox(SDL_MessageBoxFlags flags, const char *title,
                                     const char *message, SDL_Window *window)
{
    assert(flags == SDL_MESSAGEBOX_ERROR && title && message && !window);
    ++message_calls;
    last_message_title = title;
    return true;
}

#define GAMEPLAY_OPTION(id, flag, label, category, fallback, install) \
    void install(void) { installed |= gameplay_option_bit(GAMEPLAY_##id); }
#include "gameplay_options.def"
#undef GAMEPLAY_OPTION

int card_load_game(const char *path)
{
    assert(strstr(path, "/choice.nds"));
    ++rom_loads;
    return reject_rom ? -1 : 0;
}

void SDLCALL SDL_ShowOpenFileDialog(SDL_DialogFileCallback callback, void *userdata,
                                   SDL_Window *window, const SDL_DialogFileFilter *filters,
                                   int nfilters, const char *default_location, bool allow_many)
{
    (void)window;
    (void)filters;
    (void)nfilters;
    (void)default_location;
    (void)allow_many;
    ++picker_calls;
    const char *const files[] = {picker_path, NULL};
    callback(userdata, picker_fails ? NULL : files, 0);
}

static void check_lock(const char *path, bool held)
{
    int fd = open(path, O_RDWR);
    assert(fd >= 0);
    int result = flock(fd, LOCK_EX | LOCK_NB);
    if (held)
        assert(result == -1 && errno == EWOULDBLOCK);
    else
        assert(result == 0);
    assert(!close(fd));
}

static void check_startup_retry(void)
{
    char directory[] = "/tmp/ffta2-session-lock.XXXXXX";
    assert(mkdtemp(directory));
    assert(!setenv("FFTA2_PREFS_DIR", directory, 1));
    char rom[PATH_MAX], session_lock[PATH_MAX], path[PATH_MAX];
    snprintf(rom, sizeof rom, "%s/choice.nds", directory);
    snprintf(session_lock, sizeof session_lock, "%s/Session.lock", directory);

    AppSettings settings = {0};
    assert(!SDL_WasInit(SDL_INIT_VIDEO));
    assert(app_prepare(&settings, rom, "", NULL, -1, -1, -1, -1) == -1);
    assert(message_calls == 1 && !strcmp(last_message_title, "ROM file"));
    check_lock(session_lock, false);

    assert(SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "dummy", SDL_HINT_OVERRIDE));
    settings = (AppSettings){0};
    assert(app_prepare(&settings, NULL, "", NULL, -1, -1, -1, -1) == 1);
    assert(picker_calls == 1 && message_calls == 1);
    check_lock(session_lock, false);
    assert(!SDL_WasInit(SDL_INIT_VIDEO));

    picker_fails = true;
    settings = (AppSettings){0};
    assert(app_prepare(&settings, NULL, "", NULL, -1, -1, -1, -1) == -1);
    assert(picker_calls == 2 && message_calls == 2 && !strcmp(last_message_title, "ROM picker"));
    assert(!SDL_WasInit(SDL_INIT_VIDEO));
    check_lock(session_lock, false);
    picker_fails = false;

    FILE *file = fopen(rom, "w");
    assert(file && !fclose(file));
    reject_rom = true;
    settings = (AppSettings){0};
    assert(app_prepare(&settings, rom, "", NULL, -1, -1, -1, -1) == -1);
    assert(message_calls == 3 && !strcmp(last_message_title, "Unsupported ROM"));
    check_lock(session_lock, false);
    reject_rom = false;

    snprintf(path, sizeof path, "%s/Settings.lock", directory);
    assert(!mkdir(path, 0700));
    settings = (AppSettings){0};
    assert(app_prepare(&settings, rom, "", NULL, -1, -1, -1, -1) == -1);
    assert(message_calls == 4 && !strcmp(last_message_title, "Settings file"));
    check_lock(session_lock, false);
    assert(!rmdir(path));

    assert(SDL_InitSubSystem(SDL_INIT_VIDEO));
    picker_path = rom;
    settings = (AppSettings){0};
    assert(!app_prepare(&settings, NULL, "", NULL, -1, -1, -1, -1));
    assert(picker_calls == 3 && message_calls == 4);
    assert(SDL_WasInit(SDL_INIT_VIDEO));
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
    assert(!SDL_WasInit(SDL_INIT_VIDEO));
    check_lock(session_lock, true);
    AppSettings duplicate = {0};
    assert(app_prepare(&duplicate, rom, "", NULL, -1, -1, -1, -1) == -1);
    assert(message_calls == 5 && !strcmp(last_message_title, "Settings directory"));
    check_lock(session_lock, true);

    assert(!unlink(settings.preferences) && !unlink(path) && !unlink(rom));
    assert(!unlink(session_lock) && !rmdir(directory));
    SDL_Quit();
}

static void check_unreadable_startup(const char *contents)
{
    char directory[] = "/tmp/ffta2-launch-settings.XXXXXX";
    assert(mkdtemp(directory));
    assert(!setenv("FFTA2_PREFS_DIR", directory, 1));
    char path[PATH_MAX], rom[PATH_MAX];
    snprintf(path, sizeof path, "%s/Settings.plist", directory);
    snprintf(rom, sizeof rom, "%s/choice.nds", directory);
    if (contents) {
        FILE *file = fopen(path, "w");
        assert(file && fputs(contents, file) >= 0 && !fclose(file));
    } else {
        assert(!mkfifo(path, 0600));
        alarm(3);
    }
    FILE *file = fopen(rom, "w");
    assert(file && !fclose(file));

    AppSettings settings = {0};
    assert(!app_prepare(&settings, rom, "", NULL, 1, 37, -1, -1));
    assert(message_calls == 1 && !strcmp(last_message_title, "Settings file"));
    assert(rom_loads == 1 && settings.one_screen == 1 && settings.volume == 37);
    assert(app_save_gameplay_option(&settings, GAMEPLAY_double_ap, 1) == -1);
    if (contents) {
        file = fopen(path, "r");
        char actual[512] = {0};
        assert(file && fread(actual, 1, sizeof actual - 1, file) == strlen(contents));
        assert(!fclose(file) && !strcmp(actual, contents));
    } else {
        alarm(0);
        struct stat existing;
        assert(!lstat(path, &existing) && S_ISFIFO(existing.st_mode));
    }

    assert(!unlink(path) && !unlink(rom));
    snprintf(path, sizeof path, "%s/Settings.lock", directory);
    assert(!unlink(path));
    snprintf(path, sizeof path, "%s/Session.lock", directory);
    assert(!unlink(path));
    assert(!rmdir(directory));
}

static void check_busy_settings(void)
{
    char directory[] = "/tmp/ffta2-settings-lock.XXXXXX";
    assert(mkdtemp(directory));
    assert(!setenv("FFTA2_PREFS_DIR", directory, 1));
    char rom[PATH_MAX], session_lock[PATH_MAX], settings_lock[PATH_MAX];
    snprintf(rom, sizeof rom, "%s/choice.nds", directory);
    snprintf(session_lock, sizeof session_lock, "%s/Session.lock", directory);
    snprintf(settings_lock, sizeof settings_lock, "%s/Settings.lock", directory);
    FILE *file = fopen(rom, "w");
    assert(file && !fclose(file));

    int fd = open(session_lock, O_CREAT | O_RDWR, 0600);
    assert(fd >= 0 && !flock(fd, LOCK_EX));
    assert(!link(session_lock, settings_lock));

    AppSettings settings = {0};
    assert(!app_load_gameplay_settings(&settings));
    alarm(3);
    assert(app_save_gameplay_option(&settings, GAMEPLAY_double_ap, 1) == -1);
    alarm(0);
    assert(!settings.gameplay.specified && !settings.gameplay.values);
    assert(access(settings.preferences, F_OK) == -1 && errno == ENOENT);
    assert(!close(fd));

    alarm(3);
    assert(!app_prepare(&settings, rom, "", NULL, -1, 37, -1, -1));
    alarm(0);
    assert(message_calls == 1 && !strcmp(last_message_title, "Settings file"));
    assert(settings.volume == 37);
    check_lock(session_lock, true);
    assert(access(settings.preferences, F_OK) == -1 && errno == ENOENT);

    assert(!unlink(settings_lock));
    assert(!app_save_gameplay_option(&settings, GAMEPLAY_double_ap, 1));
    assert(settings.gameplay.specified == gameplay_option_bit(GAMEPLAY_double_ap));
    assert(!unlink(settings.preferences));
    assert(!unlink(rom) && !unlink(settings_lock) && !unlink(session_lock) && !rmdir(directory));
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "--retry") == 0) {
        check_startup_retry();
        return 0;
    }
    if (argc == 2 && strcmp(argv[1], "--busy") == 0) {
        check_busy_settings();
        return 0;
    }
    if (argc == 2) {
        check_unreadable_startup(strcmp(argv[1], "--fifo") == 0 ? NULL : argv[1]);
        return 0;
    }
    char directory[] = "/tmp/ffta2-gameplay-settings.XXXXXX";
    assert(mkdtemp(directory));
    assert(!setenv("FFTA2_PREFS_DIR", directory, 1));

    char path[PATH_MAX];
    snprintf(path, sizeof path, "%s/Settings.plist", directory);
    FILE *file = fopen(path, "w");
    assert(file);
    assert(fputs("<plist version=\"1.0\"><dict><key>ROM</key><string>sample.nds</string>"
                 "<key>Unknown</key><string>Keep me</string></dict></plist>", file) >= 0);
    assert(!fclose(file));

    AppSettings settings = {0}, other = {0};
    assert(!app_load_gameplay_settings(&settings));
    assert(!app_load_gameplay_settings(&other));
    GameplayOverrides cli = {0};
    assert(gameplay_resolve_options(settings.gameplay, cli) == gameplay_option_bit(GAMEPLAY_fast_text));

    GameplayOptions expected = 0;
    for (unsigned i = 0; i < GAMEPLAY_OPTION_COUNT; ++i) {
        GameplayOptions bit = gameplay_option_bit(i);
        char on[128], off[128];
        snprintf(on, sizeof on, "--%s", gameplay_options[i].flag);
        snprintf(off, sizeof off, "--no-%s", gameplay_options[i].flag);
        assert(gameplay_parse_option(on, &cli) && (cli.values & bit));
        assert(gameplay_parse_option(off, &cli) && (cli.specified & bit) && !(cli.values & bit));
        int enabled = i % 2 != 0 && i != GAMEPLAY_fast_text;
        assert(!app_save_gameplay_option(i % 2 ? &other : &settings, i, enabled));
        if (enabled)
            expected |= bit;
    }
    assert(!gameplay_parse_option("--nonexistent", &cli));
    assert(!app_load_gameplay_settings(&settings));
    assert(gameplay_resolve_options(settings.gameplay, (GameplayOverrides){0}) == expected);
    assert(gameplay_resolve_options(settings.gameplay, cli) == 0);
    assert(gameplay_parse_option("--fast-text", &cli));
    GameplayOptions resolved = gameplay_resolve_options(settings.gameplay, cli);
    assert(resolved == gameplay_option_bit(GAMEPLAY_fast_text));
    gameplay_apply_options(resolved);
    assert(installed == resolved);
    assert(gameplay_resolve_options(settings.gameplay, (GameplayOverrides){0}) == expected);

    char rom[PATH_MAX];
    snprintf(rom, sizeof rom, "%s/choice.nds", directory);
    file = fopen(rom, "w");
    assert(file && !fclose(file));
    AppSettings launched = {0};
    assert(!app_prepare(&launched, rom, "", NULL, -1, -1, -1, -1));
    assert(rom_loads == 1);
    assert(gameplay_resolve_options(launched.gameplay, (GameplayOverrides){0}) == expected);
    assert(!unlink(rom));

    file = fopen(path, "r");
    assert(file);
    char xml[8192] = {0};
    assert(fread(xml, 1, sizeof xml - 1, file) > 0);
    assert(!fclose(file));
    assert(strstr(xml, "choice.nds") && strstr(xml, "Keep me"));

    assert(!unlink(path));
    assert(!app_save_gameplay_option(&settings, GAMEPLAY_double_ap, 1));
    assert(!app_load_gameplay_settings(&other));
    assert(other.gameplay.specified == gameplay_option_bit(GAMEPLAY_double_ap));
    assert(other.gameplay.values == other.gameplay.specified);
    file = fopen(path, "w");
    assert(file);
    assert(fputs("Unreadable settings", file) >= 0);
    assert(!fclose(file));
    assert(app_save_gameplay_option(&other, GAMEPLAY_double_ap, 0) == -1);
    assert(other.gameplay.values == gameplay_option_bit(GAMEPLAY_double_ap));
    file = fopen(path, "r");
    assert(file && fgets(xml, sizeof xml, file));
    assert(!fclose(file));
    assert(!strcmp(xml, "Unreadable settings"));

    assert(!unlink(path));
    snprintf(path, sizeof path, "%s/Settings.lock", directory);
    assert(!unlink(path));
    snprintf(path, sizeof path, "%s/Session.lock", directory);
    assert(!unlink(path));
    assert(!rmdir(directory));
    puts("Gameplay settings and command-line precedence: OK");
    return 0;
}
