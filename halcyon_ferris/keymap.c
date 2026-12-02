#include QMK_KEYBOARD_H
#include "keycodes.h"


enum custom_keys {
    // SEND STRINGS
    SS_SLOW_START = QK_KB_0, // might conflict with MOD TAP!!!
        SS_WQ,
    SS_FAST_START,
        // Matching table `send_string_fast_actions`
        SS_MAILW,
        SS_MAILP,
        SS_LNAME,
        SS_FNAME,
        SS_GITTT,
        SS_GTPF,
        SS_TX,
        SS_NC,
        SS_CK,
        SS_HARO,

        SS_THE,
        SS_AND,

        // NOT in the base table `send_string_fast_actions`
        SS_GITCM,
        SS_GITCMSCI,

        SS_A_GRAVE,
        SS_A_CIRCUMFLEX,
        SS_E_GRAVE,
        SS_E_AIGU,
        SS_E_CIRCUMFLEX,
        SS_I_CIRCUMFLEX,
        SS_O_CIRCUMFLEX,
        SS_U_CIRCUMFLEX,
        SS_U_GRAVE,
        SS_C_CEDI,
    SS_END,

    KC_MEGA_CLICK,
};

// Mega Click
static bool mega_click_active = false;
static uint16_t mega_click_timer = 0;
#define MEGA_CLICK_INTERVAL 50

// Tap Dance
void tap_dance_tap_hold_layer_finished(tap_dance_state_t *state, void *user_data) {
    tap_dance_tap_hold_layer_t *tap_hold = (tap_dance_tap_hold_layer_t *)user_data;

    if (state->pressed && !layer_state_is(tap_hold->hold)) {
        layer_on(tap_hold->hold);
        tap_hold->held_layer = tap_hold->hold;
    }
}

void tap_dance_tap_hold_layer_reset(tap_dance_state_t *state, void *user_data) {
    tap_dance_tap_hold_layer_t *tap_hold = (tap_dance_tap_hold_layer_t *)user_data;

    if (tap_hold->held) {
        unregister_code16(tap_hold->held);
        tap_hold->held = 0;
    } else if (tap_hold->held_layer) {
        layer_clear();
        tap_hold->held_layer = 0;
    }
}

void tap_dance_tap_hold_finished(tap_dance_state_t *state, void *user_data) {
    tap_dance_tap_hold_layer_t *tap_hold = (tap_dance_tap_hold_layer_t *)user_data;

    if (state->pressed) {
        if (state->count == 1
#ifndef PERMISSIVE_HOLD
            && !state->interrupted
#endif
        ) {
            register_code16(tap_hold->hold);
            tap_hold->held = tap_hold->hold;
        } else {
            register_code16(tap_hold->tap);
            tap_hold->held = tap_hold->tap;
        }
    }
}

void tap_dance_tap_hold_reset(tap_dance_state_t *state, void *user_data) {
    tap_dance_tap_hold_layer_t *tap_hold = (tap_dance_tap_hold_layer_t *)user_data;

    if (tap_hold->held) {
        unregister_code16(tap_hold->held);
        tap_hold->held = 0;
    }
}

#define ACTION_TAP_DANCE_TAP_HOLD(tap, hold) \
    { .fn = {NULL, tap_dance_tap_hold_finished, tap_dance_tap_hold_reset}, .user_data = (void *)&((tap_dance_tap_hold_layer_t){tap, hold, 0}), }

tap_dance_action_t tap_dance_actions[] = {
    [TD_BROWSER] = ACTION_TAP_DANCE_TAP_HOLD(LGUI(KC_1), LGUI(KC_6)),
    [TD_GITFIGMA] = ACTION_TAP_DANCE_TAP_HOLD(LGUI(KC_5), LGUI(KC_7)),
};

// Send Strings
char send_string_actions[][10] = {
    "\e:wq\n",
};

char send_string_fast_actions[][20] = {
    "xavv1m@gmail.com",
    "xavier@malparty.fr",
    "Malparty",
    "Xavier",
    "gttt ",
    "git push --force\n",
    "Thanks :pray: ",
    "Nice catch! ",
    ":white_check_mark: ",
    ":harold: ",
    "the",
    "and",
};

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    if (host_keyboard_led_state().caps_lock) {
        for (uint8_t i = led_min; i < led_max; i++) {
            if (i%2 == 0) {
                rgb_matrix_set_color(i, RGB_RED);
            } else {
                rgb_matrix_set_color(i, RGB_BLUE);
            }
        }
    }
    return false;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // TAP DANCE
    tap_dance_action_t *action;

    switch (keycode) {
        // list all tap dance keycodes with tap-hold configurations
        case TD(TD_TAB_MOUSE):
        case TD(TD_SPC_NAV):
        case TD(TD_BSP_NUM):
        case TD(TD_ENT_SYM):
        case TD(TD_QUOTE_SENDS):
        case TD(TD_BROWSER):
        case TD(TD_GITFIGMA):
            action = &tap_dance_actions[TD_INDEX(keycode)];
            tap_dance_state_t *td_state = tap_dance_get_state(TD_INDEX(keycode));
            if (!record->event.pressed && td_state->count && !td_state->finished) {
                tap_dance_tap_hold_layer_t *tap_hold = (tap_dance_tap_hold_layer_t *)action->user_data;
                tap_code16(tap_hold->tap);
            }
            return true;
    }

    // SEND STRINGS
    if (keycode == SS_GITCM) {
        if (record->event.pressed) {
            SEND_STRING("git cm ''" SS_TAP(X_LEFT));
        }
            return false;
    }
    if (keycode == SS_GITCMSCI) {
        if (record->event.pressed) {
            SEND_STRING("git cm '[skip ci] '" SS_TAP(X_LEFT));
        }
            return false;
    }
    else if (keycode == SS_E_GRAVE) {
        if (record->event.pressed) {
            SEND_STRING(SS_TAP(X_CAPS) "`e");
        }
        return false;
    }
    else if (keycode == SS_A_GRAVE) {
        if (record->event.pressed) {
            SEND_STRING(SS_TAP(X_CAPS) "`a");
        }
        return false;
    }
    else if (keycode == SS_U_GRAVE) {
        if (record->event.pressed) {
            SEND_STRING(SS_TAP(X_CAPS) "`u");
        }
        return false;
    }
    else if (keycode == SS_E_AIGU) {
        if (record->event.pressed) {
            SEND_STRING(SS_TAP(X_CAPS) "'e");
        }
        return false;
    }
    else if (keycode == SS_A_CIRCUMFLEX) {
        if (record->event.pressed) {
            SEND_STRING(SS_TAP(X_CAPS) "^a");
        }
        return false;
    }
    else if (keycode == SS_E_CIRCUMFLEX) {
        if (record->event.pressed) {
            SEND_STRING(SS_TAP(X_CAPS) "^e");
        }
        return false;
    }
    else if (keycode == SS_I_CIRCUMFLEX) {
        if (record->event.pressed) {
            SEND_STRING(SS_TAP(X_CAPS) "^i");
        }
        return false;
    }
    else if (keycode == SS_U_CIRCUMFLEX) {
        if (record->event.pressed) {
            SEND_STRING(SS_TAP(X_CAPS) "^u");
        }
        return false;
    }
    else if (keycode == SS_O_CIRCUMFLEX) {
        if (record->event.pressed) {
            SEND_STRING(SS_TAP(X_CAPS) "^o");
        }
        return false;
    }
    else if (keycode == SS_C_CEDI) {
        if (record->event.pressed) {
            SEND_STRING(SS_TAP(X_CAPS) ",c");
        }
        return false;
    }
    else if (keycode > SS_SLOW_START && keycode < SS_FAST_START) {
        if (record->event.pressed) {
            int action_index = keycode - SS_SLOW_START - 1;
            SEND_STRING_DELAY(send_string_actions[action_index], 25);
        }
        return false;
    }
    else if (keycode > SS_FAST_START && keycode < SS_END) {
        if (record->event.pressed) {
            int action_index = keycode - SS_FAST_START - 1;
            SEND_STRING(send_string_fast_actions[action_index]);
        }
        return false;
    }

    // MEGA CLICK
    if (keycode == KC_MEGA_CLICK) {
        if (record->event.pressed) {
            mega_click_active = true;
            mega_click_timer = timer_read();
            tap_code(MS_BTN1);
        } else {
            mega_click_active = false;
        }
        return false;
    }

    return true;
}

void matrix_scan_user(void) {
    if (mega_click_active && timer_elapsed(mega_click_timer) >= MEGA_CLICK_INTERVAL) {
        mega_click_timer = timer_read();
        tap_code(MS_BTN1);
    }
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [_BASE] = LAYOUT(
    //|------------------+------------------+------------------+------------------+-----------------|   |------------------+------------------+------------------+------------------+------------------|
                     KC_ESC,    KC_W        ,       KC_F       ,       KC_P       ,      KC_B       ,           KC_J       ,      KC_L        ,       KC_U       ,       KC_Y       ,LT(_SENDSTR, KC_Q),
    //|------------------+------------------+------------------+------------------+-----------------|   |------------------+------------------+------------------+------------------+------------------|
       MT(MOD_LCTL, KC_A),MT(MOD_LALT, KC_R),MT(MOD_LGUI, KC_S),MT(MOD_LSFT, KC_T),      KC_G       ,           KC_M       ,MT(MOD_RSFT, KC_N),MT(MOD_RGUI, KC_E),MT(MOD_RALT, KC_I),MT(MOD_RCTL, KC_O),
    //|------------------+------------------+------------------+------------------+-----------------|   |------------------+------------------+------------------+------------------+------------------|
         LT(_MOUSE2, KC_Z),     KC_X        ,       KC_C       ,       KC_D       ,       KC_V      ,           KC_K       ,      KC_H        ,     KC_COMM      ,      KC_DOT      ,LT(_RGB, KC_SLSH) ,
    //|------------------+------------------+------------------+------------------+-----------------|   |------------------+------------------+------------------+------------------+------------------|
    //                                           |-------------------------+-------------------------| |-------------------------+-------------------------|
                                                       LT(_MOUSE, KC_TAB)  ,        LT(_NAV, KC_SPC) ,     LT(_NUM, KC_BSPC)     ,    LT(_SYM, KC_ENTER)
    //                                           |-------------------------+-------------------------| |-------------------------+-------------------------|
    ),

	[_MOUSE] = LAYOUT(
            TD(TD_GITFIGMA), TD(TD_BROWSER), LGUI(KC_2), LGUI(KC_3), LGUI(KC_4),        KC_NO,     KC_NO,      KC_NO,      KC_NO,      KC_NO,
            KC_LCTL,         KC_LOPT,        KC_LGUI,    KC_LSFT,    LCTL(LSFT(KC_E)),  KC_NO,     MS_LEFT,    MS_DOWN,    MS_UP,      MS_RGHT,
            KC_LEFT,         KC_UP,          KC_DOWN,    KC_RGHT,    LGUI(KC_S),  MS_BTN3,   MS_WHLL,    MS_WHLU,    MS_WHLD,    MS_WHLR,
                                                         KC_TRNS,    KC_NO,             MS_BTN2,   MS_BTN1
        ),
    [_MOUSE2] = LAYOUT(
        KC_DEL,  KC_NO,    KC_F2,    KC_F12,   KC_F11,         KC_NO,     KC_NO,    KC_NO,    KC_NO,    KC_NO,
        KC_LCTL, KC_LOPT,  KC_NO,    KC_NO,    KC_PSCR,        KC_NO,     KC_NO,    KC_NO,    KC_NO,    KC_NO,
        KC_TRNS, MS_BTN6,  MS_BTN2,  MS_BTN1,  KC_MEGA_CLICK,          KC_NO,     KC_NO,    KC_NO,    KC_NO,    KC_NO,
                                    KC_TRNS,    KC_NO,         LALT(KC_BSPC), MS_BTN1
    ),
	[_NAV] = LAYOUT(
        LCTL(KC_Z), LCTL(KC_X), LCTL(KC_C), LCTL(KC_V), LCTL(KC_Y),      KC_NO, KC_NO,   KC_NO,   KC_NO,   KC_NO,
        KC_LCTL, KC_LOPT, KC_LGUI,  KC_LSFT, LCTL(KC_A),                 KC_NO, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT,
        LCTL(LSFT(KC_T)), LCTL(KC_C), KC_BSPC, KC_ENT, QK_REP,           KC_NO, KC_HOME, KC_PGDN, KC_PGUP, KC_END,
                                        KC_NO, KC_TRNS,                 KC_TRNS, KC_TRNS
        ),
	[_GAME] = LAYOUT(
        KC_C,   KC_Q, KC_W, KC_E, KC_R,                TO(_BASE), TO(_BASE), TO(_BASE), TO(_BASE), TO(_BASE),
        KC_LSFT, KC_A, KC_S, KC_D, KC_F,               KC_NO, KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT,
        KC_1,   KC_2, KC_3, KC_4, KC_5,                KC_NO, KC_HOME, KC_PGDN, KC_PGUP, KC_END,
                                        KC_LCTL, KC_SPC,                KC_TRNS, KC_TRNS
        ),
	[_NUM] = LAYOUT(
            KC_LBRC, KC_7, KC_8, KC_9, KC_RBRC,                         KC_BRIU, SS_WQ,   KC_TRNS,           KC_TRNS,         KC_TRNS,
            KC_SCLN, KC_4, KC_5, KC_6, KC_EQL,                          KC_BRID, KC_TRNS, KC_TRNS,           KC_TRNS,         KC_TRNS,
            KC_GRV, KC_1, KC_2, KC_3, KC_BSLS,                          KC_MPRV, KC_MPLY, KC_KB_VOLUME_DOWN, KC_KB_VOLUME_UP, KC_MNXT,
                                KC_0, KC_DOT,                           KC_TRNS, KC_NO
        ),
	[_SYM] = LAYOUT(
            KC_LCBR, KC_AMPR, KC_ASTR, KC_MINS, KC_RCBR,                TO(_GAME), TO(_GAME),   TO(_GAME), TO(_GAME), DF(_BASE),
            KC_COLN, KC_DLR, KC_PERC, KC_CIRC, KC_PLUS,                 KC_NO, KC_LSFT, KC_LGUI,   KC_LALT,  KC_LCTL,
            KC_TILD, KC_EXLM, KC_AT, KC_HASH, KC_PIPE,                  KC_NO, KC_LEFT, KC_DOWN,   KC_UP,    KC_RGHT,
                                     KC_LPRN, KC_RPRN,                  KC_NO, KC_TRNS
        ),
	[_SENDSTR] = LAYOUT(
            SS_FNAME, SS_LNAME, SS_NC, SS_TX,   SS_GITCM,               KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
            SS_MAILP, KC_NO,    KC_NO, SS_CK,   SS_GITCMSCI,            KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
            SS_MAILW, KC_NO,    KC_NO, SS_HARO, KC_NO,                  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                                    SS_GTPF,    KC_NO,                  KC_TRNS, KC_TRNS
        ),
	[_RGB] = LAYOUT(
        RM_TOGG, RM_NEXT,  RM_HUEU, RM_SATU, RM_VALU,                   KC_NO, KC_NO, KC_NO, KC_NO, QK_BOOT,
        RM_SPDU, RM_PREV, RM_HUED, RM_SATD, RM_VALD,                   KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
        RM_SPDD, KC_NO,    KC_NO,   KC_NO,   KC_NO,                     KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
                                    KC_NO,   KC_NO,                     TO(_BASE), TO(_BASE)
    )
    // // DUPLICATE ME
	// [_TEMPLATE] = LAYOUT(
    //         KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    //         KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    //         KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    //                                    KC_TRNS, KC_TRNS,                   KC_TRNS, KC_TRNS
    //     ),
};

/* Chordal Hold handedness. Thumbs are '*' so layer-taps keep working with
 * keys on their own side (e.g. Tab-hold + W/F/P on the mouse layer). */
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT(
    'L', 'L', 'L', 'L', 'L',   'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L',   'R', 'R', 'R', 'R', 'R',
    'L', 'L', 'L', 'L', 'L',   'R', 'R', 'R', 'R', 'R',
                   '*', '*',   '*', '*'
);

/* Home-row mods and the Space/NAV thumb are exempt from Flow Tap: holding one
 * right after a letter (e.g. "rN", "kT", "e" + Space-hold for NAV) must still
 * give the mod/layer, not a tap (or a flood of auto-repeated spaces). Rolls
 * stay taps through Chordal Hold (same hand) and Permissive Hold (only a key
 * pressed AND released while the mod is down is modified). Flow Tap still
 * applies to the other dual-role keys (Q, Z, /). */
static bool is_home_row_mod(uint16_t keycode) {
    switch (keycode) {
        case MT(MOD_LCTL, KC_A):
        case MT(MOD_LALT, KC_R):
        case MT(MOD_LGUI, KC_S):
        case MT(MOD_LSFT, KC_T):
        case MT(MOD_RSFT, KC_N):
        case MT(MOD_RGUI, KC_E):
        case MT(MOD_RALT, KC_I):
        case MT(MOD_RCTL, KC_O):
            return true;
    }
    return false;
}

static bool is_flow_tap_exempt(uint16_t keycode) {
    return is_home_row_mod(keycode) || keycode == LT(_NAV, KC_SPC);
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    if (is_flow_tap_exempt(keycode) || !is_flow_tap_key(keycode) || !is_flow_tap_key(prev_keycode)) {
        return 0;
    }
    return FLOW_TAP_TERM;
}

/* Home-row mods become a hold sooner than other dual-role keys, so a quick
 * mod+key still works even when the mod is released before the key. */
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    if (is_home_row_mod(keycode)) {
        return HRM_TAPPING_TERM;
    }
    return TAPPING_TERM;
}

/* ---------------------------------------------------------------------------
 * Halcyon modules
 * ------------------------------------------------------------------------- */

_Static_assert(_LAYER_COUNT <= 10, "Halcyon button tables only cover 10 layers");

#if defined(ENCODER_MAP_ENABLE)
// Index 0 = left encoder module, index 1 = right half (display, no encoder).
// Layers not listed fall back to KC_TRNS → base layer behaviour.
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE]   = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_NO, KC_NO) },
    [_MOUSE]  = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU), ENCODER_CCW_CW(KC_NO, KC_NO) },
    [_MOUSE2] = { ENCODER_CCW_CW(MS_WHLD, MS_WHLU), ENCODER_CCW_CW(KC_NO, KC_NO) },
    [_NAV]    = { ENCODER_CCW_CW(KC_PGUP, KC_PGDN), ENCODER_CCW_CW(KC_NO, KC_NO) },
    [_NUM]    = { ENCODER_CCW_CW(KC_BRID, KC_BRIU), ENCODER_CCW_CW(KC_NO, KC_NO) },
    [_SYM]    = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_NO, KC_NO) },
    [_SENDSTR]= { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_NO, KC_NO) },
    [_RGB]    = { ENCODER_CCW_CW(RM_VALD, RM_VALU), ENCODER_CCW_CW(KC_NO, KC_NO) },
    [_GAME]   = { ENCODER_CCW_CW(KC_TRNS, KC_TRNS), ENCODER_CCW_CW(KC_NO, KC_NO) },
};
#endif

#if defined(HALCYON_ENABLE)
// Encoder push button (only the first column is wired on the encoder module).
// KC_TRNS falls through to the next active layer.
const uint16_t left_halcyon_buttons[10][5] = {
    [_BASE]   = { KC_MUTE, _______, _______, _______, _______ },
    [_MOUSE]  = { MS_BTN3, _______, _______, _______, _______ },
    [_MOUSE2] = { MS_BTN3, _______, _______, _______, _______ },
    [_NAV]    = { _______, _______, _______, _______, _______ },
    [_NUM]    = { KC_MPLY, _______, _______, _______, _______ },
    [_SYM]    = { _______, _______, _______, _______, _______ },
    [_SENDSTR]= { _______, _______, _______, _______, _______ },
    [_RGB]    = { RM_NEXT, _______, _______, _______, _______ },
    [_GAME]   = { _______, _______, _______, _______, _______ },
};

const uint16_t right_halcyon_buttons[10][5] = {
    [_BASE] = { KC_NO, _______, _______, _______, _______ },
};
#endif
