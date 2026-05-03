// platform_win32.c
// Windows platform layer for NGraphics (stub)

#include "ngraphics.h"
#include "ngraphics_platform.h"
#include <windows.h>

//=============================================================================
// Internal platform functions used by the software backend (optional)
//=============================================================================

void* ngfx_platform_create_window(const char* title, int width, int height, uint32_t flags) {
    // Stub: create a dummy window or return NULL
    (void)title; (void)width; (void)height; (void)flags;
    // In a real implementation, you would call CreateWindowExW and return the HWND.
    return NULL;
}

void ngfx_platform_poll_events(void* window) {
    // Stub: process Windows messages
    (void)window;
    // Real implementation would call PeekMessage, TranslateMessage, DispatchMessage.
}

//=============================================================================
// Surface creation (required by Vulkan‑like API)
//=============================================================================

NGFX_API NGFX_Result ngfxCreateWin32Surface(NGFX_Instance instance,
                                            const NGFX_Win32SurfaceCreateInfo* pCreateInfo,
                                            NGFX_Surface* pSurface) {
    if (!instance || !pCreateInfo || !pSurface)
        return NGFX_ERROR_INITIALIZATION_FAILED;

    // In a real implementation, you would create a VkSurfaceKHR or a software surface.
    // For now, we just allocate a dummy handle.
    // We'll treat the surface as an opaque pointer to a struct that holds the HWND.
    struct Win32Surface {
        HWND hwnd;
        HINSTANCE hinstance;
    };
    struct Win32Surface* surf = (struct Win32Surface*)malloc(sizeof(struct Win32Surface));
    if (!surf) return NGFX_ERROR_OUT_OF_HOST_MEMORY;

    surf->hwnd = (HWND)pCreateInfo->hwnd;
    surf->hinstance = (HINSTANCE)pCreateInfo->hinstance;

    *pSurface = (NGFX_Surface)surf;
    return NGFX_SUCCESS;
}

// The dispatch table will call this function when the user calls ngfxDestroySurface.
// Note: ngfxDestroySurface is implemented in ngfx_instance.c as a wrapper.
// You may need to provide the actual destruction here if the dispatch table calls it.
// For now, we rely on the fact that the software backend does not implement surface destruction.