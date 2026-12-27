#include "engine.hpp"
#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>
#include <wincodec.h>
#include <cfloat>
#include "packed.hpp"
namespace lf {
using Microsoft::WRL::ComPtr;
using Tex = ComPtr<ID3D11Texture2D>;
using PS = ComPtr<ID3D11PixelShader>;
using VS = ComPtr<ID3D11VertexShader>;
using Buf = ComPtr<ID3D11Buffer>;
static void check(HRESULT hr, const char *what) {
    if (FAILED(hr))
        throw std::runtime_error(std::string(what) + " HRESULT " + std::to_string((unsigned long)hr));
}
struct Target {
    Tex tex;
    ComPtr<ID3D11RenderTargetView> out;
    ComPtr<ID3D11ShaderResourceView> view;
    int w, h;
};
struct Constants {
    Camera cam;
    F ctrl, info, lamp[16], tone[16], origin, base, edge, anim, jitter;
};
struct Renderer::Impl {
    Job job;
    Draw draw;
    std::string adapter;
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    VS screen, geo;
    PS scene, vol, mesh, blur, finish, copy;
    Buf params, vb;
    unsigned capacity = 0;
    ComPtr<ID3D11DepthStencilView> depth;
    ComPtr<ID3D11DepthStencilState> testOnly;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11ShaderResourceView> noise;
    ComPtr<ID3D11BlendState> over, add;
    Target hdr, accum, levels[6], final;
    Tex staging;
    Constants c{};
    Target make(int w, int h, DXGI_FORMAT fmt = DXGI_FORMAT_R16G16B16A16_FLOAT) {
        Target a{};
        a.w = w;
        a.h = h;
        D3D11_TEXTURE2D_DESC d{};
        d.Width = w;
        d.Height = h;
        d.MipLevels = d.ArraySize = d.SampleDesc.Count = 1;
        d.Format = fmt;
        d.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        check(dev->CreateTexture2D(&d, nullptr, &a.tex), "target");
        check(dev->CreateRenderTargetView(a.tex.Get(), nullptr, &a.out), "RTV");
        check(dev->CreateShaderResourceView(a.tex.Get(), nullptr, &a.view), "SRV");
        return a;
    }
    explicit Impl(Job j) : job(j) {
        D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
        auto open = [&](D3D_DRIVER_TYPE driver) {
            return D3D11CreateDevice(nullptr, driver, nullptr, 0, &level, 1, D3D11_SDK_VERSION, &dev, nullptr,
                                     &ctx);
        };
        if (j.warp || FAILED(open(D3D_DRIVER_TYPE_HARDWARE))) {
            check(open(D3D_DRIVER_TYPE_WARP), "D3D11 WARP");
            adapter = "WARP";
        } else {
            ComPtr<IDXGIDevice> dx;
            ComPtr<IDXGIAdapter> gpu;
            check(dev.As(&dx), "DXGI");
            check(dx->GetAdapter(&gpu), "adapter");
            DXGI_ADAPTER_DESC desc{};
            gpu->GetDesc(&desc);
            char name[600] = {};
            WideCharToMultiByte(CP_UTF8, 0, desc.Description, -1, name, sizeof(name), nullptr, nullptr);
            adapter = name;
        }
        auto vs = [&](VS &s, auto &data) {
            check(dev->CreateVertexShader(data, sizeof(data), nullptr, &s), "VS");
        };
        auto ps = [&](PS &s, auto &data) {
            check(dev->CreatePixelShader(data, sizeof(data), nullptr, &s), "PS");
        };
        vs(screen, screenVSData);
        vs(geo, geoVSData);
        ps(scene, scenePSData);
        ps(mesh, geoPSData);
        ps(vol, volumePSData);
        ps(blur, blurPSData);
        ps(finish, finishPSData);
        ps(copy, copyPSData);
        D3D11_INPUT_ELEMENT_DESC fields[] = {
            {"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"TEXCOORD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 32, D3D11_INPUT_PER_VERTEX_DATA, 0}};
        check(dev->CreateInputLayout(fields, 3, geoVSData, sizeof(geoVSData), &layout), "layout");
        D3D11_RASTERIZER_DESC raster{};
        raster.FillMode = D3D11_FILL_SOLID;
        raster.CullMode = D3D11_CULL_NONE;
        raster.DepthClipEnable = true;
        ComPtr<ID3D11RasterizerState> rs;
        check(dev->CreateRasterizerState(&raster, &rs), "rasterizer");
        ctx->RSSetState(rs.Get());
        D3D11_BUFFER_DESC b{};
        b.ByteWidth = sizeof(Constants);
        b.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        check(dev->CreateBuffer(&b, nullptr, &params), "uniforms");
        ctx->VSSetConstantBuffers(0, 1, params.GetAddressOf());
        ctx->PSSetConstantBuffers(0, 1, params.GetAddressOf());
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        for (int i = 0; i < 2; i++) {
            D3D11_SAMPLER_DESC d{};
            d.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
            d.AddressU = d.AddressV = d.AddressW =
                i ? D3D11_TEXTURE_ADDRESS_CLAMP : D3D11_TEXTURE_ADDRESS_WRAP;
            d.ComparisonFunc = D3D11_COMPARISON_NEVER;
            d.MaxLOD = FLT_MAX;
            ComPtr<ID3D11SamplerState> sm;
            check(dev->CreateSamplerState(&d, &sm), "sampler");
            ctx->PSSetSamplers(i, 1, sm.GetAddressOf());
        }
        std::vector<uint8_t> random(64 * 64 * 64);
        unsigned x = 0xdeadbeef;
        for (auto &v : random) {
            x ^= x << 13;
            x ^= x >> 17;
            x ^= x << 5;
            v = x >> 24;
        }
        D3D11_TEXTURE3D_DESC d{};
        d.Width = d.Height = d.Depth = 64;
        d.MipLevels = 1;
        d.Format = DXGI_FORMAT_R8_UNORM;
        d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        d.Usage = D3D11_USAGE_IMMUTABLE;
        D3D11_SUBRESOURCE_DATA init{random.data(), 64, 4096};
        ComPtr<ID3D11Texture3D> field;
        check(dev->CreateTexture3D(&d, &init, &field), "noise");
        check(dev->CreateShaderResourceView(field.Get(), nullptr, &noise), "noise SRV");
        ctx->PSSetShaderResources(0, 1, noise.GetAddressOf());
        D3D11_BLEND_DESC blend{};
        auto &rt = blend.RenderTarget[0];
        rt.BlendEnable = true;
        rt.RenderTargetWriteMask = 15;
        rt.BlendOp = rt.BlendOpAlpha = D3D11_BLEND_OP_ADD;
        rt.SrcBlend = rt.SrcBlendAlpha = D3D11_BLEND_ONE;
        rt.DestBlend = rt.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
        check(dev->CreateBlendState(&blend, &over), "premultiplied");
        rt.DestBlend = rt.DestBlendAlpha = D3D11_BLEND_ONE;
        check(dev->CreateBlendState(&blend, &add), "additive");
        hdr = make(j.w, j.h);
        accum = make(j.w, j.h);
        for (int i = 0; i < 6; i++)
            levels[i] = make(max(1, j.w >> (i + 1)), max(1, j.h >> (i + 1)));
        final = make(j.w, j.h, DXGI_FORMAT_R8G8B8A8_UNORM);
        D3D11_TEXTURE2D_DESC td{};
        final.tex->GetDesc(&td);
        td.Usage = D3D11_USAGE_STAGING;
        td.BindFlags = 0;
        td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        check(dev->CreateTexture2D(&td, nullptr, &staging), "staging");
        td.Format = DXGI_FORMAT_D32_FLOAT;
        td.Usage = D3D11_USAGE_DEFAULT;
        td.CPUAccessFlags = 0;
        td.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        Tex z;
        check(dev->CreateTexture2D(&td, nullptr, &z), "depth");
        check(dev->CreateDepthStencilView(z.Get(), nullptr, &depth), "depth view");
        D3D11_DEPTH_STENCIL_DESC ds{};
        ds.DepthEnable = true;
        ds.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
        ds.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
        check(dev->CreateDepthStencilState(&ds, &testOnly), "depth state");
    }
    void bind(Target &a, ID3D11BlendState *blend = nullptr, bool z = false) {
        ID3D11ShaderResourceView *empty[4]{};
        ctx->PSSetShaderResources(1, 4, empty);
        ctx->OMSetRenderTargets(1, a.out.GetAddressOf(), z ? depth.Get() : nullptr);
        D3D11_VIEWPORT vp{0, 0, float(a.w), float(a.h), 0, 1};
        ctx->RSSetViewports(1, &vp);
        ctx->OMSetBlendState(blend, nullptr, 0xffffffff);
    }
    void full(PS &shader) {
        ctx->UpdateSubresource(params.Get(), 0, nullptr, &c, 0, 0);
        ctx->IASetInputLayout(nullptr);
        ctx->VSSetShader(screen.Get(), nullptr, 0);
        ctx->PSSetShader(shader.Get(), nullptr, 0);
        ctx->Draw(3, 0);
    }
    void triangles(std::vector<Vertex> &verts, bool solid) {
        if (verts.empty())
            return;
        static_assert(sizeof(Vertex) == 48);
        if (verts.size() > capacity) {
            capacity = unsigned(verts.size() + 24576);
            D3D11_BUFFER_DESC d{};
            d.ByteWidth = capacity * sizeof(Vertex);
            d.Usage = D3D11_USAGE_DYNAMIC;
            d.BindFlags = D3D11_BIND_VERTEX_BUFFER;
            d.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
            check(dev->CreateBuffer(&d, nullptr, vb.ReleaseAndGetAddressOf()), "vertices");
        }
        D3D11_MAPPED_SUBRESOURCE map{};
        check(ctx->Map(vb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &map), "map vertices");
        memcpy(map.pData, verts.data(), verts.size() * sizeof(Vertex));
        ctx->Unmap(vb.Get(), 0);
        UINT stride = sizeof(Vertex), offset = 0;
        ctx->OMSetDepthStencilState(solid ? nullptr : testOnly.Get(), 0);
        ctx->IASetInputLayout(layout.Get());
        ctx->IASetVertexBuffers(0, 1, vb.GetAddressOf(), &stride, &offset);
        ctx->VSSetShader(geo.Get(), nullptr, 0);
        ctx->PSSetShader(mesh.Get(), nullptr, 0);
        ctx->Draw((UINT)verts.size(), 0);
        ctx->OMSetDepthStencilState(nullptr, 0);
    }
    void subframe(float time) {
        draw.generate(job, time);
        c.cam = draw.cam;
        c.ctrl = {{time, float(job.bg), job.bloom}, job.exposure};
        c.info = {{1.f / job.samples, float(job.steps), 0}, 0};
        int k = 0;
        for (auto &original : job.layers) {
            float u = original.phase(time);
            auto l = original.sample(u);
            if (u < 0 || u >= 1)
                continue;
            auto g = light(l, u);
            c.lamp[k] = {g.center, g.energy * l.power};
            c.tone[k] = {mix(l.color, l.edge, .42f), l.scale};
            ++k;
        }
        c.info.xyz.z = float(k);
        bind(hdr);
        full(scene);
        bind(hdr, over.Get());
        for (auto &original : job.layers) {
            float u = original.phase(time);
            auto l = original.sample(u);
            if (l.power <= 0 || u <= 0 || u >= 1 || (l.kind != Inferno && l.kind != Eclipse))
                continue;
            c.origin = {l.at(u) + up * ((l.kind == Eclipse ? 1.58f : 0.f) * l.scale), l.scale};
            c.base = {l.color, u};
            c.edge = {l.edge, float(l.kind)};
            c.info.w = float(l.seed % 10000) * .0064f;
            c.anim = {{l.angle, l.twist, l.power}, float(l.style)};
            c.jitter.xyz.z = l.pitch;
            c.jitter.w = l.roll;
            full(vol);
        }
        bind(hdr, over.Get(), true);
        ctx->ClearDepthStencilView(depth.Get(), D3D11_CLEAR_DEPTH, 1, 0);
        triangles(draw.solid, true);
        triangles(draw.fx, false);
        bind(accum, add.Get());
        ctx->PSSetShaderResources(1, 1, hdr.view.GetAddressOf());
        full(copy);
    }
    std::vector<uint8_t> frame(float t) {
        const float zero[] = {0, 0, 0, 0};
        ctx->ClearRenderTargetView(accum.out.Get(), zero);
        for (int i = 0; i < job.samples; i++) {
            float x = (i + .5f) / job.samples - .5f, y = ((i * 3) % job.samples + .5f) / job.samples - .5f;
            c.jitter = {{x / job.w, ((job.samples == 2) ? -y : y) / job.h, 0}, 0};
            subframe(max(0.f, t + x * job.shutter / job.fps));
        }
        Target *prev = &accum;
        for (int i = 0; i < 6; i++) {
            auto &dst = levels[i];
            bind(dst);
            ctx->PSSetShaderResources(1, 1, prev->view.GetAddressOf());
            c.anim = {{1.f / prev->w, 1.f / prev->h, float(i == 0)}, 0};
            full(blur);
            prev = &dst;
        }
        bind(final);
        ID3D11ShaderResourceView *list[] = {accum.view.Get(), levels[1].view.Get(), levels[3].view.Get(),
                                            levels[5].view.Get()};
        ctx->PSSetShaderResources(1, 4, list);
        full(finish);
        ctx->OMSetRenderTargets(0, nullptr, nullptr);
        ctx->CopyResource(staging.Get(), final.tex.Get());
        D3D11_MAPPED_SUBRESOURCE map{};
        std::vector<uint8_t> rgba(job.w * job.h * 4);
        check(ctx->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &map), "GPU readback");
        for (int i = 0; i < job.h; i++)
            memcpy(rgba.data() + i * job.w * 4, (uint8_t *)map.pData + i * map.RowPitch, job.w * 4);
        ctx->Unmap(staging.Get(), 0);
        return rgba;
    }
};
Renderer::Renderer(const Job &j) : p(std::make_unique<Impl>(j)) {}
Renderer::~Renderer() = default;
const std::string &Renderer::adapter() const { return p->adapter; }
std::vector<uint8_t> Renderer::frame(float t) { return p->frame(t); }
void png(const fs::path &file, int w, int h, const std::vector<uint8_t> &rgba) {
    ComPtr<IWICImagingFactory> factory;
    ComPtr<IWICStream> stream;
    ComPtr<IWICBitmapEncoder> enc;
    ComPtr<IWICBitmapFrameEncode> frame;
    check(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory)),
          "WIC");
    check(factory->CreateStream(&stream), "stream");
    check(stream->InitializeFromFilename(file.c_str(), GENERIC_WRITE), "open PNG");
    check(factory->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc), "PNG");
    check(enc->Initialize(stream.Get(), WICBitmapEncoderNoCache), "encode");
    check(enc->CreateNewFrame(&frame, nullptr), "PNG frame");
    check(frame->Initialize(nullptr), "frame");
    check(frame->SetSize(w, h), "size");
    WICPixelFormatGUID fmt = GUID_WICPixelFormat32bppBGRA;
    check(frame->SetPixelFormat(&fmt), "pixel format");
    if (fmt != GUID_WICPixelFormat32bppBGRA)
        throw std::runtime_error("RGBA not supported");
    auto bgra = rgba;
    for (size_t i = 0; i < bgra.size(); i += 4)
        std::swap(bgra[i], bgra[i + 2]);
    check(frame->WritePixels(h, w * 4, w * h * 4, bgra.data()), "pixels");
    check(frame->Commit(), "commit");
    check(enc->Commit(), "save PNG");
}
} // namespace lf
