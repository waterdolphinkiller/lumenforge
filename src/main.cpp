#include "engine.hpp"
#include "export.hpp"
#include "json.hpp"
#include <objbase.h>
#include <chrono>
#include <iomanip>
#include <regex>
#include <io.h>
#include <fcntl.h>
using namespace lf;
using J = nlohmann::json;
using namespace std::chrono;
namespace {
constexpr char version[] = "1.0.0";
[[noreturn]] void fail(const std::string &e) { throw std::runtime_error(e); }
J catalog() {
    J list = J::array();
    for (auto &p : presets) {
        int kind = int(&p - presets);
        J st = J::array();
        for (auto s = stylesFor(kind); *s; ++s)
            st.push_back(*s);
        list.push_back({{"type", p.name},
                        {"description", p.desc},
                        {"color", p.color},
                        {"edge", p.edge},
                        {"peakFraction", p.peak},
                        {"styles", st}});
    }
    return {{"engine", "LumenForge"},
            {"version", version},
            {"effects", list},
            {"examples",
             J::array(
                 {J{{"format", "png"},
                    {"time", .9},
                    {"layers", J::array({J{{"type", "eclipse"}, {"duration", 2}}})}},
                  J{{"format", "mp4"},
                    {"fps", 60},
                    {"layers", J::array({J{{"type", "tide"}}, J{{"type", "glacier"}, {"start", 1.25}}})}}})}};
}
J number(double a, double b, bool integral = false) {
    return {{"type", integral ? "integer" : "number"}, {"minimum", a}, {"maximum", b}};
}
J choices(J list) { return {{"type", "string"}, {"enum", list}}; }
J obj(J props, J req = J::array()) {
    return {{"type", "object"}, {"required", req}, {"properties", props}, {"additionalProperties", false}};
}
J arr(J value, int a, int b) {
    return {{"type", "array"}, {"items", value}, {"minItems", a}, {"maxItems", b}};
}
J schema() {
    J names = J::array();
    for (auto &p : presets)
        names.push_back(p.name);
    J vec = arr(number(-24, 24), 3, 3);
    J color = {{"type", "string"}, {"pattern", "^#?[0-9A-Fa-f]{6}$"}};
    J seed = number(0, 2147483647, true);
    J key = obj({{"t", number(0, 1)},
                 {"power", number(0, 3)},
                 {"scale", number(.05, 3)},
                 {"angle", number(-1080, 1080)},
                 {"offset", vec}},
                {"t"});
    key["description"] = "Normalized layer time t, power/scale multipliers, additive degrees and XYZ offset. "
                         "Smoothstep interpolation. Values hold beyond first and last key.";
    J allStyles = J::array();
    for (const char *s : {"default", "blade", "cage", "rift", "sun", "ring", "sphere", "slice", "lotus",
                          "portal", "pillars", "drop", "skimmer", "vortex", "galaxy", "dragon", "railgun",
                          "lance"})
        allStyles.push_back(s);
    J layer = obj({{"type", choices(names)},
                   {"style", choices(allStyles)},
                   {"start", number(0, 59.95)},
                   {"duration", number(.05, 60)},
                   {"scale", number(.025, 6)},
                   {"power", number(.01, 5)},
                   {"density", number(.02, 3)},
                   {"angle", number(-720, 720)},
                   {"pitch", number(-90, 90)},
                   {"roll", number(-180, 180)},
                   {"twist", number(-4, 4)},
                   {"seed", seed},
                   {"position", vec},
                   {"to", vec},
                   {"color", color},
                   {"edge", color},
                   {"curve", arr(vec, 4, 4)},
                   {"keys", arr(key, 1, 64)}},
                  {"type"});
    layer["description"] =
        "Times in seconds, Y up, angle/pitch/roll in degrees. style selects per-type visual variant (see "
        "list/catalog). curve is four local XYZ cubic Bezier controls for slash. to moves the origin. twist "
        "applies to tide, eclipse, beam, spiral, sanctum.";
    J camera = obj({{"yaw", number(-360, 360)},
                    {"orbit", number(-360, 360)},
                    {"pitch", number(0, 82)},
                    {"distance", number(3, 38)},
                    {"target", number(.1, 8)},
                    {"dolly", number(-.8, .45)},
                    {"fov", number(20, 100)},
                    {"shake", number(0, 1)}});
    J result = obj({{"format", choices({"png", "mp4", "sequence", "atlas"})},
                    {"background", choices({"arena", "black", "transparent"})},
                    {"seed", seed},
                    {"width", number(64, 3840, true)},
                    {"height", number(64, 2160, true)},
                    {"fps", number(1, 120, true)},
                    {"samples", {{"type", "integer"}, {"enum", {1, 2, 4, 8}}}},
                    {"steps", number(12, 96, true)},
                    {"shutter", number(0, 1)},
                    {"bloom", number(0, 3)},
                    {"exposure", number(.08, 4)},
                    {"seconds", number(.05, 60)},
                    {"time", number(0, 60)},
                    {"columns", number(1, 32, true)},
                    {"device", choices({"auto", "warp"})},
                    {"camera", camera},
                    {"layers", arr(layer, 1, 16)}},
                   {"layers"});
    result["description"] = "Headless render. Default one PNG, 960x540, 60fps, 2 subframes, arena. For MP4 "
                            "use even dimensions and opaque background. Times in seconds. PNG time selects a "
                            "single frame. Max timeline 60s. Use smaller previews first.";
    return result;
}
void verify(const J &a, const J &s, const std::string &path) {
    std::string type = s.at("type");
    auto require = [&](bool ok, const std::string &why) {
        if (!ok)
            fail(path + " " + why);
    };
    if (type == "object") {
        require(a.is_object(), "must be an object");
        for (auto &key : s.at("required"))
            require(a.contains(key.get<std::string>()), "missing " + key.get<std::string>());
        for (auto it = a.begin(); it != a.end(); ++it) {
            auto &props = s.at("properties");
            require(props.contains(it.key()), "unknown field " + it.key());
            verify(it.value(), props.at(it.key()), path + "." + it.key());
        }
    } else if (type == "array") {
        require(a.is_array() && a.size() >= s["minItems"].get<size_t>() &&
                    a.size() <= s["maxItems"].get<size_t>(),
                "invalid array size");
        for (size_t i = 0; i < a.size(); i++)
            verify(a[i], s["items"], path + "[" + std::to_string(i) + "]");
    } else if (type == "string") {
        require(a.is_string(), "must be string");
        if (s.contains("pattern"))
            require(std::regex_match(a.get<std::string>(), std::regex(s["pattern"].get<std::string>())),
                    "expected RRGGBB");
    } else {
        require(type == "integer" ? a.is_number_integer() : a.is_number(), "expected " + type);
        if (s.contains("minimum"))
            require(a >= s["minimum"] && a <= s["maximum"],
                    "outside " + s["minimum"].dump() + ".." + s["maximum"].dump());
    }
    if (s.contains("enum"))
        require(std::find(s["enum"].begin(), s["enum"].end(), a) != s["enum"].end(),
                "expected one of " + s["enum"].dump());
}
V point(const J &a) { return {a[0], a[1], a[2]}; }
V rgb(std::string str) {
    unsigned c = std::stoul(str.substr(str[0] == '#'), nullptr, 16);
    V v = V{float(c >> 16), float(c >> 8 & 255), float(c & 255)} * (1.f / 255);
    return v * v;
}
struct Plan {
    Job job;
    int frames = 1, columns = 1, rows = 1;
    float time = 0;
    std::string fmt;
    explicit Plan(const J &a) {
        static J spec = schema();
        verify(a, spec, "recipe");
        auto &j = job;
        fmt = a.value("format", "png");
        bool sheet = fmt == "atlas";
        j.w = a.value("width", sheet ? 256 : 960);
        j.h = a.value("height", sheet ? 256 : 540);
        std::string bg = a.value("background", sheet ? "transparent" : "arena");
        j.bg = bg == "transparent" ? 2 : bg == "black" ? 1 : 0;
        j.fps = a.value("fps", sheet ? 16 : 60);
        j.samples = a.value("samples", 2);
        j.steps = a.value("steps", 32);
        j.warp = a.value("device", "auto") == "warp";
        j.shutter = a.value("shutter", .65f);
        j.exposure = a.value("exposure", .9f);
        j.bloom = a.value("bloom", .68f);
        const J cam = a.value("camera", J::object());
        j.yaw = cam.value("yaw", 0.f) * pi / 180;
        j.pitch = cam.value("pitch", 12.f) * pi / 180;
        j.orbit = cam.value("orbit", 0.f) * pi / 180;
        j.distance = cam.value("distance", float(max(8., 9.8 * j.h / j.w)));
        j.target = cam.value("target", 1.35f);
        j.dolly = cam.value("dolly", 0.f);
        j.fov = cam.value("fov", 42.f);
        j.shake = cam.value("shake", 0.f);
        float end = 0;
        uint32_t seed = a.value("seed", 833u);
        for (auto &v : a.at("layers")) {
            Layer l;
            while (v.at("type") != presets[l.kind].name)
                ++l.kind;
            l.start = v.value("start", 0.f);
            l.duration = v.value("duration", 2.f);
            end = max(end, l.start + l.duration);
            l.scale = v.value("scale", 1.f);
            l.power = v.value("power", 1.f);
            l.density = v.value("density", 1.f);
            l.angle = v.value("angle", 0.f) * pi / 180;
            l.pitch = v.value("pitch", 0.f) * pi / 180;
            l.roll = v.value("roll", 0.f) * pi / 180;
            l.twist = v.value("twist", 1.f);
            if (v.contains("style")) {
                std::string st = v.at("style").get<std::string>();
                int idx = styleIndex(l.kind, st);
                if (idx < 0)
                    fail("style '" + st + "' is not valid for type '" + presets[l.kind].name + "'");
                l.style = idx;
            }
            l.seed = v.value("seed", seed);
            seed = (seed + 104729u) & 0x7fffffffu;
            l.color = rgb(v.value("color", std::string(presets[l.kind].color)));
            l.edge = rgb(v.value("edge", std::string(presets[l.kind].edge)));
            if (v.contains("position"))
                l.pos = point(v["position"]);
            l.to = v.contains("to") ? point(v["to"]) : l.pos;
            if (v.contains("curve")) {
                if (l.kind != Slash)
                    fail("curve requires slash");
                l.custom = true;
                for (int i = 0; i < 4; i++)
                    l.curve[i] = point(v["curve"][i]);
            }
            if (v.contains("keys"))
                for (auto &k : v["keys"]) {
                    Key key{k.at("t").get<float>(),
                            k.value("power", 1.f),
                            k.value("scale", 1.f),
                            k.value("angle", 0.f) * pi / 180,
                            {}};
                    if (!l.keys.empty() && l.keys.back().t >= key.t)
                        fail("keys require strictly increasing t in [0,1]");
                    if (k.contains("offset"))
                        key.offset = point(k["offset"]);
                    l.keys.push_back(key);
                }
            j.layers.push_back(l);
        }
        j.seconds = a.value("seconds", end);
        if (j.seconds > 60.00001f)
            fail("timeline longer than 60s");
        for (auto &l : j.layers)
            if (l.start >= j.seconds)
                fail("layer starts outside timeline");
        auto &first = j.layers.front();
        time =
            a.value("time", min(j.seconds * .99f, first.start + first.duration * presets[first.kind].peak));
        if (a.contains("time") && fmt != "png")
            fail("time is only for a PNG still");
        if (a.contains("columns") && !sheet)
            fail("columns requires atlas");
        if (time > j.seconds)
            fail("time exceeds seconds");
        if (fmt == "mp4" && (j.w % 2 || j.h % 2 || j.bg == 2))
            fail("mp4 requires even dimensions and opaque background");
        if (fmt != "png")
            frames = std::max(1, int(std::ceil(j.seconds * j.fps - .0001f)));
        if (sheet) {
            columns = a.value("columns", min(32, int(ceil(sqrt(float(frames))))));
            rows = (frames + columns - 1) / columns;
            if (columns * j.w > 8192 || rows * j.h > 8192 || 1LL * columns * j.w * rows * j.h > 33554432)
                fail("atlas exceeds 8192 per axis or 32 megapixels");
        }
        if (fmt == "sequence" && 1LL * frames * j.w * j.h > 1600000000)
            fail("sequence exceeds 1.6 Gpixels, split into smaller jobs");
    }
    J describe() const {
        J d = {{"format", fmt},          {"frames", frames},
               {"width", job.w},         {"height", job.h},
               {"fps", job.fps},         {"seconds", job.seconds},
               {"samples", job.samples}, {"layers", job.layers.size()},
               {"alpha", job.bg == 2},   {"version", version}};
        if (fmt == "png")
            d["time"] = time;
        if (fmt == "atlas") {
            d["columns"] = columns;
            d["rows"] = rows;
            d["order"] = "row-major, top-left";
        }
        return d;
    }
};
void save(const fs::path &file, const J &data) {
    std::ofstream f(file, std::ios::binary);
    f << data.dump(2) << '\n';
    f.close();
    if (!f)
        fail("write failed: " + path8(file));
}
J render(const J &a, const fs::path &parent, bool checkOnly = false) {
    Plan plan(a);
    auto &j = plan.job;
    J result = plan.describe();
    result["ok"] = true;
    if (checkOnly)
        return result;
    const auto start = steady_clock::now();
    fs::path root = fs::absolute(parent);
    fs::create_directories(root);
    auto free = fs::space(root).available;
    uint64_t need = uint64_t(j.w) * j.h * 4 *
                    (plan.fmt == "sequence" ? plan.frames
                     : plan.fmt == "atlas"  ? plan.columns * plan.rows
                                            : 1);
    if (free < need + 32 * 1024 * 1024)
        fail("insufficient disk space");
    auto ticket =
        std::to_string(duration_cast<microseconds>(system_clock::now().time_since_epoch()).count()) + "-" +
        std::to_string(GetCurrentProcessId());
    auto dir = root / ("lf-" + ticket);
    if (!fs::create_directory(dir))
        fail("cannot create unique output folder");
    try {
        save(dir / "recipe.json", a);
        Renderer r(j);
        result["device"] = r.adapter();
        std::unique_ptr<Movie> movie;
        std::vector<uint8_t> atlas;
        if (plan.fmt == "mp4")
            movie = std::make_unique<Movie>(dir / "clip.mp4", j);
        if (plan.fmt == "atlas")
            atlas.resize(4ULL * plan.columns * j.w * plan.rows * j.h);
        for (int i = 0; i < plan.frames; i++) {
            auto frame = r.frame(plan.fmt == "png" ? plan.time : float(i) / j.fps);
            if (movie)
                movie->submit(frame);
            else if (!atlas.empty()) {
                for (int y = 0; y < j.h; y++) {
                    size_t dst =
                        (size_t(i / plan.columns * j.h + y) * plan.columns + i % plan.columns) * j.w * 4;
                    memcpy(&atlas[dst], &frame[y * j.w * 4], j.w * 4);
                }
            } else {
                std::string name = "still.png";
                if (plan.fmt == "sequence")
                    name = "frame-" + std::to_string(i + 100000).substr(1) + ".png";
                png(dir / name, j.w, j.h, frame);
            }
        }
        if (movie)
            movie->finish();
        if (!atlas.empty())
            png(dir / "atlas.png", plan.columns * j.w, plan.rows * j.h, atlas);
        auto output = plan.fmt == "mp4"     ? dir / "clip.mp4"
                      : plan.fmt == "atlas" ? dir / "atlas.png"
                      : plan.fmt == "png"   ? dir / "still.png"
                                            : dir;
        result["output"] = path8(output);
        result["manifest"] = path8(dir / "manifest.json");
        result["elapsedMs"] = duration_cast<milliseconds>(steady_clock::now() - start).count();
        save(dir / "manifest.json", result);
        return result;
    } catch (const std::exception &e) {
        fail(path8(dir) + ": " + e.what());
    }
}
J parse(const std::string &str) {
    if (str.size() > 1048576)
        fail("request too large");
    return J::parse(str, [](int depth, J::parse_event_t, J &) {
        if (depth > 40)
            fail("JSON nesting too deep");
        return true;
    });
}
J mcpTool(const std::string &name, const J &args, const fs::path &root) {
    try {
        J result;
        if (name == "vfx_catalog")
            result = catalog();
        else if (name == "vfx_render" || name == "vfx_validate")
            result = render(args, root, name == "vfx_validate");
        else
            fail("unknown tool");
        return {{"content", J::array({J{{"type", "text"}, {"text", result.dump()}}})},
                {"structuredContent", result},
                {"isError", false}};
    } catch (const std::exception &e) {
        return {{"content", J::array({J{{"type", "text"}, {"text", e.what()}}})}, {"isError", true}};
    }
}
void server(const fs::path &root) {
    std::string str;
    while (std::getline(std::cin, str)) {
        J id = nullptr, out = {{"jsonrpc", "2.0"}};
        try {
            auto in = parse(str);
            if (!in.is_object() || in.value("jsonrpc", "") != "2.0" || !in.contains("method"))
                fail("invalid request");
            if (!in.contains("id"))
                continue;
            id = in.at("id");
            auto method = in.at("method").get<std::string>();
            auto params = in.value("params", J::object());
            if (method == "initialize") {
                std::string v = params.value("protocolVersion", "");
                if (v != "2024-11-05" && v != "2025-03-26" && v != "2025-06-18")
                    v = "2025-11-25";
                out["result"] = {{"protocolVersion", v},
                                 {"capabilities", {{"tools", J::object()}}},
                                 {"serverInfo", {{"name", "LumenForge"}, {"version", version}}}};
            } else if (method == "ping")
                out["result"] = J::object();
            else if (method == "tools/list") {
                J tools = J::array();
                for (std::string name : {"vfx_catalog", "vfx_validate", "vfx_render"}) {
                    std::string desc =
                        name == "vfx_catalog" ? "List effect primitives, default colors and suggested timings"
                        : name == "vfx_validate"
                            ? "Validate recipe without writing files"
                            : "Render locally. Returns absolute paths. Preview with PNG first.";
                    tools.push_back({{"name", name},
                                     {"description", desc},
                                     {"inputSchema", name == "vfx_catalog" ? obj(J::object()) : schema()}});
                }
                out["result"] = {{"tools", tools}};
            } else if (method == "tools/call")
                out["result"] = mcpTool(params.at("name"), params.value("arguments", J::object()), root);
            else
                out["error"] = {{"code", -32601}, {"message", "method not found"}};
        } catch (const J::parse_error &e) {
            out["error"] = {{"code", -32700}, {"message", e.what()}};
        } catch (const std::exception &e) {
            out["error"] = {{"code", -32602}, {"message", e.what()}};
        }
        out["id"] = id;
        std::cout << out.dump(-1, ' ', false, J::error_handler_t::replace) << "\n" << std::flush;
    }
}
int run(int argc, wchar_t **argv) {
    std::wstring cmd = argc >= 2 ? argv[1] : L"help";
    J result;
    if (cmd == L"list")
        result = catalog();
    else if (cmd == L"schema")
        result = schema();
    else if (cmd == L"render" || cmd == L"validate" || cmd == L"mcp") {
        bool mcp = cmd == L"mcp";
        int p = mcp ? 2 : 3;
        fs::path root = "renders";
        if (argc == p + 2 && std::wstring(argv[p]) == L"--out")
            root = argv[p + 1];
        else if (argc != p)
            fail("usage: lumen render|validate FILE.json|- [--out DIR] or lumen mcp [--out DIR]");
        if (mcp) {
            server(root);
            return 0;
        }
        std::string input;
        if (std::wstring(argv[2]) == L"-")
            input.assign(std::istreambuf_iterator<char>(std::cin), {});
        else {
            std::ifstream f(fs::path(argv[2]), std::ios::binary);
            if (!f)
                fail("recipe file cannot be opened");
            input.assign(std::istreambuf_iterator<char>(f), {});
        }
        result = render(parse(input), root, cmd == L"validate");
    } else if (cmd == L"help" || cmd == L"--help")
        result = {
            {"version", version},
            {"usage", "lumen list | schema | validate FILE|- | render FILE|- [--out DIR] | mcp [--out DIR]"}};
    else
        fail("unknown command, use lumen help");
    std::cout << result.dump() << '\n';
    return 0;
}
} // namespace
int wmain(int argc, wchar_t **argv) {
    _setmode(_fileno(stdout), _O_BINARY);
    _setmode(_fileno(stdin), _O_BINARY);
    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    int code = 0;
    try {
        if (FAILED(hr))
            fail("COM init failed");
        code = run(argc, argv);
    } catch (const std::exception &e) {
        std::cout << J{{"ok", false}, {"error", e.what()}}.dump(-1, ' ', false, J::error_handler_t::replace)
                  << '\n';
        code = 2;
    }
    if (SUCCEEDED(hr))
        CoUninitialize();
    return code;
}

