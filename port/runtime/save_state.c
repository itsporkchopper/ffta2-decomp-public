#include "save_state.h"

#include <CoreFoundation/CoreFoundation.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "file_store.h"

enum { STATE_VERSION = 1, STATE_MAX_BYTES = 16 * 1024 * 1024 };
static char sidecar_path[PATH_MAX + sizeof ".state"];
static CFMutableDictionaryRef slots, active;
static int read_only, dirty;
static struct {
    unsigned char previous[SAVE_STATE_DIGEST_SIZE];
    int valid;
} metadata_rewrites[SAVE_STATE_SLOT_COUNT];

static CFStringRef slot_key(unsigned slot)
{
    switch (slot) {
    case 0: return CFSTR("0");
    case 1: return CFSTR("1");
    case 2: return CFSTR("2");
    default: return NULL;
    }
}

static CFMutableDictionaryRef new_dictionary(void)
{
    return CFDictionaryCreateMutable(NULL, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
}

static CFTypeRef field(CFTypeRef object, CFStringRef key, CFTypeID type)
{
    if (!object || CFGetTypeID(object) != CFDictionaryGetTypeID())
        return NULL;
    CFTypeRef value = CFDictionaryGetValue(object, key);
    return value && CFGetTypeID(value) == type ? value : NULL;
}

static CFDictionaryRef matching_records(CFStringRef key, const unsigned char *digest)
{
    if (!key || !digest)
        return NULL;
    CFTypeRef saved = CFDictionaryGetValue(slots, key);
    CFDataRef id = field(saved, CFSTR("payload"), CFDataGetTypeID());
    if (!id || CFDataGetLength(id) != SAVE_STATE_DIGEST_SIZE ||
        memcmp(CFDataGetBytePtr(id), digest, SAVE_STATE_DIGEST_SIZE))
        return NULL;
    return field(saved, CFSTR("records"), CFDictionaryGetTypeID());
}

void save_state_reset(void)
{
    if (active)
        CFDictionaryRemoveAllValues(active);
}

void save_state_load(unsigned slot, const unsigned char *digest)
{
    CFDictionaryRef records = matching_records(slot_key(slot), digest);
    CFMutableDictionaryRef loaded = records ? CFDictionaryCreateMutableCopy(NULL, 0, records) : new_dictionary();
    if (active)
        CFRelease(active);
    active = loaded;
}

size_t save_state_get(const char *key, void *out, size_t capacity)
{
    if (!active || !key)
        return 0;
    CFStringRef name = CFStringCreateWithCString(NULL, key, kCFStringEncodingUTF8);
    if (!name)
        return 0;
    CFDataRef data = field(active, name, CFDataGetTypeID());
    CFRelease(name);
    if (!data)
        return 0;
    size_t size = (size_t)CFDataGetLength(data);
    if (out && size && size <= capacity)
        memcpy(out, CFDataGetBytePtr(data), size);
    return size;
}

int save_state_set(const char *key, const void *data, size_t size)
{
    if (!key || !*key || (!data && size) || size > STATE_MAX_BYTES) {
        errno = EINVAL;
        return -1;
    }
    CFStringRef name = CFStringCreateWithCString(NULL, key, kCFStringEncodingUTF8);
    if (!name) {
        errno = EINVAL;
        return -1;
    }
    if (!active)
        active = new_dictionary();
    CFDataRef value = size ? CFDataCreate(NULL, data, (CFIndex)size) : NULL;
    int status = 0;
    if (size && !value) {
        errno = ENOMEM;
        status = -1;
    } else if (value) {
        CFDictionarySetValue(active, name, value);
        CFRelease(value);
    } else {
        CFDictionaryRemoveValue(active, name);
    }
    CFRelease(name);
    return status;
}

static CFDictionaryRef read_slots(int fd)
{
    struct stat info;
    if (fstat(fd, &info) != 0)
        return NULL;
    if (!S_ISREG(info.st_mode) || info.st_size <= 0 || info.st_size > STATE_MAX_BYTES) {
        errno = EINVAL;
        return NULL;
    }
    CFMutableDataRef bytes = CFDataCreateMutable(NULL, (CFIndex)info.st_size);
    CFDataSetLength(bytes, (CFIndex)info.st_size);
    unsigned char *dest = CFDataGetMutableBytePtr(bytes);
    size_t remaining = (size_t)info.st_size;
    while (remaining) {
        ssize_t got = read(fd, dest, remaining);
        if (got < 0 && errno == EINTR)
            continue;
        if (got <= 0) {
            CFRelease(bytes);
            if (!got)
                errno = EINVAL;
            return NULL;
        }
        remaining -= (size_t)got;
        dest += got;
    }
    CFPropertyListRef root = CFPropertyListCreateWithData(NULL, bytes, kCFPropertyListImmutable, NULL, NULL);
    CFRelease(bytes);
    CFNumberRef version = field(root, CFSTR("version"), CFNumberGetTypeID());
    CFDictionaryRef parsed = field(root, CFSTR("slots"), CFDictionaryGetTypeID());
    int number;
    if (!version || !CFNumberGetValue(version, kCFNumberIntType, &number) || number != STATE_VERSION)
        parsed = NULL;
    for (unsigned slot = 0; parsed && slot < SAVE_STATE_SLOT_COUNT; slot++) {
        CFTypeRef saved = CFDictionaryGetValue(parsed, slot_key(slot));
        if (!saved)
            continue;
        CFDataRef id = field(saved, CFSTR("payload"), CFDataGetTypeID());
        if (!id || CFDataGetLength(id) != SAVE_STATE_DIGEST_SIZE ||
            !field(saved, CFSTR("records"), CFDictionaryGetTypeID()))
            parsed = NULL;
    }
    if (parsed)
        CFRetain(parsed);
    if (root)
        CFRelease(root);
    if (!parsed)
        errno = EINVAL;
    return parsed;
}

int save_state_open(const char *cartridge_path)
{
    save_state_reset();
    if (slots)
        CFRelease(slots);
    slots = new_dictionary();
    read_only = dirty = 0;
    memset(metadata_rewrites, 0, sizeof metadata_rewrites);
    sidecar_path[0] = '\0';
    if (!cartridge_path || !*cartridge_path)
        return 0;
    int length = snprintf(sidecar_path, sizeof sidecar_path, "%s.state", cartridge_path);
    if (length < 0 || (size_t)length >= sizeof sidecar_path) {
        sidecar_path[0] = '\0';
        read_only = 1;
        errno = ENAMETOOLONG;
        return -1;
    }
    int fd = open(sidecar_path, O_RDONLY | O_NONBLOCK);
    if (fd < 0) {
        if (errno == ENOENT)
            return 0;
        read_only = 1;
        return -1;
    }
    CFDictionaryRef parsed = read_slots(fd);
    int error = errno;
    close(fd);
    if (!parsed) {
        read_only = 1;
        errno = error;
        return -1;
    }
    CFRelease(slots);
    slots = CFDictionaryCreateMutableCopy(NULL, 0, parsed);
    CFRelease(parsed);
    return 0;
}

static int flush_state(void)
{
    if (!dirty)
        return 0;
    if (read_only) {
        errno = EROFS;
        return -1;
    }
    if (!sidecar_path[0])
        return 0;
    int number = STATE_VERSION;
    CFNumberRef version = CFNumberCreate(NULL, kCFNumberIntType, &number);
    const void *keys[] = {CFSTR("version"), CFSTR("slots")};
    const void *values[] = {version, slots};
    CFDictionaryRef root = CFDictionaryCreate(NULL, keys, values, 2,
        &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
    CFDataRef bytes = CFPropertyListCreateData(NULL, root, kCFPropertyListBinaryFormat_v1_0, 0, NULL);
    CFRelease(root);
    CFRelease(version);
    int status = -1;
    if (!bytes) {
        errno = EIO;
        return -1;
    }
    CFIndex size = CFDataGetLength(bytes);
    if (size > STATE_MAX_BYTES)
        errno = EFBIG;
    else
        status = file_store(sidecar_path, CFDataGetBytePtr(bytes), (size_t)size);
    int error = errno;
    CFRelease(bytes);
    if (!status)
        dirty = 0;
    else
        errno = error;
    return status;
}

int save_state_publish(unsigned slot, const unsigned char *previous,
                       const unsigned char *digest, int from_gameplay)
{
    CFStringRef key = slot_key(slot);
    if (!key || !digest) {
        errno = EINVAL;
        return -1;
    }
    /* The cartridge can already use the new digest even if the flush failed. */
    if (!from_gameplay && previous && metadata_rewrites[slot].valid &&
        !memcmp(metadata_rewrites[slot].previous, previous, SAVE_STATE_DIGEST_SIZE) &&
        matching_records(key, digest))
        return flush_state();

    metadata_rewrites[slot].valid = 0;
    CFDictionaryRef records = from_gameplay ? active : matching_records(key, previous);
    if (records && CFDictionaryGetCount(records)) {
        CFDictionaryRef snapshot = CFDictionaryCreateCopy(NULL, records);
        CFDataRef id = CFDataCreate(NULL, digest, SAVE_STATE_DIGEST_SIZE);
        const void *keys[] = {CFSTR("payload"), CFSTR("records")};
        const void *values[] = {id, snapshot};
        CFDictionaryRef saved = CFDictionaryCreate(NULL, keys, values, 2,
            &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
        CFDictionarySetValue(slots, key, saved);
        CFRelease(saved);
        CFRelease(id);
        CFRelease(snapshot);
        if (!from_gameplay) {
            memcpy(metadata_rewrites[slot].previous, previous, SAVE_STATE_DIGEST_SIZE);
            metadata_rewrites[slot].valid = 1;
        }
        dirty = 1;
    } else if (CFDictionaryContainsKey(slots, key)) {
        CFDictionaryRemoveValue(slots, key);
        dirty = 1;
    }
    return flush_state();
}
