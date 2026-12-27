#include <windows.h>
#include <d3dcompiler.h>
#include <iostream>
#include <fstream>
#include <string>
int main(int argc, char **argv) {
    if (argc != 3)
        return 1;
    std::ifstream in(argv[1], std::ios::binary);
    std::string src((std::istreambuf_iterator<char>(in)), {});
    std::ofstream out(argv[2]);
    for (std::string name :
         {"screenVS", "geoVS", "scenePS", "volumePS", "geoPS", "blurPS", "finishPS", "copyPS"}) {
        ID3DBlob *code = nullptr, *err = nullptr;
        HRESULT hr = D3DCompile(src.data(), src.size(), "forge.hlsl", nullptr, nullptr, name.c_str(),
                                name.ends_with("VS") ? "vs_5_0" : "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0,
                                &code, &err);
        if (err) {
            std::cerr << (char *)err->GetBufferPointer();
            err->Release();
        }
        if (FAILED(hr)) {
            out.close();
            std::remove(argv[2]);
            return 2;
        }
        out << "static const unsigned char " << name << "Data[]={\n";
        for (size_t i = 0; i < code->GetBufferSize(); ++i) {
            out << int(((unsigned char *)code->GetBufferPointer())[i]) << ",";
            if (i % 32 == 31)
                out << "\n";
        }
        out << "};\n";
        code->Release();
    }
    return out.good() ? 0 : 3;
}
