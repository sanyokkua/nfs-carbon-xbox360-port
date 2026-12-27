// SPDX-License-Identifier: MIT
// Copyright (c) 2026 sanyokkua and contributors
// What this game draws with, read from the player's own files for gpu/prepare.h: the effects in the archives, their vertex layouts from
// the program's table, and the few shaders inside the program. How: docs/PORTING-carbon.md, "Graphics made ready ahead".
#include <algorithm>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>

#include "gpu/prepare.h"
#include "x360.h"

namespace
{
using Bytes = std::vector<uint8_t>;

Bytes read_file(const std::string &path)
{
    std::ifstream f(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(f), {}};
}

// The game's directory of its archives: 24-byte entries, sorted by the name's hash.
struct Entry { uint32_t name, archive, sector, sector_again, size, checksum; };
uint32_t name_hash(const std::string &name)
{
    uint32_t h = ~0u;
    for (char c : name) h = h * 33 + (uint8_t)toupper(c);
    return h;
}

struct Image                                // default.xex as it lies in memory
{
    static constexpr uint32_t BASE = 0x82000000;
    Bytes bytes;
    uint32_t word(uint32_t address) const
    {
        uint32_t v = 0;
        if (address >= BASE && address - BASE + 4 <= bytes.size()) memcpy(&v, &bytes[address - BASE], 4);
        return __builtin_bswap32(v);
    }
    uint8_t byte(uint32_t address) const { return address >= BASE && address - BASE < bytes.size() ? bytes[address - BASE] : 0; }
    std::string text(uint32_t address) const
    {
        std::string s;
        for (; byte(address) && s.size() < 256; address++) s += (char)byte(address);
        return s;
    }
    std::vector<uint32_t> code(uint32_t address, uint32_t dwords) const
    {
        std::vector<uint32_t> w(dwords);
        for (uint32_t i = 0; i < dwords; i++) w[i] = word(address + i * 4);
        return w;
    }
};

// The blend modes, as RB_BLENDCONTROL values. The program makes the state of a texture's kind of blending with one constant each, in the function
// at 0x824FF728 (source factor in the high half of a byte, destination in the low one); they are read out of those instructions.
std::vector<uint32_t> blend_modes(const Image &image)
{
    const auto constant = [&](uint32_t at) { return image.word(at) & 0xFFFF; };                         // of a `li` or `oris`
    const auto factors = [](uint32_t both) { return (both >> 4 & 15) | (both & 15) << 8; };
    std::vector<uint32_t> modes = {0x00010001};                                                         // Direct3D's default: no blending
    for (uint32_t both : {constant(0x824FF80C), constant(0x824FF820) >> 4, constant(0x824FF82C), constant(0x824FF838), constant(0x824FF740)})
        modes.push_back(factors(both) | factors(both) << 16);
    const uint32_t alpha = constant(0x82505504) | constant(0x82505510) << 8;                            // pictures with an own factor for alpha
    modes.push_back(factors(constant(0x824FF80C)) | alpha << 16);
    return modes;
}

// The program's table of effects: a name and the parts of a vertex, from which it makes the Direct3D layout.
using Layout = std::vector<gpu::VertexElement>;
std::map<uint32_t, Layout> layouts(const Image &image)
{
    constexpr uint32_t EFFECTS = 0x82B7470C, COUNT = 22, ENTRY = 204, NAME = 196;
    constexpr uint32_t TYPES = 0x82B75914, USAGES = 0x82B75940, INDICES = 0x82B7599C;       // by the table's own type and usage numbers
    constexpr uint32_t SIZES[] = {4, 8, 12, 16, 4, 4, 8, 4, 8, 4};
    std::map<uint32_t, Layout> all;
    for (uint32_t i = 0; i < COUNT; i++)
    {
        const uint32_t entry = EFFECTS + i * ENTRY;
        Layout layout;
        uint32_t offset = 0, last = ~0u;
        for (uint32_t k = 0; k < 16; k++)
        {
            const uint32_t stream = image.word(entry + 4 + k * 12), type = image.word(entry + 8 + k * 12), usage = image.word(entry + 12 + k * 12);
            if (type >= std::size(SIZES) || usage >= 32) break;             // the list's end
            if (stream != last) offset = 0, last = stream;
            layout.push_back({stream, offset, image.word(TYPES + type * 4), image.word(USAGES + usage * 4), image.byte(INDICES + usage)});
            offset += SIZES[type];
        }
        all[name_hash("fx\\" + image.text(image.word(entry + NAME)) + ".o")] = layout;
    }
    return all;
}
}   // namespace

bool gpu::port_draw_recipe(const std::string &game_dir, const std::string &image_dir, DrawRecipe &recipe, std::string &error)
{
    const Image image{read_file(image_dir + "/image.bin")};
    const std::map<uint32_t, Layout> known = layouts(image);
    const Bytes directory = read_file(game_dir + "/NFS/ZDIR.BIN");
    if (image.bytes.empty() || directory.size() < sizeof(Entry)) return error = "the game's files cannot be read", false;

    auto add = [&](const std::vector<uint32_t> &vertex, const std::vector<uint32_t> &pixel, bool rectangle) {
        for (const DrawPair &p : recipe.pairs) if (p.vertex == vertex && p.pixel == pixel) return;
        recipe.pairs.push_back({vertex, pixel, rectangle});
    };
    std::map<uint32_t, std::ifstream> archives;
    size_t effects = 0;
    for (size_t at = 0; at + sizeof(Entry) <= directory.size(); at += sizeof(Entry))
    {
        Entry e;
        memcpy(&e, &directory[at], sizeof e);
        if (e.size < 1024 || e.size > 4 << 20) continue;
        auto [file, fresh] = archives.try_emplace(e.archive);
        if (fresh) file->second.open(game_dir + "/NFS/ZZDATA" + std::to_string(e.archive) + ".BIN", std::ios::binary);
        std::ifstream &f = file->second;
        uint32_t magic = 0;
        f.clear(), f.seekg((std::streamoff)e.sector * 2048);
        if (!f.read((char *)&magic, 4)) return error = "ZZDATA" + std::to_string(e.archive) + ".BIN cannot be read", false;
        if (__builtin_bswap32(magic) != 0xA3D70141) continue;
        Bytes data(e.size);
        f.seekg((std::streamoff)e.sector * 2048);
        if (!f.read((char *)data.data(), e.size)) return error = "ZZDATA" + std::to_string(e.archive) + ".BIN is cut short", false;
        std::string problem;
        const std::vector<EffectPass> passes = read_effect(data.data(), data.size(), problem);
        if (passes.empty()) { x360_log("game", "effect %08x: %s", e.name, problem.c_str()); continue; }
        effects++;
        const auto own = known.find(e.name);
        for (const EffectPass &p : passes)
        {
            recipe.originals.push_back(p.vertex);
            const std::vector<uint32_t> fits = own != known.end() ? with_layout(p.vertex, own->second) : std::vector<uint32_t>();
            if (!fits.empty()) { add(fits, p.pixel.code, false); continue; }
            // Its own vertices lack something: Direct3D puts zeros there. Or it is drawn with another effect's: any that has it all.
            if (own != known.end()) add(with_layout(p.vertex, own->second, true), p.pixel.code, false);
            for (const auto &[name, layout] : known)
                if (const std::vector<uint32_t> other = with_layout(p.vertex, layout); !other.empty()) add(other, p.pixel.code, false);
        }
    }
    if (!effects) return error = "no effects were found in the game's archives", false;

    // Movies and the like: position and texture coordinates.
    const Layout flat = {{0, 0, 0x2A23B9, 0, 0}, {0, 12, 0x2C23A5, 5, 0}};
    const std::vector<DiscShader> inside = find_containers(image.bytes.data(), image.bytes.size());
    for (const DiscShader &v : inside)
        for (const DiscShader &p : inside)
            if (!v.pixel && p.pixel)
                if (const std::vector<uint32_t> fits = with_layout(v, flat); !fits.empty()) add(fits, p.code, false);
    for (const DiscShader &v : inside) if (!v.pixel) recipe.originals.push_back(v);
    // Direct3D's own, for clears and copies; as long as the game loads them, with the empty instruction at their end.
    add(normal_form(image.code(0x8204E7E8, 27)), image.code(0x8204E7C4, 9), true);
    recipe.blends = blend_modes(image);
    recipe.float_scene = true;
    x360_log("game", "%zu effects, %zu pairs of shaders", effects, recipe.pairs.size());
    return true;
}
