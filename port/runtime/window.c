/* The window (docs/native/design.md "Runtime: Memory"): 4 GB reserved
 * inaccessible, the DS's regions committed at their DS offsets. Main RAM
 * is one shared-memory object mapped at each of its mirrors, so a write
 * through 0x027ffc3c is a write to 0x023ffc3c as on the DS. The I/O range
 * stays inaccessible: the rewritten C reaches registers through
 * khdays_io_load/store, and a fault there is an access the rewrite missed. */
#include "window.h"

#include <fcntl.h>
#include <mach/mach.h>
#include <mach/mach_vm.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

unsigned char *khdays_window;

static int map_fixed(khdays_ref at, size_t size, int fd, off_t off)
{
    void *p = mmap(khdays_window + at, size, PROT_READ | PROT_WRITE,
                   MAP_FIXED | (fd < 0 ? MAP_ANON | MAP_PRIVATE : MAP_SHARED), fd, off);
    if (p == MAP_FAILED) {
        perror("window: mmap");
        return -1;
    }
    return 0;
}

int window_init(void)
{
    void *base = mmap(NULL, WINDOW_SIZE, PROT_NONE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if (base == MAP_FAILED) {
        perror("window: reserve");
        return -1;
    }
    khdays_window = base;
    char name[64];
    snprintf(name, sizeof name, "/ffta2-ram-%d", (int)getpid());
    int fd = shm_open(name, O_RDWR | O_CREAT | O_EXCL, 0600);
    if (fd < 0) {
        perror("window: shm_open");
        return -1;
    }
    shm_unlink(name);
    if (ftruncate(fd, MAIN_RAM_SIZE) != 0) {
        perror("window: ftruncate");
        return -1;
    }
    for (khdays_ref at = MAIN_RAM; at < MAIN_RAM_END; at += MAIN_RAM_SIZE)
        if (map_fixed(at, MAIN_RAM_SIZE, fd, 0) != 0)
            return -1;
    close(fd);
    /* DTCM sits over a main RAM mirror */
    if (map_fixed(DTCM, DTCM_SIZE, -1, 0) || map_fixed(STACKS, STACKS_SIZE, -1, 0))
        return -1;
    /* the ITCM: one 32 KB object at 0x00000000 and at 0x01ff8000 (the DS
     * mirrors it through 0x01ffffff; the SDK's dummy DMA reads address 0) */
    snprintf(name, sizeof name, "/ffta2-itcm-%d", (int)getpid());
    fd = shm_open(name, O_RDWR | O_CREAT | O_EXCL, 0600);
    if (fd < 0) {
        perror("window: shm_open");
        return -1;
    }
    shm_unlink(name);
    if (ftruncate(fd, ITCM_SIZE) != 0 || map_fixed(0, ITCM_SIZE, fd, 0) || map_fixed(ITCM, ITCM_SIZE, fd, 0))
        return -1;
    close(fd);
    return 0;
}

int window_map(khdays_ref at, size_t size)
{
    return map_fixed(at, size, -1, 0);
}

int window_range_accessible(khdays_ref at, size_t size, int writable)
{
    if (!khdays_window || size > WINDOW_SIZE - at)
        return 0;

    /* Inspect the current mappings, including VRAM remaps and stack guards. */
    mach_vm_address_t cursor = (mach_vm_address_t)(uintptr_t)(khdays_window + at);
    const mach_vm_address_t end = cursor + size;
    const vm_prot_t required = writable ? VM_PROT_WRITE : VM_PROT_READ;
    while (cursor < end) {
        mach_vm_address_t region = cursor;
        mach_vm_size_t length;
        vm_region_basic_info_data_64_t info;
        mach_msg_type_number_t count = VM_REGION_BASIC_INFO_COUNT_64;
        mach_port_t object = MACH_PORT_NULL;
        kern_return_t status = mach_vm_region(mach_task_self(), &region, &length, VM_REGION_BASIC_INFO_64,
                                             (vm_region_info_t)&info, &count, &object);
        if (MACH_PORT_VALID(object))
            mach_port_deallocate(mach_task_self(), object);
        if (status != KERN_SUCCESS || region > cursor || length <= cursor - region ||
            !(info.protection & required))
            return 0;
        cursor = region + length;
    }
    return 1;
}

void *window_host(khdays_ref r, size_t size)
{
    (void)size;
    return khdays_window + r;
}

khdays_ref khdays_reference(const void *host)
{
    const unsigned char *p = host;
    if (p < khdays_window || p >= khdays_window + WINDOW_SIZE) {
        fprintf(stderr, "khdays_reference: %p is not in the window\n", host);
        abort();
    }
    return (khdays_ref)(p - khdays_window);
}

int window_load_file(khdays_ref at, const char *path, size_t max)
{
    FILE *f = fopen(path, "rb");
    if (!f) {
        perror(path);
        return -1;
    }
    size_t n = fread(khdays_window + at, 1, max, f);
    fclose(f);
    return (int)n;
}
