#include QMK_KEYBOARD_H

// Tap of LT(3, KC_NO) is Repeat. It must be a module listed before cyclotab:
// in process_record_user() cyclotab would already have swallowed the tap.
bool process_record_repeat_thumb(uint16_t keycode, keyrecord_t *record) {
    if (keycode == LT(3, KC_NO) && record->tap.count) {
        repeat_key_invoke(&record->event);
        return false;
    }
    return true;
}
