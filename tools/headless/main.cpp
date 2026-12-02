// ffta2-play: headless, deterministic DS player for agents.
//
// Runs a ROM in the melonDS core with no window or audio device. Frames
// advance only on command. Commands are JSON lines (one object per line,
// one reply per command) read from stdin (--control), a script file
// (--script), or a Unix socket (--control-socket) that tools/play.py uses.

#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <zlib.h>

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Args.h"
#include "NDS.h"
#include "NDSCart.h"
#include "Platform.h"
#include "Savestate.h"
#include "SPI_Firmware.h"

namespace melonDS::Platform
{
void SetHeadlessLogLevel(int level);
void SetHeadlessSavePath(const std::string& path);
}

using namespace melonDS;

static const char* kButtons[] = {"A", "B", "SELECT", "START", "RIGHT", "LEFT",
                                 "UP", "DOWN", "R", "L", "X", "Y"};

// ---------------------------------------------------------------------------
// Flat JSON object parsing: string, number and bool values only.

using JsonObject = std::map<std::string, std::string>;

static bool parse_json_line(const std::string& line, JsonObject& out, std::string& err)
{
    size_t i = 0;
    auto skip = [&] { while (i < line.size() && isspace((unsigned char)line[i])) i++; };
    auto parse_string = [&](std::string& s) -> bool {
        if (line[i] != '"') return false;
        i++;
        while (i < line.size() && line[i] != '"')
        {
            if (line[i] == '\\' && i + 1 < line.size()) i++;
            s += line[i++];
        }
        if (i >= line.size()) return false;
        i++;
        return true;
    };
    skip();
    if (i >= line.size() || line[i] != '{') { err = "expected '{'"; return false; }
    i++;
    skip();
    if (i < line.size() && line[i] == '}') return true;
    while (i < line.size())
    {
        skip();
        std::string key, value;
        if (!parse_string(key)) { err = "expected key string"; return false; }
        skip();
        if (i >= line.size() || line[i] != ':') { err = "expected ':'"; return false; }
        i++;
        skip();
        if (i < line.size() && line[i] == '"')
        {
            if (!parse_string(value)) { err = "unterminated string"; return false; }
        }
        else
        {
            while (i < line.size() && line[i] != ',' && line[i] != '}') value += line[i++];
            while (!value.empty() && isspace((unsigned char)value.back())) value.pop_back();
        }
        out[key] = value;
        skip();
        if (i < line.size() && line[i] == ',') { i++; continue; }
        if (i < line.size() && line[i] == '}') return true;
        err = "expected ',' or '}'";
        return false;
    }
    err = "unexpected end of line";
    return false;
}

static std::string json_escape(const std::string& s)
{
    std::string out;
    for (char c : s)
    {
        if (c == '"' || c == '\\') { out += '\\'; out += c; }
        else if (c == '\n') out += "\\n";
        else out += c;
    }
    return out;
}

static std::string error_reply(const std::string& msg)
{
    return "{\"error\":\"" + json_escape(msg) + "\"}";
}

// ---------------------------------------------------------------------------
// PNG output (RGB, zlib from the system).

static void put_be32(std::vector<unsigned char>& v, uint32_t x)
{
    v.push_back(x >> 24); v.push_back(x >> 16); v.push_back(x >> 8); v.push_back(x);
}

static void put_chunk(std::vector<unsigned char>& out, const char* type, const std::vector<unsigned char>& data)
{
    put_be32(out, (uint32_t)data.size());
    size_t start = out.size();
    out.insert(out.end(), type, type + 4);
    out.insert(out.end(), data.begin(), data.end());
    uint32_t crc = crc32(0, out.data() + start, (uInt)(out.size() - start));
    put_be32(out, crc);
}

static bool write_png(const std::string& path, const std::vector<uint32_t>& pixels, int w, int h)
{
    std::vector<unsigned char> raw;
    raw.reserve((size_t)(w * 3 + 1) * h);
    for (int y = 0; y < h; y++)
    {
        raw.push_back(0);
        for (int x = 0; x < w; x++)
        {
            uint32_t p = pixels[(size_t)y * w + x];
            raw.push_back((p >> 16) & 0xFF);
            raw.push_back((p >> 8) & 0xFF);
            raw.push_back(p & 0xFF);
        }
    }
    uLongf zlen = compressBound((uLong)raw.size());
    std::vector<unsigned char> z(zlen);
    if (compress2(z.data(), &zlen, raw.data(), (uLong)raw.size(), 6) != Z_OK) return false;
    z.resize(zlen);

    std::vector<unsigned char> png = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    std::vector<unsigned char> ihdr;
    put_be32(ihdr, w); put_be32(ihdr, h);
    ihdr.insert(ihdr.end(), {8, 2, 0, 0, 0});
    put_chunk(png, "IHDR", ihdr);
    put_chunk(png, "IDAT", z);
    put_chunk(png, "IEND", {});
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(png.data(), 1, png.size(), f) == png.size();
    fclose(f);
    return ok;
}

// ---------------------------------------------------------------------------
// Watchpoints. Every ARM9 load or store (and ARM9 DMA access) that leaves the
// TCMs goes through the virtual NDS::ARM9Read/Write8/16/32, so a subclass
// sees each one with the CPU state at that moment.

struct WriteHit
{
    uint64_t frame;
    uint32_t addr, val, pc, lr, sp;
    uint32_t stack[8];             // the words at sp, sp+4, ... when the write happened
    int size;
    bool thumb, dma, read;
};

// Execution probes capture registers and optional RAM snapshots before an ARM9 instruction.
unsigned int Ffta2ProbeFirst = 0, Ffta2ProbeLast = 0;

struct ProbeAddress
{
    int reg, index;
    uint32_t base, offset, pointer_offset;
    int length;
    bool deref;
    uint32_t mask, expected;
};

struct ExecProbe
{
    std::vector<ProbeAddress> snapshots;
    std::vector<ProbeAddress> filters;
};

struct ExecHit
{
    uint64_t frame;
    uint32_t pc;
    std::array<uint32_t, 16> regs;
    std::vector<std::string> snapshots;
};

class WatchNDS : public NDS
{
public:
    WatchNDS(NDSArgs&& args, void* userdata) : NDS(std::move(args), userdata) {}

    struct Watch
    {
        uint32_t start, end;         // [start, end)
        uint32_t pc_lo, pc_hi;       // record only writes whose pc is in range (0, 0: any)
        uint32_t lr_lo, lr_hi;       // likewise for lr
        bool reads, writes;
    };
    std::vector<Watch> watches;
    std::vector<WriteHit> hits;
    size_t dropped = 0;
    const uint64_t* frame = nullptr;
    std::map<uint32_t, ExecProbe> probes;
    std::vector<ExecHit> exec_hits;
    size_t probe_bytes = 0;
    size_t probes_dropped = 0;

    void probe(const ARM& cpu, uint32_t pc)
    {
        auto found = probes.find(pc);
        if (found == probes.end()) return;
        const auto& spec = found->second;
        for (const auto& filter : spec.filters)
        {
            uint32_t addr = resolve_probe_address(cpu, filter);
            if (!probe_ram(addr, 4) || (ViewRead32(addr) & filter.mask) != filter.expected) return;
        }
        if (exec_hits.size() >= 8192 || probe_bytes >= 8 * 1024 * 1024)
        {
            probes_dropped++;
            return;
        }
        ExecHit hit {frame ? *frame : 0, pc, {}, {}};
        memcpy(hit.regs.data(), cpu.R, sizeof cpu.R);
        static const char hex[] = "0123456789abcdef";
        for (const auto& snapshot : spec.snapshots)
        {
            auto& bytes = hit.snapshots.emplace_back();
            uint32_t addr = resolve_probe_address(cpu, snapshot);
            if (!probe_ram(addr, snapshot.length)) continue;
            bytes.reserve(2 * snapshot.length);
            for (int i = 0; i < snapshot.length; i++)
            {
                uint8_t value = ViewRead8(addr + i);
                bytes.push_back(hex[value >> 4]);
                bytes.push_back(hex[value & 15]);
            }
            probe_bytes += bytes.size();
        }
        exec_hits.push_back(std::move(hit));
    }

    void ARM9Write8(u32 addr, u8 val) override { check(addr, 1, val, false); NDS::ARM9Write8(addr, val); }
    void ARM9Write16(u32 addr, u16 val) override { check(addr, 2, val, false); NDS::ARM9Write16(addr, val); }
    void ARM9Write32(u32 addr, u32 val) override { check(addr, 4, val, false); NDS::ARM9Write32(addr, val); }
    u8 ARM9Read8(u32 addr) override { u8 v = NDS::ARM9Read8(addr); if (reading) check(addr, 1, v, true); return v; }
    u16 ARM9Read16(u32 addr) override { u16 v = NDS::ARM9Read16(addr); if (reading) check(addr, 2, v, true); return v; }
    u32 ARM9Read32(u32 addr) override { u32 v = NDS::ARM9Read32(addr); if (reading) check(addr, 4, v, true); return v; }
    bool reading = false;            // any watch on reads: keeps the hot read path cheap

private:
    bool probe_ram(uint32_t addr, uint32_t length) const
    {
        return (addr >= 0x02000000 && addr < 0x02400000 && length <= 0x02400000 - addr) ||
               (InDtcm(addr) && InDtcm(addr + length - 1));
    }

    uint32_t resolve_probe_address(const ARM& cpu, const ProbeAddress& spec)
    {
        uint32_t addr = spec.reg == -1 ? spec.base : cpu.R[spec.reg];
        if (spec.deref)
        {
            addr += spec.pointer_offset;
            if (!probe_ram(addr, 4)) return 0;
            addr = ViewRead32(addr);
        }
        if (spec.index != -1) addr += cpu.R[spec.index];
        return addr + spec.offset;
    }

    void check(uint32_t addr, int size, uint32_t val, bool read)
    {
        if (watches.empty()) return;
        // The bus ignores the low address bits of halfword and word writes.
        uint32_t a = addr & ~(uint32_t)(size - 1);
        for (auto& w : watches)
        {
            if (a >= w.end || a + size <= w.start) continue;
            if (read ? !w.reads : !w.writes) continue;
            bool thumb = (ARM9.CPSR & 0x20) != 0;
            // R[15] runs two instructions ahead of the executing one.
            uint32_t pc = ARM9.R[15] - (thumb ? 4u : 8u), lr = ARM9.R[14];
            if (w.pc_hi && (pc < w.pc_lo || pc >= w.pc_hi)) continue;
            if (w.lr_hi && (lr < w.lr_lo || lr >= w.lr_hi)) continue;
            if (hits.size() >= 100000) { dropped++; return; }
            WriteHit h {frame ? *frame : 0, a, val, pc, lr, ARM9.R[13], {}, size, thumb, DMAsRunning(0), read};
            // Saved return addresses of the callers, for writes made by a shared setter.
            for (int i = 0; i < 8; i++) h.stack[i] = peek32(h.sp + 4 * i);
            hits.push_back(h);
            return;
        }
    }

    // Reads without side effects: DTCM (where the stack lives) or main RAM.
    uint32_t peek32(uint32_t a)
    {
        a &= ~3u;
        if ((a & ARM9.DTCMMask) == ARM9.DTCMBase)
        {
            uint32_t v;
            memcpy(&v, &ARM9.DTCM[a & (DTCMPhysicalSize - 1)], 4);
            return v;
        }
        if ((a >> 24) == 0x02) return NDS::ARM9Read32(a);
        return 0;
    }

public:
    // The ARM9's view for the player's read and write commands: DTCM (which
    // the bus functions do not see) when the address is in it, else the bus,
    // bypassing the watches.
    bool InDtcm(uint32_t a) const { return (a & ARM9.DTCMMask) == ARM9.DTCMBase; }
    u8 ViewRead8(uint32_t a)
    {
        return InDtcm(a) ? ARM9.DTCM[a & (DTCMPhysicalSize - 1)] : NDS::ARM9Read8(a);
    }
    uint32_t ViewRead32(uint32_t a)
    {
        return ViewRead8(a) | (uint32_t)ViewRead8(a + 1) << 8 | (uint32_t)ViewRead8(a + 2) << 16 |
               (uint32_t)ViewRead8(a + 3) << 24;
    }
    void ViewWrite8(uint32_t a, u8 v)
    {
        if (InDtcm(a)) ARM9.DTCM[a & (DTCMPhysicalSize - 1)] = v;
        else NDS::ARM9Write8(a, v);
    }
};

void Ffta2ProbeArm9(const ARM& cpu, unsigned int pc)
{
    static_cast<WatchNDS&>(cpu.NDS).probe(cpu, pc);
}

struct Player
{
    std::unique_ptr<WatchNDS> nds;
    std::string rom_path;
    std::string rom_sha1;
    uint64_t frame = 0;
    FILE* movie = nullptr;
    FILE* trace = nullptr;             // per-frame TSV rows (trace_start)
    std::vector<uint32_t> trace_words; // addresses read after each frame
    std::vector<int16_t> audio;
    bool capture_audio = false;
    bool quit = false;

    bool boot(const std::string& path, const std::string& sav_path, std::string& err);
    void run_frames(int n, uint32_t pressed, bool touching, int tx, int ty);
    std::string handle(const JsonObject& cmd);
};

static bool parse_pad(const std::string& pad, uint32_t& mask, std::string& err)
{
    mask = 0;
    std::stringstream ss(pad);
    std::string name;
    while (std::getline(ss, name, ','))
    {
        while (!name.empty() && isspace((unsigned char)name.front())) name.erase(name.begin());
        while (!name.empty() && isspace((unsigned char)name.back())) name.pop_back();
        if (name.empty()) continue;
        for (auto& c : name) c = (char)toupper((unsigned char)c);
        bool found = false;
        for (int b = 0; b < 12; b++)
            if (name == kButtons[b]) { mask |= 1u << b; found = true; }
        if (!found) { err = "unknown button '" + name + "'"; return false; }
    }
    return true;
}

static std::string sha1_hex(const std::vector<unsigned char>& data)
{
    // Small SHA-1 so the player can report which ROM it is running.
    uint32_t h[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
    std::vector<unsigned char> m(data);
    uint64_t bits = (uint64_t)data.size() * 8;
    m.push_back(0x80);
    while (m.size() % 64 != 56) m.push_back(0);
    for (int i = 7; i >= 0; i--) m.push_back((unsigned char)(bits >> (i * 8)));
    auto rol = [](uint32_t x, int n) { return (x << n) | (x >> (32 - n)); };
    for (size_t off = 0; off < m.size(); off += 64)
    {
        uint32_t w[80];
        for (int i = 0; i < 16; i++)
            w[i] = (m[off + i * 4] << 24) | (m[off + i * 4 + 1] << 16) | (m[off + i * 4 + 2] << 8) | m[off + i * 4 + 3];
        for (int i = 16; i < 80; i++) w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; i++)
        {
            uint32_t f, k;
            if (i < 20) { f = (b & c) | (~b & d); k = 0x5A827999; }
            else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
            else { f = b ^ c ^ d; k = 0xCA62C1D6; }
            uint32_t t = rol(a, 5) + f + e + k + w[i];
            e = d; d = c; c = rol(b, 30); b = a; a = t;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
    }
    char out[41];
    for (int i = 0; i < 5; i++) snprintf(out + i * 8, 9, "%08x", h[i]);
    return out;
}

bool Player::boot(const std::string& path, const std::string& sav_path, std::string& err)
{
    std::ifstream in(path, std::ios::binary);
    if (!in) { err = "cannot open ROM: " + path; return false; }
    std::vector<unsigned char> rom((std::istreambuf_iterator<char>(in)), {});
    rom_path = path;
    rom_sha1 = sha1_hex(rom);

    NDSArgs args;
    args.Firmware = Firmware(0);
    args.JIT = std::nullopt;
    nds = std::make_unique<WatchNDS>(std::move(args), this);
    nds->frame = &frame;

    std::unique_ptr<u8[]> romdata(new u8[rom.size()]);
    memcpy(romdata.get(), rom.data(), rom.size());
    NDSCart::NDSCartArgs cartargs {};
    std::vector<unsigned char> sav;
    if (!sav_path.empty())
    {
        std::ifstream sin(sav_path, std::ios::binary);
        if (sin)
        {
            sav.assign(std::istreambuf_iterator<char>(sin), {});
            cartargs.SRAM = std::make_unique<u8[]>(sav.size());
            memcpy(cartargs.SRAM.get(), sav.data(), sav.size());
            cartargs.SRAMLength = (u32)sav.size();
        }
        Platform::SetHeadlessSavePath(sav_path);
    }
    auto cart = NDSCart::ParseROM(std::move(romdata), (u32)rom.size(), this, std::move(cartargs));
    if (!cart) { err = "failed to parse ROM"; return false; }
    nds->SetNDSCart(std::move(cart));
    nds->Reset();
    nds->SetupDirectBoot("ffta2.nds");
    // Fixed clock so runs are reproducible.
    nds->RTC.SetDateTime(2008, 6, 24, 12, 0, 0);
    nds->Start();
    return true;
}

void Player::run_frames(int n, uint32_t pressed, bool touching, int tx, int ty)
{
    for (int i = 0; i < n; i++)
    {
        nds->SetKeyMask(~pressed & 0xFFF);
        if (touching) nds->TouchScreen((u16)tx, (u16)ty);
        else nds->ReleaseScreen();
        nds->RunFrame();
        int avail = nds->SPU.GetOutputSize();
        if (avail > 0)
        {
            std::vector<int16_t> buf((size_t)avail * 2);
            int got = nds->SPU.ReadOutput(buf.data(), avail);
            if (capture_audio) audio.insert(audio.end(), buf.begin(), buf.begin() + got * 2);
        }
        if (movie)
        {
            uint32_t rec[3] = {pressed, touching ? 1u : 0u, (uint32_t)((ty << 16) | (tx & 0xFFFF))};
            fwrite(rec, sizeof(rec), 1, movie);
        }
        if (trace)
        {
            fprintf(trace, "%llu\t%03x\t%d\t%d\t%d", (unsigned long long)frame, pressed & 0xFFF,
                    touching ? 1 : 0, touching ? tx : 0, touching ? ty : 0);
            for (uint32_t a : trace_words) fprintf(trace, "\t%08x", nds->ViewRead32(a));
            fputc('\n', trace);
        }
        frame++;
    }
}

static bool write_wav(const std::string& path, const std::vector<int16_t>& s, int rate)
{
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return false;
    uint32_t data_len = (uint32_t)(s.size() * 2);
    auto w32 = [&](uint32_t v) { fwrite(&v, 4, 1, f); };
    auto w16 = [&](uint16_t v) { fwrite(&v, 2, 1, f); };
    fwrite("RIFF", 1, 4, f); w32(36 + data_len); fwrite("WAVEfmt ", 1, 8, f);
    w32(16); w16(1); w16(2); w32(rate); w32(rate * 4); w16(4); w16(16);
    fwrite("data", 1, 4, f); w32(data_len);
    fwrite(s.data(), 2, s.size(), f);
    fclose(f);
    return true;
}

static int get_int(const JsonObject& c, const char* key, int def)
{
    auto it = c.find(key);
    return it == c.end() ? def : (int)strtol(it->second.c_str(), nullptr, 0);
}

static std::string get_str(const JsonObject& c, const char* key, const std::string& def = "")
{
    auto it = c.find(key);
    return it == c.end() ? def : it->second;
}

std::string Player::handle(const JsonObject& c)
{
    std::string cmd = get_str(c, "cmd");
    std::string err;
    char buf[256];

    if (cmd == "step" || cmd == "press")
    {
        uint32_t mask;
        if (!parse_pad(get_str(c, "pad"), mask, err)) return error_reply(err);
        int frames = get_int(c, "frames", cmd == "press" ? 2 : 1);
        if (frames < 0) return error_reply("frames must be >= 0");
        run_frames(frames, mask, false, 0, 0);
        if (cmd == "press") run_frames(get_int(c, "release", 10), 0, false, 0, 0);
    }
    else if (cmd == "touch")
    {
        int x = get_int(c, "x", -1), y = get_int(c, "y", -1);
        if (x < 0 || x > 255 || y < 0 || y > 191) return error_reply("touch x must be 0-255 and y 0-191");
        uint32_t mask;
        if (!parse_pad(get_str(c, "pad"), mask, err)) return error_reply(err);
        run_frames(get_int(c, "frames", 2), mask, true, x, y);
        run_frames(get_int(c, "release", 10), 0, false, 0, 0);
    }
    else if (cmd == "shot")
    {
        std::string path = get_str(c, "path");
        if (path.empty()) return error_reply("shot needs path");
        std::string screen = get_str(c, "screen", "both");
        int scale = get_int(c, "scale", 1);
        if (scale < 1 || scale > 8) return error_reply("scale must be 1-8");
        int fb = nds->GPU.FrontBuffer;
        u32* top = nds->GPU.Framebuffer[fb][0].get();
        u32* bot = nds->GPU.Framebuffer[fb][1].get();
        if (!top || !bot) return error_reply("no framebuffer yet; step first");
        std::vector<u32*> screens;
        if (screen == "top") screens = {top};
        else if (screen == "bottom") screens = {bot};
        else if (screen == "both") screens = {top, bot};
        else return error_reply("screen must be top, bottom or both");
        int w = 256 * scale, h = 192 * scale * (int)screens.size();
        std::vector<uint32_t> px((size_t)w * h);
        for (size_t s = 0; s < screens.size(); s++)
            for (int y = 0; y < 192 * scale; y++)
                for (int x = 0; x < w; x++)
                    px[(s * 192 * scale + y) * w + x] = screens[s][(y / scale) * 256 + x / scale];
        if (!write_png(path, px, w, h)) return error_reply("cannot write " + path);
        return "{\"path\":\"" + json_escape(path) + "\"}";
    }
    else if (cmd == "read")
    {
        uint32_t addr = (uint32_t)strtoul(get_str(c, "addr").c_str(), nullptr, 16);
        int len = get_int(c, "len", 1);
        if (len < 1 || len > 65536) return error_reply("len must be 1-65536");
        std::string hex;
        for (int i = 0; i < len; i++)
        {
            snprintf(buf, sizeof buf, "%02x", nds->ViewRead8(addr + i));
            hex += buf;
        }
        return "{\"hex\":\"" + hex + "\"}";
    }
    else if (cmd == "write")
    {
        uint32_t addr = (uint32_t)strtoul(get_str(c, "addr").c_str(), nullptr, 16);
        std::string hex = get_str(c, "hex");
        if (hex.size() % 2) return error_reply("hex must have an even number of digits");
        for (size_t i = 0; i < hex.size(); i += 2)
            nds->ViewWrite8(addr + (uint32_t)(i / 2), (u8)strtoul(hex.substr(i, 2).c_str(), nullptr, 16));
    }
    else if (cmd == "watch")
    {
        uint32_t addr = (uint32_t)strtoul(get_str(c, "addr").c_str(), nullptr, 16);
        int len = get_int(c, "len", 1);
        if (len < 1) return error_reply("len must be >= 1");
        auto hex = [&](const char* k) { return (uint32_t)strtoul(get_str(c, k, "0").c_str(), nullptr, 16); };
        std::string kind = get_str(c, "kind", "w");
        if (kind != "w" && kind != "r" && kind != "rw") return error_reply("kind must be w, r or rw");
        bool r = kind.find('r') != std::string::npos, w = kind.find('w') != std::string::npos;
        nds->watches.push_back({addr, addr + (uint32_t)len, hex("pc_lo"), hex("pc_hi"),
                                hex("lr_lo"), hex("lr_hi"), r, w});
        nds->reading = nds->reading || r;
    }
    else if (cmd == "unwatch")
    {
        nds->watches.clear();
        nds->reading = false;
    }
    else if (cmd == "hits")
    {
        // Returns and clears the recorded writes, oldest first.
        std::string out = "{\"frame\":" + std::to_string(frame) + ",\"dropped\":" +
                          std::to_string(nds->dropped) + ",\"hits\":[";
        for (size_t i = 0; i < nds->hits.size(); i++)
        {
            const WriteHit& h = nds->hits[i];
            snprintf(buf, sizeof buf,
                     "%s{\"frame\":%llu,\"addr\":\"%08x\",\"size\":%d,\"val\":\"%0*x\","
                     "\"pc\":\"%08x\",\"lr\":\"%08x\",\"sp\":\"%08x\",\"kind\":\"%s\",\"thumb\":%s,\"dma\":%s,\"stack\":[",
                     i ? "," : "", (unsigned long long)h.frame, h.addr, h.size, h.size * 2, h.val,
                     h.pc, h.lr, h.sp, h.read ? "r" : "w", h.thumb ? "true" : "false", h.dma ? "true" : "false");
            out += buf;
            for (int k = 0; k < 8; k++)
            {
                snprintf(buf, sizeof buf, "%s\"%08x\"", k ? "," : "", h.stack[k]);
                out += buf;
            }
            out += "]}";
        }
        out += "]}";
        nds->hits.clear();
        nds->dropped = 0;
        return out;
    }
    else if (cmd == "probe" || cmd == "probe_read" || cmd == "probe_filter")
    {
        auto hex = [&](const char* key, const char* def = "0") {
            return (uint32_t)strtoul(get_str(c, key, def).c_str(), nullptr, 16);
        };
        uint32_t pc = hex("pc");
        if (pc == 0 || pc >= 0xfffffffe || pc % 2) return error_reply("invalid probe PC");
        if (cmd == "probe")
        {
            nds->probes.try_emplace(pc);
            Ffta2ProbeFirst = nds->probes.begin()->first;
            Ffta2ProbeLast = nds->probes.rbegin()->first + 1;
        }
        else
        {
            auto found = nds->probes.find(pc);
            if (found == nds->probes.end()) return error_reply("register the probe PC first");
            ProbeAddress spec {get_int(c, "reg", -1), get_int(c, "index", -1),
                               hex("base"), hex("offset"), hex("pointer_offset"), get_int(c, "len", 4),
                               get_str(c, "deref") == "true", hex("mask", "ffffffff"),
                               hex("expected")};
            if (spec.reg < -1 || spec.reg > 15 || spec.index < -1 || spec.index > 15 ||
                (spec.reg == -1 && spec.base == 0) || spec.length < 1 || spec.length > 65536)
                return error_reply("invalid probe address or length");
            auto& list = cmd == "probe_read" ? found->second.snapshots : found->second.filters;
            if (list.size() >= 8) return error_reply("too many probe reads or filters");
            list.push_back(spec);
        }
    }
    else if (cmd == "probe_hits")
    {
        std::ostringstream out;
        out << "{\"dropped\":" << nds->probes_dropped << ",\"hits\":[";
        bool first_hit = true;
        for (const auto& hit : nds->exec_hits)
        {
            if (!first_hit) out << ',';
            first_hit = false;
            out << "{\"frame\":" << hit.frame << ",\"pc\":" << hit.pc << ",\"regs\":[";
            for (size_t i = 0; i < hit.regs.size(); i++)
            {
                if (i) out << ',';
                out << hit.regs[i];
            }
            out << "],\"memory\":[";
            for (size_t i = 0; i < hit.snapshots.size(); i++)
            {
                if (i) out << ',';
                out << '"' << hit.snapshots[i] << '"';
            }
            out << "]}";
        }
        out << "]}";
        nds->exec_hits.clear();
        nds->probe_bytes = nds->probes_dropped = 0;
        return out.str();
    }
    else if (cmd == "save")
    {
        std::string path = get_str(c, "path");
        Savestate st;
        if (!nds->DoSavestate(&st) || st.Error) return error_reply("savestate failed");
        st.Finish();
        FILE* f = fopen(path.c_str(), "wb");
        if (!f) return error_reply("cannot write " + path);
        fwrite(&frame, sizeof frame, 1, f);
        fwrite(st.Buffer(), 1, st.Length(), f);
        fclose(f);
    }
    else if (cmd == "load")
    {
        std::string path = get_str(c, "path");
        std::ifstream in(path, std::ios::binary);
        if (!in) return error_reply("cannot open " + path);
        std::vector<char> data((std::istreambuf_iterator<char>(in)), {});
        if (data.size() < sizeof frame) return error_reply("state file too short");
        uint64_t f;
        memcpy(&f, data.data(), sizeof f);
        Savestate st(data.data() + sizeof f, (u32)(data.size() - sizeof f), false);
        if (st.Error || !nds->DoSavestate(&st) || st.Error) return error_reply("loadstate failed");
        frame = f;
    }
    else if (cmd == "record_start")
    {
        if (movie) fclose(movie);
        movie = fopen(get_str(c, "path").c_str(), "wb");
        if (!movie) return error_reply("cannot open movie file");
    }
    else if (cmd == "record_stop")
    {
        if (movie) fclose(movie);
        movie = nullptr;
    }
    else if (cmd == "trace_start")
    {
        // One TSV row per emulated frame from now on: frame, the pad mask
        // applied (hex, bit n = kButtons[n]), touch, x, y, then the 32-bit
        // word at each address in "words" (comma-separated hex), read after
        // the frame. "names" (comma-separated) heads those columns.
        if (trace) fclose(trace);
        trace_words.clear();
        std::stringstream ws(get_str(c, "words")), ns(get_str(c, "names"));
        std::string w, n, head = "frame\tkeys\ttouch\tx\ty";
        while (std::getline(ws, w, ','))
        {
            if (w.empty()) continue;
            trace_words.push_back((uint32_t)strtoul(w.c_str(), nullptr, 16));
            head += "\t" + (std::getline(ns, n, ',') && !n.empty() ? n : w);
        }
        trace = fopen(get_str(c, "path").c_str(), "w");
        if (!trace) return error_reply("cannot open trace file");
        fprintf(trace, "%s\n", head.c_str());
    }
    else if (cmd == "trace_stop")
    {
        if (trace) fclose(trace);
        trace = nullptr;
    }
    else if (cmd == "audio")
    {
        audio.clear();
        capture_audio = true;
        run_frames(get_int(c, "frames", 60), 0, false, 0, 0);
        capture_audio = false;
        if (!write_wav(get_str(c, "path"), audio, 32768)) return error_reply("cannot write wav");
        return "{\"path\":\"" + json_escape(get_str(c, "path")) + "\"}";
    }
    else if (cmd == "info")
    {
        snprintf(buf, sizeof buf, "{\"frame\":%llu,\"rom\":\"%s\",\"sha1\":\"%s\"}",
                 (unsigned long long)frame, json_escape(rom_path).c_str(), rom_sha1.c_str());
        return buf;
    }
    else if (cmd == "quit")
    {
        quit = true;
        return "{\"ok\":true}";
    }
    else
        return error_reply("unknown cmd '" + cmd + "'");

    snprintf(buf, sizeof buf, "{\"frame\":%llu}", (unsigned long long)frame);
    return buf;
}

static std::string handle_line(Player& p, const std::string& line)
{
    JsonObject cmd;
    std::string err;
    if (!parse_json_line(line, cmd, err)) return error_reply("bad json: " + err);
    return p.handle(cmd);
}

static int serve_socket(Player& p, const std::string& path)
{
    int srv = socket(AF_UNIX, SOCK_STREAM, 0);
    sockaddr_un addr {};
    addr.sun_family = AF_UNIX;
    if (path.size() >= sizeof addr.sun_path) { fprintf(stderr, "socket path too long\n"); return 1; }
    strcpy(addr.sun_path, path.c_str());
    unlink(path.c_str());
    if (bind(srv, (sockaddr*)&addr, sizeof addr) < 0 || listen(srv, 4) < 0)
    {
        perror("socket");
        return 1;
    }
    fprintf(stderr, "listening on %s\n", path.c_str());
    while (!p.quit)
    {
        int fd = accept(srv, nullptr, nullptr);
        if (fd < 0) continue;
        FILE* io = fdopen(fd, "r+");
        char* line = nullptr;
        size_t cap = 0;
        while (!p.quit && getline(&line, &cap, io) > 0)
        {
            std::string reply = handle_line(p, line) + "\n";
            fputs(reply.c_str(), io);
            fflush(io);
        }
        free(line);
        fclose(io);
    }
    close(srv);
    unlink(path.c_str());
    return 0;
}

static void usage()
{
    fprintf(stderr,
            "usage: ffta2-play --rom <file.nds> [--sav <file>] "
            "(--control | --script <file.jsonl> | --control-socket <path>) [--verbose]\n");
}

int main(int argc, char** argv)
{
    std::string rom, sav, script, sock;
    bool control = false;
    for (int i = 1; i < argc; i++)
    {
        std::string a = argv[i];
        auto next = [&]() -> std::string { return i + 1 < argc ? argv[++i] : ""; };
        if (a == "--rom") rom = next();
        else if (a == "--sav") sav = next();
        else if (a == "--script") script = next();
        else if (a == "--control-socket") sock = next();
        else if (a == "--control") control = true;
        else if (a == "--verbose") Platform::SetHeadlessLogLevel(Platform::LogLevel::Debug);
        else if (a == "--headless") {}
        else { usage(); return 2; }
    }
    if (rom.empty() || (!control && script.empty() && sock.empty())) { usage(); return 2; }

    Player p;
    std::string err;
    if (!p.boot(rom, sav, err)) { fprintf(stderr, "%s\n", err.c_str()); return 1; }

    if (!sock.empty()) return serve_socket(p, sock);

    std::ifstream file;
    std::istream* in = &std::cin;
    if (!script.empty())
    {
        file.open(script);
        if (!file) { fprintf(stderr, "cannot open %s\n", script.c_str()); return 1; }
        in = &file;
    }
    std::string line;
    while (!p.quit && std::getline(*in, line))
    {
        if (line.empty() || line[0] == '#') continue;
        printf("%s\n", handle_line(p, line).c_str());
        fflush(stdout);
    }
    return 0;
}
