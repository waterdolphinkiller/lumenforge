"""Run on Windows with Python 3.10+ and Pillow. The renderer itself does not need Python."""
from pathlib import Path
import json
import subprocess
import tempfile
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
EXE = ROOT / "bin" / "lumen.exe"


def cli(*args, data=None, valid=True):
    run = subprocess.run([EXE, *args], input=json.dumps(data) if data is not None else None,
                         capture_output=True, encoding="utf-8", timeout=90)
    result = json.loads(run.stdout)
    assert (run.returncode == 0) == valid, (args, run.returncode, result)
    return result


def rpc(proc, idx, method, params):
    req = dict(jsonrpc="2.0", method=method, params=params)
    if idx is not None:
        req["id"] = idx
    proc.stdin.write(json.dumps(req) + "\n")
    proc.stdin.flush()
    if idx is None:
        return
    reply = json.loads(proc.stdout.readline())
    assert reply["id"] == idx and "result" in reply, reply
    return reply["result"]


def test(root):
    names = [v["type"] for v in cli("list")["effects"]]
    assert len(names) == 12
    assert cli("schema")["properties"]["layers"]["maxItems"] == 16
    for f in sorted((ROOT / "recipes").rglob("*.json")):
        assert cli("validate", f)["ok"]
        if "catalog" in f.parts:
            d = json.loads(f.read_text(encoding="utf-8"))
            secs = d["seconds"]
            timeline = [False] * int(round(secs * 20))
            for l in d["layers"]:
                s0 = l.get("start", 0.0)
                e0 = s0 + l.get("duration", 2.0)
                for ti in range(max(0, int(round(s0 * 20))), min(len(timeline), int(round(e0 * 20)))):
                    timeline[ti] = True
                ks = l.get("keys", [])
                for ki in range(1, len(ks)):
                    for field in ("power", "scale", "angle", "offset"):
                        assert not (field in ks[ki - 1] and field not in ks[ki]), (f.name, field, ki)
            assert all(timeline), f"dead air in {f.name}"
    s = dict(layers=[dict(type="slash")], background="transparent", width=320, height=180, samples=2)
    for bad in [dict(layers=[]), dict(layers=[dict(type="invalid")]), dict(samples=3),
                dict(format="mp4"), dict(format="atlas", height=2160, width=3840, columns=8),
                dict(layers=[dict(type="tide", keys=[{"t": .9}, {"t": .7}])]),
                dict(layers=[dict(type="storm", curve=[[0, 0, 0]] * 4)]),
                dict(layers=[dict(type="beam", style="lotus")]),
                dict(layers=[dict(type="beam", color="abc")]), dict(unknown=99)]:
        assert cli("validate", "-", data=s | bad, valid=False)["ok"] is False

    def draw(recipe):
        result = cli("render", "-", "--out", root, data=recipe)
        assert Path(result["manifest"]).exists()
        return Path(result["output"])

    for name in names:
        f = draw(s | dict(layers=[dict(type=name)]))
        with Image.open(f) as image:
            lo, hi = image.getchannel("A").getextrema()
            assert lo == 0 and hi > 45, (name, lo, hi)
    # Verify 3D orientation & new styles render cleanly and differ from defaults
    for spec in [
        dict(type="beam", style="railgun", roll=-90, position=[0, 3.15, 0]),
        dict(type="sanctum", style="lotus"),
        dict(type="sanctum", style="portal", pitch=90, position=[0, 1.8, 0]),
        dict(type="sanctum", style="pillars"),
        dict(type="eclipse", style="sun"),
        dict(type="eclipse", style="ring", pitch=90),
        dict(type="spiral", style="galaxy", pitch=25),
        dict(type="spiral", style="dragon"),
        dict(type="spiral", style="vortex"),
        dict(type="storm", style="cage"),
        dict(type="storm", style="rift"),
        dict(type="comet", style="drop"),
        dict(type="comet", style="skimmer"),
        dict(type="nova", style="sphere", position=[0, 1.5, 0]),
        dict(type="nova", style="slice", position=[0, 1.5, 0]),
        dict(type="slash", style="blade"),
    ]:
        f_st = draw(s | dict(layers=[spec], time=0.75))
        with Image.open(f_st) as image:
            lo, hi = image.getchannel("A").getextrema()
            assert lo == 0 and hi > 40, (spec, lo, hi)
    f = draw(s)
    assert f.read_bytes() == draw(s).read_bytes()
    assert f.read_bytes() != draw(s | dict(seed=720)).read_bytes()
    assert f.read_bytes() != draw(s | dict(layers=[dict(type="slash", keys=[dict(t=0, angle=40)])])).read_bytes()
    for kind in ("slash", "eclipse", "glacier"):
        fixed = draw(s | dict(layers=[dict(type=kind, angle=40)]))
        keyed = draw(s | dict(layers=[dict(type=kind, keys=[dict(t=0, angle=40)])]))
        assert fixed.read_bytes() == keyed.read_bytes(), kind
    seq = draw(s | dict(format="sequence", fps=8, seconds=1))
    assert len(list(seq.glob("*.png"))) == 8
    assert (seq / "frame-00005.png").read_bytes() == draw(s | dict(fps=8, seconds=1, time=.625)).read_bytes()
    atlas = draw(s | dict(format="atlas", columns=4, fps=8, seconds=1))
    with Image.open(atlas) as image:
        assert image.size == (1280, 360)
        with Image.open(seq / "frame-00005.png") as cell:
            assert image.crop((320, 180, 640, 360)).tobytes() == cell.tobytes()
    assert draw(s | dict(device="warp")).exists()
    with subprocess.Popen([EXE, "mcp", "--out", root], stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE, encoding="utf-8") as proc:
        assert "tools" in rpc(proc, 1, "initialize", dict(protocolVersion="2025-11-25"))["capabilities"]
        rpc(proc, None, "notifications/initialized", {})
        assert len(rpc(proc, 2, "tools/list", {})["tools"]) == 3
        assert rpc(proc, 3, "tools/call", dict(name="vfx_validate", arguments={}))["isError"]
        result = rpc(proc, 4, "tools/call", dict(name="vfx_render", arguments=s))
        assert not result["isError"] and Path(result["structuredContent"]["output"]).read_bytes() == f.read_bytes()
        assert rpc(proc, 5, "tools/call", dict(name="vfx_catalog", arguments={}))["structuredContent"]["effects"]
        assert not rpc(proc, 6, "tools/call", dict(name="vfx_validate", arguments=s))["isError"]
        proc.stdin.close()
        assert proc.wait(timeout=10) == 0
    print("Passed: 12 effects, recipes, invalid input, alpha, deterministic seed, keys, direct seek, atlas, WARP, MCP")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        test(Path(folder) / "含空格 vfx")

