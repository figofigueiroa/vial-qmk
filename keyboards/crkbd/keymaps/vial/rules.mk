# Plain QMK: no VIA/Vial, so keymap.c is the only source of the layout.
VIA_ENABLE          = no
VIAL_ENABLE         = no
LTO_ENABLE          = yes

RGBLIGHT_ENABLE     = yes
RGB_MATRIX_ENABLE   = no # Can't have RGBLIGHT and RGB_MATRIX at the same time.
MOUSEKEY_ENABLE     = yes
EXTRAKEY_ENABLE     = yes
OLED_ENABLE         = yes

CAPS_WORD_ENABLE    = yes
COMBO_ENABLE        = yes
REPEAT_KEY_ENABLE   = yes
LAYER_LOCK_ENABLE   = yes
OS_DETECTION_ENABLE = yes

# Pro Micro RP2040 (SparkFun pinout)
CONVERT_TO          = sparkfun_pm2040
