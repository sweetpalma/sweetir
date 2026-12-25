#include "ir_storage.h"
#include "screen_nav.h"
#include "ui_helpers.h"

#define NAV_BTN_Y_OFFSET 4

typedef struct {
    const char* label;
    int8_t up;
    int8_t down;
    int8_t left;
    int8_t right;
} NavButtonMeta;

static const NavButtonMeta nav_buttons[NavBtnCount] = {
    [NavBtnUp] = {"Up", NavBtnUp, NavBtnOk, NavBtnLeft, NavBtnRight},
    [NavBtnLeft] = {"Left", NavBtnUp, NavBtnMenu, NavBtnLeft, NavBtnOk},
    [NavBtnOk] = {"Ok", NavBtnUp, NavBtnDown, NavBtnLeft, NavBtnRight},
    [NavBtnRight] = {"Right", NavBtnUp, NavBtnSource, NavBtnOk, NavBtnRight},
    [NavBtnDown] = {"Down", NavBtnOk, NavBtnBack, NavBtnMenu, NavBtnSource},
    [NavBtnMenu] = {"Menu", NavBtnLeft, NavBtnMenu, NavBtnMenu, NavBtnBack},
    [NavBtnBack] = {"Back", NavBtnDown, NavBtnBack, NavBtnMenu, NavBtnSource},
    [NavBtnSource] = {"Input", NavBtnRight, NavBtnSource, NavBtnBack, NavBtnSource},
};

void screen_nav_draw(Canvas* canvas, const SweetIrState* state) {
    canvas_set_color(canvas, ColorBlack);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str_aligned(canvas, 32, 13, AlignCenter, AlignBottom, ir_storage_get_name());

    const int32_t oy = NAV_BTN_Y_OFFSET;

    bool sel = (state->nav_selected == NavBtnUp);
    bool prs = sel && state->ok_pressed;
    ui_draw_rbutton_bg(canvas, 23, 20 + oy, 18, 18, sel, prs);
    ui_draw_arrow_icon(canvas, 32, 29 + oy + (prs ? 1 : 0), '^');

    sel = (state->nav_selected == NavBtnLeft);
    prs = sel && state->ok_pressed;
    ui_draw_rbutton_bg(canvas, 2, 41 + oy, 18, 18, sel, prs);
    ui_draw_arrow_icon(canvas, 11, 50 + oy + (prs ? 1 : 0), '<');

    sel = (state->nav_selected == NavBtnOk);
    prs = sel && state->ok_pressed;
    ui_draw_rbutton_bg(canvas, 23, 41 + oy, 18, 18, sel, prs);
    ui_draw_tiny_str_centered(canvas, 32, 48 + oy + (prs ? 1 : 0), "OK");

    sel = (state->nav_selected == NavBtnRight);
    prs = sel && state->ok_pressed;
    ui_draw_rbutton_bg(canvas, 44, 41 + oy, 18, 18, sel, prs);
    ui_draw_arrow_icon(canvas, 53, 50 + oy + (prs ? 1 : 0), '>');

    sel = (state->nav_selected == NavBtnDown);
    prs = sel && state->ok_pressed;
    ui_draw_rbutton_bg(canvas, 23, 62 + oy, 18, 18, sel, prs);
    ui_draw_arrow_icon(canvas, 32, 71 + oy + (prs ? 1 : 0), 'v');

    sel = (state->nav_selected == NavBtnMenu);
    prs = sel && state->ok_pressed;
    ui_draw_rbutton_bg(canvas, 2, 86 + oy, 18, 18, sel, prs);
    ui_draw_hamburger_icon(canvas, 11, 95 + oy + (prs ? 1 : 0));

    sel = (state->nav_selected == NavBtnBack);
    prs = sel && state->ok_pressed;
    ui_draw_rbutton_bg(canvas, 23, 86 + oy, 18, 18, sel, prs);
    ui_draw_return_icon(canvas, 32, 95 + oy + (prs ? 1 : 0));

    sel = (state->nav_selected == NavBtnSource);
    prs = sel && state->ok_pressed;
    ui_draw_rbutton_bg(canvas, 44, 86 + oy, 18, 18, sel, prs);
    ui_draw_source_icon(canvas, 53, 95 + oy + (prs ? 1 : 0));

    canvas_set_color(canvas, ColorBlack);
    ui_draw_return_icon(canvas, 12, 121);
    ui_draw_tiny_str_left(canvas, 19, 119, "TO REMOTE");
}

void screen_nav_input(SweetIrState* state, InputKey key, InputType type) {
    const NavButtonMeta* meta = &nav_buttons[state->nav_selected];

    if(type == InputTypeLong) {
        if(key == InputKeyOk) {
            state->pending_ir_button = meta->label;
            state->pending_ir_force_learn = true;
        }
        return;
    }

    switch(key) {
    case InputKeyUp:
        state->nav_selected = (NavButton)meta->up;
        break;
    case InputKeyDown:
        state->nav_selected = (NavButton)meta->down;
        break;
    case InputKeyLeft:
        state->nav_selected = (NavButton)meta->left;
        break;
    case InputKeyRight:
        state->nav_selected = (NavButton)meta->right;
        break;
    case InputKeyOk:
        if(type != InputTypeShort) break;
        state->pending_ir_button = meta->label;
        state->pending_ir_force_learn = false;
        break;
    case InputKeyBack:
        state->screen = ScreenMain;
        state->ok_pressed = false;
        break;
    default:
        break;
    }
}
