// ============================================================================
//  Login
//  Discord login with QR code and the download of profile pictures.
//
//  In this file:
//    Login                                        4
//    Avatars                                      5
//    Built Again For Game 1.003.001               5
// ============================================================================

#include "functions.h"

// ============================================================================
//  Login
// ============================================================================

// Forgets the saved login and shows a status message.
int64 reset_discord_login(const char *text) {
    int64 result;
    char value_1;

    if (is_logged_in)
        remove("/data/leonida/config/vi2gether.login");
    account_identity_block = 0u;
    account_request_state = 0;
    is_logged_in = 0;
    LOW8(login_file_record) = 0;
    account_request_length = 0;
    account_avatar_hash = 0;
    account_display_name = 0;
    account_discord_id = 0u;
    request_account_avatar();
    LOW32(result) = build_login_qr_code(0);
    if (text) {
        snprintf(online_status_text, 0x60u, "%s", text);
        online_status_revision = 0;
        log_printf("vi2gether: %s", text);
        value_1 = 1;
        result = (uint8)(online_menu_revision + 1);
        if (online_menu_revision != -1)
            value_1 = online_menu_revision + 1;
        online_menu_revision = value_1;
        online_status_revision = value_1;
    }
    return result;
}

extern Vec256 ymmword_411E674;
extern Vec256 ymmword_411E694;

// Turns the login code into a QR code for the menu. Careful: this C does not know where the original gets xmm0
// from; the ELF uses the exact code.
uint32 build_login_qr_code(int arg_1) {
    Vec128 vector_1;
    int current_login_state, value_11;
    int64 i;
    char value_1, value_2;
    uint32 value_3, value_5, value_8, result;
    uint64 value_4, value_6, value_9;
    uint8 value_7, value_10;
    uint8 *pointer_1;
    uint8 buffer_1[416];
    uint8 buffer_2[416];
    char buffer_3[80];

    // Never set in the original either: leftovers of the registers.
    memset_zero(vector_1);
    current_login_state = login_state;
    login_state = arg_1;
    if ((arg_1 & 6) == 2) {
        for (i = 0; i != 63; ++i) {
            value_1 = *((uint8 *)&login_state + i + 164);
            buffer_3[i] = value_1;
            if (!value_1)
                break;
            value_2 = value_1 - 32;
            if ((uint8)(value_1 - 97) >= 0x1Au)
                value_2 = value_1;
            buffer_3[i] = value_2;
        }
        buffer_3[63] = 0;
        if (qrcodegen_encodeText(buffer_3, buffer_1, buffer_2, 1u, 1, 10, AS(vec_f4, vector_1), -1)) {
            value_3 = buffer_2[0];
            if ((uint8)(buffer_2[0] - 21) >= 0x9Du)
                assert_fail("qrcodegen_getSize", "../vendor/qrcodegen/qrcodegen.c", 758,
                            "(qrcodegen_VERSION_MIN * 4 + 17) <= result && result <= (qrcodegen_VERSION_MAX * 4 + 17)");
            pthread_mutex_lock(&avatar_picture_lock);
            value_4 = buffer_2[0];
            pointer_1 = &login_data_355530c;
            value_5 = 0;
            value_6 = 0;
            value_7 = buffer_2[0] - 21;
            do {
                value_8 = value_5;
                value_9 = 0;
                do {
                    if (value_6 >= value_4 || value_9 >= value_4) {
                        value_10 = 0;
                    } else {
                        if (value_7 >= 0x9Du)
                            assert_fail("getModuleBounded", "../vendor/qrcodegen/qrcodegen.c", 774,
                                        "21 <= qrsize && qrsize <= 177 && 0 <= x && x < qrsize && 0 <= y && y < qrsize");
                        value_11 = (uint8)buffer_2[(value_8 >> 3) + 1];
                        value_10 = _bittest(&value_11, value_8 & 7);
                    }
                    pointer_1[value_9++] = value_10;
                    ++value_8;
                } while (value_3 != value_9);
                ++value_6;
                value_5 += value_4;
                pointer_1 += value_3;
            } while (value_6 != value_3);
            goto LABEL_21;
        }
        log_printf("vi2gether: login QR not made");
    LABEL_20:
        pthread_mutex_lock(&avatar_picture_lock);
        value_3 = 0;
    LABEL_21:
        data_3555304 = value_3;
        ++data_3555300;
        return pthread_mutex_unlock(&avatar_picture_lock);
    }
    result = current_login_state & 0xFFFFFFFE;
    login_link_code[0] = 0;
    login_link_code[1] = 0;
    login_link_code[2] = 0;
    login_link_code[3] = 0;
    login_link_code[4] = 0;
    login_link_code[5] = 0;
    login_link_code[6] = 0;
    login_link_code[7] = 0;
    int_411e670 = 0;
    *(uint128 *)ymmword_411E674.m256_f32 = 0u;
    *(uint128 *)&ymmword_411E674.m256_f32[4] = 0u;
    *(uint128 *)ymmword_411E694.m256_f32 = 0u;
    *(uint128 *)&ymmword_411E694.m256_f32[4] = 0u;
    login_code_expires_at = 0;
    if (result == 2)
        goto LABEL_20;
    return result;
}

// Writes the login file or removes it.
int save_login_file(int arg_1) {
    void *pointer_1;
    void *pointer_2;

    if (!arg_1)
        return remove("/data/leonida/config/vi2gether.login");
    pointer_1 = fopen("/data/leonida/config/vi2gether.login", "wb");
    if (!pointer_1)
        return log_printf("vi2gether: login not saved");
    pointer_2 = pointer_1;
    fwrite(&account_identity_block, 1u, 0x10u, pointer_1);
    fwrite(&login_file_record, 1u, 0x18u, pointer_2);
    return fclose(pointer_2);
}

// Builds a numbered account request and sends it to the server.
int64 send_account_request(int64 arg_1, int64 arg_2) {
    int16 value_1;
    int128 current_account_identity_block;
    int64 result;

    value_1 = ++login_short_411e6b6 & 0x3FFF | 0x8000;
    short_411e6b8 = value_1;
    if ((uint32)arg_1 == 34)
        current_account_identity_block = account_identity_block;
    else
        current_account_identity_block = 0u;
    account_request_payload = login_short_411e6b6;
    account_request_payload_b = HIGH8(value_1);
    account_request_payload_c = 0;
    account_request_payload_d = current_account_identity_block;
    account_request_type = arg_1;
    account_request_length = (16 * ((uint32)arg_1 == 34)) | 4;
    account_request_tries = 5;
    account_request_next_at = arg_2 + 500;
    LOW8(result) = send_encrypted_packet((void *)arg_1, (int)&account_request_payload, (uint32)account_request_length);
    return result;
}

// ============================================================================
//  Avatars
// ============================================================================

// Starts the thread that downloads the account avatar.
void start_avatar_thread(void) {
    int64 value_1;
    uint8 buffer_1[24];

    if (is_avatar_thread_busy) {
        is_avatar_wanted = 1;
    } else {
        is_avatar_wanted = 0;
        is_avatar_thread_busy = 1;
        login_block_411e794 = *(Vec256 *)avatar_request_hash;
        login_block_411e7b4 = login_block_411e734;
        login_block_411e7d4 = login_block_411e754;
        login_block_411e7f4 = avatar_request_account;
        pthread_attr_init(buffer_1);
        pthread_attr_setdetachstate(buffer_1, 1);
        pthread_attr_setstacksize(buffer_1, 0x100000u);
        if (pthread_create(&value_1, buffer_1, load_account_avatar_thread, (void *)(uint32)arg)) {
            is_avatar_thread_busy = 0;
            log_printf("vi2gether: avatar thread not started");
        }
        pthread_attr_destroy(buffer_1);
    }
}

// Builds the Discord avatar address and starts the download if it changed.
uint8 request_account_avatar(void) {
    int128 wide_1; // rdx OVERLAPPED
    int strcmp_2;
    char value_1;
    uint8 result;
    Vec256 vector_1;
    Vec256 vector_2;
    Vec256 vector_3;
    Vec256 vector_4;

    memset(&vector_4, 0, sizeof(vector_4));
    memset(&vector_3, 0, sizeof(vector_3));
    memset(&vector_2, 0, sizeof(vector_2));
    memset(&vector_1, 0, sizeof(vector_1));
    if ((uint64)account_discord_id && account_avatar_hash) {
        snprintf((char *)&vector_1, 0x80u, "https://cdn.discordapp.com/avatars/%llu/%s.png?size=128", account_discord_id,
                 &account_avatar_hash);
    } else if ((uint64)account_discord_id) {
        wide_1 = (uint64)account_discord_id >> 22;
        *(int128 *)((char *)&wide_1 - 8) = 0x2AAAAAAAAAAAAAABuLL;
        snprintf((char *)&vector_1, 0x80u, "https://cdn.discordapp.com/embed/avatars/%d.png",
                 -6 * (uint32)((wide_1 * (uint128)0x2AAAAAAAAAAAAAABuLL) >> 64));
    }
    strcmp_2 = strcmp(&vector_1, avatar_request_hash);
    value_1 = LOW8(vector_1.m256_f32[0]);
    if (strcmp_2 || (result = (is_avatar_thread_busy | data_3555308) == 0, (result & (LOW8(vector_1.m256_f32[0]) != 0)) == 1)) {
        pthread_mutex_lock(&avatar_picture_lock);
        LOW32(arg) = (uint32)arg + 1;
        data_3555308 = 0;
        ++data_3555300;
        result = pthread_mutex_unlock(&avatar_picture_lock);
        *(Vec256 *)avatar_request_hash = vector_1;
        login_block_411e734 = vector_2;
        login_block_411e754 = vector_3;
        avatar_request_account = vector_4;
        if (value_1)
            start_avatar_thread();
        else
            is_avatar_wanted = 0;
    }
    return result;
}

// Thread that downloads players' avatar pictures and stores them.
void *download_avatars_thread() {
    int64 value_1, value_6, value_8, download_https_file_2, download_https_file_3, decode_picture_file_2, value_12, decode_picture_file_3,
        decode_picture_file_4, value_16;
    uint32 value_2;
    int value_3, value_4, value_5, value_7, value_9, value_10, value_11, value_14;
    float amount_1;
    bool value_13, value_15;
    char *text;
    char *download_https_file_4;
    char *text_1;
    char value_17; // cl OVERLAPPED
    uint64 value_18;
    char *text_2;
    Vec256 buffer_1[14];
    char s[31];
    char buffer_2[53];
    char buffer_3[4];
    void *ptr_;
    int value_19;
    uint64 value_20;
    void *malloc_thunk_2;
    uint32 value_21;
    uint8 tp[20];
    int value_22;
    uint32 value_23;
    uint32 value_24;
    int value_25;
    uint32 value_26;

    value_23 = 0;
    value_24 = 0;
    malloc_thunk_2 = malloc_thunk(0x4000u);
    if (malloc_thunk_2) {
        while (1) {
            clock_gettime(4, tp);
            value_20 = 1000LL * *(uint64 *)tp + *(uint64 *)&tp[8] / 0xF4240uLL;
            pthread_mutex_lock(&online_state_lock);
            value_1 = 0;
            value_2 = 0;
            do {
                value_3 = 0;
                if (*(uint16 *)((char *)&online_state_lock + value_1 + 96) && *((uint8 *)&online_state_lock + value_1 + 116) &&
                    !*((uint8 *)&online_state_lock + value_1 + 99) && value_20 >= *(uint64 *)((char *)&online_state_lock + value_1 + 136)) {
                    value_3 = *((uint8 *)&online_state_lock + value_1 + 100) == 0;
                }
                value_2 += value_3;
                value_1 += 16448;
            } while (value_1 != 526336);
            if (value_2 < 3 || (uint32)avatar_download_hold)
                break;
            value_4 = 0;
            value_5 = 32;
            value_6 = 0;
            strcpy((char *)buffer_1, "https://v2g.goodfeelings.cc/avs/");
            do {
                if (*(uint16 *)((char *)&online_state_lock + value_6 + 96) && *((uint8 *)&online_state_lock + value_6 + 116) &&
                    !*((uint8 *)&online_state_lock + value_6 + 99) && value_20 >= *(uint64 *)((char *)&online_state_lock + value_6 + 136) &&
                    !*((uint8 *)&online_state_lock + value_6 + 100)) {
                    value_7 = value_4 + 1;
                    text = ".";
                    *((uint8 *)&online_state_lock + value_6 + 99) = 3;
                    if (!value_4)
                        text = &byte_a816a4;
                    value_5 += snprintf((char *)buffer_1 + value_5, 449LL - value_5, "%s%s", text,
                                        (char *)&online_state_lock + value_6 + 116, 2.057594829120962e-81);
                    value_4 = value_7;
                }
                value_6 += 16448;
            } while (value_6 != 526336);
            pthread_mutex_unlock(&online_state_lock);
            download_https_file_4 = (char *)download_https_file(buffer_1, 0x100000, &value_22, &value_19);
            value_26 = 0;
            ptr_ = download_https_file_4;
            value_25 = value_22;
            if (download_https_file_4 != 0 && value_22 >= 17) {
                value_10 = value_25;
                value_11 = 0;
                value_26 = 0;
                do {
                    value_12 = *(uint32 *)&download_https_file_4[value_11 + 12];
                    *(uint32 *)tp = 0;
                    value_21 = 0;
                    if ((uint32)value_12 > value_10 - 16)
                        break;
                    text_1 = &download_https_file_4[value_11];
                    decode_picture_file_3 = decode_picture_file(text_1 + 16, value_12, tp, &value_21, buffer_3);
                    decode_picture_file_4 = decode_picture_file_3;
                    if (decode_picture_file_3) {
                        store_player_avatar(text_1, decode_picture_file_3, *(uint32 *)tp, value_21, malloc_thunk_2);
                        ++value_26;
                    }
                    free_thunk(decode_picture_file_4);
                    download_https_file_4 = (char *)ptr_;
                    value_11 += value_12 + 16;
                    value_10 = value_25 - value_11;
                } while (value_25 - value_11 > 16);
            }
            pthread_mutex_lock(&online_state_lock);
            if (download_https_file_4 || (uint32)(value_19 - 400) >= 0x64) {
                value_13 = (uint32)avatar_download_hold != 0;
            } else {
                value_13 = 1;
                LOW32(avatar_download_hold) = 1;
            }
            value_14 = HIGH32(avatar_download_hold) + 1;
            if (value_13)
                value_14 = 0;
            if (download_https_file_4)
                value_14 = 0;
            value_15 = download_https_file_4 != 0;
            value_16 = 0;
            HIGH32(avatar_download_hold) = value_14;
            do {
                if (*((uint8 *)&online_state_lock + value_16 + 99) == 3) {
                    *((uint8 *)&online_state_lock + value_16 + 99) = 0;
                    *((uint8 *)&online_state_lock + value_16 + 100) = value_15;
                    if (value_14) {
                        clock_gettime(4, tp);
                        *(uint128 *)(&value_17 - 8) = 0x431BDE82D7B634DBuLL;
                        value_14 = HIGH32(avatar_download_hold);
                        if (HIGH_INT32(avatar_download_hold) < 6)
                            value_17 = BYTE4(avatar_download_hold);
                        value_18 = *(uint64 *)&tp[8] / 0xF4240uLL + 1000LL * *(uint64 *)tp + (500LL << value_17);
                    } else {
                        value_14 = 0;
                        value_18 = 0;
                    }
                    *(uint64 *)((char *)&online_state_lock + value_16 + 136) = value_18;
                }
                value_16 += 16448;
            } while (value_16 != 526336);
            pthread_mutex_unlock(&online_state_lock);
            if (HIGH_INT32(avatar_download_hold) < 4) {
                clock_gettime(4, tp);
                text_2 = " (an older server: one by one)";
                if (!(uint32)avatar_download_hold)
                    text_2 = &byte_a816a4;
                log_printf("vi2gether: %d of %d pictures with one request, %d KB in %d ms%s", value_26, value_2, 0,
                           1000 * *(uint32 *)tp - (uint32)value_20 + (uint32)(*(uint64 *)&tp[8] / 0xF4240uLL), text_2,
                           2.057594829120962e-81, *(uint64 *)buffer_1[0].m256_f32);
            }
            free_thunk(ptr_);
        LABEL_61:
            value_23 = 0;
            value_24 = 0;
        }
        pthread_mutex_unlock(&online_state_lock);
        pthread_mutex_lock(&online_state_lock);
        value_8 = 0;
        while (1) {
            clock_gettime(4, buffer_1);
            if (*(uint16 *)((char *)&online_state_lock + value_8 + 96)) {
                if (*((uint8 *)&online_state_lock + value_8 + 116) && !*((uint8 *)&online_state_lock + value_8 + 99) &&
                    1000LL * *(uint64 *)buffer_1[0].m256_f32 + *(uint64 *)&buffer_1[0].m256_f32[2] / 0xF4240uLL >=
                        *(uint64 *)((char *)&online_state_lock + value_8 + 136)) {
                    break;
                }
            }
            value_8 += 16448;
            if (value_8 == 526336)
                goto LABEL_63;
        }
        *((uint8 *)&online_state_lock + value_8 + 99) = 1;
        snprintf(s, 0x50u, "%s%s.png", "https://v2g.goodfeelings.cc/av/", (char *)&online_state_lock + value_8 + 116);
        pthread_mutex_unlock(&online_state_lock);
        download_https_file_2 = download_https_file(s, 0x80000, buffer_1, tp);
        download_https_file_3 = download_https_file_2;
        if (download_https_file_2) {
            amount_1 = buffer_1[0].m256_f32[0];
            decode_picture_file_2 =
                decode_picture_file(download_https_file_2, LOW_INT32(buffer_1[0].m256_f32[0]), &value_23, &value_24, &value_22);
            if (decode_picture_file_2) {
            LABEL_32:
                free_thunk(download_https_file_3);
                store_player_avatar(buffer_2, decode_picture_file_2, value_23, value_24, malloc_thunk_2);
                free_thunk(decode_picture_file_2);
                goto LABEL_61;
            }
            value_9 = login_int_4429db4++;
            if (value_9 <= 19)
                log_printf("vi2gether: avatar not decoded (%d bytes, error %d)", LOW32(amount_1), value_22);
        }
        decode_picture_file_2 = 0;
        goto LABEL_32;
    }
    pthread_mutex_lock(&online_state_lock);
LABEL_63:
    --data_3566298;
    pthread_mutex_unlock(&online_state_lock);
    free_thunk(malloc_thunk_2);
    return 0;
}

// Crops and scales a downloaded picture into the player's avatar slot.
int store_player_avatar(char *text_1, int64 decode_picture_file_2, int arg_1, int arg_2, void *malloc_thunk_2) {
    int value_1, value_4, value_8, value_12, value_18, value_23, value_33;
    int64 value_2, value_3, value_5, value_6, value_7, value_9, value_13, value_15, value_16, value_19, value_22, i, tp, value_25;
    int64 value_26, value_27, value_28, value_29, value_30, value_31, value_32;
    uint32 value_10, value_11, value_14, value_17, value_21;
    bool value_20, value_34;
    char value_24;
    uint64 tp_8;
    char *text_2;
    char *text_3;
    char *s1;
    void *src;

    s1 = text_1;
    src = malloc_thunk_2;
    value_34 = decode_picture_file_2 != 0 && arg_1 > 0 && arg_2 > 0;
    if (value_34) {
        value_1 = arg_2;
        if (arg_1 < (uint32)arg_2)
            value_1 = arg_1;
        value_33 = value_1;
        value_32 = 4LL * (uint32)arg_1;
        value_2 = decode_picture_file_2 + 4LL * ((arg_1 - value_1) / 2) + 3;
        value_3 = 0;
        value_30 = (arg_2 - value_1) / 2;
        value_31 = value_2;
        do {
            value_4 = value_3 * value_33 + 63;
            if ((int)value_3 * value_33 >= 0)
                value_4 = value_3 * value_33;
            value_29 = value_3 + 1;
            value_5 = value_4 >> 6;
            value_25 = value_33 * ((int)value_3 + 1) / 64;
            text_3 = (char *)src + 256 * value_3;
            value_6 = 0;
            value_28 = value_31 + value_32 * (value_30 + value_5);
            do {
                value_26 = value_6;
                value_7 = value_5;
                value_8 = value_6 * value_33 + 63;
                if ((int)value_6 * value_33 >= 0)
                    value_8 = value_6 * value_33;
                value_27 = value_6 + 1;
                value_9 = value_8 >> 6;
                value_10 = 0;
                value_11 = 0;
                value_12 = 0;
                value_13 = value_33 * ((int)value_6 + 1) / 64;
                value_14 = 0;
                value_15 = value_28 + 4 * value_9;
                value_16 = value_9 + 1;
                value_17 = 0;
                do {
                    value_18 = value_12;
                    value_19 = 0;
                    do {
                        value_17 += *(uint8 *)(value_15 + 4 * value_19 - 3);
                        value_11 += *(uint8 *)(value_15 + 4 * value_19);
                        value_10 += *(uint8 *)(value_15 + 4 * value_19 - 2);
                        value_14 += *(uint8 *)(value_15 + 4 * value_19 - 1);
                        value_20 = value_16 + value_19++ < value_13;
                    } while (value_20 || value_19 == 0);
                    ++value_7;
                    value_12 = value_18 + value_19;
                    value_15 += value_32;
                } while (value_7 < value_25 || value_7 == value_5);
                value_21 = value_19 + value_18;
                text_2 = text_3;
                value_22 = value_26;
                text_3[4 * value_26] = value_17 / value_21;
                text_2[4 * value_22 + 1] = value_10 / value_21;
                text_2[4 * value_22 + 2] = value_14 / value_21;
                value_6 = value_27;
                text_2[4 * value_22 + 3] = value_11 / value_21;
            } while (value_6 != 64);
            value_3 = value_29;
        } while (value_29 != 64);
        round_picture_corners(src, 64);
    }
    pthread_mutex_lock(&online_state_lock);
    for (i = 0; i != 526336; i += 16448) {
        if ((*((uint8 *)&online_state_lock + i + 99) | 2) == 3 && !strncmp(s1, (char *)&online_state_lock + i + 116, 0xCu)) {
            if (value_34) {
                memcpy((char *)&online_state_lock + i + 160, src, 0x4000u);
                *(uint32 *)((char *)&online_state_lock + i + 108) = ++login_int_35662cc;
                *((uint8 *)&online_state_lock + i + 99) = 2;
                if (*((uint8 *)&online_state_lock + i + 100))
                    log_printf("vi2gether: a player's picture came at try %d", *((uint8 *)&online_state_lock + i + 100) + 1);
            } else {
                clock_gettime(4, &tp);
                value_23 = *(uint32 *)((char *)&online_state_lock + i + 100);
                value_24 = value_23;
                if ((uint8)value_23 >= 5u)
                    LOW8(value_23) = 5;
                *(uint64 *)((char *)&online_state_lock + i + 136) = tp_8 / 0xF4240 + 1000 * tp + (2000LL << value_23);
                *((uint8 *)&online_state_lock + i + 100) = value_24 + (value_24 != -1);
                *((uint8 *)&online_state_lock + i + 99) = 0;
            }
        }
    }
    return pthread_mutex_unlock(&online_state_lock);
}

// Thread that downloads and decodes the account avatar picture.
void *load_account_avatar_thread(void *pointer_1) {
    int64 download_https_file_2, download_https_file_3, decode_picture_file_2, value_3, value_5, value_6, value_8, value_10;
    int value_1, value_2, value_7, value_12, value_13;
    uint32 value_4, value_9, value_11, value_14;
    char *current_own_avatar_pixels;
    uint8 buffer_1[4];
    void *pointer_2;
    uint32 buffer_2[11];

    value_14 = 0;
    buffer_2[0] = 0;
    download_https_file_2 = download_https_file(&login_block_411e794, 0x80000, &value_12, buffer_1);
    download_https_file_3 = download_https_file_2;
    if (!download_https_file_2)
        goto LABEL_5;
    value_1 = value_12;
    decode_picture_file_2 = ((uint8 * (*)()) decode_picture_file)(download_https_file_2, value_12, &value_14, buffer_2, &value_13);
    if (decode_picture_file_2)
        goto LABEL_6;
    value_2 = login_int_4429db4++;
    if (value_2 <= 19) {
        decode_picture_file_2 = 0;
        log_printf("vi2gether: avatar not decoded (%d bytes, error %d)", value_1, value_13);
    } else {
    LABEL_5:
        decode_picture_file_2 = 0;
    }
LABEL_6:
    free_thunk(download_https_file_3);
    if (decode_picture_file_2 != 0 && (int)value_14 > 0 && (int)buffer_2[0] > 0) {
        value_3 = value_14;
        value_4 = buffer_2[0];
        value_5 = 128;
        current_own_avatar_pixels = (char *)&own_avatar_pixels;
        pointer_2 = pointer_1;
        if (value_14 < buffer_2[0])
            value_4 = value_14;
        if (value_4 < 0x80)
            value_5 = value_4;
        value_6 = 0;
        value_7 = (int)(buffer_2[0] - value_4) / 2;
        value_8 = (int)(value_14 - value_4) / 2;
        do {
            value_9 = 0;
            value_10 = 0;
            do {
                value_11 = value_9;
                value_9 += value_4;
                *(uint32 *)&current_own_avatar_pixels[4 * value_10++] =
                    *(uint32 *)(decode_picture_file_2 +
                                4 * (value_8 + value_3 * (int)(value_7 + (uint32)value_6 * value_4 / (uint32)value_5) +
                                     value_11 / (uint32)value_5));
            } while (value_5 != value_10);
            ++value_6;
            current_own_avatar_pixels += (uint32)(4 * value_5);
        } while (value_6 != value_5);
        round_picture_corners(&own_avatar_pixels, value_5);
        pthread_mutex_lock(&avatar_picture_lock);
        if ((uint32)arg == (uint32)pointer_2) {
            memcpy(&account_avatar_pixels, &own_avatar_pixels, 4 * value_5 * value_5);
            data_3555308 = value_5;
            ++data_3555300;
        }
        pthread_mutex_unlock(&avatar_picture_lock);
        log_printf("vi2gether: avatar %dx%d", value_5, value_5);
    }
    free_thunk(decode_picture_file_2);
    is_avatar_thread_busy = 0;
    return 0;
}

// ============================================================================
//  Built Again For Game 1.003.001
// ============================================================================

// Forgets the saved login and shows a status message.
int64 reset_discord_login_c0a10(const char *text) {
    int64 result;
    char value_1;

    if (is_logged_in_v1003)
        remove("/data/leonida/config/vi2gether.login");
    account_identity_block_v1003 = 0u;
    account_request_state_v1003 = 0;
    is_logged_in_v1003 = 0;
    LOW8(login_file_record_v1003) = 0;
    account_request_length_v1003 = 0;
    account_avatar_hash_v1003 = 0;
    account_display_name_v1003 = 0;
    account_discord_id_v1003 = 0u;
    request_account_avatar_cdb80();
    LOW32(result) = build_login_qr_code_cd780(0);
    if (text) {
        snprintf(online_status_text_v1003, 0x60u, "%s", text);
        online_status_revision_v1003 = 0;
        log_printf_7eef0("vi2gether: %s", text);
        value_1 = 1;
        result = (uint8)(online_menu_revision_v1003 + 1);
        if (online_menu_revision_v1003 != -1)
            value_1 = online_menu_revision_v1003 + 1;
        online_menu_revision_v1003 = value_1;
        online_status_revision_v1003 = value_1;
    }
    return result;
}

// Starts the thread that downloads the account avatar.
void start_avatar_thread_c0f20(void) {
    int64 value_1;
    uint8 buffer_1[24];

    if (is_avatar_thread_busy_v1003) {
        is_avatar_wanted_v1003 = 1;
    } else {
        is_avatar_wanted_v1003 = 0;
        is_avatar_thread_busy_v1003 = 1;
        block_4ef4cb4 = *(Vec256 *)avatar_request_hash_v1003;
        login_block_4ef4cd4 = login_block_4ef4c54;
        login_block_4ef4cf4 = login_block_4ef4c74;
        login_block_4ef4d14 = avatar_request_account_v1003;
        pthread_attr_init(buffer_1);
        pthread_attr_setdetachstate(buffer_1, 1);
        pthread_attr_setstacksize(buffer_1, 0x100000u);
        if (pthread_create(&value_1, buffer_1, fetch_own_avatar_thread, (void *)(uint32)avatar_request_serial_v1003)) {
            is_avatar_thread_busy_v1003 = 0;
            log_printf_7eef0("vi2gether: avatar thread not started");
        }
        pthread_attr_destroy(buffer_1);
    }
}

extern Vec256 ymmword_4EF4B94;
extern Vec256 ymmword_4EF4BB4;

// Turns the login code into a QR code for the menu. Careful: this C does not know where the original gets xmm0
// from; the ELF uses the exact code.
uint32 build_login_qr_code_cd780(int arg_1) {
    Vec128 vector_1;
    int current_login_state_v1003, value_11;
    int64 i;
    char value_1, value_2;
    uint32 value_3, value_5, value_8, result;
    uint64 value_4, value_6, value_9;
    uint8 value_7, value_10;
    uint8 *pointer_1;
    uint8 buffer_1[416];
    uint8 buffer_2[416];
    char buffer_3[80];

    // Never set in the original either: leftovers of the registers.
    memset_zero(vector_1);
    current_login_state_v1003 = login_state_v1003;
    login_state_v1003 = arg_1;
    if ((arg_1 & 6) == 2) {
        for (i = 0; i != 63; ++i) {
            value_1 = *((uint8 *)&login_state_v1003 + i + 164);
            buffer_3[i] = value_1;
            if (!value_1)
                break;
            value_2 = value_1 - 32;
            if ((uint8)(value_1 - 97) >= 0x1Au)
                value_2 = value_1;
            buffer_3[i] = value_2;
        }
        buffer_3[63] = 0;
        if (qrcodegen_encodeText_74060(buffer_3, buffer_1, buffer_2, 1u, 1, 10, AS(vec_f4, vector_1), -1)) {
            value_3 = buffer_2[0];
            if ((uint8)(buffer_2[0] - 21) >= 0x9Du)
                assert_fail("qrcodegen_getSize", "../vendor/qrcodegen/qrcodegen.c", 758,
                            "(qrcodegen_VERSION_MIN * 4 + 17) <= result && result <= (qrcodegen_VERSION_MAX * 4 + 17)");
            pthread_mutex_lock(&avatar_picture_lock_v1003);
            value_4 = buffer_2[0];
            pointer_1 = &login_data_35e86bc;
            value_5 = 0;
            value_6 = 0;
            value_7 = buffer_2[0] - 21;
            do {
                value_8 = value_5;
                value_9 = 0;
                do {
                    if (value_6 >= value_4 || value_9 >= value_4) {
                        value_10 = 0;
                    } else {
                        if (value_7 >= 0x9Du)
                            assert_fail("getModuleBounded", "../vendor/qrcodegen/qrcodegen.c", 774,
                                        "21 <= qrsize && qrsize <= 177 && 0 <= x && x < qrsize && 0 <= y && y < qrsize");
                        value_11 = (uint8)buffer_2[(value_8 >> 3) + 1];
                        value_10 = _bittest(&value_11, value_8 & 7);
                    }
                    pointer_1[value_9++] = value_10;
                    ++value_8;
                } while (value_3 != value_9);
                ++value_6;
                value_5 += value_4;
                pointer_1 += value_3;
            } while (value_6 != value_3);
            goto LABEL_21;
        }
        log_printf_7eef0("vi2gether: login QR not made");
    LABEL_20:
        pthread_mutex_lock(&avatar_picture_lock_v1003);
        value_3 = 0;
    LABEL_21:
        data_35e86b4 = value_3;
        ++data_35e86b0;
        return pthread_mutex_unlock(&avatar_picture_lock_v1003);
    }
    result = current_login_state_v1003 & 0xFFFFFFFE;
    login_link_code_v1003[0] = 0;
    login_link_code_v1003[1] = 0;
    login_link_code_v1003[2] = 0;
    login_link_code_v1003[3] = 0;
    login_link_code_v1003[4] = 0;
    login_link_code_v1003[5] = 0;
    login_link_code_v1003[6] = 0;
    login_link_code_v1003[7] = 0;
    int_4ef4b90 = 0;
    *(uint128 *)ymmword_4EF4B94.m256_f32 = 0u;
    *(uint128 *)&ymmword_4EF4B94.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4EF4BB4.m256_f32 = 0u;
    *(uint128 *)&ymmword_4EF4BB4.m256_f32[4] = 0u;
    login_code_expires_at_v1003 = 0;
    if (result == 2)
        goto LABEL_20;
    return result;
}

// Builds the Discord avatar address and starts the download if it changed.
uint8 request_account_avatar_cdb80(void) {
    int128 wide_1; // rdx OVERLAPPED
    int strcmp_2;
    char value_1;
    uint8 result;
    Vec256 vector_1;
    Vec256 vector_2;
    Vec256 vector_3;
    Vec256 vector_4;

    memset(&vector_4, 0, sizeof(vector_4));
    memset(&vector_3, 0, sizeof(vector_3));
    memset(&vector_2, 0, sizeof(vector_2));
    memset(&vector_1, 0, sizeof(vector_1));
    if ((uint64)account_discord_id_v1003 && account_avatar_hash_v1003) {
        snprintf((char *)&vector_1, 0x80u, "https://cdn.discordapp.com/avatars/%llu/%s.png?size=128", account_discord_id_v1003,
                 &account_avatar_hash_v1003);
    } else if ((uint64)account_discord_id_v1003) {
        wide_1 = (uint64)account_discord_id_v1003 >> 22;
        *(int128 *)((char *)&wide_1 - 8) = 0x2AAAAAAAAAAAAAABuLL;
        snprintf((char *)&vector_1, 0x80u, "https://cdn.discordapp.com/embed/avatars/%d.png",
                 -6 * (uint32)((wide_1 * (uint128)0x2AAAAAAAAAAAAAABuLL) >> 64));
    }
    strcmp_2 = strcmp((char *)&vector_1, avatar_request_hash_v1003);
    value_1 = LOW8(vector_1.m256_f32[0]);
    if (strcmp_2 || (result = (is_avatar_thread_busy_v1003 | data_35e86b8) == 0, (result & (LOW8(vector_1.m256_f32[0]) != 0)) == 1)) {
        pthread_mutex_lock(&avatar_picture_lock_v1003);
        LOW32(avatar_request_serial_v1003) = (uint32)avatar_request_serial_v1003 + 1;
        data_35e86b8 = 0;
        ++data_35e86b0;
        result = pthread_mutex_unlock(&avatar_picture_lock_v1003);
        *(Vec256 *)avatar_request_hash_v1003 = vector_1;
        login_block_4ef4c54 = vector_2;
        login_block_4ef4c74 = vector_3;
        avatar_request_account_v1003 = vector_4;
        if (value_1)
            start_avatar_thread_c0f20();
        else
            is_avatar_wanted_v1003 = 0;
    }
    return result;
}

// Writes the login file or removes it.
int save_login_file_cdd00(int arg_1) {
    char value_1;
    void *pointer_1;
    void *pointer_2;

    if (!arg_1)
        return remove("/data/leonida/config/vi2gether.login");
    pointer_1 = fopen("/data/leonida/config/vi2gether.login", "wb");
    if (!pointer_1)
        return log_printf_7eef0("vi2gether: login not saved", value_1);
    pointer_2 = pointer_1;
    fwrite(&account_identity_block_v1003, 1u, 0x10u, pointer_1);
    fwrite(&login_file_record_v1003, 1u, 0x18u, pointer_2);
    return fclose(pointer_2);
}
