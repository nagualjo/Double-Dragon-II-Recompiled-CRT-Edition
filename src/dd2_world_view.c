#include "dd2_world_view.h"

#include "cyc_render.h"
#include "hw.h"

#include <stddef.h>
#include <string.h>

enum {
    NATIVE_W = 256,
    NATIVE_H = 240,
    PAGES = 4,
    PAGE_TILES = 32,
    PLAYFIELD_ROWS = 24,
    ATTRIBUTE_ROWS = 6,
    ATTRIBUTE_COLUMNS = 8,
    PAGE_POINTER_BYTES = 60,
    MISSION_W = PAGES * NATIVE_W
};

#if NESRECOMP_NATIVE_PRG_GUARDS
static uint8_t tiles[PLAYFIELD_ROWS][PAGES * PAGE_TILES];
static uint8_t attributes[PAGES][ATTRIBUTE_ROWS][ATTRIBUTE_COLUMNS];
static bool load_mission_map(void)
{
    /* USA Rev 1, Mission 1 area 0. The native loader reads row pointers
     * from paired PRG banks 0/1 and queues attributes in a separate batch.
     * The addresses were checked against the live CIRAM trace in WS-03. */
    static const size_t attr_offsets[PAGES] = {0x0965, 0x0ea4, 0x0e67, 0x170d};
    static uint64_t previous_epoch;
    static bool valid;
    const uint64_t epoch = hw_prg_guard_epoch;
    size_t size = 0;
    const uint8_t *prg = hw_prg_guard_image(&size);
    if (!prg || size != 128 * 1024) return false;
    if (epoch == previous_epoch && valid) return true;

    valid = false;
    previous_epoch = epoch;
    for (int page = 0; page < PAGES; ++page) {
        for (int row = 0; row < PLAYFIELD_ROWS; ++row) {
            const size_t entry = (size_t)(page * PAGE_POINTER_BYTES + row * 2);
            const unsigned address = prg[entry] | (unsigned)prg[entry + 1] << 8;
            if (address < 0x8000 || address + PAGE_TILES > 0xc000) return false;
            for (int column = 0; column < PAGE_TILES; ++column)
                tiles[row][page * PAGE_TILES + column] = prg[address - 0x8000 + (unsigned)column];
        }
        for (int row = 0; row < ATTRIBUTE_ROWS; ++row)
            for (int col = 0; col < ATTRIBUTE_COLUMNS; ++col)
                attributes[page][row][col] = prg[attr_offsets[page] + (size_t)(row * ATTRIBUTE_COLUMNS + col)];
    }
    valid = true;
    return true;
}

typedef struct {
    unsigned low, high, palette;
} TileRow;

static TileRow terrain_row(int tile_x, int local_y, uint16_t table)
{
    const int tile_y = local_y / 8;
    const int attribute = attributes[tile_x / PAGE_TILES][local_y / 32][(tile_x % PAGE_TILES) / 4];
    const unsigned quadrant = (unsigned)((tile_x & 2) | ((tile_y & 2) << 1));
    const uint16_t address = (uint16_t)(table + tiles[tile_y][tile_x] * 16 + (local_y & 7));
    return (TileRow){
        .low = cyc_render_chr(address), .high = cyc_render_chr((uint16_t)(address + 8)),
        .palette = (((unsigned)attribute >> quadrant) & 3u) * 4u,
    };
}

static unsigned terrain_pixel(TileRow row, int world_x)
{
    const unsigned bit = 7u - (unsigned)(world_x & 7);
    return ((row.low >> bit) & 1u) | (((row.high >> bit) & 1u) << 1);
}

static uint32_t terrain_color(TileRow row, int world_x, const uint32_t colors[16])
{
    const unsigned value = terrain_pixel(row, world_x);
    return colors[value ? row.palette + value : 0];
}

static int floor_divide(int value, int divisor)
{
    const int remainder = value % divisor;
    return value / divisor - (remainder < 0);
}

static int terrain_y(const Dd2WorldView *view, int native_y)
{
    int sample = floor_divide(native_y - view->shift_y, view->scale);
    if (sample < view->top) sample = view->top;
    if (sample >= view->bottom - 1) sample = view->bottom - 2;
    return sample - view->top;
}

static void draw_wide_sprites(uint32_t *picture, int width, int height, int left, int right,
                              const Dd2WorldView *view, uint16_t bg_table, const uint32_t bg_colors[16])
{
    size_t count;
    const Dd2WideSprite *sprites = dd2_wide_sprites_visible(&count);
    const int scale = view->scale;
    const int origin_x = left - view->crop_left * scale;
    const int origin_y = -view->crop_top * scale;
    for (size_t i = 0; i < count; ++i) {
        const size_t index = view->reverse_sprite_priority ? count - 1 - i : i;
        const Dd2WideSprite *sprite = &sprites[index];
        const int x0 = origin_x + sprite->x * scale + view->sprite_shift_x[sprite->actor];
        if (x0 >= width || x0 + 8 * scale <= 0 || (x0 >= left && x0 + 8 * scale <= right)) continue;

        const int y0 = origin_y + sprite->y * scale + view->sprite_shift_y[sprite->actor];
        for (int py = 0; py < 16; ++py) {
            const int line = sprite->y + py;
            if (line < view->top || line >= view->bottom - 1 || !(cyc_render_line_mask(line) & 0x10)) continue;
            const int mode_line = view->sprite_glide ? view->top : line;
            const bool tall = cyc_render_line_sprite16(mode_line);
            const int sprite_height = tall ? 16 : 8;
            if (py >= sprite_height) continue;
            const int source_y = (sprite->attributes & 0x80) ? sprite_height - 1 - py : py;
            const unsigned table = tall ? (sprite->tile & 1u) * 0x1000u : cyc_render_line_sprite_table(mode_line);
            const unsigned tile = tall ? (sprite->tile & 0xfeu) + (unsigned)(source_y / 8) : sprite->tile;
            const uint16_t address = (uint16_t)(table + tile * 16 + (source_y & 7));
            const unsigned lo = cyc_render_chr(address), hi = cyc_render_chr((uint16_t)(address + 8));
            if (!(lo | hi)) continue;
            for (int px = 0; px < 8; ++px) {
                const unsigned bit = (sprite->attributes & 0x40) ? (unsigned)px : 7u - (unsigned)px;
                const unsigned color = ((lo >> bit) & 1u) | (((hi >> bit) & 1u) << 1);
                if (!color) continue;
                const uint32_t argb = cyc_render_color(16 + (sprite->attributes & 3u) * 4u + color);
                const int x_begin = x0 + px * scale;
                const int y_begin = y0 + py * scale;
                for (int dy = 0; dy < scale; ++dy) {
                    const int y = y_begin + dy;
                    if (y < 0 || y >= height) continue;
                    const int native_y = view->crop_top * scale + y;
                    if (native_y / scale < view->top || native_y / scale >= view->bottom) continue;
                    uint32_t *row = picture + (size_t)y * (size_t)width;
                    for (int dx = 0; dx < scale; ++dx) {
                        const int x = x_begin + dx;
                        if (x < 0 || x >= width || (x >= left && x < right)) continue;
                        const int world = view->camera + floor_divide(x - origin_x - view->shift_x, scale);
                        if (world < 0 || world >= MISSION_W) continue;
                        if (!(sprite->attributes & 0x20)) {
                            row[x] = argb;
                            continue;
                        }
                        const int local_y = terrain_y(view, native_y);
                        const TileRow pattern = terrain_row(world / 8, local_y, bg_table);
                        row[x] = terrain_pixel(pattern, world) ? terrain_color(pattern, world, bg_colors) : argb;
                    }
                }
            }
        }
    }
}

static void draw_margin(uint32_t *row, int begin, int end, int offset, int scale,
                        int camera, int world_y, uint16_t table, const uint32_t colors[16])
{
    int tile = -1;
    TileRow pattern = {0};
    for (int x = begin; x < end;) {
        const int native = floor_divide(x + offset, scale);
        const int world = camera + native;
        int next = (native + 1) * scale - offset;
        if (next > end) next = end;
        if (world >= 0 && world < MISSION_W) {
            if (tile != world / 8) {
                tile = world / 8;
                pattern = terrain_row(tile, world_y, table);
            }
            const uint32_t color = terrain_color(pattern, world, colors);
            for (; x < next; ++x) row[x] = color;
        } else {
            for (; x < next; ++x) row[x] = 0xff000000u;
        }
    }
}
#endif

bool dd2_world_view_expand(uint32_t *picture, int width, int height, int center_width,
                           const Dd2WorldView *view, const uint32_t *background)
{
#if !NESRECOMP_NATIVE_PRG_GUARDS
    (void)picture;
    (void)width;
    (void)height;
    (void)center_width;
    (void)view;
    (void)background;
    return false;
#else
    if (!picture || !background || !view || view->scale <= 0 || center_width >= width ||
        view->top < 0 || view->bottom > NATIVE_H ||
        view->bottom - view->top < 160 || view->bottom - view->top > PLAYFIELD_ROWS * 8 ||
        view->camera < 0 || view->camera > MISSION_W - NATIVE_W || !load_mission_map()) {
        return false;
    }

    /* Compare the decoded map against the exact captured native layer before
     * trusting this frame's CHR mapping, palette and inferred camera origin. */
    const uint16_t table = cyc_render_line_bg_table(view->top);
    const uint8_t effect = cyc_render_line_mask(NATIVE_H - 1) & 0xe1u;
    if (effect & 1u) return false;
    uint32_t colors[16];
    for (int i = 0; i < 16; ++i) colors[i] = cyc_render_color(i);
    for (int y = view->top; y < view->bottom; ++y) {
        if ((cyc_render_line_mask(y) & 0xe9u) != (effect | 8u) ||
            cyc_render_line_bg_table(y) != table) return false;
    }
    for (int y = view->top + 5; y < view->bottom - 4; y += 11) {
        for (int x = 16; x < NATIVE_W - 16; x += 17) {
            const int world = view->camera + x;
            const TileRow pattern = terrain_row(world / 8, y - view->top, table);
            if (terrain_color(pattern, world, colors) != background[y * NATIVE_W + x]) return false;
        }
    }

    const int scale = view->scale;
    const int margins = width - center_width;
    const int centered = margins / 2;
    const int stock_world_x = (view->camera + view->crop_left) * scale - view->shift_x;
    int world_left = stock_world_x - centered;
    const int last_world_left = MISSION_W * scale - width;
    if (world_left < 0) world_left = 0;
    if (world_left > last_world_left) world_left = last_world_left;

    /* Keep the whole cropped native plane visible even if interpolation
     * briefly puts its edge beyond the map. */
    int left = stock_world_x - world_left;
    if (left < 0) left = 0;
    if (left > margins) left = margins;
    const int right = left + center_width;
    const int offset = view->crop_left * scale - left - view->shift_x;
    int previous_world_y = -1;
    for (int y = 0; y < height; ++y) {
        const int native_y = view->crop_top * scale + y;
        if (native_y / scale < view->top || native_y / scale >= view->bottom) continue;
        const int local_y = terrain_y(view, native_y);
        uint32_t *row = picture + (size_t)y * (size_t)width;
        /* Only move verified playfield rows. HUD and fallback stay centered. */
        if (left != centered)
            memmove(row + left, row + centered, (size_t)center_width * sizeof(*row));
        if (local_y == previous_world_y) {
            const uint32_t *previous = row - width;
            memcpy(row, previous, (size_t)left * sizeof(*row));
            memcpy(row + right, previous + right, (size_t)(width - right) * sizeof(*row));
        } else {
            draw_margin(row, 0, left, offset, scale, view->camera, local_y, table, colors);
            draw_margin(row, right, width, offset, scale, view->camera, local_y, table, colors);
        }
        previous_world_y = local_y;
    }
    draw_wide_sprites(picture, width, height, left, right, view, table, colors);
    return true;
#endif
}
