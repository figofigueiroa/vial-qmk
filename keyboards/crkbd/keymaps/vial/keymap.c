// Generated from figo.vil; SENTENCE_CASE_TOGGLE and QK_LEAD added on layer 3.
#include QMK_KEYBOARD_H
#include "sentence_case.h"
#include "dynamic_keymap.h"
#include "os_detection.h"

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_split_3x6_3(
        KC_PSCR, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_LBRC,
        KC_ESC, LGUI_T(KC_A), LALT_T(KC_S), LSFT_T(KC_D), LCTL_T(KC_F), KC_G, KC_H, LCTL_T(KC_J), LSFT_T(KC_K), LALT_T(KC_L), LGUI_T(KC_SCLN), KC_QUOT,
        KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_ENT,
        CW_TOGG, LT(1, KC_SPC), LT(2, KC_TAB), LT(3, KC_TAB), LT(1, KC_BSPC), KC_DEL
    ),
    [1] = LAYOUT_split_3x6_3(
        _______, KC_GRV, S(KC_COMM), KC_MINS, S(KC_DOT), S(KC_NUBS), KC_6, S(KC_RBRC), S(KC_NUHS), S(KC_4), KC_0, _______,
        _______, S(KC_1), S(KC_8), KC_INT1, KC_EQL, S(KC_5), S(KC_3), S(KC_9), S(KC_0), KC_SLSH, S(KC_GRV), _______,
        _______, KC_NUBS, S(KC_EQL), KC_RBRC, KC_NUHS, S(KC_7), S(KC_2), S(KC_SLSH), KC_COMM, KC_DOT, KC_INT1, _______,
        QK_MACRO_2, QK_MACRO_1, QK_MACRO_0, QK_MACRO_3, _______, _______
    ),
    [2] = LAYOUT_split_3x6_3(
        _______, _______, MS_WHLU, MS_UP, MS_WHLD, S(KC_5), _______, _______, _______, _______, _______, _______,
        _______, MS_WHLU, MS_LEFT, MS_DOWN, MS_RGHT, MS_WHLR, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, MS_BTN1, MS_BTN2, MS_BTN3
    ),
    [3] = LAYOUT_split_3x6_3(
        _______, _______, KC_9, KC_8, KC_7, SENTENCE_CASE_TOGGLE, _______, KC_F9, KC_F10, KC_F11, KC_F12, _______,
        _______, _______, KC_6, KC_5, KC_4, QK_LEAD, _______, KC_F5, KC_F6, KC_F7, KC_F8, _______,
        _______, _______, KC_3, KC_2, KC_1, _______, _______, KC_F1, KC_F2, KC_F3, KC_F4, _______,
        _______, _______, KC_0, _______, _______, _______
    ),
    [4] = LAYOUT_split_3x6_3(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______
    ),
    [5] = LAYOUT_split_3x6_3(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______
    ),
    [6] = LAYOUT_split_3x6_3(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______
    ),
};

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
        case 0: oled_write_P(PSTR("BASE "), false); break;
        case 1: oled_write_P(PSTR("SYM  "), false); break;
        case 2: oled_write_P(PSTR("NAV  "), false); break;
        case 3: oled_write_P(PSTR("NUM  "), false); break;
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
    oled_write_P(PSTR("LEADR"), leader_sequence_active());
}

static void render_logo(void) {
    static const char PROGMEM crkbd_logo[] = {
        0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f, 0x90, 0x91, 0x92, 0x93, 0x94,
        0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9, 0xaa, 0xab, 0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3, 0xb4,
        0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf, 0xd0, 0xd1, 0xd2, 0xd3, 0xd4,
        0};
    oled_write_P(crkbd_logo, false);
}

bool oled_task_user(void) {
    if (is_keyboard_master()) {
        render_status();
    } else {
        render_logo();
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

// M0/M1 are the macros stored by Vial, so their text is not in the firmware.
void leader_end_user(void) {
    if (leader_sequence_one_key(KC_M)) {
        tap_code(KC_AUDIO_MUTE);
    } else if (leader_sequence_one_key(KC_C)) {
        dynamic_keymap_macro_send(0);
    } else if (leader_sequence_one_key(KC_E)) {
        dynamic_keymap_macro_send(1);
    } else if (leader_sequence_one_key(KC_K)) {
        if (detected_host_os() == OS_WINDOWS) {
            tap_code16(LGUI(LALT(KC_K))); // Windows 11 mic mute (Teams)
        } else {
            tap_code(KC_F20); // Linux reads F20 as XF86AudioMicMute
        }
    } else if (leader_sequence_one_key(KC_S)) { // GlazeWM: next workspace
        tap_code16(LALT(KC_S));
    } else if (leader_sequence_one_key(KC_A)) { // previous workspace
        tap_code16(LALT(KC_A));
    } else if (leader_sequence_one_key(KC_D)) { // recent workspace
        tap_code16(LALT(KC_D));
    } else if (leader_sequence_one_key(KC_N)) { // workspace shortcuts
        tap_code16(LALT(KC_1));
    } else if (leader_sequence_one_key(KC_B)) {
        tap_code16(LALT(KC_2));
    } else if (leader_sequence_one_key(KC_I)) {
        tap_code16(LALT(KC_3));
    } else if (leader_sequence_one_key(KC_T)) {
        tap_code16(LALT(KC_4));
    } else {
        for (uint16_t key = KC_1; key <= KC_9; key++) {
            if (leader_sequence_one_key(key)) {
                tap_code16(LALT(key));
            }
        }
    }
}
