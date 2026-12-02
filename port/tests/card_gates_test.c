/* Exercise the native card gate loader and queue without booting a ROM. */
#include "../runtime/card.c"

#include <assert.h>
#include <unistd.h>

static void load_text(const char *path, const char *text, int expected)
{
    FILE *file = fopen(path, "w");
    assert(file && fputs(text, file) >= 0 && !fclose(file));
    int result = card_load_gates(path);
    if (result != expected) {
        unlink(path);
        fprintf(stderr, "Gate load returned %d, expected %d for %s\n", result, expected, text);
        exit(1);
    }
}

static unsigned int take_gate(unsigned int address, unsigned int now)
{
    int next = next_gate(address, now);
    assert(next >= 0);
    return gates[next].count;
}

int main(void)
{
    char path[] = "/tmp/ffta2-card-gates.XXXXXX";
    int fd = mkstemp(path);
    assert(fd >= 0 && !close(fd));

    load_text(path, " \t\r\n0x20 100\r\n10 77\n0020 102", 0);
    assert(next_gate(0x20, 39) == -1);
    assert(take_gate(0x20, 40) == 100);

    const char *invalid[] = {
        "10 1\n20",
        "10 1 more\n",
        "100000000 1\n",
        "10 4294967296\n",
        "-10 1\n",
        "10 -1\n",
    };
    for (size_t i = 0; i < sizeof invalid / sizeof invalid[0]; i++)
        load_text(path, invalid[i], -1);
    assert(take_gate(0x20, 42) == 102);
    assert(take_gate(0x10, 77) == 77);
    assert(next_gate(0x20, 120) == -1);

    load_text(path, "20 5\nffffffff 4294967295\n", 0);
    assert(take_gate(0x20, 5) == 5);
    assert(take_gate(UINT_MAX, UINT_MAX) == UINT_MAX);
    assert(next_gate(0x10, 100) == -1);

    FILE *many = fopen(path, "w");
    assert(many);
    for (unsigned int address = 8192; address > 0; address--)
        assert(fprintf(many, "%x %u\n", address, address) > 0);
    assert(!fclose(many));
    assert(card_load_gates(path) == 0);
    assert(take_gate(1, 1) == 1 && take_gate(8192, 8192) == 8192);

    load_text(path, "", 0);
    assert(next_gate(0x20, 120) == -1);
    assert(!unlink(path));
    puts("Replay gate validation, ordering, and reloads passed.");
    return 0;
}
