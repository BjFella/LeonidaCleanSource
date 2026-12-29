// ============================================================================
//  Phone Browser
//  The menu's pages inside the in-game phone browser.
//
//  In this file:
//    Browser Control                              6
//    Building Pages                               10
// ============================================================================

#include "functions.h"

// ============================================================================
//  Browser Control
// ============================================================================

// Records history and asks for a URL, or shows that a page is loading.
int64 open_browser_page(uint8 *pointer_1, int64 arg_1, int arg_2) {
    int64 browser_shared_block, value_1, value_2, current_browser_page_memory;
    int current_browser_page_input_kind;
    char value_3;
    uint8 *pointer_2;
    uint8 *text;

    browser_shared_block = get_browser_shared_block();
    if (is_browser_ready()) {
        current_browser_page_input_kind = browser_page_input_kind;
        if ((uint32)arg_1) {
            current_browser_page_input_kind = browser_page_input_kind + 1;
            if (!phone_browser_int_2f30dc)
                current_browser_page_input_kind = 0;
            if (current_browser_page_input_kind == 16) {
                value_1 = 0;
                current_browser_page_input_kind = 15;
                while (value_1 != 15360) {
                    *(uint8 *)(browser_page_memory + value_1 + 1089536) = *(uint8 *)(browser_page_memory + value_1 + 1090560);
                    ++value_1;
                }
            }
            browser_page_input_kind = current_browser_page_input_kind;
            phone_browser_int_2f30dc = current_browser_page_input_kind + 1;
        }
        pointer_2 = (uint8 *)(browser_page_memory + (uint32)(current_browser_page_input_kind << 10) + 1089536);
        if (pointer_2 != pointer_1) {
            value_2 = 0;
            while (value_2 != 1023) {
                value_3 = pointer_1[value_2];
                pointer_2[value_2++] = value_3;
                if (!value_3)
                    goto LABEL_18;
            }
            pointer_2[1023] = 0;
        }
    LABEL_18:
        copy_requested_url(pointer_2);
        if (*pointer_2 == 97 && pointer_2[1] == 98 && pointer_2[5] == 58) {
            return build_local_browser_page(pointer_2, 0);
        } else if (browser_shared_block) {
            current_browser_page_memory = browser_page_memory;
            *(uint32 *)browser_page_memory = 1364346199;
            AT(uint32, current_browser_page_memory, 4) = browser_option_flags | arg_2;
            copy_memory((void *)(current_browser_page_memory + 8), pointer_2, 0x400u);
            AT(uint32, browser_shared_block, 4) = 1;
            AT(uint64, browser_shared_block, 16) = current_browser_page_memory;
            AT(uint32, browser_shared_block, 24) = 0x100000;
            AT(uint32, browser_shared_block, 28) = 0;
            AT(uint32, browser_shared_block, 32) = 0;
            AT(uint32, browser_shared_block, 36) = 0;
            int_2f30d0 = (AT(uint32, browser_shared_block, 8) | 1) + 1;
            int_2f30d4 = menu_frame_counter;
            is_browser_page_loading = 1;
            int_2f30d8 = 0;
            AT(uint32, browser_shared_block, 8) = int_2f30d0;
            return write_log_line("phone: get %s", pointer_2);
        } else {
            return build_local_browser_page(pointer_2, 0xFFFFFF9C);
        }
    } else if (is_browser_page_loading) {
        text = translate_text("A page is still loading");
        return show_refusal_message(text);
    } else {
        return show_refusal_message(0);
    }
}

// Returns the browser block in shared memory if its magic matches.
int64 get_browser_shared_block(void) {
    int64 result;

    result = 0;
    if ((*(uint64 *)0x9200000800) && (*(uint64 *)0x9200000800) != -65344) {
        result = 0;
        if (*(uint32 *)((*(uint64 *)0x9200000800) + 65344LL) == 826431304)
            return (*(uint64 *)0x9200000800) + 65344LL;
    }
    return result;
}

// Checks the browser buffer exists and no request is pending.
int64 is_browser_ready(void) {
    int64 browser_shared_block;
    int64 result;

    browser_shared_block = get_browser_shared_block();
    result = 0;
    if (browser_page_memory && !is_browser_page_loading && browser_page_built_number == browser_page_request_number)
        return !browser_shared_block || AT(uint32, browser_shared_block, 8) == AT(uint32, browser_shared_block, 12);
    return result;
}

// Copies the address into the request buffer.
uint64 copy_requested_url(int64 arg_1) {
    uint64 result;
    char value_1;

    for (result = 0;; ++result) {
        value_1 = AT(uint8, arg_1, result);
        if (!value_1 || result > 0x3FE)
            break;
        *((uint8 *)&browser_page_memory + result + 44) = value_1;
    }
    *((uint8 *)&browser_page_memory + result + 44) = 0;
    return result;
}

// Finds the phone interface app and logs its state changes.
int64 get_cellphone_ui_state() {
    int64 value_1, value_2, value_3, value_6, value_9, value_10, value_12, value_14, value_15, value_16;
    uint32 value_4, value_5, value_7, value_13;
    uint64 value_8;
    int64 *pointer_1;
    int64 (*value_11)(int64 *);

    value_1 = (*(uint64 *)GAME_EB6F518);
    LOW32(value_2) = -1;
    if ((uint32)is_valid_pointer((*(uint64 *)GAME_EB6F518))) {
        value_3 = AT(uint64, value_1, 32);
        pointer_1 = 0;
        if ((uint32)is_valid_pointer(value_3)) {
            value_4 = AT(uint16, value_1, 40);
            value_5 = 0;
            while (value_4 <= 0x400 && value_5 < value_4) {
                value_6 = 16LL * ((value_5 + value_4) >> 1);
                value_7 = AT(uint32, value_6, value_3);
                if (value_7 == -1001778985) {
                    pointer_1 = *(int64 **)(value_6 + value_3 + 8);
                    break;
                }
                if (value_7 < 0xC44A10D7)
                    value_5 = ((value_5 + value_4) >> 1) + 1;
                else
                    value_4 = (value_5 + value_4) >> 1;
            }
            if ((uint32)is_valid_pointer(pointer_1))
                value_10 = *pointer_1;
            else
                value_10 = 0;
            if ((uint32)is_valid_pointer(value_10) &&
                (value_11 = *(int64(**)(int64 *))(value_10 + 56), (uint64)value_11 - 0x400000 <= GAME_8F6BFFF))
                value_9 = value_11(pointer_1);
            else
                value_9 = 0;
            value_8 = 0;
            if ((uint32)is_valid_pointer(value_9)) {
                value_12 = AT(uint64, value_9, 8);
                if ((uint32)is_valid_pointer(value_12)) {
                    value_13 = AT(uint32, value_12, 4) - 1;
                    if (value_13 <= 0x3E) {
                        value_14 = AT(uint64, value_12, 8);
                        if ((uint32)is_valid_pointer(value_14)) {
                            value_15 = *(uint64 *)(value_14 + 8LL * value_13);
                            if ((uint32)is_valid_pointer(value_15))
                                value_8 = AT(uint32, value_15, 8);
                        }
                    }
                }
                LOW32(value_2) = 0;
                if (AT(uint8, value_9, 34) == 2 && !AT(uint16, value_9, 32))
                    value_2 = (uint32)value_8 != -554930531;
                value_8 <<= 32;
            }
        } else {
            value_8 = 0;
            value_9 = 0;
        }
    } else {
        value_8 = 0;
        value_9 = 0;
        LOW32(pointer_1) = 0;
    }
    value_16 = (uint32)(value_2 + 2);
    if ((uint32)is_valid_pointer(value_9))
        value_16 |= (16 * (uint32)AT(uint8, value_9, 34)) | value_8 | (AT(uint16, value_9, 32) << 12);
    if (value_16 != phone_browser_long_2f46f8) {
        phone_browser_long_2f46f8 = value_16;
        write_log_line("phone: ui app cellphone %d (app %x base %x state %x)", value_2, (uint32)pointer_1, value_9, value_16);
    }
    return (uint32)value_2;
}

// Drives the phone browser tile and filters its input.
void update_phone_browser_input(int64 arg_1, int arg_2) {
    int value_1, current_phone_browser_state, value_2, value_3, current_browser_view_value, value_4, value_5, value_6, value_7, value_9,
        value_11, value_13, value_14, value_16;
    int event_to_loader, value_20, value_21;
    bool cellphone_ui_state;
    int64 value_8, current_phone_browser_shared_data;
    uint16 pointer_x;
    Vec128 current_browser_cursor_y, current_browser_cursor_y_2, vector_1;
    float amount_1, curve_mouse_motion_2, curve_mouse_motion_3, pointer_y, amount_2, amount_3;
    uint32 value_10;
    int16 value_12, value_15, value_18, value_19;
    uint32 value_17;
    const char *text;
    int32 buffer_1[11];

    if (!arg_2) {
        value_3 = phone_browser_int_3035b8;
        goto LABEL_40;
    }
    value_1 = *(uint32 *)arg_1;
    current_phone_browser_state = phone_browser_state;
    value_2 = phone_browser_int_3035b0;
    if (phone_browser_int_2f653c) {
        if (phone_browser_int_3035c0)
            cellphone_ui_state = 0;
        else
            cellphone_ui_state = (uint32)get_cellphone_ui_state() == 0;
    } else {
        cellphone_ui_state = 1;
    }
    if (browser_view_value <= 0)
        current_browser_view_value = 4;
    else
        current_browser_view_value = browser_view_value;
    value_4 = 0;
    if (!cellphone_ui_state && (uint32)(menu_frame_counter - phone_browser_int_3035d0) <= 0xA)
        value_4 = (current_phone_browser_state == 0) + current_phone_browser_state;
    phone_browser_int_3035b0 = value_1;
    phone_browser_int_3035b8 = 0;
    if (!is_menu_open) {
        value_7 = value_1 & ~value_2;
        if (value_4 == 1 && browser_scroll_max_value > 0 && browser_scroll_position >= 0) {
            if ((((uint8)value_7 >> 5) & (browser_scroll_position == browser_scroll_max_value - 1)) != 1 ||
                !(browser_scroll_max_value % current_browser_view_value)) {
                value_4 = 1;
                if ((value_7 & 0x40) == 0 || browser_scroll_position + current_browser_view_value != browser_scroll_max_value &&
                                                 (browser_scroll_max_value % current_browser_view_value != 0 ||
                                                  browser_scroll_position < browser_scroll_max_value - current_browser_view_value))
                    goto LABEL_15;
            }
            phone_browser_int_3035b8 = 96;
            play_ui_sound(2);
            goto LABEL_28;
        }
        if (value_4 != 2) {
            if (value_4 != 3)
                goto LABEL_15;
            phone_browser_int_3035b8 = 16624;
            if ((value_7 & 0x4000) != 0) {
                value_4 = 2;
                play_ui_sound(0);
                goto LABEL_15;
            }
            if ((value_7 & 0x90) != 0) {
                play_ui_sound(2);
            } else {
                if ((value_7 & 0x10BF0F) == 0) {
                LABEL_28:
                    value_20 = 3;
                LABEL_29:
                    value_4 = value_20;
                    goto LABEL_15;
                }
                phone_browser_int_3035b8 = 0;
            }
            value_20 = 1;
            goto LABEL_29;
        }
        phone_browser_int_3035b8 = -2146369545;
        buffer_1[0] = value_1 & ~value_2;
        if (int_2f3068 == 2) {
            if (is_ped_control_taken) {
                value_4 = 2;
                goto LABEL_15;
            }
            current_phone_browser_shared_data = phone_browser_shared_data;
            pointer_x = get_pointer_x_from_loader();
            pointer_y = (float)(uint16)get_pointer_y_from_loader();
            amount_2 = *(float *)&browser_cursor_x;
            curve_mouse_motion_3 = curve_mouse_motion(AT(uint8, arg_1, 4) - 128) + amount_2;
            current_browser_cursor_y = (Vec128)(uint32)browser_cursor_y;
            amount_3 = *(float *)&browser_cursor_y;
            current_browser_cursor_y.m128_f32[0] = curve_mouse_motion(AT(uint8, arg_1, 5) - 128);
            current_browser_cursor_y_2 = current_browser_cursor_y;
            current_browser_cursor_y_2.m128_f32[0] = current_browser_cursor_y.m128_f32[0] + amount_3;
            amount_1 = 0.0;
            if (curve_mouse_motion_3 >= 0.0)
                amount_1 = minf((float)pointer_x + -1.0, curve_mouse_motion_3);
            vector_1 = (Vec128)LOW32(pointer_y);
            vector_1.m128_i32[0] = minf(pointer_y + -1.0, current_browser_cursor_y_2.m128_f32[0]);
            value_10 = v_andnps(v_cmpltss(current_browser_cursor_y_2, (Vec128)0LL), vector_1).m128_u32[0];
            if (amount_1 != *(float *)&browser_cursor_x || *(float *)&value_10 != *(float *)&browser_cursor_y) {
                browser_cursor_x = LOW32(amount_1);
                browser_cursor_y = value_10;
                push_input_event_to_loader(1, 0, 0, 0, 0);
            }
            if (_bittest(buffer_1, 0xEu))
                push_input_event_to_loader(2, 0, 0, 0, 0);
            if (((uint16)value_2 & (uint16) ~(uint16)value_1 & 0x4000) != 0)
                push_input_event_to_loader(3, 0, 0, 0, 0);
            value_11 = (int)(float)(curve_mouse_motion(AT(uint8, arg_1, 7) - 128) * 2.5);
            curve_mouse_motion_2 = curve_mouse_motion(AT(uint8, arg_1, 6) - 128);
            value_12 = buffer_1[0];
            value_13 = (int)(float)(curve_mouse_motion_2 * 2.5);
            if ((buffer_1[0] & 0x50) != 0) {
                value_14 = -(int)(float)(pointer_y * 0.80000001);
                if ((buffer_1[0] & 0x40) != 0)
                    value_14 = (int)(float)(pointer_y * 0.80000001);
                value_11 += value_14;
            }
            if (value_11 | value_13) {
                push_input_event_to_loader(4, 0, value_13, value_11, 0);
                value_12 = buffer_1[0];
            }
            if ((value_12 & 0x2A0) != 0) {
                value_15 = 7;
                if ((value_12 & 0x20) == 0)
                    value_15 = 1;
                if ((value_12 & 0x80u) != 0)
                    value_15 = 5;
                push_input_event_to_loader(5, value_15, 0, 0, 0);
                value_12 = buffer_1[0];
            }
            if ((value_12 & 0x8C00) != 0) {
                LOW16(value_16) = 2;
                if ((value_12 & 0x400) == 0) {
                    LOW16(value_16) = 3;
                    if ((value_12 & 0x800) == 0)
                        value_16 = AT(uint32, current_phone_browser_shared_data, 4140) & 1 | 4;
                }
                push_input_event_to_loader(7, value_16, 0, 0, 0);
                play_ui_sound(2);
                value_12 = buffer_1[0];
            }
            if ((value_12 & 0x1000) != 0) {
                int_2f3088 = (AT(uint32, current_phone_browser_shared_data, 4140) >> 3) & 1;
                int_2f3820 = 4;
                play_ui_sound(3);
                value_12 = buffer_1[0];
            }
            if (browser_pending_input_event) {
                event_to_loader = push_input_event_to_loader((uint8)browser_pending_input_event, browser_pending_input_event == 7, 0, 0,
                                                             AT(uint32, current_phone_browser_shared_data, 32));
                value_12 = buffer_1[0];
                if (event_to_loader)
                    browser_pending_input_event = 0;
            }
            value_4 = 2;
            if ((value_12 & 0x2000) == 0)
                goto LABEL_15;
            play_ui_sound(1);
            goto LABEL_28;
        }
        if ((value_7 & 0x2000) != 0) {
            value_4 = 3;
            value_8 = 1;
            if (browser_page_input_kind && !is_browser_page_loading) {
                int_2f3820 = 1;
                value_4 = 2;
                value_8 = 4;
            }
            play_ui_sound(value_8);
            LOW16(value_7) = buffer_1[0];
        } else {
            value_4 = 2;
        }
        if ((value_7 & 0x9C00) == 0) {
        LABEL_98:
            if ((value_7 & 0x4000) != 0)
                ++phone_browser_int_3035d4;
            value_17 = phone_browser_int_3035bc + 1;
            if ((value_1 & 0x50) == 0)
                value_17 = value_1 & 0x50;
            phone_browser_int_3035bc = value_17;
            if (value_17 == 1 || value_17 >= 0x10 && !(value_17 % 5)) {
                browser_pending_scroll_steps = browser_pending_scroll_steps + 2 * ((value_1 & 0x40) != 0) - 1;
                play_ui_sound(2);
                LOW8(value_7) = buffer_1[0];
            }
            if ((value_7 & 0xA0) != 0) {
                browser_pending_zoom_steps = browser_pending_zoom_steps + 2 * ((value_7 & 0x20) != 0) - 1;
                play_ui_sound(2);
            }
            value_18 = AT(uint8, arg_1, 5);
            if ((uint8)(value_18 + 103) <= 0xCEu) {
                value_19 = value_18 + 24;
                if ((uint8)value_18 >= 0x81u)
                    value_19 = AT(uint8, arg_1, 5) - 24;
                phone_browser_int_3035e0 += (int16)(value_19 - 128) / 4;
            }
            goto LABEL_15;
        }
        if ((value_7 & 0x8000u) != 0) {
            value_21 = 2;
        } else {
            if ((value_7 & 0x1000) == 0) {
                value_9 = 2 * ((value_7 & 0x400) == 0) + 3;
            LABEL_97:
                int_2f3820 = value_9;
                play_ui_sound(3);
                LOW16(value_7) = buffer_1[0];
                goto LABEL_98;
            }
            value_21 = 4;
        }
        value_9 = value_21;
        goto LABEL_97;
    }
LABEL_15:
    value_5 = phone_browser_int_3035b8;
    if (value_4 != current_phone_browser_state) {
        value_6 = 0;
        if (phone_browser_int_3035b8 | value_4 ^ 1 | current_phone_browser_state ^ 3)
            value_6 = value_1;
        phone_browser_int_3035b4 = value_6;
        phone_browser_state = value_4;
        if (value_4 == 2) {
            text = "Chrome open";
        } else if (value_4 == 3) {
            text = "Chrome tile";
        } else {
            text = "home screen";
            if (value_4 != 1)
                text = "off";
        }
        write_log_line("phone: %s", text);
        value_5 = phone_browser_int_3035b8;
    }
    phone_browser_int_3035b4 &= value_1;
    value_3 = value_5 | phone_browser_int_3035b4;
    phone_browser_int_3035b8 = value_5 | phone_browser_int_3035b4;
LABEL_40:
    if (value_3) {
        *(uint32 *)arg_1 &= ~value_3 | 0xFFEF0008;
        if (value_3 < 0) {
            AT(uint32, arg_1, 4) = -2139062144;
            AT(uint16, arg_1, 8) = 0;
            AT(uint8, arg_1, 52) = 0;
        }
    }
}

// ============================================================================
//  Building Pages
// ============================================================================

extern _UNKNOWN __SET_PAIR__;

// Finds the in-game phone's screen and draws the menu's content into it.
char draw_phone_browser_overlay(int64 arg_1) {
    Vec128 vector_1, vector_2, vector_3, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12, vector_13,
        vector_14, vector_15;
    Vec128 vector_34, vector_35, vector_36, vector_37, vector_38, vector_39, vector_40, vector_43, vector_44, vector_45, vector_46;
    int64 value_1, value_2, value_3, value_4, current_browser_view_shared_block, value_8, game_text_line_2, value_10, value_11, value_12,
        value_13, value_14, value_15, current_browser_view_shared_block_2;
    int64 value_16, value_17, value_20, k, value_22, current_browser_view_shared_block_3, value_24, value_26, value_27, value_28, value_29,
        value_31, current_browser_view_shared_block_5, value_36;
    int64 value_38, value_40, value_44, value_45, current_browser_view_shared_block_6, value_47, current_phone_browser_state,
        flash_text_field, value_50, n, row_alpha, flash_text_field_2, value_51, row_label_object;
    int64 value_53, value_54, value_55, value_56, row_alpha_2, value_57, value_58, value_62, row_label_object_2, value_63,
        flash_text_field_5, current_browser_view_shared_block_7, value_66, value_70;
    int64 mm, value_72, value_73, value_74, row_label_object_3, row_alpha_3, value_75, value_76, value_77, value_79, text_3, row_alpha_4,
        row_label_object_4, row_label_object_5;
    int64 current_phone_browser_state_2, value_82, text_6, value_83, row_label_object_6, value_86, value_87, i2, text_overlay_window,
        current_phone_browser_shared_data, value_88, value_95, value_96, value_97;
    int64 value_100, text_9, current_phone_browser_shared_data_2, value_101, value_102, current_browser_cursor_picture, value_104,
        value_110, value_111, value_115, value_119, value_121, value_123, value_125;
    int64 value_126, row_alpha_5, current_browser_page_memory, value_127, value_128, value_129, row_label_object_7, value_130, value_131,
        texture_data_buffer, row_alpha_6, value_133, row_alpha_7, effect_shape_layer;
    int64 shifted_accent_color, row_alpha_8, value_135, value_137, i4, effect_shape_layer_2, value_140, value_141, value_142,
        row_label_object_8, value_144, value_145, ii, row_label_object_9;
    int64 jj, value_146, value_147, value_150, value_151, value_153, value_154, current_browser_view_shared_block_11, value_155,
        row_alpha_9;
    int value_5, value_6, is_valid, j, value_30, text_line_metrics, value_32, value_33, value_39, value_43, value_46, value_48, value_49,
        flash_text_field_3;
    int and_add_child, flash_text_field_4, value_59, and_add_child_2, current_browser_view_shared_block_8, value_81, value_84, value_98,
        value_107, value_109, value_117, value_120, value_122, value_132;
    int value_136, value_138;
    uint32 value_7, game_text_line, value_71;
    bool value_9, value_34, value_60, value_105, value_124;
    double pointer_x, amount_1, pointer_x_2, amount_2, amount_3, amount_5, amount_6, amount_7, amount_11, amount_12, amount_16, amount_17,
        amount_18, amount_19;
    double amount_20, amount_21, amount_23, pointer_x_3, amount_26, pointer_x_4;
    uint64 value_18, value_19, value_25, value_37, value_52, value_61, value_64, kk, game_text_line_4, value_68, value_69, nn, i1, value_92;
    uint64 value_112, value_143, value_152;
    char value_21, value_23, value_90, value_91;
    Vec128 vector_4, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23, vector_24, vector_25,
        vector_26, vector_27, vector_28;
    Vec128 vector_29, vector_30, vector_31, vector_32, vector_33, vector_41, vector_42;
    int32 value_35, value_41, value_42, value_103, current_browser_view_shared_block_10;
    uint8 value_65, value_85, value_89, value_93, value_94;
    uint32 game_text_line_3, value_67, i3, value_99, value_106, value_108, value_113, value_114, value_134, value_139, value_148, value_149;
    float amount_4, amount_8, amount_9, amount_10, amount_13, amount_14, amount_15, amount_22, amount_24, amount_25;
    int64 value_78, value_80;
    int is_valid_picture_header_2, value_116;
    int value_118;
    int128 wide_1, wide_2, wide_3, wide_4, row_label_object_10;
    uint16 pointer_y;
    uint64 *pointer_1;
    int64 *i;
    uint64 *pointer_2;
    int64 *m;
    Vec128 *current_browser_view_shared_block_4;
    int64 *pointer_3;
    const char *text;
    char *text_2;
    int64 *pointer_4;
    uint128 *pointer_5;
    uint64 *pointer_6;
    const char *text_4;
    const char *text_5;
    float *current_browser_view_shared_block_9;
    char **pointer_7;
    uint8 *append_string_2;
    uint8 *text_7;
    uint8 *append_string_3;
    int64 **pointer_8;
    char *text_1;
    uint8 *pointer_9;
    char *text_8;
    float *pointer_10;
    char *text_10;
    uint8 *text_11;
    int *pointer_11;
    uint8 *append_string_4;
    uint8 *append_number_2;
    char **pointer_12;
    uint8 *append_string_5;
    uint8 *text_12;
    uint8 *append_string_6;
    uint64 buffer_1[2];
    uint8 buffer_2[16];
    int64 *pointer_13;
    uint8 *text_13;
    int64 *pointer_14;
    uint64 *pointer_15;

    // Never set in the original either: leftovers of the registers.
    memset_zero(vector_1);
    if ((*(uint64 *)0x9200000800))
        value_1 = (*(uint64 *)0x9200000800) + 16640LL;
    else
        value_1 = 0;
    value_2 = AT(uint64, arg_1, 192);
    LOW32(value_3) = is_valid_pointer(value_2);
    if (!(uint32)value_3)
        return value_3;
    value_3 = AT(uint64, value_2, 24);
    if (!value_1 || !value_3)
        return value_3;
    row_alpha_9 = AT(uint64, value_2, 24);
    value_155 = value_1;
    phone_browser_int_31d6c0 = menu_frame_counter;
    value_154 = value_2;
    value_4 = AT(uint64, value_2, 88);
    current_browser_view_shared_block = browser_view_shared_block;
    *(uint64 *)browser_view_shared_block = 0;
    AT(uint32, current_browser_view_shared_block, 392) = 0;
    current_browser_view_shared_block_11 = current_browser_view_shared_block;
    *(uint64 *)&pointer_x_4 = current_browser_view_shared_block + 392;
    *(uint64 *)&amount_26 = current_browser_view_shared_block + 400;
    AT(uint64, current_browser_view_shared_block, 400) = 0xFFFFFFFFLL;
    buffer_1[0] = value_4;
    value_5 = 1;
    value_6 = 0;
    value_7 = 0;
    value_152 = 64;
    while (!value_6 && value_5 && value_7 <= 0xBB7) {
        vector_44.m128_i32[0] = value_7;
        value_8 = buffer_1[value_5 - 1];
        vector_46.m128_i32[0] = value_5 - 1;
        *(uint64 *)&row_label_object_10 = value_8;
        game_text_line = read_game_text_line(value_8, &pointer_15);
        game_text_line_2 = 64;
        pointer_1 = pointer_15;
        if (game_text_line < 0x40)
            game_text_line_2 = game_text_line;
        vector_43.m128_i32[0] = game_text_line;
        for (i = pointer_15;; i += 2) {
            value_9 = game_text_line_2-- == 0;
            if (value_9)
                break;
            value_10 = *i;
            if ((int)**(uint32 **)&pointer_x_4 <= 47 && (uint32)read_game_text_line(*i, &pointer_13) == 3) {
                pointer_2 = (uint64 *)*pointer_13;
                value_11 = *pointer_13;
                vector_45.m128_u64[0] = pointer_13[2];
                if ((uint32)is_valid_pointer(value_11)) {
                    if (*pointer_2 != GAME_A7E1258 && (uint32)read_game_text_line(vector_45.m128_i64[0], &text_13) == 2 &&
                        (uint32)read_game_text_line(value_10, &pointer_13)) {
                        value_12 = *pointer_13;
                        if ((uint32)is_valid_pointer(*pointer_13))
                            value_13 = AT(uint64, value_12, 72);
                        else
                            value_13 = 0;
                        if ((uint32)is_valid_pointer(value_13) && ((uint16)value_13 & 0xFFFu) >= 0x30uLL &&
                            (vector_45.m128_u64[0] = value_13 & 0xFFF,
                             value_14 = *(uint64 *)((char *)0x1DLL + (value_13 & 0xFFFFFFFFFFFFF000LL) + 3),
                             (uint32)is_valid_pointer(value_14))) {
                            value_15 = *(uint64 *)(value_14 + 8LL * ((uint16)(vector_45.m128_i16[0] - 48) / 0x48u) + 40);
                        } else {
                            value_15 = 0;
                        }
                        is_valid = is_valid_pointer(value_15);
                        pointer_x = amount_26;
                        if (is_valid) {
                            pointer_x = pointer_x_4;
                            if ((AT(uint16, value_15, 10) & 1) == 0)
                                pointer_x = amount_26;
                        }
                        current_browser_view_shared_block_2 = current_browser_view_shared_block_11;
                        AT(uint32, current_browser_view_shared_block_11, 400) = **(uint32 **)&pointer_x;
                        value_16 = AT(int, current_browser_view_shared_block_2, 392);
                        AT(uint32, current_browser_view_shared_block_2, 392) = value_16 + 1;
                        *(uint64 *)(current_browser_view_shared_block_2 + 8 * value_16 + 8) = value_10;
                    }
                }
            }
        }
        value_17 = row_label_object_10;
        value_6 = **(uint32 **)&pointer_x_4;
        if (**(uint32 **)&pointer_x_4) {
            *(uint64 *)current_browser_view_shared_block_11 = row_label_object_10;
            for (j = 1; j != 32 && (uint32)is_valid_pointer(value_17) && *(uint64 *)value_17 != GAME_A7E1AD8; ++j) {
                if ((AT(uint16, value_17, 106) & 0x4000) == 0) {
                    AT(uint32, current_browser_view_shared_block_11, 404) = j;
                    break;
                }
                value_17 = AT(uint64, value_17, 56);
            }
        }
        value_18 = vector_43.m128_u32[0];
        value_5 = vector_46.m128_i32[0];
        value_19 = 0;
        value_7 = vector_44.m128_i32[0] + 1;
        while (value_19 < value_18 && value_5 <= 127) {
            if (*(uint64 *)*pointer_1 == GAME_A7E1258) {
                value_20 = value_5++;
                buffer_1[value_20] = *pointer_1;
            }
            ++value_19;
            pointer_1 += 2;
        }
    }
    for (k = 0;; ++k) {
        if ((value_6 & ~(value_6 >> 31)) == k) {
            value_151 = 0;
            value_21 = 1;
            goto LABEL_82;
        }
        if ((uint32)read_text_line_metrics(*(uint64 *)(current_browser_view_shared_block_11 + 8 * k + 8), &pointer_14))
            break;
    }
    value_22 = 0;
    for (m = *(int64 **)current_browser_view_shared_block_11; value_22 != 32 && (uint32)is_valid_pointer(m) && *m != GAME_A7E1AD8;
         m = (int64 *)m[7])
        (&pointer_13)[value_22++] = m;
    vector_2 = (Vec128)0x3F800000u;
    vector_3 = (Vec128)0x3F80000000000000uLL;
    LOW32(vector_4.m128d_f64[0]) = 1065353216;
    HIGH32(vector_4.m128d_f64[0]) = 1065353216;
    LOW32(vector_4.m128d_f64[1]) = 1065353216;
    HIGH32(vector_4.m128d_f64[1]) = 1065353216;
    current_browser_view_shared_block_3 = current_browser_view_shared_block_11;
    value_151 = 2;
    value_23 = 1;
    vector_45 = AS(Vec128, 0u);
    AT(uint128, current_browser_view_shared_block_11, 440) = 0x3F800000u;
    AT(uint64, current_browser_view_shared_block_3, 456) = 1065353216;
    while (value_22 * 8) {
        value_24 = *(uint64 *)&buffer_2[value_22 * 8 + 8];
        vector_46 = vector_2;
        vector_44 = vector_3;
        if (!(uint32)read_text_line_metrics(value_24, &text_13)) {
            value_21 = 1;
            value_151 = 0;
            goto LABEL_82;
        }
        vector_5.m128_i32[0] = wide_3;
        vector_5.m128_i32[1] = wide_3;
        ((long (*)())__SET_PAIR__)(vector_6.m128_u32[0], vector_5.m128_u32[2], wide_3);
        vector_6.m128_i32[1] = DWORD1(wide_3);
        vector_5.m128_i32[3] = wide_3;
        ((long (*)())__SET_PAIR__)(vector_7.m128_u32[0], vector_6.m128_u32[2], *(uint64 *)((char *)&wide_3 + 4));
        vector_7.m128_i32[1] = DWORD2(wide_3);
        vector_6.m128_i32[3] = DWORD1(wide_3);
        vector_7.m128_i32[2] = (uint128) * (uint64 *)((char *)&wide_3 + 4) >> 96;
        vector_7.m128_i32[3] = vector_7.m128_i32[2];
        vector_8.m128_i32[0] = HIGH32(text_13);
        vector_8.m128_i32[1] = HIGH32(text_13);
        vector_8.m128_i32[2] = (uint128)(uint64)text_13 >> 96;
        vector_8.m128_i32[3] = vector_8.m128_i32[2];
        vector_9.m128_i32[0] = HIGH32(wide_3);
        vector_9.m128_i32[1] = HIGH32(wide_3);
        vector_9.m128_i32[2] = HIGH32(wide_3);
        vector_9.m128_i32[3] = HIGH32(wide_3);
        vector_4 = (Vec128)v_fmadd231ps(v_mulps(vector_44, (Vec128) * (uint64 *)((char *)&wide_3 + 4)), vector_46, (Vec128)(uint64)text_13);
        vector_3 = v_fmadd213ps(vector_8, vector_46, v_mulps(vector_44, vector_7));
        vector_10 = v_fmadd213ps(vector_5, vector_46, v_mulps(vector_44, vector_9));
        vector_9.m128_i32[0] = (int)text_13;
        vector_9.m128_i32[1] = (int)text_13;
        vector_9.m128_i32[2] = (int)text_13;
        vector_9.m128_i32[3] = (int)text_13;
        vector_11 = v_fmadd213ps(vector_9, vector_46, v_mulps(vector_44, vector_6));
        vector_45 = v_addps(vector_10, vector_45);
        if ((value_23 & 1) == 0)
            goto LABEL_64;
        vector_12.m128_u64[0] = *(uint64 *)&vector_4.m128d_f64[0];
        vector_12.m128_u64[1] = *(uint64 *)&vector_4.m128d_f64[0];
        value_25 = v_cmpltps((Vec128)phone_browser_block_241a10, vector_12).m128_u64[0];
        vector_13 = v_cmpltps(vector_12, (Vec128)phone_browser_block_241a10);
        vector_13.m128_u64[0] = value_25;
        if (!v_testpsz(vector_13, vector_13)) {
            vector_14 = vector_45;
            current_browser_view_shared_block_4 = (Vec128 *)current_browser_view_shared_block_11;
            AT(uint32, current_browser_view_shared_block_11, 440) = LOW32(vector_4.m128d_f64[0]);
            current_browser_view_shared_block_4[27].m128_i32[3] = vector_3.m128_i32[0];
            vector_15 = v_shufps(v_shufps(vector_11, vector_14, 1), vector_14, 98);
            vector_15.m128_i32[2] = HIGH32(vector_4.m128d_f64[0]);
            current_browser_view_shared_block_4[28] = vector_15;
        LABEL_64:
            value_23 = 0;
            goto LABEL_65;
        }
        value_23 = 1;
    LABEL_65:
        --value_22;
        vector_2 = vector_11;
    }
    value_26 = -k;
    value_147 = current_browser_view_shared_block_11 + 16;
    vector_41 = (Vec128)value_148;
    row_label_object_10 = value_149;
    vector_42 = (Vec128)0;
    LOW32(value_153) = 1;
    value_27 = k;
    vector_46 = (Vec128)vector_4;
    value_150 = -k;
    wide_4 = 0u;
    vector_43 = AS(Vec128, 0u);
LABEL_68:
    value_28 = value_27;
    value_29 = 0;
    value_30 = value_26 + value_27;
    vector_44.m128_u64[0] = value_147 + 8 * value_27;
    while (value_6 > (int)value_28 + (int)value_29 + 1) {
        if ((uint32)read_text_line_metrics(*(uint64 *)(vector_44.m128_u64[0] + 8 * value_29), &pointer_13) &&
            fabs(amount_25 - *(float *)&row_label_object_10) < 1.0) {
            vector_4 = (Vec128)vector_46;
            LOW32(value_26) = value_150;
            value_27 = value_28 + value_29 + 1;
            LOW32(value_153) = value_29 + value_150 + value_28 + 2;
            if (*(double *)&wide_4 == 0.0) {
                LOW32(value_153) = value_29 + value_150 + value_28 + 2;
                value_27 = value_28 + value_29 + 1;
                vector_16.m128d_f64[1] = vector_42.m128d_f64[1];
                wide_4 =
                    AS_UINT64((float)((float)(amount_24 - *(float *)vector_41.m128d_f64) / (float)(value_29 + value_150 + value_28 + 1)));
                vector_16.m128d_f64[0] =
                    (float)((float)(amount_24 - *(float *)vector_41.m128d_f64) / (float)(value_29 + value_150 + value_28 + 1));
                vector_42 = vector_16;
            }
            goto LABEL_68;
        }
        text_line_metrics = read_text_line_metrics(*(uint64 *)(vector_44.m128_u64[0] + 8 * value_29), &pointer_13);
        vector_4 = (Vec128)vector_46;
        value_31 = value_29 + 1;
        value_32 = value_30 + value_29++ + 1;
        if (text_line_metrics) {
            value_29 = value_31;
            if (*(double *)vector_43.m128_u64 == 0.0) {
                value_29 = value_31;
                if (value_32 >= (int)value_153) {
                    LOW32(value_26) = value_150;
                    value_27 = value_31 + value_28;
                    vector_43 = (Vec128)AS_UINT64((float)(amount_25 - *(float *)&row_label_object_10));
                    vector_42 = (Vec128)v_movlhps((Vec128)vector_42, vector_43);
                    goto LABEL_68;
                }
            }
        }
    }
    value_33 = value_153;
    current_browser_view_shared_block_5 = current_browser_view_shared_block_11;
    vector_17.m128d_f64[0] = 176.0;
    vector_17.m128d_f64[1] = 176.0;
    vector_18 = v_cvtps2pd(vector_4);
    if (k)
        value_33 = 4;
    value_21 = 0;
    AT(uint32, current_browser_view_shared_block_11, 396) = value_33;
    vector_19 = v_cvtps2pd((Vec128)vector_45.m128_u64[0]);
    vector_20 = vector_41;
    HIGH32(vector_20.m128d_f64[0]) = row_label_object_10;
    vector_21 = v_blendvpd(vector_17, vector_42, v_cmpneqpd(vector_42, (Vec128)0LL));
    *(uint64 *)&vector_22.m128d_f64[1] = vector_1.m128_u64[1];
    vector_22.m128d_f64[0] = (double)((int)k % value_33);
    *(uint64 *)&vector_23.m128d_f64[1] = vector_1.m128_u64[1];
    vector_23.m128d_f64[0] = (double)((int)k / value_33);
    vector_24 = v_fnmadd213pd(v_unpcklpd(vector_22, vector_23), vector_21, v_cvtps2pd(vector_20));
    vector_25 = (Vec128)(uint32)(value_6 % value_33);
    HIGH32(vector_25.m128d_f64[0]) = value_6 / value_33;
    AT(Vec128, current_browser_view_shared_block_5, 408) =
        v_fmadd213pd(v_fmadd213pd(v_cvtdq2pd(vector_25), vector_21, vector_24), vector_18, vector_19);
    AT(Vec128, current_browser_view_shared_block_5, 424) = vector_18;
    AT(Vec128, current_browser_view_shared_block_5, 464) = vector_19;
LABEL_82:
    value_34 = AT(uint64, value_155, 8) == 0x32454E4F48504C45LL && AT(uint64, value_155, 16) == value_154;
    amount_1 = amount_26;
    value_35 = -1;
    value_36 = 0;
    vector_45.m128_i32[0] = -1;
    while (value_34) {
        if (!AT(uint64, value_155, 1992) || value_36 >= (int)**(uint32 **)&pointer_x_4) {
            vector_45.m128_i32[0] = value_35;
            break;
        }
        if ((uint32)read_game_text_line(*(uint64 *)(current_browser_view_shared_block_11 + 8 * value_36 + 8), &pointer_14) &&
            *pointer_14 == AT(uint64, value_155, 1992))
            value_35 = value_36;
        amount_1 = amount_26;
        ++value_36;
    }
    value_37 = (int)**(uint32 **)&amount_1;
    value_38 = 1;
    value_39 = 0;
    if (value_21) {
        value_40 = value_151;
        vector_44.m128_i32[0] = 0;
    } else {
        value_40 = value_151;
        if ((value_37 & 0x80000000) == 0LL || (value_39 = 0, vector_44.m128_i32[0] = 0, vector_45.m128_i32[0] >= 0)) {
            value_41 = vector_45.m128_i32[0];
            phone_browser_int_3035d0 = menu_frame_counter;
            browser_shown_movie = value_154;
            browser_scroll_max_value = AT(uint32, current_browser_view_shared_block_11, 392);
            value_42 = value_37;
            if (vector_45.m128_i32[0] >= 0)
                value_42 = vector_45.m128_i32[0];
            browser_view_value = AT(uint32, current_browser_view_shared_block_11, 396);
            browser_scroll_position = value_42;
            value_38 = 2;
            LOW8(value_41) = 1;
            vector_44.m128_i32[0] = value_41;
            value_39 = 1;
        }
    }
    value_43 = AT(uint32, current_browser_view_shared_block_11, 392);
    *(uint64 *)&pointer_x_2 =
        ((int64)AT(int, current_browser_view_shared_block_11, 404) << 16) + value_40 + value_38 + 4 * value_37 + ((int64)value_43 << 9) + 4;
    if (value_154 == phone_browser_long_31d6e0[0]) {
        pointer_3 = phone_browser_long_31d6e0;
        value_44 = 0;
        goto LABEL_104;
    }
    value_44 = (value_154 == phone_browser_long_31d6e8) | (uint8)(phone_browser_long_31d6e0[0] != 0);
    pointer_3 = &phone_browser_long_31d6e0[value_44];
    if (*pointer_3 == value_154) {
    LABEL_104:
        if (*(uint64 *)&pointer_x_2 != *(uint64 *)&browser_applied_properties[value_44])
            goto LABEL_105;
    LABEL_106:
        if (*(uint64 *)&pointer_x_2 == *(uint64 *)&browser_applied_properties[value_44] && menu_frame_counter == phone_browser_int_31d6c0 &&
            !(menu_frame_counter % 0x258u))
            write_log_line("phone: list scale x%d/1000 y%d/1000, screen y x%d/1000",
                           (int)(1000.0 * AT(double, browser_view_shared_block, 424)),
                           (int)(1000.0 * AT(double, browser_view_shared_block, 432)),
                           (int)(float)(AT(float, browser_view_shared_block, 456) * 1000.0));
    } else {
    LABEL_105:
        value_45 = value_154;
        *(uint64 *)&amount_26 = AT(int, current_browser_view_shared_block_11, 404);
        pointer_x_4 = pointer_x_2;
        vector_46.m128_u64[0] = value_37;
        browser_applied_properties[value_44] = pointer_x_2;
        current_browser_view_shared_block_6 = current_browser_view_shared_block_11;
        *pointer_3 = value_45;
        value_46 = (int)AT(float, current_browser_view_shared_block_6, 460);
        value_47 = *(uint64 *)current_browser_view_shared_block_6;
        value_48 = AT(uint32, current_browser_view_shared_block_6, 396);
        amount_2 = AT(double, current_browser_view_shared_block_6, 424) * 100.0;
        vector_43.m128_u64[0] = (uint32)(int)AT(double, current_browser_view_shared_block_6, 408);
        value_49 = (int)amount_2;
        *(float *)&amount_2 = AT(float, current_browser_view_shared_block_6, 440) * 100.0;
        *(uint64 *)&row_label_object_10 = (uint32)(int)AT(double, current_browser_view_shared_block_6, 416);
        value_153 = (uint32)(int)AT(float, current_browser_view_shared_block_6, 448);
        write_log_line(
            "phone: movie %x home %d: list %x tiles %d cols %d focus %d hidden parent %d, slot %d,%d x%d/100, screen %d,%d x%d/100",
            value_45, value_39, value_47, value_43, value_48, vector_46.m128_i32[0], LOW32(amount_26), vector_43.m128_i32[0],
            (uint32)row_label_object_10, value_49, value_153, value_46, (int)*(float *)&amount_2);
        pointer_x_2 = pointer_x_4;
        if (*pointer_3 == value_45)
            goto LABEL_106;
    }
    current_phone_browser_state = (uint32)phone_browser_state;
    flash_text_field = value_155;
    LOW8(value_3) = browser_shown_movie == 0 || value_154 == browser_shown_movie;
    if (((uint8)value_3 | value_34) != 1)
        return value_3;
    value_50 = AT(uint64, value_155, 8);
    if (value_50 != 0x32454E4F48504C45LL || !is_flash_object_valid(value_155 + 72)) {
        LOW8(value_3) = (uint32)current_phone_browser_state == 0;
        if (((uint32)current_phone_browser_state == 0) | vector_44.m128_i8[0] ^ 1)
            return value_3;
        LOW8(value_3) = value_154;
        if (value_154 == phone_browser_long_31d700)
            return value_3;
        if (value_50 == 0x31454E4F48504C45LL && is_flash_object_valid(flash_text_field + 72))
            set_caption_member(row_alpha_9, flash_text_field + 168, "visible", 2, 0);
        *(uint64 *)&pointer_x_4 = flash_text_field + 24;
        memset((void *)(flash_text_field + 24), 0, 0x9C8u);
        AT(uint64, flash_text_field, 8) = 0x32454E4F48504C45LL;
        AT(uint64, flash_text_field, 16) = value_154;
        LOW32(browser_text_overlay_state) = 0;
        for (n = 24; n != 1992; n += 48)
            clear_flash_value(flash_text_field + n);
        row_alpha = row_alpha_9;
        current_browser_view_shared_block_11 = current_phone_browser_state;
        flash_text_field_2 = flash_text_field;
        if (!(uint8)game_91DF110(row_alpha_9, flash_text_field + 72, "root", 0, 0, 0))
            goto LABEL_145;
        if (!(uint32)create_and_add_child(row_alpha, flash_text_field + 168, "flash.display.Sprite", flash_text_field + 72))
            goto LABEL_145;
        get_flash_member(row_alpha, flash_text_field + 72, "stage", flash_text_field + 120);
        if (!(uint32)create_child_with_graphics(row_alpha, flash_text_field + 216, flash_text_field + 264, flash_text_field + 168))
            goto LABEL_145;
        value_51 = flash_text_field + 312;
        if (!(uint32)create_and_add_child(row_alpha, flash_text_field + 312, "flash.display.Sprite", flash_text_field + 168))
            goto LABEL_145;
        if (!(uint32)create_child_with_graphics(row_alpha, flash_text_field + 360, flash_text_field + 408, flash_text_field + 312))
            goto LABEL_145;
        row_label_object = flash_text_field + 456;
        if (!(uint32)create_and_add_child(row_alpha, row_label_object, "flash.display.Sprite", flash_text_field_2 + 312) ||
            !(uint32)create_and_add_child(row_alpha, flash_text_field_2 + 504, "flash.geom.Rectangle", 0) ||
            !(uint32)create_child_with_graphics(row_alpha, flash_text_field_2 + 552, flash_text_field_2 + 600, flash_text_field_2 + 456) ||
            !(uint32)create_and_add_child(row_alpha, flash_text_field_2 + 840, "flash.net.URLRequest", 0) ||
            !(uint32)create_and_add_child(row_alpha, flash_text_field_2 + 2000, "flash.display.Loader", flash_text_field_2 + 168)) {
            goto LABEL_145;
        }
        set_caption_member(row_alpha, flash_text_field_2 + 840, "url", 6, "img://0/1938065536");
        invoke_flash_method(row_alpha, flash_text_field_2 + 2000, "load", flash_text_field_2 + 840, 1u);
        value_52 = flash_text_field_2 + 1176;
        flash_text_field_2 = value_155;
        value_53 = 0;
        vector_46.m128_u64[0] = value_52;
        while (1) {
            value_54 = value_53 + 48;
            if (value_53 == 432)
                break;
            flash_text_field_3 =
                create_flash_text_field(row_alpha_9, row_label_object, vector_46.m128_u64[0] + value_53, *(int64 *)&pointer_x_4);
            value_53 = value_54;
            if (!flash_text_field_3)
                goto LABEL_145;
        }
        value_55 = 0;
        value_56 = value_155 + 1608;
        while (value_55 != 384) {
            and_add_child = create_and_add_child(row_alpha_9, value_56 + value_55, "flash.display.Loader", row_label_object);
            value_55 += 48;
            flash_text_field_2 = value_155;
            if (!and_add_child)
                goto LABEL_145;
        }
        flash_text_field_2 = value_155;
        row_alpha_2 = row_alpha_9;
        if ((uint32)create_child_with_graphics(row_alpha_9, value_155 + 648, value_155 + 696, value_51) &&
            (*(uint64 *)&row_label_object_10 = flash_text_field_2 + 888,
             (uint32)create_flash_text_field(row_alpha_2, value_51, flash_text_field_2 + 888, *(int64 *)&pointer_x_4)) &&
            (*(uint64 *)&amount_26 = flash_text_field_2 + 744, value_153 = flash_text_field_2 + 792,
             (uint32)create_child_with_graphics(row_alpha_2, flash_text_field_2 + 744, flash_text_field_2 + 792, value_51))) {
            *(uint64 *)&amount_3 = flash_text_field_2 + 936;
            flash_text_field_2 = value_155;
            value_57 = 0;
            while (1) {
                value_58 = value_57 + 48;
                if (value_57 == 240)
                    break;
                flash_text_field_4 =
                    create_flash_text_field(row_alpha_9, value_51, *(uint64 *)&amount_3 + value_57, *(int64 *)&pointer_x_4);
                value_57 = value_58;
                if (!flash_text_field_4)
                    goto LABEL_145;
            }
            value_142 = row_alpha_9;
            value_143 = 0;
            pointer_x_4 = amount_3;
            while (value_143 != 432) {
                vector_43.m128_u64[0] = value_143;
                row_label_object_8 = vector_46.m128_u64[0] + value_143;
                set_caption_member(value_142, vector_46.m128_u64[0] + value_143, "multiline", 2, 1);
                set_caption_member(value_142, row_label_object_8, "wordWrap", 2, 1);
                set_caption_member(value_142, row_label_object_8, "selectable", 2, 0);
                set_caption_number(value_142, row_label_object_8, "x", 8.0);
                set_caption_number(value_142, row_label_object_8, "width", 800.0);
                value_143 = vector_43.m128_u64[0] + 48;
            }
            value_144 = row_alpha_9;
            set_caption_number(row_alpha_9, row_label_object, "x", 24.0);
            set_caption_number(value_144, row_label_object, "y", 176.0);
            value_145 = value_153;
            for (ii = 0; ii != 8; ++ii)
                draw_overlay_circle(value_144, value_145, (double)(int)ii * 0.12 + 0.15, (double)phone_browser_data_2443c0[ii],
                                    (double)phone_browser_data_243690[ii], 4.5, 1733608);
            row_label_object_9 = *(uint64 *)&amount_26;
            set_caption_number(value_144, *(int64 *)&amount_26, "x", 788.0);
            set_caption_number(value_144, row_label_object_9, "y", 112.0);
            pointer_12 = phone_browser_pointer_23fb40;
            for (jj = 0; jj != 864; jj += 216) {
                append_string_5 = append_string(buffer_1, "<p align=\"center\"><font face=\"$font15\" size=\"26\" color=\"#3C4043\">");
                text_12 = translate_text(*pointer_12);
                append_string_6 = append_string(append_string_5, text_12);
                append_string(append_string_6, "</font></p>");
                pointer_x_3 = pointer_x_4;
                set_caption_text_box(row_alpha_9, *(int64 *)&pointer_x_4, buffer_1, (double)(int)jj, 1458.0, 216.0);
                ++pointer_12;
                *(uint64 *)&pointer_x_4 = *(uint64 *)&pointer_x_3 + 48LL;
            }
            flash_text_field = value_155;
            value_146 = row_alpha_9;
            set_caption_text_box(row_alpha_9, value_155 + 1128,
                                 "<p align=\"center\"><font face=\"$font14\" size=\"22\" color=\"#F1F3F4\">L1</font></p>", 294.0, 1408.0,
                                 60.0);
            set_caption_member(value_146, row_label_object_10, "visible", 2, 1);
            value_59 = value_154;
            text = "ok";
            if (!AT(uint64, flash_text_field, 8))
                text = "FAILED";
        } else {
        LABEL_145:
            AT(uint64, flash_text_field_2, 8) = 0;
            value_59 = value_154;
            text = "FAILED";
            flash_text_field = flash_text_field_2;
            phone_browser_long_31d700 = value_154;
        }
        write_log_line("phone: drawing in movie %x: %s", value_59, text);
        current_phone_browser_state = current_browser_view_shared_block_11;
    }
    LOW8(value_3) = value_154;
    if (AT(uint64, flash_text_field, 16) == value_154) {
        LOW8(value_3) = 69;
        if (AT(uint64, flash_text_field, 8) == 0x32454E4F48504C45LL) {
            if (!(uint32)browser_text_overlay_state) {
                browser_text_overlay_state = 0xFFFFFFFF00000001LL;
                phone_browser_int_31d718 = -1;
                phone_browser_int_31d710 = -1;
                phone_browser_int_31d724 = 0;
                browser_overlay_scroll_position = 0;
                phone_browser_long_31d728 = 0x200000000LL;
            }
            value_60 = AT(uint64, flash_text_field, 2048) == 843204183;
            current_browser_view_shared_block_11 = current_phone_browser_state;
            if (!value_60) {
                value_61 = 2056;
                AT(uint64, flash_text_field, 2048) = 843204183;
                while (value_61 < 0x989) {
                    clear_flash_value(flash_text_field + value_61);
                    value_61 += 48LL;
                }
                value_62 = row_alpha_9;
                row_label_object_2 = flash_text_field + 2056;
                value_63 = flash_text_field + 312;
                and_add_child_2 =
                    create_and_add_child(row_alpha_9, flash_text_field + 2056, "flash.display.Loader", flash_text_field + 312);
                flash_text_field_5 = flash_text_field;
                LOW32(flash_text_field) = 0;
                if (and_add_child_2 &&
                    (uint32)create_and_add_child(value_62, flash_text_field_5 + 2104, "flash.display.Loader", value_63) &&
                    (uint32)create_child_with_graphics(value_62, flash_text_field_5 + 2248, flash_text_field_5 + 2296, value_63) &&
                    (uint32)create_child_with_graphics(value_62, flash_text_field_5 + 2152, flash_text_field_5 + 2200, value_63) &&
                    (uint32)create_child_with_graphics(value_62, flash_text_field_5 + 2344, flash_text_field_5 + 2392,
                                                       flash_text_field_5 + 168)) {
                    flash_text_field =
                        (uint32)create_flash_text_field(row_alpha_9, flash_text_field_5 + 168, value_155 + 2440, value_155 + 24) != 0;
                }
                value_64 = 2056;
                AT(uint32, value_155, 2520) = flash_text_field;
                while ((uint32)flash_text_field && value_64 < 0x989) {
                    if (value_64 != 2200 && value_64 != 2296 && value_64 != 2392) {
                        flash_text_field = value_155;
                        set_caption_member(row_alpha_9, value_155 + value_64, "visible", 2, 0);
                        LOW32(flash_text_field) = AT(uint32, flash_text_field, 2520);
                    }
                    value_64 += 48LL;
                }
                for (kk = 0; (uint32)flash_text_field && kk <= 1; ++kk) {
                    set_caption_number(row_alpha_9, row_label_object_2, "y", 176.0);
                    row_label_object_2 += 48;
                    LOW32(flash_text_field) = AT(uint32, value_155, 2520);
                }
                browser_last_shown_page = -1;
                browser_drawn_page_key = 0;
                long_2fe5c8 = 0;
                browser_last_cursor_x = -1082130432;
                release_loader_pointer_state();
                flash_text_field = value_155;
                text_2 = "ok";
                if (!AT(uint32, value_155, 2520))
                    text_2 = "FAILED";
                write_log_line("phone: engine frame objects %s", text_2);
                LOW32(current_phone_browser_state) = current_browser_view_shared_block_11;
            }
            if (AT(uint32, flash_text_field, 2520)) {
                value_60 = (uint32)current_phone_browser_state == 3;
                current_browser_view_shared_block_7 = browser_view_shared_block;
                value_65 = vector_44.m128_i8[0] & value_60;
                if ((vector_44.m128_i8[0] & value_60) == 1) {
                    game_text_line_3 = read_game_text_line(*(uint64 *)browser_view_shared_block, &pointer_13);
                    game_text_line_4 = value_152;
                    if (game_text_line_3 < 0x40)
                        game_text_line_4 = game_text_line_3;
                    value_152 = game_text_line_4;
                } else {
                    value_152 = 0;
                }
                value_66 = 0;
                vector_43.m128_i32[0] = value_65;
                pointer_x_4 = 0.0;
                while (value_66 < AT(int, current_browser_view_shared_block_7, 392)) {
                    if ((uint32)read_text_line_metrics(*(uint64 *)(current_browser_view_shared_block_7 + 8 * value_66 + 8), buffer_1) &&
                        (float)(*((float *)&wide_2 + 1) + 150.0) > pointer_x_4)
                        pointer_x_4 = (float)(*((float *)&wide_2 + 1) + 150.0);
                    ++value_66;
                }
                pointer_4 = pointer_13;
                pointer_5 = (uint128 *)(flash_text_field + 2488);
                value_67 = 0;
                value_68 = 0;
                vector_46.m128_u64[0] = 0x4094000000000000LL;
                while (value_68 < value_152 && value_67 < 4) {
                    pointer_6 = (uint64 *)*pointer_4;
                    if ((uint32)is_valid_pointer(*pointer_4)) {
                        if (*pointer_6 != GAME_A7E1258) {
                            if ((uint32)read_text_line_metrics(pointer_6, buffer_1)) {
                                if (pointer_x_4 > 0.0 && *((float *)&wide_2 + 1) < 1420.0) {
                                    *(double *)&value_69 = *((float *)&wide_2 + 1);
                                    if (*((float *)&wide_2 + 1) >= pointer_x_4) {
                                        if (value_67)
                                            value_69 = vector_46.m128_u64[0];
                                        value_70 = value_67;
                                        vector_46.m128_u64[0] = value_69;
                                        ++value_67;
                                        *((uint64 *)pointer_5 + value_70) = pointer_6;
                                        game_158C720(pointer_6, 0);
                                    }
                                }
                            }
                        }
                    }
                    ++value_68;
                    pointer_4 += 2;
                }
                value_71 = vector_43.m128_i32[0];
                if (!vector_43.m128_i32[0]) {
                    for (mm = 0; mm != 4; ++mm) {
                        value_72 = 0;
                        for (nn = 0; *((uint64 *)pointer_5 + mm) &&
                                     nn < (uint32)read_game_text_line(*(uint64 *)browser_view_shared_block, &pointer_13) && nn < 0x40;
                             ++nn) {
                            value_73 = pointer_13[value_72];
                            if (value_73 == *((uint64 *)pointer_5 + mm))
                                game_158C720(value_73, 1);
                            value_72 += 2;
                        }
                    }
                    *pointer_5 = 0u;
                    pointer_5[1] = 0u;
                    value_71 = vector_43.m128_i32[0];
                    value_67 = 4;
                }
                flash_text_field = value_155;
                if (HIGH32(phone_browser_long_31d728) != value_71) {
                    HIGH32(phone_browser_long_31d728) = value_71;
                    value_74 = row_alpha_9;
                    set_caption_member(row_alpha_9, value_155 + 2344, "visible", 2, value_71);
                    set_caption_member(value_74, flash_text_field + 2440, "visible", 2, value_71);
                    if (value_71) {
                        row_label_object_3 = flash_text_field + 2440;
                        amount_4 = AT(float, browser_view_shared_block, 456);
                        value_60 = amount_4 == 0.0;
                        amount_5 = amount_4;
                        if (value_60)
                            amount_5 = 1.0;
                        amount_6 = (AT(double, browser_view_shared_block, 432) * *(double *)vector_46.m128_u64 +
                                    AT(double, browser_view_shared_block, 472) - AT(float, browser_view_shared_block, 460)) /
                                   amount_5;
                        row_alpha_3 = row_alpha_9;
                        amount_7 = amount_6 + 18.0;
                        *(double *)vector_46.m128_u64 = amount_6;
                        vector_26 = (Vec128)0x406D000000000000uLL;
                        set_caption_text_box(
                            row_alpha_9, row_label_object_3,
                            "<p align=\"center\"><font face=\"$font15\" size=\"42\" color=\"#FFFFFF\">Web Broweser</font></p>", 232.0,
                            amount_7, 400.0);
                        vector_26.m128d_f64[0] =
                            read_flash_number_member(row_alpha_3, row_label_object_3, "textWidth", (*(uint64 *)0x9200000800) + 16664LL);
                        vector_43 = (Vec128)v_blendvpd(
                            (Vec128)0x405E000000000000uLL,
                            v_blendvpd((Vec128)0x405E000000000000uLL, vector_26, v_cmpltsd(vector_26, (Vec128)0x4079000000000000uLL)),
                            v_cmpltsd((Vec128)0x4044000000000000uLL, vector_26));
                        invoke_flash_method(row_alpha_3, flash_text_field + 2392, "clear", 0, 0);
                        draw_filled_round_rect(row_alpha_3, flash_text_field + 2392, 0.32,
                                               *(double *)vector_43.m128_u64 * -0.5 + 432.0 + -32.0, *(double *)vector_46.m128_u64,
                                               *(double *)vector_43.m128_u64 + 64.0, 96.0, 48.0, 0);
                        write_log_line("phone: our app name pill at %d (game's nodes %u, last tile row %d)",
                                       (int)*(double *)vector_46.m128_u64, value_67, (int)pointer_x_4);
                    }
                }
                LOW32(current_phone_browser_state) = current_browser_view_shared_block_11;
            }
            value_75 = AT(uint64, flash_text_field, 1992);
            if ((current_phone_browser_state & 0xFFFFFFFE) == 2) {
                if (!value_75) {
                    value_76 = AT(int, browser_view_shared_block, 400);
                    if (value_76 >= 0) {
                        if ((uint32)read_game_text_line(*(uint64 *)(browser_view_shared_block + 8 * value_76 + 8), &pointer_14)) {
                            value_77 = *pointer_14;
                            AT(uint64, flash_text_field, 1992) = *pointer_14;
                            game_158C720(value_77, 0);
                        }
                    }
                }
            } else if (value_75) {
                if (vector_45.m128_i32[0] >= 0)
                    game_158C720(value_75, 1);
                AT(uint64, flash_text_field, 1992) = 0;
            }
            if ((uint32)current_phone_browser_state + 1 != phone_browser_int_31d724) {
                phone_browser_int_31d724 = current_phone_browser_state + 1;
                value_78 = (uint32)current_browser_view_shared_block_11 == 2;
                value_79 = row_alpha_9;
                *(uint64 *)&pointer_x_4 = flash_text_field + 168;
                set_caption_member(row_alpha_9, flash_text_field + 168, "visible", 2, (uint32)current_browser_view_shared_block_11 != 0);
                value_80 = (((uint32)current_browser_view_shared_block_11 - 1) & 0xFFFFFFFD) == 0;
                set_caption_member(value_79, value_155 + 216, "visible", 2, value_80);
                set_caption_member(value_79, value_155 + 2000, "visible", 2, value_80);
                text_3 = value_78;
                flash_text_field = value_155;
                current_browser_view_shared_block_8 = current_browser_view_shared_block_11;
                LOW8(value_3) = set_caption_member(value_79, value_155 + 312, "visible", 2, text_3);
                if (!current_browser_view_shared_block_8)
                    return value_3;
                row_alpha_4 = row_alpha_9;
                invoke_flash_method(row_alpha_9, flash_text_field + 72, "addChild", *(int64 *)&pointer_x_4, 1u);
                invoke_flash_method(row_alpha_4, flash_text_field + 264, "clear", 0, 0);
                if (current_browser_view_shared_block_8 == 3) {
                    draw_overlay_circle(row_alpha_4, flash_text_field + 264, 0.45, 72.0, 72.0, 72.0, 0xFFFFFF);
                    text_4 = "tile focused";
                } else {
                    text_4 = "tile drawn";
                }
                draw_overlay_circle(row_alpha_4, flash_text_field + 264, 0.22, 72.0, 74.0, 64.0, 0);
                text_5 = "Chrome drawn";
                if ((uint32)current_browser_view_shared_block_11 != 2)
                    text_5 = text_4;
                LOW32(current_phone_browser_state) = current_browser_view_shared_block_11;
                write_log_line("phone: %s", text_5);
            }
            current_browser_view_shared_block_9 = (float *)browser_view_shared_block;
            amount_8 = AT(float, browser_view_shared_block, 448);
            amount_9 = AT(double, browser_view_shared_block, 432) * 5000.0 + AT(double, browser_view_shared_block, 416) * 3.0 +
                       AT(double, browser_view_shared_block, 408) + (float)(amount_8 * 7.0) +
                       (float)(AT(float, browser_view_shared_block, 440) * 1000.0) +
                       (float)(AT(float, browser_view_shared_block, 456) * 3000.0);
            LOW8(value_3) = (*(float *)&browser_overlay_scroll_position != amount_9) & vector_44.m128_i8[0];
            if ((uint8)value_3 == 1) {
                current_phone_browser_state = row_alpha_9;
                *(float *)&browser_overlay_scroll_position = AT(double, browser_view_shared_block, 432) * 5000.0 +
                                                             AT(double, browser_view_shared_block, 416) * 3.0 +
                                                             AT(double, browser_view_shared_block, 408) + (float)(amount_8 * 7.0) +
                                                             (float)(AT(float, browser_view_shared_block, 440) * 1000.0) +
                                                             (float)(AT(float, browser_view_shared_block, 456) * 3000.0);
                set_caption_number(row_alpha_9, flash_text_field + 168, "x", amount_8);
                set_caption_number(current_phone_browser_state, flash_text_field + 168, "y", current_browser_view_shared_block_9[115]);
                set_caption_number(current_phone_browser_state, flash_text_field + 168, "scaleX", current_browser_view_shared_block_9[110]);
                set_caption_number(current_phone_browser_state, flash_text_field + 168, "scaleY", current_browser_view_shared_block_9[114]);
                row_label_object_4 = value_155 + 216;
                set_caption_number(current_phone_browser_state, value_155 + 216, "x",
                                   (AT(double, browser_view_shared_block, 408) - current_browser_view_shared_block_9[112]) /
                                       current_browser_view_shared_block_9[110]);
                set_caption_number(current_phone_browser_state, row_label_object_4, "y",
                                   (AT(double, browser_view_shared_block, 416) - current_browser_view_shared_block_9[115]) /
                                       current_browser_view_shared_block_9[114]);
                set_caption_number(current_phone_browser_state, row_label_object_4, "scaleX",
                                   AT(double, browser_view_shared_block, 424) / current_browser_view_shared_block_9[110]);
                set_caption_number(current_phone_browser_state, row_label_object_4, "scaleY",
                                   AT(double, browser_view_shared_block, 432) / current_browser_view_shared_block_9[114]);
                vector_27 = (Vec128)0x4020000000000000uLL;
                flash_text_field = value_155;
                vector_28 = (Vec128)AT(uint64, browser_view_shared_block, 408);
                vector_27.m128d_f64[0] = 8.0 * AT(double, browser_view_shared_block, 424);
                row_label_object_5 = value_155 + 2000;
                vector_28.m128d_f64[0] = vector_28.m128d_f64[0] - current_browser_view_shared_block_9[112];
                vector_29.m128d_f64[0] = current_browser_view_shared_block_9[110];
                vector_29.m128d_f64[1] = vector_29.m128d_f64[0];
                vector_30 = v_divpd(v_unpcklpd(vector_28, vector_27), vector_29);
                set_caption_number(current_phone_browser_state, value_155 + 2000, "x", v_haddpd(vector_30, vector_30).m128d_f64[0]);
                vector_31 = (Vec128)0x4020000000000000uLL;
                vector_32 = (Vec128)AT(uint64, browser_view_shared_block, 416);
                vector_31.m128d_f64[0] = 8.0 * AT(double, browser_view_shared_block, 432);
                vector_32.m128d_f64[0] = vector_32.m128d_f64[0] - current_browser_view_shared_block_9[115];
                vector_29.m128d_f64[0] = current_browser_view_shared_block_9[114];
                vector_29.m128d_f64[1] = vector_29.m128d_f64[0];
                vector_33 = v_divpd(v_unpcklpd(vector_32, vector_31), vector_29);
                set_caption_number(current_phone_browser_state, row_label_object_5, "y", v_haddpd(vector_33, vector_33).m128d_f64[0]);
                set_caption_number(current_phone_browser_state, row_label_object_5, "scaleX",
                                   AT(double, browser_view_shared_block, 424) / current_browser_view_shared_block_9[110]);
                current_phone_browser_state_2 = current_phone_browser_state;
                LOW32(current_phone_browser_state) = current_browser_view_shared_block_11;
                LOW8(value_3) = set_caption_number(current_phone_browser_state_2, row_label_object_5, "scaleY",
                                                   AT(double, browser_view_shared_block, 432) / current_browser_view_shared_block_9[114]);
            }
            if ((uint32)current_phone_browser_state == 2 && browser_page_memory) {
                value_81 = 1;
                if (int_2f3068 == 2 && AT(uint32, flash_text_field, 2520)) {
                    value_82 = phone_browser_shared_data != 0;
                    value_81 = (phone_browser_shared_data != 0) + 1;
                } else {
                    LOW32(value_82) = 0;
                }
                if (value_81 != (uint32)phone_browser_long_31d728) {
                    LOW32(phone_browser_long_31d728) = value_81;
                    phone_browser_int_31d710 = -1;
                    LOW32(browser_drawn_page_key) = 0;
                    long_2fe5c8 = 0;
                    browser_last_shown_page = -1;
                    browser_last_cursor_x = -1082130432;
                    release_loader_pointer_state();
                    LOW32(pointer_x_4) = value_82;
                    text_6 = (uint8)value_82 ^ 1u;
                    value_83 = row_alpha_9;
                    set_caption_member(row_alpha_9, flash_text_field + 456, "visible", 2, text_6);
                    set_caption_member(value_83, flash_text_field + 648, "visible", 2, text_6);
                    row_label_object_6 = flash_text_field + 2056;
                    for (i1 = 0;; ++i1) {
                        value_84 = AT(uint32, flash_text_field, 2520);
                        if (!value_84 || i1 >= 2)
                            break;
                        set_caption_member(row_alpha_9, row_label_object_6, "visible", 2, 0);
                        row_label_object_6 += 48;
                    }
                    value_85 = LOW8(pointer_x_4);
                    if (value_84) {
                        value_86 = row_alpha_9;
                        set_caption_member(row_alpha_9, flash_text_field + 2152, "visible", 2, LOW8(pointer_x_4));
                        set_caption_member(value_86, flash_text_field + 2248, "visible", 2, value_85);
                    }
                    pointer_7 = phone_browser_pointer_23fb40;
                    value_87 = flash_text_field + 936;
                    if (value_85)
                        pointer_7 = (char **)&phone_browser_pointer_23fb20;
                    for (i2 = 0; i2 != 864; i2 += 216) {
                        append_string_2 =
                            append_string(buffer_1, "<p align=\"center\"><font face=\"$font15\" size=\"26\" color=\"#3C4043\">");
                        text_7 = translate_text(*pointer_7);
                        append_string_3 = append_string(append_string_2, text_7);
                        append_string(append_string_3, "</font></p>");
                        set_caption_text_box(row_alpha_9, value_87, buffer_1, (double)(int)i2, 1458.0, 216.0);
                        ++pointer_7;
                        value_87 += 48;
                    }
                    flash_text_field = value_155;
                    LOW8(value_82) = LOW8(pointer_x_4);
                }
                if ((uint8)value_82 || browser_page_request_number == HIGH32(browser_text_overlay_state) || !browser_page_request_number) {
                    vector_46.m128_i32[0] = 0;
                } else {
                    text_overlay_window = build_text_overlay_window(row_alpha_9, flash_text_field);
                    LOW8(text_overlay_window) = 1;
                    vector_46.m128_i32[0] = text_overlay_window;
                }
                if ((uint8)value_82) {
                    current_phone_browser_shared_data = phone_browser_shared_data;
                    value_88 = 0;
                    for (i3 = ((AT(uint32, phone_browser_shared_data, 4140) & 1) << 20) ^ 0x811C9DC5;; i3 = 16777619 * (value_89 ^ i3)) {
                        if (value_88 == 1023) {
                            value_89 = 0;
                        } else {
                            if (value_88 == 1024)
                                goto LABEL_270;
                            value_89 = *(uint8 *)(current_phone_browser_shared_data + value_88 + 4172);
                        }
                        *((uint8 *)&pointer_13 + value_88++) = value_89;
                    }
                }
                i3 = (browser_page_request_number ^ (-1640531527 * is_browser_page_loading)) + (browser_option_flags << 16);
            LABEL_270:
                if (i3 != phone_browser_int_31d710) {
                    phone_browser_int_31d710 = i3;
                    pointer_8 = (int64 **)&byte_2f30e4;
                    text_1 = (char *)&phone_browser_data_2f30e8;
                    pointer_9 = &phone_browser_data_2f30e9;
                    text_13 = buffer_1;
                    *(uint64 *)&wide_3 = buffer_2;
                    *((uint64 *)&wide_3 + 1) = 0;
                    if ((uint8)value_82) {
                        pointer_8 = &pointer_13;
                        text_1 = (char *)&pointer_13 + 4;
                    }
                    value_90 = *(uint8 *)pointer_8;
                    if ((uint8)value_82)
                        pointer_9 = (char *)&pointer_13 + 5;
                    value_91 = *text_1;
                    value_92 = 0;
                    value_93 = value_91 ^ 0x73;
                    value_94 = *pointer_9 ^ 0x3A;
                    value_60 = value_91 == 58;
                    value_95 = 7;
                    if (!value_60)
                        value_95 = 0;
                    if (value_90 != 104)
                        value_95 = 0;
                    value_96 = 8;
                    if (value_93 | value_94)
                        value_96 = value_95;
                    if (value_90 != 104)
                        value_96 = value_95;
                    value_97 = (int64)pointer_8 + value_96;
                    do {
                        value_98 = value_92 + 1;
                        if (!AT(uint8, value_97, value_92))
                            break;
                        value_9 = value_92++ < 0x78;
                    } while (value_9);
                    value_99 = value_98 - 1;
                    if (!(uint8)value_82 && (browser_option_flags & 4) != 0) {
                        append_to_bounded_buffer(&text_13, "<font face=\"$font14\" size=\"32\" color=\"#1A73E8\">");
                        text_8 = translate_text("Reader");
                        append_to_bounded_buffer(&text_13, text_8);
                        append_to_bounded_buffer(&text_13, " </font>");
                    }
                    append_to_bounded_buffer(&text_13, "<font face=\"$font15\" size=\"32\" color=\"#202124\">");
                    append_escaped_html(&text_13, value_97, value_99);
                    append_to_bounded_buffer(&text_13, "</font>");
                    value_100 = row_alpha_9;
                    *text_13 = 0;
                    set_caption_text_box(value_100, flash_text_field + 888, buffer_1, 64.0, 88.0, 680.0);
                    text_9 = 0;
                    if (!(uint8)value_82)
                        LOW8(text_9) = is_browser_page_loading != 0;
                    set_caption_member(row_alpha_9, flash_text_field + 744, "visible", 2, text_9);
                }
                if ((uint8)value_82) {
                    current_phone_browser_shared_data_2 = phone_browser_shared_data;
                    value_101 = HIGH32(browser_drawn_page_key);
                    value_102 = long_2fe5c8;
                    value_103 = AT(uint32, phone_browser_shared_data, 4120);
                    current_browser_cursor_picture = browser_cursor_picture;
                    LOW32(pointer_15) = 0;
                    value_104 = phone_browser_shared_data + 4096;
                    value_105 = value_103 != 0 && (value_103 & 1) == 0;
                    if (value_105 && browser_cursor_picture != 0 && value_103 != AT(uint32, phone_browser_shared_data, 24)) {
                        value_106 = AT(uint32, phone_browser_shared_data, 16);
                        vector_46.m128_i32[0] = value_103;
                        is_valid_picture_header_2 = is_valid_picture_header(phone_browser_shared_data + 4096, value_106);
                        value_103 = vector_46.m128_i32[0];
                        value_104 = current_phone_browser_shared_data_2 + 4096;
                        if (is_valid_picture_header_2) {
                            value_107 = AT(uint16, current_phone_browser_shared_data_2, 4124);
                            value_108 = AT(uint16, current_phone_browser_shared_data_2, 4126);
                            LOW32(pointer_x_4) = AT(uint32, current_phone_browser_shared_data_2, 4128);
                            vector_45.m128_u64[0] =
                                get_texture_data_buffer(current_browser_cursor_picture, value_107, value_108, (uint32 *)&pointer_15);
                            if (vector_45.m128_u64[0]) {
                                value_109 = (int)pointer_15;
                                value_110 = current_phone_browser_shared_data_2 + 0x2000;
                                vector_44.m128_u64[0] = current_phone_browser_shared_data_2;
                                value_111 = value_108;
                                value_112 = (uint32)(4 * value_107);
                                value_113 = 0;
                                value_114 = 0;
                                current_browser_view_shared_block_11 = value_110;
                                while (1) {
                                    value_9 = value_111-- == 0;
                                    if (value_9)
                                        break;
                                    memcpy((uint128 *)(vector_45.m128_u64[0] + value_113),
                                           (char *)(current_browser_view_shared_block_11 + value_114), value_112);
                                    value_114 += LOW32(pointer_x_4);
                                    value_113 += value_109;
                                }
                                current_phone_browser_shared_data_2 = vector_44.m128_u64[0];
                                value_131 = value_155;
                                if (*(uint32 *)(vector_44.m128_u64[0] + 4120) == vector_46.m128_i32[0])
                                    *(uint32 *)(vector_44.m128_u64[0] + 24) = vector_46.m128_i32[0];
                            } else {
                                write_log_line("phone: frame texture gone or %ux%u: new image", value_107, value_108);
                                release_loader_pointer_state();
                                value_131 = value_155;
                            }
                            goto LABEL_364;
                        }
                    }
                    value_129 = 48 * (value_101 ^ 1);
                    row_label_object_7 = value_155 + value_129 + 2056;
                    if ((uint32)browser_drawn_page_key != 0 && value_102 != 0) {
                        if (AT(uint64, value_102, 16)) {
                            vector_44.m128_u64[0] = current_phone_browser_shared_data_2;
                            pointer_11 = *(int **)(value_102 + 56);
                            value_130 = row_alpha_9;
                            value_131 = value_155;
                            set_caption_number(row_alpha_9, value_155 + value_129 + 2056, "scaleX", 864.0 / (double)(uint32)*pointer_11);
                            set_caption_number(value_130, row_label_object_7, "scaleY", 1200.0 / (double)(uint32)pointer_11[1]);
                            set_caption_number(value_130, row_label_object_7, "alpha", 1.0);
                            set_caption_member(value_130, value_131 + 2056 + 48LL * HIGH32(browser_drawn_page_key), "visible", 2, 0);
                            BYTE4(browser_drawn_page_key) ^= 1u;
                            LOW32(browser_drawn_page_key) = 0;
                            long_2fe5c8 = 0;
                            release_loader_pointer_state();
                            atomic_increment((volatile int32 *)(value_102 + 8));
                            browser_cursor_picture = value_102;
                            texture_data_buffer = get_texture_data_buffer(value_102, *pointer_11, pointer_11[1], (uint32 *)&pointer_15);
                            value_132 = 0;
                            if (texture_data_buffer)
                                value_132 = (int)pointer_15;
                            write_log_line("phone: frame image %x kept, texture pitch %u", value_102, value_132);
                            current_phone_browser_shared_data_2 = vector_44.m128_u64[0];
                            goto LABEL_364;
                        }
                    LABEL_352:
                        value_131 = value_155;
                        if ((uint32)(menu_frame_counter - phone_browser_int_2fe5b4) >= 0x79) {
                            write_log_line("phone: engine frame %u not shown (image %x)", browser_drawn_page_key, value_102);
                            set_caption_member(row_alpha_9, row_label_object_7, "visible", 2, 0);
                            LOW32(browser_drawn_page_key) = 0;
                            long_2fe5c8 = 0;
                            AT(uint32, current_phone_browser_shared_data_2, 24) = 0;
                        }
                    } else {
                        if ((uint32)browser_drawn_page_key)
                            goto LABEL_352;
                        value_60 = !value_105;
                        value_131 = value_155;
                        if (!value_60 && value_103 != AT(uint32, current_phone_browser_shared_data_2, 24) &&
                            is_valid_picture_header(value_104, AT(uint32, current_phone_browser_shared_data_2, 16))) {
                            value_134 = phone_browser_int_2fe5a8 % 0xF423Fu;
                            phone_browser_int_2fe5a8 = value_134 + 1;
                            phone_browser_int_2fe5b4 = menu_frame_counter;
                            long_2fe5c8 = 0;
                            LOW32(browser_drawn_page_key) = value_134 + 1;
                            append_string_4 = append_string(buffer_1, "img://0/");
                            append_number_2 = append_number(append_string_4, value_134 + 1939000001);
                            append_string(append_number_2, data_265828);
                            row_alpha_8 = row_alpha_9;
                            set_caption_member(row_alpha_9, value_131 + 840, "url", 6, buffer_1);
                            set_caption_number(row_alpha_8, row_label_object_7, "alpha", 0.02);
                            set_caption_member(row_alpha_8, row_label_object_7, "visible", 2, 1);
                            invoke_flash_method(row_alpha_8, row_label_object_7, "load", value_131 + 840, 1u);
                        }
                    }
                LABEL_364:
                    *(float *)&pointer_x_4 = (float)(uint16)get_pointer_x_from_loader();
                    pointer_y = get_pointer_y_from_loader();
                    amount_22 = (float)(*(float *)&browser_cursor_x * 864.0) / *(float *)&pointer_x_4;
                    if (amount_22 != *(float *)&browser_last_cursor_x ||
                        (float)((float)((float)(*(float *)&browser_cursor_y * 1200.0) / (float)pointer_y) + 176.0) !=
                            *(float *)&browser_last_cursor_y) {
                        value_135 = row_alpha_9;
                        *(float *)&browser_last_cursor_x = (float)(*(float *)&browser_cursor_x * 864.0) / *(float *)&pointer_x_4;
                        *(float *)&browser_last_cursor_y =
                            (float)((float)(*(float *)&browser_cursor_y * 1200.0) / (float)pointer_y) + 176.0;
                        *(float *)&pointer_x_4 = *(float *)&browser_last_cursor_y;
                        set_caption_number(row_alpha_9, value_131 + 2152, "x", amount_22);
                        set_caption_number(value_135, value_131 + 2152, "y", *(float *)&pointer_x_4);
                    }
                    LOW32(value_3) = AT(uint32, current_phone_browser_shared_data_2, 4148);
                    if (AT(uint32, current_phone_browser_shared_data_2, 4144) <= 0x3E8u)
                        value_136 = AT(uint32, current_phone_browser_shared_data_2, 4144) >> 3;
                    else
                        value_136 = 125;
                    LOW32(value_137) = AT(uint32, current_phone_browser_shared_data_2, 4140);
                    value_138 = (value_137 & 1) == 0 ? -1 : value_136;
                    if ((uint32)browser_last_shown_page != ((uint32)value_3 == 1)) {
                        LOW32(browser_last_shown_page) = value_3 == 1;
                        for (i4 = 0; i4 != 14; ++i4) {
                            amount_23 = (double)phone_browser_data_2c5ca4[i4] * 1.5;
                            *(double *)&buffer_1[i4] = amount_23;
                            *(double *)&(&text_13)[i4] = 1.18 * amount_23 + phone_browser_data_240f80[(i4 & 1) == 0];
                        }
                        value_139 = 0xFFFFFF;
                        LOW32(pointer_x_4) = value_137;
                        value_137 = row_alpha_9;
                        if ((uint32)value_3 == 1)
                            value_139 = 1733608;
                        effect_shape_layer_2 = value_155 + 2200;
                        invoke_flash_method(row_alpha_9, value_155 + 2200, "clear", 0, 0);
                        fill_polygon(value_137, effect_shape_layer_2, 0.7, 0, &text_13, 7u);
                        value_140 = value_137;
                        LOW8(value_137) = LOW8(pointer_x_4);
                        LOW8(value_3) = fill_polygon(value_140, effect_shape_layer_2, 1.0, value_139, buffer_1, 7u);
                    }
                    if (value_138 != HIGH32(browser_last_shown_page)) {
                        HIGH32(browser_last_shown_page) = value_138;
                        value_141 = value_155 + 2296;
                        LOW8(value_3) = invoke_flash_method(row_alpha_9, value_155 + 2296, "clear", 0, 0);
                        if ((value_137 & 1) != 0) {
                            amount_19 = 170.0;
                            amount_18 = 6.0;
                            row_alpha_7 = row_alpha_9;
                            amount_21 = 0.0;
                            amount_17 = 0.0;
                            effect_shape_layer = value_141;
                            shifted_accent_color = 1733608;
                            amount_16 = (double)value_136 * 824.0 / 125.0 + 40.0;
                            amount_20 = 1.0;
                        LABEL_380:
                            LOW8(value_3) = draw_filled_round_rect(row_alpha_7, effect_shape_layer, amount_20, amount_21, amount_19,
                                                                   amount_16, amount_18, amount_17, shifted_accent_color);
                        }
                    }
                    return value_3;
                }
                if (is_browser_page_loading)
                    set_caption_number(row_alpha_9, flash_text_field + 744, "rotation",
                                       (double)(int)(45 * (menu_frame_counter % 0x18u / 3)));
                current_browser_view_shared_block_10 = atomic_exchange(&browser_pending_scroll_steps, 0);
                LOW32(value_154) = atomic_exchange(&browser_pending_zoom_steps, 0);
                LOW32(value_153) = atomic_exchange(&phone_browser_int_3035e0, 0);
                LOW32(amount_26) = atomic_exchange(&phone_browser_int_3035d4, 0);
                value_115 = browser_page_memory + 1105920;
                vector_44.m128_u64[0] = browser_page_memory + 1105952;
                LOW32(value_152) = browser_overlay_text_offset;
                amount_10 = *((float *)&browser_overlay_text_offset + 1);
                LOW32(row_label_object_10) = phone_browser_int_31d730;
                vector_45.m128_i32[0] = browser_overlay_item_count;
                *(uint64 *)&pointer_x_4 = browser_overlay_item_count;
                vector_43.m128_i32[0] = HIGH32(browser_overlay_text_offset);
                while (2) {
                    if (!current_browser_view_shared_block_10) {
                        vector_38 = vector_1;
                        wide_1 = (uint32)value_152;
                        *(float *)&wide_1 = *(float *)&value_152 + -1200.0;
                        vector_39 = (Vec128)(*(uint128 *)&PUT_DOWN(v_cmpltss((Vec128)0x44960000u, (Vec128)(uint32)value_152)) & wide_1);
                        vector_38.m128_f32[0] = (float)(1200.0 * (float)((float)(int)value_154 * 0.85000002)) +
                                                (float)((float)(int)value_153 + (float)(int)value_153);
                        amount_14 = vector_38.m128_f32[0] + amount_10;
                        vector_40 = vector_38;
                        vector_40.m128_f32[0] = amount_14;
                        vector_39.m128_i32[0] = minf(vector_39.m128_f32[0], amount_14);
                        LOW32(amount_15) = v_andnps(v_cmpltss(vector_40, (Vec128)0), vector_39).m128_u32[0];
                        *((float *)&browser_overlay_text_offset + 1) = amount_15;
                        if (phone_browser_int_31d730 < 0LL)
                            goto LABEL_334;
                        value_125 = 20LL * phone_browser_int_31d730;
                        if (amount_15 <= *(float *)(value_115 + value_125 + 16) &&
                            (value_126 = value_125 + value_115, AT(float, value_126, 12) <= amount_15 + 1200.0)) {
                            if (LOW32(amount_26)) {
                                if (is_browser_page_loading)
                                    goto LABEL_335;
                                int_2f3824 = AT(uint16, value_126, 2);
                                play_ui_sound(3);
                            }
                        } else {
                            phone_browser_int_31d730 = -1;
                        LABEL_334:
                            if (LOW32(amount_26)) {
                            LABEL_335:
                                text_10 = "A page is still loading";
                                if (!is_browser_page_loading)
                                    text_10 = "No link selected";
                                text_11 = translate_text(text_10);
                                show_refusal_message(text_11);
                            }
                        }
                        LOW8(value_3) = phone_browser_int_31d730 != (uint32)row_label_object_10;
                        if (((*((float *)&browser_overlay_text_offset + 1) != vector_43.m128_f32[0]) |
                             (uint8)((phone_browser_int_31d730 != (uint32)row_label_object_10) | vector_46.m128_i8[0])) == 1) {
                            row_alpha_5 = row_alpha_9;
                            invoke_flash_method(row_alpha_9, flash_text_field + 600, "clear", 0, 0);
                            if (phone_browser_int_31d730 >= 0LL) {
                                current_browser_page_memory = browser_page_memory;
                                value_127 = 20LL * phone_browser_int_31d730;
                                draw_filled_round_rect(row_alpha_5, flash_text_field + 600, 0.16, 0.0,
                                                       (float)(*(float *)((char *)0x10E00CLL + browser_page_memory + value_127) + -4.0),
                                                       816.0,
                                                       (float)((float)(*(float *)(browser_page_memory + value_127 + 1105936) -
                                                                       *(float *)((char *)0x10E00CLL + browser_page_memory + value_127)) +
                                                               8.0),
                                                       12.0, (uint32)phone_browser_int_31d71c);
                                draw_filled_round_rect(
                                    row_alpha_5, flash_text_field + 600, 0.9, 0.0,
                                    (float)(*(float *)((char *)0x10E00CLL + current_browser_page_memory + value_127) + -4.0), 6.0,
                                    (float)((float)(*(float *)(current_browser_page_memory + value_127 + 1105936) -
                                                    *(float *)((char *)0x10E00CLL + current_browser_page_memory + value_127)) +
                                            8.0),
                                    3.0, (uint32)phone_browser_int_31d71c);
                            }
                            buffer_1[0] = 0;
                            value_128 = 0;
                            *(double *)&buffer_1[1] = *((float *)&browser_overlay_text_offset + 1);
                            wide_2 = phone_browser_block_241400;
                            while (value_128 != 4) {
                                set_caption_number(row_alpha_9, flash_text_field + 504, *(int64 *)((char *)&pointer_23fb60 + value_128 * 8),
                                                   *(double *)&buffer_1[value_128]);
                                ++value_128;
                            }
                            row_alpha_6 = row_alpha_9;
                            set_flash_member(row_alpha_9, flash_text_field + 456, "scrollRect", flash_text_field + 504);
                            value_133 = flash_text_field + 696;
                            LOW8(value_3) = invoke_flash_method(row_alpha_6, value_133, "clear", 0, 0);
                            if (*(float *)&browser_overlay_text_offset > 1200.0) {
                                amount_16 = 6.0;
                                amount_17 = 3.0;
                                row_alpha_7 = row_alpha_6;
                                effect_shape_layer = value_133;
                                shifted_accent_color = 8423051;
                                amount_18 = max_double(80.0, 1440000.0 / *(float *)&browser_overlay_text_offset);
                                amount_19 = *((float *)&browser_overlay_text_offset + 1) /
                                                (*(float *)&browser_overlay_text_offset + -1200.0) * (1200.0 - amount_18) +
                                            176.0;
                                amount_20 = 0.7;
                                amount_21 = 852.0;
                                goto LABEL_380;
                            }
                        }
                        return value_3;
                    }
                    value_116 = current_browser_view_shared_block_10 > 0;
                    if (phone_browser_int_31d730 < 0) {
                        LOW32(current_browser_view_shared_block_11) = current_browser_view_shared_block_10;
                        value_117 = 0;
                        value_118 = vector_45.m128_i32[0];
                        while (value_117 < value_118) {
                            value_119 = (uint32)(value_118 + value_117) >> 1;
                            measure_item_text_span(row_alpha_9, value_155, (uint32)(value_118 + value_117) >> 1);
                            amount_10 = *((float *)&browser_overlay_text_offset + 1);
                            if (*(float *)(value_115 + 20 * value_119 + 16) > *((float *)&browser_overlay_text_offset + 1))
                                value_118 = (uint32)(value_118 + value_117) >> 1;
                            else
                                value_117 = value_119 + 1;
                        }
                        current_browser_view_shared_block_10 = current_browser_view_shared_block_11;
                        if ((int)current_browser_view_shared_block_11 <= 0) {
                            value_120 = value_117 - 1;
                            if (value_117 <= vector_45.m128_i32[0])
                                value_117 = vector_45.m128_i32[0];
                            pointer_10 = (float *)(vector_44.m128_u64[0] + 20LL * value_120);
                            value_121 = value_120 + 1LL;
                            --value_117;
                            while (value_121 < *(int64 *)&pointer_x_4) {
                                measure_item_text_span(row_alpha_9, value_155, value_121);
                                amount_10 = *((float *)&browser_overlay_text_offset + 1);
                                ++value_121;
                                value_124 = (float)(*((float *)&browser_overlay_text_offset + 1) + 1200.0) <= *pointer_10;
                                pointer_10 += 5;
                                if (value_124) {
                                    value_117 = value_121 - 2;
                                    break;
                                }
                            }
                            current_browser_view_shared_block_10 = current_browser_view_shared_block_11;
                        }
                    } else {
                        value_117 = phone_browser_int_31d730 + 2 * value_116 - 1;
                    }
                    value_122 = 2 * value_116 - 1;
                    flash_text_field = value_155;
                    if (value_117 >= 0 && value_117 < vector_45.m128_i32[0] &&
                        (measure_item_text_span(row_alpha_9, value_155, value_117),
                         amount_10 = *((float *)&browser_overlay_text_offset + 1), value_123 = 20LL * (uint32)value_117,
                         vector_34 = (Vec128) * (uint32 *)(value_115 + value_123 + 12),
                         (float)(*((float *)&browser_overlay_text_offset + 1) + 1800.0) > vector_34.m128_f32[0]) &&
                        (vector_35 = (Vec128) * (uint32 *)(value_115 + value_123 + 16),
                         vector_35.m128_f32[0] > (float)(*((float *)&browser_overlay_text_offset + 1) + -600.0))) {
                        amount_11 = vector_35.m128_f32[0];
                        phone_browser_int_31d730 = value_117;
                        amount_12 = *((float *)&browser_overlay_text_offset + 1) + 1200.0 + -48.0;
                        vector_35.m128_f32[0] = (float)(vector_35.m128_f32[0] + -1200.0) + 96.0;
                        value_124 = amount_11 <= amount_12;
                        if (amount_11 <= amount_12)
                            vector_35 = (Vec128)HIGH32(browser_overlay_text_offset);
                        vector_36 = vector_35;
                        vector_36.m128_f32[0] = vector_35.m128_f32[0] + 24.0;
                        vector_37 = vector_34;
                        vector_37.m128_f32[0] = vector_34.m128_f32[0] + -96.0;
                        LOW32(amount_13) = v_blendvps(vector_35, vector_37, v_cmpltss(vector_34, vector_36)).m128_u32[0];
                        if (value_124 && vector_36.m128_f32[0] <= vector_34.m128_f32[0])
                            goto LABEL_329;
                    } else {
                        amount_13 = (float)((float)((float)value_122 * 0.5) * 1200.0) + amount_10;
                    }
                    *((float *)&browser_overlay_text_offset + 1) = amount_13;
                LABEL_329:
                    current_browser_view_shared_block_10 -= value_122;
                    amount_10 = amount_13;
                    continue;
                }
            }
        }
    }
    return value_3;
}

// Builds an error, about or demo page in the page buffer.
int64 build_local_browser_page(int64 text_2, uint32 arg_1) {
    int64 current_browser_page_memory, value_1, i, result;
    int value_2;
    char value_3, value_4;
    uint32 *pointer_1;
    char *text_3;
    uint8 *text_4;
    char *text_5;
    uint8 *text_6;
    uint8 *text_7;
    uint8 *text_8;
    uint8 *text_9;
    uint8 *text_10;
    uint8 *text_11;
    uint8 *text_12;
    uint8 *text_13;
    uint8 *text_14;
    uint8 *text_15;
    uint8 *text_16;
    uint8 *text_17;
    uint8 *text_18;
    uint8 *text_19;
    uint8 *text_20;
    uint8 *text_21;
    uint8 *text_22;
    const char *text_23;
    uint8 *text_24;
    uint8 *text_25;
    uint8 *text_26;
    uint8 *text_27;
    const char *text_28;
    uint8 *text_29;
    uint8 *text_30;
    uint8 *utf8_string;
    uint8 *text_31;
    uint32 *current_browser_page_memory_2;
    uint8 buffer_1[1040];
    uint64 buffer_2[6];

    current_browser_page_memory = browser_page_memory;
    value_1 = 528;
    pointer_1 = (uint32 *)(browser_page_memory + 1048584);
    while (value_1) {
        *pointer_1++ = 0;
        --value_1;
    }
    AT(uint64, current_browser_page_memory, 0x100000) = 0x1434F4457LL;
    AT(uint32, current_browser_page_memory, 1048604) = 96;
    AT(uint32, current_browser_page_memory, 1048612) = 2016;
    AT(uint64, current_browser_page_memory, 1048620) = 0x84800000840LL;
    *(uint32 *)((char *)0x100040LL + current_browser_page_memory) = -1;
    AT(uint64, current_browser_page_memory, 1048632) = -1;
    append_page_string(data_265828, 1);
    if (arg_1) {
        text_3 = "This site can't be reached";
        if (arg_1 == -100)
            text_3 = "No connection";
        text_4 = translate_text(text_3);
        add_page_element(2, 0, text_4, 0);
        add_page_element(1, 1, (void *)text_2, 0);
        if (arg_1 == -100) {
            text_5 = "The browser needs the Leonida loader's helper: start the game with the Leonida loader.";
        } else if (arg_1 < 0xFFFFFFF6) {
            text_5 = "Something went wrong.";
        } else {
            text_5 = (char *)phone_browser_data_27c840 + phone_browser_data_27c840[~arg_1];
        }
        text_30 = translate_text(text_5);
        add_page_element(1, 0, text_30, 0);
        if (arg_1 == -5) {
            utf8_string = copy_utf8_string(buffer_1, buffer_2, "insecure:");
            copy_utf8_string(utf8_string, buffer_2, text_2);
            text_31 = translate_text("Open anyway (not secure)");
            add_page_element(1, 0, text_31, buffer_1);
        }
        value_3 = 1;
        value_4 = 16;
        text_29 = translate_text("Square: try again. Circle: back. L1: start page.");
        text_28 = 0;
        goto LABEL_26;
    }
    if (AT(uint8, text_2, 6) != 100) {
        add_page_element(11, 0, 0, 0);
        add_page_element(2, 0, "Web Broweser", 0);
        text_24 = translate_text("Triangle: type an address or search. Cross: open the selected link. Circle: back. Square: reload. L1: "
                                 "this page. R1: readable mode.");
        add_page_element(1, 0, text_24, 0);
        text_25 = translate_text("Bookmarks");
        add_page_element(3, 0, text_25, 0);
        for (i = 1; i != 13; i += 2)
            add_page_element(5, 0, phone_browser_pointer_225320[i - 1], (int64)phone_browser_pointer_225320[i]);
        text_27 = translate_text("Demo page (offline)");
        text_28 = "about:demo";
        value_3 = 5;
        value_4 = 0;
        text_29 = text_27;
    LABEL_26:
        add_page_element(value_3, value_4, text_29, text_28);
        goto LABEL_27;
    }
    buffer_2[0] = text_2;
    text_6 = translate_text("Demo page");
    value_2 = 0;
    add_page_element(2, 0, text_6, 0);
    add_page_element(11, 0, 0, "about:home");
    text_7 = translate_text("Plain text, ");
    add_page_element(1, 0, text_7, 0);
    text_8 = translate_text("bold");
    add_page_element(0, 1, text_8, 0);
    add_page_element(0, 0, ", ", 0);
    text_9 = translate_text("italic");
    add_page_element(0, 2, text_9, 0);
    add_page_element(0, 0, ", ", 0);
    text_10 = translate_text("underlined");
    add_page_element(0, 4, text_10, 0);
    add_page_element(0, 0, ", ", 0);
    add_page_element(0, 8, "code()", 0);
    text_11 = translate_text(" and ");
    add_page_element(0, 0, text_11, 0);
    text_12 = translate_text("a link back to the start page");
    add_page_element(0, 0, text_12, "about:home");
    text_13 = translate_text(" inside a sentence.");
    add_page_element(0, 0, text_13, 0);
    text_14 = translate_text("Lists");
    add_page_element(3, 0, text_14, 0);
    text_15 = translate_text("A bullet item");
    add_page_element(5, 0, text_15, 0);
    text_16 = translate_text("Linked item: example.com");
    add_page_element(5, 0, text_16, "http://example.com/");
    text_17 = translate_text("1. A numbered item");
    add_page_element(6, 0, text_17, 0);
    text_18 = translate_text("2. Another one");
    add_page_element(6, 0, text_18, 0);
    text_19 = translate_text("Pre-formatted and quote");
    add_page_element(4, 0, text_19, 0);
    add_page_element(7, 0, "int main(void) {", 0);
    add_page_element(10, 0, "    return 0;", 0);
    add_page_element(10, 0, "}", 0);
    text_20 = translate_text("A quoted paragraph, drawn in grey.");
    add_page_element(8, 0, text_20, 0);
    add_page_element(9, 0, 0, 0);
    while (value_2 != 12) {
        text_21 = translate_text("Leonida Web draws the page as styled text, pictures and links in the phone. ");
        add_page_element(1, 0, text_21, 0);
        text_22 = translate_text("Up and Down go from link to link, Left and Right turn a page, the left stick scrolls. ");
        add_page_element(0, 0, text_22, 0);
        text_23 = "about:demo";
        if ((value_2 & 1) == 0)
            text_23 = "about:home";
        add_page_element(0, 0, "Link", text_23);
        ++value_2;
    }
    text_26 = translate_text("End of the demo page.");
    add_page_element(1, 16, text_26, 0);
    text_2 = buffer_2[0];
LABEL_27:
    current_browser_page_memory_2 = (uint32 *)browser_page_memory;
    current_browser_page_memory_2[262148] = append_page_string((char *)text_2, 1);
    current_browser_page_memory_2[262146] = current_browser_page_memory_2[262157] + 2120;
    result = is_page_data_valid((uint32 *)(browser_page_memory + 0x100000), 0x2000u);
    if (!(uint32)result)
        result = write_log_line("phone: own page invalid");
    is_local_page_built = 1;
    ++browser_page_request_number;
    return result;
}

// Appends a text or link element to the page being built.
uint64 add_page_element(char arg_1, char arg_2, void *pointer_1, int64 text) {
    int64 current_browser_page_memory, current_browser_page_memory_2, value_1;
    uint64 result;
    int append_page_string_2;
    char *text_1;
    char *text_2;

    current_browser_page_memory = browser_page_memory;
    result = AT(uint32, browser_page_memory, 1048600);
    if (result <= 0x77) {
        current_browser_page_memory_2 = browser_page_memory;
        text_1 = (char *)0x100060LL + 16 * result + browser_page_memory;
        AT(uint32, browser_page_memory, 1048600) = result + 1;
        text_1[14] = arg_1;
        text_1[15] = arg_2;
        *((uint32 *)text_1 + 2) = -1;
        if (text) {
            current_browser_page_memory_2 = current_browser_page_memory;
            if (*(uint32 *)((char *)0x100020LL + current_browser_page_memory) <= 0x17u) {
                append_page_string_2 = append_page_string((char *)text, 1);
                value_1 = *(uint32 *)((char *)0x100020LL + current_browser_page_memory);
                current_browser_page_memory_2 = browser_page_memory;
                *(uint32 *)((char *)0x100020LL + current_browser_page_memory) = value_1 + 1;
                *(uint32 *)(current_browser_page_memory_2 + 4 * value_1 + 1050592) = append_page_string_2;
                *((uint16 *)text_1 + 6) = *(uint16 *)((char *)0x100020LL + current_browser_page_memory);
            }
        }
        if (arg_1 == 11) {
            result = -4286578560LL;
            *(uint64 *)((char *)0x100840LL + current_browser_page_memory_2) = -4286578560LL;
            *(uint32 *)text_1 = 0;
            AT(uint32, current_browser_page_memory, 1048616) = 1;
        } else {
            text_2 = (char *)&data_265828;
            if (pointer_1)
                text_2 = (char *)pointer_1;
            result = append_page_string(text_2, 0);
            *(uint32 *)text_1 = result;
            *((uint32 *)text_1 + 1) = AT(uint32, current_browser_page_memory, 1048628) - result;
        }
    }
    return result;
}

// Appends a string to the page's text pool and returns its offset.
int64 append_page_string(char *text, int arg_1) {
    int64 current_browser_page_memory, result, value_3;
    uint32 value_1;
    char value_2;

    current_browser_page_memory = browser_page_memory;
    result = AT(uint32, browser_page_memory, 1048628);
    value_1 = AT(uint32, browser_page_memory, 1048628);
    while (1) {
        value_2 = *text;
        value_3 = value_1;
        if (!*text || value_1 + 2120 > 0x1FFD)
            break;
        ++value_1;
        ++text;
        AT(uint32, current_browser_page_memory, 1048628) = value_1;
        *(uint8 *)(current_browser_page_memory + value_3 + 1050696) = value_2;
    }
    if (arg_1) {
        AT(uint32, current_browser_page_memory, 1048628) = value_1 + 1;
        *(uint8 *)(current_browser_page_memory + value_1 + 1050696) = 0;
    }
    return result;
}

// Validates the header and offsets of a page buffer.
int64 is_page_data_valid(uint32 *pointer_1, uint32 arg_1) {
    int64 result;
    uint64 value_1, value_2, value_3, value_4, value_5, value_6, j;
    int64 value_7, value_8, value_9, value_10, i, value_12, value_13, value_15, value_16;
    char value_11;
    int value_14;
    char *text_1;
    char *text_2;
    char *text_3;

    result = 0;
    if (arg_1 >= 0x48 && *pointer_1 == 1129268311 && pointer_1[1] == 1) {
        value_1 = (uint32)pointer_1[2];
        if ((uint32)value_1 <= arg_1 && (uint32)value_1 >= 0x48) {
            value_2 = (uint32)pointer_1[6];
            if (value_2 <= 0x1770) {
                value_3 = (uint32)pointer_1[8];
                if (value_3 <= 0x258) {
                    value_4 = (uint32)pointer_1[10];
                    if (value_4 <= 8) {
                        value_5 = (uint32)pointer_1[13];
                        value_6 = value_5 + (uint32)pointer_1[12];
                        if (value_6 <= value_1) {
                            value_7 = (uint32)pointer_1[7];
                            if ((value_7 & 3) == 0) {
                                value_8 = (uint32)pointer_1[9];
                                if ((value_8 & 3) == 0) {
                                    value_9 = (uint32)pointer_1[11];
                                    if ((value_9 & 3) == 0) {
                                        value_10 = 16 * value_2;
                                        if (value_7 + value_10 <= value_1 && value_8 + 4 * value_3 <= value_1 &&
                                            value_9 + 8 * value_4 <= value_1 && pointer_1[4] < (uint32)value_5 &&
                                            pointer_1[5] < (uint32)value_5 && !*((uint8 *)pointer_1 + value_6 - 1)) {
                                            text_1 = (char *)pointer_1 + value_7 + 14;
                                            for (i = 0; value_10 != i; i += 16) {
                                                value_11 = text_1[i];
                                                result = 0;
                                                if ((uint8)value_11 > 0xBu || *(uint16 *)&text_1[i - 2] > (uint16)value_3)
                                                    return result;
                                                value_12 = *(uint32 *)&text_1[i - 14];
                                                if (value_11 == 11) {
                                                    if ((uint32)value_12 >= (uint32)value_4)
                                                        return result;
                                                } else if (value_12 + (uint64) * (uint32 *)&text_1[i - 10] > value_5) {
                                                    return result;
                                                }
                                            }
                                            text_2 = (char *)pointer_1 + value_8;
                                            value_13 = 0;
                                            while (value_3 != value_13) {
                                                if (*(uint32 *)&text_2[4 * value_13++] >= (uint32)value_5)
                                                    return 0;
                                            }
                                            text_3 = (char *)pointer_1 + value_9 + 4;
                                            for (j = 0; value_4 != j; ++j) {
                                                value_14 = *(uint16 *)((char *)&pointer_1[2 * j] + value_9);
                                                if (!*(uint16 *)((char *)&pointer_1[2 * j] + value_9))
                                                    break;
                                                if ((uint16)value_14 > 0x200u)
                                                    break;
                                                value_15 = *(uint16 *)&text_3[8 * j - 2];
                                                if ((uint16)(value_15 - 513) < 0xFE00u)
                                                    break;
                                                value_16 = *(uint32 *)&text_3[8 * j];
                                                if (value_16 != 0xFFFFFFFFLL &&
                                                    ((value_16 & 3) != 0 || value_16 + value_15 * (uint64)(uint32)(4 * value_14) > value_1))
                                                    break;
                                            }
                                            return j >= value_4;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

// Returns the current page buffer and its size.
int64 get_page_buffer(int *pointer_1) {
    int value_1;

    value_1 = 0x2000;
    if (!is_local_page_built)
        value_1 = 0x100000;
    *pointer_1 = value_1;
    if (browser_page_memory)
        return ((uint8)(is_local_page_built != 0) << 20) + browser_page_memory;
    else
        return 0;
}

// Probably: builds HTML and styled text for a delivered page with fonts and links.
int64 build_text_overlay_window(int64 arg_1, int64 arg_2) {
    int128 wide_1;
    int current_browser_page_request_number, value_2, value_3, value_4, value_5, value_8, value_10, value_11, value_12, value_13, value_19,
        value_20, value_22, value_28;
    int value_29, value_32, value_38, value_39, i;
    int64 result, row_alpha, value_21, value_26, value_27, row_label_object, value_30, row_label_object_2, value_31, text_7,
        row_label_object_3, value_35, value_36, value_37;
    int64 row_alpha_2, effect_shape_layer, value_40, effect_shape_layer_2, row_alpha_3, effect_shape_layer_3, shifted_accent_color_2,
        value_41, value_42, row_label_object_4, row_label_object_5, value_44, value_45, value_46;
    int64 value_47, row_label_object_6, value_48, text_11, value_51, value_52, value_53, value_54, value_55, value_56, row_alpha_4;
    uint32 value_1, shifted_accent_color, value_16, value_23, value_33, value_49, value_50, current_browser_page_request_number_2;
    Vec128 vector_1, vector_2, vector_3;
    uint64 value_6, value_7, value_9, value_43, value_57;
    char value_14, value_15, value_17, value_18;
    uint16 value_24;
    bool value_25;
    double flash_number_member, flash_number_member_2, amount_2, amount_3, amount_4, amount_5, amount_6, amount_7, amount_8, amount_9,
        amount_11, amount_12, amount_13, amount_14;
    double amount_15;
    float amount_1, amount_10;
    int16 value_34;
    uint32 *pointer_1;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text;
    char *text_4;
    char *text_5;
    uint32 *pointer_2;
    char *text_6;
    uint8 *append_string_2;
    uint8 *append_number_2;
    char *text_8;
    double buffer_1[6];
    uint8 *text_9;
    char *text_10;
    char *text_12;
    uint32 *pointer_3;

    value_56 = arg_2;
    current_browser_page_request_number = browser_page_request_number;
    result = get_page_buffer((int *)&value_49);
    HIGH32(browser_text_overlay_state) = current_browser_page_request_number;
    browser_overlay_item_count = 0;
    phone_browser_int_31d730 = -1;
    browser_overlay_text_offset = 0;
    if (!result ||
        (pointer_3 = (uint32 *)result, result = is_page_data_valid((uint32 *)result, value_49), pointer_1 = pointer_3, !(uint32)result)) {
        browser_page_built_number = current_browser_page_request_number;
        return result;
    }
    value_1 = pointer_3[14];
    value_2 = pointer_3[15];
    value_3 = pointer_3[16];
    current_browser_page_request_number_2 = current_browser_page_request_number;
    shifted_accent_color = 0xFFFFFF;
    value_4 = 2105636;
    row_alpha_4 = arg_1;
    if (value_1 != -1)
        shifted_accent_color = value_1;
    if (value_2 != -1)
        value_4 = value_2;
    value_5 = 1707435;
    if (value_3 != -1)
        value_5 = value_3;
    value_50 = value_4;
    phone_browser_int_31d71c = value_5;
    if (shifted_accent_color != phone_browser_int_31d718) {
        row_alpha_2 = row_alpha_4;
        phone_browser_int_31d718 = shifted_accent_color;
        amount_4 = 0.0;
        effect_shape_layer = value_56 + 408;
        invoke_flash_method(row_alpha_4, value_56 + 408, "clear", 0, 0);
        draw_filled_round_rect(row_alpha_2, effect_shape_layer, 1.0, 0.0, 176.0, 864.0, 1200.0, 0.0, shifted_accent_color);
        draw_filled_round_rect(row_alpha_2, effect_shape_layer, 1.0, 0.0, 0.0, 864.0, 176.0, 0.0, 0xFFFFFF);
        draw_filled_round_rect(row_alpha_2, effect_shape_layer, 1.0, 24.0, 64.0, 816.0, 96.0, 48.0, 15856628);
        draw_filled_round_rect(row_alpha_2, effect_shape_layer, 1.0, 0.0, 174.0, 864.0, 2.0, 0.0, 14343392);
        draw_filled_round_rect(row_alpha_2, effect_shape_layer, 1.0, 0.0, 1376.0, 864.0, 160.0, 0.0, 15856628);
        amount_14 = *(double *)&effect_shape_layer;
        draw_filled_round_rect(row_alpha_2, effect_shape_layer, 1.0, 0.0, 1376.0, 864.0, 2.0, 0.0, 14343392);
        pointer_1 = pointer_3;
        for (i = 124;; i += 216) {
            if (i == 988)
                goto LABEL_10;
            buffer_1[0] = (double)(i - 16);
            buffer_1[1] = 1411.0;
            buffer_1[2] = (double)i;
            amount_11 = buffer_1[0];
            buffer_1[3] = 1438.0;
            value_53 = 0x4096280000000000LL;
            buffer_1[4] = (double)(i - 32);
            buffer_1[5] = 1438.0;
            amount_12 = (double)(i - 6);
            value_54 = 0x4096680000000000LL;
            amount_13 = (double)(i - 26);
            value_55 = 0x4096680000000000LL;
            if (LOW32(amount_4) == 2)
                break;
            if (LOW32(amount_4) == 1) {
                amount_5 = 1411.0;
                amount_6 = 44.0;
                amount_7 = 30.0;
                amount_8 = 8.0;
                row_alpha_3 = row_alpha_4;
                effect_shape_layer_3 = *(uint64 *)&amount_14;
                shifted_accent_color_2 = 6251368;
                amount_9 = (double)(i - 38);
            LABEL_87:
                draw_filled_round_rect(row_alpha_3, effect_shape_layer_3, 1.0, amount_9, amount_5, amount_6, amount_7, amount_8,
                                       shifted_accent_color_2);
                goto LABEL_89;
            }
            value_40 = row_alpha_4;
            effect_shape_layer_2 = *(uint64 *)&amount_14;
            if (LOW32(amount_4)) {
                amount_15 = amount_4;
                fill_polygon(row_alpha_4, *(int64 *)&amount_14, 1.0, 6251368, buffer_1, 3u);
                LOW32(amount_4) = LOW32(amount_15);
                fill_polygon(value_40, effect_shape_layer_2, 1.0, 15856628, &amount_11, 3u);
            } else {
                amount_15 = (double)(i - 16);
                draw_overlay_circle(row_alpha_4, *(int64 *)&amount_14, 1.0, amount_15, 1426.0, 16.0, 6251368);
                draw_overlay_circle(value_40, effect_shape_layer_2, 1.0, amount_15, 1426.0, 11.0, 15856628);
            }
        LABEL_89:
            pointer_1 = pointer_3;
            *(uint64 *)&amount_4 = (uint32)(LOW32(amount_4) + 1);
        }
        value_41 = row_alpha_4;
        value_42 = *(uint64 *)&amount_14;
        draw_filled_round_rect(row_alpha_4, *(int64 *)&amount_14, 1.0, (double)(i - 30), 1412.0, 28.0, 28.0, 2.0, 6251368);
        amount_6 = 18.0;
        amount_5 = 1417.0;
        row_alpha_3 = value_41;
        effect_shape_layer_3 = value_42;
        shifted_accent_color_2 = 15856628;
        amount_9 = (double)(i - 25);
        amount_7 = 18.0;
        amount_8 = 1.0;
        goto LABEL_87;
    }
LABEL_10:
    vector_1 = (Vec128)0x4030000000000000uLL;
    text_1 = (char *)pointer_1 + pointer_1[7];
    text_2 = (char *)pointer_1 + pointer_1[11];
    value_44 = browser_page_memory + 1089472;
    value_52 = browser_page_memory + 1105920;
    text_9 = (uint8 *)(browser_page_memory + 1056768);
    value_45 = value_56 + 1176;
    row_label_object_6 = value_56 + 840;
    value_46 = value_56 + 1608;
    value_47 = (uint32)(uint16)(16 * current_browser_page_request_number_2) + 1938000000;
    value_6 = 9;
    row_alpha = row_alpha_4;
    value_7 = 0;
    value_57 = 0;
    value_48 = 9;
    text_12 = text_1;
    text_10 = text_2;
    while (value_7 != 9) {
        value_8 = 0;
        amount_11 = *(double *)&text_9;
        value_53 = value_44;
        amount_12 = 0.0;
        value_9 = (uint32)value_57;
        LOW32(amount_15) = -1;
        value_10 = 1;
        vector_3 = vector_1;
        amount_14 = *(double *)&value_7;
        while (value_9 < pointer_1[6]) {
            value_11 = (uint8)text_1[16 * value_9 + 14];
            if (value_7 < 8 && value_11 == 11)
                break;
            if (value_11 == 11) {
                value_12 = value_8;
                value_11 = value_10;
                goto LABEL_63;
            }
            text_3 = &text_1[16 * value_9];
            if (text_3[14]) {
                text = "<br>";
                value_13 = 1;
                if (value_11 != 10) {
                    if ((uint8)(value_11 - 5) >= 2u && HIGH32(amount_12) &&
                        (value_11 != 7 || text_12[16 * (uint32)(value_9 - 1) + 14] != 7)) {
                        start_html_paragraph(&amount_11);
                        append_to_bounded_buffer(&amount_11, "<font size=\"10\"> </font>");
                        ++LOW32(amount_12);
                    }
                    start_html_paragraph(&amount_11);
                    value_14 = text_3[14];
                    if (value_14 == 5) {
                        append_to_bounded_buffer(&amount_11, aFontFaceFont15_2);
                        LOW32(amount_12) += 5;
                        value_14 = text_3[14];
                    }
                    value_8 = 0;
                    text = "<font face=\"$font15\" size=\"20\" color=\"#DADCE0\">________________________________________</font>";
                    value_13 = 40;
                    value_10 = value_11;
                    value_7 = *(uint64 *)&amount_14;
                    LOW32(amount_15) = -1;
                    if (value_14 != 9)
                        goto LABEL_29;
                }
                append_to_bounded_buffer(&amount_11, text);
                value_7 = *(uint64 *)&amount_14;
                LOW32(amount_12) += value_13;
                value_8 = 0;
                LOW32(amount_15) = -1;
            }
            value_11 = value_10;
        LABEL_29:
            if (*((uint32 *)text_3 + 1)) {
                value_15 = text_3[15];
                text_4 = "<font face=\"$font15\"";
                value_57 = value_9;
                LOW32(value_51) = value_8;
                if ((uint32)(value_11 - 2) < 3)
                    text_4 = "<font face=\"$font14\"";
                if ((value_15 & 1) != 0)
                    text_4 = "<font face=\"$font14\"";
                if (*((uint16 *)text_3 + 6)) {
                    value_16 = phone_browser_int_31d71c;
                } else {
                    value_16 = *((uint32 *)text_3 + 2);
                    if (value_16 == -1) {
                        value_16 = 6251368;
                        if (value_11 != 8 && (value_15 & 2) == 0)
                            value_16 = value_50;
                    }
                }
                value_17 = ((uint8)(value_15 & 8) >> 3) | (value_11 == 7);
                if ((value_15 & 8) != 0 || value_11 == 7)
                    text_4 = "<font face=\"$font17\"";
                append_to_bounded_buffer(&amount_11, text_4);
                append_to_bounded_buffer(&amount_11, " size=\"");
                value_18 = text_3[15];
                value_19 = 0;
                if (value_17 & 1 | ((value_18 & 0x10) != 0)) {
                    LOW8(value_19) = (value_18 & 0x10) == 0;
                    value_20 = 2 * value_19 + 24;
                } else {
                    value_20 = phone_browser_data_2c5c98[value_11];
                }
                amount_11 = AS_DOUBLE(append_number(*(uint8 **)&amount_11, value_20));
                append_to_bounded_buffer(&amount_11, "\" color=\"");
                text_11 = 35;
                value_21 = 1;
                value_22 = 20;
                while (value_21 != 7) {
                    value_23 = value_16 >> value_22;
                    value_22 -= 4;
                    *((uint8 *)&text_11 + value_21++) = a0123456789abcd_1[value_23 & 0xF];
                }
                HIGH8(text_11) = 0;
                append_to_bounded_buffer(&amount_11, (char *)&text_11);
                text_5 = "\"><u>";
                if ((text_3[15] & 4) == 0) {
                    text_5 = "\"><u>";
                    if (!*((uint16 *)text_3 + 6))
                        text_5 = "\">";
                }
                append_to_bounded_buffer(&amount_11, text_5);
                value_24 = *((uint16 *)text_3 + 6);
                value_12 = value_24;
                if ((uint32)value_51 == value_24) {
                    pointer_2 = pointer_3;
                    value_25 = LOW_INT32(amount_15) >= 0;
                } else {
                    pointer_2 = pointer_3;
                    if ((uint32)browser_overlay_item_count < 0x384 && value_24 != 0) {
                        LOW32(amount_15) = browser_overlay_item_count;
                        value_26 = value_52;
                        value_25 = 1;
                        value_27 = 20LL * (uint32)browser_overlay_item_count++;
                        value_28 = LOW32(amount_12);
                        AT(uint16, value_52, value_27) = LOW16(amount_14);
                        *(uint16 *)(value_26 + value_27 + 2) = value_24;
                        *(uint32 *)(value_26 + value_27 + 4) = value_28;
                        *(uint32 *)(value_26 + value_27 + 8) = value_28;
                        *(uint64 *)(value_26 + value_27 + 12) = 0xBF800000BF800000LL;
                        value_12 = *((uint16 *)text_3 + 6);
                    } else {
                        value_25 = 0;
                        LOW32(amount_15) = -1;
                    }
                }
                append_escaped_html(&amount_11, (int64)pointer_2 + pointer_2[12] + *(uint32 *)text_3, *((uint32 *)text_3 + 1));
                if (value_25)
                    *(uint32 *)(value_52 + 20LL * LOW32(amount_15) + 8) = LOW32(amount_12);
                value_9 = value_57;
                text_6 = "</u></font>";
                if ((text_3[15] & 4) == 0) {
                    text_6 = "</u></font>";
                    if (!*((uint16 *)text_3 + 6))
                        text_6 = "</font>";
                }
                append_to_bounded_buffer(&amount_11, text_6);
                pointer_1 = pointer_3;
                text_1 = text_12;
                value_7 = *(uint64 *)&amount_14;
            } else {
                pointer_1 = pointer_3;
                text_1 = text_12;
                value_12 = value_8;
            }
        LABEL_63:
            ++value_9;
            value_8 = value_12;
            value_10 = value_11;
        }
        value_57 = value_9;
        if (HIGH32(amount_12)) {
            append_to_bounded_buffer(&amount_11, "</p>");
            value_7 = *(uint64 *)&amount_14;
            value_29 = HIGH32(amount_12);
        } else {
            value_29 = 0;
        }
        row_alpha = row_alpha_4;
        row_label_object = value_45 + 48 * value_7;
        **(uint8 **)&amount_11 = 0;
        set_caption_member(row_alpha, row_label_object, "htmlText", 6, text_9);
        if (value_29)
            flash_number_member = read_flash_number_member(row_alpha, row_label_object, "textHeight", (*(uint64 *)0x9200000800) + 16664LL);
        else
            flash_number_member = 0.0;
        amount_15 = flash_number_member;
        set_caption_number(row_alpha, row_label_object, "y", vector_3.m128d_f64[0]);
        set_caption_number(row_alpha, row_label_object, "height", amount_15 + 8.0);
        set_caption_member(row_alpha, row_label_object, "visible", 2, value_29);
        if ((uint32)phone_browser_int_31d720 <= 2) {
            flash_number_member_2 = read_flash_number_member(row_alpha, row_label_object, "length", (*(uint64 *)0x9200000800) + 16664LL);
            write_log_line("phone: field %u chars %u ours %u, height %d", LOW32(amount_14), flash_number_member_2, LOW32(amount_12),
                           (int)amount_15);
        }
        vector_1 = vector_3;
        value_30 = *(uint64 *)&amount_14;
        amount_1 = vector_3.m128d_f64[0];
        *((float *)&browser_text_overlay_state + *(uint64 *)&amount_14 + 11) = amount_1;
        amount_2 = 0.0;
        if (value_29)
            amount_2 = amount_15 + 12.0;
        vector_1.m128d_f64[0] = vector_1.m128d_f64[0] + amount_2;
        if (pointer_3[6] <= (uint32)value_57) {
            value_6 = (uint32)(value_30 + 1);
            value_48 = (uint32)value_30;
            break;
        }
        row_label_object_2 = value_46 + 48 * value_7;
        *(uint64 *)&amount_15 = value_30 + 1;
        vector_3 = vector_1;
        value_31 = 16LL * (uint32)value_57;
        value_32 = *(uint16 *)&text_10[8 * *(uint32 *)&text_12[value_31]];
        value_33 = *(uint32 *)&text_12[value_31];
        value_51 = value_33;
        amount_14 = min_double(800.0 / (double)value_32, 2.0);
        append_string_2 = append_string(buffer_1, "img://0/");
        append_number_2 = append_number(append_string_2, (uint32)value_47 + value_33);
        append_string(append_number_2, data_265828);
        text_7 = row_label_object_6;
        set_caption_member(row_alpha, row_label_object_6, "url", 6, buffer_1);
        invoke_flash_method(row_alpha, row_label_object_2, "unload", 0, 0);
        invoke_flash_method(row_alpha, row_label_object_2, "load", text_7, 1u);
        set_caption_number(row_alpha, row_label_object_2, "x", 8.0);
        set_caption_number(row_alpha, row_label_object_2, "y", vector_3.m128d_f64[0]);
        set_caption_number(row_alpha, row_label_object_2, "scaleX", amount_14);
        set_caption_number(row_alpha, row_label_object_2, "scaleY", amount_14);
        row_label_object_3 = row_label_object_2;
        text_8 = text_10;
        set_caption_member(row_alpha, row_label_object_3, "visible", 2, 1);
        value_34 = *(uint16 *)&text_12[value_31 + 12];
        amount_3 = amount_14;
        vector_1 = vector_3;
        value_35 = value_51;
        if (value_34 != 0 && (uint32)browser_overlay_item_count < 0x384) {
            value_36 = value_52;
            value_37 = 20LL * (uint32)browser_overlay_item_count++;
            value_38 = *(uint16 *)&text_8[8 * value_51 + 2];
            AT(uint16, value_52, value_37) = -1;
            *(uint16 *)(value_36 + value_37 + 2) = value_34;
            *(uint64 *)(value_36 + value_37 + 4) = 0;
            vector_2.m128d_f64[1] = *((double *)&wide_1 + 1);
            vector_2.m128d_f64[0] = amount_3 * (double)value_38 + vector_1.m128d_f64[0];
            *(uint64 *)(value_36 + value_37 + 12) = v_cvtpd2ps((Vec128)v_unpcklpd(vector_1, vector_2)).m128_u64[0];
        }
        value_39 = *(uint16 *)&text_8[8 * value_35 + 2];
        ++value_57;
        value_7 = *(uint64 *)&amount_15;
        pointer_1 = pointer_3;
        vector_1.m128d_f64[0] = vector_1.m128d_f64[0] + (double)value_39 * amount_3 + 12.0;
        value_6 = 9;
        text_1 = text_12;
    }
    row_label_object_4 = 48 * value_6 + value_56 + 1176;
    vector_3 = vector_1;
    while (value_6 < 9) {
        set_caption_member(row_alpha, row_label_object_4, "visible", 2, 0);
        vector_1.m128d_f64[0] = vector_3.m128d_f64[0];
        ++value_6;
        row_label_object_4 += 48;
    }
    value_43 = value_48;
    row_label_object_5 = 48 * value_48 + value_56 + 1608;
    while (value_43 < 8) {
        set_caption_member(row_alpha, row_label_object_5, "visible", 2, 0);
        vector_1.m128d_f64[0] = vector_3.m128d_f64[0];
        ++value_43;
        row_label_object_5 += 48;
    }
    result = current_browser_page_request_number_2;
    amount_10 = vector_1.m128d_f64[0] + 24.0;
    *(float *)&browser_overlay_text_offset = amount_10;
    ++phone_browser_int_31d720;
    browser_page_built_number = current_browser_page_request_number_2;
    return result;
}

// Closes the current paragraph and opens a new one.
char start_html_paragraph(int64 text) {
    char result;

    if (AT(uint32, text, 20)) {
        append_to_bounded_buffer(text, "</p>");
        ++AT(uint32, text, 16);
    }
    result = append_to_bounded_buffer(text, "<p>");
    AT(uint32, text, 20) = 1;
    return result;
}

// Probably: finds the top and bottom of a recorded item's lines in a text field.
int64 measure_item_text_span(int64 arg_1, int64 arg_2, int arg_3) {
    int64 result, value_1, row_label_object, value_5;
    double flash_number_member, flash_number_member_2, flash_number_member_3, flash_number_member_4, amount_3;
    int value_2, call_flash_int_method_2, call_flash_int_method_3, value_6;
    uint32 value_3, value_4;
    float amount_1, amount_2;
    uint16 *pointer_1;
    uint8 buffer_1[48];

    result = browser_page_memory;
    value_1 = 20LL * arg_3;
    if (*(float *)((char *)0x10E00CLL + browser_page_memory + value_1) < 0.0) {
        pointer_1 = (uint16 *)(browser_page_memory + value_1 + 1105920);
        result = *pointer_1;
        if ((uint64)result <= 8) {
            row_label_object = arg_2 + 48 * result + 1176;
            flash_number_member = read_flash_number_member(arg_1, row_label_object, "textHeight", (*(uint64 *)0x9200000800) + 16664LL);
            value_2 = *((uint32 *)pointer_1 + 1);
            flash_number_member_4 = flash_number_member;
            set_flash_number(buffer_1, (double)((uint32)((uint32)(value_2 + 1) < *((uint32 *)pointer_1 + 2)) + value_2));
            call_flash_int_method_2 = call_flash_int_method(arg_1, row_label_object, "getLineIndexOfChar", buffer_1, 1u);
            value_3 = *((uint32 *)pointer_1 + 1);
            value_4 = *((uint32 *)pointer_1 + 2);
            value_5 = value_4 - 2;
            if (value_4 <= value_3 + 1)
                value_5 = value_3;
            set_flash_number(buffer_1, (double)value_5);
            call_flash_int_method_3 = call_flash_int_method(arg_1, row_label_object, "getLineIndexOfChar", buffer_1, 1u);
            value_6 = call_flash_int_method_2 & ~(call_flash_int_method_2 >> 31);
            if (call_flash_int_method_3 <= value_6)
                call_flash_int_method_3 = call_flash_int_method_2 & ~(call_flash_int_method_2 >> 31);
            amount_3 = *((float *)&browser_text_overlay_state + *pointer_1 + 11);
            flash_number_member_2 = flash_number_member_4;
            find_line_top_position(arg_1, row_label_object, value_6, flash_number_member_4);
            *(float *)&flash_number_member_2 = flash_number_member_2 + amount_3;
            *((uint32 *)pointer_1 + 3) = LOW32(flash_number_member_2);
            amount_3 = *((float *)&browser_text_overlay_state + *pointer_1 + 11);
            flash_number_member_3 = flash_number_member_4;
            result = find_line_top_position(arg_1, row_label_object, call_flash_int_method_3 + 1, flash_number_member_4);
            amount_1 = flash_number_member_3 + amount_3;
            *((float *)pointer_1 + 4) = amount_1;
            amount_2 = *((float *)pointer_1 + 3);
            if (amount_2 >= amount_1)
                *((float *)pointer_1 + 4) = amount_2 + 40.0;
        }
    }
    return result;
}

// Binary searches the vertical position where a given text line starts.
int64 find_line_top_position(int64 arg_1, int64 row_label_object, int arg_2, double flash_number_member) {
    int64 result, text;
    double amount_1, amount_2, amount_3, amount_4, amount_5;
    uint32 i;
    int value_1;
    uint8 buffer_1[48];

    if (arg_2 > 0) {
        amount_1 = flash_number_member + 4.0;
        amount_2 = 0.0;
        for (i = 0; i <= 0xF && amount_1 - amount_2 > 1.5; ++i) {
            amount_3 = amount_1;
            amount_4 = amount_2;
            amount_5 = (amount_2 + amount_1) * 0.5;
            set_flash_number(buffer_1, 40.0);
            set_flash_number(&text, amount_5);
            result = call_flash_int_method(arg_1, row_label_object, "getLineIndexAtPoint", buffer_1, 2u);
            value_1 = 0x7FFF;
            amount_1 = amount_5;
            if (amount_5 < 4.0)
                value_1 = 0;
            if ((int)result >= 0)
                value_1 = result;
            if (value_1 < arg_2) {
                amount_2 = amount_5;
                amount_1 = amount_3;
            } else {
                amount_2 = amount_4;
            }
        }
    }
    return result;
}
