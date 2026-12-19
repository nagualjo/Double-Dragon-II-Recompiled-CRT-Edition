// Presentation adapter for the pinned recomp-ui runtime. Its stock choice
// rows cycle immediately, even on Enter. Here only the DD2 mission row
// expands, and committing still goes through the host's regular mod setter.
#include "recomp_runtime_ui_internal.h"
#include "imgui.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace {
struct Dropdown {
    int cursor;
    bool open, request_open, scroll;
};
Dropdown list{};

bool mission_row(const RecompRuntimeUiItem *item)
{
    // Runtime keys are assigned by catalog order (cyc.mod.N).
    return item && item->type == RECOMP_RUNTIME_UI_CHOICE && item->key &&
           std::strncmp(item->key, "cyc.mod.", 8) == 0 && item->label &&
           std::strcmp(item->label, "Starting mission") == 0 &&
           item->choices && item->choice_count && !item->choice_values;
}

void commit(RecompRuntimeUi *ui, const RecompRuntimeUiItem *item, int index)
{
    const auto &cb = ui->config.callbacks;
    if (cb.set_value && recomp_runtime_ui_item_enabled(ui, item) &&
        cb.set_value(cb.context, item, index + item->minimum))
        recomp_runtime_ui_set_status(ui, "Saved for the next new game");
    list = {};
}

void draw_missions(RecompRuntimeUi *ui, const RecompRuntimeUiItem *item, size_t row)
{
    int value = 0;
    const bool enabled = recomp_runtime_ui_item_enabled(ui, item) &&
                         recomp_runtime_ui_current_value(ui, item, &value);
    const int current = std::clamp(value - item->minimum, 0, int(item->choice_count) - 1);
    const bool focused = ui->in_section && ui->row_index == row;
    const float em = ImGui::GetFontSize();
    const float width = ImGui::GetContentRegionAvail().x;
    ImGui::PushID(item->key);
    ImGui::BeginDisabled(!enabled);
    ImGui::Indent(em);
    ImGui::TextUnformatted(item->label);
    const float field = std::max(em * 4, width - em * 2);
    const float height = em * 2.1f;
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.05f, 0.5f));
    if (focused) ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_HeaderActive));
    char compact[24];
    std::snprintf(compact, sizeof compact, "Mission %d", current + 1);
    const char *label = item->choices[current];
    if (ImGui::CalcTextSize(label).x + 2.5f * em > field) label = compact;
    const bool clicked = ImGui::Button(label, ImVec2(field, height));
    if (focused) ImGui::PopStyleColor();
    ImGui::PopStyleVar();
    if (enabled && (clicked || ImGui::IsItemHovered())) {
        ui->in_section = 1;
        ui->row_index = row;
    }
    if (focused && !ImGui::IsItemVisible()) ImGui::SetScrollHereY();
    const float x = pos.x + field - em, y = pos.y + height * 0.5f;
    ImGui::GetWindowDrawList()->AddTriangleFilled(
        {x - em * .35f, y - em * .18f}, {x + em * .35f, y - em * .18f},
        {x, y + em * .22f}, ImGui::GetColorU32(ImGuiCol_Text));
    ImGui::Unindent(em);
    ImGui::EndDisabled();

    if (enabled && (clicked || list.request_open)) {
        list = {current, true, false, true};
        ImGui::OpenPopup("missions");
    }
    if (!ImGui::IsPopupOpen("missions")) {
        list = {};
        ImGui::PopID();
        return;
    }
    const auto &style = ImGui::GetStyle();
    const float bottom = pos.y + height + style.ItemSpacing.y * 0.5f;
    const float below = ImGui::GetIO().DisplaySize.y - bottom - em;
    const float above = pos.y - em;
    const float row_height = em * 1.25f;
    const float gap = em * 0.3f;
    const float wanted = item->choice_count * (row_height + gap) + em;
    const bool up = wanted > below && above > below;
    const float popup_h = std::min(wanted, std::max(em * 4, up ? above : below));
    // A small window may need a wider list than the field itself.
    const float screen = ImGui::GetIO().DisplaySize.x;
    const float popup_w = std::min(screen - em, std::max(field, 13 * em));
    const float left = std::min(pos.x, screen - popup_w - em * 0.5f);
    ImGui::SetNextWindowPos({left, up ? pos.y - popup_h : bottom});
    ImGui::SetNextWindowSize({popup_w, popup_h});
    ImVec4 background = ImGui::GetStyleColorVec4(ImGuiCol_ChildBg);
    background.w = 1;
    ImGui::PushStyleColor(ImGuiCol_PopupBg, background);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {em * 0.75f, em * 0.5f});
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {style.ItemSpacing.x, gap});
    ImGui::PushStyleVar(ImGuiStyleVar_SelectableTextAlign, {0.0f, 0.5f});
    if (ImGui::BeginPopup("missions", ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoNavInputs)) {
        if (!list.open || !enabled) ImGui::CloseCurrentPopup();
        else {
            for (int i = 0; i < int(item->choice_count); ++i) {
                if (ImGui::Selectable(item->choices[i], i == list.cursor, 0, {0, row_height})) {
                    commit(ui, item, i);
                    break;
                }
                if (i == current) {
                    const ImVec2 end = ImGui::GetItemRectMax();
                    ImGui::GetWindowDrawList()->AddCircleFilled(
                        {end.x - em, end.y - (row_height + gap) * 0.5f}, em * 0.18f,
                        ImGui::GetColorU32(ImGuiCol_Text));
                }
                if (list.scroll && i == list.cursor) ImGui::SetScrollHereY();
            }
            list.scroll = false;
        }
        ImGui::EndPopup();
    } else list = {};
    ImGui::PopStyleVar(3);
    ImGui::PopStyleColor();
    ImGui::PopID();
}
} // namespace

// Called only by draw_items in the ImGui renderer. An empty, non-folder
// entry tells it the row has already been drawn. The model stays intact.
extern "C" const RecompRuntimeUiItem *dd2_draw_entry(
    const RecompRuntimeUi *ui, size_t row, char *folder, size_t capacity)
{
    const auto *item = recomp_runtime_ui_page_entry(ui, row, folder, capacity);
    if (!mission_row(item)) return item;
    draw_missions(const_cast<RecompRuntimeUi *>(ui), item, row);
    return nullptr;
}

// Keyboard and controller events arrive via the host, before ImGui draws.
extern "C" int dd2_menu_input(RecompRuntimeUi *ui, RecompRuntimeUiInput input, int pressed, int repeat)
{
    const auto *item = ui && ui->open && ui->in_section
        ? recomp_runtime_ui_page_entry(ui, ui->row_index, nullptr, 0) : nullptr;
    if (pressed && mission_row(item) && recomp_runtime_ui_item_enabled(ui, item)) {
        if (list.open) {
            const int count = int(item->choice_count);
            if (input == RECOMP_RUNTIME_UI_INPUT_UP || input == RECOMP_RUNTIME_UI_INPUT_LEFT) {
                list.cursor = (list.cursor + count - 1) % count;
                list.scroll = true;
            } else if (input == RECOMP_RUNTIME_UI_INPUT_DOWN || input == RECOMP_RUNTIME_UI_INPUT_RIGHT) {
                list.cursor = (list.cursor + 1) % count;
                list.scroll = true;
            } else if (!repeat && input == RECOMP_RUNTIME_UI_INPUT_ACCEPT) {
                commit(ui, item, list.cursor);
            } else if (!repeat) list = {};
            return 1;
        }
        if (input == RECOMP_RUNTIME_UI_INPUT_ACCEPT) {
            if (!repeat) list.request_open = true;
            return 1;
        }
    }
    return recomp_runtime_ui_handle_input(ui, input, pressed, repeat);
}

extern "C" void dd2_menu_close(RecompRuntimeUi *ui)
{
    if (list.open || list.request_open) list = {};
    else recomp_runtime_ui_close(ui);
}
