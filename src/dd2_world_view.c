#include "dd2_world_view.h"
#include "../mods/characters.h"

#include "cyc_render.h"
#include "hw.h"

#include <stddef.h>
#include <string.h>

enum {
    NATIVE_W = 256,
    NATIVE_H = 240,
    MAX_PAGES = 4,
    PAGE_TILES = 32,
    PAGE_ROWS = 30,
    ATTRIBUTE_COLUMNS = 8,
    ATTRIBUTE_BYTES = 64,
    FINAL_CONFRONTATION_AREA = 13,
    FINAL_ARENA_AREA = 14
};

/* USA Rev 1, authored map rows with a shared graphics set. Camera Y is
 * measured from the bottom of the level, so it decreases during a descent. */
static const Dd2WorldBand bands[] = {
    {DD2_TURF_AREA,   0, 0, 4},  /* Street */
    {DD2_TURF_AREA, 240, 0, 4},  /* First landing and second ladder */
    {DD2_TURF_AREA, 480, 0, 4},  /* Upper balcony and roof */
    {DD2_HELIPORT_AREA,   0, 0, 2},
    {DD2_HELIPORT_AREA, 240, 0, 4},
    {DD2_UNDERSEA_AREA,   0, 0, 4},
    {DD2_UNDERSEA_AREA, 240, 1, 1},  /* Only the shaft page uses this graphics set. */
    {DD2_UNDERSEA_AREA, 480, 0, 2},
    {DD2_FOREST_AREA,   0, 0, 3},  /* River and lower shelves */
    {DD2_FOREST_AREA, 240, 0, 4},  /* Forest of Death, upper run */
    {DD2_MANSION_AREA,  0, 0, 3},  /* Flames and timed platforms */
    {DD2_ILLUSION_AREA,   0, 1, 3}, /* Lower hall begins on the second page. */
    {DD2_ILLUSION_AREA, 240, 0, 3},
    {FINAL_CONFRONTATION_AREA, 0, 0, 3},  /* Final Confrontation, first area */
    {FINAL_ARENA_AREA, 0, 0, 3},  /* Final arena, streamed from the same layout */
};

const Dd2WorldBand *dd2_world_view_band(int area, int camera_y)
{
    if (dd2_world_view_scrolls_vertically(area) && camera_y > 0 && camera_y <= 2 * NATIVE_H)
        camera_y = ((camera_y + NATIVE_H - 1) / NATIVE_H) * NATIVE_H;
    for (size_t i = 0; i < sizeof(bands) / sizeof(*bands); ++i)
        if (bands[i].area == area && bands[i].camera_y == camera_y) return &bands[i];
    return NULL;
}

#if NESRECOMP_NATIVE_PRG_GUARDS
typedef struct {
    const Dd2WorldBand *band;
    uint64_t epoch;
    bool valid;
    uint8_t graphics[5];
    uint8_t tiles[PAGE_ROWS][MAX_PAGES * PAGE_TILES];
    uint8_t attributes[MAX_PAGES][ATTRIBUTE_BYTES];
} WorldMap;

static unsigned read_word(const uint8_t *bytes)
{
    return bytes[0] | (unsigned)bytes[1] << 8;
}

static bool load_map(WorldMap *map, const Dd2WorldBand *band)
{
    enum {
        PRG_SIZE = 128 * 1024, BANK_SIZE = 0x4000,
        FIXED_BANK = 0x1c000, LAYOUT_TABLE = 0x1c933,
        SCREEN_TABLE = 0x1c9d8, SCREEN_ENTRY_BYTES = 10, MAP_COLUMNS = 4
    };
    const uint64_t epoch = hw_prg_guard_epoch;
    size_t size = 0;
    const uint8_t *prg = hw_prg_guard_image(&size);
    if (!prg || size != PRG_SIZE) return false;
    if (epoch == map->epoch && band == map->band) return map->valid;

    map->valid = false;
    map->epoch = epoch;
    map->band = band;
    /* Mirror the native lookup at $C8E2 and $C997. Each screen descriptor
     * names a PRG bank, a table of row pointers and its attribute bytes. */
    const unsigned layout_address = read_word(prg + LAYOUT_TABLE + band->area * 2);
    const int map_row = (band->camera_y + NATIVE_H - 1) / NATIVE_H;
    const int last_page = band->first_page + band->pages;
    if (layout_address < 0xc000 || last_page > MAX_PAGES ||
        layout_address + map_row * MAP_COLUMNS + last_page > 0x10000) return false;
    const uint8_t *layout = prg + FIXED_BANK + (layout_address - 0xc000) + map_row * MAP_COLUMNS;
    for (int page = band->first_page; page < last_page; ++page) {
        const size_t entry = SCREEN_TABLE + (size_t)layout[page] * SCREEN_ENTRY_BYTES;
        if (entry + SCREEN_ENTRY_BYTES > size) return false;
        const uint8_t *screen = prg + entry;
        const unsigned bank = screen[9];
        const unsigned rows = read_word(screen);
        const unsigned attrs = read_word(screen + 2);
        if (bank >= PRG_SIZE / BANK_SIZE - 1 ||
            rows < 0x8000 || rows + PAGE_ROWS * 2 > 0xc000 ||
            attrs < 0x8000 || attrs + ATTRIBUTE_BYTES > 0xc000) return false;

        /* The pad is streamed into the upper map while the game switches
         * CHR and palettes. Its tiles still use the active PPU graphics. */
        const bool heliport_pad = band->area == DD2_HELIPORT_AREA && band->camera_y == NATIVE_H &&
                                  page == 3 && layout[page] == 0x0d;
        if (page == band->first_page) memcpy(map->graphics, screen + 4, sizeof(map->graphics));
        else if (!heliport_pad && memcmp(map->graphics, screen + 4, sizeof(map->graphics))) return false;
        const uint8_t *data = prg + bank * BANK_SIZE;
        for (int row = 0; row < PAGE_ROWS; ++row) {
            const unsigned address = read_word(data + (rows - 0x8000) + row * 2);
            if (address < 0x8000 || address + PAGE_TILES > 0xc000) return false;
            memcpy(&map->tiles[row][page * PAGE_TILES], data + (address - 0x8000), PAGE_TILES);
        }
        memcpy(map->attributes[page], data + (attrs - 0x8000), ATTRIBUTE_BYTES);
    }
    map->valid = true;
    return true;
}

typedef struct {
    int first, end;
} MarginSpan;

static MarginSpan margin_span(const WorldMap *map, bool landing_palette)
{
    const Dd2WorldBand *band = map->band;
    MarginSpan span = {band->first_page * NATIVE_W, (band->first_page + band->pages) * NATIVE_W};
    /* The upper Turf rows reuse the street page in their first two slots.
     * The authored upper-floor city starts at the third page. */
    if (band->area == DD2_TURF_AREA && band->camera_y > 0) span.first = 2 * NATIVE_W;
    if (band->area == DD2_HELIPORT_AREA && band->camera_y == NATIVE_H) {
        if (landing_palette) span.first = 2 * NATIVE_W;
        else span.end = 3 * NATIVE_W;
    }
    return span;
}

static bool turf_balcony_door(const WorldMap *map, int first_x, int last_x, int local_y)
{
    if (map->band->area != DD2_TURF_AREA || map->band->camera_y != NATIVE_H) return false;
    /* The game replaces a 4x6 tile rectangle at each of these doors. */
    return (last_x > 640 && first_x < 672 && local_y >= 112 && local_y < 160) ||
           (last_x > 832 && first_x < 864 && local_y >= 96 && local_y < 144);
}

static bool mansion_hazard(const WorldMap *map, int first_x, int last_x, int local_y)
{
    if (map->band->area != DD2_MANSION_AREA) return false;
    /* The native room updates these timed platforms and flames in VRAM. */
    return (first_x < 48 && last_x > 16 && local_y >= 80 && local_y < 96) ||
           (first_x < 96 && last_x > 64 && local_y >= 64 && local_y < 80) ||
           (first_x < 128 && last_x > 64 && local_y >= 104 && local_y < 120) ||
           (first_x < 160 && last_x > 128 && local_y >= 112 && local_y < 128) ||
           (local_y < 8 && ((first_x < 624 && last_x > 608) ||
                            (first_x < 656 && last_x > 640))) ||
           (first_x < 576 && last_x > 544 && ((local_y >= 72 && local_y < 88) ||
                                             (local_y >= 120 && local_y < 136))) ||
           (first_x < 608 && last_x > 576 && local_y >= 96 && local_y < 112) ||
           (first_x < 592 && last_x > 576 && local_y >= 16 && local_y < 32) ||
           (local_y >= 32 && local_y < 48 && ((first_x < 672 && last_x > 656) ||
                                              (first_x < 720 && last_x > 704)));
}

typedef struct {
    unsigned low, high, palette;
} TileRow;

static TileRow terrain_row(const WorldMap *map, int tile_x, int local_y, uint16_t table)
{
    const int tile_y = local_y / 8;
    const int attribute_index = (local_y / 32) * ATTRIBUTE_COLUMNS + (tile_x % PAGE_TILES) / 4;
    const int attribute = map->attributes[tile_x / PAGE_TILES][attribute_index];
    const unsigned quadrant = (unsigned)((tile_x & 2) | ((tile_y & 2) << 1));
    const uint16_t address = (uint16_t)(table + map->tiles[tile_y][tile_x] * 16 + (local_y & 7));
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

static int page_y(const Dd2WorldView *view)
{
    const int ground_top = view->band->area == DD2_HELIPORT_AREA ? view->top : 0;
    return view->band->camera_y - view->camera_y + ground_top;
}

static int terrain_y(const Dd2WorldView *view, int native_y)
{
    int sample = floor_divide(native_y - view->shift_y, view->scale);
    if (sample < view->top) sample = view->top;
    if (sample >= view->bottom - 1) sample = view->bottom - 2;
    return page_y(view) + sample - view->top;
}

static void draw_wide_sprites(uint32_t *picture, int width, int height, int left, int right,
                              const Dd2WorldView *view, const WorldMap *first,
                              const WorldMap *below, bool landing_palette, uint16_t bg_table,
                              const uint32_t bg_colors[16], bool grayscale_sprites)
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
            const unsigned lo = dd2_character_bank_byte(sprite->fighter, address);
            const unsigned hi = dd2_character_bank_byte(sprite->fighter, (uint16_t)(address + 8));
            if (!(lo | hi)) continue;
            for (int px = 0; px < 8; ++px) {
                const unsigned bit = (sprite->attributes & 0x40) ? (unsigned)px : 7u - (unsigned)px;
                const unsigned color = ((lo >> bit) & 1u) | (((hi >> bit) & 1u) << 1);
                if (!color) continue;
                const unsigned index = (sprite->attributes & 3u) * 4u + color;
                const uint32_t argb = grayscale_sprites ?
                    cyc_render_color_value(cyc_render_palette(16 + (int)index) & 0x30u) :
                    dd2_character_palette_color(sprite->fighter, index);
                const int x_begin = x0 + px * scale;
                const int y_begin = y0 + py * scale;
                for (int dy = 0; dy < scale; ++dy) {
                    const int y = y_begin + dy;
                    if (y < 0 || y >= height) continue;
                    const int native_y = view->crop_top * scale + y;
                    if (native_y / scale < view->top || native_y / scale >= view->bottom) continue;
                    const int local_y = terrain_y(view, native_y);
                    const WorldMap *map = local_y < NATIVE_H ? first : below;
                    const MarginSpan span = margin_span(map, landing_palette);
                    uint32_t *row = picture + (size_t)y * (size_t)width;
                    for (int dx = 0; dx < scale; ++dx) {
                        const int x = x_begin + dx;
                        if (x < 0 || x >= width || (x >= left && x < right)) continue;
                        const int world = view->camera + floor_divide(x - origin_x - view->shift_x, scale);
                        if (world < span.first || world >= span.end) continue;
                        if (!(sprite->attributes & 0x20)) {
                            row[x] = argb;
                            continue;
                        }
                        const TileRow pattern = terrain_row(map, world / 8, local_y % NATIVE_H, bg_table);
                        row[x] = terrain_pixel(pattern, world) ? terrain_color(pattern, world, bg_colors) : argb;
                    }
                }
            }
        }
    }
}

static void draw_margin(uint32_t *row, int begin, int end, int offset, int scale,
                        int camera, const WorldMap *map, int local_y, bool landing_palette,
                        uint16_t table, const uint32_t colors[16])
{
    int tile = -1;
    TileRow pattern = {0};
    const MarginSpan span = margin_span(map, landing_palette);
    for (int x = begin; x < end;) {
        const int native = floor_divide(x + offset, scale);
        const int world = camera + native;
        int next = (native + 1) * scale - offset;
        if (next > end) next = end;
        if (world >= span.first && world < span.end) {
            if (tile != world / 8) {
                tile = world / 8;
                pattern = terrain_row(map, tile, local_y, table);
            }
            const uint32_t color = terrain_color(pattern, world, colors);
            for (; x < next; ++x) row[x] = color;
        } else {
            for (; x < next; ++x) row[x] = 0xff000000u;
        }
    }
}
#endif

int dd2_world_view_left(int centered_world_left, int world_width, int width)
{
    const int last = world_width > width ? world_width - width : 0;
    if (centered_world_left < 0) return 0;
    return centered_world_left > last ? last : centered_world_left;
}

bool dd2_world_view_expand(uint32_t *picture, int width, int height, int center_width,
                          const Dd2WorldView *view, const uint32_t *background,
                          const uint32_t *native)
{
#if !NESRECOMP_NATIVE_PRG_GUARDS
    (void)picture;
    (void)width;
    (void)height;
    (void)center_width;
    (void)view;
    (void)background;
    (void)native;
    return false;
#else
    if (!picture || !background || !view || !view->band || view->scale <= 0 ||
        center_width >= width || view->top < 0 || view->bottom > NATIVE_H) return false;
    const bool heliport = view->band->area == DD2_HELIPORT_AREA;
    const bool forest = view->band->area == DD2_FOREST_AREA;
    const bool illusion = view->band->area == DD2_ILLUSION_AREA;
    if (view->bottom - view->top < (heliport ? 96 : 160)) return false;
    const bool landing_palette = heliport && cyc_render_palette(5) == 0x0c && cyc_render_palette(9) == 0x01;

    static WorldMap first, below;
    const int first_y = page_y(view);
    const int playfield_rows = view->bottom - view->top;
    const int end_y = first_y + playfield_rows;
    if (first_y < 0 || first_y >= NATIVE_H || !load_map(&first, view->band)) return false;

    int first_x = view->band->first_page * NATIVE_W;
    int last_x = first_x + view->band->pages * NATIVE_W;
    if (end_y > NATIVE_H) {
        /* The native picture must fit on both floors. Each margin is then
         * drawn only where that floor has compatible pages. */
        if (view->band->camera_y < NATIVE_H || end_y > 2 * NATIVE_H) return false;
        const Dd2WorldBand *lower = dd2_world_view_band(view->band->area,
                                                      view->band->camera_y - NATIVE_H);
        if (!lower || !load_map(&below, lower) ||
            memcmp(first.graphics, below.graphics, sizeof(first.graphics))) return false;
        const int lower_first = lower->first_page * NATIVE_W;
        const int lower_last = lower_first + lower->pages * NATIVE_W;
        if (lower_first > first_x) first_x = lower_first;
        if (lower_last < last_x) last_x = lower_last;
    }

    if (view->camera < first_x || view->camera > last_x - NATIVE_W) return false;

    /* Compare the decoded map against the exact captured native layer before
     * trusting this frame's CHR mapping, palette and inferred camera origin. */
    const uint16_t table = cyc_render_line_bg_table(view->top);
    const uint8_t effect = cyc_render_line_mask(NATIVE_H - 1) & 0xe1u;
    const bool grayscale = (effect & 1u) != 0;
    if (grayscale && view->band->area != FINAL_ARENA_AREA) return false;
    uint32_t colors[16];
    /* Keep the arena wide during the boss hit flash. The PPU reduces
     * each palette entry to its luminance band in grayscale mode. */
    for (int i = 0; i < 16; ++i)
        colors[i] = grayscale ? cyc_render_color_value(cyc_render_palette(i) & 0x30u) :
                                cyc_render_color(i);
    for (int y = view->top; y < view->bottom; ++y) {
        if ((cyc_render_line_mask(y) & 0xe9u) != (effect | 8u) ||
            cyc_render_line_bg_table(y) != table) return false;
    }
    /* The first tile rows can still contain older PPU data as the camera
     * climbs. Check the settled interior of the frame. */
    const bool streamed_top = (heliport || forest || view->band->area == DD2_TURF_AREA) && view->camera_y > 0;
    const int sample_top = streamed_top ? 16 : 5;
    bool terrain_visible = false;
    for (int y = view->top + sample_top; y < view->bottom - 4; y += 11) {
        const int world_y = first_y + y - view->top;
        const WorldMap *map = world_y < NATIVE_H ? &first : &below;
        const int row_y = world_y % NATIVE_H;
        const bool first_lower_tile = map == &below && end_y <= NATIVE_H + 8;
        /* The animated elevator door is wholly inside the native picture. */
        const bool door_row = view->band->area == DD2_UNDERSEA_AREA && view->camera == NATIVE_W &&
                              map->band->camera_y != NATIVE_H && row_y >= 88 && row_y < 144;
        for (int x = 16; x < NATIVE_W - 16; x += 17) {
            const int world = view->camera + x;
            if ((door_row && x >= 192 && x < 224) || turf_balcony_door(map, world, world + 1, row_y) ||
                mansion_hazard(map, world, world + 1, row_y)) continue;
            /* The final arena cycles its torches in the native playfield. */
            if (view->band->area == FINAL_ARENA_AREA && row_y < 88 &&
                map->tiles[row_y / 8][world / 8] == 0x3c) continue;
            const TileRow pattern = terrain_row(map, world / 8, row_y, table);
            const uint32_t captured = background[y * NATIVE_W + x];
            terrain_visible |= captured != colors[0];
            if (terrain_color(pattern, world, colors) == captured) continue;

            /* At the first visible tile of the lower floor, native attributes
             * can arrive one frame after the tile patterns. Validate the
             * exact pattern index against the other subpalettes at that join. */
            if (first_lower_tile) {
                const unsigned value = terrain_pixel(pattern, world);
                if (value && (captured == colors[value] || captured == colors[4 + value] ||
                              captured == colors[8 + value] || captured == colors[12 + value])) continue;
            }
            return false;
        }
    }

    /* The finale can draw actors against a blank background. With all
     * terrain colors collapsed to the backdrop, this is a cutscene. */
    if (!terrain_visible && (view->band->area == FINAL_CONFRONTATION_AREA ||
                             view->band->area == FINAL_ARENA_AREA)) return false;

    const int scale = view->scale;
    const int margins = width - center_width;
    const int centered = margins / 2;
    const int stock_world_x = (view->camera + view->crop_left) * scale - view->shift_x;
    /* Keep a single horizontal origin when the visible floors differ
     * in width. Individual rows still mask unmapped margins. */
    const int anchor_width = heliport || forest ? MAX_PAGES * NATIVE_W : last_x;
    const int desired_left = stock_world_x - centered;
    int world_left = dd2_world_view_left(desired_left, anchor_width * scale, width);
    if (illusion && end_y > NATIVE_H) {
        /* Ease the view between its two valid positions as the lower hall
         * enters the picture. The upper rows still stop at their map edge. */
        const int lower_width = (below.band->first_page + below.band->pages) * NATIVE_W;
        const int lower_left = dd2_world_view_left(desired_left, lower_width * scale, width);
        world_left += (lower_left - world_left) * (end_y - NATIVE_H) / playfield_rows;
    }
    if (view->band->area == DD2_UNDERSEA_AREA && view->band->camera_y == 0) {
        /* Keep the shaft's right edge at arrival. Open the new margin in
         * step with the native camera when it moves into the bottom floor. */
        const int departure = view->camera > NATIVE_W ? view->camera - NATIVE_W : 0;
        const int limit = (2 * (NATIVE_W + departure)) * scale - width;
        if (world_left > limit) world_left = limit > 0 ? limit : 0;
    }

    /* Keep the whole cropped native plane visible even if interpolation
     * briefly puts its edge beyond the map. */
    int left = stock_world_x - world_left;
    if (left < 0) left = 0;
    if (left > margins) left = margins;
    const int right = left + center_width;
    const int origin = left - view->crop_left * scale;
    const int offset = -origin - view->shift_x;
    const int native_pitch = NATIVE_W * scale;
    /* A streamed nametable column can overlap the joint during a reversal.
     * Use the verified map for one tile inside each side of the native plane. */
    const int seam = view->repair_seams && !landing_palette ? 8 * scale : 0;
    /* The NES can mask its first eight background pixels. Once an actual
     * margin is visible to their left, those pixels are inside the picture. */
    const int clipped_left = !landing_palette && left > 0 ? origin + 8 * scale + view->shift_x : left;
    const int left_repair = clipped_left > left + seam ? clipped_left : left + seam;
    const int right_seam = forest && right < width ? 8 * scale : seam;
    const int right_repair = right - right_seam;
    const int left_world = view->camera + floor_divide(left + offset, scale);
    const int left_world_end = view->camera + floor_divide(left_repair + offset - 1, scale) + 1;
    const int right_world = view->camera + floor_divide(right_repair + offset, scale);
    const int right_world_end = view->camera + floor_divide(right + offset - 1, scale) + 1;
    int previous_world_y = -1;
    int previous_left_end = 0, previous_right_begin = width;
    for (int y = 0; y < height; ++y) {
        const int native_y = view->crop_top * scale + y;
        if (native_y / scale < view->top || native_y / scale >= view->bottom) continue;
        const int local_y = terrain_y(view, native_y);
        const WorldMap *map = local_y < NATIVE_H ? &first : &below;
        const int row_y = local_y % NATIVE_H;
        const MarginSpan span = margin_span(map, landing_palette);
        /* A repair must not paint over the native edge with a filler page
         * or a closed door while the PPU is showing the animation. */
        const bool left_clipped = !(cyc_render_line_mask(native_y / scale) & 0x02u);
        const int left_end = left_world >= span.first && (seam || left_clipped) &&
                             !turf_balcony_door(map, left_world, left_world_end, row_y) &&
                             !mansion_hazard(map, left_world, left_world_end, row_y)
                             ? left_repair : left;
        const int right_begin = right_world >= span.first && right_world_end <= span.end &&
                                !turf_balcony_door(map, right_world, right_world_end, row_y) &&
                                !mansion_hazard(map, right_world, right_world_end, row_y)
                                ? right_repair : right;
        uint32_t *row = picture + (size_t)y * (size_t)width;
        /* Only move verified playfield rows. HUD and fallback stay centered. */
        if (left != centered)
            memmove(row + left, row + centered, (size_t)center_width * sizeof(*row));
        if (local_y == previous_world_y && left_end == previous_left_end && right_begin == previous_right_begin) {
            const uint32_t *previous = row - width;
            memcpy(row, previous, (size_t)left_end * sizeof(*row));
            memcpy(row + right_begin, previous + right_begin, (size_t)(width - right_begin) * sizeof(*row));
        } else {
            draw_margin(row, 0, left_end, offset, scale, view->camera, map, row_y, landing_palette, table, colors);
            draw_margin(row, right_begin, width, offset, scale, view->camera, map, row_y, landing_palette, table, colors);
        }
        previous_world_y = local_y;
        previous_left_end = left_end;
        previous_right_begin = right_begin;
    }
    draw_wide_sprites(picture, width, height, left, right, view, &first, &below,
                      landing_palette, table, colors, grayscale && view->sprite_native_palette);
    /* Restore the native sprite pixels over the repaired seams, including
     * any pixels in the horizontal overscan discarded by the stock view. */
    const int begin = origin < 0 ? 0 : origin;
    const int end = origin + native_pitch > width ? width : origin + native_pitch;
    for (int y = 0; y < height; ++y) {
        const int native_y = view->crop_top * scale + y;
        if (native_y / scale < view->top || native_y / scale >= view->bottom) continue;
        uint32_t *row = picture + (size_t)y * (size_t)width;
        const size_t source_row = (size_t)y * (size_t)native_pitch;
        const uint8_t *coverage = view->sprite_coverage + source_row;
        const uint32_t *source = native + source_row;
        for (int x = begin; x < left_repair && x < end; ++x)
            if (coverage[x - origin] == DD2_SPRITE_VISIBLE) row[x] = source[x - origin];
        for (int x = right_repair > begin ? right_repair : begin; x < end; ++x)
            if (coverage[x - origin] == DD2_SPRITE_VISIBLE) row[x] = source[x - origin];
    }
    return true;
#endif
}
