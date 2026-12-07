#pragma once
#include "MinHook.h"
#include <windows.h>
#include <psapi.h>
#include <cstdint>
#include <cstdlib>
#include <vector>
#pragma comment(lib, "psapi.lib")
namespace Memory { /* Memory stuff*/
    inline uintptr_t FindPattern(const char* pat) {
        std::vector<int> b;
        for (char* p = (char*)pat; *p;) {
            if (*p == ' ') ++p;
            else if (*p == '?') { b.push_back(-1); ++p; }
            else b.push_back((int)strtoul(p, &p, 16));
        } /* For the pattern*/
        MODULEINFO mi{};
        GetModuleInformation(GetCurrentProcess(), GetModuleHandle(nullptr), &mi, sizeof(mi));
        auto base = (uint8_t*)mi.lpBaseOfDll;
        for (size_t i = 0; i + b.size() <= mi.SizeOfImage; ++i) {
            size_t j = 0;
            while (j < b.size() && (b[j] < 0 || base[i + j] == b[j])) ++j;
            if (j == b.size()) return (uintptr_t)(base + i);
        }
        return 0;
    }  /* FindPattern*/
    inline bool Hook(uintptr_t target, void* detour, void** orig) {
        return target && MH_CreateHook((LPVOID)target, detour, orig) == MH_OK
            && MH_EnableHook((LPVOID)target) == MH_OK;
    }
}