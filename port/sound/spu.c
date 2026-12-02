/* The ARM7's sound registers and DS-rate output, on the native event clock. */
#include "spu.h"

#include <stdio.h>
#include <stdlib.h>

#include "file_store.h"
#include "mix_ds.h"
#include "window.h"

enum { SAMPLE_CYCLES = 1024, BUFFER_FRAMES = 256 };
static KhdaysSoundHw hardware;
static uint64_t now, next_sample;
static SpuOutput output;
static int16_t buffer[BUFFER_FRAMES][SPU_CHANNELS];
static unsigned int buffered;
static FileStore wave;
static int wave_cleanup_registered;
static uint32_t wave_bytes;
static int wave_failed;

static const uint8_t *sound_memory(uint32_t address, int channel)
{
    (void)channel;
    if (address >= 0x02000000 && address < 0x03000000)
        return khdays_window + (0x02000000 | (address & 0x003fffff));
    if (address >= 0x037f8000 && address < 0x03810000)
        return khdays_window + address;
    return NULL;
}

static void write_wave_frames(void)
{
    if (!wave.stream || wave_failed)
        return;
    size_t frame_size = sizeof buffer[0];
    if (UINT32_MAX - 36u - wave_bytes < buffered * frame_size) {
        fprintf(stderr, "sound: WAV reached the RIFF size limit\n");
        wave_failed = 1;
        return;
    }
    size_t written = fwrite(buffer, frame_size, buffered, wave.stream);
    wave_bytes += (uint32_t)(written * frame_size);
    if (written != buffered) {
        perror("sound: write WAV");
        wave_failed = 1;
    }
}

static void wave_word(unsigned char *out, uint32_t value)
{
    for (unsigned int i = 0; i < 4; i++)
        out[i] = (unsigned char)(value >> (i * 8));
}

static void discard_wave(void)
{
    file_store_discard(&wave);
}

int spu_finish_wave(void)
{
    if (!wave.stream)
        return 1;
    write_wave_frames();
    if (wave_failed) {
        discard_wave();
        return 0;
    }
    unsigned char header[44] = {
        'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ',
        16, 0, 0, 0, 1, 0, SPU_CHANNELS, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        SPU_CHANNELS * 2, 0, 16, 0, 'd', 'a', 't', 'a',
    };
    wave_word(header + 4, 36 + wave_bytes);
    wave_word(header + 24, SPU_SAMPLE_RATE);
    wave_word(header + 28, SPU_SAMPLE_RATE * sizeof buffer[0]);
    wave_word(header + 40, wave_bytes);
    if (fseek(wave.stream, 0, SEEK_SET) || fwrite(header, sizeof header, 1, wave.stream) != 1) {
        perror("sound: write WAV header");
        discard_wave();
        return 0;
    }
    if (file_store_commit(&wave) != 0) {
        perror(wave.path);
        return 0;
    }
    return 1;
}

int spu_open_wave(const char *path)
{
    if (wave.stream) {
        fprintf(stderr, "sound: a WAV capture is already open\n");
        return 0;
    }
    if (!wave_cleanup_registered) {
        if (atexit(discard_wave) != 0) {
            fprintf(stderr, "sound: could not register WAV cleanup\n");
            return 0;
        }
        wave_cleanup_registered = 1;
    }
    if (file_store_begin(&wave, path) != 0 || fseek(wave.stream, 44, SEEK_SET) != 0) {
        perror(path);
        discard_wave();
        return 0;
    }
    wave_bytes = 0;
    wave_failed = 0;
    return 1;
}

void spu_set_output(SpuOutput sink)
{
    output = sink;
}

KhdaysSoundHw *spu_reset(uint64_t cycle)
{
    khdays_sound_hw_reset(&hardware, sound_memory);
    hardware.clock = cycle;
    now = cycle;
    next_sample = (cycle / SAMPLE_CYCLES + 1) * SAMPLE_CYCLES;
    buffered = 0;
    return &hardware;
}

static void step(uint64_t cycle)
{
    hardware.clock = cycle;
    khdays_sound_hw_step(&hardware, (uint32_t)(cycle - now));
    now = cycle;
}

void spu_advance(uint64_t cycle)
{
    while (next_sample <= cycle) {
        step(next_sample);
        next_sample += SAMPLE_CYCLES;
        if (!wave.stream && !output)
            continue;
        khdays_sound_mix_ds(&hardware, NULL, 1.0f, buffer[buffered++]);
        if (buffered == BUFFER_FRAMES) {
            write_wave_frames();
            if (output)
                output(buffer[0], buffered);
            buffered = 0;
        }
    }
    if (now < cycle)
        step(cycle);
}
