// ============================================================================
//  Television
//  The in-game television: taking it over, the media screen and its audio.
//
//  In this file:
//    Takeover And Commands                        5
//    Screen And Media                             14
//    Audio And Movies                             5
// ============================================================================

#include "functions.h"

// ============================================================================
//  Takeover And Commands
// ============================================================================

// Writes a command to the AirPlay mailbox and logs the outcome. Careful: this C does not know where the original
// gets rax from; the ELF uses the exact code.
int64 send_airplay_command(int64 arg_1) {
    int64 helper_shared_block, value_1;
    const char *text;
    int32 buffer_1[16];

    helper_shared_block = get_helper_shared_block();
    if (helper_shared_block) {
        AT(uint32, helper_shared_block, 80) = arg_1;
        atomic_or(buffer_1, 0);
        ++AT(uint32, helper_shared_block, 76);
        text = "sent";
        if ((media_player_feature_bits & 2) == 0)
            text = "nobody listening";
    } else {
        text = "no box";
    }
    return write_log_line("airplay: command %d -> %s", arg_1, text);
}

// Gives all TVs back to the game.
int64 stop_tv_takeover() {
    int64 current_movie_audio_context, value_1;
    uint32 buffer_1[3];

    current_movie_audio_context = movie_audio_context;
    if (is_tv_takeover_pending || is_tv_takeover_active == 2)
        write_log_line("tvt: off, %u TV(s) back to the game", is_tv_takeover_pending);
    is_tv_takeover_active = (uint32)update_tv_takeover(0, buffer_1, &value_1) != 0;
    hook_movie_audio(current_movie_audio_context, 0);
    is_screen_video_wanted = 0;
    return free_unused_tv_views();
}

extern _UNKNOWN loc_7;

// Takes over or gives back in game TVs to show the menu's picture.
int64 update_tv_takeover(int arg_1, uint32 *pointer_1, uint64 *pointer_2) {
    int64 value_1, value_3, value_4, value_6, value_11, value_12, value_14, game_global_pointer, value_16, value_17, value_18, value_19,
        value_20, value_21;
    int64 value_22, value_23, i, value_25, j, value_30, movie_entry, movie_entry_2, value_33, k, value_34, value_39, value_40, m;
    int64 value_41, movie_entry_3, value_43, value_45, game_global_pointer_3, value_47, value_48, value_51, value_52, value_53;
    uint8 value_2, value_36;
    int value_5, value_13, value_26, value_27, value_28, game_global_pointer_2, value_31, is_text_prefix_2, game_global_pointer_4, value_50;
    bool value_7, value_9, value_24, value_29, value_38, value_56;
    uint64 value_8, value_32, value_42, value_46, value_54;
    uint32 value_10, value_15, is_text_prefix_3, value_44, value_49, value_55;
    char value_35, value_37;
    uint64 *pointer_3;
    uint32 *tv_record;
    int *pointer_4;
    char *current_tv_screen_slots;
    uint32 *current_tv_screen_slots_2;
    uint32 *current_tv_screen_slots_3;
    char *current_tv_screen_slots_4;
    const char *text;
    uint32 *pointer_5;
    uint64 *pointer_6;
    uint32 *tv_record_2;
    uint128 buffer_1[8];
    int *pointer_7;
    uint64 *pointer_8;
    uint32 *pointer_9;

    value_51 = 0;
    pointer_8 = pointer_2;
    pointer_9 = pointer_1;
    value_50 = arg_1;
    if (!arg_1 ||
        (value_1 = (uint8)tv_current_buffer_index, !get_screen_texture_buffer((uint8)tv_current_buffer_index, &value_51, &value_44)) ||
        (value_2 = 1, (value_3 = tv_texture_views[value_1]) == 0)) {
        value_51 = 0;
        value_2 = 0;
        value_3 = 0;
    }
    pointer_3 = pointer_8;
    *pointer_9 = 0;
    *pointer_3 = 0;
    game_401050(GAME_C318A20);
    tv_record = find_tv_record(value_2);
    value_53 = 0;
    if (!(value_2 ^ 1 | (tv_record == 0))) {
        value_4 = value_51;
        if (*((uint64 *)tv_record + 9) != value_51 || *((uint64 *)tv_record + 11) != value_3 || *tv_record != 1279610708) {
            value_5 = *tv_record;
            *((uint64 *)tv_record + 11) = value_3;
            *((uint64 *)tv_record + 9) = value_4;
            *tv_record = 1279610708;
            if (value_5 != 1279610708)
                write_log_line("tvt: our record %x (texture %x, view %x)", (uint32)tv_record, value_4, value_3);
        }
        value_6 = (uint32)*tv_record;
        if ((uint32)value_6 == 1279610708) {
            LOW8(value_6) = (*((uint8 *)tv_record + 117) & 0xC) == 0;
            value_53 = value_6;
        } else {
            value_53 = 0;
        }
    }
    value_46 = (*(uint64 *)GAME_C315EF0);
    value_7 = (*(uint64 *)GAME_C315EF0) < 0x41uLL;
    game_global_pointer_3 = read_game_global_pointer(GAME_C315EF8);
    value_55 = 0;
    value_8 = 0;
    value_9 = value_7 && game_global_pointer_3 != 0;
    value_10 = 0;
    value_56 = value_9;
LABEL_15:
    if (value_56 && value_8 < value_46) {
        value_11 = game_global_pointer_3 + 8464 * value_8;
        value_12 = 0;
        value_54 = value_8;
        value_48 = value_11;
        while (1) {
            if (value_12 == 16) {
                ++value_8;
                goto LABEL_15;
            }
            if (AT(char, value_11, value_12) >= 0) {
                value_13 = *(uint32 *)(value_11 + 528 * value_12 + 32);
                if (value_13 == -2068487256 || value_13 == -1456934832 || value_13 == -707474469 || value_13 == -1074675340) {
                    value_52 = value_12;
                    value_49 = value_10;
                    value_47 = 528 * value_12;
                    value_14 = *(uint64 *)(value_11 + 528 * value_12 + 16);
                    value_15 = (*(uint64 *)GAME_C315F90);
                    game_global_pointer = read_game_global_pointer(GAME_C315F98);
                    if (game_global_pointer == 0 || value_15 >= 0x41)
                        goto LABEL_32;
                    value_16 = value_15;
                    value_17 = 24;
                    value_18 = -16;
                    value_19 = 0;
                    value_20 = 0;
                LABEL_25:
                    if (value_20 == value_16) {
                    LABEL_32:
                        value_22 = 0;
                        pointer_4 = (uint32 *)(&loc_7 + 1);
                        value_25 = 0;
                        value_26 = 0;
                    } else {
                        value_21 = 16;
                        value_22 = value_17;
                        value_23 = value_18;
                        for (i = value_19;; ++i) {
                            value_24 = value_21-- == 0;
                            if (value_24) {
                                ++value_20;
                                value_18 -= 272;
                                value_19 += 272;
                                value_17 += 272;
                                goto LABEL_25;
                            }
                            if (AT(char, game_global_pointer, i) >= 0 && *(uint64 *)(game_global_pointer + value_22 - 8) == value_14)
                                break;
                            value_23 -= 16;
                            value_22 += 16;
                        }
                        value_26 = AT(uint32, game_global_pointer, value_22);
                        value_25 = game_global_pointer - value_23;
                        pointer_4 = (int *)(value_22 + game_global_pointer);
                        LOW8(value_22) = 1;
                    }
                    value_27 = value_26;
                    if (value_26 == 1279610708)
                        value_27 = 0;
                    for (j = 0; 16LL * (uint32)is_tv_takeover_pending != j; j += 16) {
                        if (*(uint64 *)((char *)&tv_screen_match_table + j) == value_14 && value_26 == 1279610708)
                            value_27 = *(uint32 *)((char *)&tv_screen_match_table + j + 8);
                    }
                    value_28 = 0;
                    game_global_pointer_2 = 0;
                    value_29 = 0;
                    if ((uint8)value_22) {
                        if ((AT(uint8, value_25, 13) & 2) != 0) {
                            if (value_27) {
                                value_30 = GAME_C314738;
                                while (value_30 != 204560696) {
                                    value_31 = *(uint32 *)value_30;
                                    value_30 += 144;
                                    if (value_31 == value_27) {
                                        LOW8(game_global_pointer_2) = 1;
                                        goto LABEL_51;
                                    }
                                }
                            }
                            LOW8(game_global_pointer) = value_26 == 1279610708;
                            game_global_pointer_2 = game_global_pointer;
                        } else {
                            game_global_pointer_2 = 0;
                        }
                    LABEL_51:
                        current_tv_screen_slots = (char *)&tv_screen_slots;
                        value_32 = 0;
                        current_tv_screen_slots_2 = 0;
                        current_tv_screen_slots_3 = &tv_screen_slots;
                        while (value_32 <= 7 && !current_tv_screen_slots_2) {
                            if (*(uint64 *)current_tv_screen_slots_3 == value_14) {
                                current_tv_screen_slots_2 = current_tv_screen_slots_3;
                            } else {
                                current_tv_screen_slots_4 = (char *)current_tv_screen_slots_3;
                                if (current_tv_screen_slots_3[3] >= *((uint32 *)current_tv_screen_slots + 3))
                                    current_tv_screen_slots_4 = current_tv_screen_slots;
                                current_tv_screen_slots = current_tv_screen_slots_4;
                                current_tv_screen_slots_2 = 0;
                            }
                            ++value_32;
                            current_tv_screen_slots_3 += 6;
                        }
                        if (!current_tv_screen_slots_2) {
                            current_tv_screen_slots_2 = current_tv_screen_slots;
                            AT(uint128, current_tv_screen_slots, 8) = 0u;
                            *(uint64 *)current_tv_screen_slots = value_14;
                            current_tv_screen_slots[16] = -1;
                        }
                        current_tv_screen_slots_2[3] = menu_frame_counter;
                        if (value_27 && value_27 != current_tv_screen_slots_2[2]) {
                            game_global_pointer_4 = game_global_pointer_2;
                            value_45 = value_22;
                            pointer_7 = pointer_4;
                            movie_entry = find_movie_entry_by_id(value_27);
                            is_text_prefix_2 = -1;
                            if (movie_entry) {
                                movie_entry_2 = movie_entry;
                                value_33 = 2352;
                                for (k = movie_entry_2 + 4;; ++k) {
                                    value_24 = value_33-- == 0;
                                    if (value_24) {
                                        is_text_prefix_2 = -1;
                                        goto LABEL_73;
                                    }
                                    if (*(uint8 *)(k - 4) == 47 && *(uint8 *)(k - 3) == 84 && *(uint8 *)(k - 2) == 86 &&
                                        *(uint8 *)(k - 1) == 47)
                                        break;
                                }
                                is_text_prefix_2 = 2;
                                if (!(uint32)is_text_prefix(k, "NEWS_")) {
                                    is_text_prefix_2 = 2;
                                    if (!(uint32)is_text_prefix(k, "BRND_WZL")) {
                                        is_text_prefix_2 = 1;
                                        if (!(uint32)is_text_prefix(k, "BRND_MEGA")) {
                                            is_text_prefix_2 = 1;
                                            if (!(uint32)is_text_prefix(k, "SHOW_DEST")) {
                                                is_text_prefix_2 = 0;
                                                if (!(uint32)is_text_prefix(k, "BRND_VL")) {
                                                    is_text_prefix_2 = 0;
                                                    if (!(uint32)is_text_prefix(k, "INFO_"))
                                                        is_text_prefix_2 = is_text_prefix(k, "PSA_") - 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        LABEL_73:
                            value_34 = (uint32) * ((char *)current_tv_screen_slots_2 + 16);
                            if (current_tv_screen_slots_2[2] != 0 && tv_slot_refreshed_at != 0 &&
                                (uint32)(menu_frame_counter - tv_slot_refreshed_at) <= 0x2C) {
                                value_35 = byte_302734;
                                is_text_prefix_3 = -1;
                                if (*((char *)current_tv_screen_slots_2 + 16) >= 0) {
                                    if (byte_302734 == 32)
                                        value_36 = *((uint8 *)current_tv_screen_slots_2 + 16) + 1;
                                    else
                                        value_36 = *((uint8 *)current_tv_screen_slots_2 + 16) + 2;
                                    is_text_prefix_3 = value_36 % 3u;
                                }
                                text = (const char *)&data_265828;
                                if (is_text_prefix_2 >= 0)
                                    is_text_prefix_3 = is_text_prefix_2;
                                value_37 = (*((uint8 *)current_tv_screen_slots_2 + 16) == 2) & ~byte_302735;
                                *((uint8 *)current_tv_screen_slots_2 + 17) = value_37;
                                *((uint8 *)current_tv_screen_slots_2 + 18) = value_35;
                                tv_slot_refreshed_at = 0;
                                if (value_37)
                                    text = ", Leonida M3U on";
                                write_log_line("tvt: TV %x channel %d -> %d%s", value_14, value_34, is_text_prefix_3, text);
                            } else {
                                if (is_text_prefix_2 >= 0)
                                    LOW8(value_34) = is_text_prefix_2;
                                LOW8(is_text_prefix_3) = value_34;
                            }
                            pointer_4 = pointer_7;
                            LOW8(value_22) = value_45;
                            LOW8(game_global_pointer_2) = game_global_pointer_4;
                            current_tv_screen_slots_2[2] = value_27;
                            *((uint8 *)current_tv_screen_slots_2 + 16) = is_text_prefix_3;
                        }
                        value_28 = (uint8)game_global_pointer_2;
                        value_29 = *((uint8 *)current_tv_screen_slots_2 + 17) != 0;
                    }
                    value_10 = value_49 + value_28;
                    if ((value_29 & (uint8)(value_53 & game_global_pointer_2) & (value_55 < 8)) == 1) {
                        value_38 = value_26 == 1279610708;
                        value_11 = value_48;
                        if (!value_38) {
                            *pointer_4 = 1279610708;
                            write_log_line("tvt: TV %x taken (clip %x, entry state %x)", value_14, value_27,
                                           *(uint16 *)(value_11 + value_47 + 133));
                        }
                        pointer_5 = pointer_9;
                        value_39 = value_55++;
                        pointer_6 = pointer_8;
                        value_39 *= 16;
                        *(uint64 *)((char *)buffer_1 + value_39) = value_14;
                        *(uint32 *)((char *)buffer_1 + value_39 + 8) = value_27;
                        ++*pointer_5;
                        if (*pointer_6) {
                            value_8 = value_54;
                            value_12 = value_52;
                            goto LABEL_107;
                        }
                        movie_entry_3 = find_movie_entry_by_id(value_27);
                        value_12 = value_52;
                        if (movie_entry_3 && (AT(uint32, movie_entry_3, 1280) & 2) != 0)
                            *pointer_8 = AT(uint64, movie_entry_3, 976);
                    } else {
                        if (((value_26 == 1279610708) & (uint8)value_22) == 1) {
                            *pointer_4 = value_27;
                            write_log_line("tvt: TV %x back to the game (clip %x)", value_14, value_27);
                        }
                        value_11 = value_48;
                        value_12 = value_52;
                        value_40 = value_47;
                        for (m = 0; m != 3; ++m) {
                            value_41 = tv_texture_views[m];
                            if (value_41 && *(uint64 *)(value_11 + value_40 + 104) == value_41) {
                                *(uint64 *)(value_11 + value_40 + 88) = 0;
                                *(uint64 *)(value_11 + value_40 + 104) = 0;
                            }
                        }
                    }
                    value_8 = value_54;
                }
            }
        LABEL_107:
            ++value_12;
        }
    }
    value_42 = 0;
    value_43 = 16LL * value_55;
    while (value_43 != value_42) {
        *(uint128 *)((char *)&tv_screen_match_table + value_42) = buffer_1[value_42 / 0x10];
        value_42 += 16LL;
    }
    is_tv_takeover_pending = value_55;
    if (!value_50) {
        tv_record_2 = find_tv_record(0);
        if (tv_record_2) {
            *tv_record_2 = 0;
            *((uint64 *)tv_record_2 + 9) = 0;
            *((uint64 *)tv_record_2 + 11) = 0;
            write_log_line("tvt: our record %x emptied", (uint32)tv_record_2);
        }
    }
    game_401000(GAME_C318A20);
    if (*pointer_9)
        television_int_302660 = menu_frame_counter;
    return value_10;
}

// Releases TV texture views after they have been idle.
int64 free_unused_tv_views(void) {
    int64 result, i, value_1;
    uint64 **current_tv_texture_views;
    uint64 *pointer_1;

    result = (uint32)(menu_frame_counter - television_int_302660);
    if ((uint32)result >= 0x78) {
        result = (int64)find_tv_record(0);
        if (!result) {
            current_tv_texture_views = (uint64 **)&tv_texture_views;
            for (i = 0; i != 3; ++i) {
                pointer_1 = *current_tv_texture_views;
                if (*current_tv_texture_views) {
                    value_1 = pointer_1[1];
                    *current_tv_texture_views = 0;
                    if ((uint32)is_valid_pointer(value_1))
                        game_1087990(value_1);
                    pointer_1[1] = 0;
                    (*(void (**)(uint64 *))(*pointer_1 + 8LL))(pointer_1);
                    result = write_log_line("tvt: view %d %x freed", i, (uint32)pointer_1);
                }
                ++current_tv_texture_views;
            }
        }
    }
    return result;
}

// Finds the menu's record, or a free one, in a game table.
uint32 *find_tv_record(int arg_1) {
    int64 value_1;
    uint32 *value_2;
    uint32 *result;

    if ((*(uint64 *)GAME_C31593C) != 10)
        return 0;
    value_1 = 0;
    value_2 = 0;
    while (value_1 != 1440) {
        result = (uint32 *)(value_1 + GAME_C315940);
        if (AT(uint32, value_1, GAME_C315940) == 1279610708)
            return result;
        if (!value_2) {
            if (*result || AT(uint16, value_1, 204560708) != 0xFFFF || AT(uint16, value_1, 204560821) || AT(uint64, value_1, 204560776)) {
                value_2 = 0;
            } else {
                if (AT(uint64, value_1, 204560792))
                    result = 0;
                value_2 = result;
            }
        }
        value_1 += 144;
    }
    if (!arg_1)
        return 0;
    return value_2;
}

// ============================================================================
//  Screen And Media
// ============================================================================

// Returns the television block in shared memory if its magic matches.
int64 get_television_shared_block(void) {
    int64 result;

    result = 0;
    if ((*(uint64 *)0x9200000800) && (*(uint64 *)0x9200000800) != -65408) {
        result = 0;
        if (*(uint32 *)((*(uint64 *)0x9200000800) + 65408LL) == 827151956)
            return (*(uint64 *)0x9200000800) + 65408LL;
    }
    return result;
}

// Checks the magic, version and size limits of a shared header.
int64 is_media_header_valid(int64 arg_1) {
    int64 result;

    result = 0;
    if (*(uint32 *)arg_1 == 1397577300 && AT(uint32, arg_1, 4) == 2 && (AT(uint8, arg_1, 24) & 1) == 0 && AT(uint32, arg_1, 28) <= 0x800u)
        return AT(uint32, arg_1, 32) < 0x41u;
    return result;
}

// Returns an entry's count from the television block if below 64.
int64 get_screen_entry_count(uint32 arg_1) {
    uint16 value_1;

    value_1 = 0;
    if (*(uint16 *)(television_shared_data + ((uint64)arg_1 << 6) + 10292) < 0x40u)
        return *(uint16 *)(television_shared_data + ((uint64)arg_1 << 6) + 10292);
    return value_1;
}

// Checks the television block was updated in the last three seconds.
int64 is_television_feed_alive(void) {
    int64 result;

    result = 0;
    if (television_shared_data) {
        if (AT(uint32, television_shared_data, 4096) == 1397577300)
            return (uint32)(menu_frame_counter - int_2f2ed4) < 0xB4;
    }
    return result;
}

// Returns the instruction text for using a TV.
const char *get_television_hint(void) {
    const char *text;
    const char *result;

    if (is_screen_video_wanted && !are_screen_buffers_ready())
        return "Keep the menu open a moment";
    text = 0;
    if (!is_tv_takeover_active)
        text = "Stand near a TV that is on";
    result = "L2 at TV, right after Weazel";
    if (is_tv_takeover_active != 1)
        return text;
    return result;
}

// Checks all three screen textures can be found.
int64 are_screen_buffers_ready(void) {
    int value_1;
    uint32 value_2;
    int64 screen_texture_buffer, value_3;
    uint32 buffer_1[7];

    value_1 = 0;
    do {
        value_2 = value_1;
        if (value_1 == 3)
            break;
        screen_texture_buffer = get_screen_texture_buffer(value_1, &value_3, buffer_1);
        value_1 = value_2 + 1;
    } while (screen_texture_buffer);
    return value_2 >= 3;
}

// Validates a screen texture and returns its data pointer and pitch.
int64 get_screen_texture_buffer(int arg_1, uint64 *pointer_1, uint32 *pointer_2) {
    int64 value_1, value_2, value_4, value_6;
    uint32 value_3, value_5, value_7;
    uint64 *pointer_3;
    int64 *pointer_4;

    value_1 = screen_texture_buffers[arg_1];
    if (value_1)
        pointer_3 = *(uint64 **)(value_1 + 16);
    else
        pointer_3 = 0;
    if (!(uint32)is_valid_pointer(pointer_3))
        return 0;
    if (*pointer_3 != GAME_A7E5C50)
        return 0;
    pointer_4 = (int64 *)pointer_3[12];
    if (!(uint32)is_valid_pointer(pointer_4))
        return 0;
    value_2 = *pointer_4;
    if (!(uint32)is_valid_pointer(value_2) || *(uint64 *)value_2 != GAME_A798C50)
        return 0;
    value_3 = AT(uint32, value_2, 84);
    value_4 = 0;
    value_5 = value_3 / 0x168;
    value_6 = AT(uint64, value_2, 24);
    if (AT(uint16, value_2, 56) == 640) {
        if (AT(uint16, value_2, 58) != 360 || AT(uint8, value_2, 63) != 28)
            return 0;
        value_4 = 0;
        if (AT(uint8, value_2, 66) == 1 && value_3 >= 0xE1000) {
            value_7 = AT(uint32, value_2, 84) / 0x168u;
            if (360 * value_5 == value_3 && (value_5 & 3) == 0) {
                if ((uint32)is_valid_pointer(AT(uint64, value_2, 24))) {
                    value_4 = value_6;
                    *pointer_1 = value_2;
                    *pointer_2 = value_7;
                    return value_4;
                }
                return 0;
            }
        }
    }
    return value_4;
}

// Probably: counts rows of pages 253 and 254 from the loaded channel list.
int64 count_media_list_rows(int arg_1) {
    int64 result;
    int value_1;

    if (arg_1 == 254) {
        result = 1;
        if ((uint32)current_media_page_state == 2 && selected_media_folder >= 0 && selected_media_folder < int_2ebca8) {
            value_1 = *(uint32 *)(media_list_table + 32LL * (uint32)selected_media_folder + 4);
            result = 1001;
            if (value_1 < 1001)
                return (uint32)value_1;
        }
    } else {
        result = 0;
        if (arg_1 == 253) {
            result = 2;
            if ((uint32)current_media_page_state == 2)
                return (uint32)(int_2ebca8 + 1);
        }
    }
    return result;
}

// Probably: returns the nth of 64 slots passing the favorites filter, or the count.
int64 get_nth_filtered_slot(int arg_1) {
    uint64 value_1;
    uint32 value_2, value_3, value_4;
    int64 result;

    value_1 = 0;
    value_2 = 64;
    value_3 = 0;
    while (1) {
        if (value_1 == 64) {
            value_4 = value_3;
            goto LABEL_10;
        }
        if (*((uint16 *)&television_shared_data + value_1 + 15) && (((uint64)long_2f2f60 >> value_1) & 1) == channel_filter_kind)
            break;
    LABEL_7:
        ++value_1;
    }
    value_4 = value_3 + 1;
    if (value_3 != arg_1) {
        ++value_3;
        goto LABEL_7;
    }
    value_2 = value_1;
LABEL_10:
    result = -1;
    if (arg_1 < 0)
        result = value_4;
    if (value_1 < 0x40)
        return value_2;
    return result;
}

// Returns the number of slots on the chosen side of the filter.
int64 count_filtered_slots(void) {
    uint32 station_count, station_count_2;
    int64 result;

    station_count = get_station_count_1b5bcd();
    station_count_2 = int_2f2f68;
    if (int_2f2f68 >= station_count)
        station_count_2 = station_count;
    result = station_count - station_count_2;
    if (!channel_filter_kind)
        return station_count_2;
    return result;
}

// Probably: finds an entry by name in a second sorted table.
int64 find_media_entry_by_name(int64 arg_1) {
    int cached_item_index;
    int64 cached_item_index_2, result;

    if (*(uint32 *)get_thread_text_buffer())
        cached_item_index = get_cached_item_index(data_2c9a60, selected_media_folder, arg_1);
    else
        cached_item_index = find_or_note_missing_key(data_2c9a60, (uint32)selected_media_folder, arg_1);
    cached_item_index_2 = cached_item_index;
    result = 0;
    if ((int)cached_item_index_2 >= 0)
        return long_2ebce0 + (cached_item_index_2 << 6);
    return result;
}

// Reads a channel group name and picks a color by keywords.
int64 get_channel_category_color(uint32 arg_1, int64 text) {
    int64 station_data;
    int value_1, value_3, value_4, value_5, value_7, value_8, value_9;
    uint32 value_2;
    char value_6;
    uint64 i;
    int64 j;
    char *text_1;
    char *text_2;
    const char *text_3;
    const char *text_4;
    char *text_5;
    char buffer_1[80];

    if (arg_1 > 0x3F) {
        text_1 = buffer_1;
        LOW8(station_data) = 0;
    } else {
        station_data = (uint32)read_station_data(buffer_1, 32 * arg_1, 0x20u, television_station_index) != 0;
        text_1 = &buffer_1[32 * station_data];
    }
    *text_1 = 0;
    if (copy_printable_utf8((char *)text, 0x28u, buffer_1) == (char *)text) {
        if (station_data)
            text_2 = translate_text("Other");
        else
            text_2 = "...";
        copy_utf8_string(text, text + 40, text_2);
    }
    text_3 = "news wiadom inform|sport|musi muzy|kid child dzie anim bajk|famil rodzin|movie film seri cinema kino|entertain rozryw comed "
             "komed show|docu doku cultur k"
             "ultur educ eduk scien nauk|travel podr|cook kulin food|auto moto|shop zakup";
    value_1 = 1;
    value_2 = 0x7FFF;
    value_3 = 0;
    while (1) {
        value_4 = *(uint8 *)text_3;
        if (value_4 == 32)
            goto LABEL_29;
        if (value_4 == 124) {
            ++value_1;
            goto LABEL_29;
        }
        if (!*text_3)
            break;
        text_4 = text_3 - 2;
        value_5 = 0;
        do {
            value_6 = text_4[2];
            value_7 = value_5;
            ++text_4;
            if (value_6 < 33)
                break;
            ++value_5;
        } while (value_6 != 124);
        text_5 = buffer_1;
        for (i = 0; buffer_1[i] && i < value_2; ++i) {
            value_8 = value_7;
            for (j = 0;; ++j) {
                if (value_7 == j) {
                    value_3 = value_1;
                    value_2 = i;
                    goto LABEL_26;
                }
                if (((uint8)text_5[j] | 0x20) != text_3[j])
                    break;
                --value_8;
            }
            if (!value_8) {
                value_3 = value_1;
                value_2 = i;
            }
        LABEL_26:
            ++text_5;
        }
        text_3 = text_4;
    LABEL_29:
        ++text_3;
    }
    value_9 = 0;
    if (value_3 < 13)
        value_9 = value_3;
    return television_data_281a50[value_9];
}

// Returns the size field and data of a media or picture block.
int64 get_media_frame_info(int arg_1, uint64 *pointer_1) {
    int64 result, value_1, media_mailbox, media_mailbox_2;
    int value_2;
    uint32 value_3;
    uint32 *media_track_block;

    *pointer_1 = 0;
    if (arg_1 < 2) {
        if (arg_1)
            media_mailbox = get_media_mailbox();
        else
            media_mailbox = get_helper_shared_block();
        media_mailbox_2 = media_mailbox;
        result = 0;
        if (media_mailbox_2) {
            value_2 = 826428496;
            if (!arg_1)
                value_2 = 826429523;
            if (*(uint32 *)media_mailbox_2 == value_2) {
                value_3 = AT(uint32, media_mailbox_2, 60);
                if (value_3) {
                    result = value_3;
                    *pointer_1 = AT(uint64, media_mailbox_2, 108);
                }
            }
        }
    } else {
        media_track_block = (uint32 *)get_media_track_block();
        result = 0;
        if (media_track_block) {
            if (*media_track_block == 826430293) {
                value_1 = (uint32)(arg_1 - 2);
                *pointer_1 = *(uint64 *)&media_track_block[2 * value_1 + 4];
                return (uint32)media_track_block[18 * value_1 + 37];
            }
        }
    }
    return result;
}

// Fills a 640 by 360 buffer with opaque black.
int64 fill_black_screen_buffer(int64 screen_texture_buffer, int64 arg_1) {
    int64 result, i;

    for (result = 0; result != 360; ++result) {
        for (i = 0; i != 640; ++i)
            *(uint32 *)(screen_texture_buffer + 4 * i) = -16777216;
        screen_texture_buffer += arg_1;
    }
    return result;
}

// ============================================================================
//  Audio And Movies
// ============================================================================

// Checks television audio data is present and enabled.
int64 is_tv_audio_playable(void) {
    int64 media_mailbox;
    int64 result;

    media_mailbox = get_media_mailbox();
    result = 0;
    if (media_mailbox && (second_custom_station_id || media_selected_item) && (media_player_state_bits & 2) != 0 &&
        AT(uint32, media_mailbox, 100)) {
        if (AT(uint64, media_mailbox, 88))
            return AT(uint32, media_mailbox, 84) != 0;
    }
    return result;
}

// Logs that the pause was returned while the map or pause menu is open.
int64 hand_back_game_pause(uint64 *pointer_1, int arg_1) {
    int64 result, value_1;
    char *text;
    const char *text_2;

    if (*pointer_1) {
        game_3E8EC10(pointer_1);
        result = (uint32)television_int_3025a8;
        value_1 = (uint32)++television_int_3025a8;
        if ((result & 0xF) == 0) {
            text = "screen";
            text_2 = "pause menu";
            if (arg_1 == -2042186616)
                text = "map";
            if (arg_1 != 29649618)
                text_2 = text;
            return write_log_line("rv: %s open, its pause handed back (%u)", text_2, value_1, text);
        }
    }
    return result;
}

// Hooks the game's movie audio to play the TV sound.
void hook_movie_audio(int64 arg_1, int64 arg_2) {
    int64 value_1, value_3, value_4, i, value_6, value_12;
    int value_2, value_5, is_valid, value_9, value_10;
    bool value_7, value_8, value_11;
    int64 current_movie_audio_fill_callback;
    int64 *game_global_pointer;
    int64 *pointer_1;

    if (television_byte_302736 || movie_audio_fill_callback != 0 && arg_2 == 0 && television_byte_302737 == 0)
        return;
    value_1 = arg_1;
    if (!movie_audio_fill_callback) {
        if ((*(uint64 *)GAME_A795198) != GAME_CODE_3A67210 || (*(uint64 *)GAME_A7951A0) != GAME_2DDE6C0) {
            television_byte_302736 = 1;
            write_log_line("tvt: movie audio table %x holds %x: other game build, TV sound off", GAME_A795198, (*(uint64 *)GAME_A795198));
            return;
        }
        copy_memory(&television_data_302740, (const void *)GAME_A795188, 0x100u);
        movie_audio_fill_callback = (int64)fill_tv_audio_frames;
    }
    movie_audio_context = arg_1;
    value_12 = arg_2;
    television_long_302840 = arg_2;
    game_global_pointer = (int64 *)read_game_global_pointer(GAME_E133F80);
    value_2 = 0;
    if (game_global_pointer == 0 || (*(uint64 *)GAME_E133F88) >= 0x801u || (uint32)((*(uint64 *)GAME_E133F8C) - 8193) < 0xFFFFE11F)
        goto LABEL_29;
    value_3 = (*(uint64 *)GAME_E133F88);
    value_4 = (*(uint64 *)GAME_E133F8C);
    value_2 = 0;
    for (i = 0; value_3 != i; ++i) {
        value_5 = *(uint32 *)(4LL * (((uint32)i >> 5) & 0x3FFFFFF) + GAME_E12CBB0);
        if (_bittest(&value_5, i) && AT(uint8, i, GAME_E12D658) == 5) {
            pointer_1 = (int64 *)*game_global_pointer;
            if (arg_2) {
                value_6 = game_global_pointer[9];
                value_7 = value_6 == arg_2;
                if (pointer_1 == (int64 *)GAME_A795198) {
                    if (value_6 == arg_2)
                        goto LABEL_12;
                LABEL_23:
                    value_2 += *game_global_pointer == (uint64)&movie_audio_fill_callback;
                    goto LABEL_24;
                }
                if (pointer_1 == &movie_audio_fill_callback) {
                    current_movie_audio_fill_callback = GAME_A795198;
                    if (value_6 == arg_2)
                        goto LABEL_23;
                    goto LABEL_22;
                }
            LABEL_19:
                value_11 = value_7;
                value_10 = value_2;
                is_valid = is_valid_pointer(*game_global_pointer);
                value_2 = value_10;
                arg_2 = value_12;
                if (!is_valid || pointer_1[1] != GAME_2DDE6C0)
                    goto LABEL_23;
                current_movie_audio_fill_callback = GAME_A795198;
                if (value_11)
                LABEL_12:
                    current_movie_audio_fill_callback = (int64)&movie_audio_fill_callback;
            } else {
                if (pointer_1 == (int64 *)GAME_A795198)
                    goto LABEL_23;
                current_movie_audio_fill_callback = GAME_A795198;
                if (pointer_1 != &movie_audio_fill_callback) {
                    value_7 = 0;
                    goto LABEL_19;
                }
            }
        LABEL_22:
            atomic_compare_exchange(game_global_pointer, current_movie_audio_fill_callback, pointer_1);
            goto LABEL_23;
        }
    LABEL_24:
        game_global_pointer = (int64 *)((char *)game_global_pointer + value_4);
    }
    value_1 = arg_1;
LABEL_29:
    if (value_1)
        AT(uint32, value_1, 56) = value_2 > 0;
    value_8 = value_2 > 0;
    if (television_byte_302737 != value_2 > 0) {
        value_9 = value_2;
        write_log_line("tvt: movie audio ring %x, hooked sources %d", value_12, value_2);
        value_2 = value_9;
    }
    television_byte_302737 = value_8;
    if (value_2 && !(menu_frame_counter % 0x12Cu))
        write_log_line("tvt: 5s audio frames %u underruns %u", (uint32)atomic_exchange(&television_int_302848, 0),
                       (uint32)atomic_exchange(&television_int_30284c, 0));
}

// Returns the game's movie entry with an id.
int64 find_movie_entry_by_id(int arg_1) {
    int value_1, value_4;
    int64 value_2, result, value_3;

    if (arg_1) {
        value_1 = (*(uint64 *)GAME_D14CEE0) & ~((int)(*(uint64 *)GAME_D14CEE0) >> 31);
        value_2 = 64;
        if (value_1 < 64)
            value_2 = (uint32)value_1;
        result = GAME_D12AB48;
        value_3 = value_2 + 1;
        while (--value_3) {
            value_4 = AT(uint32, result, 3600);
            result += 2376;
            if (value_4 == arg_1)
                return result;
        }
    }
    return 0;
}

// Replaces the movie audio buffer with the menu's TV sound.
int64 fill_tv_audio_frames(int64 arg_1) {
    int64 value_1, value_2, value_3, value_4, value_5, value_10, value_11, i, j, value_13, value_14, value_15;
    int value_6, value_7;
    uint32 value_8, value_9;
    char value_12;
    uint32 *current_movie_audio_context;
    int32 buffer_1[284];

    value_1 = game_3A67210(arg_1);
    current_movie_audio_context = (uint32 *)movie_audio_context;
    value_2 = television_long_302840;
    value_3 = (*(uint64 *)GAME_E142B98);
    value_4 = value_1;
    if ((uint32)is_valid_pointer((*(uint64 *)GAME_E142B98)))
        value_5 = AT(uint64, value_3, 40);
    else
        value_5 = 0;
    if ((uint8)value_4 == 0 || current_movie_audio_context == 0 || value_2 == 0 || AT(uint64, arg_1, 72) != value_2 ||
        !(uint32)is_valid_pointer(value_5))
        return value_4;
    if (current_movie_audio_context[1024] == 1397577300) {
        value_6 = current_movie_audio_context[1039];
        value_7 = current_movie_audio_context[13];
        if (current_movie_audio_context[1040] != television_int_302850) {
            value_7 = current_movie_audio_context[1039];
            television_int_302850 = current_movie_audio_context[1040];
        }
        if ((uint32)(value_6 - value_7) >= 0x20001)
            value_7 = value_6;
        value_8 = value_6 - value_7;
        value_9 = value_8 >> 2;
        if (value_8 >> 2 >= 0x100)
            value_9 = 256;
        value_10 = 0;
        value_11 = 4 * value_9;
        while (value_11 != value_10) {
            *((uint8 *)&buffer_1[16] + value_10) = *((uint8 *)current_movie_audio_context + ((value_7 + (int)value_10) & 0x1FFFF) + 147456);
            ++value_10;
        }
        current_movie_audio_context[13] = value_7 + value_11;
        atomic_add(&television_int_302848, value_9);
        if (value_8 > 0x3FF)
            goto LABEL_20;
    } else {
        atomic_or(buffer_1, 0);
        value_9 = 0;
    }
    atomic_increment(&television_int_30284c);
LABEL_20:
    for (i = 2 * value_9; i != 512; ++i)
        *((uint16 *)&buffer_1[16] + i) = 0;
    value_12 = 0;
    for (j = 0; j != 4; ++j) {
        value_13 = *(uint16 *)(arg_1 + 2 * j + 8);
        if (value_13 != 0xFFFF) {
            value_14 = 0;
            value_15 = value_5 + (uint32)((uint32)value_13 << 10);
            while (value_14 != 256) {
                *(float *)(value_15 + 4 * value_14) = (float)*((int16 *)&buffer_1[value_14 + 16] + (value_12 & 1)) * 0.000030517578;
                ++value_14;
            }
            ++value_12;
        }
    }
    return value_4;
}
