#include "script_mods.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../../include/file_entry_slot.h"
#include "window.h"

extern khdays_ref khdays_impl_FileEntry_Alloc(u32, u32);
extern khdays_ref (*khdays_route_FileEntry_Alloc)(u32, u32);
extern khdays_ref khdays_impl_FileEntry_OpenPacked(khdays_ref, u32, s32, u32);
extern khdays_ref (*khdays_route_FileEntry_OpenPacked)(khdays_ref, u32, s32, u32);
extern void khdays_impl_FileEntry_Enqueue(khdays_ref);
extern void (*khdays_route_FileEntry_Enqueue)(khdays_ref);

typedef struct ScriptMod {
    struct ScriptMod *next;
    unsigned char *data;
    u32 size;
    char path[];
} ScriptMod;

static const char *mods_root;
static ScriptMod *mods;
static const ScriptMod *slot_mods[FILE_ENTRY_SLOT_COUNT];
static const char battle_program_archive[] = "event/rom/btscr_all.pak";

static u32 word(const unsigned char *p)
{
    u32 value;
    memcpy(&value, p, sizeof value);
    return value;
}

static int has_program_header(const unsigned char *data, u32 size)
{
    if (size < 16)
        return 0;
    u32 count = data[0] | (u32)data[1] << 8;
    u32 code = (16 + 8 * count + 15) & ~15u;
    u32 entry = word(data + 12);
    if (word(data + 4) != code || word(data + 8) != size || code > size ||
        (entry && (entry < code || entry >= size)))
        return 0;
    for (u32 i = 0; i < count; i++) {
        const unsigned char *record = data + 16 + 8 * i;
        u32 offset = ((u32)record[2] | (u32)record[3] << 8) << 4;
        if (offset < code || offset >= size)
            return 0;
    }
    return 1;
}

static int is_script_path(const char *path, size_t length)
{
    if (length <= 4 || strcmp(path + length - 4, ".sbn"))
        return 0;
    while (*path) {
        size_t n = strcspn(path, "/");
        if (n == 0 || (n == 1 && path[0] == '.') ||
            (n == 2 && path[0] == '.' && path[1] == '.'))
            return 0;
        path += n;
        if (*path == '/')
            path++;
    }
    return 1;
}

static void load_script(ScriptMod *mod)
{
    char path[PATH_MAX];
    int length = snprintf(path, sizeof path, "%s/%s", mods_root, mod->path);
    if (length < 0 || (size_t)length >= sizeof path) {
        fprintf(stderr, "script mods: path too long: %s/%s\n", mods_root, mod->path);
        return;
    }
    int fd = open(path, O_RDONLY | O_NONBLOCK);
    if (fd < 0) {
        if (errno != ENOENT)
            perror(path);
        return;
    }
    struct stat info;
    if (fstat(fd, &info) != 0 || !S_ISREG(info.st_mode) || info.st_size < 16 || info.st_size > MAIN_RAM_SIZE) {
        fprintf(stderr, "script mods: ignoring %s (invalid file size or type)\n", path);
        close(fd);
        return;
    }
    u32 size = (u32)info.st_size;
    unsigned char *data = malloc(size);
    FILE *file = fdopen(fd, "rb");
    if (!file)
        close(fd);
    int valid = data && file && fread(data, 1, size, file) == size &&
        fgetc(file) == EOF && !ferror(file) && has_program_header(data, size);
    if (file)
        fclose(file);
    if (!valid) {
        fprintf(stderr, "script mods: ignoring %s (unreadable or invalid SBN)\n", path);
        free(data);
        return;
    }
    mod->size = size;
    mod->data = data;
    fprintf(stderr, "script mods: loaded %s (%u bytes)\n", path, size);
}

static const ScriptMod *find_mod(const char *path)
{
    size_t length = strlen(path);
    if (!is_script_path(path, length))
        return NULL;
    for (ScriptMod *mod = mods; mod; mod = mod->next)
        if (!strcmp(mod->path, path))
            return mod->data ? mod : NULL;
    /* Keep the first lookup, including misses. The game can size a buffer
       with one open and re-open the same path later to perform the read. */
    ScriptMod *mod = calloc(1, sizeof *mod + length + 1);
    if (!mod) {
        fprintf(stderr, "script mods: out of memory looking up %s\n", path);
        return NULL;
    }
    memcpy(mod->path, path, length + 1);
    mod->next = mods;
    mods = mod;
    load_script(mod);
    return mod->data ? mod : NULL;
}

static void bind_mod(khdays_ref slot, const ScriptMod *mod)
{
    FileEntrySlot *entry = window_host(slot, sizeof *entry);
    slot_mods[entry->slotIndex] = mod;
    if (mod) {
        entry->sizeBytes = mod->size;
        entry->compressionType = 0;
        entry->packedReadScratchSize = 0;
    }
}

static khdays_ref alloc_entry(u32 path, u32 flags)
{
    khdays_ref slot = khdays_impl_FileEntry_Alloc(path, flags);
    if (slot)
        bind_mod(slot, find_mod(window_host(path, 1)));
    return slot;
}

static khdays_ref open_packed(khdays_ref index, u32 archive, s32 entry, u32 partition)
{
    khdays_ref slot = khdays_impl_FileEntry_OpenPacked(index, archive, entry, partition);
    if (slot) {
        const ScriptMod *mod = NULL;
        if (!strcmp(window_host(archive, 1), battle_program_archive)) {
            char path[sizeof battle_program_archive + 16];
            snprintf(path, sizeof path, "%s/%03d.sbn", battle_program_archive, entry);
            mod = find_mod(path);
        }
        bind_mod(slot, mod);
    }
    return slot;
}

static void enqueue(khdays_ref slot)
{
    FileEntrySlot *entry = window_host(slot, sizeof *entry);
    const ScriptMod *mod = slot_mods[entry->slotIndex];
    if (!mod) {
        khdays_impl_FileEntry_Enqueue(slot);
        return;
    }
    if (entry->readOffset > mod->size || entry->readSize > mod->size - entry->readOffset) {
        fprintf(stderr, "script mods: read out of range: %s\n", mod->path);
        abort();
    }
    if (entry->readSize)
        memcpy(window_host(entry->readDestinationAddress, entry->readSize),
               mod->data + entry->readOffset, entry->readSize);
    entry->state = 3; /* FileEntry_IsDone */
}

void script_mods_install(const char *directory)
{
    struct stat info;
    if (stat(directory, &info) != 0) {
        if (errno != ENOENT)
            perror(directory);
        return;
    }
    if (!S_ISDIR(info.st_mode)) {
        fprintf(stderr, "script mods: %s is not a directory\n", directory);
        return;
    }
    mods_root = directory;
    khdays_route_FileEntry_Alloc = alloc_entry;
    khdays_route_FileEntry_OpenPacked = open_packed;
    khdays_route_FileEntry_Enqueue = enqueue;
}
