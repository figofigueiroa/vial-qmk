// Migrated from corne-zellij.vil (Vial was dropped).
#include QMK_KEYBOARD_H
#include "sentence_case.h"
#include "super_leader.h"
#include "select_word.h"
#include "os_detection.h"
#include "macros_private.h"

enum { _BASE, _SYM, _NAV, _NUM, _ZELLIJ, _WM, _WM_MOVE };

enum {
    MAC_0 = SAFE_RANGE, MAC_1, MAC_2, MAC_3, MAC_4,
    // Window manager keys: same order as wm_keys[].
    WM_WS1, WM_WS2, WM_WS3, WM_WS4, WM_WS5, WM_WS6, WM_WS7, WM_WS8, WM_WS9,
    WM_MV1, WM_MV2, WM_MV3, WM_MV4, WM_MV5,
    WM_FL, WM_FD, WM_FU, WM_FR,
    WM_ML, WM_MD, WM_MU, WM_MR,
    WM_RWN, WM_RHN, WM_RHP, WM_RWP,
    WM_PREV, WM_NEXT, WM_LAST,
    WM_FULL, WM_FLT, WM_SPLT, WM_CLOS, WM_TERM, WM_MIC,
    MOT_PREV, MOT_NEXT, // Neovim "[x" / "]x" jumps, set by motion_track()
    FOLD_O, FOLD_C, FOLD_OO, FOLD_CC, FOLD_R, FOLD_M, // zo zc zO zC zR zM, same order as fold_keys[]
};

#define REP_NUM LT(_NUM, KC_NO) // tap: Repeat (modules/figo/repeat_thumb)
#define ESC_WM LT(_WM, KC_ESC)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT_split_3x6_3(
        SENTENCE_CASE_TOGGLE, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_LBRC,
        ESC_WM, LGUI_T(KC_A), LALT_T(KC_S), LSFT_T(KC_D), LCTL_T(KC_F), KC_G, KC_H, LCTL_T(KC_J), LSFT_T(KC_K), LALT_T(KC_L), LGUI_T(KC_SCLN), KC_QUOT,
        LEADER, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_ENT,
        OSL(_ZELLIJ), LT(_SYM, KC_SPC), LT(_NAV, KC_TAB), REP_NUM, LT(_SYM, KC_BSPC), QK_ALT_REPEAT_KEY
    ),
    [_SYM] = LAYOUT_split_3x6_3(
        _______, KC_GRV, S(KC_COMM), KC_MINS, S(KC_DOT), S(KC_NUBS), KC_6, S(KC_RBRC), S(KC_NUHS), S(KC_4), S(KC_MINS), _______,
        _______, S(KC_1), S(KC_8), KC_INT1, KC_EQL, S(KC_5), S(KC_3), S(KC_9), S(KC_0), KC_SLSH, S(KC_GRV), _______,
        _______, KC_NUBS, S(KC_EQL), KC_RBRC, KC_NUHS, S(KC_7), S(KC_2), S(KC_SLSH), KC_COMM, KC_DOT, S(KC_INT1), _______,
        MAC_2, MAC_1, MAC_0, MAC_3, MAC_4, _______
    ),
    [_NAV] = LAYOUT_split_3x6_3(
        _______, _______, MS_WHLU, MS_UP, MS_WHLD, SELLINE, _______, KC_DEL, _______, _______, QK_LAYER_LOCK, _______,
        _______, MS_WHLL, MS_LEFT, MS_DOWN, MS_RGHT, MS_WHLR, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, _______, _______,
        _______, S(A(KC_TAB)), A(KC_TAB), S(C(KC_TAB)), C(KC_TAB), SELWORD, KC_HOME, KC_PGDN, KC_PGUP, KC_END, _______, _______,
        _______, _______, _______, MS_BTN1, MS_BTN2, MS_BTN3
    ),
    [_NUM] = LAYOUT_split_3x6_3(
        _______, _______, KC_9, KC_8, KC_7, _______, _______, KC_F9, KC_F10, KC_F11, KC_F12, _______,
        _______, _______, KC_6, KC_5, KC_4, _______, _______, KC_F5, KC_F6, KC_F7, KC_F8, _______,
        _______, _______, KC_3, KC_2, KC_1, _______, _______, KC_F1, KC_F2, KC_F3, KC_F4, _______,
        _______, _______, KC_0, _______, _______, _______
    ),
    // MEH keys match the "shared" block of ~/.config/zellij/config.kdl
    [_ZELLIJ] = LAYOUT_split_3x6_3(
        _______, MEH(KC_1), MEH(KC_2), MEH(KC_3), MEH(KC_4), MEH(KC_5), MEH(KC_R), MEH(KC_U), MEH(KC_I), MEH(KC_O), MEH(KC_Q), _______,
        _______, KC_NO, MEH(KC_S), MEH(KC_D), MEH(KC_F), MEH(KC_G), MEH(KC_H), MEH(KC_J), MEH(KC_K), MEH(KC_L), KC_NO, _______,
        _______, MEH(KC_Z), MEH(KC_X), MEH(KC_C), MEH(KC_V), KC_NO, MEH(KC_N), MEH(KC_M), MEH(KC_W), MEH(KC_E), KC_NO, _______,
        _______, _______, _______, _______, _______, _______
    ),
    // Right hand only: chordal hold turns a left-hand key after Esc into a plain Esc.
    [_WM] = LAYOUT_split_3x6_3(
        _______, _______, _______, _______, _______, _______, WM_WS1, WM_WS2, WM_WS3, WM_WS4, WM_WS5, _______,
        _______, _______, _______, _______, _______, _______, WM_FL, WM_FD, WM_FU, WM_FR, WM_FULL, WM_FLT,
        _______, _______, _______, _______, _______, _______, WM_PREV, WM_NEXT, WM_LAST, WM_SPLT, WM_CLOS, WM_TERM,
        _______, _______, _______, _______, MO(_WM_MOVE), _______
    ),
    [_WM_MOVE] = LAYOUT_split_3x6_3(
        _______, _______, _______, _______, _______, _______, WM_MV1, WM_MV2, WM_MV3, WM_MV4, WM_MV5, _______,
        _______, _______, _______, _______, _______, _______, WM_ML, WM_MD, WM_MU, WM_MR, _______, _______,
        _______, _______, _______, _______, _______, _______, WM_RWN, WM_RHN, WM_RHP, WM_RWP, _______, _______,
        _______, _______, _______, _______, _______, _______
    ),
};

const uint16_t PROGMEM combo_alt_rep[]   = {KC_COMM, KC_DOT, COMBO_END};
const uint16_t PROGMEM combo_caps_word[] = {KC_C, KC_COMM, COMBO_END};
combo_t key_combos[] = {
    COMBO(combo_alt_rep, QK_ALT_REPEAT_KEY),
    COMBO(combo_caps_word, QK_CAPS_WORD_TOGGLE),
};

// {Windows (GlazeWM defaults), Linux (Omarchy)}
static const uint16_t PROGMEM wm_keys[][2] = {
#define WS(n) {LALT(KC_##n), LGUI(KC_##n)}
    WS(1), WS(2), WS(3), WS(4), WS(5), WS(6), WS(7), WS(8), WS(9),
#define MV(n) {LSA(KC_##n), LSG(KC_##n)}
    MV(1), MV(2), MV(3), MV(4), MV(5),
    // focus
    {LALT(KC_H), LGUI(KC_LEFT)}, {LALT(KC_J), LGUI(KC_DOWN)}, {LALT(KC_K), LGUI(KC_UP)}, {LALT(KC_L), LGUI(KC_RGHT)},
    // move window
    {LSA(KC_H), LSG(KC_LEFT)}, {LSA(KC_J), LSG(KC_DOWN)}, {LSA(KC_K), LSG(KC_UP)}, {LSA(KC_L), LSG(KC_RGHT)},
    // resize: narrower, shorter, taller, wider
    {LALT(KC_U), LGUI(KC_MINS)}, {LALT(KC_I), LSG(KC_MINS)}, {LALT(KC_O), LSG(KC_EQL)}, {LALT(KC_P), LGUI(KC_EQL)},
    // previous, next, recent workspace
    {LALT(KC_A), LSG(KC_TAB)}, {LALT(KC_S), LGUI(KC_TAB)}, {LALT(KC_D), LGUI(LCTL(KC_TAB))},
    // fullscreen, floating, split direction, close, terminal
    {LALT(KC_F), LGUI(KC_F)}, {LSA(KC_SPC), LGUI(KC_T)}, {LALT(KC_V), LGUI(KC_J)}, {LSA(KC_Q), LGUI(KC_W)}, {LALT(KC_ENT), LGUI(KC_ENT)},
    // microphone mute: Win+Alt+K in Teams; Linux reads F20 as XF86AudioMicMute
    {LGUI(LALT(KC_K)), KC_F20},
};
_Static_assert(ARRAY_SIZE(wm_keys) == WM_MIC - WM_WS1 + 1, "wm_keys out of sync with the enum");

// motion:begin
static uint16_t motion_letter; // letter of the last jump, with Shift if any
static const uint16_t fold_keys[] = {KC_O, KC_C, S(KC_O), S(KC_C), S(KC_R), S(KC_M)};

// Repeat only knows one key. When a jump letter follows "[" or "]" (ABNT2:
// KC_RBRC / KC_NUHS), remember the whole pair instead of the letter.
static void motion_track(uint16_t keycode, uint8_t mods) {
    static uint16_t prev = KC_NO;
    if (IS_QK_MOD_TAP(keycode)) {
        keycode = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
    } else if (IS_QK_LAYER_TAP(keycode)) {
        keycode = QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
    }
    const uint16_t bracket = prev;
    prev = mods ? KC_NO : keycode; // only an unmodified bracket starts a jump
    if (mods & ~MOD_MASK_SHIFT) return;
    if (bracket == KC_Z) {
        const uint16_t letter = mods ? S(keycode) : keycode;
        for (uint8_t i = 0; i < sizeof(fold_keys) / sizeof(fold_keys[0]); ++i) {
            if (letter == fold_keys[i]) {
                set_last_keycode(FOLD_O + i);
                set_last_mods(0);
            }
        }
        return;
    }
    if (bracket != KC_RBRC && bracket != KC_NUHS) return;
    switch (keycode) {
        case KC_D: case KC_E: case KC_W: case KC_Q: case KC_H: case KC_B:
        case KC_Y: case KC_F: case KC_C: case KC_A: case KC_P: case KC_X:
            motion_letter = mods ? S(keycode) : keycode;
            set_last_keycode(bracket == KC_NUHS ? MOT_NEXT : MOT_PREV);
            set_last_mods(0);
    }
}
// motion:end

void post_process_record_user(uint16_t keycode, keyrecord_t* record) {
    // True only for a key Repeat just remembered: not for layers, mods or repeats.
    if (record->event.pressed && get_repeat_key_count() == 0 && keycode == get_last_keycode()) {
        motion_track(keycode, get_last_mods());
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t* record) {
    // With NAV locked, the first Esc only unlocks it.
    if (keycode == ESC_WM && record->tap.count && record->event.pressed && is_layer_locked(_NAV)) {
        layer_lock_off(_NAV);
        return false;
    }
    if (keycode >= WM_WS1 && keycode <= WM_MIC) {
        // An undetected OS counts as Linux.
        const uint16_t kc = pgm_read_word(&wm_keys[keycode - WM_WS1][detected_host_os() == OS_WINDOWS ? 0 : 1]);
        if (record->event.pressed) {
            register_code16(kc);
        } else {
            unregister_code16(kc);
        }
        return false;
    }
    if (keycode >= FOLD_O && keycode <= FOLD_M) {
        if (record->event.pressed) {
            // Repeat (count > 0) sends just the letter, so typing is unaffected;
            // Alt Repeat arrives with the opposite fold and sends "z" too.
            if (get_repeat_key_count() <= 0) tap_code(KC_Z);
            tap_code16(fold_keys[keycode - FOLD_O]);
        }
        return false;
    }
    if (record->event.pressed) {
        switch (keycode) {
            case MOT_PREV:
            case MOT_NEXT:
                tap_code16(keycode == MOT_NEXT ? KC_NUHS : KC_RBRC);
                tap_code16(motion_letter);
                return false;
            case MAC_0: SEND_STRING(MACRO_0_TEXT); return false;
            case MAC_1: SEND_STRING(MACRO_1_TEXT); return false;
            case MAC_2: SEND_STRING(MACRO_2_TEXT); return false;
            case MAC_3: SEND_STRING(MACRO_3_TEXT); return false;
            case MAC_4: SEND_STRING(MACRO_4_TEXT); return false;
        }
    }
    return true;
}

bool remember_last_key_user(uint16_t keycode, keyrecord_t* record, uint8_t* remembered_mods) {
    return keycode != REP_NUM;
}

typedef struct {
    uint16_t key, alt;
    bool     both_ways;
} alt_pair_t;

uint16_t get_alt_repeat_key_keycode_user(uint16_t keycode, uint8_t mods) {
    static const alt_pair_t pairs[] = {
        // from the .vil
        {MEH(KC_H), MEH(KC_L), true},
        {MEH(KC_J), MEH(KC_K), true},
        {MEH(KC_U), MEH(KC_I), true},
        {KC_N, S(KC_N), true},
        {KC_U, C(KC_R), false},
        {KC_SLSH, KC_COMM, true},
        {KC_RBRC, KC_NUHS, true},
        {S(KC_RBRC), S(KC_NUHS), true},
        {S(KC_9), S(KC_0), true},
        // switching and undo
        {A(KC_TAB), S(A(KC_TAB)), true},
        {C(KC_TAB), S(C(KC_TAB)), true},
        {G(KC_TAB), S(G(KC_TAB)), true},
        {KC_TAB, S(KC_TAB), true},
        {C(KC_Z), S(C(KC_Z)), true},
        // browser and apps
        {C(KC_T), C(KC_W), false},       // close the new tab
        {C(KC_W), S(C(KC_T)), false},    // reopen it
        {C(KC_EQL), C(KC_MINS), true},   // zoom
        {C(KC_G), S(C(KC_G)), true},     // find next / previous
        {C(KC_C), C(KC_V), false},
        {C(KC_X), C(KC_V), false},
        {S(C(KC_C)), S(C(KC_V)), false}, // terminal copy / paste
        // Neovim
        {S(KC_DOT), S(KC_COMM), true},   // > <
        {S(KC_8), S(KC_3), true},        // * #
        // Zellij: move pane
        {MEH(KC_N), MEH(KC_E), true},
        {MEH(KC_M), MEH(KC_W), true},
        // Neovim: windows, move line, "[x" / "]x" jumps
        {C(KC_H), C(KC_L), true},
        {C(KC_J), C(KC_K), true},
        {A(KC_J), A(KC_K), true},
        {MOT_PREV, MOT_NEXT, true},
        {FOLD_O, FOLD_C, true},
        {FOLD_OO, FOLD_CC, true},
        {FOLD_R, FOLD_M, true},
        // window manager
        {WM_PREV, WM_NEXT, true},
        {WM_FL, WM_FR, true},
        {WM_FD, WM_FU, true},
        {WM_ML, WM_MR, true},
        {WM_MD, WM_MU, true},
        {WM_RWN, WM_RWP, true},
        {WM_RHN, WM_RHP, true},
    };

    // Fold tap-holds and held mods into one keycode, e.g. Shift + KC_N == S(KC_N).
    if (IS_QK_MOD_TAP(keycode)) {
        keycode = QK_MOD_TAP_GET_TAP_KEYCODE(keycode);
    } else if (IS_QK_LAYER_TAP(keycode)) {
        keycode = QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
    }
    if (IS_QK_BASIC(keycode) || IS_QK_MODS(keycode)) {
        uint8_t mods5 = (mods | (mods >> 4)) & 0x0F;
        if (mods & 0xF0) mods5 |= 0x10;
        keycode |= (uint16_t)mods5 << 8;
    }

    for (uint8_t i = 0; i < ARRAY_SIZE(pairs); ++i) {
        if (keycode == pairs[i].key) return pairs[i].alt;
        if (pairs[i].both_ways && keycode == pairs[i].alt) return pairs[i].key;
    }
    return KC_TRNS; // QMK's built-in pairs
}

// Sentence Case assumes US punctuation by default; this is the ABNT2 version.
char sentence_case_press_user(uint16_t keycode, keyrecord_t* record, uint8_t mods) {
    // S(KC_x) keys carry their Shift in the keycode, not yet in `mods`.
    if (IS_QK_MODS(keycode)) {
        const uint8_t m = QK_MODS_GET_MODS(keycode);
        mods |= (m & 0x10) ? (m & 0x0F) << 4 : m; // 5-bit mods to 8-bit
        keycode = QK_MODS_GET_BASIC_KEYCODE(keycode);
    }
    if ((mods & ~(MOD_MASK_SHIFT | MOD_BIT(KC_RALT))) == 0) {
        const bool shifted = mods & MOD_MASK_SHIFT;
        switch (keycode) {
            case KC_A ... KC_Z:
            case KC_SCLN: // ç
                return 'a';
            case KC_DOT: // . >
                return shifted ? '#' : '.';
            case KC_1:    // 1 !
            case KC_INT1: // / ?
                return shifted ? '.' : '#';
            case KC_SPC:
                return ' ';
            case KC_GRV:  // ' "
            case KC_QUOT: // ~ ^
            case KC_LBRC: // ´ `
                return '\'';
            case KC_2 ... KC_0:
            case KC_MINS:
            case KC_EQL:
            case KC_RBRC:
            case KC_NUHS:
            case KC_NUBS:
            case KC_COMM:
            case KC_SLSH: // ; :
                return '#';
        }
    }
    sentence_case_clear();
    return '\0';
}

#ifdef OLED_ENABLE
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    // left: vertical, 5 columns x 16 lines; right: horizontal for the logo
    return is_keyboard_master() ? OLED_ROTATION_270 : OLED_ROTATION_180;
}

// A label is highlighted (inverted) while its state is active. Every line is exactly 5 columns.

static void render_status(void) {
    const uint8_t layer = get_highest_layer(layer_state | default_layer_state);
    switch (layer) {
        case _BASE: oled_write_P(PSTR("BASE "), false); break;
        case _SYM: oled_write_P(PSTR("SYM  "), false); break;
        case _NAV: oled_write_P(PSTR("NAV  "), is_layer_locked(_NAV)); break;
        case _NUM: oled_write_P(PSTR("NUM  "), false); break;
        case _ZELLIJ: oled_write_P(PSTR("ZELL "), false); break;
        case _WM: oled_write_P(PSTR("WM   "), false); break;
        case _WM_MOVE: oled_write_P(PSTR("WMOVE"), false); break;
        default:
            oled_write_P(PSTR("L"), false);
            oled_write_char('0' + layer, false);
            oled_write_P(PSTR("   "), false);
    }

    oled_write_P(PSTR("     SENT "), false);
    oled_write_P(is_sentence_case_on() ? PSTR("on   ") : PSTR("off  "), false);
    oled_write_P(PSTR("     "), false);
    oled_write_P(PSTR("CWORD"), is_caps_word_on());
    oled_write_P(PSTR("CAPS "), host_keyboard_led_state().caps_lock);
    oled_write_P(PSTR("     "), false);

    const uint8_t mods = get_mods() | get_oneshot_mods();
    oled_write_P(PSTR("GUI  "), mods & MOD_MASK_GUI);
    oled_write_P(PSTR("ALT  "), mods & MOD_MASK_ALT);
    oled_write_P(PSTR("SHIFT"), mods & MOD_MASK_SHIFT);
    oled_write_P(PSTR("CTRL "), mods & MOD_MASK_CTRL);
    oled_write_P(PSTR("     "), false);
    oled_write_P(PSTR("LEADR"), super_leader_sequence_active());
}

static void render_logo(void) {
    static const char PROGMEM crkbd_logo[] = {
        0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94,
        0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3, 0xb4,
        0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf, 0xd0, 0xd1, 0xd2, 0xd3, 0xd4,
        0};
    oled_set_cursor(0, 0);
    oled_write_P(crkbd_logo, false);
}

// Right half: big enough for the full name of the app layers, logo otherwise.
static void render_right(void) {
    static uint8_t last = 0xFF;
    const uint8_t layer = get_highest_layer(layer_state);
    if (layer != last) {
        oled_clear();
        last = layer;
    }
    switch (layer) {
        case _ZELLIJ: oled_set_cursor(7, 1); oled_write_P(PSTR("ZELLIJ"), false); break;
        case _WM: oled_set_cursor(9, 1); oled_write_P(PSTR("WM"), false); break;
        case _WM_MOVE: oled_set_cursor(7, 1); oled_write_P(PSTR("WM MOVE"), false); break;
        default: render_logo();
    }
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        render_status();
    } else {
        render_right();
    }
    return false;
}
#endif // OLED_ENABLE

// Thumbs are '*' (neutral): a thumb layer-tap can be held with keys of either hand.
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT_split_3x6_3(
    'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',
    '*', '*', '*', '*', '*', '*'
);
