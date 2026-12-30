#include <cstddef>
#include <cstdint>
#include <cstring>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#define WINAPI __attribute__((ms_abi))
using DWORD = std::uint32_t;
using BOOL = int;
using HINSTANCE = void*;
using LPVOID = void*;
using HANDLE = void*;
extern "C" void* WINAPI GetModuleHandleW(const void*);
extern "C" BOOL WINAPI VirtualProtect(void*, std::size_t, DWORD, DWORD*);
extern "C" BOOL WINAPI FlushInstructionCache(HANDLE, const void*, std::size_t);
extern "C" void WINAPI OutputDebugStringA(const char*);
#endif

namespace {
using Byte = unsigned char;
constexpr std::int16_t signature[] = {
    0x56, 0x48, 0x83, 0xEC, 0x40, 0x48, 0x89, 0xCE, 0x48, 0x8B, 0x05, -1, -1, -1, -1, 0x48,
    0x31, 0xE0, 0x48, 0x89, 0x44, 0x24, 0x38, 0x48, 0x8B, 0x49, 0x40, 0x48, 0x85, 0xC9, 0x74, -1,
    0x48, 0x8B, 0x01, 0x48, 0x8B, 0x40, 0x10, 0xFF, 0x15, -1, -1, -1, -1, 0x84, 0xC0, 0x75,
    -1, 0x48, 0x8B, 0x4E, 0x48, 0x48, 0x8B, 0x01, 0x48, 0x8B, 0x80, 0xE8, 0x00, 0x00, 0x00, 0x48,
    0x8D, 0x54, 0x24, 0x28, 0x41, 0xB8, 0xE8, 0x02, 0x00, 0x00, 0xFF, 0x15, -1, -1, -1, -1,
    0x80, 0x7C, 0x24, 0x30, 0x01, 0x75, -1, 0x48, 0x8B, 0x4C, 0x24, 0x28, 0x0F, 0x1F, 0x40, 0x00,
    0x48, 0x89, 0xC8, 0x48, 0x8B, 0x49, 0x08, 0x48, 0x8B, 0x89, 0x38, 0x02, 0x00, 0x00, 0x48, 0x85,
    0xC9, 0x75, -1, 0x83, 0x78, 0x18, 0x02, 0x0F, 0x94, 0xC0, 0xEB, -1, 0x31, 0xC0, 0x48, 0x8B,
    0x4C, 0x24, 0x38, 0x48, 0x31, 0xE1, 0x48, 0x8B, 0x15, -1, -1, -1, -1, 0x48, 0x39, 0xCA,
    0x75, -1, 0x48, 0x83, 0xC4, 0x40, 0x5E, 0xC3, 0xE8, -1, -1, -1, -1, 0x48, 0x8B, 0x4C,
    0x24, 0x38, 0x48, 0x31, 0xE1, 0xE8, -1, -1, -1, -1, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC,
    0x48, 0x89, 0xD0, 0x48, 0x8D, 0x15, -1, -1, -1, -1, 0x48, 0x89, 0x10, 0x0F, 0xB7, 0x49,
    0x08, 0x66, 0x89, 0x48, 0x08, 0xC3, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC,
    0x0F, 0xB6, 0x41, 0x09, 0x0A, 0x41, 0x08, 0x0F, 0x94, 0xC0, 0xC3,
};
constexpr std::size_t secondOffset = 0xD0;
constexpr std::uint64_t returnTrue = 0x0000C300000001B8ULL;

template<class T> inline T read(const Byte* p) {
    T value{};
    std::memcpy(&value, p, sizeof(value));
    return value;
}

static bool enableMainMenu() {
    auto* base = reinterpret_cast<Byte*>(GetModuleHandleW(nullptr));
    if (!base || read<std::uint16_t>(base) != 0x5A4D) return false;
    const auto peOffset = read<std::uint32_t>(base + 0x3C);
    if (peOffset > 0x1000) return false;
    const auto* pe = base + peOffset;
    if (read<std::uint32_t>(pe) != 0x4550 || read<std::uint16_t>(pe + 4) != 0x8664) return false;
    const auto* opt = pe + 24;
    if (read<std::uint16_t>(opt) != 0x20B) return false;
    const auto imageSize = read<std::uint32_t>(opt + 56);
    const auto count = read<std::uint16_t>(pe + 6);
    const auto* section = opt + read<std::uint16_t>(pe + 20);
    Byte* found = nullptr;
    for (unsigned s = 0; s < count; ++s, section += 40) {
        if (read<std::uint64_t>(section) != 0x000000747865742EULL) continue;
        const auto size = read<std::uint32_t>(section + 8);
        const auto rva = read<std::uint32_t>(section + 12);
        if (size < sizeof(signature)/sizeof(signature[0]) || rva > imageSize || size > imageSize-rva) return false;
        const auto* start = base + rva;
        constexpr auto length = sizeof(signature)/sizeof(signature[0]);
        for (std::size_t i = 0; i <= size-length; i += 8) {
            const auto* p = start + i;
            if (read<std::uint64_t>(p) != 0xCE894840EC834856ULL) continue;
            std::size_t j = 8;
            for (; j < length; ++j)
                if (signature[j] >= 0 && p[j] != signature[j]) break;
            if (j != length) continue;
            if (found) return false;
            found = base + rva + i;
        }
    }
    if (!found || (reinterpret_cast<std::uintptr_t>(found) & 7)) return false;
    auto* second = found + secondOffset;
    if ((reinterpret_cast<std::uintptr_t>(found) >> 12) !=
        (reinterpret_cast<std::uintptr_t>(second + 7) >> 12)) return false;
    DWORD oldProtection{};
    const auto span = secondOffset + 8;
    if (!VirtualProtect(found, span, 0x40, &oldProtection)) return false;
    auto* gate = reinterpret_cast<volatile std::uint64_t*>(found);
    auto* fallback = reinterpret_cast<volatile std::uint64_t*>(second);
    const auto oldGate = *gate, oldFallback = *fallback;
    *gate = (oldGate & 0xFFFF000000000000ULL) | returnTrue;
    *fallback = (oldFallback & 0xFFFF000000000000ULL) | returnTrue;
    const auto process = reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(-1));
    const bool flushed = FlushInstructionCache(process, found, span) != 0;
    if (!flushed) {
        *gate = oldGate;
        *fallback = oldFallback;
        FlushInstructionCache(process, found, span);
    }
    DWORD ignored{};
    if (!VirtualProtect(found, span, oldProtection, &ignored)) {
        *gate = oldGate;
        *fallback = oldFallback;
        FlushInstructionCache(process, found, span);
        VirtualProtect(found, span, oldProtection, &ignored);
        return false;
    }
    return flushed;
}
}

extern "C" BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == 1) {
        OutputDebugStringA(enableMainMenu()
            ? "[EnableOreUI] Main menu enabled."
            : "[EnableOreUI] Main menu patch failed or unsupported build.");
    }
    return 1;
}