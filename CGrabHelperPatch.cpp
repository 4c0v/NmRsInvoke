#include "CGrabHelperPatch.h"
#include "CGHPMemory.h"
int (*CGrabHelperPatch::s_original)(void*, uint32_t, int) = nullptr; /* This is the original function pointer*/
bool CGrabHelperPatch::s_active = false;
int CGrabHelperPatch::HookedGetSizeOfPool(void* cfg, uint32_t hash, int def) {
    int size = s_original(cfg, hash, def);
    return (hash == kPoolHash && size < kPoolSize) ? kPoolSize : size;
}
void CGrabHelperPatch::Install() { /*This is the simple hook installation*/
    uintptr_t site = Memory::FindPattern("48 8B 0D ? ? ? ? BA 6B F3 16 11 41 B8 ? ? ? ? E8 ? ? ? ?");
    if (!site) return;
    uintptr_t call = site + 18;
    s_active = Memory::Hook(call + 5 + *(int32_t*)(call + 1),
        (void*)&CGrabHelperPatch::HookedGetSizeOfPool,
        (void**)&s_original);
}