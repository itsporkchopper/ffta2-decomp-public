#include "launcher_sdl.h"

#include <CoreFoundation/CoreFoundation.h>
#include <SDL3/SDL.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "card.h"
#include "file_store.h"
#include "gpu3d_raster.h"

static int app_lock = -1;

static void unlock_app(void)
{
    close(app_lock);
    app_lock = -1;
}

static void message(const char *title, const char *body)
{
    fprintf(stderr, "%s: %s\n", title, body);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, body, NULL);
}

static int set_path(char destination[PATH_MAX], const char *path)
{
    size_t length = strlen(path);
    if (length >= PATH_MAX)
        return -1;
    memcpy(destination, path, length + 1);
    return 0;
}

static int absolute_path(char destination[PATH_MAX], const char *path)
{
    char resolved[PATH_MAX];
    return realpath(path, resolved) ? set_path(destination, resolved) : -1;
}

static int append_path(char path[PATH_MAX], const char *directory, const char *name)
{
    const char *separator = directory[strlen(directory) - 1] == '/' ? "" : "/";
    int length = snprintf(path, PATH_MAX, "%s%s%s", directory, separator, name);
    return length >= 0 && length < PATH_MAX ? 0 : -1;
}

static CFPropertyListRef read_preferences(const char *path)
{
    size_t size;
    void *bytes = file_read_regular(path, &size);
    CFDataRef data = bytes && size ?
        CFDataCreateWithBytesNoCopy(NULL, bytes, (CFIndex)size, kCFAllocatorNull) : NULL;
    CFPropertyListRef properties = data ? CFPropertyListCreateWithData(NULL, data, kCFPropertyListImmutable, NULL, NULL) : NULL;
    if (data)
        CFRelease(data);
    free(bytes);
    return properties;
}

static void read_string(CFDictionaryRef properties, CFStringRef key, char *out)
{
    CFTypeRef value = CFDictionaryGetValue(properties, key);
    if (value && CFGetTypeID(value) == CFStringGetTypeID() &&
        !CFStringGetCString(value, out, PATH_MAX, kCFStringEncodingUTF8))
        out[0] = '\0';
}

static void read_number(CFDictionaryRef properties, CFStringRef key, int *out, int min, int max)
{
    CFTypeRef value = CFDictionaryGetValue(properties, key);
    int number;
    if (value && CFGetTypeID(value) == CFNumberGetTypeID() &&
        CFNumberGetValue(value, kCFNumberIntType, &number) && number >= min && number <= max)
        *out = number;
}

static CFStringRef gameplay_key(unsigned id)
{
    return CFStringCreateWithCString(NULL, gameplay_options[id].flag, kCFStringEncodingUTF8);
}

static GameplayOverrides read_gameplay_settings(CFDictionaryRef properties)
{
    GameplayOverrides settings = {0};
    CFTypeRef gameplay = CFDictionaryGetValue(properties, CFSTR("Gameplay"));
    if (!gameplay || CFGetTypeID(gameplay) != CFDictionaryGetTypeID())
        return settings;
    for (unsigned id = 0; id < GAMEPLAY_OPTION_COUNT; ++id) {
        CFStringRef key = gameplay_key(id);
        if (!key)
            continue;
        CFTypeRef value = CFDictionaryGetValue(gameplay, key);
        CFRelease(key);
        if (!value || CFGetTypeID(value) != CFBooleanGetTypeID())
            continue;
        GameplayOptions bit = gameplay_option_bit(id);
        settings.specified |= bit;
        if (CFBooleanGetValue(value))
            settings.values |= bit;
    }
    return settings;
}

static int copy_preferences_directory(char directory[PATH_MAX])
{
    const char *override = SDL_getenv("FFTA2_PREFS_DIR");
    char *system_dir = override ? NULL : SDL_GetPrefPath("FFTA2", "Native");
    const char *path = override ? override : system_dir;
    int ok = path && *path && set_path(directory, path) == 0 && SDL_CreateDirectory(path);
    SDL_free(system_dir);
    return ok ? 0 : -1;
}

int app_load_gameplay_settings(AppSettings *settings)
{
    if (!settings->preferences[0]) {
        char directory[PATH_MAX];
        if (copy_preferences_directory(directory) || append_path(settings->preferences, directory, "Settings.plist")) {
            settings->preferences[0] = 0;
            return -1;
        }
    }
    CFPropertyListRef properties = read_preferences(settings->preferences);
    settings->gameplay = (properties && CFGetTypeID(properties) == CFDictionaryGetTypeID())
        ? read_gameplay_settings(properties) : (GameplayOverrides){0};
    if (properties)
        CFRelease(properties);
    return 0;
}

static void load_settings(AppSettings *settings, const char *path)
{
    CFPropertyListRef properties = read_preferences(path);
    if (!properties)
        return;
    if (CFGetTypeID(properties) == CFDictionaryGetTypeID()) {
        settings->gameplay = read_gameplay_settings(properties);
        read_string(properties, CFSTR("ROM"), settings->rom);
        read_string(properties, CFSTR("GamepadMappings"), settings->mappings);
        CFTypeRef screens = CFDictionaryGetValue(properties, CFSTR("Screens"));
        /* 0 ds, 1 one (Phase 6/7 layouts), 2 wide (the one-screen views) */
        settings->one_screen = !screens ? 0 : CFEqual(screens, CFSTR("wide")) ? 2 : CFEqual(screens, CFSTR("one")) ? 1 : 0;
        read_number(properties, CFSTR("Volume"), &settings->volume, 0, 100);
        read_number(properties, CFSTR("RenderScale"), &settings->render_scale, 1, RASTER_MAX_SCALE);
        read_number(properties, CFSTR("WideRenderScale"), &settings->wide_scale, 1, RASTER_MAX_SCALE);
    }
    CFRelease(properties);
}

static void set_string(CFMutableDictionaryRef properties, CFStringRef key, const char *text)
{
    if (!*text)
        return;
    CFStringRef value = CFStringCreateWithCString(NULL, text, kCFStringEncodingUTF8);
    if (value) {
        CFDictionarySetValue(properties, key, value);
        CFRelease(value);
    }
}

static void set_number(CFMutableDictionaryRef properties, CFStringRef key, int value)
{
    CFNumberRef number = CFNumberCreate(NULL, kCFNumberIntType, &value);
    if (number) {
        CFDictionarySetValue(properties, key, number);
        CFRelease(number);
    }
}

static CFMutableDictionaryRef mutable_dictionary(CFTypeRef properties)
{
    return properties && CFGetTypeID(properties) == CFDictionaryGetTypeID()
        ? CFDictionaryCreateMutableCopy(NULL, 0, properties)
        : CFDictionaryCreateMutable(NULL, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
}

typedef enum {
    PREFS_WRITE_OK,
    PREFS_WRITE_FAILED,
    PREFS_WRITE_BUSY,
    PREFS_UNREADABLE,
} PreferencesWriteResult;

static PreferencesWriteResult write_preferences(const AppSettings *settings, int gameplay_id, int enabled)
{
    /* Serialize read-modify-write with other windows while preserving unrelated keys. */
    char lock[PATH_MAX];
    if (!settings->preferences[0] || set_path(lock, settings->preferences))
        return PREFS_WRITE_FAILED;
    char *filename = strrchr(lock, '/');
    if (!filename)
        return PREFS_WRITE_FAILED;
    *filename = 0;
    char lock_path[PATH_MAX];
    if (append_path(lock_path, *lock ? lock : "/", "Settings.lock"))
        return PREFS_WRITE_FAILED;
    int fd = file_lock_exclusive(lock_path);
    if (fd < 0)
        return errno == EWOULDBLOCK ? PREFS_WRITE_BUSY : PREFS_WRITE_FAILED;

    CFPropertyListRef prior = read_preferences(settings->preferences);
    struct stat existing;
    bool valid = prior ? CFGetTypeID(prior) == CFDictionaryGetTypeID()
        : lstat(settings->preferences, &existing) < 0 && errno == ENOENT;
    if (!valid) {
        if (prior)
            CFRelease(prior);
        close(fd);
        return PREFS_UNREADABLE;
    }
    CFMutableDictionaryRef properties = mutable_dictionary(prior);
    if (prior)
        CFRelease(prior);
    CFDataRef data = NULL;
    if (properties && gameplay_id >= 0) {
        CFMutableDictionaryRef gameplay = mutable_dictionary(CFDictionaryGetValue(properties, CFSTR("Gameplay")));
        CFStringRef key = gameplay_key(gameplay_id);
        if (gameplay && key) {
            CFDictionarySetValue(gameplay, key, enabled ? kCFBooleanTrue : kCFBooleanFalse);
            CFDictionarySetValue(properties, CFSTR("Gameplay"), gameplay);
            data = CFPropertyListCreateData(NULL, properties, kCFPropertyListXMLFormat_v1_0, 0, NULL);
        }
        if (key)
            CFRelease(key);
        if (gameplay)
            CFRelease(gameplay);
    } else if (properties) {
        set_string(properties, CFSTR("ROM"), settings->rom);
        set_string(properties, CFSTR("GamepadMappings"), settings->mappings);
        CFDictionarySetValue(properties, CFSTR("Screens"), settings->one_screen == 2 ? CFSTR("wide") : settings->one_screen ? CFSTR("one") : CFSTR("ds"));
        set_number(properties, CFSTR("Volume"), settings->volume);
        set_number(properties, CFSTR("RenderScale"), settings->render_scale);
        set_number(properties, CFSTR("WideRenderScale"), settings->wide_scale);
        data = CFPropertyListCreateData(NULL, properties, kCFPropertyListXMLFormat_v1_0, 0, NULL);
    }
    if (properties)
        CFRelease(properties);
    int status = data ? file_store(settings->preferences, CFDataGetBytePtr(data), CFDataGetLength(data)) : -1;
    if (data)
        CFRelease(data);
    close(fd);
    return status == 0 ? PREFS_WRITE_OK : PREFS_WRITE_FAILED;
}

int app_save_gameplay_option(AppSettings *settings, unsigned id, int enabled)
{
    if (id >= GAMEPLAY_OPTION_COUNT || write_preferences(settings, id, enabled) != PREFS_WRITE_OK)
        return -1;
    GameplayOptions bit = gameplay_option_bit(id);
    settings->gameplay.specified |= bit;
    settings->gameplay.values = enabled ? settings->gameplay.values | bit : settings->gameplay.values & ~bit;
    return 0;
}

typedef struct {
    SDL_AtomicInt done;
    char *path;
    int error;
} Selection;

static void SDLCALL selected(void *userdata, const char *const *files, int filter)
{
    (void)filter;
    Selection *selection = userdata;
    if (files && files[0])
        selection->path = SDL_strdup(files[0]);
    selection->error = !files || (files[0] && !selection->path);
    SDL_SetAtomicInt(&selection->done, 1);
}

static int choose_rom(AppSettings *settings)
{
    static const SDL_DialogFileFilter filter = {"Nintendo DS ROMs", "nds"};
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        message("ROM picker", SDL_GetError());
        return -1;
    }
    int status;
    for (;;) {
        Selection selection = {0};
        SDL_ShowOpenFileDialog(selected, &selection, NULL, &filter, 1, NULL, false);
        while (!SDL_GetAtomicInt(&selection.done)) {
            SDL_Event event;
            SDL_WaitEventTimeout(&event, 40);
        }
        if (selection.error) {
            message("ROM picker", "The system could not open the file picker.");
            status = -1;
            break;
        }
        if (!selection.path) {
            status = 1;
            break;
        }
        int loaded = absolute_path(settings->rom, selection.path) == 0 && card_load_game(settings->rom) == 0;
        SDL_free(selection.path);
        if (loaded) {
            status = 0;
            break;
        }
        message("Unsupported ROM", "Choose a matching USA Final Fantasy Tactics A2 ROM.");
    }
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
    return status;
}

int app_prepare(AppSettings *settings, const char *rom, const char *save, const char *mappings,
                int one_screen, int volume, int render_scale, int wide_scale)
{
    if (app_lock >= 0) {
        message("Settings directory", "A native session is already active.");
        return -1;
    }
    char directory[PATH_MAX], lock[PATH_MAX];
    int paths_ok = !copy_preferences_directory(directory) &&
        !append_path(settings->preferences, directory, "Settings.plist") &&
        !append_path(lock, directory, "Session.lock") && !append_path(settings->save, directory, "FFTA2.sav") &&
        !append_path(settings->mods, directory, "mods");
    if (!paths_ok) {
        message("Settings directory", "FFTA2 Native could not open its application support directory.");
        return -1;
    }
    int fd = file_lock_exclusive(lock);
    if (fd < 0) {
        message("Settings directory", "Close the other FFTA2 Native session or check directory permissions.");
        return -1;
    }
    int status = -1;
    settings->one_screen = 0;
    settings->volume = 100;
    settings->render_scale = RASTER_DEFAULT_SCALE;
    settings->wide_scale = RASTER_WIDE_SCALE;
    load_settings(settings, settings->preferences);
    if (one_screen >= 0)
        settings->one_screen = one_screen;
    if (volume >= 0)
        settings->volume = volume;
    if (render_scale >= 0)
        settings->render_scale = render_scale;
    if (wide_scale >= 0)
        settings->wide_scale = wide_scale;
    if ((save && set_path(settings->save, save)) || (mappings && absolute_path(settings->mappings, mappings))) {
        message("Settings path", "Check the save path and the gamepad mapping file.");
        goto failed;
    }
    if (rom) {
        if (absolute_path(settings->rom, rom) != 0) {
            perror(rom);
            message("ROM file", "FFTA2 Native could not open the selected ROM.");
            goto failed;
        }
        if (card_load_game(settings->rom) != 0) {
            message("Unsupported ROM", "Choose a matching USA Final Fantasy Tactics A2 ROM.");
            goto failed;
        }
    } else if (!settings->rom[0] || card_load_game(settings->rom) != 0) {
        int selection = choose_rom(settings);
        if (selection) {
            status = selection;
            goto failed;
        }
    }
    PreferencesWriteResult result = write_preferences(settings, -1, 0);
    if (result == PREFS_UNREADABLE) {
        message("Settings file", "Settings.plist could not be read. The file was preserved and this session will use temporary settings.");
    } else if (result == PREFS_WRITE_BUSY) {
        message("Settings file", "Settings.plist is busy. This session will use temporary settings.");
    } else if (result != PREFS_WRITE_OK) {
        message("Settings file", "FFTA2 Native could not write Settings.plist.");
        goto failed;
    }
    if (atexit(unlock_app) != 0) {
        message("Settings directory", "FFTA2 Native could not register session cleanup.");
        goto failed;
    }
    app_lock = fd;
    return 0;

failed:
    close(fd);
    return status;
}
