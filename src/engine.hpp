#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include <array>
#include <string>
#include <memory>
#include <stdexcept>
#include <cstdint>
#include <filesystem>
namespace lf {
using std::sin, std::cos, std::sqrt, std::pow, std::max, std::min, std::abs;
namespace fs = std::filesystem;
constexpr float pi = 3.14159265f, tau = 2 * pi;
inline float sat(float a) { return std::clamp(a, 0.f, 1.f); }
inline float S(float a, float b, float t) {
    float x = sat((t - a) / (b - a));
    return x * x * (3 - 2 * x);
}
struct V {
    float x = 0, y = 0, z = 0;
    V operator+(V b) const { return {x + b.x, y + b.y, z + b.z}; }
    V operator-(V b) const { return {x - b.x, y - b.y, z - b.z}; }
    V operator*(float t) const { return {x * t, y * t, z * t}; }
    V operator*(V b) const { return {x * b.x, y * b.y, z * b.z}; }
};
inline V cross(V a, V b) { return {a.y * b.z - b.y * a.z, a.z * b.x - b.z * a.x, a.x * b.y - a.y * b.x}; }
inline float dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V norm(V a) { return a * (1.f / sqrt(max(1e-14f, dot(a, a)))); }
inline V mix(V a, V b, float t) { return a + (b - a) * t; }
inline V ring(float a) { return {cos(a), 0, sin(a)}; }
constexpr V up{0, 1, 0}, white{1, 1, 1};
struct F {
    V xyz;
    float w;
};
enum Kind { Slash, Storm, Tide, Glacier, Eclipse, Inferno, Nova, Sanctum, Comet, Spiral, Beam, Sparks };
struct Preset {
    const char *name, *desc, *color, *edge;
    float peak;
};
inline constexpr Preset presets[] = {
    {"slash", "Sweeping crescent of plasma and drifting embers", "ff4e0e", "ffcf65", .39f},
    {"storm", "Branching electric discharge with ground arcs", "228cff", "95faff", .36f},
    {"tide", "Twin curling waves, foam and ballistic spray", "008b98", "8dfff2", .43f},
    {"glacier", "Staggered faceted crystals and frost splinters", "208fc6", "bbffff", .52f},
    {"eclipse", "Lensed rotating accretion disk and inward stars", "6c36ff", "ff9954", .53f},
    {"inferno", "Ray-marched expanding flame, soot and embers", "ff4208", "ffb32c", .32f},
    {"nova", "Radial shock rings and radiant spokes", "ff3916", "ffda85", .3f},
    {"sanctum", "Rising aurora, rotating sigils and motes", "00ad75", "adffb8", .54f},
    {"comet", "Ballistic descent, streaming tail and impact", "fa3510", "ffbe45", .43f},
    {"spiral", "Helical wind ribbons and spiralling dust", "633dff", "df91ff", .42f},
    {"beam", "Gathering energy and a horizontal arcane beam", "d51a8d", "ffaddd", .44f},
    {"sparks", "Directional particles with drag and gravity", "fe6516", "ffe68e", .35f}};
inline constexpr const char *const kDefaultStyles[] = {"default", nullptr};
inline constexpr const char *const kSlashStyles[] = {"default", "blade", nullptr};
inline constexpr const char *const kStormStyles[] = {"default", "cage", "rift", nullptr};
inline constexpr const char *const kEclipseStyles[] = {"default", "sun", "ring", nullptr};
inline constexpr const char *const kNovaStyles[] = {"default", "sphere", "slice", nullptr};
inline constexpr const char *const kSanctumStyles[] = {"default", "lotus", "portal", "pillars", nullptr};
inline constexpr const char *const kCometStyles[] = {"default", "drop", "skimmer", nullptr};
inline constexpr const char *const kSpiralStyles[] = {"default", "vortex", "galaxy", "dragon", nullptr};
inline constexpr const char *const kBeamStyles[] = {"default", "railgun", "lance", nullptr};
inline const char *const *stylesFor(int kind) {
    switch (kind) {
    case Slash:
        return kSlashStyles;
    case Storm:
        return kStormStyles;
    case Eclipse:
        return kEclipseStyles;
    case Nova:
        return kNovaStyles;
    case Sanctum:
        return kSanctumStyles;
    case Comet:
        return kCometStyles;
    case Spiral:
        return kSpiralStyles;
    case Beam:
        return kBeamStyles;
    default:
        return kDefaultStyles;
    }
}
inline int styleIndex(int kind, const std::string &name) {
    const char *const *list = stylesFor(kind);
    for (int i = 0; list[i]; ++i)
        if (name == list[i])
            return i;
    return -1;
}
struct Key {
    float t, power, scale, angle;
    V offset;
};
struct Layer {
    int kind = 0, style = 0;
    float start = 0, duration = 2, scale = 1, power = 1, density = 1, angle = 0, pitch = 0, roll = 0,
          twist = 1;
    std::vector<Key> keys;
    bool custom = false;
    std::array<V, 4> curve{};
    uint32_t seed = 0;
    V pos{}, to{}, color{}, edge{};
    float phase(float t) const { return (t - start) / duration; }
    V path(float t) const {
        if (!custom)
            return {-2.95f * cos(t * pi), .23f + 2.93f * sin(t * pi),
                    .48f * sin(2 * pi * t) + .3f * sin(t * 7 + (seed % 5713) * .011f)};
        float h = 1 - t;
        return curve[0] * (h * h * h) + curve[1] * (3 * h * h * t) + curve[2] * (3 * h * t * t) +
               curve[3] * (t * t * t);
    }
    V at(float u) const { return mix(pos, to, S(0, 1, u)); }
    // 局部关键帧平滑插值。每个子样本都重新求值，渲染和灯光使用相同变换。
    Layer sample(float u) const {
        Layer a = *this;
        if (keys.empty())
            return a;
        auto next =
            std::lower_bound(keys.begin(), keys.end(), u, [](const Key &k, float v) { return k.t < v; });
        const Key &r = next == keys.end() ? keys.back() : *next;
        const Key &l = next == keys.begin() ? keys.front() : *(next - 1);
        float x = l.t == r.t ? 0 : S(l.t, r.t, u);
        a.power *= l.power + (r.power - l.power) * x;
        a.scale *= l.scale + (r.scale - l.scale) * x;
        a.angle += l.angle + (r.angle - l.angle) * x;
        V delta = mix(l.offset, r.offset, x);
        a.pos = a.pos + delta;
        a.to = a.to + delta;
        return a;
    }
};
struct Job {
    int w = 960, h = 540, fps = 60, samples = 2, bg = 0, steps = 32;
    float seconds = 2.5f, exposure = 1, bloom = .75f, shutter = .65f, yaw = 0, orbit = 0, pitch = .21f,
          distance = 8, fov = 42, target = 1.35f, dolly = 0, shake = 0;
    bool warp = false;
    std::vector<Layer> layers;
};
struct Camera {
    F eye, right, top, front;
};
struct Vertex {
    V p;
    float mode;
    V c;
    float a;
    float u, v, s, t;
};
struct Draw {
    std::vector<Vertex> solid, fx;
    Camera cam;
    void generate(const Job &, float);
};
struct Glow {
    V center;
    float energy;
};
Glow light(const Layer &, float);
struct Renderer {
    struct Impl;
    std::unique_ptr<Impl> p;
    Renderer(const Job &);
    ~Renderer();
    const std::string &adapter() const;
    std::vector<uint8_t> frame(float);
};
void png(const fs::path &, int, int, const std::vector<uint8_t> &);
} // namespace lf
