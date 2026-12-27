#pragma once
#include "engine.hpp"
#include <windows.h>
#include <fstream>
#include <sstream>
#include <iostream>
namespace lf {
inline std::string path8(const fs::path &p) {
    auto s = p.u8string();
    return {s.begin(), s.end()};
}
// 通过匿名管道传输 RGBA。只传固定选项、受控数值和新建的文件名。
struct Handle {
    HANDLE h = nullptr;
    Handle() = default;
    Handle(const Handle &) = delete;
    void close() {
        if (h && h != INVALID_HANDLE_VALUE)
            CloseHandle(h);
        h = nullptr;
    }
    ~Handle() { close(); }
};
struct Movie {
    Handle process, writer;
    explicit Movie(const fs::path &out, const Job &j) {
        std::wstring env(32768, L'\0');
        DWORD len = GetEnvironmentVariableW(L"PATH", env.data(), DWORD(env.size()));
        if (len >= env.size())
            throw std::runtime_error("PATH too long");
        env.resize(len);
        std::wistringstream paths(env);
        std::wstring dir;
        fs::path exe;
        while (std::getline(paths, dir, L';')) {
            if (dir.size() >= 2 && dir.front() == L'"' && dir.back() == L'"')
                dir = dir.substr(1, dir.size() - 2);
            fs::path f = fs::path(dir) / L"ffmpeg.exe";
            std::error_code err;
            if (f.is_absolute() && fs::is_regular_file(f, err)) {
                exe = f;
                break;
            }
        }
        if (exe.empty())
            throw std::runtime_error(
                "MP4 needs ffmpeg.exe with libx264 on PATH. PNG and atlas work standalone.");
        SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
        Handle read, log;
        if (!CreatePipe(&read.h, &writer.h, &sa, 1024 * 1024) ||
            !SetHandleInformation(writer.h, HANDLE_FLAG_INHERIT, 0))
            throw std::runtime_error("video pipe creation failed");
        log.h = CreateFileW((out.parent_path() / L"ffmpeg.log").c_str(), GENERIC_WRITE, FILE_SHARE_READ, &sa,
                            CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (log.h == INVALID_HANDLE_VALUE)
            throw std::runtime_error("cannot open encoder log");
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdInput = read.h;
        si.hStdOutput = si.hStdError = log.h;
        PROCESS_INFORMATION proc{};
        std::wstring cmd =
            L"\"" + exe.wstring() +
            L"\" -hide_banner -loglevel error -nostdin -n -f rawvideo -pix_fmt rgba -s " +
            std::to_wstring(j.w) + L"x" + std::to_wstring(j.h) + L" -r " + std::to_wstring(j.fps) +
            L" -i pipe:0 -an -vf scale=out_color_matrix=bt709 -c:v libx264 -preset veryfast -crf 15 -pix_fmt "
            L"yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart \"" +
            out.wstring() + L"\"";
        if (!CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr,
                            nullptr, &si, &proc))
            throw std::runtime_error("could not start FFmpeg");
        CloseHandle(proc.hThread);
        process.h = proc.hProcess;
    }
    void submit(const std::vector<uint8_t> &frame) {
        size_t offset = 0;
        while (offset < frame.size()) {
            DWORD n = 0;
            if (!WriteFile(writer.h, frame.data() + offset, DWORD(frame.size() - offset), &n, nullptr) || !n)
                throw std::runtime_error("encoder pipe closed, see ffmpeg.log");
            offset += n;
        }
    }
    void finish() {
        writer.close();
        DWORD code = 1;
        if (WaitForSingleObject(process.h, 120000) != WAIT_OBJECT_0 ||
            !GetExitCodeProcess(process.h, &code) || code)
            throw std::runtime_error("encoding failed, see ffmpeg.log");
        process.close();
    }
    ~Movie() {
        writer.close();
        if (process.h && WaitForSingleObject(process.h, 5000) == WAIT_TIMEOUT)
            TerminateProcess(process.h, 1);
    }
};
} // namespace lf
