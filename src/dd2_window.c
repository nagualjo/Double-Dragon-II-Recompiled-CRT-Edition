#include "cyc_video.h"
#include "dd2_window_host.h"
#include "dd2_widescreen.h"

#undef SDL_RenderSetLogicalSize

/* The cycle host calls this on the window thread after the new picture
 * size is available. Its normal logical-size update still runs first. */
int SDLCALL dd2_set_logical_size(SDL_Renderer *renderer, int width, int height,
                                void (*measure_window)(int, int *, int *),
                                int *nominal_w, int *nominal_h)
{
    const int result = SDL_RenderSetLogicalSize(renderer, width, height);
    if (result != 0 || width <= 0 || height <= 0) return result;

    SDL_Window *window = SDL_RenderGetWindow(renderer);
    if (!window) return result;

    static Uint32 window_id;
    static int logical_w, logical_h;
    static bool was_wide;
    const Uint32 id = SDL_GetWindowID(window);
    /* Applying settings can report the old size before the next frame. */
    if (id == window_id && width == logical_w && height == logical_h) return result;
    /* Disabling the mod can expose the host's pending wide frame once more.
     * Wait for the native canvas instead of resizing to that fallback frame. */
    const bool wide = dd2_widescreen_active() || (was_wide && cyc_video_width() > 256);
    const bool changed = id == window_id && wide != was_wide;
    window_id = id;
    logical_w = width;
    logical_h = height;
    was_wide = wide;
    if (!changed) return result;

    const int display = SDL_GetWindowDisplayIndex(window);
    measure_window(display, nominal_w, nominal_h);
    const Uint32 flags = SDL_GetWindowFlags(window);
    if (flags & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED | SDL_WINDOW_MINIMIZED))
        return result;

    int current_w, current_h;
    SDL_GetWindowSize(window, &current_w, &current_h);
    double scale = (double)current_h / height;

    SDL_Rect area;
    int top = 0, left = 0, bottom = 0, right = 0;
    const bool fit = SDL_GetDisplayUsableBounds(display, &area) == 0;
    if (fit) {
        SDL_GetWindowBordersSize(window, &top, &left, &bottom, &right);
        const double width_limit = (double)(area.w - left - right) / width;
        const double height_limit = (double)(area.h - top - bottom) / height;
        if (scale > width_limit) scale = width_limit;
        if (scale > height_limit) scale = height_limit;
    }
    const int new_w = (int)(width * scale + 0.5);
    const int new_h = (int)(height * scale + 0.5);
    if (new_w <= 0 || new_h <= 0 || (new_w == current_w && new_h == current_h))
        return result;

    SDL_SetWindowSize(window, new_w, new_h);
    if (fit) {
        int x, y;
        SDL_GetWindowPosition(window, &x, &y);
        const int max_x = area.x + area.w - right - new_w;
        const int max_y = area.y + area.h - bottom - new_h;
        const int adjusted_x = SDL_clamp(x, area.x + left, max_x);
        const int adjusted_y = SDL_clamp(y, area.y + top, max_y);
        if (adjusted_x != x || adjusted_y != y)
            SDL_SetWindowPosition(window, adjusted_x, adjusted_y);
    }
    return result;
}
