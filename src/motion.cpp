#include "engine.hpp"
namespace lf {
// 事件使用独立随机流。根据绝对时间求位置，跳帧预览与顺序渲染一致。
struct RNG {
    unsigned state;
    float operator()() {
        unsigned k = (state += 0x9e3779b9u);
        k = (k ^ (k >> 16)) * 0x7feb352du;
        k = (k ^ (k >> 15)) * 0x846ca68bu;
        return ((k ^ (k >> 16)) >> 8) * (1.f / 16777216);
    }
    float sym() { return 2 * (*this)() - 1; }
};

static V cometPath(float t, int style) {
    if (style == 1) {
        float h = 1 - sat(t / .45f);
        return {-.38f * h, .08f + 5.75f * h, .22f * h};
    }
    if (style == 2) {
        float s = sat(t / .82f);
        return {-4.8f + 9.6f * s, 1.45f + .55f * sin(pi * s), .55f - 1.1f * s};
    }
    float h = 1 - sat(t / .47f);
    return {-3.7f * h, .12f + 3.45f * h + .59f * h * (1 - h), 1.2f * h};
}
static V orient(V p, float yaw, float pitch, float roll) {
    V r0 = ring(yaw), a0 = up, f0 = ring(yaw + pi * .5f);
    float cp = cos(pitch), sp = sin(pitch);
    V a1 = a0 * cp + f0 * sp, f1 = f0 * cp - a0 * sp;
    float cr = cos(roll), sr = sin(roll);
    V r2 = r0 * cr + a1 * sr, a2 = a1 * cr - r0 * sr;
    return r2 * p.x + a2 * p.y + f1 * p.z;
}
Glow light(const Layer &l, float u) {
    V p = up;
    float e = 1;
    float gate = S(0, .16f, u) * S(1, .62f, u);
    switch (l.kind) {
    case Slash:
        p = l.path(S(.055f, .58f, u));
        e = 4 + 5 * S(.49, .6, u);
        break;
    case Storm:
        e = (.55f + 7 * S(.1, .19, u) * (.76f + .24f * cos(u * 94)) + 5 * S(.43, .49, u) * S(.6, .49, u));
        break;
    case Inferno:
        e = 14 * S(.75, .13, u);
        break;
    case Eclipse:
        return {l.at(u) + up * (1.58f * l.scale),
                (l.style == 1 ? (6 + 8 * S(.1, .5, u)) : (3 + 14 * S(.82, .88, u) * S(.96, .88, u))) * gate};
    case Comet:
        p = cometPath(u, l.style) + up * .36f;
        e = l.style == 2 ? 4.5f : 4 + 9 * S(.43, .49, u);
        break;
    case Glacier:
        e = 5;
        break;
    case Tide:
        e = 3;
        break;
    case Nova:
        e = 6.5f * S(.78, .11, u);
        break;
    case Beam:
        p = {0, (l.style == 0 && l.pitch == 0 && l.roll == 0) ? 1.27f : 0.f, 0};
        e = 5;
        break;
    default:
        e = 2.5f;
    }
    return {l.at(u) + orient(p, l.angle, l.pitch, l.roll) * l.scale, e * gate};
}
struct Painter {
    Draw &d;
    const Layer &l;
    float u;
    V origin, right, axis, forward, camX, camY;
    float P, salt;
    Painter(Draw &out, const Layer &layer, float time)
        : d(out), l(layer), u(time), origin(l.at(u)), camX(d.cam.right.xyz), camY(d.cam.top.xyz),
          P(l.power * S(0, .045f, u) * S(1, .88f, u)), salt((l.seed % 5713) * .011f) {
        V r0 = ring(l.angle), a0 = up, f0 = ring(l.angle + pi * .5f);
        float cp = cos(l.pitch), sp = sin(l.pitch);
        V a1 = a0 * cp + f0 * sp, f1 = f0 * cp - a0 * sp;
        float cr = cos(l.roll), sr = sin(l.roll);
        right = r0 * cr + a1 * sr;
        axis = a1 * cr - r0 * sr;
        forward = f1;
    }
    V world(V p) { return origin + (right * p.x + axis * p.y + forward * p.z) * l.scale; }
    void quad(V a, V b, V c, V e, V rgb, float alpha, float mode, float x0 = -1, float x1 = 1,
              float aux = 0) {
        if (alpha <= .0001f)
            return;
        Vertex A{a, mode, rgb, alpha, x0, -1, u * 3, salt + aux},
            B{b, mode, rgb, alpha, x0, 1, u * 3, salt + aux};
        Vertex C{c, mode, rgb, alpha, x1, 1, u * 3, salt + aux},
            D{e, mode, rgb, alpha, x1, -1, u * 3, salt + aux};
        d.fx.insert(d.fx.end(), {A, B, C, A, C, D});
    }
    void line(V a, V b, float w, V rgb, float alpha) {
        if (alpha <= .0001f)
            return;
        a = world(a);
        b = world(b);
        V n = norm(cross(b - a, d.cam.front.xyz)) * (w * l.scale);
        quad(a - n, a + n, b + n, b - n, rgb, alpha, 0, -.68, .68);
    }
    void dotFX(V p, float r, V rgb, float a, float mode = 1) {
        if (a <= .0001f)
            return;
        p = world(p);
        V x = camX * (r * l.scale), y = camY * (r * l.scale);
        quad(p - x - y, p - x + y, p + x + y, p + x - y, rgb, a, mode);
    }
    template <class Func>
    void ribbon(Func f, float begin, float end, int count, float w, V rgb, float a, float mode,
                float extra = 0, bool closed = false) {
        if (end <= begin || a < .001)
            return;
        V lastA{}, lastB{};
        for (int i = 0; i <= count; i++) {
            float x = i / float(count), t = begin + (end - begin) * x;
            V p = world(f(t)), v = world(f(t + .001f)) - world(f(t - .001f));
            V n = mode == 3 ? axis : norm(cross(v, d.cam.front.xyz));
            n = n * (l.scale * w * (closed ? 1.f : sqrt(sat(sin(pi * x)))));
            if (i)
                quad(lastA, lastB, p + n, p - n, rgb, a, mode, t - (end - begin) / count, t, extra);
            lastA = p - n;
            lastB = p + n;
        }
    }
    void burst(V start, float age, float strength, int count, V hue, float velocity = 1, float gravity = 1,
               V baseHue = {-1, 0, 0}) {
        if (age < 0 || age > 1.1)
            return;
        RNG r{l.seed + 991u};
        for (int i = 0; i < int(count * l.density); i++) {
            float a = r() * tau, t = age - .096f * r(), life = .18f + .73f * r();
            V v = ring(a) * (1.2f + 7 * r()) + up * (.7f + 7.8f * r());
            float w = .009f + .017f * r(), speed = .34f + .88f * r(), z = r(), k = r();
            if (t <= 0 || t >= life)
                continue;
            auto move = [&](float dt) {
                V p = start + v * (velocity * speed * (1 - expf(-2.1f * dt)) * .48f) -
                      up * (gravity * 7.1f * dt * dt);
                if (p.y < 0)
                    p.y = .012f - .17f * p.y * expf(2 * p.y);
                return p;
            };
            V p = move(t);
            float power = strength * S(life, life * .22f, t) * S(0, .012, t) * (.2f + .95f * z);
            V color = baseHue.x >= 0 ? mix(mix(baseHue, hue, z), white, k * .24f)
                                     : mix(hue, white, k * .67f);
            line(move(max(0.f, t - .014f)), p, w, color, power);
            dotFX(p, w * (2.5f + 2 * k), color, power * .54f);
        }
    }
    void shock(float age, float strength, float radius, float yOff = .033f) {
        if (age <= 0 || age >= 1)
            return;
        float r = radius * (1 - powf(1 - age, 3)), alpha = strength * S(1, .07, age) * S(0, .075, age);
        for (int k = 0; k < 3; k++) {
            auto f = [&](float x) {
                float a = x * tau;
                return ring(a) * (r * (1 - .043f * k) + .025f * sin(a * 13 + u * 7 + k)) +
                       up * (yOff + .012f * k);
            };
            ribbon(f, 0, 1, 150, k ? .021f : .102f, k ? l.edge : l.color, alpha * (k ? .54f : 1.f), 5, k,
                   true);
        }
    }
    void crack(float a, float intensity) {
        if (a < 0)
            return;
        RNG r{l.seed + 407u};
        for (int i = 0; i < 16; i++) {
            float ang = r() * tau;
            V p = up * .023f;
            int steps = 5 + int(r() * 10);
            for (int j = 0; j < steps; j++) {
                V b = p + ring(ang + .8f * r.sym()) * (.06f + .16f * r());
                float bright = intensity * (1 - j / float(steps)) * S(.006 * j, .006 * j + .07, a);
                line(p, b, .013f, l.edge, bright * 1.6f);
                line(p, b, .046f, l.color, bright * .44f);
                p = b;
            }
        }
    }
    void slash() {
        bool blade = l.style == 1;
        float head = blade ? S(.03, .46, u) : S(.055, .58, u);
        float tail = blade ? S(.18, .78, u) : S(.23, .84, u);
        float power = P * S(0, blade ? .09f : .18f, u) * S(blade ? .84f : .89f, blade ? .48f : .57f, u);
        auto f = [&](float t) { return l.path(t); };
        if (blade) {
            // 锋锐剑光模式：极窄高对比刃脊 + 干净弧带 + 速度拖尾
            ribbon(f, tail, head, 112, .36, l.color, power * 2.0f, 5);
            ribbon(f, tail, head, 112, .072, mix(l.edge, white, .55f), power * 3.1f, 0);
            for (int i = 0; i < 6; i++) {
                auto strand = [&](float t) {
                    return f(t) + V{.04f * cos(t * 14 + i), .09f * sin(t * 8 + i * 2.1f),
                                    .06f * cos(t * 9 + i)};
                };
                ribbon(strand, tail + (head - tail) * i * .045f, head, 64, .008f,
                       i % 2 ? l.color : l.edge, power * 1.15f, 0, i);
            }
            dotFX(f(head), .56, mix(l.edge, white, .4f), power * 2.2f);
            burst(f(.997f), (u - .44f) * 2.1f, P * 2.1f, 360, l.edge, .85f, .6f, l.color);
            return;
        }
        ribbon(f, tail, head, 112, .67, l.color, power * 2.19f, 2);
        ribbon(f, tail, head, 96, .054, l.edge, power * 3, 5);
        for (int i = 0; i < 12; i++) {
            auto strand = [&](float t) {
                return f(t) + V{.07f * cos(t * 12 + i), .18f * sin(t * 10 + i * 1.78f + u * 6),
                                .12f * cos(t * 6 + i)};
            };
            ribbon(strand, tail + (head - tail) * i * .032f, head, 75, .009f + .002f * (i % 3),
                   i % 2 ? l.color : l.edge, power * 1.3f, 5, i);
        }
        dotFX(f(head), .84, l.edge, power * 2.4f);
        RNG rnd{l.seed};
        for (int i = 0; i < int(1150 * l.density); i++) {
            float b = .055f + .52f * rnd(), t = u - b;
            V v = {rnd.sym(), rnd.sym() * 2.4f, rnd.sym() * 1.4f};
            float w = .014f + .042f * rnd(), a = rnd();
            if (t < 0 || t > .33f)
                continue;
            V p = f(S(.055, .58, b)) + v * t - up * (6 * t * t);
            if (p.y > 0)
                dotFX(p, w, mix(l.color, l.edge, a), P * S(.33, 0, t) * (.41f + 1.7f * a));
        }
        burst(f(.997f), (u - .53f) * 2, P * 3, 530, l.edge, .77f, 1.f, l.color);
    }
    void lightning() {
        float t = u * 15, fade = P * S(.035, .15, u) * S(.83, .49, u);
        auto bolt = [&](V a, V b, int count, float size, float gain, unsigned seed) {
            RNG rng{seed};
            V prev = a;
            for (int i = 1; i <= count; i++) {
                float x = i / float(count), h = sin(pi * x);
                float offset = rng.sym(), o = rng.sym(), k = rng.sym();
                V pos = mix(a, b, x) +
                        V{.16f * sin(11 * x + salt + t * .88f) + .065f * sin(27 * x + t * 2) + offset * .072f,
                          k * .056f, .17f * cos(12 * x - t) + .09f * o} *
                            (h * min(1.f, size * 31 + .35f));
                line(prev, pos, size * 5.2f, l.color, gain * .19f);
                line(prev, pos, size, mix(l.edge, white, .53f), gain * 2.5f);
                prev = pos;
            }
        };
        if (l.style == 1) {
            // 雷牢模式：6 方位环绕天雷齐降 + 向心汇流弧
            float cageFade = P * S(.02, .12, u) * S(.95, .62, u);
            for (int k = 0; k < 6; k++) {
                float a = k * tau / 6 + salt;
                float onset = k * .065f;
                float pulse = S(onset, onset + .06f, u) * S(onset + .55f, onset + .16f, u) * cageFade;
                if (pulse <= .001f)
                    continue;
                V dst = ring(a) * 1.92f + up * .04f;
                V src = ring(a + .08f) * 2.15f + up * 5.5f;
                bolt(src, dst, 64, .031f, pulse * 2.1f, l.seed + k * 97u);
                bolt(dst, up * .08f, 28, .016f, pulse * 1.3f, l.seed + 500u + k * 41u);
                dotFX(dst, .42f, l.edge, pulse * 1.7f);
            }
            for (int k = 0; k < 6; k++) {
                float a0 = k * tau / 6 + salt, a1 = (k + 1) * tau / 6 + salt;
                float pulse = S(.26, .38, u) * S(.9, .55, u) * cageFade;
                bolt(ring(a0) * 1.92f + up * .12f, ring(a1) * 1.92f + up * .12f, 24, .014f, pulse * 1.2f,
                     l.seed + 900u + k * 19u);
            }
            crack(u - .18f, P * 1.6f * S(.95, .55, u));
            burst(up * .09f, (u - .24f) * 1.55f, P * 1.6f, 680, l.edge, 1.f, 1.f, l.color);
            shock((u - .22f) * 1.45f, P * .85f, 2.5f);
            return;
        }
        if (l.style == 2) {
            // 空间裂隙模式：悬空锯齿次元撕裂 + 横向放电（不产生地面裂纹）
            float open = S(0, .16, u) * S(1, .68, u);
            float span = 3.25f * S(.02, .24, u);
            float rf = P * S(0, .1, u) * S(.96, .58, u);
            V a{-span, 1.95f, 0}, b{span, 1.95f, 0};
            bolt(a, b, 90, .056f, rf * 1.3f, l.seed + 17u);
            bolt(a, b, 90, .018f, rf * 3.0f, l.seed + 17u);
            RNG r{l.seed + 313u};
            for (int i = 0; i < int(24 * l.density); i++) {
                float x = r() * .9f + .05f;
                V pt = mix(a, b, x);
                float side = i % 2 ? 1.f : -1.f;
                V tip = pt + V{r.sym() * .6f, side * (.35f + r() * 1.25f) * open, r.sym() * .45f};
                bolt(pt, tip, 16, .011f, rf * (.35f + .55f * r()), l.seed + i * 53u);
            }
            dotFX({0, 1.95f, 0}, 1.05f * open, l.edge, rf * 1.55f);
            return;
        }
        for (int cycle = 0; cycle < 3; cycle++) {
            float age = u - .045f - cycle * .179f, pulse = S(0, .08, age) * S(.32, .095, age) * fade;
            if (pulse <= 0)
                continue;
            V src{.36f * cos(salt + cycle), 5.4f, .36f * sin(salt + cycle)};
            V dst = up * .034f;
            bolt(src, dst, 85, .038, pulse * 2.4f, l.seed + cycle);
            RNG r{l.seed + unsigned(cycle) * 789u};
            for (int i = 0; i < 30; i++) {
                float x = r() * .91f;
                V a = mix(src, dst, x) +
                      V{.16f * sin(11 * x + salt + t * .88f), 0, .17f * cos(12 * x - t)} * sin(pi * x);
                V b = a + ring(r() * tau) * (.34f + r() * 1.96f) - up * (.37f + r() * 1.21f);
                b.y = max(.02f, b.y);
                bolt(a, b, 23, .011f, pulse * (.16f + .65f * r()), l.seed + i * 31 + cycle);
            }
        }
        dotFX(up * .14f, .78f, l.edge, fade * 2.0f);
        if (origin.y < .85f)
            crack(u - .1f, P * 2 * S(.99, .44, u));
        burst(up * .09f, (u - .132f) * 1.82f, P * 2, 890, l.edge, 1.f, 1.f, l.color);
        shock((u - .13f) * 1.76f, P * .79f, 2.3f);
    }
    V wave(float t, int id) {
        float a = t * 5.25f * l.twist + id * pi + u * 3.4f;
        return ring(a) * (2.61f - 2.4f * t) + up * (.31f + 2.09f * t * t + .16f * sin(t * 13 + id + u * 8) +
                                                    .045f * sin(t * 35 + id * 3 - u * 14));
    }
    void tide() {
        float a = P * S(.01, .23, u) * S(.81, .53, u);
        for (int k = 0; k < 2; k++) {
            auto path = [&](float t) { return wave(t, k); };
            float from = S(.31, .82, u) * .98f, end = S(.0, .56, u);
            ribbon(path, from, end, 129, .62, l.color, a * 1.12f, 3, k);
            auto foam = [&](float t) {
                return path(t) + up * (.34f + .066f * sin(t * 46 - u * 18) + .019f * cos(81 * t - u * 11));
            };
            ribbon(foam, from, end, 123, .085f, l.edge, a * .55f, 5, k);
        }
        RNG r{l.seed + 71u};
        for (int i = 0; i < int(3900 * l.density); i++) {
            float born = .035f + .689f * r(), t = u - born, x = S(.31, .82, born),
                  q = x + (S(.0, .56, born) - x) * r();
            V v{r.sym() * 3, 1.12f + r() * 3.45f, r.sym() * 3};
            float w = .009f + .019f * r(), br = .4f + 1.4f * r(), jitter = r.sym();
            if (t < 0 || t > .32f)
                continue;
            V p = wave(q, i % 2) + up * (.29f + .21f * jitter) + v * t - up * (18 * t * t);
            if (p.y < 0)
                continue;
            V color = mix(l.edge, white, .43f);
            line(p, p - (v - up * (36 * t)) * .008f, w, color,
                 P * br * S(.32, .08, t) * S(0, .035, t) * S(0, .18, born));
        }
        shock(u, P * .61f, 2.7f);
    }
    void ice() {
        RNG r{l.seed + 11u};
        for (int k = 0; k < 37; k++) {
            float a = k * 2.39996f, rad = sqrt(k / 37.f) * 1.66f;
            float start = .057f + .179f * rad + .044f * r(),
                  extent = k ? (.73f + r() * 2.04f) * (1 - .22f * rad) : 3.51f;
            float width = .175f + r() * .27f, slant = .18f + .57f * rad;
            V tilt = norm(up + ring(a) * slant), x = norm(cross(tilt, ring(a + 1))), z = cross(x, tilt);
            float growth = S(start, start + .138, u) * S(.97f - .066f * rad, .72f - .041f * rad, u);
            V root = ring(a) * rad, shoulder = root + tilt * (extent * growth * .73f);
            V tip = root + tilt * (extent * growth) + x * (.063f * growth);
            if (growth <= .01f)
                continue;
            auto face = [&](V p, V q, V s, float aa, float bb, float cc) {
                V color = mix(l.color, l.edge, .10f + .08f * growth);
                auto vert = [&](V v, float m, float n, float h) {
                    return Vertex{world(v), 4, color, min(1.12f, P) * S(0, .32, growth), m, n, h, 0};
                };
                d.solid.insert(d.solid.end(), {vert(p, 0, 0, aa), vert(q, 1, 0, bb), vert(s, 0, 1, cc)});
            };
            auto dir = [&](int i) {
                float phi = a + i * tau / 5;
                return (x * cos(phi) + z * sin(phi)) * (width * growth);
            };
            for (int i = 0; i < 5; i++) {
                V p = dir(i), q = dir(i + 1), A = root + p * .69f, B = root + q * .69f, C = shoulder + p,
                  D = shoulder + q;
                face(A, B, C, 0, 0, .62);
                face(B, C, D, 0, .62, .62);
                face(C, D, tip, .62, .62, 1);
                line(C, tip, .012f, l.edge, P * 1.12f * growth);
            }
            dotFX(tip, .22f, l.edge, P * .67f * growth);
            dotFX(root + up * .08f, .76f, l.color, P * .21f * growth, 6);
        }
        burst(up * .11f, (u - .101f) * 1.39f, P * 1.57f, 1410, l.edge, 1.23f, 1.f, l.color);
        burst(up * .34f, (u - .67f) * 2, P * 1.35f, 980, l.edge, 1.f, 1.f, l.color);
        if (origin.y < .5f)
            crack(u - .067f, P * 1.68f);
        shock((u - .08f) * 1.65f, P * .92f, 2.34f);
    }
    void orbit() {
        RNG r{l.seed};
        float pAbs = abs(l.pitch);
        float lensAmt = 1.f - S(0.f, 1.15f, pAbs);
        float yScale = .28169f + (1.f - .28169f) * sin(min(pAbs, pi * .5f));
        float thetaDisk = .21f - (l.angle + l.roll);
        auto projectCam = [&](float px, float py) {
            V projected = camX * (px * cos(thetaDisk) - py * sin(thetaDisk)) +
                          camY * (px * sin(thetaDisk) + py * cos(thetaDisk));
            return V{dot(projected, right), dot(projected, axis), dot(projected, forward)};
        };
        if (l.style == 1) {
            // 恒星日冕粒子流（无黑洞中心裁切）
            float env = S(.01, .24, u) * S(.98, .82, u);
            for (int i = 0; i < int(950 * l.density); i++) {
                float t0 = r(), a = r() * tau + u * l.twist * (1.2f + 1.8f * r());
                float rr = (.82f + 1.65f * r() * r()) * env;
                float py = sin(a) * rr * (.45f + .55f * yScale), px = cos(a) * rr;
                V p = projectCam(px, py) + up * 1.58f;
                V p0 = projectCam(cos(a - .05f) * rr, sin(a - .05f) * rr * (.45f + .55f * yScale)) + up * 1.58f;
                line(p0, p, .006f + .011f * r(), mix(l.color, l.edge, t0), P * env * (.25f + .85f * t0));
            }
            return;
        }
        if (l.style == 2) {
            // 镂空星轨环粒子节点（严格贴合倾斜椭圆）
            float env = S(.01, .24, u) * S(.98, .82, u);
            for (int i = 0; i < int(650 * l.density); i++) {
                float t0 = r(), a = r() * tau - u * l.twist * 3.6f;
                float rr = (1.32f + .58f * r()) * env;
                V p = projectCam(cos(a) * rr, sin(a) * rr * yScale) + up * 1.58f;
                V p0 = projectCam(cos(a + .04f) * rr, sin(a + .04f) * rr * yScale) + up * 1.58f;
                line(p0, p, .005f + .01f * r(), mix(l.color, l.edge, t0), P * env * (.25f + .8f * t0));
            }
            return;
        }
        for (int i = 0; i < int(1800 * l.density); i++) {
            float t0 = r(), a = r() * tau, w = .005f + .013f * r(), d0 = r(), h = r.sym();
            auto pos = [&](float v) {
                float rr = .97f + 2.13f * d0;
                float theta = a - v * l.twist * 6 / rr;
                V p = ring(theta) * rr;
                // 与吸积盘使用相同的相机平面及倾角，背面粒子在核心处留空。
                float y = p.z * yScale - .56f * lensAmt * expf(-.58f * p.x * p.x) + .16f * h * (.23f + d0);
                p = projectCam(p.x, y);
                return p * (S(.019, .32, v) * S(.888, .697, v)) + up * 1.58f;
            };
            V p = pos(u);
            V delta = p - up * 1.58f;
            float mask = .75f * S(.019, .32, u) * S(.888, .697, u);
            if (dot(delta, delta) < mask * mask)
                continue;
            line(pos(u - .0038f), p, w, mix(l.color, l.edge, t0),
                 P * S(.04, .29, u) * S(.89, .73, u) * (.15f + t0));
        }
        dotFX(up * 1.58f, 1.35f, l.edge, P * 4.5f * S(.85, .89, u) * S(.98, .891, u));
        burst(up * 1.58f, (u - .874f) * 3, P * 1.8f, 670, l.edge, 1, .07f, l.color);
    }
    void aura(bool heal) {
        float gate = P * S(0, .18f, u) * S(1, .68f, u);
        if (heal && l.style == 1) {
            // 莲华模式：3 层绽放曲面花瓣（宽幅光瓣+锐利金边）+ 曼荼罗底环 + 花芯微芒
            float bloom = S(0, .34, u);
            for (int tier = 0; tier < 3; tier++) {
                int petals = tier == 0 ? 6 : tier == 1 ? 8 : 10;
                float rBase = .26f + tier * .24f;
                float rTip = (1.0f + tier * .76f) * (.48f + .52f * bloom);
                float hTip = (1.55f - tier * .36f) * (.38f + .62f * bloom);
                float rot = u * .45f * l.twist * (tier % 2 ? -1.f : 1.f) + tier * .39f;
                for (int p = 0; p < petals; p++) {
                    float a = p * tau / petals + rot;
                    float spread = (tier == 0 ? .25f : .21f);
                    auto spine = [&](float x) {
                        float rad = rBase + (rTip - rBase) * powf(x, .82f);
                        float y = .12f + hTip * sin(pi * .52f * x) - .26f * tier * x * x;
                        return ring(a) * rad + up * y;
                    };
                    ribbon(spine, 0, 1, 20, .24f + tier * .06f,
                           tier == 0 ? l.edge : l.color, gate * (.72f - tier * .08f), 5, p + tier * 20);
                    for (int side : {-1, 1}) {
                        auto edge = [&](float x) {
                            float rad = rBase + (rTip - rBase) * powf(x, .82f);
                            float ang = a + side * spread * sin(pi * x);
                            float y = .14f + hTip * sin(pi * .52f * x) - .28f * tier * x * x;
                            return ring(ang) * rad + up * y;
                        };
                        ribbon(edge, 0, 1, 24, .042f,
                               tier == 0 ? mix(l.edge, white, .3f) : l.edge,
                               gate * (1.25f - tier * .12f), 0, p + tier * 10);
                    }
                }
            }
            for (int k = 0; k < 2; k++) {
                auto rg = [&](float x) { return ring(x * tau) * (1.78f + .40f * k) + up * (.05f + .02f * k); };
                ribbon(rg, 0, 1, 120, k ? .026f : .042f, k ? l.color : l.edge, gate * 1.45f, 5, k, true);
            }
            dotFX(up * .48f, .88f, mix(l.edge, white, .35f), gate * 1.45f);
            RNG rng{l.seed + 55u};
            for (int i = 0; i < int(750 * l.density); i++) {
                float a = rng() * tau, t = rng() + u * (.65f + .55f * rng()), rad = .35f + rng() * 2.1f;
                t -= floorf(t);
                dotFX(ring(a + t * l.twist) * rad + up * (2.6f * t), .015f + .03f * rng(),
                      mix(l.color, l.edge, rng()), gate * sin(pi * t) * 1.15f);
            }
            return;
        }
        if (heal && l.style == 2) {
            // 法阵 / 传送门 / 时钟 / 护盾：精密无缝同心星阵（无遮挡竖向丝带）
            float open = S(0, .16, u);
            float rads[3] = {1.35f, 1.82f, 2.28f};
            for (int k = 0; k < 3; k++) {
                auto rg = [&](float x) { return ring(x * tau) * (rads[k] * open) + up * (.06f + .02f * k); };
                ribbon(rg, 0, 1, 128, k == 1 ? .048f : .026f, k == 1 ? l.edge : l.color,
                       gate * (k == 1 ? 1.85f : 1.35f), 0, k, true);
            }
            // 八芒星 + 双向旋转刻度
            for (int k = 0; k < 8; k++) {
                float a0 = k * tau / 8 + u * 1.1f * l.twist;
                float a1 = (k + 3) * tau / 8 + u * 1.1f * l.twist;
                line(ring(a0) * (1.82f * open) + up * .07f, ring(a1) * (1.82f * open) + up * .07f, .02f,
                     k % 2 ? l.color : l.edge, gate * 1.6f);
            }
            for (int k = 0; k < 36; k++) {
                float a = k * tau / 36 - u * .85f * l.twist;
                float rIn = (k % 3 == 0 ? 1.48f : 1.66f) * open, rOut = (k % 3 == 0 ? 2.18f : 1.98f) * open;
                line(ring(a) * rIn + up * .07f, ring(a) * rOut + up * .07f, k % 3 == 0 ? .022f : .012f,
                     k % 3 == 0 ? l.edge : l.color, gate * 1.65f);
            }
            RNG rng{l.seed + 55u};
            for (int i = 0; i < int(420 * l.density); i++) {
                float a = rng() * tau, t = rng() + u * (.9f + .6f * rng()), rad = 1.2f + rng() * 1.1f;
                t -= floorf(t);
                dotFX(ring(a + t * 2 * l.twist) * rad * open + up * (.1f + 1.45f * t), .012f + .022f * rng(),
                      l.edge, gate * sin(pi * t) * 1.1f);
            }
            return;
        }
        if (heal && l.style == 3) {
            // 光柱圣殿模式：6 根笔直极光石柱 + 尖顶哥特光拱 + 无缝底环
            float rise = S(0, .28, u);
            for (int k = 0; k < 6; k++) {
                float a = k * tau / 6 + salt + u * .12f * l.twist;
                V base = ring(a) * 2.15f;
                V top = base + up * (4.35f * rise);
                auto col = [&](float x) { return mix(base, top, x) + up * .05f; };
                ribbon(col, 0, 1, 24, .32f, k % 2 ? l.color : l.edge, gate * .92f, 5, k, true);
                line(base + up * .05f, top + up * .05f, .048f, mix(l.edge, white, .45f), gate * 1.95f);
                dotFX(base + up * .12f, .44f, l.edge, gate * 1.25f);
                dotFX(top + up * .05f, .38f, l.edge, gate * 1.15f);
                float aNext = (k + 1) * tau / 6 + salt + u * .12f * l.twist;
                V topB = ring(aNext) * 2.15f + up * (4.35f * rise);
                V midPeak = (top + topB) * .5f + up * (.85f * rise);
                line(top + up * .05f, midPeak + up * .05f, .036f, l.edge, gate * 1.55f);
                line(midPeak + up * .05f, topB + up * .05f, .036f, l.edge, gate * 1.55f);
            }
            auto rg = [&](float x) { return ring(x * tau) * 2.15f + up * .07f; };
            ribbon(rg, 0, 1, 140, .042f, l.edge, gate * 1.6f, 0, 0, true);
            auto rgTop = [&](float x) { return ring(x * tau) * 2.15f + up * (4.35f * rise + .05f); };
            ribbon(rgTop, 0, 1, 140, .026f, l.color, gate * 1.25f, 0, 1, true);
            RNG rng{l.seed + 55u};
            for (int i = 0; i < int(650 * l.density); i++) {
                float a = rng() * tau, t = rng() + u * (.7f + .6f * rng()), rad = rng() * 2.2f;
                t -= floorf(t);
                dotFX(ring(a) * rad + up * (4.2f * t * rise), .012f + .026f * rng(), l.edge,
                      gate * sin(pi * t) * 1.2f);
            }
            return;
        }
        if (!heal && l.style == 1) {
            // 漩涡坍缩模式：收紧漏斗 + 向心吸入粒子流
            for (int k = 0; k < 10; k++) {
                auto path = [&](float x) {
                    float a = k * tau / 10 + (1 - x) * 6.5f * l.twist - u * 7.2f * l.twist;
                    float radius = .22f + 2.45f * powf(x, 1.45f);
                    return ring(a) * radius + up * (.15f + 2.95f * x + .15f * sin(x * 8 + k));
                };
                ribbon(path, 0, 1, 100, .16f, k % 3 ? l.color : l.edge, gate * .92f, 5, k);
            }
            RNG rng{l.seed + 55u};
            for (int i = 0; i < int(1100 * l.density); i++) {
                float t = rng() + u * (1.2f + .8f * rng());
                t -= floorf(t);
                float inv = 1 - t;
                float a = rng() * tau + t * 5.2f * l.twist;
                float rr = .25f + 2.9f * powf(inv, 1.2f);
                float rr0 = .25f + 2.9f * powf(min(1.f, inv + .05f), 1.2f);
                float a0 = a - .26f * l.twist;
                V p = ring(a) * rr + up * (2.6f * inv + .15f);
                V p0 = ring(a0) * rr0 + up * (2.6f * min(1.f, inv + .05f) + .15f);
                line(p0, p, .009f + .013f * rng(), mix(l.color, l.edge, t), gate * sin(pi * t) * 1.15f);
            }
            return;
        }
        if (!heal && l.style == 2) {
            // 平面三旋臂星系模式
            float spread = S(0, .25, u);
            for (int arm = 0; arm < 3; arm++) {
                for (int band = 0; band < 3; band++) {
                    auto path = [&](float x) {
                        float r = (.22f + 2.65f * x) * spread;
                        float a = arm * tau / 3 + x * 4.4f * l.twist + u * 2.8f * l.twist + band * .16f;
                        return ring(a) * r + up * (.12f * sin(x * 6 + arm) + (band - 1) * .04f);
                    };
                    ribbon(path, 0, 1, 90, band == 1 ? .22f : .09f, band == 1 ? l.edge : l.color,
                           gate * (band == 1 ? 1.05f : .72f), 5, arm * 3 + band);
                }
            }
            dotFX(up * .06f, .95f * spread, mix(l.edge, white, .5f), gate * 1.45f);
            RNG rng{l.seed + 55u};
            for (int i = 0; i < int(1600 * l.density); i++) {
                int arm = i % 3;
                float x = powf(rng(), .78f);
                float r = (.2f + 2.85f * x) * spread;
                float a = arm * tau / 3 + x * 4.4f * l.twist + u * 2.8f * l.twist + rng.sym() * (.22f + .28f * x);
                float y = rng.sym() * .16f * (1 - .6f * x);
                dotFX(ring(a) * r + up * y, .012f + .028f * rng(), mix(l.color, l.edge, rng()),
                      gate * (1 - .45f * x) * 1.1f);
            }
            return;
        }
        if (!heal && l.style == 3) {
            // 游龙盘旋模式：粗厚 S 型龙躯主带 + 脊背耀鳞 + 双须丝带 + 龙头耀珠
            float head = S(.01, .56, u), tail = S(.46, .99, u);
            auto body = [&](float x) {
                float a = x * 5.6f * l.twist + u * 2.1f * l.twist + salt;
                float r = 1.05f + .95f * sin(pi * x) + .24f * cos(x * 11);
                return ring(a) * r + up * (.25f + 3.85f * x + .28f * sin(x * 9 + u * 4));
            };
            ribbon(body, tail, head, 128, .48f, l.color, gate * 1.65f, 2);
            ribbon(body, tail, head, 128, .12f, mix(l.edge, white, .32f), gate * 2.4f, 5);
            for (int side : {-1, 1}) {
                auto whisker = [&](float x) {
                    return body(x) + ring(x * 8 + u * 5) * (.28f * side) + up * (.20f * side);
                };
                ribbon(whisker, max(tail, head - .38f), head, 56, .042f, l.edge, gate * 1.6f, 0, side + 2);
            }
            if (head > .03f)
                dotFX(body(head), .68f, mix(l.edge, white, .4f), gate * 2.2f);
            RNG rng{l.seed + 55u};
            for (int i = 0; i < int(1100 * l.density); i++) {
                float b = rng() * .96f;
                if (b < tail || b > head)
                    continue;
                V p = body(b) + V{rng.sym() * .38f, rng.sym() * .38f, rng.sym() * .38f};
                dotFX(p, .014f + .028f * rng(), mix(l.color, l.edge, rng()), gate * 1.25f);
            }
            return;
        }
        for (int k = 0; k < (heal ? 5 : 8); k++) {
            auto path = [&](float x) {
                float a = k * 2.4f + x * (heal ? 3 : 7.3f) * l.twist + u * 5.2f * l.twist;
                float radius =
                    heal ? 1.35f + .22f * sin(k * 4 + x * 5) : .71f + 1.1f * x + .39f * sin(x * 7 + u * 4);
                return ring(a) * radius + up * (.19f + x * (heal ? 2.58f : 3.32f) + .22f * sin(3 * x + k));
            };
            ribbon(path, 0, 1, 130, heal ? .16f : .235f, k % 3 ? l.color : l.edge, gate * .82f, 5, k);
        }
        for (int k = 0; k < 3; k++) {
            auto path = [&](float x) { return ring(x * tau) * (1.6f + .109f * k) + up * (.06f + .034f * k); };
            ribbon(path, 0, 1, 160, .033, l.edge, gate * 1.76f, 5, k);
        }
        for (int k = 0; k < 36; k++) {
            float a = k * tau / 36 + u * l.twist;
            V p = ring(a);
            line(p * 1.63f + up * .08f, p * (k % 3 ? 1.75f : 1.96f) + up * .08f, .017, l.edge, gate * 1.8f);
            if (heal && k % 6 == 0)
                line(p * 1.64f + up * .08f, ring(a + tau / 3) * 1.64f + up * .08f, .016, l.color, gate * 2);
        }
        RNG rng{l.seed + 55u};
        for (int i = 0; i < int(1400 * l.density); i++) {
            float a = rng() * tau, t = rng() + u * (1 + rng()), rad = rng() * 1.7f, w = rng() * .043f + .012f;
            t -= floorf(t);
            V p = ring(a + t * 3 * l.twist) * rad + up * (3.9f * t);
            dotFX(p, w, l.edge, gate * sin(pi * t) * 1.33f);
            if (heal && i % 8 == 0)
                line(p, p + up * .23f, .009, l.edge, gate * sin(pi * t));
        }
    }
    void nova() {
        float flash = P * S(0, .05f, u) * S(.36f, .08f, u);
        if (l.style == 1) {
            // 3D 能量冲击穹顶：扰动等离子球壳快速绽放并消融（避免残留硬线条铁笼）
            float r = 2.38f * (1 - powf(1 - u, 2.4f));
            float env = P * S(0, .05f, u) * S(.68f, .18f, u);
            float eqEnv = P * S(0, .05f, u) * S(.88f, .24f, u);
            for (int k = 0; k < 5; k++) {
                float phi = k * pi / 5 + u * .55f + salt;
                auto mer = [&](float x) {
                    float th = x * tau;
                    float wob = 1.f + .06f * sin(th * 5 + u * 8 + k);
                    return V{cos(th) * cos(phi), sin(th), cos(th) * sin(phi)} * (r * wob);
                };
                ribbon(mer, 0, 1, 88, .085f, k % 2 ? l.color : l.edge, env * .92f, 5, k, true);
            }
            for (int lat = -1; lat <= 1; lat++) {
                float el = lat * .58f;
                auto ringLat = [&](float x) {
                    float a = x * tau;
                    float wob = 1.f + .04f * sin(a * 7 - u * 9 + lat);
                    return ring(a) * (r * cos(el) * wob) + up * (r * sin(el));
                };
                ribbon(ringLat, 0, 1, 96, lat == 0 ? .18f : .075f, lat == 0 ? l.edge : l.color,
                       (lat == 0 ? eqEnv * 1.45f : env * .88f), 5, lat + 10, true);
            }
            for (int k = 0; k < 20; k++) {
                float a = k * tau / 20 + salt, el = ((k % 5) - 2) * .35f;
                V dir = ring(a) * cos(el) + up * sin(el);
                float len = (1.3f + 1.5f * ((k * 7) % 5) * .25f) * S(0, .14, u);
                line(dir * (r * .25f), dir * (r * .25f + len), .024f, k % 2 ? l.edge : l.color, flash * 1.4f);
            }
            dotFX({}, 1.25f, mix(l.edge, white, .32f), flash * 1.85f);
            burst({}, (u - .03f) * 1.15f, P * 1.35f, 1100, l.edge, 1.38f, .18f, l.color);
            return;
        }
        if (l.style == 2) {
            // 锋锐十字耀斑冲击（居合 / 次元斩 / 棱镜折射专用）
            float env = P * S(0, .04f, u) * S(.66f, .14f, u);
            float span = 4.6f * S(0, .14f, u);
            line({-span, 0, 0}, {span, 0, 0}, .072f * (1 - .62f * u), l.edge, env * 2.1f);
            line({-span * .78f, 0, 0}, {span * .78f, 0, 0}, .024f, white, env * 2.5f);
            line({0, -span * .35f, 0}, {0, span * .35f, 0}, .04f * (1 - .55f * u), l.color, env * 1.7f);
            for (int k = 0; k < 12; k++) {
                float a = k * tau / 12 + salt;
                V dir = {cos(a), sin(a) * .72f, 0};
                line(dir * .25f, dir * (1.2f + 1.4f * (k % 3 == 0 ? 1.f : .5f)) * S(0, .14f, u), .016f,
                     k % 2 ? l.edge : l.color, flash * 1.6f);
            }
            shock(u * 1.3f, P * 1.6f, 3.0f, 0.f);
            dotFX({}, .95f, mix(l.edge, white, .45f), flash * 1.8f);
            return;
        }
        // 默认模式：补齐辐射光芒 spokes，收敛刺眼白团避免过曝糊屏
        shock(u * 1.24f, P * 2.35f, 3.26f);
        shock((u - .16f) * 1.29f, P * 1.5f, 2.94f);
        for (int k = 0; k < 20; k++) {
            float a = k * tau / 20 + salt + u * .22f;
            float rIn = .35f + 1.2f * u;
            float rOut = rIn + (1.1f + 1.45f * ((k * 3) % 4) * .33f) * S(0, .18f, u);
            float el = .14f + .28f * ((k % 3) * .5f);
            V dir = norm(ring(a) + up * el);
            line(dir * rIn, dir * rOut, .022f, k % 2 ? l.edge : l.color, P * 1.35f * S(0, .05f, u) * S(.56f, .12f, u));
        }
        burst(up * .65f, (u - .11f) * 1.22f, P * 1.28f, 1180, l.edge, 1.4f, .38f, l.color);
        dotFX(up * .74f, 1.55f, l.edge, flash * 2.05f);
        if (origin.y < .85f)
            crack(u - .11f, P * 1.75f);
    }
    void paint() {
        switch (l.kind) {
        case Slash:
            slash();
            break;
        case Storm:
            lightning();
            break;
        case Tide:
            tide();
            break;
        case Glacier:
            ice();
            break;
        case Eclipse:
            orbit();
            break;
        case Inferno:
            burst(up * .32f, (u - .065f) * 1.59f, P * 2.1f, 1020, l.edge, 1.3f, 1.f, l.color);
            shock((u - .033f) * 1.68f, P * 1.15f, 3.26f);
            if (origin.y < .85f)
                crack(u - .09f, P * 1.6f);
            dotFX(up * .35f, 1.95f, l.edge, P * 2.2f * S(0, .07, u) * S(.26, .085, u));
            break;
        case Nova:
            nova();
            break;
        case Spiral:
        case Sanctum:
            aura(l.kind == Sanctum);
            break;
        case Comet: {
            float endT = l.style == 2 ? .82f : (l.style == 1 ? .45f : .47f);
            float a = P * S(0, .1, u) * (l.style == 2 ? S(1.f, .78f, u) : S(.67f, .46f, u));
            auto path = [&](float t) { return cometPath(t, l.style); };
            ribbon(path, max(0.f, u - .32f), min(endT, u), 80, l.style == 2 ? .42f : .52f, l.color, a * 2.3f,
                   2);
            ribbon(path, max(0.f, u - .26f), min(endT, u), 64, .09f, mix(l.edge, white, .45f), a * 2.6f, 0);
            dotFX(path(u), l.style == 2 ? 1.05f : 1.15f, l.edge, a * 3.1f);
            if (l.style == 2) {
                burst(path(max(0.f, u - .05f)), (u - .12f) * .95f, P * 1.3f, 650, l.edge, .85f, .5f, l.color);
            } else {
                float hit = endT - .02f;
                burst(up * .12f, (u - hit) * 1.75f, P * 2.5f, 1280, l.edge, 1.49f, 1.f, l.color);
                shock((u - hit) * 1.92f, P * 1.75f, 3.2f);
                if (origin.y < .85f)
                    crack(u - (hit + .01f), P * 1.85f);
            }
            break;
        }
        case Beam: {
            bool centered = (l.style != 0 || l.pitch != 0 || l.roll != 0);
            float cy = centered ? 0.f : 1.27f;
            float a = P * S(.04, .28, u) * S(.88, .62, u);
            float t = l.style == 1 ? S(.14, .22, u) : S(.21, .35, u);
            if (l.style == 1) {
                // 轨道炮模式：锐利主芯 + 双磁约束螺旋 + 7 道马赫加速器激波环
                auto shaft = [&](float x) { return V{x * 6.3f - 3.15f, cy, 0}; };
                ribbon(shaft, 0, t, 80, .34f, l.color, a * 2.0f, 5);
                ribbon(shaft, 0, t, 80, .095f, mix(l.edge, white, .6f), a * 2.9f, 0);
                for (int i = 0; i < 2; i++) {
                    auto coil = [&](float x) {
                        float v = x * 28 * l.twist + i * pi - u * 24;
                        return V{x * 6.3f - 3.15f, cy + .31f * cos(v) * sin(pi * x),
                                 .31f * sin(v) * sin(pi * x)};
                    };
                    ribbon(coil, 0, t, 110, .048f, i ? l.edge : l.color, a * 1.45f, 0, i);
                }
                for (int k = 0; k < 7; k++) {
                    float px = (k + .5f) / 7.f;
                    if (px > t)
                        continue;
                    float cx = px * 6.3f - 3.15f;
                    float rr = (.42f + .26f * sin(u * 14 - k * .9f)) * S(0, .1, u);
                    auto rpath = [&](float s) {
                        float ang = s * tau;
                        return V{cx, cy + rr * cos(ang), rr * sin(ang)};
                    };
                    ribbon(rpath, 0, 1, 48, .036f, l.edge, a * 1.55f, 0, k + 10, true);
                }
            } else if (l.style == 2) {
                // 圣光枪 / 棱镜光束模式：笔直无抖动激光 + 平行剪切光线
                auto shaft = [&](float x) { return V{x * 6.3f - 3.15f, cy, 0}; };
                ribbon(shaft, 0, t, 64, .28f, l.color, a * 2.05f, 5);
                ribbon(shaft, 0, t, 64, .068f, mix(l.edge, white, .55f), a * 2.95f, 0);
                for (int side : {-1, 1}) {
                    auto shear = [&](float x) { return V{x * 6.3f - 3.15f, cy + side * .18f, 0}; };
                    ribbon(shear, 0, t, 48, .022f, l.edge, a * 1.3f, 0, side + 2);
                }
            } else {
                for (int i = 0; i < 14; i++) {
                    auto path = [&](float x) {
                        float v = x * 18 * l.twist + i * 1.6f - u * 15;
                        return V{x * 6.3f - 3.15f, cy + .23f * cos(v) * sin(pi * x),
                                 .23f * sin(v) * sin(pi * x)};
                    };
                    ribbon(path, 0, t, 97, i ? .052f : .44f, i % 3 ? l.color : l.edge, a * (i ? .76f : 1.8f),
                           i ? 5 : 2, i);
                }
            }
            dotFX({-3.14f, cy, 0}, l.style == 2 ? .95f : 1.25f, l.edge, a * 2.3f);
            dotFX({6.3f * t - 3.15f, cy, 0}, l.style == 2 ? .85f : 1.15f, l.edge, a * 2.4f);
            burst({3.15f, cy, 0}, (u - (l.style == 1 ? .22f : .34f)) * 1.48f, P * 1.85f, 920, l.edge, .73f,
                  1.f, l.color);
            break;
        }
        case Sparks:
            burst(up * .17f, (u - .055f) * 1.16f, P * 2.75f, 1760, l.edge, 1.19f, 1.f, l.color);
            break;
        }
    }
};
void Draw::generate(const Job &j, float time) {
    solid.clear();
    fx.clear();
    float t = sat(time / j.seconds), yaw = j.yaw + j.orbit * (t - .5f),
          dist = j.distance * (1 - j.dolly * S(0, 1, t));
    V target = {0, j.target, 0}, dir = ring(yaw + pi * .5f) * cos(j.pitch) - up * sin(j.pitch);
    V pos = target - dir * dist;
    target = target + V{sin(53 * time), cos(time * 39), .3f * sin(29 * time)} * (j.shake * .035f);
    dir = norm(target - pos);
    V x = norm(cross(up, dir)), y = cross(dir, x);
    cam = {{pos, 1 / tanf(j.fov * pi / 360)}, {x, float(j.w) / j.h}, {y, float(j.w)}, {dir, float(j.h)}};
    for (auto &l : j.layers) {
        float u = l.phase(time);
        if (u > 0 && u < 1) {
            auto v = l.sample(u);
            if (v.power > 0)
                Painter(*this, v, u).paint();
        }
    }
}
} // namespace lf
