// ============================================================================
//  Web Browser
//  The web browser of the menu: fetches pages and receives pictures from a
//  web render server.
//
//  In this file:
//    Web View Mailbox                             2
//    Loading Pages                                5
//    Render Server                                5
//    Built Again For Game 1.003.001               11
// ============================================================================

#include "functions.h"

// ============================================================================
//  Web View Mailbox
// ============================================================================

// Serves the menu's web view mailbox and writes page frames to its framebuffer block.
int64 service_web_browser(int64 arg_1) {
    int64 value_1, value_2, result, value_5, current_web_menu_request_number, value_11, current_web_menu_request_number_2, value_20,
        current_web_menu_request_number_4;
    uint64 value_3, value_22;
    int game_memory, value_7, value_9, current_web_render_last_request, value_12, current_web_render_update_count,
        current_web_render_frame_counter, current_web_render_frame_counter_2, current_web_render_update_count_2,
        current_web_render_send_reset, value_15, value_16, current_web_menu_request_number_3, current_web_render_status_code;
    int value_18, menu_memory, value_19, write_menu_memory_2, value_21, current_web_render_frame_width, value_24, value_25;
    bool value_4, value_17;
    BOOL value_6;
    uint32 value_8, value_10, value_13, value_14, value_23;
    int128 wide_1, wide_2, current_web_render_input_event;
    int *pointer_1;
    uint32 buffer_1[410];

    if (!is_web_render_configured)
        return 0;
    clock_gettime(4, &current_web_render_input_event);
    value_1 = 1000 * current_web_render_input_event;
    value_2 = arg_1 + 65392;
    value_3 = (0x431BDE82D7B634DBLL * (uint128) * ((uint64 *)&current_web_render_input_event + 1)) >> 64;
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct(value_2, &value_21, 0x10u, 0))
            return 0xFFFFFFFFLL;
    } else if ((uint32)read_game_memory((void *)(uint32)pid, value_2, &value_21, 16)) {
        return 0xFFFFFFFFLL;
    }
    result = 0;
    if (value_21 != 826426952 || value_22 < 0x10000 || (value_22 & 0xFFF) != 0)
        return result;
    if (is_direct_memory_access_enabled)
        game_memory = copy_game_memory_direct(value_22, web_menu_box, 0x40u, 0);
    else
        game_memory = read_game_memory((void *)(uint32)pid, value_22, web_menu_box, 64);
    value_4 = game_memory == 0;
    result = 0;
    if (!value_4)
        return 0xFFFFFFFFLL;
    if ((web_menu_box[0] ^ 0x43424657 | web_browser_int_445e124 ^ 1 | web_browser_int_445e128 ^ 0x100000) != 0 ||
        (uint32)web_browser_int_445e130 >= 0xFE001 || (uint16)web_view_size < 0x40u || HIGH16(web_view_size) < 0x40u ||
        (uint16)web_view_size >= 0x801u || HIGH16(web_view_size) >= 0x801u ||
        4 * (uint16)web_view_size * (uint32)HIGH16(web_view_size) > web_browser_int_445e130) {
        return result;
    }
    if (value_22 != web_render_game_box) {
        if ((uint32)read_menu_memory(value_22 + 4096, &current_web_render_input_event, 0x66Cu))
            return 0xFFFFFFFFLL;
        memset(&web_render_status_block, 0, 0x66Cu);
        value_7 = buffer_1[0] + 1;
        value_8 = (buffer_1[2] + 1) & 0xFFFFFFFE;
        if ((uint32)current_web_render_input_event != 1396852311) {
            value_8 = 0;
            value_7 = 0;
        }
        web_render_request_count = value_8;
        LOW32(wide_1) = 4;
        DWORD1(wide_1) = 1;
        DWORD2(wide_1) = value_7;
        HIGH32(wide_1) = web_menu_request_number;
        web_browser_data_3554870 = wide_1;
        web_render_send_reset = 0;
        strcpy((char *)&web_browser_block_3554eb4, "Chromium (remote)");
        web_render_game_box = value_22;
        if ((uint32)publish_web_render_status())
            return 0xFFFFFFFFLL;
        value_20 = 0x153424657LL;
        if ((uint32)write_menu_memory(web_render_game_box + 4096, &value_20, 8u))
            return 0xFFFFFFFFLL;
        web_render_status_block = 0x153424657LL;
        log_printf("webrender: framebuffer block 0x%lx, %ux%u");
        result = 0;
    }
    value_5 = value_1 + (value_3 >> 18);
    if (web_browser_int_445e134) {
        next_service_at = value_5 + 1000;
        if (!web_render_thread_state) {
            data_3554208 = calloc(1u, 0xFE000u);
            data_3554210 = (void *)malloc_thunk(1040384);
            web_browser_data_3554200 = v_pmovzxwd((Vec128)(uint32)web_view_size).m128i_u64[0];
            is_web_render_running = 1;
            pthread_attr_init(&current_web_render_input_event);
            pthread_attr_setstacksize(&current_web_render_input_event, 0x40000u);
            value_6 = 0;
            if (data_3554208 && data_3554210)
                value_6 = pthread_create(&newthread, &current_web_render_input_event, (void *(*)(void *))run_web_render_thread, 0) == 0;
            web_render_thread_state = value_6;
            pthread_attr_destroy(&current_web_render_input_event);
            if (!web_render_thread_state) {
                log_line("webrender: worker not started");
                is_web_render_configured = 0;
                web_render_published_state = 3;
                return publish_web_render_status();
            }
        }
    } else if (!web_render_thread_state) {
        return result;
    }
    web_browser_int_35541d8 = 1;
    if (web_browser_data_3554200 != JOIN64(HIGH16(web_view_size), (uint16)web_view_size)) {
        pthread_mutex_lock(&web_render_lock);
        web_browser_data_3554200 = v_pmovzxwd((Vec128)(uint32)web_view_size).m128i_u64[0];
        web_render_frame_counter = 0;
        web_render_update_count = 0;
        pthread_mutex_unlock(&web_render_lock);
        if (web_render_socket >= 0)
            shutdown(web_render_socket, 2);
    }
    value_9 = 0;
    if (web_menu_request_number != web_render_last_request) {
        if ((uint32)read_menu_memory(value_22, web_menu_box, 0xC40u))
            return 0xFFFFFFFFLL;
        current_web_menu_request_number = (uint32)web_menu_request_number;
        current_web_render_last_request = web_render_last_request;
        if ((uint32)(web_menu_request_number - web_render_last_request) >= 0x81) {
            current_web_render_last_request = web_menu_request_number - 128;
            web_browser_byte_445ed5f = 0;
            web_render_last_request = web_menu_request_number - 128;
            goto LABEL_45;
        }
        value_9 = 1;
        web_browser_byte_445ed5f = 0;
        if (web_menu_request_number != web_render_last_request) {
            while (1) {
            LABEL_45:
                value_11 = 4 * (current_web_render_last_request & 0x7Fu);
                value_12 = LOW8(web_menu_box[value_11 + 16]);
                if ((uint8)(value_12 - 8) < 0xF9u)
                    goto LABEL_44;
                pointer_1 = &web_menu_box[value_11 + 16];
                current_web_render_input_event = *(uint128 *)pointer_1;
                if (value_12 != 6) {
                    value_10 = 16;
                    if (value_12 != 7)
                        goto LABEL_50;
                    if (HIGH16(web_menu_box[value_11 + 16]) != 1) {
                        value_10 = 16;
                        if (!is_web_render_connected)
                            goto LABEL_52;
                    LABEL_43:
                        send_web_render_message((void *)(uint32)web_render_socket, 0x83u, &current_web_render_input_event, value_10);
                        current_web_render_last_request = web_render_last_request;
                        current_web_menu_request_number = (uint32)web_menu_request_number;
                        goto LABEL_44;
                    }
                }
                current_web_menu_request_number_4 = current_web_menu_request_number;
                value_13 = strlen(web_input_string);
                memcpy(buffer_1, web_input_string, value_13);
                current_web_menu_request_number = current_web_menu_request_number_4;
                value_10 = value_13 + 16;
            LABEL_50:
                if (is_web_render_connected)
                    goto LABEL_43;
                if (value_12 == 7) {
                LABEL_52:
                    wide_2 = *(uint128 *)pointer_1;
                    current_web_menu_request_number_2 = current_web_menu_request_number;
                    web_render_input_event = wide_2;
                    memcpy(web_render_input_text, web_input_string, sizeof(web_render_input_text));
                    current_web_menu_request_number = current_web_menu_request_number_2;
                    is_web_render_input_pending = 1;
                }
            LABEL_44:
                web_render_last_request = ++current_web_render_last_request;
                if (current_web_render_last_request == (uint32)current_web_menu_request_number) {
                    value_9 = 1;
                    break;
                }
            }
        }
    }
    if (is_web_render_connected && is_web_render_input_pending) {
        value_14 = 0;
        if (WORD1(web_render_input_event) == 1)
            value_14 = strlen(web_render_input_text);
        current_web_render_input_event = web_render_input_event;
        memcpy(buffer_1, web_render_input_text, value_14);
        is_web_render_input_pending = 0;
        send_web_render_message((void *)(uint32)web_render_socket, 0x83u, &current_web_render_input_event, value_14 + 16);
    }
    pthread_mutex_lock(&web_render_lock);
    if (has_web_render_update) {
        has_web_render_update = 0;
        web_render_info_masked = web_render_server_info & web_browser_block_ab7480;
        memcpy(&web_browser_data_35548b4, &web_browser_data_355423c, 0x400u);
        value_9 = 1;
        web_browser_block_3554cb4 = web_browser_block_355463c;
        web_browser_block_3554cd4 = web_browser_block_355465c;
        web_browser_block_3554cf4 = web_browser_block_355467c;
        web_browser_block_3554d14 = web_browser_block_355469c;
        web_browser_block_3554d34 = web_browser_block_35546bc;
        web_browser_block_3554d54 = web_browser_block_35546dc;
        web_browser_block_3554d74 = web_browser_block_35546fc;
        web_browser_block_3554d94 = web_browser_block_355471c;
        web_browser_block_3554db4 = web_browser_block_355473c;
        web_browser_block_3554dd4 = web_browser_block_355475c;
        web_browser_block_3554df4 = web_browser_block_355477c;
        web_browser_block_3554e14 = web_browser_block_355479c;
        web_browser_block_3554e34 = web_browser_block_35547bc;
        web_browser_block_3554e54 = web_browser_block_35547dc;
        web_browser_block_3554e74 = web_browser_block_35547fc;
        web_browser_block_3554e94 = web_browser_block_355481c;
    }
    current_web_render_update_count = web_render_update_count;
    current_web_render_frame_counter = web_render_frame_counter;
    LOW32(current_web_menu_request_number_4) = value_9;
    current_web_render_frame_counter_2 = 0;
    value_23 = 4 * web_browser_data_3554200;
    if (web_render_update_count <= web_render_frame_counter) {
        current_web_render_update_count_2 = 0;
        current_web_render_frame_width = 0;
        value_24 = 0;
        value_25 = 0;
    } else if (web_browser_int_445e138 == web_render_request_count ||
               (current_web_render_update_count_2 = 0, current_web_render_frame_width = 0, value_24 = 0, value_25 = 0,
                (uint64)(value_5 - web_browser_long_3554858) >= 0xFA)) {
        current_web_render_frame_width = web_render_frame_width;
        value_25 = web_browser_int_3554228;
        value_24 = web_browser_int_3554220;
        memcpy(data_3554210, (void *)(data_3554208 + value_23 * (int64)web_render_frame_counter),
               value_23 * (int64)(web_render_update_count - web_render_frame_counter));
        current_web_render_frame_counter_2 = current_web_render_frame_counter;
        current_web_render_update_count_2 = current_web_render_update_count;
        web_render_update_count = 0;
        web_render_frame_counter = 0;
    }
    pthread_mutex_unlock(&web_render_lock);
    if (is_web_render_connected) {
        current_web_render_send_reset = web_render_send_reset;
        value_15 = 2;
    } else {
        current_web_render_send_reset = web_render_ready_state;
        value_15 = 3;
    }
    value_4 = current_web_render_send_reset == 0;
    value_16 = 1;
    current_web_menu_request_number_3 = current_web_menu_request_number_4;
    if (!value_4)
        value_16 = value_15;
    if (is_web_render_connected) {
        current_web_render_status_code = HIGH32(web_render_info_masked);
    } else if (web_render_ready_state) {
        current_web_render_status_code = -3;
        if (!is_web_render_idle)
            current_web_render_status_code = web_render_status_code;
    } else {
        current_web_render_status_code = 0;
    }
    if (is_web_render_connected) {
        if (value_16 != web_render_published_state)
            goto LABEL_81;
    LABEL_80:
        if (current_web_render_status_code == HIGH32(web_render_info_masked))
            goto LABEL_82;
        goto LABEL_81;
    }
    web_render_send_reset = 0;
    if (value_16 == web_render_published_state)
        goto LABEL_80;
LABEL_81:
    current_web_menu_request_number_3 = 1;
    web_render_published_state = value_16;
    HIGH32(web_render_info_masked) = current_web_render_status_code;
LABEL_82:
    value_17 = current_web_render_update_count_2 <= current_web_render_frame_counter_2;
    value_18 = current_web_render_update_count_2 - current_web_render_frame_counter_2;
    if (value_17)
        goto LABEL_93;
    ++web_render_request_count;
    if ((uint32)write_menu_memory(web_render_game_box + 4120, &web_render_request_count, 4u))
        return 0xFFFFFFFFLL;
    menu_memory = read_menu_memory(value_22, web_menu_box, 4u);
    result = 0;
    if (!menu_memory && web_menu_box[0] == 1128416855) {
        value_19 = value_23;
        if ((uint32)write_web_pixels_paged(current_web_render_frame_counter_2 * (uint64)value_23 + web_render_game_box + 0x2000,
                                           data_3554210, value_23 * value_18))
            return 0xFFFFFFFFLL;
        web_browser_int_3554884 = v_pshuflw((Vec128)(uint64)web_browser_data_3554200, 232).m128i_u32[0];
        web_browser_int_3554888 = value_19;
        web_browser_short_355488c = current_web_render_frame_width;
        web_browser_short_355488e = current_web_render_frame_counter_2;
        web_browser_short_3554890 = value_24 - current_web_render_frame_width;
        web_browser_short_3554892 = value_18;
        if (!web_render_send_reset && is_web_render_connected) {
            web_render_send_reset = 1;
            web_render_published_state = 2;
        }
        ++web_render_state_serial;
        web_render_page_address = value_5;
        if ((uint32)publish_web_render_status())
            return 0xFFFFFFFFLL;
        ++web_render_request_count;
        write_menu_memory_2 = write_menu_memory(web_render_game_box + 4120, &web_render_request_count, 4u);
        result = 0xFFFFFFFFLL;
        if (!write_menu_memory_2) {
            current_web_menu_request_number_3 = 0;
            web_browser_long_3554858 = value_5;
            web_render_wanted_setting = value_25;
        LABEL_93:
            if (web_browser_int_445e134 && is_web_render_connected && web_browser_int_3554ed8 != web_render_wanted_setting &&
                !(uint32)send_web_render_message((void *)(uint32)web_render_socket, 0x82u, &web_render_wanted_setting, 4)) {
                web_browser_int_3554ed8 = web_render_wanted_setting;
            }
            if (current_web_menu_request_number_3) {
                ++web_render_state_serial;
                web_render_page_address = value_5;
                return publish_web_render_status();
            } else {
                result = 0;
                if ((uint64)(value_5 - web_render_page_address) >= 0xC8) {
                    ++web_render_state_serial;
                    web_render_page_address = value_5;
                    return write_menu_memory(web_render_game_box + 4112, &web_render_state_serial, 4u);
                }
            }
        }
    }
    return result;
}

// Probably: writes result values of a web request back to the menu.
int64 publish_web_result(int64 arg_1, int arg_2, uint32 arg_3, uint32 arg_4) {
    int game_memory_direct, game_memory_direct_2, value_3;
    uint32 value_1, value_4;
    int64 value_2;
    uint32 buffer_1[5];

    value_3 = arg_2;
    value_4 = arg_3;
    buffer_1[0] = arg_4;
    if (is_direct_memory_access_enabled)
        game_memory_direct = copy_game_memory_direct(arg_1 + 28, buffer_1, 4u, 1);
    else
        game_memory_direct = write_game_memory((void *)pid, (int)arg_1 + 28, buffer_1, 4);
    value_1 = -1;
    if (!game_memory_direct) {
        if (is_direct_memory_access_enabled) {
            if ((uint32)copy_game_memory_direct(arg_1 + 32, &value_4, 4u, 1))
                return value_1;
        } else if ((uint32)write_game_memory((void *)pid, (int)arg_1 + 32, &value_4, 4)) {
            return value_1;
        }
        value_2 = arg_1 + 12;
        if (is_direct_memory_access_enabled)
            game_memory_direct_2 = copy_game_memory_direct(value_2, &value_3, 4u, 1);
        else
            game_memory_direct_2 = write_game_memory((void *)pid, value_2, &value_3, 4);
        return (uint32) - (game_memory_direct_2 != 0);
    }
    return value_1;
}

// ============================================================================
//  Loading Pages
// ============================================================================

extern Vec256 ymmword_401A638;

// Cancels and joins the web fetch thread.
void stop_web_fetch_thread(void) {
    if (is_web_fetch_started) {
        is_web_fetch_cancelled = 1;
        if (web_fetch_connection_id >= 0 && *(uint64 *)&ymmword_401A638.m256_f32[4] != 0)
            (*(void (**)(void))&ymmword_401A638.m256_f32[4])();
        pthread_join(th, 0);
        is_web_fetch_started = 0;
    }
}

// Starts the thread that loads a web page.
int64 start_web_fetch_thread(void) {
    uint32 value_1;
    uint8 buffer_1[24];

    pthread_attr_init(buffer_1);
    pthread_attr_setstacksize(buffer_1, 0x100000u);
    is_web_fetch_done = 0;
    is_web_fetch_started = 1;
    is_web_fetch_cancelled = 0;
    value_1 = pthread_create(&th, buffer_1, (void *(*)(void *))web_fetch_thread, 0);
    pthread_attr_destroy(buffer_1);
    if (value_1)
        is_web_fetch_started = 0;
    return value_1;
}

// Loads the requested page or runs probe addresses and logs the results.
void *web_fetch_thread() {
    uint32 web_page;
    char *current_web_request_url;
    char *text;
    char *text_1;

    LOW32(web_fetch_system_error) = 0;
    if (HIGH32(web_request_limits)) {
        if (web_request_url) {
            current_web_request_url = &web_request_url;
            do {
                text_1 = &current_web_request_url[strcspn(current_web_request_url, "\n")];
                if (!*text_1 || (*text_1 = 0, ++text_1, *current_web_request_url)) {
                    web_page = load_web_page(current_web_request_url, web_request_type, web_request_limits);
                    text = "error";
                    if (!web_page)
                        text = "ok";
                    log_printf("web: probe %s: %s %d (system 0x%x)", current_web_request_url, text, web_page,
                               (uint32)web_fetch_system_error);
                }
                current_web_request_url = text_1;
            } while (*text_1);
        }
    } else {
        web_fetch_result = load_web_page(&web_request_url, web_request_type, web_request_limits);
    }
    is_web_fetch_done = 1;
    return 0;
}

extern Vec256 ymmword_4075510;
extern Vec256 ymmword_4075530;
extern Vec256 ymmword_4075550;
extern Vec256 ymmword_4075570;
extern Vec256 ymmword_4075590;
extern Vec256 ymmword_40755B0;
extern Vec256 ymmword_40754B0;

// Turns an address or search into a fetched, laid out page for the menu.
int64 load_web_page(int64 arg_1, uint32 arg_2, uint32 arg_3) {
    Vec256 vector_1, vector_2;
    uint32 value_1, value_16, value_18, value_21, detect_page_charset_2, detect_page_charset_3, value_25, value_30, value_36, value_37,
        detect_page_charset_4, value_40, value_41, value_49;
    uint32 value_56, value_85, value_86, value_91, value_93;
    bool value_2, value_43;
    uint64 value_3, value_4, value_13, value_14, value_33, value_50, value_51, value_58, value_59, value_60, value_61, value_63, value_79,
        value_87;
    int64 result, value_8, value_10, value_11, value_12, sys_strcasestr_2, value_23, value_27, value_31, value_38, value_39, value_42,
        value_45, value_46;
    int64 value_48, malloc_thunk_2, malloc_thunk_4, value_55, value_57, value_62, value_64, value_65, value_66, value_67, value_68,
        value_70, value_71, value_72;
    int64 value_73, value_74, value_76, value_77, value_80, value_81, value_82, value_83, value_92, n, value_94, value_96;
    int value_5, url, current_web_text_buffer, value_15, value_17, value_19, value_20, value_22, value_26, value_28,
        current_web_page_text_length, value_34, value_35, pack_page_document_2;
    int value_44, value_52, value_53, value_54, value_75, value_78, value_84, value_88, value_89, value_90, value_95;
    char value_6, value_9, value_24, value_29, current_web_page_title, value_32, value_47;
    uint8 value_7, value_69;
    Vec256 vector_3, vector_4, vector_5;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    char *current_web_text_buffer_2;
    char *text_5;
    char *text_6;
    char *current_web_text_buffer_3;
    void *gunzip_http_body_2;
    void *gunzip_http_body_3;
    void *gunzip_http_body_4;
    char *current_web_layout_buffer;
    char *current_web_layout_buffer_2;
    char *current_web_layout_buffer_3;
    char *current_web_layout_buffer_4;
    char *current_web_page_title_2;
    char *text_7;
    char *text_8;
    char *current_web_final_url;
    char *current_web_final_url_2;
    char *current_web_text_buffer_4;
    char *current_web_layout_buffer_5;
    char *current_web_text_buffer_5;
    char *current_web_layout_buffer_6;
    Vec256 *current_web_page_palette_tail;
    char *current_web_text_buffer_6;
    char *text_9;
    void *malloc_thunk_3;
    Vec256 *current_web_page_palette_tail_2;
    Vec256 *current_web_page_palette_tail_3;
    char *text_10;
    char *text_11;
    char s[8];
    void *ptr_;
    uint32 buffer_1[3];
    char *text_12;
    uint32 buffer_2[13];

    value_1 = arg_2;
    if (!web_text_buffer) {
        web_text_buffer = (char *)malloc_thunk(2097153);
        result = 4294967286LL;
        if (!web_text_buffer)
            return result;
        web_layout_buffer = (char *)malloc_thunk(6291457);
        if (!web_layout_buffer)
            return 4294967286LL;
        *(uint64 *)&web_work_buffer = malloc_thunk(3145728);
        if (!*(uint64 *)&web_work_buffer)
            return 4294967286LL;
        web_page_buffer = malloc_thunk(0x400000);
        result = 4294967286LL;
        if (!web_page_buffer)
            return result;
    }
    if (!(uint32)init_web_libraries()) {
        LOW32(web_fetch_system_error) = http_version_setting;
        return 4294967293LL;
    }
    text_1 = (char *)(arg_1 - 1);
    do
        value_2 = *++text_1 == 32;
    while (value_2);
    value_3 = strlen(text_1);
    if (!value_3)
        return 0xFFFFFFFFLL;
    while (text_1[value_3 - 1] == 32) {
        if (!--value_3)
            return 0xFFFFFFFFLL;
    }
    value_93 = arg_3;
    value_4 = value_3;
    snprintf(s, 0x400u, "%.*s", value_3, text_1);
    text_2 = strstr(s, "://");
    LOW32(value_96) = arg_2;
    if (!text_2) {
        text_3 = strchr(s, 32);
        *(uint64 *)&buffer_2[1] = arg_1;
        if (!text_3) {
            if (strchr(s, 46) || !strncasecmp(s, "localhost", 9u)) {
                snprintf(web_full_url, 0x400u, "https://%s", s);
                value_6 = 1;
                goto LABEL_36;
            }
            result = 0xFFFFFFFFLL;
            if (value_4 > 0x100)
                return result;
        }
        vector_1 = (Vec256)web_browser_block_a7f88c;
        value_7 = s[0];
        value_8 = 36;
        strcpy(web_full_url, "https://html.duckduckgo.com/html/?q=");
        if (!s[0]) {
        LABEL_33:
            value_1 = value_96;
            value_6 = 0;
            web_full_url[value_8] = 0;
            goto LABEL_36;
        }
        text_4 = &s[1];
        while (!isalnum(value_7) && !memchr("-_.~", value_7, 5u)) {
            if (value_7 == 32) {
                web_full_url[value_8] = 43;
                goto LABEL_26;
            }
            web_full_url[value_8] = 37;
            value_9 = a0123456789abcd_1[value_7 & 0xF];
            web_full_url[value_8 + 1] = a0123456789abcd_1[value_7 >> 4];
            web_full_url[value_8 + 2] = value_9;
            value_8 += 3;
        LABEL_27:
            value_7 = *text_4;
            if (*text_4) {
                ++text_4;
                if ((uint64)(value_8 + 4) < 0x400)
                    continue;
            }
            goto LABEL_33;
        }
        web_full_url[value_8] = value_7;
    LABEL_26:
        ++value_8;
        goto LABEL_27;
    }
    if (strncasecmp(s, "http:", 5u)) {
        value_5 = strncasecmp(s, "https:", 6u);
        result = 4294967288LL;
        if (value_5)
            return result;
    }
    *(uint64 *)&buffer_2[1] = arg_1;
    value_6 = 0;
    snprintf(web_full_url, 0x400u, "%s", s);
LABEL_36:
    is_web_certificate_unchecked = (value_1 >> 1) & 1;
    http_certificate_error = 0;
    web_browser_int_401af28 = 0;
    web_certificate_state = 0;
    clock_gettime(4, s);
    value_10 = 1000LL * *(uint64 *)s;
    http_last_status = 0;
    value_11 = value_79 / 0xF4240 + 1000LL * *(uint64 *)s + 25000;
    value_87 = value_79 / 0xF4240;
    url = http_fetch_url((uint32)web_full_url, (uint32)web_text_buffer, 0x200000, (uint32)buffer_2, (uint32)&value_95,
                         (uint32)&web_content_type, 128, web_final_url, (int64)buffer_1, (int64)&web_fetch_system_error, value_11, 0);
    if (value_6 && url == -3 && is_web_library_ready) {
        value_12 = *(uint64 *)&buffer_2[1];
        value_13 = strspn(*(char **)&buffer_2[1], " ");
        snprintf(web_full_url, 0x400u, "http://%s", (char *)(value_13 + value_12));
        value_14 = strcspn(web_full_url, " ");
        current_web_text_buffer = (int)web_text_buffer;
        web_full_url[value_14] = 0;
        url = http_fetch_url((uint32)web_full_url, current_web_text_buffer, 0x200000, (uint32)buffer_2, (uint32)&value_95,
                             (uint32)&web_content_type, 128, web_final_url, (int64)buffer_1, (int64)&web_fetch_system_error, value_11, 0);
    }
    value_87 += value_10;
    value_15 = value_95;
    n = buffer_2[0];
    if (!url) {
        current_web_text_buffer_2 = web_text_buffer;
        url = 0;
        web_text_buffer[buffer_2[0]] = 0;
        if (value_15 == 202) {
            value_15 = 202;
            if (strstr(web_final_url, "duckduckgo.com/html")) {
                value_2 = strstr(current_web_text_buffer_2, "anomaly") == 0;
                url = 0;
                if (!value_2) {
                    log_printf("web: DuckDuckGo answered with its bot check: searching with Bing");
                    text_5 = strchr(web_final_url, 61);
                    text_6 = &byte_a816a4;
                    if (text_5)
                        text_6 = text_5 + 1;
                    snprintf(web_full_url, 0x400u, "https://www.bing.com/search?q=%s", text_6);
                    url = http_fetch_url((uint32)web_full_url, (uint32)web_text_buffer, 0x200000, (uint32)buffer_2, (uint32)&value_95,
                                         (uint32)&web_content_type, 128, web_final_url, (int64)buffer_1, (int64)&web_fetch_system_error,
                                         value_11, 0);
                    value_15 = value_95;
                    n = buffer_2[0];
                }
            } else {
                url = 0;
            }
        }
    }
    LOW32(text_12) = url;
    LOW32(value_94) = value_15;
    LOW32(value_92) = buffer_1[0];
    clock_gettime(4, s);
    strncasecmp(web_final_url, "https:", 6u);
    value_16 = n;
    log_printf("web: %s -> %s: %s %d, %u bytes%s, %s, %d ms, %d certificates, certificate %s");
    result = (uint32)text_12;
    if ((uint32)text_12)
        return result;
    current_web_text_buffer_3 = web_text_buffer;
    if (value_16 < 3) {
        value_17 = value_92;
    } else {
        value_17 = value_92;
        if (*web_text_buffer == 31 && web_text_buffer[1] == -117) {
            *(uint32 *)s = 0;
            gunzip_http_body_2 = gunzip_http_body(web_text_buffer, value_16, s);
            current_web_text_buffer_3 = web_text_buffer;
            if (gunzip_http_body_2) {
                value_18 = *(uint32 *)s;
                gunzip_http_body_3 = gunzip_http_body_2;
                memcpy(web_text_buffer, gunzip_http_body_2, *(uint32 *)s);
                gunzip_http_body_4 = gunzip_http_body_3;
                buffer_2[0] = value_18;
                value_16 = value_18;
                free_thunk(gunzip_http_body_4);
            }
        }
    }
    current_web_text_buffer_3[value_16] = 0;
    value_92 = strncasecmp(web_final_url, "https:", 6u) == 0;
    LOW32(n) = (value_17 != 0) + 2 * value_92;
    value_19 = strncasecmp(&web_content_type, "image/", 6u);
    value_20 = strncasecmp(&web_content_type, "text/plain", 0xAu);
    LOW32(text_12) = value_19;
    if (value_20) {
        sys_strcasestr_2 = sys_strcasestr(&web_content_type, "json");
        value_21 = value_93;
        LOW8(value_22) = sys_strcasestr_2 != 0;
        buffer_2[1] = value_22;
        if (value_19 && !sys_strcasestr_2 && web_content_type) {
            if (!sys_strcasestr(&web_content_type, "html") && !sys_strcasestr(&web_content_type, "xml")) {
                LOW32(web_fetch_system_error) = value_94;
                log_printf("web: %s is %s: not shown");
                return 4294967288LL;
            }
            buffer_2[1] = 0;
        LABEL_68:
            detect_page_charset_2 = detect_page_charset(current_web_text_buffer_3, value_16);
            current_web_layout_buffer = web_layout_buffer;
            detect_page_charset_3 = detect_page_charset_2;
            current_web_layout_buffer_2 = web_layout_buffer;
            if (value_16) {
                value_23 = 0;
                current_web_layout_buffer_2 = web_layout_buffer;
                do {
                    value_24 = current_web_text_buffer_3[value_23];
                    if (value_24) {
                        if (value_24 < 0 && detect_page_charset_2 != 0) {
                            value_25 = *(uint16 *)(data_a36000[detect_page_charset_2] + 2LL * (current_web_text_buffer_3[value_23] & 0x7F));
                            if ((uint16)value_25 > 0x7Fu) {
                                if ((uint16)value_25 > 0x7FFu) {
                                    *current_web_layout_buffer_2 = ((uint16)value_25 >> 12) | 0xE0;
                                    current_web_layout_buffer_2[1] = ((uint16)value_25 >> 6) & 0x3F | 0x80;
                                    current_web_layout_buffer_2[2] = value_25 & 0x3F | 0x80;
                                    current_web_layout_buffer_2 += 3;
                                } else {
                                    *current_web_layout_buffer_2 = (value_25 >> 6) | 0xC0;
                                    current_web_layout_buffer_2[1] = value_25 & 0x3F | 0x80;
                                    current_web_layout_buffer_2 += 2;
                                }
                                goto LABEL_72;
                            }
                            *current_web_layout_buffer_2 = value_25;
                        } else {
                            *current_web_layout_buffer_2 = value_24;
                        }
                    } else {
                        *current_web_layout_buffer_2 = 32;
                    }
                    ++current_web_layout_buffer_2;
                LABEL_72:
                    ++value_23;
                } while (value_16 != value_23);
            }
            value_26 = value_92;
            *current_web_layout_buffer_2 = 0;
            value_27 = current_web_layout_buffer_2 - current_web_layout_buffer;
            value_28 = 2 * value_26;
            if (LOW8(buffer_2[1])) {
                layout_plain_text(current_web_layout_buffer, value_27);
                value_29 = value_96;
            } else {
                value_29 = value_96;
                value_30 = ((uint32)value_96 >> 2) & 1;
                ((int64 (*)())layout_html_page)(current_web_layout_buffer);
                if (!value_30 && (uint32)web_page_item_count) {
                    log_printf("web: %u bytes of text, %d links: too much, readable mode");
                    current_web_layout_buffer_3 = web_layout_buffer;
                    convert_codepage_to_utf8(web_text_buffer, buffer_2[0], detect_page_charset_3, web_layout_buffer);
                    ((int64 (*)())layout_html_page)(current_web_layout_buffer_3);
                }
                current_web_page_text_length = web_page_text_length;
                if (HIGH32(web_page_item_count) == 0 || (uint32)web_page_text_length >= 0x100) {
                LABEL_89:
                    value_31 = value_28 | 1u;
                    current_web_page_title = web_page_title;
                    if (!(uint32)web_page_item_count)
                        value_31 = (uint32)n;
                    if (!current_web_page_text_length) {
                        current_web_page_title_2 = &web_page_title;
                        if (!web_page_title)
                            current_web_page_title_2 = web_final_url;
                        value_32 = *current_web_page_title_2;
                        if (*current_web_page_title_2) {
                            text_7 = current_web_page_title_2 + 1;
                            value_33 = 0;
                            do {
                                if (value_32 == 123) {
                                    *(uint16 *)&s[value_33] = 31611;
                                    s[value_33 + 2] = 125;
                                    value_33 += 3LL;
                                } else {
                                    s[value_33++] = value_32;
                                }
                                value_32 = *text_7;
                                if (!*text_7)
                                    break;
                                ++text_7;
                            } while (value_33 < 0xFC);
                        } else {
                            value_33 = 0;
                        }
                        s[value_33] = 0;
                        web_page_text_length = snprintf(web_page_output, 0x30000u,
                                                        "# %s\n"
                                                        "> This page shows nothing without JavaScript, which the phone's browser does not "
                                                        "run. Try the site's mobile or lite version, or a search.\n",
                                                        s);
                        log_printf("web: %s has no text without JavaScript: title and a note shown");
                        current_web_page_title = web_page_title;
                    }
                    if (current_web_page_title)
                        goto LABEL_109;
                    goto LABEL_106;
                }
                current_web_layout_buffer_4 = web_layout_buffer;
                convert_codepage_to_utf8(web_text_buffer, buffer_2[0], detect_page_charset_3, web_layout_buffer);
                ((int64 (*)())layout_html_page)(current_web_layout_buffer_4);
            }
            current_web_page_text_length = web_page_text_length;
            goto LABEL_89;
        }
    } else {
        value_21 = value_93;
        buffer_2[1] = 1;
    }
    if (value_19)
        goto LABEL_68;
    web_page_link_count = 0;
    *(uint32 *)web_page_line_count = 1;
    web_page_title = 0;
    LOW32(web_page_item_count) = 0;
    strcpy(web_page_output, "{p:0}\n");
    web_page_text_length = 6;
    web_browser_int_4074ee4 = 0;
    web_browser_int_4074f44 = -1;
    web_browser_byte_404af3c = 0;
    is_web_page_truncated = 1;
    value_31 = (uint32)n;
LABEL_106:
    text_8 = strstr(web_final_url, "://");
    current_web_final_url = text_8 + 3;
    if (!text_8)
        current_web_final_url = web_final_url;
    value_34 = strcspn(current_web_final_url, "/?#:");
    current_web_final_url_2 = current_web_final_url;
    value_29 = value_96;
    snprintf(&web_page_title, 0x100u, "%.*s", value_34, current_web_final_url_2);
LABEL_109:
    value_35 = value_95;
    value_36 = 0x400000;
    vector_2 = v256_pcmpeqd(vector_1, vector_1);
    if (value_21 < 0x400000)
        value_36 = value_21;
    web_browser_block_40754f0 = (Vec256)vector_2;
    web_browser_block_40754d0 = (Vec256)vector_2;
    web_page_palette = (Vec256)vector_2;
    *(uint128 *)ymmword_4075510.m256_f32 = 0u;
    *(uint128 *)&ymmword_4075510.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4075530.m256_f32 = 0u;
    *(uint128 *)&ymmword_4075530.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4075550.m256_f32 = 0u;
    *(uint128 *)&ymmword_4075550.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4075570.m256_f32 = 0u;
    *(uint128 *)&ymmword_4075570.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4075590.m256_f32 = 0u;
    *(uint128 *)&ymmword_4075590.m256_f32[4] = 0u;
    *(uint128 *)ymmword_40755B0.m256_f32 = 0u;
    *(uint128 *)&ymmword_40755B0.m256_f32[4] = 0u;
    value_37 = value_36;
    pack_page_document_2 = pack_page_document(value_95, value_31, value_36, 0);
    value_91 = value_37;
    if (pack_page_document_2 && !((HIGH32(web_page_item_count) != 0) | buffer_2[1] & 1 | ((uint32)text_12 == 0))) {
        log_printf("web: %u bytes of text, %d links: too big for the phone's %u KB, readable mode");
        value_38 = value_31;
        current_web_text_buffer_4 = web_text_buffer;
        value_39 = buffer_2[0];
        detect_page_charset_4 = detect_page_charset(web_text_buffer, buffer_2[0]);
        current_web_layout_buffer_5 = web_layout_buffer;
        current_web_text_buffer_5 = current_web_text_buffer_4;
        value_31 = value_38;
        value_37 = value_91;
        convert_codepage_to_utf8(current_web_text_buffer_5, value_39, detect_page_charset_4, web_layout_buffer);
        current_web_layout_buffer_6 = current_web_layout_buffer_5;
        value_29 = value_96;
        ((int64 (*)())layout_html_page)(current_web_layout_buffer_6);
        pack_page_document(value_35, value_31, value_37, 0);
    }
    value_40 = AT(uint32, web_page_buffer, 8) + 300 * *(uint32 *)web_page_line_count + 128;
    value_41 = value_37 - value_40;
    if (value_37 < value_40)
        value_41 = 0;
    clock_gettime(4, s);
    if (*(int *)web_page_line_count <= 0) {
        result = 4294967196LL;
        if (is_web_fetch_cancelled)
            return result;
        goto LABEL_178;
    }
    value_92 = value_31;
    value_42 = *(uint64 *)s;
    current_web_page_palette_tail = &web_page_palette_tail;
    value_85 = value_41;
    value_83 = 0;
    value_94 = *(uint64 *)s;
    value_43 = value_41 < 0x1000;
    value_44 = (int)text_12;
    n = 0;
    value_45 = 0;
    value_46 = 0;
    value_47 = ((uint8)(value_29 & 8) >> 3) | value_43;
    value_48 = 1;
    LOW8(value_96) = value_47;
    do {
        ymmword_40754B0.m256_f32[value_45] = 0.0;
        if (!value_47 && !is_web_fetch_cancelled) {
            *(uint64 *)&buffer_2[1] = value_46;
            clock_gettime(4, s);
            if (value_79 / 0xF4240 - n + 1000 * (*(uint64 *)s - value_42) > 0x3A98)
                goto LABEL_121;
            value_49 = buffer_2[0];
            current_web_text_buffer_6 = web_text_buffer;
            value_89 = 0;
            value_90 = 0;
            value_84 = 0;
            value_88 = buffer_2[0];
            if (!value_44)
                goto LABEL_127;
            current_web_text_buffer_6 = *(char **)&web_work_buffer;
            text_9 = &web_page_output[*(uint32 *)&web_page_output[value_45 * 4 + 368460] + 196612];
            clock_gettime(4, s);
            if ((uint32)http_fetch_url((uint32)text_9, (uint32)current_web_text_buffer_6, 3145728, (uint32)&value_88, (uint32)&value_89,
                                       (uint32)&value_78, 64, s, (int64)&value_90, (int64)&value_84,
                                       1000LL * *(uint64 *)s + value_79 / 0xF4240 + 6000, 1)) {
                value_44 = (int)text_12;
                value_42 = value_94;
            LABEL_121:
                value_47 = value_96;
                value_46 = *(uint64 *)&buffer_2[1];
                goto LABEL_149;
            }
            value_47 = value_96;
            value_46 = *(uint64 *)&buffer_2[1];
            if (value_89 != 200) {
                value_44 = (int)text_12;
                value_42 = value_94;
                goto LABEL_149;
            }
            value_44 = (int)text_12;
            if (!value_90) {
                value_49 = value_88;
            LABEL_127:
                buffer_1[1] = 0;
                buffer_1[2] = 0;
                if (value_49 < 9) {
                    if (value_49 < 4)
                        goto LABEL_146;
                } else if (*(uint32 *)current_web_text_buffer_6 == 1196314761) {
                    value_80 = 0;
                    memset(&vector_3, 0, sizeof(vector_3));
                    memset(&vector_5, 0, sizeof(vector_5));
                    memset(&vector_4, 0, sizeof(vector_4));
                    LOW32(vector_3.m256_f32[2]) = 1;
                    if ((uint32)png_image_begin_read_from_memory(&vector_3, current_web_text_buffer_6, value_49)) {
                        if (LOW32(vector_3.m256_f32[3]) < 0x1001 && LOW32(vector_3.m256_f32[4]) < 0x1001 &&
                            (malloc_thunk_2 = malloc_thunk((uint32)(3 * LOW32(vector_3.m256_f32[4]) * LOW32(vector_3.m256_f32[3])))) != 0) {
                            malloc_thunk_3 = (void *)malloc_thunk_2;
                            LOW32(vector_3.m256_f32[5]) = 2;
                            if ((uint32)png_image_finish_read(&vector_3, &web_browser_data_b0605c, malloc_thunk_2, 0, 0)) {
                                *(uint64 *)&buffer_1[1] = *(uint64 *)&vector_3.m256_f32[3];
                                goto LABEL_143;
                            }
                            free_thunk(malloc_thunk_3);
                        } else {
                            png_image_free((int64 **)&vector_3);
                        }
                    }
                    malloc_thunk_3 = 0;
                LABEL_143:
                    value_44 = (int)text_12;
                    if (malloc_thunk_3) {
                        if (buffer_1[1] < 32LL || buffer_1[2] < 32) {
                            free_thunk(malloc_thunk_3);
                            value_42 = value_94;
                            value_46 = *(uint64 *)&buffer_2[1];
                            ymmword_40754B0.m256_f32[value_45] = NAN;
                        LABEL_148:
                            value_47 = value_96;
                            goto LABEL_149;
                        }
                        ptr_ = malloc_thunk_3;
                        value_50 = 256;
                        if (buffer_1[1] < 0x100u)
                            value_50 = buffer_1[1];
                        if (((buffer_1[2] * value_50) & 0x1FF00000000LL) != 0)
                            value_51 = buffer_1[2] * value_50 / buffer_1[1];
                        else
                            LOW32(value_51) = (uint32)(buffer_1[2] * value_50) / buffer_1[1];
                        if ((int)value_51 < 193) {
                            if ((int)value_50 >= 2)
                                goto LABEL_165;
                        } else {
                            if ((uint64)(192LL * buffer_1[1]) >> 32)
                                value_50 = 192LL * buffer_1[1] / (uint64)buffer_1[2];
                            else
                                LOW32(value_50) = (uint32)(192 * buffer_1[1]) / buffer_1[2];
                            LOW32(value_51) = 192;
                            if ((int)value_50 >= 2) {
                            LABEL_165:
                                if ((int)value_51 < 2)
                                LABEL_166:
                                    LOW32(value_51) = 1;
                            LABEL_167:
                                value_86 = value_83 + 4 * value_51 * value_50;
                                if (value_86 <= value_85) {
                                    value_81 = buffer_1[1];
                                    value_82 = buffer_1[2];
                                    malloc_thunk_4 = malloc_thunk((uint32)(4 * value_51 * value_50));
                                    value_52 = value_82;
                                    value_53 = value_81;
                                    *(uint64 *)current_web_page_palette_tail->m256_f32 = malloc_thunk_4;
                                    if (malloc_thunk_4) {
                                        downscale_image(ptr_, value_53, value_52, value_50, value_51, malloc_thunk_4);
                                        free_thunk(ptr_);
                                        value_54 = buffer_2[1];
                                        LOW32(ymmword_40754B0.m256_f32[value_45]) = 1;
                                        *((uint16 *)&web_page_image_sizes + 4 * value_54) = value_50;
                                        *((uint16 *)&web_page_image_sizes + 4 * value_54 + 1) = value_51;
                                        value_44 = (int)text_12;
                                        value_42 = value_94;
                                        *((uint32 *)&web_page_image_sizes + 2 * value_54 + 1) = 0;
                                        value_46 = (uint32)(value_54 + 1);
                                        value_83 = value_86;
                                        goto LABEL_148;
                                    }
                                }
                                free_thunk(ptr_);
                                value_44 = (int)text_12;
                            LABEL_147:
                                value_42 = value_94;
                                value_46 = *(uint64 *)&buffer_2[1];
                                goto LABEL_148;
                            }
                        }
                        LOW32(value_50) = 1;
                        if ((int)value_51 < 2)
                            goto LABEL_166;
                        goto LABEL_167;
                    }
                LABEL_146:
                    log_printf("web: picture %s not decoded (%u bytes: progressive JPEG, WebP, GIF...)");
                    goto LABEL_147;
                }
                if (*current_web_text_buffer_6 == -1 && current_web_text_buffer_6[1] == -40) {
                    vector_3.m256_f32[0] = 0.0;
                    malloc_thunk_3 = (void *)decode_jpeg(current_web_text_buffer_6, value_49, &buffer_1[1], &buffer_1[2], &vector_3);
                    goto LABEL_143;
                }
                goto LABEL_146;
            }
            value_42 = value_94;
        }
    LABEL_149:
        if (value_48 >= *(int *)web_page_line_count)
            break;
        ++value_45;
        current_web_page_palette_tail = (Vec256 *)((char *)current_web_page_palette_tail + 8);
        ++value_48;
    } while ((int)value_46 < 8);
    LOW32(value_31) = value_92;
    value_37 = value_91;
    if (is_web_fetch_cancelled) {
        result = 4294967196LL;
        if (*(int *)web_page_line_count > 0) {
            current_web_page_palette_tail_2 = &web_page_palette_tail;
            value_55 = 0;
            do {
                free_thunk(*(uint64 *)current_web_page_palette_tail_2->m256_f32);
                ++value_55;
                current_web_page_palette_tail_2 = (Vec256 *)((char *)current_web_page_palette_tail_2 + 8);
            } while (value_55 < *(int *)web_page_line_count);
            return 4294967196LL;
        }
        return result;
    }
LABEL_178:
    current_web_page_palette_tail_3 = &web_page_palette_tail;
    pack_page_document(value_95, value_31, value_37, &web_page_palette_tail);
    if (*(int *)web_page_line_count > 0) {
        value_56 = value_37;
        value_57 = 0;
        do {
            free_thunk(*(uint64 *)current_web_page_palette_tail_3->m256_f32);
            ++value_57;
            current_web_page_palette_tail_3 = (Vec256 *)((char *)current_web_page_palette_tail_3 + 8);
        } while (value_57 < *(int *)web_page_line_count);
        value_37 = value_56;
    }
    value_58 = AT(uint32, web_page_buffer, 8);
    web_page_size = AT(uint32, web_page_buffer, 8);
    if (value_93 < 0x48)
        goto LABEL_199;
    if (*(uint32 *)web_page_buffer != 1129268311)
        goto LABEL_199;
    if (AT(uint32, web_page_buffer, 4) != 1 || (uint32)value_58 > value_37)
        goto LABEL_199;
    if ((uint32)value_58 < 0x48)
        goto LABEL_199;
    value_59 = AT(uint32, web_page_buffer, 24);
    if (value_59 > 0x1770)
        goto LABEL_199;
    value_60 = AT(uint32, web_page_buffer, 32);
    if (value_60 > 0x258 || (value_61 = AT(uint32, web_page_buffer, 40), value_61 > 8) ||
        (value_62 = AT(uint32, web_page_buffer, 48), value_63 = AT(uint32, web_page_buffer, 52), value_63 + value_62 > value_58) ||
        (value_64 = AT(uint32, web_page_buffer, 28), (value_64 & 3) != 0) ||
        (value_65 = AT(uint32, web_page_buffer, 36), (value_65 & 3) != 0) ||
        (value_66 = AT(uint32, web_page_buffer, 44), (value_66 & 3) != 0) || value_64 + 16 * value_59 > value_58 ||
        value_65 + 4 * value_60 > value_58 || value_66 + 8 * value_61 > value_58 || AT(uint32, web_page_buffer, 16) >= (uint32)value_63 ||
        (*(uint64 *)&buffer_2[1] = AT(uint32, web_page_buffer, 20), buffer_2[1] >= (uint32)value_63) ||
        *(uint8 *)(web_page_buffer + value_63 + value_62 - 1)) {
    LABEL_199:
        log_line("web: BUG: the document failed wd_ok");
        return 4294967287LL;
    }
    value_96 = value_62;
    if (value_59) {
        value_67 = value_64 + web_page_buffer + 14;
        value_68 = 0;
        do {
            value_69 = AT(uint8, value_67, value_68);
            if (value_69 > 0xBu || *(uint16 *)(value_67 + value_68 - 2) > (uint16)value_60)
                goto LABEL_199;
            value_70 = *(uint32 *)(value_67 + value_68 - 14);
            if (value_69 == 11) {
                if ((uint32)value_70 >= (uint32)value_61)
                    goto LABEL_199;
            } else if (value_70 + (uint64) * (uint32 *)(value_67 + value_68 - 10) > value_63) {
                goto LABEL_199;
            }
            value_68 += 16;
        } while (16 * value_59 != value_68);
    }
    if (value_60) {
        value_71 = web_page_buffer + value_65;
        value_72 = 0;
        while (*(uint32 *)(value_71 + 4 * value_72) < (uint32)value_63) {
            if (value_60 == ++value_72)
                goto LABEL_214;
        }
        goto LABEL_199;
    }
LABEL_214:
    if (value_61) {
        value_73 = value_66 + web_page_buffer + 4;
        value_74 = 0;
        do {
            value_75 = *(uint16 *)(value_66 + web_page_buffer + 8 * value_74);
            if (!*(uint16 *)(value_66 + web_page_buffer + 8 * value_74))
                goto LABEL_199;
            if ((uint16)value_75 > 0x200u)
                goto LABEL_199;
            value_76 = *(uint16 *)(value_73 + 8 * value_74 - 2);
            if ((uint16)(value_76 - 513) < 0xFE00u)
                goto LABEL_199;
            value_77 = *(uint32 *)(value_73 + 8 * value_74);
            if (value_77 != 0xFFFFFFFFLL && ((value_77 & 3) != 0 || value_77 + (uint64)(uint32)(4 * value_75) * value_76 > value_58))
                goto LABEL_199;
        } while (value_61 != ++value_74);
    }
    text_10 = ", readable mode";
    LOW32(n) = web_page_link_count;
    if (!HIGH32(web_page_item_count))
        text_10 = &byte_a816a4;
    value_2 = (AT(uint8, web_page_buffer, 68) & 1) == 0;
    text_11 = ", CUT";
    value_96 += *(uint64 *)&buffer_2[1] + web_page_buffer;
    *(uint64 *)&buffer_2[1] = text_10;
    if (value_2)
        text_11 = &byte_a816a4;
    text_12 = text_11;
    clock_gettime(4, s);
    log_printf("web: page \"%s\": %u runs, %u links (of %d), %u of %d pictures, document %u bytes%s%s, %d ms");
    return 0;
}

// Turns a link into an absolute URL, unwrapping search result redirects.
int64 resolve_link_url(char *s, int64 arg_1, char *text_1) {
    int64 value_1, result, value_12;
    uint64 value_2, value_3, value_10, value_13, value_14, value_18, value_30, value_31;
    int value_4, value_6, value_8, value_20, value_22, value_24, value_27;
    bool value_5, value_16, value_32;
    uint32 value_7, value_9, value_11, value_21, value_23, value_25, value_28;
    int64 value_15;
    char value_17, value_19, value_26, value_29;
    uint8 *pointer_1;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text;
    char *text_8;
    char *text_9;
    char *text_10;
    char *text_11;
    char *text_12;
    char *text_13;
    char *text_14;
    char *text_15;
    char *text_16;
    char *text_17;
    char *text_18;
    char *text_19;
    char *text_20;
    char src[2048];
    char s1[2048];
    char sa[2048];
    char *haystack;

    pointer_1 = (uint8 *)(arg_1 + 1);
    value_1 = 0x100002600LL;
    while (1) {
        value_2 = (uint8) * (pointer_1 - 1);
        if (value_2 > 0x20)
            goto LABEL_6;
        if (!_bittest64(&value_1, value_2))
            break;
        ++pointer_1;
    }
    if (!*(pointer_1 - 1)) {
    LABEL_15:
        value_3 = 0;
        goto LABEL_16;
    }
LABEL_6:
    value_3 = 0;
    value_4 = 9728;
    do {
        if ((uint8)value_2 > 0xDu || !_bittest(&value_4, (uint8)value_2))
            sa[value_3++] = value_2;
        LOW8(value_2) = *pointer_1;
        if (!*pointer_1)
            break;
        ++pointer_1;
    } while (value_3 < 0x7FF);
    if (!value_3)
        goto LABEL_15;
    while (s1[value_3 + 2047] == 32) {
        if (!--value_3)
            goto LABEL_15;
    }
LABEL_16:
    sa[value_3] = 0;
    text_2 = strchr(sa, 58);
    if (text_2) {
        text_3 = text_2;
        text_4 = strpbrk(sa, "/?#");
        if (text_3 < text_4 || text_4 == 0) {
            value_5 = strncasecmp(sa, "http:", 5u) && strncasecmp(sa, "https:", 6u) != 0;
            result = 0xFFFFFFFFLL;
            if (value_3 <= 0x3FF && !value_5) {
                text_6 = sa;
                text_7 = text_1;
                value_10 = value_3 + 1;
                goto LABEL_35;
            }
            return result;
        }
    }
    if (!strncasecmp(s, "http:", 5u)) {
        value_7 = 5;
    } else {
        value_6 = strncasecmp(s, "https:", 6u);
        result = 0xFFFFFFFFLL;
        if (value_6)
            return result;
        value_7 = 6;
    }
    text_5 = strpbrk(&s[value_7 + 2], "/?#");
    if (!text_5)
        text_5 = &s[value_7 + 2 + strlen(&s[value_7 + 2])];
    if (sa[0] == 47 && sa[1] == 47) {
        value_8 = snprintf(text_1, 0x400u, "%.*s%s", value_7, s, sa);
        goto LABEL_44;
    }
    if (sa[0] != 47) {
        if (sa[0]) {
            if (sa[0] == 63) {
                text = "?#";
                goto LABEL_42;
            }
            if (sa[0] != 35) {
                text_18 = text_5;
                value_30 = strcspn(text_5, "?#");
                if (!value_30)
                    goto LABEL_104;
                value_31 = (uint64)&text_18[value_30];
                text_19 = text_18;
                text_20 = text_18;
                do {
                    value_16 = *text_19++ == 47;
                    if (value_16)
                        text_20 = text_19;
                } while ((uint64)text_19 < value_31);
                if (text_20 == text_18)
                LABEL_104:
                    value_8 = snprintf(text_1, 0x400u, "%.*s/%s", (uint32)((uint32)text_18 - (uint32)s), s, sa);
                else
                    value_8 = snprintf(text_1, 0x400u, "%.*s%s", (uint32)((uint32)text_20 - (uint32)s), s, sa);
                goto LABEL_44;
            }
        }
        text = "#";
    LABEL_42:
        value_9 = strcspn(s, text);
        goto LABEL_43;
    }
    value_9 = (uint32)text_5 - (uint32)s;
LABEL_43:
    value_8 = snprintf(text_1, 0x400u, "%.*s%s", value_9, s, sa);
LABEL_44:
    value_11 = value_8;
    result = 0xFFFFFFFFLL;
    if (value_11 > 0x3FF)
        return result;
    value_12 = 5;
    if (strncasecmp(text_1, "http:", 5u)) {
        value_12 = 0;
        if (!strncasecmp(text_1, "https:", 6u))
            value_12 = 6;
    }
    text_8 = strpbrk(&text_1[value_12 + 2], "/?#");
    result = 0;
    if (!text_8 || *text_8 != 47)
        return result;
    value_13 = strcspn(text_8, "?#");
    text_9 = &text_8[value_13];
    value_14 = value_13;
    snprintf(src, 0x800u, "%s", &text_8[value_13]);
    if (!value_14)
        goto LABEL_73;
    haystack = text_1;
    text_10 = text_8;
    text_11 = text_8;
    do {
        text_12 = text_10 + 1;
        text_13 = text_10;
        text_10 = text_12;
        if (text_12 < text_9) {
            text_10 = text_12;
            do {
                if (*text_10 == 47)
                    break;
                ++text_10;
            } while (text_10 < text_9);
        }
        value_15 = text_10 - text_13;
        if (text_10 - text_13 == 3) {
            if (*text_12 != 46 || text_13[2] != 46) {
            LABEL_53:
                memmove(text_11, text_13, text_10 - text_13);
                text_11 += value_15;
                continue;
            }
            do {
                if (text_11 <= text_8) {
                    text_14 = text_11;
                    if (text_10 != text_9)
                        goto LABEL_69;
                    goto LABEL_71;
                }
                value_16 = *(text_11 - 1) == 47;
                text_14 = --text_11;
            } while (!value_16);
            if (text_10 != text_9) {
            LABEL_69:
                text_11 = text_14;
                continue;
            }
        LABEL_71:
            *text_14 = 47;
            text_11 = text_14 + 1;
        } else {
            if (value_15 != 2 || *text_12 != 46)
                goto LABEL_53;
            if (text_10 == text_9)
                *text_11++ = 47;
        }
    } while (text_10 < text_9);
    text_1 = haystack;
    if (text_11 == text_8) {
    LABEL_73:
        *text_8 = 47;
        text_11 = text_8 + 1;
    }
    strcpy(text_11, src);
    text_15 = strstr(text_1, "duckduckgo.com/l/?");
    if (text_15) {
        text_16 = strstr(text_15, "uddg=");
        if (text_16) {
            value_17 = text_16[5];
            if (value_17) {
                text_17 = text_16 + 5;
                value_18 = 0;
                do {
                    if (value_17 == 38 || value_18 > 0x7FE)
                        break;
                    if (value_17 == 37 &&
                        ((value_20 = text_17[1], value_21 = value_20 - 48, (uint32)(value_20 - 48) < 0xA) ||
                         (value_20 | 0x20u) - 97 <= 5) &&
                        ((value_22 = text_17[2], value_23 = value_22 - 48, (uint32)(value_22 - 48) < 0xA) ||
                         (value_22 | 0x20u) - 97 <= 5)) {
                        if (value_21 >= 0xA) {
                            value_24 = value_20 | 0x20;
                            value_25 = value_24 - 97;
                            value_26 = value_24 - 87;
                            if (value_25 >= 6)
                                value_26 = -1;
                            LOW8(value_21) = value_26;
                        }
                        if (value_23 >= 0xA) {
                            value_27 = value_22 | 0x20;
                            value_28 = value_27 - 97;
                            value_29 = value_27 - 87;
                            if (value_28 >= 6)
                                value_29 = -1;
                            LOW8(value_23) = value_29;
                        }
                        text_17 += 2;
                        value_19 = value_23 | (16 * value_21);
                    } else {
                        value_19 = value_17;
                        if (value_17 == 43)
                            value_19 = 32;
                    }
                    s1[value_18++] = value_19;
                    value_17 = *++text_17;
                } while (value_17);
            } else {
                value_18 = 0;
            }
            s1[value_18] = 0;
            value_32 = !strncasecmp(s1, "http:", 5u) || strncasecmp(s1, "https:", 6u) == 0;
            if (value_32 && value_18 < 0x400) {
                text_6 = s1;
                text_7 = text_1;
                value_10 = value_18 + 1;
            LABEL_35:
                memcpy(text_7, text_6, value_10);
            }
        }
    }
    return 0;
}

// ============================================================================
//  Render Server
// ============================================================================

// Writes the web renderer status block to the menu.
int64 publish_web_render_status(void) {
    if (is_direct_memory_access_enabled)
        return copy_game_memory_direct(web_render_game_box + 4096, &web_render_status_block, 0x66Cu, 1);
    else
        return write_game_memory((void *)pid, (int)web_render_game_box + 4096, &web_render_status_block, 1644);
}

extern Vec256 ymmword_AEB480;
extern Vec256 ymmword_AEA4E0;

// Thread that connects to a remote web render server and receives its frames.
void *run_web_render_thread() {
    uint64 value_1, value_7, value_16, optlen;
    int sys_getaddrinfo_2, value_2, value_3, value_5, value_8, value_10, value_11, value_17, value_18, value_19, value_20, value_21,
        value_27, value_28;
    int value_30, value_37, value_44, value_49, value_50, value_51, value_52, value_54, value_56, value_57, value_58, value_59, fd;
    uint32 value_4, value_9, value_55;
    int64 value_6, value_12, value_15, value_22, value_23, value_24, value_29, value_31, value_33, value_34, value_36, value_38, value_39,
        value_40;
    int64 value_41, value_42, value_43, value_45, value_46, value_47, value_48, value_53, value_60, value_61, value_62;
    uint16 value_13, value_14, value_32, value_35;
    float amount_1;
    char value_25;
    bool value_26;
    Vec128 vector_1;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5;
    Vec256 optval, vector_2, dest, vector_3;
    char *malloc_thunk_2;
    void *decode_jpeg_2;
    char *text_1;
    char *text_2;
    char *text_3;
    void *pointer_1;
    char *text_4;
    char s[32];
    int128 *pointer_2;
    char *text_5;
    void *src;
    void *pointer_3;
    char buffer_1[36];
    uint64 buf[13];
    void *ptr_;
    void *malloc_thunk_3;

    malloc_thunk_3 = (void *)malloc_thunk(0x400000);
    if (!malloc_thunk_3 || !is_web_render_running)
        goto LABEL_109;
    value_1 = 0;
    LOW32(value_62) = 0;
    text_5 = (char *)malloc_thunk_3 + 4;
    pointer_2 = (int128 *)((char *)malloc_thunk_3 + 8);
    src = (char *)malloc_thunk_3 + 20;
    do {
        if (!web_browser_int_35541d8 || (clock_gettime(4, buf), 1000LL * buf[0] + buf[1] / 0xF4240uLL < value_1)) {
            usleep(0xC350u);
            continue;
        }
        pointer_3 = 0;
        memset(buf, 0, 48);
        *(uint64 *)((char *)buf + 4) = 0x100000002LL;
        snprintf(s, 8u, "%d", web_render_server_port);
        sys_getaddrinfo_2 = sys_getaddrinfo(&web_render_server_host, s, buf, &pointer_3);
        if (pointer_3 == 0 || sys_getaddrinfo_2 != 0) {
            web_render_status_code = -2;
            value_5 = value_62;
            if (pointer_3)
                sys_freeaddrinfo(pointer_3);
            goto LABEL_22;
        }
        value_2 = socket(2, 1, 0);
        value_51 = 1;
        if (value_2 < 0) {
            sys_freeaddrinfo(pointer_3);
            goto LABEL_21;
        }
        value_3 = 0;
        fd = value_2;
        LOW32(value_60) = fcntl(value_2, 3, 0, 0.0);
        fcntl(fd, 4, (uint32)value_60 | 4);
        value_4 = fd;
        if (connect(fd, *((void **)pointer_3 + 4), *((uint32 *)pointer_3 + 4))) {
            LOW8(value_3) = 1;
            if (*__error() == 36) {
                *(uint64 *)dest.m256_f32 = value_4 | 0x400000000LL;
                optval.m256_f32[0] = 0.0;
                LOW32(optlen) = 4;
                LOW8(value_3) = 1;
                if (poll(&dest, 1u, 5000) == 1 && !getsockopt(value_4, 0xFFFF, 4103, &optval, &optlen))
                    LOW8(value_3) = LOW32(optval.m256_f32[0]) != 0;
            }
        }
        LOW32(value_61) = value_3;
        fcntl(value_4, 4, (uint32)value_60);
        *(uint128 *)dest.m256_f32 = block_ab7ce0;
        *(uint128 *)optval.m256_f32 = web_browser_block_ab5d70;
        setsockopt(value_4, 0xFFFF, 4102, &dest, 0x10u);
        setsockopt(value_4, 0xFFFF, 4101, &optval, 0x10u);
        setsockopt(value_4, 6, 1, &value_51, 4u);
        setsockopt(value_4, 0xFFFF, 2048, &value_51, 4u);
        sys_freeaddrinfo(pointer_3);
        if ((uint8)value_61) {
            close(value_4);
        LABEL_21:
            web_render_status_code = -3;
            value_5 = value_62;
        LABEL_22:
            web_render_ready_state = 1;
            if (!value_5)
                log_printf("webrender: %s:%d not reachable (%d), retrying every 5 s", &web_render_server_host, web_render_server_port,
                           web_render_status_code);
            LOW32(value_62) = value_5 + 1;
            clock_gettime(4, buf);
            value_1 = 1000LL * buf[0] + buf[1] / 0xF4240uLL + 5000;
            continue;
        }
        web_render_socket = value_4;
        web_render_status_code = 0;
        clock_gettime(4, buf);
        optlen = 1000LL * buf[0] + buf[1] / 0xF4240uLL;
    LABEL_26:
        while (2) {
            if ((uint32)receive_web_render_bytes(value_4, &value_54, 8, &optlen))
                goto LABEL_101;
            if (value_55 >= 0x400001) {
                log_printf("webrender: message of %u bytes refused", value_55);
                goto LABEL_101;
            }
            if ((uint32)receive_web_render_bytes(value_4, malloc_thunk_3, value_55, &optlen))
                goto LABEL_101;
            value_6 = value_55;
            web_browser_long_3554840 += value_55 + 8;
            switch (value_54) {
            case 1:
                if (value_55 < 0x18)
                    goto LABEL_101;
                if (*(uint64 *)malloc_thunk_3 != 0x13152574CLL) {
                    log_printf("webrender: not a webrender server (0x%x v%u)", *(uint32 *)malloc_thunk_3, *((uint32 *)malloc_thunk_3 + 1));
                    goto LABEL_101;
                }
                value_51 = 827479884;
                LOW32(pointer_3) = 1;
                wide_5 = *pointer_2;
                HIGH32(pointer_3) = v_pshuflw((Vec128)web_browser_data_3554200, 232).m128i_u32[0];
                value_49 = 100;
                memset(&vector_3, 0, sizeof(vector_3));
                memset(&dest, 0, sizeof(dest));
                value_7 = strlen(web_render_auth_token);
                if (value_7 < 0x41) {
                    memcpy(&dest, web_render_auth_token, value_7);
                } else {
                    buf[0] = 0;
                    value_50 = 0;
                    *(Vec256 *)&buf[1] = block_ae98e0;
                    update_sha256(buf, web_render_auth_token, value_7);
                    ((int64 (*)())finish_sha256)(buf, &dest, -1.56712498683446e-22);
                }
                wide_1 = *(uint128 *)ymmword_AEB480.m256_f32;
                wide_2 = *(uint128 *)&ymmword_AEB480.m256_f32[4];
                buf[0] = 0;
                value_50 = 0;
                value_38 = *(uint64 *)dest.m256_f32 ^ 0x3636363636363636LL;
                *(uint128 *)optval.m256_f32 = JOIN128(*((uint64 *)&wide_1 + 1), 0x3636363636363636LL) ^ *(uint128 *)dest.m256_f32;
                *(uint128 *)&optval.m256_f32[4] = JOIN128(*((uint64 *)&wide_2 + 1), 0x3636363636363636LL) ^ *(uint128 *)&dest.m256_f32[4];
                *(uint128 *)vector_2.m256_f32 = JOIN128(*((uint64 *)&wide_1 + 1), 0x3636363636363636LL) ^ *(uint128 *)vector_3.m256_f32;
                *(uint128 *)&vector_2.m256_f32[4] =
                    JOIN128(*((uint64 *)&wide_2 + 1), 0x3636363636363636LL) ^ *(uint128 *)&vector_3.m256_f32[4];
                *(Vec256 *)&buf[1] = block_ae98e0;
                update_sha256(buf, &optval, 64);
                update_sha256(buf, &value_51, 20);
                ((int64 (*)())finish_sha256)(buf, s, *(double *)&value_38);
                wide_3 = *(uint128 *)ymmword_AEA4E0.m256_f32;
                wide_4 = *(uint128 *)&ymmword_AEA4E0.m256_f32[4];
                buf[0] = 0;
                value_50 = 0;
                value_39 = *(uint64 *)dest.m256_f32 ^ 0x5C5C5C5C5C5C5C5CLL;
                *(uint128 *)optval.m256_f32 = JOIN128(*((uint64 *)&wide_3 + 1), 0x5C5C5C5C5C5C5C5CLL) ^ *(uint128 *)dest.m256_f32;
                *(uint128 *)&optval.m256_f32[4] = JOIN128(*((uint64 *)&wide_4 + 1), 0x5C5C5C5C5C5C5C5CLL) ^ *(uint128 *)&dest.m256_f32[4];
                *(uint128 *)vector_2.m256_f32 = JOIN128(*((uint64 *)&wide_3 + 1), 0x5C5C5C5C5C5C5C5CLL) ^ *(uint128 *)vector_3.m256_f32;
                *(uint128 *)&vector_2.m256_f32[4] =
                    JOIN128(*((uint64 *)&wide_4 + 1), 0x5C5C5C5C5C5C5C5CLL) ^ *(uint128 *)&vector_3.m256_f32[4];
                *(Vec256 *)&buf[1] = block_ae98e0;
                update_sha256(buf, &optval, 64);
                update_sha256(buf, s, 32);
                ((int64 (*)())finish_sha256)(buf, buffer_1, *(double *)&value_39);
                buf[0] = 0x2C00000081LL;
                pthread_mutex_lock(&data_35541f8);
                value_40 = 0;
                while (value_40 < 8) {
                    value_41 = send(fd, (char *)buf + value_40, 8 - value_40, 0);
                    value_40 += value_41;
                    if (value_41 <= 0) {
                    LABEL_98:
                        pthread_mutex_unlock(&data_35541f8);
                        goto LABEL_100;
                    }
                }
                value_42 = 0;
                while (value_42 < 44) {
                    value_43 = send(fd, (char *)&pointer_3 + value_42, 44 - value_42, 0);
                    value_42 += value_43;
                    if (value_43 <= 0)
                        goto LABEL_98;
                }
            LABEL_97:
                pthread_mutex_unlock(&data_35541f8);
                value_4 = fd;
                continue;
            case 2:
                is_web_render_connected = 1;
                web_render_ready_state = 0;
                is_web_render_idle = 0;
                log_printf("webrender: connected to %s:%d", &web_render_server_host, web_render_server_port);
                value_4 = fd;
                continue;
            case 3:
                malloc_thunk_2 = (char *)malloc_thunk_3;
                if (value_55 < 8)
                    goto LABEL_99;
                value_8 = *(uint32 *)malloc_thunk_3;
                value_52 = *((uint16 *)malloc_thunk_3 + 2);
                if (!value_52) {
                    value_44 = value_8;
                    pthread_mutex_lock(&web_render_lock);
                    web_browser_int_3554228 = value_44;
                    pthread_mutex_unlock(&web_render_lock);
                    ++web_render_message_count;
                    value_4 = fd;
                    continue;
                }
                value_58 = value_8;
                value_9 = 8;
                value_10 = 0;
                value_59 = 0;
                value_48 = value_55;
                break;
            case 4:
                if (value_55 < 0x14)
                    goto LABEL_82;
                value_29 = *((uint16 *)malloc_thunk_3 + 6);
                pointer_1 = (void *)*((uint16 *)malloc_thunk_3 + 7);
                if ((uint32)value_29 + 20 + (uint32)pointer_1 + (uint32) * ((uint16 *)malloc_thunk_3 + 8) > value_55)
                    goto LABEL_82;
                value_60 = *((uint16 *)malloc_thunk_3 + 8);
                value_62 = (uint32)(value_29 + 20 + (uint32)pointer_1);
                value_61 = value_29 + 20;
                ptr_ = pointer_1;
                pthread_mutex_lock(&web_render_lock);
                vector_1 = (Vec128) * ((uint32 *)malloc_thunk_3 + 1);
                LOW32(web_render_server_info) = *(uint32 *)malloc_thunk_3;
                value_30 = *((uint32 *)malloc_thunk_3 + 2);
                if ((uint16)value_29 >= 0x3FFu)
                    LOW16(value_29) = 1023;
                value_53 = (uint16)value_29;
                *(uint64 *)((char *)&web_render_server_info + 4) = v_pmovzxwd(vector_1).m128i_u64[0];
                HIGH32(web_render_server_info) = value_30;
                memcpy(&web_browser_data_355423c, src, (uint16)value_29);
                value_31 = value_61;
                *(&web_render_server_host + value_53 + 508) = 0;
                value_32 = (uint16)ptr_;
                if ((uint16)ptr_ >= 0xFFu)
                    value_32 = 255;
                value_33 = value_32;
                memcpy(&web_browser_block_355463c, (char *)malloc_thunk_3 + value_31, value_32);
                value_34 = (uint32)value_62;
                *(&web_render_server_host + value_33 + 1532) = 0;
                value_35 = value_60;
                if ((uint16)value_60 >= 0xFFu)
                    value_35 = 255;
                value_36 = value_35;
                memcpy(&web_browser_block_355473c, (char *)malloc_thunk_3 + value_34, value_35);
                *(&web_render_server_host + value_36 + 1788) = 0;
                has_web_render_update = 1;
                pthread_mutex_unlock(&web_render_lock);
                value_4 = fd;
                continue;
            default:
                if (value_54 == 5 && value_55 >= 4) {
                    text_4 = text_5;
                    if (value_55 >= 0x3FFFFF)
                        value_6 = 0x3FFFFF;
                    value_37 = *(uint32 *)malloc_thunk_3;
                    *((uint8 *)malloc_thunk_3 + value_6) = 0;
                    log_printf("webrender: server says %d: %.120s", value_37, text_4);
                    if (value_37 == 1)
                        is_web_render_idle = 1;
                }
                goto LABEL_82;
            }
            break;
        }
        while (1) {
            LOW32(value_62) = value_10;
            if ((uint32)value_6 < value_9 + 12)
                break;
            value_12 = *(uint32 *)&malloc_thunk_2[value_9 + 8];
            if ((uint32)value_12 > (uint32)value_6 - (value_9 + 12))
                break;
            value_13 = *(uint16 *)&malloc_thunk_2[value_9 + 4];
            if (!value_13)
                break;
            value_14 = *(uint16 *)&malloc_thunk_2[value_9 + 6];
            if (!value_14)
                break;
            value_15 = *(uint16 *)&malloc_thunk_2[value_9];
            value_16 = value_13;
            value_17 = value_13 + (uint32)value_15;
            if (value_17 > web_browser_data_3554200)
                break;
            value_18 = value_14;
            value_53 = *(uint16 *)&malloc_thunk_2[value_9 + 2];
            if (value_14 + (int)value_53 > web_browser_data_3554204)
                break;
            value_56 = value_17;
            value_60 = value_12;
            ptr_ = (void *)value_16;
            value_47 = value_15;
            value_57 = value_14 + (uint32)value_53;
            LOW32(buf[0]) = 0;
            dest.m256_f32[0] = 0.0;
            optval.m256_f32[0] = 0.0;
            LOW32(value_61) = value_9 + 12;
            decode_jpeg_2 = (void *)decode_jpeg(&malloc_thunk_2[value_9 + 12], value_12, buf, &dest, &optval);
            if (decode_jpeg_2 && LOW32(buf[0]) == (uint32)ptr_ && LOW32(dest.m256_f32[0]) == value_18) {
                ptr_ = decode_jpeg_2;
                pthread_mutex_lock(&web_render_lock);
                text_1 = (char *)ptr_;
                amount_1 = dest.m256_f32[0];
                value_19 = value_47;
                value_20 = value_53;
                if (LOW_INT32(dest.m256_f32[0]) > 0) {
                    value_21 = buf[0];
                    value_22 = (uint32)value_53;
                    value_23 = 0;
                    do {
                        if (value_21 > 0) {
                            value_24 = 0;
                            text_2 = &text_1[3 * value_23 * (uint32)value_21];
                            text_3 = (char *)data_3554208 + 4 * (uint32)value_19 + 4 * value_22 * web_browser_data_3554200;
                            do {
                                text_3[4 * value_24] = *text_2;
                                text_3[4 * value_24 + 1] = text_2[1];
                                value_25 = text_2[2];
                                text_2 += 3;
                                text_3[4 * value_24 + 2] = value_25;
                                text_3[4 * value_24++ + 3] = -1;
                                value_21 = buf[0];
                            } while ((int)value_24 < LOW_INT32(buf[0]));
                            amount_1 = dest.m256_f32[0];
                        }
                        ++value_23;
                        ++value_22;
                    } while (value_23 < LOW_INT32(amount_1));
                }
                if (web_render_update_count <= web_render_frame_counter) {
                    web_render_frame_width = value_19;
                    web_render_frame_counter = value_20;
                    value_11 = value_62;
                    web_browser_int_3554220 = value_56;
                    value_28 = value_57;
                } else {
                    if (web_render_frame_width > value_19)
                        web_render_frame_width = value_19;
                    value_26 = web_render_frame_counter <= value_20;
                    value_27 = value_20;
                    value_11 = value_62;
                    if (!value_26)
                        web_render_frame_counter = value_27;
                    if (value_56 > web_browser_int_3554220)
                        web_browser_int_3554220 = value_56;
                    value_28 = value_57;
                    if (value_57 <= web_render_update_count)
                        goto LABEL_66;
                }
                web_render_update_count = value_28;
            LABEL_66:
                pthread_mutex_unlock(&web_render_lock);
                free_thunk(ptr_);
                goto LABEL_38;
            }
            free_thunk(decode_jpeg_2);
            value_11 = value_62;
            log_printf("webrender: frame %u rect %u not decoded (%d)", value_58, value_62, LOW32(optval.m256_f32[0]));
            value_59 = 1;
        LABEL_38:
            value_9 = value_61 + value_60;
            malloc_thunk_2 = (char *)malloc_thunk_3;
            LOW32(value_6) = value_48;
            value_10 = value_11 + 1;
            if (value_10 == value_52) {
                pthread_mutex_lock(&web_render_lock);
                web_browser_int_3554228 = value_58;
                pthread_mutex_unlock(&web_render_lock);
                ++web_render_message_count;
                if (value_59) {
                    buf[0] = 135;
                    pthread_mutex_lock(&data_35541f8);
                    value_45 = 0;
                    do {
                        if (value_45 > 7)
                            break;
                        value_46 = send(fd, (char *)buf + value_45, 8 - value_45, 0);
                        value_45 += value_46;
                    } while (value_46 > 0);
                    goto LABEL_97;
                }
            LABEL_82:
                value_4 = fd;
                goto LABEL_26;
            }
        }
    LABEL_99:
        log_line("webrender: bad frame message");
    LABEL_100:
        value_4 = fd;
    LABEL_101:
        web_render_socket = -1;
        close(value_4);
        if (is_web_render_connected)
            log_printf("webrender: disconnected (%llu frames, %llu KB so far)", web_render_message_count,
                       (uint64)web_browser_long_3554840 >> 10);
        else
            web_render_ready_state = 1;
        is_web_render_connected = 0;
        clock_gettime(4, buf);
        LOW32(value_62) = 0;
        value_1 = buf[1] / 0xF4240uLL + 1000LL * buf[0] + 60000;
        if (!is_web_render_idle)
            value_1 = buf[1] / 0xF4240uLL + 1000LL * buf[0] + 2000;
    } while (is_web_render_running);
LABEL_109:
    free_thunk(malloc_thunk_3);
    return 0;
}

// Sends a typed, length prefixed message to the render server.
int64 send_web_render_message(void *pointer_1, uint32 arg_1, int64 arg_2, int64 arg_3) {
    uint32 value_1, value_4;
    int64 value_2, value_3, value_5, value_7;
    uint64 value_6;
    uint32 buf[12];

    buf[0] = arg_1;
    buf[1] = arg_3;
    if ((int)pointer_1 < 0) {
        return (uint32)-1;
    } else {
        value_1 = arg_3;
        pthread_mutex_lock(&data_35541f8);
        value_2 = 0;
        while (value_2 <= 7) {
            value_3 = send((int)pointer_1, (char *)buf + value_2, 8 - value_2, 0);
            value_2 += value_3;
            if (value_3 <= 0) {
            LABEL_10:
                value_4 = -1;
                goto LABEL_11;
            }
        }
        value_5 = value_1;
        value_4 = 0;
        value_6 = arg_2 + value_5;
        while (arg_2 < value_6) {
            value_7 = send((int)pointer_1, (void *)arg_2, value_6 - arg_2, 0);
            arg_2 += value_7;
            if (value_7 <= 0)
                goto LABEL_10;
        }
    LABEL_11:
        pthread_mutex_unlock(&data_35541f8);
    }
    return value_4;
}

// Writes data into the game in pieces that stay inside 4 KB pages.
int64 write_web_pixels_paged(int64 arg_1, int64 text, uint32 arg_2) {
    int game_memory_direct;
    uint32 value_1;

    do {
        if (!arg_2)
            return 0;
        value_1 = 4096 - (arg_1 & 0xFFF);
        if (value_1 >= arg_2)
            value_1 = arg_2;
        if (is_direct_memory_access_enabled)
            game_memory_direct = copy_game_memory_direct(arg_1, text, value_1, 1);
        else
            game_memory_direct = write_game_memory((void *)pid, arg_1, text, value_1);
        arg_2 -= value_1;
        arg_1 += value_1;
        text += value_1;
    } while (!game_memory_direct);
    return 0xFFFFFFFFLL;
}

// Receives an exact number of bytes from the render server, keeping it alive.
int64 receive_web_render_bytes(int arg_1, char *text_1, uint32 arg_2, uint64 *pointer_1) {
    uint32 value_2, value_4;
    int64 value_3, value_8, value_9, tp;
    uint64 value_6, tp_8;
    int value_7, fd;
    int *(**value_1)(void);
    int *(**value_5)(void);
    char *text_2;

    if (arg_2) {
        value_1 = &__error;
        value_2 = arg_2;
        fd = arg_1;
        while (1) {
            while (1) {
                value_3 = recv(fd, text_1, value_2, 0);
                if (value_3 <= 0)
                    break;
                text_1 += value_3;
                value_2 -= value_3;
                clock_gettime(4, &tp);
                *pointer_1 = 1000 * tp + tp_8 / 0xF4240;
                if (!value_2)
                    return 0;
            }
            value_4 = -1;
            text_2 = text_1;
            if (value_3 >= 0)
                break;
            value_5 = value_1;
            if (*(uint32 *)((int64 (*)(void))value_1)() != 35 && *((int *(*)(void))value_1)() != 35 && *((int *(*)(void))value_1)() != 4)
                break;
            if (!is_web_render_running)
                break;
            clock_gettime(4, &tp);
            value_6 = tp_8 / 0xF4240 - *pointer_1;
            if (value_6 > 0xAFC7)
                break;
            if (value_6 >= 0x3A98 && tp_8 / 0xF4240 - web_browser_long_445ed60 >= 0x3A98) {
                web_browser_long_445ed60 = tp_8 / 0xF4240;
                tp = 136;
                pthread_mutex_lock(&data_35541f8);
                value_7 = fd;
                value_8 = 0;
                do {
                    if (value_8 > 7)
                        break;
                    value_9 = send(value_7, (char *)&tp + value_8, 8 - value_8, 0);
                    value_8 += value_9;
                } while (value_9 > 0);
                pthread_mutex_unlock(&data_35541f8);
            }
            value_1 = value_5;
            text_1 = text_2;
        }
    } else {
        return 0;
    }
    return value_4;
}

// ============================================================================
//  Built Again For Game 1.003.001
// ============================================================================

// Serves the menu's web view mailbox and writes page frames to its framebuffer block.
int64 service_web_browser_918c0(int64 arg_1) {
    int64 value_1, result, value_4, current_web_menu_request_number_v1003, value_10, current_web_menu_request_number_v1003_2, value_19,
        current_web_menu_request_number_v1003_4;
    uint64 value_2;
    int game_memory_81670, value_6, value_8, current_web_render_last_request_v1003, value_11, current_web_render_update_count_v1003,
        web_render_frame_counter_v1003_2, web_render_frame_counter_v1003_3, current_web_render_update_count_v1003_2,
        current_web_render_send_reset_v1003, value_14, value_15, current_web_menu_request_number_v1003_3,
        current_web_render_status_code_v1003;
    int value_17, menu_memory_908c0, value_18, write_menu_memory_2, value_20, current_web_render_frame_width_v1003, value_22, value_23;
    bool value_3, value_16;
    BOOL value_5;
    uint32 value_7, value_9, value_12, value_13, value_21;
    int128 wide_1, wide_2, current_web_render_input_event_v1003;
    void *pointer_1;
    int *pointer_2;
    uint32 buffer_1[410];
    void *pointer_3;

    if (!is_web_render_configured_v1003)
        return 0;
    clock_gettime(4, &current_web_render_input_event_v1003);
    value_1 = 1000 * current_web_render_input_event_v1003;
    pointer_1 = (void *)(arg_1 + 65392);
    value_2 = (0x431BDE82D7B634DBLL * (uint128) * ((uint64 *)&current_web_render_input_event_v1003 + 1)) >> 64;
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0(pointer_1, (uint32)&value_20, 16, 0))
            return 0xFFFFFFFFLL;
    } else if ((uint32)read_game_memory_81670((void *)(uint32)game_process_pid_v1003, (uint32)pointer_1, &value_20, 16)) {
        return 0xFFFFFFFFLL;
    }
    result = 0;
    if (value_20 != 826426952 || (uint64)pointer_3 < 0x10000 || ((uint16)pointer_3 & 0xFFF) != 0)
        return result;
    if (is_direct_memory_access_enabled_v1003)
        game_memory_81670 = copy_game_memory_direct_944a0(pointer_3, (uint32)web_menu_box_v1003, 64, 0);
    else
        game_memory_81670 = read_game_memory_81670((void *)(uint32)game_process_pid_v1003, (uint32)pointer_3, web_menu_box_v1003, 64);
    value_3 = game_memory_81670 == 0;
    result = 0;
    if (!value_3)
        return 0xFFFFFFFFLL;
    if ((web_menu_box_v1003[0] ^ 0x43424657 | web_browser_int_5234644 ^ 1 | web_browser_int_5234648 ^ 0x100000) != 0 ||
        (uint32)web_browser_int_5234650 >= 0xFE001 || (uint16)web_view_size_v1003 < 0x40u || HIGH16(web_view_size_v1003) < 0x40u ||
        (uint16)web_view_size_v1003 >= 0x801u || HIGH16(web_view_size_v1003) >= 0x801u ||
        4 * (uint16)web_view_size_v1003 * (uint32)HIGH16(web_view_size_v1003) > web_browser_int_5234650) {
        return result;
    }
    if (pointer_3 != (void *)web_render_game_box_v1003) {
        if ((uint32)read_menu_memory_908c0((int64)pointer_3 + 4096, &current_web_render_input_event_v1003, 0x66Cu))
            return 0xFFFFFFFFLL;
        memset(&web_render_status_block_v1003, 0, 0x66Cu);
        value_6 = buffer_1[0] + 1;
        value_7 = (buffer_1[2] + 1) & 0xFFFFFFFE;
        if ((uint32)current_web_render_input_event_v1003 != 1396852311) {
            value_7 = 0;
            value_6 = 0;
        }
        web_render_request_count_v1003 = value_7;
        LOW32(wide_1) = 4;
        DWORD1(wide_1) = 1;
        DWORD2(wide_1) = value_6;
        HIGH32(wide_1) = web_menu_request_number_v1003;
        web_browser_data_35e7c20 = wide_1;
        web_render_send_reset_v1003 = 0;
        strcpy((char *)&web_browser_block_35e8264, "Chromium (remote)");
        web_render_game_box_v1003 = (int64)pointer_3;
        if ((uint32)publish_webrender_status())
            return 0xFFFFFFFFLL;
        value_19 = 0x153424657LL;
        if ((uint32)write_menu_memory_947c0(web_render_game_box_v1003 + 4096, &value_19, 8u))
            return 0xFFFFFFFFLL;
        web_render_status_block_v1003 = 0x153424657LL;
        log_printf_7eef0("webrender: framebuffer block 0x%lx, %ux%u");
        result = 0;
    }
    value_4 = value_1 + (value_2 >> 18);
    if (web_browser_int_5234654) {
        next_service_at_v1003 = value_4 + 1000;
        if (!web_render_thread_state_v1003) {
            data_35e75b8 = calloc(1u, 0xFE000u);
            data_35e75c0 = malloc_thunk(0xFE000u);
            web_browser_data_35e75b0 = v_pmovzxwd((Vec128)(uint32)web_view_size_v1003).m128i_u64[0];
            is_web_render_running_v1003 = 1;
            pthread_attr_init(&current_web_render_input_event_v1003);
            pthread_attr_setstacksize(&current_web_render_input_event_v1003, 0x40000u);
            value_5 = 0;
            if (data_35e75b8 && data_35e75c0)
                value_5 = pthread_create(&long_35e7578, &current_web_render_input_event_v1003, (void *(*)(void *))webrender_client_thread,
                                         0) == 0;
            web_render_thread_state_v1003 = value_5;
            pthread_attr_destroy(&current_web_render_input_event_v1003);
            if (!web_render_thread_state_v1003) {
                log_line_7ede0("webrender: worker not started");
                is_web_render_configured_v1003 = 0;
                web_render_published_state_v1003 = 3;
                return publish_webrender_status();
            }
        }
    } else if (!web_render_thread_state_v1003) {
        return result;
    }
    web_browser_int_35e7588 = 1;
    if (web_browser_data_35e75b0 != JOIN64(HIGH16(web_view_size_v1003), (uint16)web_view_size_v1003)) {
        pthread_mutex_lock(&web_render_lock_v1003);
        web_browser_data_35e75b0 = v_pmovzxwd((Vec128)(uint32)web_view_size_v1003).m128i_u64[0];
        web_render_frame_counter_v1003 = 0;
        web_render_update_count_v1003 = 0;
        pthread_mutex_unlock(&web_render_lock_v1003);
        if (web_render_socket_v1003 >= 0)
            shutdown(web_render_socket_v1003, 2);
    }
    value_8 = 0;
    if (web_menu_request_number_v1003 != web_render_last_request_v1003) {
        if ((uint32)read_menu_memory_908c0(pointer_3, web_menu_box_v1003, 0xC40u))
            return 0xFFFFFFFFLL;
        current_web_menu_request_number_v1003 = (uint32)web_menu_request_number_v1003;
        current_web_render_last_request_v1003 = web_render_last_request_v1003;
        if ((uint32)(web_menu_request_number_v1003 - web_render_last_request_v1003) >= 0x81) {
            current_web_render_last_request_v1003 = web_menu_request_number_v1003 - 128;
            web_browser_byte_523527f = 0;
            web_render_last_request_v1003 = web_menu_request_number_v1003 - 128;
            goto LABEL_45;
        }
        value_8 = 1;
        web_browser_byte_523527f = 0;
        if (web_menu_request_number_v1003 != web_render_last_request_v1003) {
            while (1) {
            LABEL_45:
                value_10 = 4 * (current_web_render_last_request_v1003 & 0x7Fu);
                value_11 = LOW8(web_menu_box_v1003[value_10 + 16]);
                if ((uint8)(value_11 - 8) < 0xF9u)
                    goto LABEL_44;
                pointer_2 = &web_menu_box_v1003[value_10 + 16];
                current_web_render_input_event_v1003 = *(uint128 *)pointer_2;
                if (value_11 != 6) {
                    value_9 = 16;
                    if (value_11 != 7)
                        goto LABEL_50;
                    if (HIGH16(web_menu_box_v1003[value_10 + 16]) != 1) {
                        value_9 = 16;
                        if (!is_web_render_connected_v1003)
                            goto LABEL_52;
                    LABEL_43:
                        send_webrender_message((void *)(uint32)web_render_socket_v1003, 0x83u, &current_web_render_input_event_v1003,
                                               value_9);
                        current_web_render_last_request_v1003 = web_render_last_request_v1003;
                        current_web_menu_request_number_v1003 = (uint32)web_menu_request_number_v1003;
                        goto LABEL_44;
                    }
                }
                current_web_menu_request_number_v1003_4 = current_web_menu_request_number_v1003;
                value_12 = strlen(web_input_string_v1003);
                memcpy(buffer_1, web_input_string_v1003, value_12);
                current_web_menu_request_number_v1003 = current_web_menu_request_number_v1003_4;
                value_9 = value_12 + 16;
            LABEL_50:
                if (is_web_render_connected_v1003)
                    goto LABEL_43;
                if (value_11 == 7) {
                LABEL_52:
                    wide_2 = *(uint128 *)pointer_2;
                    current_web_menu_request_number_v1003_2 = current_web_menu_request_number_v1003;
                    web_render_input_event_v1003 = wide_2;
                    memcpy(web_render_input_text_v1003, web_input_string_v1003, sizeof(web_render_input_text_v1003));
                    current_web_menu_request_number_v1003 = current_web_menu_request_number_v1003_2;
                    is_web_render_input_pending_v1003 = 1;
                }
            LABEL_44:
                web_render_last_request_v1003 = ++current_web_render_last_request_v1003;
                if (current_web_render_last_request_v1003 == (uint32)current_web_menu_request_number_v1003) {
                    value_8 = 1;
                    break;
                }
            }
        }
    }
    if (is_web_render_connected_v1003 && is_web_render_input_pending_v1003) {
        value_13 = 0;
        if (WORD1(web_render_input_event_v1003) == 1)
            value_13 = strlen(web_render_input_text_v1003);
        current_web_render_input_event_v1003 = web_render_input_event_v1003;
        memcpy(buffer_1, web_render_input_text_v1003, value_13);
        is_web_render_input_pending_v1003 = 0;
        send_webrender_message((void *)(uint32)web_render_socket_v1003, 0x83u, &current_web_render_input_event_v1003, value_13 + 16);
    }
    pthread_mutex_lock(&web_render_lock_v1003);
    if (has_web_render_update_v1003) {
        has_web_render_update_v1003 = 0;
        web_render_info_masked_v1003 = web_render_server_info_v1003 & web_browser_block_ab7480;
        memcpy(&web_browser_data_35e7c64, &web_browser_data_35e75ec, 0x400u);
        value_8 = 1;
        web_browser_block_35e8064 = web_browser_block_35e79ec;
        web_browser_block_35e8084 = web_browser_block_35e7a0c;
        web_browser_block_35e80a4 = web_browser_block_35e7a2c;
        web_browser_block_35e80c4 = web_browser_block_35e7a4c;
        web_browser_block_35e80e4 = web_browser_block_35e7a6c;
        web_browser_block_35e8104 = web_browser_block_35e7a8c;
        web_browser_block_35e8124 = web_browser_block_35e7aac;
        web_browser_block_35e8144 = web_browser_block_35e7acc;
        web_browser_block_35e8164 = web_browser_block_35e7aec;
        web_browser_block_35e8184 = web_browser_block_35e7b0c;
        web_browser_block_35e81a4 = web_browser_block_35e7b2c;
        web_browser_block_35e81c4 = web_browser_block_35e7b4c;
        web_browser_block_35e81e4 = web_browser_block_35e7b6c;
        web_browser_block_35e8204 = web_browser_block_35e7b8c;
        web_browser_block_35e8224 = web_browser_block_35e7bac;
        web_browser_block_35e8244 = web_browser_block_35e7bcc;
    }
    current_web_render_update_count_v1003 = web_render_update_count_v1003;
    web_render_frame_counter_v1003_2 = web_render_frame_counter_v1003;
    LOW32(current_web_menu_request_number_v1003_4) = value_8;
    web_render_frame_counter_v1003_3 = 0;
    value_21 = 4 * web_browser_data_35e75b0;
    if (web_render_update_count_v1003 <= web_render_frame_counter_v1003) {
        current_web_render_update_count_v1003_2 = 0;
        current_web_render_frame_width_v1003 = 0;
        value_22 = 0;
        value_23 = 0;
    } else if (web_browser_int_5234658 == web_render_request_count_v1003 ||
               (current_web_render_update_count_v1003_2 = 0, current_web_render_frame_width_v1003 = 0, value_22 = 0, value_23 = 0,
                (uint64)(value_4 - web_browser_long_35e7c08) >= 0xFA)) {
        current_web_render_frame_width_v1003 = web_render_frame_width_v1003;
        value_23 = web_browser_int_35e75d8;
        value_22 = web_browser_int_35e75d0;
        memcpy(data_35e75c0, (void *)(data_35e75b8 + value_21 * (int64)web_render_frame_counter_v1003),
               value_21 * (int64)(web_render_update_count_v1003 - web_render_frame_counter_v1003));
        web_render_frame_counter_v1003_3 = web_render_frame_counter_v1003_2;
        current_web_render_update_count_v1003_2 = current_web_render_update_count_v1003;
        web_render_update_count_v1003 = 0;
        web_render_frame_counter_v1003 = 0;
    }
    pthread_mutex_unlock(&web_render_lock_v1003);
    if (is_web_render_connected_v1003) {
        current_web_render_send_reset_v1003 = web_render_send_reset_v1003;
        value_14 = 2;
    } else {
        current_web_render_send_reset_v1003 = web_render_ready_state_v1003;
        value_14 = 3;
    }
    value_3 = current_web_render_send_reset_v1003 == 0;
    value_15 = 1;
    current_web_menu_request_number_v1003_3 = current_web_menu_request_number_v1003_4;
    if (!value_3)
        value_15 = value_14;
    if (is_web_render_connected_v1003) {
        current_web_render_status_code_v1003 = HIGH32(web_render_info_masked_v1003);
    } else if (web_render_ready_state_v1003) {
        current_web_render_status_code_v1003 = -3;
        if (!is_web_render_idle_v1003)
            current_web_render_status_code_v1003 = web_render_status_code_v1003;
    } else {
        current_web_render_status_code_v1003 = 0;
    }
    if (is_web_render_connected_v1003) {
        if (value_15 != web_render_published_state_v1003)
            goto LABEL_81;
    LABEL_80:
        if (current_web_render_status_code_v1003 == HIGH32(web_render_info_masked_v1003))
            goto LABEL_82;
        goto LABEL_81;
    }
    web_render_send_reset_v1003 = 0;
    if (value_15 == web_render_published_state_v1003)
        goto LABEL_80;
LABEL_81:
    current_web_menu_request_number_v1003_3 = 1;
    web_render_published_state_v1003 = value_15;
    HIGH32(web_render_info_masked_v1003) = current_web_render_status_code_v1003;
LABEL_82:
    value_16 = current_web_render_update_count_v1003_2 <= web_render_frame_counter_v1003_3;
    value_17 = current_web_render_update_count_v1003_2 - web_render_frame_counter_v1003_3;
    if (value_16)
        goto LABEL_93;
    ++web_render_request_count_v1003;
    if ((uint32)write_menu_memory_947c0(web_render_game_box_v1003 + 4120, &web_render_request_count_v1003, 4u))
        return 0xFFFFFFFFLL;
    menu_memory_908c0 = read_menu_memory_908c0(pointer_3, web_menu_box_v1003, 4u);
    result = 0;
    if (!menu_memory_908c0 && web_menu_box_v1003[0] == 1128416855) {
        value_18 = value_21;
        if ((uint32)write_game_memory_paged_dfe60(web_render_frame_counter_v1003_3 * (uint64)value_21 + web_render_game_box_v1003 + 0x2000,
                                                  data_35e75c0, value_21 * value_17))
            return 0xFFFFFFFFLL;
        web_browser_int_35e7c34 = v_pshuflw((Vec128)(uint64)web_browser_data_35e75b0, 232).m128i_u32[0];
        web_browser_int_35e7c38 = value_18;
        web_browser_short_35e7c3c = current_web_render_frame_width_v1003;
        web_browser_short_35e7c3e = web_render_frame_counter_v1003_3;
        web_browser_short_35e7c40 = value_22 - current_web_render_frame_width_v1003;
        web_browser_short_35e7c42 = value_17;
        if (!web_render_send_reset_v1003 && is_web_render_connected_v1003) {
            web_render_send_reset_v1003 = 1;
            web_render_published_state_v1003 = 2;
        }
        ++web_render_state_serial_v1003;
        web_render_page_address_v1003 = value_4;
        if ((uint32)publish_webrender_status())
            return 0xFFFFFFFFLL;
        ++web_render_request_count_v1003;
        write_menu_memory_2 = write_menu_memory_947c0(web_render_game_box_v1003 + 4120, &web_render_request_count_v1003, 4u);
        result = 0xFFFFFFFFLL;
        if (!write_menu_memory_2) {
            current_web_menu_request_number_v1003_3 = 0;
            web_browser_long_35e7c08 = value_4;
            web_render_wanted_setting_v1003 = value_23;
        LABEL_93:
            if (web_browser_int_5234654 && is_web_render_connected_v1003 && web_browser_int_35e8288 != web_render_wanted_setting_v1003 &&
                !(uint32)send_webrender_message((void *)(uint32)web_render_socket_v1003, 0x82u, &web_render_wanted_setting_v1003, 4)) {
                web_browser_int_35e8288 = web_render_wanted_setting_v1003;
            }
            if (current_web_menu_request_number_v1003_3) {
                ++web_render_state_serial_v1003;
                web_render_page_address_v1003 = value_4;
                return publish_webrender_status();
            } else {
                result = 0;
                if ((uint64)(value_4 - web_render_page_address_v1003) >= 0xC8) {
                    ++web_render_state_serial_v1003;
                    web_render_page_address_v1003 = value_4;
                    return write_menu_memory_947c0(web_render_game_box_v1003 + 4112, &web_render_state_serial_v1003, 4u);
                }
            }
        }
    }
    return result;
}

extern Vec256 ymmword_4DF0B58;

// Cancels and joins the web fetch thread.
void stop_web_fetch_thread_924a0(void) {
    if (is_web_fetch_started_v1003) {
        is_web_fetch_cancelled_v1003 = 1;
        if (web_fetch_connection_id_v1003 >= 0 && *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0)
            (*(void (**)(void))&ymmword_4DF0B58.m256_f32[4])();
        pthread_join(long_4df0670, 0);
        is_web_fetch_started_v1003 = 0;
    }
}

// Starts the thread that loads a web page.
int64 start_web_fetch_thread_b0010(void) {
    uint32 value_1;
    uint8 buffer_1[24];

    pthread_attr_init(buffer_1);
    pthread_attr_setstacksize(buffer_1, 0x100000u);
    is_web_fetch_done_v1003 = 0;
    is_web_fetch_started_v1003 = 1;
    is_web_fetch_cancelled_v1003 = 0;
    value_1 = pthread_create(&long_4df0670, buffer_1, (void *(*)(void *))web_fetch_thread_b0240, 0);
    pthread_attr_destroy(buffer_1);
    if (value_1)
        is_web_fetch_started_v1003 = 0;
    return value_1;
}

// Probably: writes result values of a web request back to the menu.
int64 publish_web_result_b0140(int64 arg_1, int arg_2, int arg_3, int arg_4) {
    int game_memory_direct, game_memory_direct_2, value_2, value_3;
    uint32 value_1;
    void *pointer_1;
    uint32 buffer_1[5];

    value_2 = arg_2;
    value_3 = arg_3;
    buffer_1[0] = arg_4;
    if (is_direct_memory_access_enabled_v1003)
        game_memory_direct = copy_game_memory_direct_944a0((void *)(arg_1 + 28), (uint32)buffer_1, 4, 1);
    else
        game_memory_direct = write_game_memory_83b50((void *)game_process_pid_v1003, (int)arg_1 + 28, buffer_1, 4);
    value_1 = -1;
    if (!game_memory_direct) {
        if (is_direct_memory_access_enabled_v1003) {
            if ((uint32)copy_game_memory_direct_944a0((void *)(arg_1 + 32), (uint32)&value_3, 4, 1))
                return value_1;
        } else if ((uint32)write_game_memory_83b50((void *)game_process_pid_v1003, (int)arg_1 + 32, &value_3, 4)) {
            return value_1;
        }
        pointer_1 = (void *)(arg_1 + 12);
        if (is_direct_memory_access_enabled_v1003)
            game_memory_direct_2 = copy_game_memory_direct_944a0(pointer_1, (uint32)&value_2, 4, 1);
        else
            game_memory_direct_2 = write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)pointer_1, &value_2, 4);
        return (uint32) - (game_memory_direct_2 != 0);
    }
    return value_1;
}

// Loads the requested page or runs probe addresses and logs the results. Careful: this C does not know where the
// original gets al from; the ELF uses the exact code.
void *web_fetch_thread_b0240() {
    char value_1;
    char *current_web_request_url_v1003;
    char *text_1;

    LOW32(web_fetch_system_error_v1003) = 0;
    if (HIGH32(web_request_limits_v1003)) {
        if (web_request_url_v1003) {
            current_web_request_url_v1003 = &web_request_url_v1003;
            do {
                text_1 = &current_web_request_url_v1003[strcspn(current_web_request_url_v1003, "\n")];
                if (!*text_1 || (*text_1 = 0, ++text_1, *current_web_request_url_v1003)) {
                    load_web_page_b0340(current_web_request_url_v1003, web_request_type_v1003, web_request_limits_v1003);
                    log_printf_7eef0("web: probe %s: %s %d (system 0x%x)", value_1);
                }
                current_web_request_url_v1003 = text_1;
            } while (*text_1);
        }
    } else {
        web_fetch_result_v1003 = load_web_page_b0340(&web_request_url_v1003, web_request_type_v1003, web_request_limits_v1003);
    }
    is_web_fetch_done_v1003 = 1;
    return 0;
}

extern Vec256 ymmword_4E4BA30;
extern Vec256 ymmword_4E4BA50;
extern Vec256 ymmword_4E4BA70;
extern Vec256 ymmword_4E4BA90;
extern Vec256 ymmword_4E4BAB0;
extern Vec256 ymmword_4E4BAD0;
extern Vec256 ymmword_4E4B9D0;

// Turns an address or search into a fetched, laid out page for the menu.
int64 load_web_page_b0340(int64 arg_1, uint32 arg_2, uint32 arg_3) {
    Vec256 vector_1, vector_2;
    uint32 value_1, value_18, value_20, value_23, detect_page_charset_2, detect_page_charset_3, value_27, value_32, value_38, value_39,
        detect_page_charset_4, value_42, value_43, value_51;
    uint32 value_52, value_53, value_61, value_89, value_90, value_95, value_97;
    uint64 value_2, value_3, value_12, value_13, value_35, value_54, value_55, value_63, value_64, value_65, value_66, value_67, value_83,
        value_91;
    int64 result, value_7, value_9, value_10, value_11, sys_strcasestr_2, value_25, value_29, value_33, value_40, value_41, value_44,
        value_47, value_48;
    int64 value_50, malloc_thunk_2, decode_jpeg_2, malloc_thunk_4, value_59, value_62, value_68, value_69, value_70, value_71, value_72,
        value_74, value_75, value_76;
    int64 value_77, value_78, value_80, value_81, value_84, value_85, value_86, value_87, value_96, n, value_98;
    int value_4, url_b23f0, current_web_text_buffer_v1003, value_14, value_15, current_web_redirect_value_v1003, value_16, value_19,
        value_21, value_22, value_24, value_28, value_30, current_web_page_text_length_v1003;
    int value_36, value_37, pack_page_document_2, value_46, value_56, value_57, value_58, value_60, value_79, value_82, value_88, value_92,
        value_93, value_94;
    int value_99;
    char value_5, value_8, value_26, value_31, current_web_page_title_v1003, value_34, value_49;
    uint8 value_6, value_73;
    bool value_17, value_45;
    Vec256 vector_3, vector_4, vector_5;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    char *current_web_text_buffer_v1003_2;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text_8;
    char *text_9;
    char *text_10;
    char *text_11;
    char *current_web_text_buffer_v1003_3;
    void *gunzip_http_body_2;
    void *gunzip_http_body_3;
    void *gunzip_http_body_4;
    char *current_web_layout_buffer_v1003;
    char *current_web_layout_buffer_v1003_2;
    char *current_web_layout_buffer_v1003_3;
    char *current_web_layout_buffer_v1003_4;
    char *current_web_page_title_v1003_2;
    char *text_12;
    char *text_13;
    char *current_web_final_url_v1003;
    char *current_web_final_url_v1003_2;
    char *current_web_text_buffer_v1003_4;
    char *current_web_layout_buffer_v1003_5;
    char *current_web_text_buffer_v1003_5;
    char *current_web_layout_buffer_v1003_6;
    Vec256 *current_web_page_palette_tail_v1003;
    char *current_web_text_buffer_v1003_6;
    char *text_14;
    void *malloc_thunk_3;
    char *current_web_final_url_v1003_3;
    Vec256 *current_web_page_palette_tail_v1003_2;
    Vec256 *current_web_page_palette_tail_v1003_3;
    char *text_15;
    char *text_16;
    char *text_17;
    char s[8];
    void *ptr_;
    uint32 buffer_1[3];
    char *text_18;
    char *text_19;
    uint32 buffer_2[13];

    value_1 = arg_2;
    if (!web_text_buffer_v1003) {
        web_text_buffer_v1003 = (char *)malloc_thunk(2097153);
        result = 4294967286LL;
        if (!web_text_buffer_v1003)
            return result;
        web_layout_buffer_v1003 = (char *)malloc_thunk(6291457);
        if (!web_layout_buffer_v1003)
            return 4294967286LL;
        *(uint64 *)&web_work_buffer_v1003 = malloc_thunk(3145728);
        if (!*(uint64 *)&web_work_buffer_v1003)
            return 4294967286LL;
        web_page_buffer_v1003 = malloc_thunk(0x400000);
        result = 4294967286LL;
        if (!web_page_buffer_v1003)
            return result;
    }
    if (!(uint32)init_web_libraries_b1990()) {
        LOW32(web_fetch_system_error_v1003) = http_version_setting_v1003;
        return 4294967293LL;
    }
    text_1 = (char *)(arg_1 - 1);
    do
        value_17 = *++text_1 == 32;
    while (value_17);
    value_2 = strlen(text_1);
    if (!value_2)
        return 0xFFFFFFFFLL;
    while (text_1[value_2 - 1] == 32) {
        if (!--value_2)
            return 0xFFFFFFFFLL;
    }
    value_97 = arg_3;
    value_3 = value_2;
    snprintf(s, 0x400u, "%.*s", value_2, text_1);
    text_2 = strstr(s, "://");
    LOW32(text_19) = arg_2;
    if (!text_2) {
        text_3 = strchr(s, 32);
        *(uint64 *)&buffer_2[1] = arg_1;
        if (!text_3) {
            if (strchr(s, 46) || !strncasecmp(s, "localhost", 9u)) {
                snprintf(web_full_url_v1003, 0x400u, "https://%s", s);
                value_5 = 1;
                goto LABEL_36;
            }
            result = 0xFFFFFFFFLL;
            if (value_3 > 0x100)
                return result;
        }
        vector_1 = (Vec256)web_browser_block_a7f88c;
        value_6 = s[0];
        value_7 = 36;
        strcpy(web_full_url_v1003, "https://html.duckduckgo.com/html/?q=");
        if (!s[0]) {
        LABEL_33:
            value_1 = (uint32)text_19;
            value_5 = 0;
            web_full_url_v1003[value_7] = 0;
            goto LABEL_36;
        }
        text_4 = &s[1];
        while (!isalnum(value_6) && !memchr("-_.~", value_6, 5u)) {
            if (value_6 == 32) {
                web_full_url_v1003[value_7] = 43;
                goto LABEL_26;
            }
            web_full_url_v1003[value_7] = 37;
            value_8 = a0123456789abcd_1[value_6 & 0xF];
            web_full_url_v1003[value_7 + 1] = a0123456789abcd_1[value_6 >> 4];
            web_full_url_v1003[value_7 + 2] = value_8;
            value_7 += 3;
        LABEL_27:
            value_6 = *text_4;
            if (*text_4) {
                ++text_4;
                if ((uint64)(value_7 + 4) < 0x400)
                    continue;
            }
            goto LABEL_33;
        }
        web_full_url_v1003[value_7] = value_6;
    LABEL_26:
        ++value_7;
        goto LABEL_27;
    }
    if (strncasecmp(s, "http:", 5u)) {
        value_4 = strncasecmp(s, "https:", 6u);
        result = 4294967288LL;
        if (value_4)
            return result;
    }
    *(uint64 *)&buffer_2[1] = arg_1;
    value_5 = 0;
    snprintf(web_full_url_v1003, 0x400u, "%s", s);
LABEL_36:
    is_web_certificate_unchecked_v1003 = (value_1 >> 1) & 1;
    http_certificate_error_v1003 = 0;
    web_browser_int_4df1448 = 0;
    web_certificate_state_v1003 = 0;
    clock_gettime(4, s);
    value_9 = 1000LL * *(uint64 *)s;
    http_last_status_v1003 = 0;
    value_10 = value_83 / 0xF4240 + 1000LL * *(uint64 *)s + 25000;
    value_91 = value_83 / 0xF4240;
    url_b23f0 = http_fetch_url_b23f0((uint32)web_full_url_v1003, (uint32)web_text_buffer_v1003, 0x200000, (uint32)buffer_2,
                                     (uint32)&value_99, (uint32)&web_content_type_v1003, 128, web_final_url_v1003, (int64)buffer_1,
                                     (int64)&web_fetch_system_error_v1003, value_10, 0);
    if (value_5 && url_b23f0 == -3 && is_web_library_ready_v1003) {
        value_11 = *(uint64 *)&buffer_2[1];
        value_12 = strspn(*(char **)&buffer_2[1], " ");
        snprintf(web_full_url_v1003, 0x400u, "http://%s", (char *)(value_12 + value_11));
        value_13 = strcspn(web_full_url_v1003, " ");
        current_web_text_buffer_v1003 = (int)web_text_buffer_v1003;
        web_full_url_v1003[value_13] = 0;
        url_b23f0 = http_fetch_url_b23f0((uint32)web_full_url_v1003, current_web_text_buffer_v1003, 0x200000, (uint32)buffer_2,
                                         (uint32)&value_99, (uint32)&web_content_type_v1003, 128, web_final_url_v1003, (int64)buffer_1,
                                         (int64)&web_fetch_system_error_v1003, value_10, 0);
    }
    value_91 += value_9;
    value_14 = value_99;
    n = buffer_2[0];
    if (!url_b23f0) {
        current_web_text_buffer_v1003_2 = web_text_buffer_v1003;
        url_b23f0 = 0;
        web_text_buffer_v1003[buffer_2[0]] = 0;
        if (value_14 == 202) {
            value_14 = 202;
            if (strstr(web_final_url_v1003, "duckduckgo.com/html")) {
                value_17 = strstr(current_web_text_buffer_v1003_2, "anomaly") == 0;
                url_b23f0 = 0;
                if (!value_17) {
                    log_printf_7eef0("web: DuckDuckGo answered with its bot check: searching with Bing");
                    text_5 = strchr(web_final_url_v1003, 61);
                    text_6 = &byte_a816a4;
                    if (text_5)
                        text_6 = text_5 + 1;
                    snprintf(web_full_url_v1003, 0x400u, "https://www.bing.com/search?q=%s", text_6);
                    url_b23f0 = http_fetch_url_b23f0((uint32)web_full_url_v1003, (uint32)web_text_buffer_v1003, 0x200000, (uint32)buffer_2,
                                                     (uint32)&value_99, (uint32)&web_content_type_v1003, 128, web_final_url_v1003,
                                                     (int64)buffer_1, (int64)&web_fetch_system_error_v1003, value_10, 0);
                    value_14 = value_99;
                    n = buffer_2[0];
                }
            } else {
                url_b23f0 = 0;
            }
        }
    }
    LOW32(text_18) = url_b23f0;
    text_7 = "error";
    text_8 = " (cut)";
    LOW32(value_98) = value_14;
    value_15 = -url_b23f0;
    if (!url_b23f0) {
        text_7 = "HTTP";
        value_15 = value_14;
    }
    LOW32(value_96) = buffer_1[0];
    if (!buffer_1[0])
        text_8 = &byte_a816a4;
    clock_gettime(4, s);
    current_web_redirect_value_v1003 = web_redirect_value_v1003;
    value_16 = 1000 * *(uint32 *)s - value_91 + value_83 / 0xF4240;
    if (!strncasecmp(web_final_url_v1003, "https:", 6u)) {
        if ((uint32)web_certificate_state_v1003) {
            text_9 = "verified by our roots";
        } else {
            if (http_certificate_error_v1003) {
                value_17 = is_web_certificate_unchecked_v1003 == 0;
                text_10 = "NOT verified";
                text_9 = "NOT verified, opened anyway";
            } else {
                value_17 = web_browser_int_4df1448 == 0;
                text_10 = "checked by the system";
                text_9 = "verified";
            }
            if (value_17)
                text_9 = text_10;
        }
    } else {
        text_9 = "-";
    }
    text_11 = text_7;
    value_18 = n;
    log_printf_7eef0("web: %s -> %s: %s %d, %u bytes%s, %s, %d ms, %d certificates, certificate %s", *(char **)&buffer_2[1],
                     web_final_url_v1003, text_11, value_15, n, text_8, &web_content_type_v1003, value_16, current_web_redirect_value_v1003,
                     text_9);
    result = (uint32)text_18;
    if ((uint32)text_18)
        return result;
    current_web_text_buffer_v1003_3 = web_text_buffer_v1003;
    if (value_18 < 3) {
        value_19 = value_96;
    } else {
        value_19 = value_96;
        if (*web_text_buffer_v1003 == 31 && web_text_buffer_v1003[1] == -117) {
            *(uint32 *)s = 0;
            gunzip_http_body_2 = gunzip_http_body_b3020(web_text_buffer_v1003, value_18, s);
            current_web_text_buffer_v1003_3 = web_text_buffer_v1003;
            if (gunzip_http_body_2) {
                value_20 = *(uint32 *)s;
                gunzip_http_body_3 = gunzip_http_body_2;
                memcpy(web_text_buffer_v1003, gunzip_http_body_2, *(uint32 *)s);
                gunzip_http_body_4 = gunzip_http_body_3;
                buffer_2[0] = value_20;
                value_18 = value_20;
                free_thunk(gunzip_http_body_4);
            }
        }
    }
    current_web_text_buffer_v1003_3[value_18] = 0;
    value_96 = strncasecmp(web_final_url_v1003, "https:", 6u) == 0;
    LOW32(n) = (value_19 != 0) + 2 * value_96;
    value_21 = strncasecmp(&web_content_type_v1003, "image/", 6u);
    value_22 = strncasecmp(&web_content_type_v1003, "text/plain", 0xAu);
    LOW32(text_18) = value_21;
    if (value_22) {
        sys_strcasestr_2 = sys_strcasestr(&web_content_type_v1003, "json");
        value_23 = value_97;
        LOW8(value_24) = sys_strcasestr_2 != 0;
        buffer_2[1] = value_24;
        if (value_21 && !sys_strcasestr_2 && web_content_type_v1003) {
            if (!sys_strcasestr(&web_content_type_v1003, "html") && !sys_strcasestr(&web_content_type_v1003, "xml")) {
                LOW32(web_fetch_system_error_v1003) = value_98;
                log_printf_7eef0("web: %s is %s: not shown", web_final_url_v1003, &web_content_type_v1003);
                return 4294967288LL;
            }
            buffer_2[1] = 0;
        LABEL_81:
            detect_page_charset_2 = detect_page_charset_b3100(current_web_text_buffer_v1003_3, value_18);
            current_web_layout_buffer_v1003 = web_layout_buffer_v1003;
            detect_page_charset_3 = detect_page_charset_2;
            current_web_layout_buffer_v1003_2 = web_layout_buffer_v1003;
            if (value_18) {
                value_25 = 0;
                current_web_layout_buffer_v1003_2 = web_layout_buffer_v1003;
                do {
                    value_26 = current_web_text_buffer_v1003_3[value_25];
                    if (value_26) {
                        if (value_26 < 0 && detect_page_charset_2 != 0) {
                            value_27 =
                                *(uint16 *)(data_a394d0[detect_page_charset_2] + 2LL * (current_web_text_buffer_v1003_3[value_25] & 0x7F));
                            if ((uint16)value_27 > 0x7Fu) {
                                if ((uint16)value_27 > 0x7FFu) {
                                    *current_web_layout_buffer_v1003_2 = ((uint16)value_27 >> 12) | 0xE0;
                                    current_web_layout_buffer_v1003_2[1] = ((uint16)value_27 >> 6) & 0x3F | 0x80;
                                    current_web_layout_buffer_v1003_2[2] = value_27 & 0x3F | 0x80;
                                    current_web_layout_buffer_v1003_2 += 3;
                                } else {
                                    *current_web_layout_buffer_v1003_2 = (value_27 >> 6) | 0xC0;
                                    current_web_layout_buffer_v1003_2[1] = value_27 & 0x3F | 0x80;
                                    current_web_layout_buffer_v1003_2 += 2;
                                }
                                goto LABEL_85;
                            }
                            *current_web_layout_buffer_v1003_2 = value_27;
                        } else {
                            *current_web_layout_buffer_v1003_2 = value_26;
                        }
                    } else {
                        *current_web_layout_buffer_v1003_2 = 32;
                    }
                    ++current_web_layout_buffer_v1003_2;
                LABEL_85:
                    ++value_25;
                } while (value_18 != value_25);
            }
            value_28 = value_96;
            *current_web_layout_buffer_v1003_2 = 0;
            value_29 = current_web_layout_buffer_v1003_2 - current_web_layout_buffer_v1003;
            value_30 = 2 * value_28;
            if (LOW8(buffer_2[1])) {
                layout_plain_text_b40f0(current_web_layout_buffer_v1003, value_29);
                value_31 = (char)text_19;
            } else {
                value_31 = (char)text_19;
                value_32 = ((uint32)text_19 >> 2) & 1;
                ((int64 (*)())layout_html_page_b4250)(current_web_layout_buffer_v1003);
                if (!value_32 && (uint32)web_page_item_count_v1003) {
                    log_printf_7eef0("web: %u bytes of text, %d links: too much, readable mode", web_page_text_length_v1003,
                                     web_page_link_count_v1003);
                    current_web_layout_buffer_v1003_3 = web_layout_buffer_v1003;
                    convert_codepage_to_utf8_b4010(web_text_buffer_v1003, buffer_2[0], detect_page_charset_3, web_layout_buffer_v1003);
                    ((int64 (*)())layout_html_page_b4250)(current_web_layout_buffer_v1003_3);
                }
                current_web_page_text_length_v1003 = web_page_text_length_v1003;
                if (HIGH32(web_page_item_count_v1003) == 0 || (uint32)web_page_text_length_v1003 >= 0x100) {
                LABEL_102:
                    value_33 = value_30 | 1u;
                    current_web_page_title_v1003 = web_page_title_v1003;
                    if (!(uint32)web_page_item_count_v1003)
                        value_33 = (uint32)n;
                    if (!current_web_page_text_length_v1003) {
                        current_web_page_title_v1003_2 = &web_page_title_v1003;
                        if (!web_page_title_v1003)
                            current_web_page_title_v1003_2 = web_final_url_v1003;
                        value_34 = *current_web_page_title_v1003_2;
                        if (*current_web_page_title_v1003_2) {
                            text_12 = current_web_page_title_v1003_2 + 1;
                            value_35 = 0;
                            do {
                                if (value_34 == 123) {
                                    *(uint16 *)&s[value_35] = 31611;
                                    s[value_35 + 2] = 125;
                                    value_35 += 3LL;
                                } else {
                                    s[value_35++] = value_34;
                                }
                                value_34 = *text_12;
                                if (!*text_12)
                                    break;
                                ++text_12;
                            } while (value_35 < 0xFC);
                        } else {
                            value_35 = 0;
                        }
                        s[value_35] = 0;
                        web_page_text_length_v1003 = snprintf(web_page_output_v1003, 0x30000u,
                                                              "# %s\n"
                                                              "> This page shows nothing without JavaScript, which the phone's browser "
                                                              "does not run. Try the site's mobile or lite version, or a search.\n",
                                                              s);
                        log_printf_7eef0("web: %s has no text without JavaScript: title and a note shown", web_final_url_v1003);
                        current_web_page_title_v1003 = web_page_title_v1003;
                    }
                    if (current_web_page_title_v1003)
                        goto LABEL_122;
                    goto LABEL_119;
                }
                current_web_layout_buffer_v1003_4 = web_layout_buffer_v1003;
                convert_codepage_to_utf8_b4010(web_text_buffer_v1003, buffer_2[0], detect_page_charset_3, web_layout_buffer_v1003);
                ((int64 (*)())layout_html_page_b4250)(current_web_layout_buffer_v1003_4);
            }
            current_web_page_text_length_v1003 = web_page_text_length_v1003;
            goto LABEL_102;
        }
    } else {
        value_23 = value_97;
        buffer_2[1] = 1;
    }
    if (value_21)
        goto LABEL_81;
    web_page_link_count_v1003 = 0;
    *(uint32 *)web_page_line_count_v1003 = 1;
    web_page_title_v1003 = 0;
    LOW32(web_page_item_count_v1003) = 0;
    strcpy(web_page_output_v1003, "{p:0}\n");
    web_page_text_length_v1003 = 6;
    web_browser_int_4e4b404 = 0;
    web_browser_int_4e4b464 = -1;
    web_browser_byte_4e2145c = 0;
    is_web_page_truncated_v1003 = 1;
    value_33 = (uint32)n;
LABEL_119:
    text_13 = strstr(web_final_url_v1003, "://");
    current_web_final_url_v1003 = text_13 + 3;
    if (!text_13)
        current_web_final_url_v1003 = web_final_url_v1003;
    value_36 = strcspn(current_web_final_url_v1003, "/?#:");
    current_web_final_url_v1003_2 = current_web_final_url_v1003;
    value_31 = (char)text_19;
    snprintf(&web_page_title_v1003, 0x100u, "%.*s", value_36, current_web_final_url_v1003_2);
LABEL_122:
    value_37 = value_99;
    value_38 = 0x400000;
    vector_2 = v256_pcmpeqd(vector_1, vector_1);
    if (value_23 < 0x400000)
        value_38 = value_23;
    web_browser_block_4e4ba10 = (Vec256)vector_2;
    web_browser_block_4e4b9f0 = (Vec256)vector_2;
    web_page_palette_v1003 = (Vec256)vector_2;
    *(uint128 *)ymmword_4E4BA30.m256_f32 = 0u;
    *(uint128 *)&ymmword_4E4BA30.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4E4BA50.m256_f32 = 0u;
    *(uint128 *)&ymmword_4E4BA50.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4E4BA70.m256_f32 = 0u;
    *(uint128 *)&ymmword_4E4BA70.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4E4BA90.m256_f32 = 0u;
    *(uint128 *)&ymmword_4E4BA90.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4E4BAB0.m256_f32 = 0u;
    *(uint128 *)&ymmword_4E4BAB0.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4E4BAD0.m256_f32 = 0u;
    *(uint128 *)&ymmword_4E4BAD0.m256_f32[4] = 0u;
    value_39 = value_38;
    pack_page_document_2 = pack_page_document_b5f50(value_99, value_33, value_38, 0);
    value_95 = value_39;
    if (pack_page_document_2 && !((HIGH32(web_page_item_count_v1003) != 0) | buffer_2[1] & 1 | ((uint32)text_18 == 0))) {
        log_printf_7eef0("web: %u bytes of text, %d links: too big for the phone's %u KB, readable mode", web_page_text_length_v1003,
                         web_page_link_count_v1003, value_39 >> 10);
        value_40 = value_33;
        current_web_text_buffer_v1003_4 = web_text_buffer_v1003;
        value_41 = buffer_2[0];
        detect_page_charset_4 = detect_page_charset_b3100(web_text_buffer_v1003, buffer_2[0]);
        current_web_layout_buffer_v1003_5 = web_layout_buffer_v1003;
        current_web_text_buffer_v1003_5 = current_web_text_buffer_v1003_4;
        value_33 = value_40;
        value_39 = value_95;
        convert_codepage_to_utf8_b4010(current_web_text_buffer_v1003_5, value_41, detect_page_charset_4, web_layout_buffer_v1003);
        current_web_layout_buffer_v1003_6 = current_web_layout_buffer_v1003_5;
        value_31 = (char)text_19;
        ((int64 (*)())layout_html_page_b4250)(current_web_layout_buffer_v1003_6);
        pack_page_document_b5f50(value_37, value_33, value_39, 0);
    }
    value_42 = AT(uint32, web_page_buffer_v1003, 8) + 300 * *(uint32 *)web_page_line_count_v1003 + 128;
    value_43 = value_39 - value_42;
    if (value_39 < value_42)
        value_43 = 0;
    clock_gettime(4, s);
    if (*(int *)web_page_line_count_v1003 <= 0) {
        result = 4294967196LL;
        if (is_web_fetch_cancelled_v1003)
            return result;
        goto LABEL_193;
    }
    value_96 = value_33;
    value_44 = *(uint64 *)s;
    current_web_page_palette_tail_v1003 = &web_page_palette_tail_v1003;
    value_89 = value_43;
    value_87 = 0;
    value_98 = *(uint64 *)s;
    value_45 = value_43 < 0x1000;
    value_46 = (int)text_18;
    n = 0;
    value_47 = 0;
    value_48 = 0;
    value_49 = ((uint8)(value_31 & 8) >> 3) | value_45;
    value_50 = 1;
    LOW8(text_19) = value_49;
    do {
        ymmword_4E4B9D0.m256_f32[value_47] = 0.0;
        if (!value_49 && !is_web_fetch_cancelled_v1003) {
            *(uint64 *)&buffer_2[1] = value_48;
            clock_gettime(4, s);
            if (value_83 / 0xF4240 - n + 1000 * (*(uint64 *)s - value_44) > 0x3A98)
                goto LABEL_134;
            value_51 = buffer_2[0];
            current_web_text_buffer_v1003_6 = web_text_buffer_v1003;
            value_93 = 0;
            value_94 = 0;
            value_88 = 0;
            value_92 = buffer_2[0];
            if (!value_46)
                goto LABEL_140;
            current_web_text_buffer_v1003_6 = *(char **)&web_work_buffer_v1003;
            text_14 = &web_page_output_v1003[*(uint32 *)&web_page_output_v1003[value_47 * 4 + 368460] + 196612];
            clock_gettime(4, s);
            if ((uint32)http_fetch_url_b23f0((uint32)text_14, (uint32)current_web_text_buffer_v1003_6, 3145728, (uint32)&value_92,
                                             (uint32)&value_93, (uint32)&value_82, 64, s, (int64)&value_94, (int64)&value_88,
                                             1000LL * *(uint64 *)s + value_83 / 0xF4240 + 6000, 1)) {
                value_46 = (int)text_18;
                value_44 = value_98;
            LABEL_134:
                value_49 = (char)text_19;
                value_48 = *(uint64 *)&buffer_2[1];
                goto LABEL_164;
            }
            value_49 = (char)text_19;
            value_48 = *(uint64 *)&buffer_2[1];
            if (value_93 != 200) {
                value_46 = (int)text_18;
                value_44 = value_98;
                goto LABEL_164;
            }
            value_46 = (int)text_18;
            if (!value_94) {
                value_51 = value_92;
            LABEL_140:
                buffer_1[1] = 0;
                buffer_1[2] = 0;
                if (value_51 < 9) {
                    if (value_51 < 4)
                        goto LABEL_159;
                } else if (*(uint32 *)current_web_text_buffer_v1003_6 == 1196314761) {
                    value_52 = value_51;
                    value_84 = 0;
                    memset(&vector_3, 0, sizeof(vector_3));
                    memset(&vector_5, 0, sizeof(vector_5));
                    memset(&vector_4, 0, sizeof(vector_4));
                    LOW32(vector_3.m256_f32[2]) = 1;
                    if ((uint32)png_image_begin_read_from_memory(&vector_3, current_web_text_buffer_v1003_6, value_51)) {
                        if (LOW32(vector_3.m256_f32[3]) < 0x1001 && LOW32(vector_3.m256_f32[4]) < 0x1001 &&
                            (malloc_thunk_2 = malloc_thunk((uint32)(3 * LOW32(vector_3.m256_f32[4]) * LOW32(vector_3.m256_f32[3])))) != 0) {
                            malloc_thunk_3 = (void *)malloc_thunk_2;
                            LOW32(vector_3.m256_f32[5]) = 2;
                            if ((uint32)png_image_finish_read(&vector_3, &web_browser_data_b4bcfc, malloc_thunk_2, 0, 0)) {
                                value_51 = value_52;
                                *(uint64 *)&buffer_1[1] = *(uint64 *)&vector_3.m256_f32[3];
                                goto LABEL_156;
                            }
                            free_thunk(malloc_thunk_3);
                        } else {
                            png_image_free((int64 **)&vector_3);
                        }
                    }
                    malloc_thunk_3 = 0;
                    value_51 = value_52;
                LABEL_156:
                    value_46 = (int)text_18;
                    if (malloc_thunk_3) {
                        if (buffer_1[1] < 32LL || buffer_1[2] < 32) {
                            free_thunk(malloc_thunk_3);
                            value_44 = value_98;
                            value_48 = *(uint64 *)&buffer_2[1];
                            ymmword_4E4B9D0.m256_f32[value_47] = NAN;
                        LABEL_163:
                            value_49 = (char)text_19;
                            goto LABEL_164;
                        }
                        ptr_ = malloc_thunk_3;
                        value_54 = 256;
                        if (buffer_1[1] < 0x100u)
                            value_54 = buffer_1[1];
                        if (((buffer_1[2] * value_54) & 0x1FF00000000LL) != 0)
                            value_55 = buffer_1[2] * value_54 / buffer_1[1];
                        else
                            LOW32(value_55) = (uint32)(buffer_1[2] * value_54) / buffer_1[1];
                        if ((int)value_55 < 193) {
                            if ((int)value_54 >= 2)
                                goto LABEL_180;
                        } else {
                            if ((uint64)(192LL * buffer_1[1]) >> 32)
                                value_54 = 192LL * buffer_1[1] / (uint64)buffer_1[2];
                            else
                                LOW32(value_54) = (uint32)(192 * buffer_1[1]) / buffer_1[2];
                            LOW32(value_55) = 192;
                            if ((int)value_54 >= 2) {
                            LABEL_180:
                                if ((int)value_55 < 2)
                                LABEL_181:
                                    LOW32(value_55) = 1;
                            LABEL_182:
                                value_90 = value_87 + 4 * value_55 * value_54;
                                if (value_90 <= value_89) {
                                    value_85 = buffer_1[1];
                                    value_86 = buffer_1[2];
                                    malloc_thunk_4 = malloc_thunk((uint32)(4 * value_55 * value_54));
                                    value_56 = value_86;
                                    value_57 = value_85;
                                    *(uint64 *)current_web_page_palette_tail_v1003->m256_f32 = malloc_thunk_4;
                                    if (malloc_thunk_4) {
                                        downscale_image_b6d30(ptr_, value_57, value_56, value_54, value_55, malloc_thunk_4);
                                        free_thunk(ptr_);
                                        value_58 = buffer_2[1];
                                        LOW32(ymmword_4E4B9D0.m256_f32[value_47]) = 1;
                                        *((uint16 *)&web_page_image_sizes_v1003 + 4 * value_58) = value_54;
                                        *((uint16 *)&web_page_image_sizes_v1003 + 4 * value_58 + 1) = value_55;
                                        value_46 = (int)text_18;
                                        value_44 = value_98;
                                        *((uint32 *)&web_page_image_sizes_v1003 + 2 * value_58 + 1) = 0;
                                        value_48 = (uint32)(value_58 + 1);
                                        value_87 = value_90;
                                        goto LABEL_163;
                                    }
                                }
                                free_thunk(ptr_);
                                value_46 = (int)text_18;
                            LABEL_162:
                                value_44 = value_98;
                                value_48 = *(uint64 *)&buffer_2[1];
                                goto LABEL_163;
                            }
                        }
                        LOW32(value_54) = 1;
                        if ((int)value_55 < 2)
                            goto LABEL_181;
                        goto LABEL_182;
                    }
                LABEL_159:
                    current_web_final_url_v1003_3 = web_final_url_v1003;
                    if (value_46)
                        current_web_final_url_v1003_3 =
                            &web_page_output_v1003[*(uint32 *)&web_page_output_v1003[value_47 * 4 + 368460] + 196612];
                    log_printf_7eef0("web: picture %s not decoded (%u bytes: progressive JPEG, WebP, GIF...)",
                                     current_web_final_url_v1003_3, value_51);
                    goto LABEL_162;
                }
                if (*current_web_text_buffer_v1003_6 == -1 && current_web_text_buffer_v1003_6[1] == -40) {
                    value_53 = value_51;
                    vector_3.m256_f32[0] = 0.0;
                    decode_jpeg_2 =
                        ((int64 (*)())decode_jpeg)(current_web_text_buffer_v1003_6, value_51, &buffer_1[1], &buffer_1[2], &vector_3, 0.0);
                    value_51 = value_53;
                    malloc_thunk_3 = (void *)decode_jpeg_2;
                    goto LABEL_156;
                }
                goto LABEL_159;
            }
            value_44 = value_98;
        }
    LABEL_164:
        if (value_50 >= *(int *)web_page_line_count_v1003)
            break;
        ++value_47;
        current_web_page_palette_tail_v1003 = (Vec256 *)((char *)current_web_page_palette_tail_v1003 + 8);
        ++value_50;
    } while ((int)value_48 < 8);
    LOW32(value_33) = value_96;
    value_39 = value_95;
    if (is_web_fetch_cancelled_v1003) {
        result = 4294967196LL;
        if (*(int *)web_page_line_count_v1003 > 0) {
            current_web_page_palette_tail_v1003_2 = &web_page_palette_tail_v1003;
            value_59 = 0;
            do {
                free_thunk(*(uint64 *)current_web_page_palette_tail_v1003_2->m256_f32);
                ++value_59;
                current_web_page_palette_tail_v1003_2 = (Vec256 *)((char *)current_web_page_palette_tail_v1003_2 + 8);
            } while (value_59 < *(int *)web_page_line_count_v1003);
            return 4294967196LL;
        }
        return result;
    }
LABEL_193:
    current_web_page_palette_tail_v1003_3 = &web_page_palette_tail_v1003;
    pack_page_document_b5f50(value_99, value_33, value_39, &web_page_palette_tail_v1003);
    value_60 = *(uint32 *)web_page_line_count_v1003;
    if (*(int *)web_page_line_count_v1003 > 0) {
        value_61 = value_39;
        value_62 = 0;
        do {
            free_thunk(*(uint64 *)current_web_page_palette_tail_v1003_3->m256_f32);
            value_60 = *(uint32 *)web_page_line_count_v1003;
            ++value_62;
            current_web_page_palette_tail_v1003_3 = (Vec256 *)((char *)current_web_page_palette_tail_v1003_3 + 8);
        } while (value_62 < *(int *)web_page_line_count_v1003);
        value_39 = value_61;
    }
    value_63 = AT(uint32, web_page_buffer_v1003, 8);
    web_page_size_v1003 = AT(uint32, web_page_buffer_v1003, 8);
    if (value_97 < 0x48)
        goto LABEL_214;
    if (*(uint32 *)web_page_buffer_v1003 != 1129268311)
        goto LABEL_214;
    if (AT(uint32, web_page_buffer_v1003, 4) != 1 || (uint32)value_63 > value_39)
        goto LABEL_214;
    if ((uint32)value_63 < 0x48)
        goto LABEL_214;
    value_64 = AT(uint32, web_page_buffer_v1003, 24);
    if (value_64 > 0x1770)
        goto LABEL_214;
    value_65 = AT(uint32, web_page_buffer_v1003, 32);
    if (value_65 > 0x258 || (value_66 = AT(uint32, web_page_buffer_v1003, 40), value_66 > 8) ||
        (text_15 = (char *)AT(uint32, web_page_buffer_v1003, 48), value_67 = AT(uint32, web_page_buffer_v1003, 52),
         (uint64)&text_15[value_67] > value_63) ||
        (value_68 = AT(uint32, web_page_buffer_v1003, 28), (value_68 & 3) != 0) ||
        (value_69 = AT(uint32, web_page_buffer_v1003, 36), (value_69 & 3) != 0) ||
        (value_70 = AT(uint32, web_page_buffer_v1003, 44), (value_70 & 3) != 0) || value_68 + 16 * value_64 > value_63 ||
        value_69 + 4 * value_65 > value_63 || value_70 + 8 * value_66 > value_63 ||
        AT(uint32, web_page_buffer_v1003, 16) >= (uint32)value_67 ||
        (*(uint64 *)&buffer_2[1] = AT(uint32, web_page_buffer_v1003, 20), buffer_2[1] >= (uint32)value_67) ||
        text_15[value_67 - 1 + web_page_buffer_v1003]) {
    LABEL_214:
        log_line_7ede0("web: BUG: the document failed wd_ok");
        return 4294967287LL;
    }
    text_19 = text_15;
    if (value_64) {
        value_71 = value_68 + web_page_buffer_v1003 + 14;
        value_72 = 0;
        do {
            value_73 = AT(uint8, value_71, value_72);
            if (value_73 > 0xBu || *(uint16 *)(value_71 + value_72 - 2) > (uint16)value_65)
                goto LABEL_214;
            value_74 = *(uint32 *)(value_71 + value_72 - 14);
            if (value_73 == 11) {
                if ((uint32)value_74 >= (uint32)value_66)
                    goto LABEL_214;
            } else if (value_74 + (uint64) * (uint32 *)(value_71 + value_72 - 10) > value_67) {
                goto LABEL_214;
            }
            value_72 += 16;
        } while (16 * value_64 != value_72);
    }
    if (value_65) {
        value_75 = web_page_buffer_v1003 + value_69;
        value_76 = 0;
        while (*(uint32 *)(value_75 + 4 * value_76) < (uint32)value_67) {
            if (value_65 == ++value_76)
                goto LABEL_229;
        }
        goto LABEL_214;
    }
LABEL_229:
    if (value_66) {
        value_77 = value_70 + web_page_buffer_v1003 + 4;
        value_78 = 0;
        do {
            value_79 = *(uint16 *)(value_70 + web_page_buffer_v1003 + 8 * value_78);
            if (!*(uint16 *)(value_70 + web_page_buffer_v1003 + 8 * value_78))
                goto LABEL_214;
            if ((uint16)value_79 > 0x200u)
                goto LABEL_214;
            value_80 = *(uint16 *)(value_77 + 8 * value_78 - 2);
            if ((uint16)(value_80 - 513) < 0xFE00u)
                goto LABEL_214;
            value_81 = *(uint32 *)(value_77 + 8 * value_78);
            if (value_81 != 0xFFFFFFFFLL && ((value_81 & 3) != 0 || value_81 + (uint64)(uint32)(4 * value_79) * value_80 > value_63))
                goto LABEL_214;
        } while (value_66 != ++value_78);
    }
    text_16 = ", readable mode";
    LOW32(n) = web_page_link_count_v1003;
    if (!HIGH32(web_page_item_count_v1003))
        text_16 = &byte_a816a4;
    value_17 = (AT(uint8, web_page_buffer_v1003, 68) & 1) == 0;
    text_17 = ", CUT";
    text_19 += *(uint64 *)&buffer_2[1] + web_page_buffer_v1003;
    *(uint64 *)&buffer_2[1] = text_16;
    if (value_17)
        text_17 = &byte_a816a4;
    text_18 = text_17;
    clock_gettime(4, s);
    log_printf_7eef0("web: page \"%s\": %u runs, %u links (of %d), %u of %d pictures, document %u bytes%s%s, %d ms", text_19, value_64,
                     value_65, n, value_66, value_60, value_63, *(char **)&buffer_2[1], text_18,
                     1000 * *(uint32 *)s - value_91 + value_83 / 0xF4240);
    return 0;
}

// Turns a link into an absolute URL, unwrapping search result redirects.
int64 resolve_link_url_b83e0(char *s, int64 arg_1, char *text_1) {
    int64 value_1, result, value_12;
    uint64 value_2, value_3, value_10, value_13, value_14, value_18, value_30, value_31;
    int value_4, value_6, value_8, value_20, value_22, value_24, value_27;
    bool value_5, value_16, value_32;
    uint32 value_7, value_9, value_11, value_21, value_23, value_25, value_28;
    int64 value_15;
    char value_17, value_19, value_26, value_29;
    uint8 *pointer_1;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text;
    char *text_8;
    char *text_9;
    char *text_10;
    char *text_11;
    char *text_12;
    char *text_13;
    char *text_14;
    char *text_15;
    char *text_16;
    char *text_17;
    char *text_18;
    char *text_19;
    char *text_20;
    char src[2048];
    char s1[2048];
    char sa[2048];
    char *haystack;

    pointer_1 = (uint8 *)(arg_1 + 1);
    value_1 = 0x100002600LL;
    while (1) {
        value_2 = (uint8) * (pointer_1 - 1);
        if (value_2 > 0x20)
            goto LABEL_6;
        if (!_bittest64(&value_1, value_2))
            break;
        ++pointer_1;
    }
    if (!*(pointer_1 - 1)) {
    LABEL_15:
        value_3 = 0;
        goto LABEL_16;
    }
LABEL_6:
    value_3 = 0;
    value_4 = 9728;
    do {
        if ((uint8)value_2 > 0xDu || !_bittest(&value_4, (uint8)value_2))
            sa[value_3++] = value_2;
        LOW8(value_2) = *pointer_1;
        if (!*pointer_1)
            break;
        ++pointer_1;
    } while (value_3 < 0x7FF);
    if (!value_3)
        goto LABEL_15;
    while (s1[value_3 + 2047] == 32) {
        if (!--value_3)
            goto LABEL_15;
    }
LABEL_16:
    sa[value_3] = 0;
    text_2 = strchr(sa, 58);
    if (text_2) {
        text_3 = text_2;
        text_4 = strpbrk(sa, "/?#");
        if (text_3 < text_4 || text_4 == 0) {
            value_5 = strncasecmp(sa, "http:", 5u) && strncasecmp(sa, "https:", 6u) != 0;
            result = 0xFFFFFFFFLL;
            if (value_3 <= 0x3FF && !value_5) {
                text_6 = sa;
                text_7 = text_1;
                value_10 = value_3 + 1;
                goto LABEL_35;
            }
            return result;
        }
    }
    if (!strncasecmp(s, "http:", 5u)) {
        value_7 = 5;
    } else {
        value_6 = strncasecmp(s, "https:", 6u);
        result = 0xFFFFFFFFLL;
        if (value_6)
            return result;
        value_7 = 6;
    }
    text_5 = strpbrk(&s[value_7 + 2], "/?#");
    if (!text_5)
        text_5 = &s[value_7 + 2 + strlen(&s[value_7 + 2])];
    if (sa[0] == 47 && sa[1] == 47) {
        value_8 = snprintf(text_1, 0x400u, "%.*s%s", value_7, s, sa);
        goto LABEL_44;
    }
    if (sa[0] != 47) {
        if (sa[0]) {
            if (sa[0] == 63) {
                text = "?#";
                goto LABEL_42;
            }
            if (sa[0] != 35) {
                text_18 = text_5;
                value_30 = strcspn(text_5, "?#");
                if (!value_30)
                    goto LABEL_104;
                value_31 = (uint64)&text_18[value_30];
                text_19 = text_18;
                text_20 = text_18;
                do {
                    value_16 = *text_19++ == 47;
                    if (value_16)
                        text_20 = text_19;
                } while ((uint64)text_19 < value_31);
                if (text_20 == text_18)
                LABEL_104:
                    value_8 = snprintf(text_1, 0x400u, "%.*s/%s", (uint32)((uint32)text_18 - (uint32)s), s, sa);
                else
                    value_8 = snprintf(text_1, 0x400u, "%.*s%s", (uint32)((uint32)text_20 - (uint32)s), s, sa);
                goto LABEL_44;
            }
        }
        text = "#";
    LABEL_42:
        value_9 = strcspn(s, text);
        goto LABEL_43;
    }
    value_9 = (uint32)text_5 - (uint32)s;
LABEL_43:
    value_8 = snprintf(text_1, 0x400u, "%.*s%s", value_9, s, sa);
LABEL_44:
    value_11 = value_8;
    result = 0xFFFFFFFFLL;
    if (value_11 > 0x3FF)
        return result;
    value_12 = 5;
    if (strncasecmp(text_1, "http:", 5u)) {
        value_12 = 0;
        if (!strncasecmp(text_1, "https:", 6u))
            value_12 = 6;
    }
    text_8 = strpbrk(&text_1[value_12 + 2], "/?#");
    result = 0;
    if (!text_8 || *text_8 != 47)
        return result;
    value_13 = strcspn(text_8, "?#");
    text_9 = &text_8[value_13];
    value_14 = value_13;
    snprintf(src, 0x800u, "%s", &text_8[value_13]);
    if (!value_14)
        goto LABEL_73;
    haystack = text_1;
    text_10 = text_8;
    text_11 = text_8;
    do {
        text_12 = text_10 + 1;
        text_13 = text_10;
        text_10 = text_12;
        if (text_12 < text_9) {
            text_10 = text_12;
            do {
                if (*text_10 == 47)
                    break;
                ++text_10;
            } while (text_10 < text_9);
        }
        value_15 = text_10 - text_13;
        if (text_10 - text_13 == 3) {
            if (*text_12 != 46 || text_13[2] != 46) {
            LABEL_53:
                memmove(text_11, text_13, text_10 - text_13);
                text_11 += value_15;
                continue;
            }
            do {
                if (text_11 <= text_8) {
                    text_14 = text_11;
                    if (text_10 != text_9)
                        goto LABEL_69;
                    goto LABEL_71;
                }
                value_16 = *(text_11 - 1) == 47;
                text_14 = --text_11;
            } while (!value_16);
            if (text_10 != text_9) {
            LABEL_69:
                text_11 = text_14;
                continue;
            }
        LABEL_71:
            *text_14 = 47;
            text_11 = text_14 + 1;
        } else {
            if (value_15 != 2 || *text_12 != 46)
                goto LABEL_53;
            if (text_10 == text_9)
                *text_11++ = 47;
        }
    } while (text_10 < text_9);
    text_1 = haystack;
    if (text_11 == text_8) {
    LABEL_73:
        *text_8 = 47;
        text_11 = text_8 + 1;
    }
    strcpy(text_11, src);
    text_15 = strstr(text_1, "duckduckgo.com/l/?");
    if (text_15) {
        text_16 = strstr(text_15, "uddg=");
        if (text_16) {
            value_17 = text_16[5];
            if (value_17) {
                text_17 = text_16 + 5;
                value_18 = 0;
                do {
                    if (value_17 == 38 || value_18 > 0x7FE)
                        break;
                    if (value_17 == 37 &&
                        ((value_20 = text_17[1], value_21 = value_20 - 48, (uint32)(value_20 - 48) < 0xA) ||
                         (value_20 | 0x20u) - 97 <= 5) &&
                        ((value_22 = text_17[2], value_23 = value_22 - 48, (uint32)(value_22 - 48) < 0xA) ||
                         (value_22 | 0x20u) - 97 <= 5)) {
                        if (value_21 >= 0xA) {
                            value_24 = value_20 | 0x20;
                            value_25 = value_24 - 97;
                            value_26 = value_24 - 87;
                            if (value_25 >= 6)
                                value_26 = -1;
                            LOW8(value_21) = value_26;
                        }
                        if (value_23 >= 0xA) {
                            value_27 = value_22 | 0x20;
                            value_28 = value_27 - 97;
                            value_29 = value_27 - 87;
                            if (value_28 >= 6)
                                value_29 = -1;
                            LOW8(value_23) = value_29;
                        }
                        text_17 += 2;
                        value_19 = value_23 | (16 * value_21);
                    } else {
                        value_19 = value_17;
                        if (value_17 == 43)
                            value_19 = 32;
                    }
                    s1[value_18++] = value_19;
                    value_17 = *++text_17;
                } while (value_17);
            } else {
                value_18 = 0;
            }
            s1[value_18] = 0;
            value_32 = !strncasecmp(s1, "http:", 5u) || strncasecmp(s1, "https:", 6u) == 0;
            if (value_32 && value_18 < 0x400) {
                text_6 = s1;
                text_7 = text_1;
                value_10 = value_18 + 1;
            LABEL_35:
                memcpy(text_7, text_6, value_10);
            }
        }
    }
    return 0;
}

// Writes the web renderer status block to the game.
int64 publish_webrender_status(void) {
    if (is_direct_memory_access_enabled_v1003)
        return copy_game_memory_direct_944a0((void *)(web_render_game_box_v1003 + 4096), (uint32)&web_render_status_block_v1003, 1644, 1);
    else
        return write_game_memory_83b50((void *)game_process_pid_v1003, (int)web_render_game_box_v1003 + 4096,
                                       &web_render_status_block_v1003, 1644);
}

extern Vec256 ymmword_AEB480;
extern Vec256 ymmword_AEA4E0;

// Thread that connects to a web render server and receives picture frames.
void *webrender_client_thread() {
    uint64 value_1, value_7, value_16, optlen;
    int sys_getaddrinfo_2, value_2, value_3, value_5, value_8, value_10, value_11, value_17, value_18, value_19, value_20, value_21,
        value_28, value_29;
    int value_31, value_38, value_45, value_50, value_51, value_52, value_53, value_55, value_57, value_58, value_59, value_60, fd;
    uint32 value_4, value_9, value_56;
    int64 value_6, value_12, value_15, value_22, value_23, value_24, value_25, value_30, value_32, value_34, value_35, value_37, value_39,
        value_40;
    int64 value_41, value_42, value_43, value_44, value_46, value_47, value_48, value_49, value_54, value_61, value_62, value_63;
    uint16 value_13, value_14, value_33, value_36;
    float amount_1;
    char value_26;
    bool value_27;
    Vec128 vector_1;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5;
    Vec256 optval, vector_2, dest, vector_3;
    char *malloc_thunk_2;
    void *decode_jpeg_2;
    char *text_1;
    char *text_2;
    void *pointer_1;
    char *text_3;
    char s[32];
    int128 *pointer_2;
    char *text_4;
    void *src;
    void *pointer_3;
    char buffer_1[36];
    uint64 buf[13];
    void *ptr_;
    void *malloc_thunk_3;

    malloc_thunk_3 = (void *)malloc_thunk(0x400000);
    if (!malloc_thunk_3 || !is_web_render_running_v1003)
        goto LABEL_109;
    value_1 = 0;
    LOW32(value_63) = 0;
    text_4 = (char *)malloc_thunk_3 + 4;
    pointer_2 = (int128 *)((char *)malloc_thunk_3 + 8);
    src = (char *)malloc_thunk_3 + 20;
    do {
        if (!web_browser_int_35e7588 || (clock_gettime(4, buf), 1000LL * buf[0] + buf[1] / 0xF4240uLL < value_1)) {
            usleep(0xC350u);
            continue;
        }
        pointer_3 = 0;
        memset(buf, 0, 48);
        *(uint64 *)((char *)buf + 4) = 0x100000002LL;
        snprintf(s, 8u, "%d", web_render_server_port_v1003);
        sys_getaddrinfo_2 = sys_getaddrinfo(&web_render_server_host_v1003, s, buf, &pointer_3);
        if (pointer_3 == 0 || sys_getaddrinfo_2 != 0) {
            web_render_status_code_v1003 = -2;
            value_5 = value_63;
            if (pointer_3)
                sys_freeaddrinfo(pointer_3);
            goto LABEL_22;
        }
        value_2 = socket(2, 1, 0);
        value_52 = 1;
        if (value_2 < 0) {
            sys_freeaddrinfo(pointer_3);
            goto LABEL_21;
        }
        value_3 = 0;
        fd = value_2;
        LOW32(value_61) = fcntl(value_2, 3, 0, 0.0);
        fcntl(fd, 4, (uint32)value_61 | 4);
        value_4 = fd;
        if (connect(fd, *((void **)pointer_3 + 4), *((uint32 *)pointer_3 + 4))) {
            LOW8(value_3) = 1;
            if (*__error() == 36) {
                *(uint64 *)dest.m256_f32 = value_4 | 0x400000000LL;
                optval.m256_f32[0] = 0.0;
                LOW32(optlen) = 4;
                LOW8(value_3) = 1;
                if (poll(&dest, 1u, 5000) == 1 && !getsockopt(value_4, 0xFFFF, 4103, &optval, &optlen))
                    LOW8(value_3) = LOW32(optval.m256_f32[0]) != 0;
            }
        }
        LOW32(value_62) = value_3;
        fcntl(value_4, 4, (uint32)value_61);
        *(uint128 *)dest.m256_f32 = block_ab7ce0;
        *(uint128 *)optval.m256_f32 = web_browser_block_ab5d70;
        setsockopt(value_4, 0xFFFF, 4102, &dest, 0x10u);
        setsockopt(value_4, 0xFFFF, 4101, &optval, 0x10u);
        setsockopt(value_4, 6, 1, &value_52, 4u);
        setsockopt(value_4, 0xFFFF, 2048, &value_52, 4u);
        sys_freeaddrinfo(pointer_3);
        if ((uint8)value_62) {
            close(value_4);
        LABEL_21:
            web_render_status_code_v1003 = -3;
            value_5 = value_63;
        LABEL_22:
            web_render_ready_state_v1003 = 1;
            if (!value_5)
                log_printf_7eef0("webrender: %s:%d not reachable (%d), retrying every 5 s", &web_render_server_host_v1003,
                                 web_render_server_port_v1003, web_render_status_code_v1003);
            LOW32(value_63) = value_5 + 1;
            clock_gettime(4, buf);
            value_1 = 1000LL * buf[0] + buf[1] / 0xF4240uLL + 5000;
            continue;
        }
        web_render_socket_v1003 = value_4;
        web_render_status_code_v1003 = 0;
        clock_gettime(4, buf);
        optlen = 1000LL * buf[0] + buf[1] / 0xF4240uLL;
    LABEL_26:
        while (2) {
            if ((uint32)receive_webrender_bytes(value_4, &value_55, 8, &optlen))
                goto LABEL_101;
            if (value_56 >= 0x400001) {
                log_printf_7eef0("webrender: message of %u bytes refused", value_56);
                goto LABEL_101;
            }
            if ((uint32)receive_webrender_bytes(value_4, malloc_thunk_3, value_56, &optlen))
                goto LABEL_101;
            value_6 = value_56;
            web_browser_long_35e7bf0 += value_56 + 8;
            switch (value_55) {
            case 1:
                if (value_56 < 0x18)
                    goto LABEL_101;
                if (*(uint64 *)malloc_thunk_3 != 0x13152574CLL) {
                    log_printf_7eef0("webrender: not a webrender server (0x%x v%u)", *(uint32 *)malloc_thunk_3,
                                     *((uint32 *)malloc_thunk_3 + 1));
                    goto LABEL_101;
                }
                value_52 = 827479884;
                LOW32(pointer_3) = 1;
                wide_5 = *pointer_2;
                HIGH32(pointer_3) = v_pshuflw((Vec128)web_browser_data_35e75b0, 232).m128i_u32[0];
                value_50 = 100;
                memset(&vector_3, 0, sizeof(vector_3));
                memset(&dest, 0, sizeof(dest));
                value_7 = strlen(web_render_auth_token_v1003);
                if (value_7 < 0x41) {
                    memcpy(&dest, web_render_auth_token_v1003, value_7);
                } else {
                    buf[0] = 0;
                    value_51 = 0;
                    *(Vec256 *)&buf[1] = block_ae98e0;
                    update_sha256_836a0(buf, web_render_auth_token_v1003, value_7);
                    ((int64 (*)())finish_sha256_839d0)(buf, &dest, -1.56712498683446e-22);
                }
                wide_1 = *(uint128 *)ymmword_AEB480.m256_f32;
                wide_2 = *(uint128 *)&ymmword_AEB480.m256_f32[4];
                buf[0] = 0;
                value_51 = 0;
                value_39 = *(uint64 *)dest.m256_f32 ^ 0x3636363636363636LL;
                *(uint128 *)optval.m256_f32 = JOIN128(*((uint64 *)&wide_1 + 1), 0x3636363636363636LL) ^ *(uint128 *)dest.m256_f32;
                *(uint128 *)&optval.m256_f32[4] = JOIN128(*((uint64 *)&wide_2 + 1), 0x3636363636363636LL) ^ *(uint128 *)&dest.m256_f32[4];
                *(uint128 *)vector_2.m256_f32 = JOIN128(*((uint64 *)&wide_1 + 1), 0x3636363636363636LL) ^ *(uint128 *)vector_3.m256_f32;
                *(uint128 *)&vector_2.m256_f32[4] =
                    JOIN128(*((uint64 *)&wide_2 + 1), 0x3636363636363636LL) ^ *(uint128 *)&vector_3.m256_f32[4];
                *(Vec256 *)&buf[1] = block_ae98e0;
                update_sha256_836a0(buf, &optval, 64);
                update_sha256_836a0(buf, &value_52, 20);
                ((int64 (*)())finish_sha256_839d0)(buf, s, *(double *)&value_39);
                wide_3 = *(uint128 *)ymmword_AEA4E0.m256_f32;
                wide_4 = *(uint128 *)&ymmword_AEA4E0.m256_f32[4];
                buf[0] = 0;
                value_51 = 0;
                value_40 = *(uint64 *)dest.m256_f32 ^ 0x5C5C5C5C5C5C5C5CLL;
                *(uint128 *)optval.m256_f32 = JOIN128(*((uint64 *)&wide_3 + 1), 0x5C5C5C5C5C5C5C5CLL) ^ *(uint128 *)dest.m256_f32;
                *(uint128 *)&optval.m256_f32[4] = JOIN128(*((uint64 *)&wide_4 + 1), 0x5C5C5C5C5C5C5C5CLL) ^ *(uint128 *)&dest.m256_f32[4];
                *(uint128 *)vector_2.m256_f32 = JOIN128(*((uint64 *)&wide_3 + 1), 0x5C5C5C5C5C5C5C5CLL) ^ *(uint128 *)vector_3.m256_f32;
                *(uint128 *)&vector_2.m256_f32[4] =
                    JOIN128(*((uint64 *)&wide_4 + 1), 0x5C5C5C5C5C5C5C5CLL) ^ *(uint128 *)&vector_3.m256_f32[4];
                *(Vec256 *)&buf[1] = block_ae98e0;
                update_sha256_836a0(buf, &optval, 64);
                update_sha256_836a0(buf, s, 32);
                ((int64 (*)())finish_sha256_839d0)(buf, buffer_1, *(double *)&value_40);
                buf[0] = 0x2C00000081LL;
                pthread_mutex_lock(&data_35e75a8);
                value_41 = 0;
                while (value_41 < 8) {
                    value_42 = send(fd, (char *)buf + value_41, 8 - value_41, 0);
                    value_41 += value_42;
                    if (value_42 <= 0) {
                    LABEL_98:
                        pthread_mutex_unlock(&data_35e75a8);
                        goto LABEL_100;
                    }
                }
                value_43 = 0;
                while (value_43 < 44) {
                    value_44 = send(fd, (char *)&pointer_3 + value_43, 44 - value_43, 0);
                    value_43 += value_44;
                    if (value_44 <= 0)
                        goto LABEL_98;
                }
            LABEL_97:
                pthread_mutex_unlock(&data_35e75a8);
                value_4 = fd;
                continue;
            case 2:
                is_web_render_connected_v1003 = 1;
                web_render_ready_state_v1003 = 0;
                is_web_render_idle_v1003 = 0;
                log_printf_7eef0("webrender: connected to %s:%d", &web_render_server_host_v1003, web_render_server_port_v1003);
                value_4 = fd;
                continue;
            case 3:
                malloc_thunk_2 = (char *)malloc_thunk_3;
                if (value_56 < 8)
                    goto LABEL_99;
                value_8 = *(uint32 *)malloc_thunk_3;
                value_53 = *((uint16 *)malloc_thunk_3 + 2);
                if (!value_53) {
                    value_45 = value_8;
                    pthread_mutex_lock(&web_render_lock_v1003);
                    web_browser_int_35e75d8 = value_45;
                    pthread_mutex_unlock(&web_render_lock_v1003);
                    ++web_render_message_count_v1003;
                    value_4 = fd;
                    continue;
                }
                value_59 = value_8;
                value_9 = 8;
                value_10 = 0;
                value_60 = 0;
                value_49 = value_56;
                break;
            case 4:
                if (value_56 < 0x14)
                    goto LABEL_82;
                value_30 = *((uint16 *)malloc_thunk_3 + 6);
                pointer_1 = (void *)*((uint16 *)malloc_thunk_3 + 7);
                if ((uint32)value_30 + 20 + (uint32)pointer_1 + (uint32) * ((uint16 *)malloc_thunk_3 + 8) > value_56)
                    goto LABEL_82;
                value_61 = *((uint16 *)malloc_thunk_3 + 8);
                value_63 = (uint32)(value_30 + 20 + (uint32)pointer_1);
                value_62 = value_30 + 20;
                ptr_ = pointer_1;
                pthread_mutex_lock(&web_render_lock_v1003);
                vector_1 = (Vec128) * ((uint32 *)malloc_thunk_3 + 1);
                LOW32(web_render_server_info_v1003) = *(uint32 *)malloc_thunk_3;
                value_31 = *((uint32 *)malloc_thunk_3 + 2);
                if ((uint16)value_30 >= 0x3FFu)
                    LOW16(value_30) = 1023;
                value_54 = (uint16)value_30;
                *(uint64 *)((char *)&web_render_server_info_v1003 + 4) = v_pmovzxwd(vector_1).m128i_u64[0];
                HIGH32(web_render_server_info_v1003) = value_31;
                memcpy(&web_browser_data_35e75ec, src, (uint16)value_30);
                value_32 = value_62;
                *(&web_render_server_host_v1003 + value_54 + 508) = 0;
                value_33 = (uint16)ptr_;
                if ((uint16)ptr_ >= 0xFFu)
                    value_33 = 255;
                value_34 = value_33;
                memcpy(&web_browser_block_35e79ec, (char *)malloc_thunk_3 + value_32, value_33);
                value_35 = (uint32)value_63;
                *(&web_render_server_host_v1003 + value_34 + 1532) = 0;
                value_36 = value_61;
                if ((uint16)value_61 >= 0xFFu)
                    value_36 = 255;
                value_37 = value_36;
                memcpy(&web_browser_block_35e7aec, (char *)malloc_thunk_3 + value_35, value_36);
                *(&web_render_server_host_v1003 + value_37 + 1788) = 0;
                has_web_render_update_v1003 = 1;
                pthread_mutex_unlock(&web_render_lock_v1003);
                value_4 = fd;
                continue;
            default:
                if (value_55 == 5 && value_56 >= 4) {
                    text_3 = text_4;
                    if (value_56 >= 0x3FFFFF)
                        value_6 = 0x3FFFFF;
                    value_38 = *(uint32 *)malloc_thunk_3;
                    *((uint8 *)malloc_thunk_3 + value_6) = 0;
                    log_printf_7eef0("webrender: server says %d: %.120s", value_38, text_3);
                    if (value_38 == 1)
                        is_web_render_idle_v1003 = 1;
                }
                goto LABEL_82;
            }
            break;
        }
        while (1) {
            LOW32(value_63) = value_10;
            if ((uint32)value_6 < value_9 + 12)
                break;
            value_12 = *(uint32 *)&malloc_thunk_2[value_9 + 8];
            if ((uint32)value_12 > (uint32)value_6 - (value_9 + 12))
                break;
            value_13 = *(uint16 *)&malloc_thunk_2[value_9 + 4];
            if (!value_13)
                break;
            value_14 = *(uint16 *)&malloc_thunk_2[value_9 + 6];
            if (!value_14)
                break;
            value_15 = *(uint16 *)&malloc_thunk_2[value_9];
            value_16 = value_13;
            value_17 = value_13 + (uint32)value_15;
            if (value_17 > web_browser_data_35e75b0)
                break;
            value_18 = value_14;
            value_54 = *(uint16 *)&malloc_thunk_2[value_9 + 2];
            if (value_14 + (int)value_54 > web_browser_data_35e75b4)
                break;
            value_57 = value_17;
            value_61 = value_12;
            ptr_ = (void *)value_16;
            value_48 = value_15;
            value_58 = value_14 + (uint32)value_54;
            LOW32(buf[0]) = 0;
            dest.m256_f32[0] = 0.0;
            optval.m256_f32[0] = 0.0;
            LOW32(value_62) = value_9 + 12;
            decode_jpeg_2 = (void *)decode_jpeg(&malloc_thunk_2[value_9 + 12], value_12, buf, &dest, &optval);
            if (decode_jpeg_2 && LOW32(buf[0]) == (uint32)ptr_ && LOW32(dest.m256_f32[0]) == value_18) {
                ptr_ = decode_jpeg_2;
                pthread_mutex_lock(&web_render_lock_v1003);
                text_1 = (char *)ptr_;
                amount_1 = dest.m256_f32[0];
                value_19 = value_48;
                value_20 = value_54;
                if (LOW_INT32(dest.m256_f32[0]) > 0) {
                    value_21 = buf[0];
                    value_22 = (uint32)value_54;
                    value_23 = 0;
                    do {
                        if (value_21 > 0) {
                            value_24 = 0;
                            text_2 = &text_1[3 * value_23 * (uint32)value_21];
                            value_25 = data_35e75b8 + 4 * ((uint32)value_19 + value_22 * web_browser_data_35e75b0);
                            do {
                                *(uint8 *)(value_25 + 4 * value_24) = *text_2;
                                *(uint8 *)(value_25 + 4 * value_24 + 1) = text_2[1];
                                value_26 = text_2[2];
                                text_2 += 3;
                                *(uint8 *)(value_25 + 4 * value_24 + 2) = value_26;
                                *(uint8 *)(value_25 + 4 * value_24++ + 3) = -1;
                                value_21 = buf[0];
                            } while ((int)value_24 < LOW_INT32(buf[0]));
                            amount_1 = dest.m256_f32[0];
                        }
                        ++value_23;
                        ++value_22;
                    } while (value_23 < LOW_INT32(amount_1));
                }
                if (web_render_update_count_v1003 <= web_render_frame_counter_v1003) {
                    web_render_frame_width_v1003 = value_19;
                    web_render_frame_counter_v1003 = value_20;
                    value_11 = value_63;
                    web_browser_int_35e75d0 = value_57;
                    value_29 = value_58;
                } else {
                    if (web_render_frame_width_v1003 > value_19)
                        web_render_frame_width_v1003 = value_19;
                    value_27 = web_render_frame_counter_v1003 <= value_20;
                    value_28 = value_20;
                    value_11 = value_63;
                    if (!value_27)
                        web_render_frame_counter_v1003 = value_28;
                    if (value_57 > web_browser_int_35e75d0)
                        web_browser_int_35e75d0 = value_57;
                    value_29 = value_58;
                    if (value_58 <= web_render_update_count_v1003)
                        goto LABEL_66;
                }
                web_render_update_count_v1003 = value_29;
            LABEL_66:
                pthread_mutex_unlock(&web_render_lock_v1003);
                free_thunk(ptr_);
                goto LABEL_38;
            }
            free_thunk(decode_jpeg_2);
            value_11 = value_63;
            log_printf_7eef0("webrender: frame %u rect %u not decoded (%d)", value_59, value_63, LOW32(optval.m256_f32[0]));
            value_60 = 1;
        LABEL_38:
            value_9 = value_62 + value_61;
            malloc_thunk_2 = (char *)malloc_thunk_3;
            LOW32(value_6) = value_49;
            value_10 = value_11 + 1;
            if (value_10 == value_53) {
                pthread_mutex_lock(&web_render_lock_v1003);
                web_browser_int_35e75d8 = value_59;
                pthread_mutex_unlock(&web_render_lock_v1003);
                ++web_render_message_count_v1003;
                if (value_60) {
                    buf[0] = 135;
                    pthread_mutex_lock(&data_35e75a8);
                    value_46 = 0;
                    do {
                        if (value_46 > 7)
                            break;
                        value_47 = send(fd, (char *)buf + value_46, 8 - value_46, 0);
                        value_46 += value_47;
                    } while (value_47 > 0);
                    goto LABEL_97;
                }
            LABEL_82:
                value_4 = fd;
                goto LABEL_26;
            }
        }
    LABEL_99:
        log_line_7ede0("webrender: bad frame message");
    LABEL_100:
        value_4 = fd;
    LABEL_101:
        web_render_socket_v1003 = -1;
        close(value_4);
        if (is_web_render_connected_v1003)
            log_printf_7eef0("webrender: disconnected (%llu frames, %llu KB so far)", web_render_message_count_v1003,
                             (uint64)web_browser_long_35e7bf0 >> 10);
        else
            web_render_ready_state_v1003 = 1;
        is_web_render_connected_v1003 = 0;
        clock_gettime(4, buf);
        LOW32(value_63) = 0;
        value_1 = buf[1] / 0xF4240uLL + 1000LL * buf[0] + 60000;
        if (!is_web_render_idle_v1003)
            value_1 = buf[1] / 0xF4240uLL + 1000LL * buf[0] + 2000;
    } while (is_web_render_running_v1003);
LABEL_109:
    free_thunk(malloc_thunk_3);
    return 0;
}

// Sends a type and length header plus payload to the render server under a lock.
int64 send_webrender_message(void *pointer_1, uint32 arg_1, int64 arg_2, int64 arg_3) {
    uint32 value_1, value_4;
    int64 value_2, value_3, value_5, value_7;
    uint64 value_6;
    uint32 buf[12];

    buf[0] = arg_1;
    buf[1] = arg_3;
    if ((int)pointer_1 < 0) {
        return (uint32)-1;
    } else {
        value_1 = arg_3;
        pthread_mutex_lock(&data_35e75a8);
        value_2 = 0;
        while (value_2 <= 7) {
            value_3 = send((int)pointer_1, (char *)buf + value_2, 8 - value_2, 0);
            value_2 += value_3;
            if (value_3 <= 0) {
            LABEL_10:
                value_4 = -1;
                goto LABEL_11;
            }
        }
        value_5 = value_1;
        value_4 = 0;
        value_6 = arg_2 + value_5;
        while (arg_2 < value_6) {
            value_7 = send((int)pointer_1, (void *)arg_2, value_6 - arg_2, 0);
            arg_2 += value_7;
            if (value_7 <= 0)
                goto LABEL_10;
        }
    LABEL_11:
        pthread_mutex_unlock(&data_35e75a8);
    }
    return value_4;
}

// Receives an exact number of bytes, pinging while the server is silent.
int64 receive_webrender_bytes(int arg_1, char *text_1, uint32 arg_2, uint64 *pointer_1) {
    uint32 value_2, value_4;
    int64 value_3, value_8, value_9, tp;
    uint64 value_6, tp_8;
    int value_7, fd;
    int *(**value_1)(void);
    int *(**value_5)(void);
    char *text_2;

    if (arg_2) {
        value_1 = &__error;
        value_2 = arg_2;
        fd = arg_1;
        while (1) {
            while (1) {
                value_3 = recv(fd, text_1, value_2, 0);
                if (value_3 <= 0)
                    break;
                text_1 += value_3;
                value_2 -= value_3;
                clock_gettime(4, &tp);
                *pointer_1 = 1000 * tp + tp_8 / 0xF4240;
                if (!value_2)
                    return 0;
            }
            value_4 = -1;
            text_2 = text_1;
            if (value_3 >= 0)
                break;
            value_5 = value_1;
            if (*(uint32 *)((int64 (*)(void))value_1)() != 35 && *((int *(*)(void))value_1)() != 35 && *((int *(*)(void))value_1)() != 4)
                break;
            if (!is_web_render_running_v1003)
                break;
            clock_gettime(4, &tp);
            value_6 = tp_8 / 0xF4240 - *pointer_1;
            if (value_6 > 0xAFC7)
                break;
            if (value_6 >= 0x3A98 && tp_8 / 0xF4240 - web_browser_long_5235280 >= 0x3A98) {
                web_browser_long_5235280 = tp_8 / 0xF4240;
                tp = 136;
                pthread_mutex_lock(&data_35e75a8);
                value_7 = fd;
                value_8 = 0;
                do {
                    if (value_8 > 7)
                        break;
                    value_9 = send(value_7, (char *)&tp + value_8, 8 - value_8, 0);
                    value_8 += value_9;
                } while (value_9 > 0);
                pthread_mutex_unlock(&data_35e75a8);
            }
            value_1 = value_5;
            text_1 = text_2;
        }
    } else {
        return 0;
    }
    return value_4;
}
