#ifndef DD2_WINDOW_HOST_H
#define DD2_WINDOW_HOST_H

#ifndef SDL_MAIN_HANDLED
#define SDL_MAIN_HANDLED
#endif
#include <SDL.h>

int SDLCALL dd2_set_logical_size(SDL_Renderer *renderer, int width, int height,
                                void (*measure_window)(int, int *, int *),
                                int *nominal_w, int *nominal_h);

/* The build includes this adapter only in cyc_sdl.c. Keep its cached
 * configured size in sync when DD2 changes the picture's aspect. */
#define SDL_RenderSetLogicalSize(renderer, width, height) \
    dd2_set_logical_size((renderer), (width), (height), window_size, &s_window_w, &s_window_h)

#endif
