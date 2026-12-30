// Optional, read-only PlayStation input for hosts that cannot see Vodka's HID pads.
// No registration of raw input, no driver, thread, hook or changes to the game window.
#pragma once
#include "controller.hpp"
#include <vector>

namespace manette {
class SonyReader {
    struct Device {
        HANDLE id = nullptr;
        HANDLE file = INVALID_HANDLE_VALUE;
        Sony type{};
        OVERLAPPED operation{};
        bool pending = false;
        uint8_t bytes[128]{};
        Raw latest{};
        ULONGLONG received = 0;

        void close() {
            if (file == INVALID_HANDLE_VALUE) return;
            if (pending) {
                CancelIoEx(file, &operation);
                DWORD ignored = 0;
                GetOverlappedResult(file, &operation, &ignored, TRUE);
            }
            CloseHandle(file);
            file = INVALID_HANDLE_VALUE;
            id = nullptr;
            pending = false;
            received = 0;
        }
        ~Device() { close(); }
        // A single outstanding read per handle. A queued and an immediate
        // completion both get their byte count from GetOverlappedResult.
        __declspec(noinline) bool next(ULONGLONG now) {
            if (!pending) {
                operation = {};
                if (!ReadFile(file, bytes, sizeof bytes, nullptr, &operation)) {
                    pending = GetLastError() == ERROR_IO_PENDING;
                    if (!pending) close();
                    return false;
                }
            }
            DWORD count = 0;
            if (!GetOverlappedResult(file, &operation, &count, FALSE)) {
                pending = GetLastError() == ERROR_IO_INCOMPLETE;
                if (!pending) close();
                return false;
            }
            pending = false;
            if (!count) { close(); return false; }
            Raw report;
            if (decode(type, bytes, count, report)) {
                latest = report;
                received = now;
            }
            return true;
        }
        const Raw* poll(ULONGLONG now) {
            if (!id) return nullptr;
            // Drain queued input after a slow frame, never wait on a normal tick.
            for (int i = 0; i < 64; ++i) if (!next(now)) break;
            return received && now - received < 1000 ? &latest : nullptr;
        }
    };
    Device devices[sonyCount]{};
    ULONGLONG nextScan = 0;
    void scan() {
        UINT count = 0;
        if (GetRawInputDeviceList(nullptr, &count, sizeof(RAWINPUTDEVICELIST)) != 0 ||
            count == 0 || count > 4096) return;
        std::vector<RAWINPUTDEVICELIST> list(count);
        const UINT n = GetRawInputDeviceList(list.data(), &count, sizeof(RAWINPUTDEVICELIST));
        if (n == UINT(-1)) return; // devices changed, retry on the next scan
        for (UINT i = 0; i < n; ++i) {
            if (list[i].dwType != RIM_TYPEHID) continue;
            const HANDLE id = list[i].hDevice;
            Device* freeSlot = nullptr;
            for (auto& d : devices) {
                if (d.id == id) { freeSlot = nullptr; break; }
                if (!d.id && !freeSlot) freeSlot = &d;
            }
            if (!freeSlot) continue;
            RID_DEVICE_INFO info{};
            UINT size = info.cbSize = sizeof info;
            if (GetRawInputDeviceInfoW(id, RIDI_DEVICEINFO, &info, &size) == UINT(-1) ||
                info.dwType != RIM_TYPEHID || info.hid.usUsagePage != 1 ||
                (info.hid.usUsage != 4 && info.hid.usUsage != 5)) continue;
            const auto type = model(info.hid.dwVendorId, info.hid.dwProductId);
            if (type == Sony::none) continue;
            UINT chars = 0;
            if (GetRawInputDeviceInfoW(id, RIDI_DEVICENAME, nullptr, &chars) != 0 ||
                chars == 0 || chars > 32768) continue;
            std::vector<wchar_t> path(chars + 1);
            if (GetRawInputDeviceInfoW(id, RIDI_DEVICENAME, path.data(), &chars) == UINT(-1)) continue;
            const auto f = CreateFileW(path.data(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                       nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
            if (f == INVALID_HANDLE_VALUE) continue; // e.g. exclusive mode: keep ViceHook
            freeSlot->file = f;
            freeSlot->id = id;
            freeSlot->type = type;
        }
    }
public:
    SonyReader() = default;
    SonyReader(const SonyReader&) = delete;
    SonyReader& operator=(const SonyReader&) = delete;
    void poll(Samples& inputs, ULONGLONG now) {
        if (now >= nextScan) {
            nextScan = now + 3000;
            scan();
        }
        for (size_t i = 0; i < sonyCount; ++i) inputs[i+1] = devices[i].poll(now);
    }
};

template<class Reader = SonyReader>
struct ControllerInput {
    BOOL (*readHost)(Raw*) = nullptr;
    int (*kindHost)() = nullptr;
    bool enabled = true;
    Controller state{};
    Reader sony{};
    template<class Resolve> void bind(const Resolve& from) {
        from(readHost,"getPadState");
        from(kindHost,"getPadKind");
    }
    void configure(bool active, const char* configPath) {
        enabled = active;
        char value[24]{};
        GetPrivateProfileStringA("Manette","Symboles","auto",value,sizeof value,configPath);
        state.style = symbols(value);
    }
    void poll(bool keep) {
        Samples inputs{};
        Raw raw{};
        if (enabled) {
            if (readHost && readHost(&raw)) inputs[0] = &raw;
            sony.poll(inputs,GetTickCount64());
        }
        state.update(inputs, inputs[0] && kindHost ? kindHost() : 0, keep);
    }
};
} // namespace manette
