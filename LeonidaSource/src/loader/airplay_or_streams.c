// ============================================================================
//  Airplay Or Streams
//  Makes the console an AirPlay speaker: announces it on the network, serves
//  the sender, and receives and decrypts its audio.
//
//  In this file:
//    Starting And Stopping                        7
//    Sender And Song                              7
//    RTSP Session                                 6
//    Audio Packets                                3
//    Network Announcement                         9
//    Keys And Encoding                            10
//    Built Again For Game 1.003.001               2
// ============================================================================

#include "functions.h"

// ============================================================================
//  Starting And Stopping
// ============================================================================

// Starts the airplay receiver thread when kernel memory copies are available.
int64 start_airplay_receiver() {
    int64 result;
    char value_1;

    if (is_direct_memory_access_enabled) {
        start_media_helper_thread(pid, copy_game_memory_direct);
        return log_printf("airplay: receiver %s (/data/leonida/airplay_rx.log)", value_1);
    } else {
        LOW32(result) = log_line("airplay: not started (game memory via ps5debug, the receiver needs kernel copies)");
    }
    return result;
}

// Probably: shuts a socket, joins its thread and frees two buffers.
void stop_airplay_receiver(void) {
    if (web_render_thread_state) {
        is_web_render_running = 0;
        if (web_render_socket >= 0)
            shutdown(web_render_socket, 2);
        pthread_join(newthread, 0);
        web_render_thread_state = 0;
        free_thunk(data_3554208);
        free_thunk(data_3554210);
        *(uint128 *)&data_3554208 = 0u;
    }
}

// Starts the AirPlay and music helper thread for the game process.
int64 start_media_helper_thread(int arg_1, int64 arg_2) {
    int64 result;
    int value_1;
    BOOL value_2;

    result = 0;
    if (!media_helper_owner) {
        media_helper_game_pid = arg_1;
        game_memory_read_function = arg_2;
        atomic_exchange(&is_media_helper_stopping, 0);
        value_1 = pthread_create(&airplay_or_streams_long_5305d38, 0, (void *(*)(void *))media_helper_thread, 0);
        value_2 = value_1 == 0;
        result = (uint32) - (value_1 != 0);
        media_helper_owner = value_2;
    }
    return result;
}

extern Vec256 ymmword_5305DB0;
extern Vec256 ymmword_5305D70;
extern Vec256 ymmword_5305D90;
extern Vec256 ymmword_53B0048;
extern Vec256 ymmword_53B0068;
extern Vec256 ymmword_53B0088;
extern Vec256 ymmword_53B00A8;
extern Vec256 ymmword_53B00C8;
extern Vec256 ymmword_53B00E8;
extern Vec256 ymmword_53B0108;
extern Vec256 ymmword_53B0148;
extern Vec256 ymmword_53B0168;
extern Vec256 ymmword_53B0188;
extern Vec256 ymmword_53B0128;

// Runs self tests and starts AirPlay, the player, the folder station and the game mailbox.
void *media_helper_thread() {
    int value_1, value_2, started, value_3, value_4, value_5, value_7, value_15, value_26, value_27, fds, fds_4, value_33, value_34;
    int value_35, value_36, value_38, value_39, value_40;
    uint64 value_6, value_13, value_14, value_17, value_18, value_19, value_24, value_30, tp_8, value_31;
    int64 value_8, value_11, value_12, value_16, value_20, value_22, value_23, value_25, tp, value_32, value_37;
    int32 value_9;
    uint32 value_10;
    bool value_21;
    BOOL value_28;
    int64 value_29;
    float amount_1;
    Vec256 dest, vector_1, vector_2, vector_3, optval, vector_4, vector_5, vector_6, vector_7, vector_8;
    int128 wide_1, nptr;
    uint8 *current_media_receive_buffer;
    void *pointer_1;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    Vec256 *p_dest;
    int *pointer_2;
    char *text_5;
    void *newthread;
    void *th;
    void *pointer_3;
    void *pointer_4;

    write_airplay_log("====");
    LOW32(vector_8.m256_f32[0]) = 25185;
    if (!strcasecmp(".mp3", ".mp3") && !strcasecmp(".MP3", ".mp3") && strcasecmp(".txt", ".mp3") && strcasecmp("flac", ".mp3") &&
        (uint32)is_station_song_name("a.FLAC", 2) && (uint32)is_station_song_name("b.mp3", 2) &&
        !(uint32)is_station_song_name(".flac", 2) && (uint32)get_song_file_type("a.MP3") == 1 &&
        (uint32)get_song_file_type("b.c.flac") == 2 && (uint32)get_song_file_type("x.wav") == 3 &&
        (uint32)get_song_file_type("y.Ogg") == 4 && !(uint32)get_song_file_type("z.m4a") && !(uint32)get_song_file_type("mp3") &&
        (uint32)is_safe_song_name("A - B.ogg", 0) && !(uint32)is_safe_song_name(".x.mp3", 0) && !(uint32)is_safe_song_name("a/b.mp3", 0) &&
        !(uint32)is_safe_song_name("a.txt", 0) && (uint32)is_safe_song_name("My Station", 1)) {
        is_safe_song_name("..", 1);
    }
    memset(&dest, 0, sizeof(dest));
    memset(&vector_3, 0, sizeof(vector_3));
    memset(&vector_2, 0, sizeof(vector_2));
    memset(&vector_1, 0, sizeof(vector_1));
    LOW8(dest.m256_f32[0]) = 102;
    memset(&vector_6, 0, sizeof(vector_6));
    memset(&vector_5, 0, sizeof(vector_5));
    memset(&vector_4, 0, sizeof(vector_4));
    memset(&optval, 0, sizeof(optval));
    ((void (*)())parse_song_info_json)("{\"title\":\"T\\u00e9\",\"x\":{\"artist\":\"no\"}}", 39, &dest, &optval, 0.0);
    write_airplay_logf("airplay_rx %s in the loader helper: game pid %d, port %d, AirBox ext+0x%x, selftest %s");
    value_1 = socket(2, 1, 0);
    LOW32(optval.m256_f32[0]) = 1;
    if (value_1 < 0)
        goto LABEL_7;
    value_2 = value_1;
    setsockopt(value_1, 0xFFFF, 4, &optval, 4u);
    *(uint128 *)dest.m256_f32 = airplay_or_streams_block_ab7b20;
    if (bind(value_2, &dest, 0x10u) || listen(value_2, 2)) {
        close(value_2);
    LABEL_7:
        write_airplay_log("port 9045 busy: the Mac bridge is off, AirPlay still starts");
        value_2 = -1;
    }
    pthread_mutex_init(&media_audio_lock, 0);
    pthread_mutex_init(&data_5305d48, 0);
    *(uint64 *)vector_6.m256_f32 = 0xEFF70LL;
    vector_5 = airplay_or_streams_pointer_a3a620;
    vector_4 = airplay_or_streams_pointer_a3a600;
    optval = airplay_or_streams_pointer_a3a5e0;
    pthread_mutex_init(&data_5305d50, 0);
    *(uint128 *)ymmword_5305D70.m256_f32 = 0u;
    *(uint128 *)&ymmword_5305D70.m256_f32[4] = 0u;
    *(uint128 *)ymmword_5305D90.m256_f32 = 0u;
    *(uint128 *)&ymmword_5305D90.m256_f32[4] = 0u;
    *(uint128 *)ymmword_5305DB0.m256_f32 = 0u;
    *(uint128 *)&ymmword_5305DB0.m256_f32[4] = 0u;
    data_5305d58 = &airplay_or_streams_data_5305dd0;
    data_5305d60 = airplay_or_streams_block_ab7090;
    ymmword_5305D70.m256_f32[6] = 0.0;
    *(uint128 *)&ymmword_5305D70.m256_f32[2] = 0u;
    *(uint64 *)&ymmword_5305D90.m256_f32[2] = 0x40F5AE0000000000LL;
    started = start_airplay_receiver_f51e0((int128 *)&optval);
    write_airplay_logf("airplay: speaker LeonidaVI %s (%d)");
    if (!started) {
        value_38 = 0;
        value_3 = pthread_create(&newthread, 0, (void *(*)(void *))airplay_output_thread, 0);
        LOW8(value_3) = value_3 == 0;
        value_39 = value_3;
        goto LABEL_14;
    }
    if (started != -3) {
        value_38 = started;
        value_39 = 0;
    LABEL_14:
        pthread_create(&th, 0, (void *(*)(void *))game_mailbox_thread, 0);
        value_35 = pthread_create(&pointer_3, 0, (void *(*)(void *))folder_station_thread, 0);
        write_airplay_logf("music: folder station /data/leonida/music %s");
        value_36 = pthread_create(&pointer_4, 0, (void *(*)(void *))music_player_thread, 0);
        write_airplay_logf("player: Leonida Player /data/leonida/player %s");
        value_4 = -1;
        if (is_media_helper_stopping) {
        LABEL_15:
            if (value_38) {
                if ((uint8)value_39)
                    goto LABEL_17;
            } else {
                stop_airplay_receiver_f70b0();
                if ((uint8)value_39) {
                LABEL_17:
                    pthread_join(newthread, 0);
                    if (value_4 < 0) {
                    LABEL_125:
                        if (value_2 >= 0)
                            close(value_2);
                        pthread_join(th, 0);
                        if (value_35) {
                            if (value_36) {
                            LABEL_129:
                                write_airplay_log("stopped");
                                return 0;
                            }
                        } else {
                            pthread_join(pointer_3, 0);
                            if (value_36)
                                goto LABEL_129;
                        }
                        pthread_join(pointer_4, 0);
                        goto LABEL_129;
                    }
                LABEL_124:
                    close(value_4);
                    goto LABEL_125;
                }
            }
            if (value_4 < 0)
                goto LABEL_125;
            goto LABEL_124;
        }
        value_5 = -1;
        value_6 = 0;
        value_40 = value_2;
    LABEL_24:
        fds = value_2;
        fds_4 = 1;
        value_33 = value_5;
        value_34 = 1;
        if (poll(&fds, (value_5 >> 31) + 2, 50) <= 0)
            goto LABEL_114;
        if ((fds_4 & 0x10000) != 0) {
            LOW32(vector_8.m256_f32[0]) = 16;
            value_7 = accept(value_2, &dest, &vector_8);
            LOW32(vector_7.m256_f32[0]) = 1;
            if (value_7 >= 0) {
                value_4 = value_7;
                if (value_5 >= 0) {
                    write_airplay_log("client: replaced by a new connection");
                    close(value_5);
                    atomic_exchange(&is_airplay_streaming, 0);
                    pthread_mutex_lock(&media_audio_lock);
                    *(uint128 *)ymmword_53B0188.m256_f32 = 0u;
                    *(uint128 *)media_track_title = 0u;
                    *(uint128 *)&media_track_title[16] = 0u;
                    *(uint128 *)ymmword_53B0048.m256_f32 = 0u;
                    *(uint128 *)&ymmword_53B0048.m256_f32[4] = 0u;
                    *(uint128 *)ymmword_53B0068.m256_f32 = 0u;
                    *(uint128 *)&ymmword_53B0068.m256_f32[4] = 0u;
                    *(uint128 *)ymmword_53B0088.m256_f32 = 0u;
                    *(uint128 *)&ymmword_53B0088.m256_f32[4] = 0u;
                    *(uint128 *)ymmword_53B00A8.m256_f32 = 0u;
                    *(uint128 *)&ymmword_53B00A8.m256_f32[4] = 0u;
                    *(uint128 *)ymmword_53B00C8.m256_f32 = 0u;
                    *(uint128 *)&ymmword_53B00C8.m256_f32[4] = 0u;
                    *(uint128 *)ymmword_53B00E8.m256_f32 = 0u;
                    *(uint128 *)&ymmword_53B00E8.m256_f32[4] = 0u;
                    *(uint128 *)ymmword_53B0108.m256_f32 = 0u;
                    *(uint128 *)&ymmword_53B0108.m256_f32[4] = 0u;
                    *(uint128 *)ymmword_53B0128.m256_f32 = 0u;
                    *(uint128 *)&ymmword_53B0128.m256_f32[4] = 0u;
                    *(uint128 *)ymmword_53B0148.m256_f32 = 0u;
                    *(uint128 *)&ymmword_53B0148.m256_f32[4] = 0u;
                    *(uint128 *)ymmword_53B0168.m256_f32 = 0u;
                    *(uint128 *)&ymmword_53B0168.m256_f32[4] = 0u;
                    *(uint128 *)&ymmword_53B0188.m256_f32[3] = 0u;
                    *(uint128 *)&ymmword_53B0188.m256_f32[7] = 0u;
                    ++media_track_change_count;
                    pthread_mutex_unlock(&media_audio_lock);
                }
                media_helper_state = 1;
                is_media_peer_local = LOW32(dest.m256_f32[1]) == 16777343;
                setsockopt(value_4, 6, 1, &vector_7, 4u);
                if (!is_media_peer_local) {
                    __inet_ntoa(AS(struct in_addr, LOW32(dest.m256_f32[1])));
                    write_airplay_logf("client: %s connected");
                }
                value_6 = 0;
                goto LABEL_23;
            }
        }
        if (value_5 < 0)
            goto LABEL_110;
        if ((value_34 & 0x190000) == 0) {
            value_9 = atomic_exchange(&pending_media_command, 0);
            LOW8(value_10) = 0;
            if (!value_9)
                goto LABEL_22;
            goto LABEL_118;
        }
        value_8 = recv(value_5, (char *)&media_receive_buffer + value_6, 131096 - value_6, 0);
        if (value_8 <= 0) {
        LABEL_105:
            if (!is_media_peer_local) {
                if (value_8 < 0) {
                    pointer_2 = __error();
                    strerror(*pointer_2);
                }
                write_airplay_logf("client: disconnected (%s)");
            }
            close(value_5);
            atomic_exchange(&is_airplay_streaming, 0);
            pthread_mutex_lock(&media_audio_lock);
            *(uint128 *)ymmword_53B0188.m256_f32 = 0u;
            *(uint128 *)media_track_title = 0u;
            *(uint128 *)&media_track_title[16] = 0u;
            *(uint128 *)ymmword_53B0048.m256_f32 = 0u;
            *(uint128 *)&ymmword_53B0048.m256_f32[4] = 0u;
            *(uint128 *)ymmword_53B0068.m256_f32 = 0u;
            *(uint128 *)&ymmword_53B0068.m256_f32[4] = 0u;
            *(uint128 *)ymmword_53B0088.m256_f32 = 0u;
            *(uint128 *)&ymmword_53B0088.m256_f32[4] = 0u;
            *(uint128 *)ymmword_53B00A8.m256_f32 = 0u;
            *(uint128 *)&ymmword_53B00A8.m256_f32[4] = 0u;
            *(uint128 *)ymmword_53B00C8.m256_f32 = 0u;
            *(uint128 *)&ymmword_53B00C8.m256_f32[4] = 0u;
            *(uint128 *)ymmword_53B00E8.m256_f32 = 0u;
            *(uint128 *)&ymmword_53B00E8.m256_f32[4] = 0u;
            *(uint128 *)ymmword_53B0108.m256_f32 = 0u;
            *(uint128 *)&ymmword_53B0108.m256_f32[4] = 0u;
            *(uint128 *)ymmword_53B0128.m256_f32 = 0u;
            *(uint128 *)&ymmword_53B0128.m256_f32[4] = 0u;
            *(uint128 *)ymmword_53B0148.m256_f32 = 0u;
            *(uint128 *)&ymmword_53B0148.m256_f32[4] = 0u;
            *(uint128 *)ymmword_53B0168.m256_f32 = 0u;
            *(uint128 *)&ymmword_53B0168.m256_f32[4] = 0u;
            *(uint128 *)&ymmword_53B0188.m256_f32[3] = 0u;
            *(uint128 *)&ymmword_53B0188.m256_f32[7] = 0u;
            ++media_track_change_count;
            pthread_mutex_unlock(&media_audio_lock);
        LABEL_110:
            value_5 = -1;
            goto LABEL_114;
        }
        value_6 += value_8;
        if (value_6 < 0xC) {
            current_media_receive_buffer = (uint8 *)&media_receive_buffer;
            goto LABEL_113;
        }
        value_11 = 0;
        value_32 = value_8;
        value_31 = value_6;
        while (1) {
            value_13 = *(uint32 *)((char *)&media_receive_buffer + value_11 + 8);
            value_12 = value_11;
            current_media_receive_buffer = (uint8 *)&media_receive_buffer + value_11;
            value_14 = 0;
            if (value_6 >= value_13 + 12)
                value_14 = value_13 + 12;
            if (*(uint32 *)((char *)&media_receive_buffer + value_12) != 827347788 || (uint32)value_13 >= 0x10001) {
                memmove(&media_receive_buffer, current_media_receive_buffer, value_6);
                value_2 = value_40;
                value_8 = value_32;
                goto LABEL_105;
            }
            if (value_6 < value_13 + 12) {
            LABEL_112:
                value_2 = value_40;
            LABEL_113:
                memmove(&media_receive_buffer, current_media_receive_buffer, value_6);
            LABEL_114:
                value_9 = atomic_exchange(&pending_media_command, 0);
                if (value_9 != 0 && value_5 < 0) {
                    if (has_music_skip_request) {
                        atomic_exchange(&pending_station_command, value_9);
                        value_4 = -1;
                        goto LABEL_23;
                    }
                    value_5 = -1;
                LABEL_21:
                    send_dacp_command(*((char **)&airplay_or_streams_data_a3a650 + value_9));
                    write_airplay_logf("airplay: %s -> %d");
                LABEL_22:
                    value_4 = value_5;
                    goto LABEL_23;
                }
                value_10 = (uint32)value_5 >> 31;
                if (!value_9)
                    goto LABEL_22;
            LABEL_118:
                if (((is_airplay_track_active == 0) & (uint8) ~(uint8)value_10) == 0)
                    goto LABEL_21;
                if (value_5 >= 0) {
                    value_30 = value_6;
                    text_5 = (char *)data_a3a680[value_9];
                    *(uint128 *)&dest.m256_f32[3] = *(int128 *)((char *)&airplay_or_streams_block_3480200 + 12);
                    *(uint128 *)dest.m256_f32 = airplay_or_streams_block_3480200;
                    LOW32(amount_1) = strlen(text_5);
                    dest.m256_f32[2] = amount_1;
                    memcpy(&dest.m256_f32[3], text_5, LOW32(amount_1));
                    send(value_5, &dest, (uint32)(LOW32(amount_1) + 12), 0x20000);
                    write_airplay_logf("command: %s sent (%zd)");
                    value_6 = value_30;
                    goto LABEL_22;
                }
                value_4 = -1;
            LABEL_23:
                value_5 = value_4;
                if (is_media_helper_stopping)
                    goto LABEL_15;
                goto LABEL_24;
            }
            value_15 = current_media_receive_buffer[4];
            pointer_1 = current_media_receive_buffer + 12;
            switch (value_15) {
            case 3:
                if ((uint32)value_13 < 0x100)
                    goto LABEL_95;
                value_22 = 267;
                while (value_22 != 12) {
                    value_21 = (char)current_media_receive_buffer[value_22] < -64;
                    value_23 = --value_22;
                    if (!value_21) {
                        value_13 = value_23 - 11;
                        goto LABEL_95;
                    }
                }
                value_13 = 0;
            LABEL_95:
                value_37 = value_12;
                memcpy(&dest, current_media_receive_buffer + 12, value_13);
                *((uint8 *)dest.m256_f32 + value_13) = 0;
                LOW32(value_29) = 0;
                if (strstr((char *)&dest, "rate=48000") && strstr((char *)&dest, "channels=2"))
                    value_29 = strstr((char *)&dest, "format=s16le") != 0;
                p_dest = &dest;
                media_helper_state = value_29;
                while (1) {
                    if (LOW8(p_dest->m256_f32[0]) == 10) {
                        LOW8(p_dest->m256_f32[0]) = 32;
                    } else if (!LOW8(p_dest->m256_f32[0])) {
                        write_airplay_logf("hello: %s%s");
                        atomic_exchange(&is_airplay_streaming, 1);
                        goto LABEL_41;
                    }
                    p_dest = (Vec256 *)((char *)p_dest + 1);
                }
            case 2:
                value_17 = (uint64)pointer_1 + value_13;
                value_18 = 0;
                value_37 = value_12;
                nptr = 0u;
                wide_1 = 0u;
                memset(&vector_8, 0, sizeof(vector_8));
                memset(&vector_7, 0, sizeof(vector_7));
                do {
                    text_1 = (char *)memchr(pointer_1, 10, value_17 - (uint64)pointer_1);
                    *(uint64 *)&vector_8.m256_f32[2 * value_18] = pointer_1;
                    if (!text_1)
                        text_1 = (char *)value_17;
                    *(uint64 *)&vector_7.m256_f32[2 * value_18] = (uint8 *)(text_1) - (uint8 *)((uint8 *)pointer_1);
                    if (value_18 > 4)
                        break;
                    ++value_18;
                    pointer_1 = text_1 + 1;
                } while ((uint64)(text_1 + 1) <= value_17);
                value_19 = *(uint64 *)vector_7.m256_f32;
                text_2 = *(char **)vector_8.m256_f32;
                pthread_mutex_lock(&media_audio_lock);
                strcpy((char *)&dest, media_track_title);
                if (!text_2)
                    text_2 = &byte_a816a4;
                if (value_19 >= 0x80) {
                    value_20 = 128;
                    while (value_20 != 1) {
                        value_21 = text_2[value_20 - 1] < 0xC0;
                        value_19 = --value_20;
                        if (!value_21)
                            goto LABEL_77;
                    }
                    value_19 = 0;
                }
            LABEL_77:
                memcpy(media_track_title, text_2, value_19);
                text_3 = *(char **)&vector_8.m256_f32[2];
                media_track_title[value_19] = 0;
                value_24 = *(uint64 *)&vector_7.m256_f32[2];
                if (!text_3)
                    text_3 = &byte_a816a4;
                if (*(uint64 *)&vector_7.m256_f32[2] >= 0x80u) {
                    value_25 = 128;
                    while (value_25 != 1) {
                        value_21 = text_3[value_25 - 1] < 0xC0;
                        value_24 = --value_25;
                        if (!value_21)
                            goto LABEL_85;
                    }
                    value_24 = 0;
                }
            LABEL_85:
                memcpy(&media_track_artist, text_3, value_24);
                text_4 = *(char **)&vector_8.m256_f32[6];
                media_track_title[value_24 + 128] = 0;
                value_26 = 0;
                *(uint64 *)ymmword_53B0128.m256_f32 = 0x796669746F7053LL;
                value_27 = 0;
                if (text_4)
                    value_27 = strtoul(text_4, 0, 10);
                LOW32(media_track_progress) = value_27;
                if ((uint64)nptr)
                    value_26 = strtoul((char *)nptr, 0, 10);
                value_28 = 0;
                HIGH32(media_track_progress) = value_26;
                if (*((uint64 *)&nptr + 1) && *((uint64 *)&wide_1 + 1))
                    value_28 = **((uint8 **)&nptr + 1) == 49;
                has_media_track_info = value_28;
                clock_gettime(4, &tp);
                media_progress_updated_at = 1000 * tp + tp_8 / 0xF4240;
                ++media_track_change_count;
                if ((uint32)strcmp(&dest, media_track_title))
                    write_airplay_logf("now playing: %s - %s (%s)");
                pthread_mutex_unlock(&media_audio_lock);
            LABEL_41:
                value_12 = value_37;
                goto LABEL_42;
            case 1:
                if ((value_13 & 3) != 0 || !media_helper_state || is_airplay_track_active)
                    goto LABEL_42;
                value_16 = value_12;
                atomic_add(&airplay_frames_received, (uint32)value_13 >> 2);
                write_game_audio_ring((int64)(current_media_receive_buffer + 12), value_13);
                break;
            default:
                if ((uint8)value_15 != 127 || !is_media_peer_local)
                    goto LABEL_42;
                value_16 = value_12;
                write_airplay_log("quit: asked by a newer receiver");
                atomic_exchange(&is_media_helper_stopping, 1);
                break;
            }
            value_12 = value_16;
        LABEL_42:
            value_11 = value_12 + value_14;
            value_6 = value_31 - value_11;
            if (value_31 - value_11 <= 0xB) {
                current_media_receive_buffer = (uint8 *)&media_receive_buffer + value_11;
                goto LABEL_112;
            }
        }
    }
    write_airplay_log("port 5000 busy: another receiver runs, the loader's one is not started");
    if (value_2 >= 0)
        close(value_2);
    return 0;
}

// Signals the media helper to stop and joins it.
int stop_media_helper_thread(void) {
    int result;

    if (media_helper_owner) {
        atomic_exchange(&is_media_helper_stopping, 1);
        result = pthread_join(airplay_or_streams_long_5305d38, 0);
        media_helper_owner = 0;
    }
    return result;
}

extern Vec256 ymmword_54A15F0;
extern Vec256 ymmword_54A1610;
extern Vec256 ymmword_54A15D0;

// Self tests the crypto, opens the RTSP port and announces the speaker.
int64 start_airplay_receiver_f51e0(int128 *pointer_1) {
    __int64 _AX;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6;
    int test_airplay_crypto_2, value_2, value_3, value_5, value_6;
    int64 result, addr_8;
    uint32 value_1, value_4;
    int *pointer_2;
    char *text_1;
    char *text_2;
    uint8 buffer_1[108];
    uint32 addr[2];
    int optval[5];

    airplay_extra_callback = *((uint64 *)pointer_1 + 12);
    wide_2 = pointer_1[1];
    wide_1 = *pointer_1;
    wide_4 = pointer_1[3];
    wide_3 = pointer_1[2];
    wide_6 = pointer_1[5];
    wide_5 = pointer_1[4];
    *(uint128 *)ymmword_54A1610.m256_f32 = wide_5;
    *(uint128 *)&ymmword_54A1610.m256_f32[4] = wide_6;
    *(uint128 *)ymmword_54A15F0.m256_f32 = wide_3;
    *(uint128 *)&ymmword_54A15F0.m256_f32[4] = wide_4;
    *(uint128 *)ymmword_54A15D0.m256_f32 = wide_1;
    *(uint128 *)&ymmword_54A15D0.m256_f32[4] = wide_2;
    is_airplay_receiver_stopping = 0;
    test_airplay_crypto_2 = test_airplay_crypto();
    if (test_airplay_crypto_2) {
        log_airplay_receiver("crypto self-test FAILED at %d", test_airplay_crypto_2);
        return 0xFFFFFFFFLL;
    }
    value_1 = 0;
    pthread_mutex_init(&airplay_receiver_lock, 0);
    if (!*(uint64 *)&ymmword_54A15D0.m256_f32[4]) {
        value_5 = socket(2, 2, 0);
        if (value_5 >= 0) {
            *(uint64 *)&wide_1 = 889192960;
            value_6 = value_5;
            *(uint128 *)buffer_1 = airplay_or_streams_block_ab7d00;
            __inet_pton(2, "8.8.8.8", &buffer_1[4]);
            addr[0] = 16;
            value_1 = 0;
            if (!connect(value_6, buffer_1, 0x10u)) {
                value_1 = 0;
                if (!getsockname(value_6, buffer_1, addr))
                    value_1 = *(uint32 *)&buffer_1[4];
            }
            close(value_6);
        }
        airplay_or_streams_data_54a1648 = value_1;
        if (value_1)
            goto LABEL_6;
    LABEL_19:
        log_airplay_receiver("no IPv4 address", *(double *)&wide_1, *(double *)&wide_3, *(double *)&wide_5);
        return 4294967294LL;
    }
    __inet_pton(2, *(char **)&ymmword_54A15D0.m256_f32[4], &airplay_or_streams_data_54a1648);
    value_1 = airplay_or_streams_data_54a1648;
    if (!airplay_or_streams_data_54a1648)
        goto LABEL_19;
LABEL_6:
    value_2 = 5000;
    airplay_or_streams_data_54a164c = 19458;
    airplay_or_streams_data_54a164e = value_1;
    if (LOW32(ymmword_54A15D0.m256_f32[2]))
        value_2 = LOW32(ymmword_54A15D0.m256_f32[2]);
    airplay_or_streams_data_54a1654 = value_2;
    value_3 = socket(2, 1, 0);
    _AX = airplay_or_streams_data_54a1654;
    LOW16(addr[0]) = 512;
    optval[0] = 1;
    *(uint16 *)((char *)&addr + 2) = __builtin_bswap16(_AX);
    addr[1] = 0;
    addr_8 = 0;
    setsockopt(value_3, 0xFFFF, 4, optval, 4u);
    if (value_3 < 0 || bind(value_3, addr, 0x10u) || listen(value_3, 4)) {
        value_4 = airplay_or_streams_data_54a1654;
        pointer_2 = __error();
        text_1 = strerror(*pointer_2);
        log_airplay_receiver("rtsp: port %d busy (%s)", value_4, text_1);
        result = 4294967293LL;
        if (value_3 >= 0) {
            close(value_3);
            return 4294967293LL;
        }
    } else {
        airplay_server_socket = value_3;
        if (pthread_create(&airplay_or_streams_data_54a1658, 0, (void *(*)(void *))rtsp_server_thread, 0)) {
            close(value_3);
            airplay_server_socket = -1;
            return 4294967292LL;
        } else {
            ((int (*)())format_raop_service_name)(*(uint64 *)ymmword_54A15D0.m256_f32, airplay_or_streams_data_54a1648, buffer_1, 96,
                                                  *(double *)&wide_1, *(double *)&wide_3, *(double *)&wide_5);
            text_2 = __inet_ntoa(AS(struct in_addr, airplay_or_streams_data_54a1648));
            log_airplay_receiver("airplay_rx: \"%s\" on %s:%d (crypto ok)", buffer_1, text_2, airplay_or_streams_data_54a1654);
            if (LOW32(ymmword_54A15D0.m256_f32[3])) {
                airplay_or_streams_data_54a1660 = 0;
            } else {
                airplay_or_streams_data_54a1660 =
                    ((int64 (*)())start_mdns_responder)(*(uint64 *)ymmword_54A15D0.m256_f32, airplay_or_streams_data_54a1648,
                                                        &airplay_or_streams_data_54a164c, airplay_or_streams_data_54a1654,
                                                        "txtvers=1\n"
                                                        "ch=2\n"
                                                        "cn=0,1\n"
                                                        "et=0,1\n"
                                                        "sv=false\n"
                                                        "da=true\n"
                                                        "sr=44100\n"
                                                        "ss=16\n"
                                                        "pw=false\n"
                                                        "vn=65537\n"
                                                        "tp=UDP\n"
                                                        "md=0,1,2\n"
                                                        "vs=130.14\n"
                                                        "am=AirPort10,115\n"
                                                        "sf=0x4",
                                                        *(uint64 *)&ymmword_54A1610.m256_f32[2], *(uint64 *)buffer_1) == 0;
                if (!((uint8)airplay_or_streams_data_54a1660 | (LOW32(ymmword_54A15D0.m256_f32[3]) != 0)))
                    log_airplay_receiver("mdns: responder not started (no discovery)");
            }
            return 0;
        }
    }
    return result;
}

// Stops the RTSP thread, closes its socket and withdraws the announcement.
int stop_airplay_receiver_f70b0(void) {
    int result;

    if (airplay_server_socket >= 0) {
        is_airplay_receiver_stopping = 1;
        pthread_join(airplay_or_streams_data_54a1658, 0);
        result = close(airplay_server_socket);
        airplay_server_socket = -1;
        if (airplay_or_streams_data_54a1660) {
            result = stop_mdns_responder();
            airplay_or_streams_data_54a1660 = 0;
        }
    }
    return result;
}

// ============================================================================
//  Sender And Song
// ============================================================================

// Stores the title and artist of the current AirPlay song.
int64 set_airplay_track_info(char *s, const char *src) {
    uint64 value_1, value_4, value_5;
    int64 value_2, value_6;
    bool value_3;
    char *text_1;
    char *text_2;
    uint64 tp[7];

    text_1 = s;
    pthread_mutex_lock(&media_audio_lock);
    text_2 = &byte_a816a4;
    if (s) {
        value_1 = strlen(s);
        if (value_1 < 0x80)
            goto LABEL_9;
        value_2 = 128;
        while (value_2 != 1) {
            value_3 = s[value_2 - 1] < -64;
            value_1 = --value_2;
            if (!value_3)
                goto LABEL_9;
        }
    } else {
        text_1 = &byte_a816a4;
    }
    value_1 = 0;
LABEL_9:
    memcpy(media_track_title, text_1, value_1);
    media_track_title[value_1] = 0;
    if (!src) {
    LABEL_17:
        value_5 = 0;
        goto LABEL_18;
    }
    value_4 = strlen(src);
    if (value_4 >= 0x80) {
        value_6 = 128;
        while (value_6 != 1) {
            value_3 = src[value_6 - 1] < 0xC0;
            value_5 = --value_6;
            if (!value_3)
                goto LABEL_15;
        }
        text_2 = src;
        goto LABEL_17;
    }
    value_5 = value_4;
LABEL_15:
    text_2 = src;
LABEL_18:
    memcpy(&media_track_artist, text_2, value_5);
    media_track_title[value_5 + 128] = 0;
    has_media_track_info = 1;
    clock_gettime(4, tp);
    media_progress_updated_at = 1000LL * tp[0] + tp[1] / 0xF4240uLL;
    ++media_track_change_count;
    pthread_mutex_unlock(&media_audio_lock);
    return write_airplay_logf("airplay: now playing %s - %s");
}

// Turns the phone's volume in dB into a gain.
int set_airplay_volume(vec_f4 vector_1_in, int64 arg_1, int64 arg_2) {
    Vec128 vector_1 = {.f4 = vector_1_in};
    float amount_1;
    Vec128 vector_2, vector_3, vector_4, vector_5;
    char value_1;

    amount_1 = 0.0;
    if (vector_1.m128_f32[0] >= -30.0) {
        if (vector_1.m128_f32[0] >= 0.0) {
            amount_1 = 1.0;
        } else {
            vector_2.m128_i32[0] = 1063524499;
            vector_2.m128_i32[1] = 1063524499;
            vector_2.m128_i32[2] = 1063524499;
            vector_2.m128_i32[3] = 1063524499;
            vector_3 = vector_1;
            amount_1 = 1.0;
            do {
                vector_4 = (Vec128)0x3F800000u;
                vector_5 = v_cmpltss((Vec128)0xBF800000, vector_3);
                vector_4.m128_f32[0] = (float)(vector_3.m128_f32[0] * 0.115) + 1.0;
                vector_3.m128_f32[0] = vector_3.m128_f32[0] + 1.0;
                amount_1 = v_blendvps(vector_2, vector_4, vector_5).m128_f32[0] * amount_1;
            } while (vector_3.m128_f32[0] < 0.0);
        }
    }
    atomic_exchange(&airplay_volume, LOW_INT32(amount_1));
    if (vector_1.m128_f32[0] >= -30.0)
        return write_airplay_logf("airplay: phone volume %d %% (%.2f dB, gain %.2f)", value_1);
    else
        return write_airplay_log("airplay: phone volume 0 % (mute)");
}

// Stores two progress values of the song with the time.
int set_airplay_progress(int arg_1, int arg_2) {
    uint64 tp[5];

    pthread_mutex_lock(&media_audio_lock);
    HIGH32(media_track_progress) = arg_1;
    LOW32(media_track_progress) = arg_2;
    clock_gettime(4, tp);
    media_progress_updated_at = 1000LL * tp[0] + tp[1] / 0xF4240uLL;
    return pthread_mutex_unlock(&media_audio_lock);
}

extern Vec256 ymmword_5305D70;
extern Vec256 ymmword_5305D90;
extern Vec256 ymmword_53B00A8;

// Sets up resampling and clears the buffer when a sender starts.
int64 begin_airplay_stream(void) {
    int airplay_sample_rate;
    int64 result;

    airplay_sample_rate = get_airplay_sample_rate();
    init_resampler(data_53a7e10, airplay_sample_rate, 0xBB80u);
    pthread_mutex_lock(&data_5305d50);
    *(uint128 *)&ymmword_5305D70.m256_f32[2] = *(uint64 *)ymmword_5305D70.m256_f32;
    ymmword_5305D70.m256_f32[6] = 0.0;
    *(uint64 *)ymmword_5305D90.m256_f32 = 0;
    *(double *)&ymmword_5305D90.m256_f32[2] = (double)data_5305d64;
    *(uint64 *)&ymmword_5305D90.m256_f32[4] = 0;
    pthread_mutex_unlock(&data_5305d50);
    get_airplay_sample_rate();
    write_airplay_logf("airplay: %d Hz -> %d Hz, jitter buffer %d ms");
    pthread_mutex_lock(&media_audio_lock);
    LOW8(ymmword_53B00A8.m256_f32[0]) = 0;
    media_track_title[0] = 0;
    has_media_track_info = 1;
    ++media_track_change_count;
    pthread_mutex_unlock(&media_audio_lock);
    atomic_exchange(&is_airplay_track_active, 1);
    atomic_exchange(&is_airplay_streaming, 1);
    LOW32(result) = write_airplay_log("airplay: a sender started streaming");
    return result;
}

extern Vec256 ymmword_5305D70;
extern Vec256 ymmword_5305D90;
extern Vec256 ymmword_53B0048;
extern Vec256 ymmword_53B0068;
extern Vec256 ymmword_53B0088;
extern Vec256 ymmword_53B00A8;
extern Vec256 ymmword_53B00C8;
extern Vec256 ymmword_53B00E8;
extern Vec256 ymmword_53B0108;
extern Vec256 ymmword_53B0128;
extern Vec256 ymmword_53B0148;
extern Vec256 ymmword_53B0168;
extern Vec256 ymmword_53B0188;

// Clears the buffer and song data when the sender stops.
int64 end_airplay_stream(void) {
    int64 result;
    uint8 tp[48];

    atomic_exchange(&is_airplay_track_active, 0);
    pthread_mutex_lock(&data_5305d50);
    *(uint128 *)&ymmword_5305D70.m256_f32[2] = *(uint64 *)ymmword_5305D70.m256_f32;
    ymmword_5305D70.m256_f32[6] = 0.0;
    *(uint64 *)ymmword_5305D90.m256_f32 = 0;
    *(double *)&ymmword_5305D90.m256_f32[2] = (double)data_5305d64;
    *(uint64 *)&ymmword_5305D90.m256_f32[4] = 0;
    pthread_mutex_unlock(&data_5305d50);
    atomic_exchange(&is_airplay_streaming, 0);
    pthread_mutex_lock(&media_audio_lock);
    *(uint128 *)ymmword_53B0188.m256_f32 = 0u;
    *(uint128 *)media_track_title = 0u;
    *(uint128 *)&media_track_title[16] = 0u;
    *(uint128 *)ymmword_53B0048.m256_f32 = 0u;
    *(uint128 *)&ymmword_53B0048.m256_f32[4] = 0u;
    *(uint128 *)ymmword_53B0068.m256_f32 = 0u;
    *(uint128 *)&ymmword_53B0068.m256_f32[4] = 0u;
    *(uint128 *)ymmword_53B0088.m256_f32 = 0u;
    *(uint128 *)&ymmword_53B0088.m256_f32[4] = 0u;
    *(uint128 *)ymmword_53B00A8.m256_f32 = 0u;
    *(uint128 *)&ymmword_53B00A8.m256_f32[4] = 0u;
    *(uint128 *)ymmword_53B00C8.m256_f32 = 0u;
    *(uint128 *)&ymmword_53B00C8.m256_f32[4] = 0u;
    *(uint128 *)ymmword_53B00E8.m256_f32 = 0u;
    *(uint128 *)&ymmword_53B00E8.m256_f32[4] = 0u;
    *(uint128 *)ymmword_53B0108.m256_f32 = 0u;
    *(uint128 *)&ymmword_53B0108.m256_f32[4] = 0u;
    *(uint128 *)ymmword_53B0128.m256_f32 = 0u;
    *(uint128 *)&ymmword_53B0128.m256_f32[4] = 0u;
    *(uint128 *)ymmword_53B0148.m256_f32 = 0u;
    *(uint128 *)&ymmword_53B0148.m256_f32[4] = 0u;
    *(uint128 *)ymmword_53B0168.m256_f32 = 0u;
    *(uint128 *)&ymmword_53B0168.m256_f32[4] = 0u;
    *(uint128 *)&ymmword_53B0188.m256_f32[3] = 0u;
    *(uint128 *)&ymmword_53B0188.m256_f32[7] = 0u;
    ++media_track_change_count;
    pthread_mutex_unlock(&media_audio_lock);
    clock_gettime(4, tp);
    pthread_mutex_lock(&media_audio_lock);
    cover_art_size = 0;
    cover_art_serial += (cover_art_serial == -1) + 1;
    pthread_mutex_unlock(&media_audio_lock);
    LOW32(result) = write_airplay_log("airplay: sender stopped");
    return result;
}

// Stores the sender's name, AirPlay if none.
int set_airplay_sender_name(char *s) {
    uint64 value_1;
    int64 value_2;
    bool value_3;
    char *text;

    pthread_mutex_lock(&media_audio_lock);
    value_1 = 7;
    if (s) {
        text = "AirPlay";
        if (*s) {
            value_1 = strlen(s);
            text = s;
            if (value_1 >= 0x80) {
                value_2 = 128;
                while (value_2 != 1) {
                    value_3 = s[value_2 - 1] < -64;
                    value_1 = --value_2;
                    if (!value_3) {
                        text = s;
                        goto LABEL_10;
                    }
                }
                text = s;
                value_1 = 0;
            }
        }
    } else {
        text = "AirPlay";
    }
LABEL_10:
    memcpy(&airplay_sender_name, text, value_1);
    media_track_title[value_1 + 256] = 0;
    ++media_track_change_count;
    return pthread_mutex_unlock(&media_audio_lock);
}

extern Vec256 ymmword_5305D70;
extern Vec256 ymmword_5305D90;

// Empties the jitter buffer.
int flush_airplay_buffer(void) {
    pthread_mutex_lock(&data_5305d50);
    *(uint128 *)&ymmword_5305D70.m256_f32[2] = *(uint64 *)ymmword_5305D70.m256_f32;
    ymmword_5305D70.m256_f32[6] = 0.0;
    *(uint64 *)ymmword_5305D90.m256_f32 = 0;
    *(double *)&ymmword_5305D90.m256_f32[2] = (double)data_5305d64;
    *(uint64 *)&ymmword_5305D90.m256_f32[4] = 0;
    return pthread_mutex_unlock(&data_5305d50);
}

// ============================================================================
//  RTSP Session
// ============================================================================

extern Vec256 ymmword_54A1684;
extern _UNKNOWN loc_28;
extern Vec256 ymmword_54A1610;

// Serves the RTSP requests of an AirPlay sender.
void *rtsp_server_thread() {
    __int64 _AX;
    __int64 _R15W;
    __int64 _BX;
    __int64 _R15;
    int64 malloc_thunk_2, value_7, value_8, value_12, value_27, value_28, value_34, value_36, value_37, value_38, value_40, value_46,
        value_47, value_48;
    int64 value_61, value_62, value_63, value_67, value_70, value_71, value_72;
    int value_1, value_3, value_5, value_6, rtsp_header, value_14, value_15, rtsp_header_2, value_18, value_19,
        current_airplay_control_port_socket, rtsp_header_3, value_21, value_25;
    int value_26, value_33, value_41, value_42, value_44, value_52, rsa_oaep_decrypt_2, value_56, value_60, value_64, fds, fds_4, value_68,
        value_69;
    int value_73, fd;
    uint64 value_2, value_4, value_9, value_10, value_11, value_17, value_22, value_23, value_29, value_30, value_31, value_43, value_49,
        value_50;
    uint64 value_53, value_54, value_57, value_58, n;
    uint32 base64_decode_2, value_16, value_24, value_32, value_35, value_39, value_51, value_55, value_59, value_65, value_66;
    int16 value_13;
    bool value_20, alac_init_2, value_45;
    Vec256 buf, vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, src,
        vector_12;
    Vec256 vector_13, vector_14, vector_15, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23,
        vector_24, vector_25, vector_26;
    Vec256 vector_27, vector_28;
    int128 addr, wide_1, wide_2, wide_3;
    float amount_1;
    char *malloc_thunk_3;
    char *malloc_thunk_4;
    char *text_1;
    char *text_2;
    char *malloc_thunk_5;
    uint16 *pointer_1;
    char *text_3;
    char *text_4;
    char *malloc_thunk_6;
    char *malloc_thunk_7;
    char *malloc_thunk_8;
    char *text_5;
    char *text_6;
    char *text_7;
    uint128 *pointer_2;
    char *text_8;
    char *text_9;
    char *text_10;
    uint8 *pointer_3;
    char *text_11;
    char *text_12;
    char *text_13;
    char *text_14;
    void *pointer_4;
    uint8 *pointer_5;
    char *text_15;
    char *current_loc_28;
    char *text_16;
    char *text_17;
    char *text_18;
    uint16 *pointer_6;
    char *text_19;
    char *text_20;
    char *text_21;
    uint8 *pointer_7;
    char *text_22;
    char *text_23;
    uint8 *pointer_8;
    char s1[512];
    uint32 addr_len[256];
    uint32 buffer_1[64];
    uint128 buffer_2[3];
    char nptr[16];
    void *dest;
    uint32 len[2];
    uint8 buffer_3[12];
    char *s;

    // Never set in the original either: leftovers of the registers.
    value_27 = 0;
    value_28 = 0;
    malloc_thunk_2 = malloc_thunk(0x10000);
    if (!malloc_thunk_2) {
        malloc_thunk_3 = 0;
        goto LABEL_6;
    }
    malloc_thunk_3 = (char *)malloc_thunk_2;
    value_1 = -1;
    if (!is_airplay_receiver_stopping) {
        value_2 = 0x10000;
        value_3 = -1;
        value_4 = 0;
        while (1) {
            fds = airplay_server_socket;
            fds_4 = 1;
            value_68 = value_3;
            value_69 = 1;
            if (poll(&fds, (value_3 >> 31) + 2, 200) <= 0)
                goto LABEL_8;
            if ((fds_4 & 0x10000) == 0)
                break;
            addr_len[0] = 16;
            value_5 = accept(airplay_server_socket, &buf, addr_len);
            *(uint32 *)s1 = 1;
            if (value_5 < 0)
                break;
            value_6 = value_5;
            __inet_ntoa(AS(struct in_addr, LOW32(buf.m256_f32[1])));
            if (value_3 < 0) {
                log_airplay_receiver("rtsp: sender %s connected");
            } else {
                log_airplay_receiver("rtsp: new sender %s takes over");
                close(value_3);
                end_rtsp_session();
                HIGH32(airplay_stream_format) = 0;
            }
            setsockopt(value_6, 6, 1, s1, 4u);
            value_1 = value_6;
            value_4 = 0;
        LABEL_9:
            value_3 = value_1;
            if (is_airplay_receiver_stopping)
                goto LABEL_3;
        }
        value_1 = -1;
        if (value_3 < 0)
            goto LABEL_9;
        if ((value_69 & 0x190000) == 0) {
        LABEL_8:
            value_1 = value_3;
            goto LABEL_9;
        }
        if (value_4 + 4096 <= value_2) {
            malloc_thunk_4 = malloc_thunk_3;
            value_7 = value_2;
        } else if (2 * value_2 > 0x410000 || (value_70 = 2 * value_2, malloc_thunk_4 = (char *)realloc_thunk(malloc_thunk_3, 2 * value_2),
                                              value_7 = value_70, !malloc_thunk_4)) {
            log_airplay_receiver("rtsp: request too big");
            malloc_thunk_4 = malloc_thunk_3;
        LABEL_219:
            close(value_3);
            end_rtsp_session();
            malloc_thunk_3 = malloc_thunk_4;
            HIGH32(airplay_stream_format) = 0;
            value_4 = 0;
            value_1 = -1;
            goto LABEL_9;
        }
        value_70 = value_7;
        value_8 = recv(value_3, &malloc_thunk_4[value_4], value_7 + ~value_4, 0);
        if (value_8 <= 0) {
            log_airplay_receiver("rtsp: sender disconnected");
        LABEL_218:
            value_2 = value_70;
            goto LABEL_219;
        }
        fd = value_3;
        value_9 = value_4 + value_8;
        malloc_thunk_4[value_4 + value_8] = 0;
        text_1 = strstr(malloc_thunk_4, "\r\n\r\n");
        value_4 = value_9;
        dest = malloc_thunk_4;
        if (!text_1) {
        LABEL_24:
            value_3 = fd;
            value_2 = value_70;
            if (value_4 <= 0x8000) {
                malloc_thunk_3 = malloc_thunk_4;
                value_1 = fd;
                goto LABEL_9;
            }
            goto LABEL_219;
        }
        while (1) {
            value_62 = 0;
            *(uint128 *)nptr = airplay_or_streams_block_3480400;
            text_1[2] = 0;
            ((int64 (*)())get_rtsp_header)(malloc_thunk_4, "Content-Length");
            value_10 = strtol(nptr, 0, 10);
            if (value_10 >= 0x400001) {
                log_airplay_receiver("rtsp: bad Content-Length %s");
                value_3 = fd;
                goto LABEL_218;
            }
            *(uint64 *)buffer_3 = value_10;
            value_11 = text_1 - malloc_thunk_4 + 4 + value_10;
            value_72 = text_1 - malloc_thunk_4 + 4;
            n = value_4 - value_11;
            if (value_4 < value_11) {
                value_1 = fd;
                value_2 = value_70;
                malloc_thunk_3 = malloc_thunk_4;
                text_1[2] = 13;
                goto LABEL_9;
            }
            value_71 = 0;
            value_61 = 0;
            wide_3 = 0u;
            wide_2 = airplay_or_streams_block_3480400;
            memset(addr_len, 0, sizeof(addr_len));
            memset(&vector_11, 0, sizeof(vector_11));
            memset(&vector_10, 0, sizeof(vector_10));
            memset(&vector_9, 0, sizeof(vector_9));
            memset(&vector_8, 0, sizeof(vector_8));
            sscanf(malloc_thunk_4, "%23s", &wide_3);
            ((int64 (*)())get_rtsp_header)(malloc_thunk_4, "CSeq");
            pthread_mutex_lock(&airplay_receiver_lock);
            rtsp_header = ((int64 (*)())get_rtsp_header)(malloc_thunk_4, "DACP-ID");
            malloc_thunk_5 = malloc_thunk_4;
            value_12 = value_72;
            if (rtsp_header) {
                if (strcmp(s1, (char *)&dacp_remote_id))
                    HIGH32(dacp_client_ip) = 0;
                snprintf((char *)&dacp_remote_id, 0x28u, "%s", s1);
            }
            if ((uint32)((int64 (*)())get_rtsp_header)(malloc_thunk_5, "Active-Remote"))
                snprintf((char *)&ymmword_54A1684.m256_f32[2], 0x18u, "%s", s1);
            len[0] = 16;
            if (!getpeername(fd, &addr, len))
                LOW32(dacp_client_ip) = DWORD1(addr);
            pthread_mutex_unlock(&airplay_receiver_lock);
            if ((uint32)((int64 (*)())get_rtsp_header)(malloc_thunk_5, "Apple-Challenge")) {
                memset(&vector_12, 0, sizeof(vector_12));
                memset(&src, 0, sizeof(src));
                base64_decode_2 = base64_decode((uint8 *)s1, &src, 32);
                LOW32(vector_25.m256_f32[0]) = 16;
                getsockname(fd, buffer_1, &vector_25);
                if (base64_decode_2 - 1 <= 0x15) {
                    value_13 = airplay_or_streams_data_54a1650;
                    value_14 = airplay_or_streams_data_54a164c;
                    *(uint32 *)((char *)src.m256_f32 + base64_decode_2) = buffer_1[1];
                    *(uint32 *)((char *)&src.m256_f32[1] + base64_decode_2) = value_14;
                    *(uint16 *)((char *)&src.m256_f32[2] + base64_decode_2) = value_13;
                    ((int64 (*)())rsa_sign_pkcs1)(&src, 32, &wide_1, 0.0);
                    base64_encode(&wide_1, 256, &buf);
                    snprintf((char *)addr_len, 0x400u, "Apple-Response: %s\r\n", (char *)&buf);
                }
                malloc_thunk_5 = (char *)dest;
            }
            pointer_1 = (uint16 *)&malloc_thunk_5[value_12];
            text_3 = (char *)strlen((char *)addr_len);
            if ((uint64)wide_3 == 0x534E4F4954504FLL)
                break;
            if ((uint64)wide_3 ^ 0x45434E554F4E4E41LL | BYTE8(wide_3)) {
                if (!((uint32)wide_3 ^ 0x55544553 | WORD2(wide_3) ^ 0x50)) {
                    s = text_3;
                    rtsp_header_2 = ((int64 (*)())get_rtsp_header)(malloc_thunk_5, "Transport");
                    value_15 = 455;
                    if (rtsp_header_2 && HIGH32(airplay_stream_format)) {
                        if (is_airplay_session_running) {
                            is_airplay_session_running = 0;
                            pthread_join(airplay_rtp_thread, 0);
                        }
                        LOW32(src.m256_f32[0]) = 16;
                        getpeername(fd, &airplay_client_address, &src);
                        text_6 = strstr((char *)&buf, "control_port=");
                        value_18 = 0;
                        value_19 = 0;
                        if (text_6)
                            value_19 = atoi(text_6 + 13);
                        LOW32(airplay_client_ports) = value_19;
                        text_7 = strstr((char *)&buf, "timing_port=");
                        if (text_7)
                            value_18 = atoi(text_7 + 12);
                        HIGH32(airplay_client_ports) = value_18;
                        current_airplay_control_port_socket = airplay_control_port_socket;
                        if (airplay_control_port_socket < 0) {
                            airplay_control_port_socket = bind_udp_port(buffer_1);
                            if (airplay_control_port_socket < 0 ||
                                (*(&airplay_control_port_socket + 1) = bind_udp_port(&vector_25),
                                 *(&airplay_control_port_socket + 1) < 0) ||
                                (airplay_resend_socket = bind_udp_port(&amount_1), airplay_resend_socket < 0)) {
                                log_airplay_receiver("setup: no UDP sockets");
                                value_15 = 500;
                                goto LABEL_136;
                            }
                            current_airplay_control_port_socket = airplay_control_port_socket;
                        }
                        value_72 = (int64)pointer_1;
                        value_73 = 16;
                        getsockname(current_airplay_control_port_socket, &wide_1, &value_73);
                        _BX = __builtin_bswap16(*(uint16 *)((char *)&wide_1 + 2));
                        value_73 = 16;
                        getsockname(*(&airplay_control_port_socket + 1), &wide_1, &value_73);
                        _AX = __builtin_bswap16(*(uint16 *)((char *)&wide_1 + 2));
                        value_73 = 16;
                        LOW16(value_67) = _AX;
                        getsockname(airplay_resend_socket, &wide_1, &value_73);
                        _R15W = __builtin_bswap16(*(uint16 *)((char *)&wide_1 + 2));
                        if (airplay_packet_buffers) {
                            pointer_2 = *(&airplay_packet_buffers + 1);
                            value_20 = 1;
                        } else {
                            pointer_4 = calloc((int64)HIGH_INT32(airplay_stream_format) << 8, 2u);
                            airplay_packet_buffers = pointer_4;
                            pointer_2 = calloc(0x80u, 4u);
                            *(&airplay_packet_buffers + 1) = pointer_2;
                            value_20 = pointer_4 != 0;
                        }
                        value_15 = 500;
                        if (value_20 && pointer_2 != 0) {
                            pointer_2[30] = 0u;
                            pointer_2[31] = 0u;
                            pointer_2[28] = 0u;
                            pointer_2[29] = 0u;
                            pointer_2[26] = 0u;
                            pointer_2[27] = 0u;
                            pointer_2[24] = 0u;
                            pointer_2[25] = 0u;
                            pointer_2[22] = 0u;
                            pointer_2[23] = 0u;
                            pointer_2[20] = 0u;
                            pointer_2[21] = 0u;
                            pointer_2[18] = 0u;
                            pointer_2[19] = 0u;
                            pointer_2[16] = 0u;
                            pointer_2[17] = 0u;
                            pointer_2[14] = 0u;
                            pointer_2[15] = 0u;
                            pointer_2[12] = 0u;
                            pointer_2[13] = 0u;
                            pointer_2[10] = 0u;
                            pointer_2[11] = 0u;
                            pointer_2[8] = 0u;
                            pointer_2[9] = 0u;
                            pointer_2[6] = 0u;
                            pointer_2[7] = 0u;
                            pointer_2[4] = 0u;
                            pointer_2[5] = 0u;
                            pointer_2[2] = 0u;
                            pointer_2[3] = 0u;
                            *pointer_2 = 0u;
                            pointer_2[1] = 0u;
                            has_airplay_audio_arrived = 0;
                            is_airplay_flush_pending = 0;
                            airplay_packet_stats = 0xFFFFFFFF;
                            is_airplay_session_running = 1;
                            if (pthread_create(&airplay_rtp_thread, 0, (void *(*)(void *))rtp_receive_thread, 0)) {
                                is_airplay_session_running = 0;
                            } else {
                                snprintf((char *)addr_len + (uint64)s, 1024 - (int)s,
                                         "Transport: "
                                         "RTP/AVP/UDP;unicast;mode=record;server_port=%d;control_port=%d;timing_port=%d\r\nSession: 1\r\n",
                                         _BX, (uint16)value_67, _R15);
                                __inet_ntoa(AS(struct in_addr, airplay_or_streams_data_36868c0));
                                log_airplay_receiver("setup: sender %s control %d timing %d -> audio %d control %d timing %d");
                                value_15 = 200;
                            }
                        }
                        goto LABEL_135;
                    }
                LABEL_136:
                    if (value_15 == 415) {
                        text_4 = "Unsupported Media Type";
                    } else if (value_15 == 455) {
                        text_4 = "Method Not Valid in This State";
                    } else {
                        text_4 = "Internal Server Error";
                    }
                    goto LABEL_45;
                }
                if ((uint32)wide_3 ^ 0x4F434552 | *(uint32 *)((char *)&wide_3 + 3) ^ 0x44524F) {
                    if (!((uint32)wide_3 ^ 0x53554C46 | WORD2(wide_3) ^ 0x48)) {
                        rtsp_header_3 = ((int64 (*)())get_rtsp_header)(malloc_thunk_5, "RTP-Info");
                        value_21 = -1;
                        if (rtsp_header_3) {
                            text_8 = strstr(s1, "seq=");
                            text_9 = "all";
                            if (text_8) {
                                text_10 = text_8;
                                value_21 = (uint16)strtoul(text_8 + 4, 0, 10);
                                text_9 = text_10;
                            }
                        } else {
                            text_9 = "all";
                        }
                        airplay_or_streams_int_36868ec = value_21;
                        is_airplay_flush_pending = 1;
                        log_airplay_receiver("flush: %s");
                        value_15 = 200;
                        if (*(uint64 *)&ymmword_54A1610.m256_f32[6])
                            (*(void (**)(char *, ...))&ymmword_54A1610.m256_f32[6])("flush: %s", text_9);
                        goto LABEL_44;
                    }
                    if ((uint64)wide_3 ^ 0x4E574F4452414554LL | BYTE8(wide_3)) {
                        if (!((uint64)wide_3 ^ 0x415241505F544553LL | *(uint64 *)((char *)&wide_3 + 6) ^ 0x524554454D4152LL)) {
                            memset(&vector_28, 0, sizeof(vector_28));
                            memset(&vector_27, 0, sizeof(vector_27));
                            memset(&vector_26, 0, sizeof(vector_26));
                            memset(&vector_25, 0, sizeof(vector_25));
                            memset(&vector_7, 0, sizeof(vector_7));
                            memset(&vector_6, 0, sizeof(vector_6));
                            memset(&vector_5, 0, sizeof(vector_5));
                            memset(&vector_4, 0, sizeof(vector_4));
                            memset(&vector_3, 0, sizeof(vector_3));
                            memset(&vector_2, 0, sizeof(vector_2));
                            memset(&vector_1, 0, sizeof(vector_1));
                            memset(&buf, 0, sizeof(buf));
                            memset(&vector_24, 0, sizeof(vector_24));
                            memset(&vector_23, 0, sizeof(vector_23));
                            memset(&vector_22, 0, sizeof(vector_22));
                            memset(&vector_21, 0, sizeof(vector_21));
                            memset(&vector_20, 0, sizeof(vector_20));
                            memset(&vector_19, 0, sizeof(vector_19));
                            wide_1 = 0u;
                            memset(buffer_2, 0, sizeof(buffer_2));
                            memset(&vector_18, 0, sizeof(vector_18));
                            memset(&vector_17, 0, sizeof(vector_17));
                            memset(&vector_16, 0, sizeof(vector_16));
                            memset(&vector_15, 0, sizeof(vector_15));
                            memset(&vector_14, 0, sizeof(vector_14));
                            memset(&vector_13, 0, sizeof(vector_13));
                            memset(&vector_12, 0, sizeof(vector_12));
                            memset(&src, 0, sizeof(src));
                            ((int64 (*)())get_rtsp_header)(malloc_thunk_5, "Content-Type");
                            if ((uint32)((int64 (*)())get_rtsp_header)(malloc_thunk_5, "RTP-Info")) {
                                text_14 = strstr((char *)buffer_1, "rtptime=");
                                if (text_14) {
                                    strtoul(text_14 + 8, 0, 10);
                                    log_airplay_receiver("timing: %.24s at rtp %u, newest audio rtp %u: %+d ms");
                                }
                            }
                            if (v_ptestz((Vec128)(airplay_or_streams_block_ab74c0 ^ *(uint128 *)vector_25.m256_f32 |
                                                  airplay_or_streams_block_ab7340 ^ *(uint128 *)((char *)&vector_25.m256_f32[2] + 1)),
                                         (Vec128)(airplay_or_streams_block_ab74c0 ^ *(uint128 *)vector_25.m256_f32 |
                                                  airplay_or_streams_block_ab7340 ^ *(uint128 *)((char *)&vector_25.m256_f32[2] + 1)))) {
                                text_15 = *(char **)buffer_3;
                                value_72 = (int64)pointer_1;
                                parse_dmap_track_info(pointer_1, *(uint32 *)buffer_3, &buf, &wide_1, &src);
                                log_airplay_receiver("meta: %s - %s (%s)");
                                if (!(LOW8(buf.m256_f32[0]) | (uint8)wide_1)) {
                                    value_35 = 400;
                                    if ((uint32)text_15 < 0x190)
                                        value_35 = (uint32)text_15;
                                    if (text_15) {
                                        value_36 = value_72;
                                        current_loc_28 = (uint8 *)&loc_28;
                                        value_34 = 0;
                                        value_37 = 0;
                                        value_66 = value_35;
                                        do {
                                            s = current_loc_28;
                                            value_39 = value_37;
                                            value_67 = value_34;
                                            if (text_15 < current_loc_28)
                                                current_loc_28 = text_15;
                                            value_40 = value_37 + 40;
                                            value_63 = value_40;
                                            if ((uint32)text_15 < (uint32)value_40)
                                                LOW32(value_40) = (uint32)text_15;
                                            if ((uint32)value_40 <= value_39) {
                                                value_38 = 0;
                                            } else {
                                                text_16 = &current_loc_28[value_34];
                                                value_41 = 0;
                                                text_17 = 0;
                                                len[1] = value_39;
                                                do
                                                    value_41 += snprintf((char *)buffer_1 + value_41, 121LL - value_41, "%02x ",
                                                                         (uint8)(text_17++)[value_36]);
                                                while (text_16 != text_17);
                                                value_38 = value_41;
                                                text_15 = *(char **)buffer_3;
                                                value_35 = value_66;
                                            }
                                            *((uint8 *)buffer_1 + value_38) = 0;
                                            log_airplay_receiver("meta: empty %d B @%d: %s");
                                            value_37 = value_63;
                                            value_36 += 40;
                                            current_loc_28 = s + 40;
                                            value_34 = value_67 - 40;
                                        } while (value_35 > (uint32)value_63);
                                    }
                                }
                                pointer_1 = (uint16 *)value_72;
                                if (*(long *)&(airplay_track_callbacks))
                                    ((long (*)())AS(long, airplay_track_callbacks))(&buf, &wide_1, &src, value_34);
                            } else if (*(uint64 *)vector_25.m256_f32 ^ 0x7261702F74786574LL |
                                       *(uint64 *)((char *)&vector_25.m256_f32[1] + 3) ^ 0x73726574656D6172LL) {
                                if (LOW32(vector_25.m256_f32[0]) ^ 0x67616D69 | LOW16(vector_25.m256_f32[1]) ^ 0x2F65) {
                                    if (LOW8(vector_25.m256_f32[0]))
                                        log_airplay_receiver("set_parameter: %s, %d bytes (ignored)");
                                } else {
                                    value_44 = 0;
                                    value_45 = (*(uint64 *)vector_25.m256_f32 ^ 0x706A2F6567616D69LL |
                                                LOW16(vector_25.m256_f32[2]) ^ 0x6765LL) != 0;
                                    log_airplay_receiver("art: %s, %d bytes");
                                    if (airplay_extra_callback) {
                                        LOW8(value_44) = value_45;
                                        pointer_6 = 0;
                                        if (!value_44)
                                            pointer_6 = pointer_1;
                                        value_46 = *(uint32 *)buffer_3;
                                        if (value_44)
                                            value_46 = 0;
                                        if (!*(uint64 *)buffer_3)
                                            pointer_6 = 0;
                                        ((long (*)())airplay_extra_callback)(pointer_6, value_46, *(uint64 *)buffer_3, 0);
                                    }
                                }
                            } else {
                                value_43 = 255;
                                if (*(uint32 *)buffer_3 < 0xFFu)
                                    value_43 = *(uint32 *)buffer_3;
                                memcpy(buffer_1, pointer_1, value_43);
                                *((uint8 *)buffer_1 + value_43) = 0;
                                if (sscanf((char *)buffer_1, "volume: %f", &amount_1) == 1) {
                                    airplay_or_streams_int_367a7b0 = LOW32(amount_1);
                                    log_airplay_receiver("volume: %.2f dB");
                                    if (*(long *)&(*(&airplay_track_callbacks + 1)))
                                        ((void (*)(float))AS(long, *(&airplay_track_callbacks + 1)))(amount_1);
                                } else if (sscanf((char *)buffer_1, "progress: %u/%u/%u", &value_73, &value_64, &value_65) == 3) {
                                    value_47 = (1000 * (uint64)(uint32)(value_64 - value_73) * (uint128)0x17C6F8C751F18uLL) >> 64;
                                    value_48 = (1000 * (uint64)value_65 * (uint128)0x17C6F8C751F18uLL) >> 64;
                                    log_airplay_receiver("progress: %u / %u ms");
                                    if (*(long *)&(*(&airplay_track_callbacks + 2)))
                                        ((void (*)(uint64, uint64))AS(long, *(&airplay_track_callbacks + 2)))((uint32)value_47,
                                                                                                              (uint32)value_48);
                                }
                            }
                            value_15 = 200;
                            goto LABEL_44;
                        }
                        if (!((uint64)wide_3 ^ 0x415241505F544547LL | *(uint64 *)((char *)&wide_3 + 6) ^ 0x524554454D4152LL)) {
                            value_15 = 200;
                            if (*(uint64 *)buffer_3 >= 6u && !(*(uint32 *)pointer_1 ^ 0x756C6F76 | pointer_1[2] ^ 0x656D)) {
                                s = text_3;
                                snprintf((char *)&vector_8, 0x80u, "volume: %.6f\r\n", *(float *)&airplay_or_streams_int_367a7b0);
                                if (LOW8(vector_8.m256_f32[0])) {
                                    value_29 = strlen((char *)&vector_8);
                                    snprintf((char *)addr_len + (uint64)s, 1024LL - (uint64)s,
                                             "Content-Type: text/parameters\r\nContent-Length: %zu\r\n", value_29);
                                }
                            }
                            goto LABEL_44;
                        }
                        if ((uint32)wide_3 ^ 0x53554150 | WORD2(wide_3) ^ 0x45) {
                            log_airplay_receiver("rtsp: %s not implemented");
                            value_15 = 501;
                            text_4 = "Not Implemented";
                            goto LABEL_45;
                        }
                    } else {
                        text_13 = text_3;
                        end_rtsp_session();
                        HIGH32(airplay_stream_format) = 0;
                        snprintf((char *)addr_len + (uint64)text_13, 1024LL - (uint64)text_13, "Connection: close\r\n", value_27, value_28,
                                 0.0);
                    }
                } else {
                    if (!is_airplay_session_running) {
                        value_15 = 455;
                        text_4 = "Method Not Valid in This State";
                        goto LABEL_45;
                    }
                    if (is_airplay_timeout_armed == 0 && AS(int, *(&airplay_track_callbacks + 3)) != 0)
                        ((void (*)(double))AS(long, *(&airplay_track_callbacks + 3)))(0.0);
                    is_airplay_timeout_armed = 1;
                    log_airplay_receiver("record: streaming");
                }
            LABEL_43:
                value_15 = 200;
                goto LABEL_44;
            }
            value_17 = *(uint64 *)buffer_3;
            malloc_thunk_6 = (char *)malloc_thunk(*(uint64 *)buffer_3 + 1LL);
            if (malloc_thunk_6) {
                value_72 = (int64)pointer_1;
                malloc_thunk_7 = malloc_thunk_6;
                memcpy(malloc_thunk_6, pointer_1, value_17);
                malloc_thunk_7[value_17] = 0;
                end_rtsp_session();
                malloc_thunk_8 = malloc_thunk_7;
                is_airplay_alac_stream = 0;
                s = malloc_thunk_7;
                while (1) {
                    value_15 = 400;
                    if (!*malloc_thunk_8)
                        goto LABEL_133;
                    if (!strncmp(malloc_thunk_8, "a=rtpmap:96 ", 0xCu))
                        break;
                    text_5 = strchr(malloc_thunk_8, 10);
                    malloc_thunk_8 = text_5 + 1;
                    if (!text_5)
                        goto LABEL_133;
                }
                pointer_3 = (uint8 *)(malloc_thunk_8 + 12);
                value_22 = 0;
                do {
                    value_23 = value_22;
                    value_24 = pointer_3[value_22];
                    if (value_24 <= 0xD) {
                        value_25 = 9217;
                        if (_bittest(&value_25, value_24))
                            break;
                    }
                    value_22 = value_23 + 1;
                } while (value_23 != 1023);
                memcpy(&buf, pointer_3, value_23);
                *((uint8 *)buf.m256_f32 + value_23) = 0;
                if (strstr((char *)&buf, "AppleLossless")) {
                    text_11 = s;
                    wide_1 = 0u;
                    memset(buffer_2, 0, 28);
                    while (1) {
                        value_26 = 400;
                        if (!*text_11)
                            goto LABEL_132;
                        if (!strncmp(text_11, "a=fmtp:96 ", 0xAu))
                            break;
                        text_12 = strchr(text_11, 10);
                        text_11 = text_12 + 1;
                        if (!text_12)
                            goto LABEL_132;
                    }
                    pointer_5 = (uint8 *)(text_11 + 10);
                    value_30 = 0;
                    do {
                        value_31 = value_30;
                        value_32 = pointer_5[value_30];
                        if (value_32 <= 0xD) {
                            value_33 = 9217;
                            if (_bittest(&value_33, value_32))
                                break;
                        }
                        value_30 = value_31 + 1;
                    } while (value_31 != 1023);
                    memcpy(&buf, pointer_5, value_31);
                    *((uint8 *)buf.m256_f32 + value_31) = 0;
                    if (sscanf((char *)&buf, "%d %d %d %d %d %d %d %d %d %d %d", &wide_1, (char *)&wide_1 + 4, (char *)&wide_1 + 8,
                               (char *)&wide_1 + 12, buffer_2, (char *)buffer_2 + 4, (char *)buffer_2 + 8, (char *)buffer_2 + 12,
                               &buffer_2[1], (char *)&buffer_2[1] + 4, (char *)&buffer_2[1] + 8) == 11) {
                        alac_init_2 = (uint32)alac_init(airplay_or_streams_data_367a888, wide_1, SDWORD2(wide_1), HIGH_INT32(wide_1),
                                                        buffer_2[0], SDWORD1(buffer_2[0])) == 0;
                        if (alac_init_2 && (int)wide_1 < 4097) {
                            text_18 = s;
                            LOW32(airplay_stream_format) = 0;
                            HIGH32(airplay_stream_format) = wide_1;
                            airplay_sample_rate = DWORD2(buffer_2[1]);
                            goto LABEL_178;
                        }
                        log_airplay_receiver("announce: unsupported ALAC fmtp %s");
                        value_26 = 415;
                    }
                LABEL_132:
                    value_15 = value_26;
                    goto LABEL_133;
                }
                if (LOW16(buf.m256_f32[0]) ^ 0x314C | BYTE2(buf.m256_f32[0]) ^ 0x36) {
                    log_airplay_receiver("announce: unsupported codec %s");
                    value_15 = 415;
                    goto LABEL_133;
                }
                airplay_stream_format = 0x80000000001LL;
                value_42 = atoi((char *)&buf.m256_f32[1]);
                text_18 = s;
                airplay_sample_rate = value_42;
                while (1) {
                LABEL_178:
                    if (!*text_18)
                        goto LABEL_181;
                    if (!strncmp(text_18, "a=rsaaeskey:", 0xCu))
                        break;
                    text_19 = strchr(text_18, 10);
                    text_18 = text_19 + 1;
                    if (!text_19)
                        goto LABEL_181;
                }
                pointer_7 = (uint8 *)(text_18 + 12);
                value_49 = 0;
                do {
                    value_50 = value_49;
                    value_51 = pointer_7[value_49];
                    if (value_51 <= 0xD) {
                        value_52 = 9217;
                        if (_bittest(&value_52, value_51))
                            break;
                    }
                    value_49 = value_50 + 1;
                } while (value_50 != 1023);
                memcpy(&buf, pointer_7, value_50);
                *((uint8 *)buf.m256_f32 + value_50) = 0;
                if ((uint32)base64_decode((uint8 *)&buf, &wide_1, 300) != 256 ||
                    (rsa_oaep_decrypt_2 = rsa_oaep_decrypt(&wide_1, (int)buffer_1, 32), text_22 = s, rsa_oaep_decrypt_2 != 16)) {
                    log_airplay_receiver("announce: AES key does not decrypt");
                    goto LABEL_133;
                }
                while (1) {
                    if (!*text_22)
                        goto LABEL_133;
                    if (!strncmp(text_22, "a=aesiv:", 8u))
                        break;
                    text_23 = strchr(text_22, 10);
                    text_22 = text_23 + 1;
                    if (!text_23)
                        goto LABEL_133;
                }
                pointer_8 = (uint8 *)(text_22 + 8);
                value_57 = 0;
                do {
                    value_58 = value_57;
                    value_59 = pointer_8[value_57];
                    if (value_59 <= 0xD) {
                        value_60 = 9217;
                        if (_bittest(&value_60, value_59))
                            break;
                    }
                    value_57 = value_58 + 1;
                } while (value_58 != 63);
                memcpy(&src, pointer_8, value_58);
                *((uint8 *)src.m256_f32 + value_58) = 0;
                if ((uint32)base64_decode((uint8 *)&src, &airplay_or_streams_data_367a878, 16) == 16) {
                    ((char (*)())aes_set_decrypt_key)(&airplay_or_streams_data_367a7c8, buffer_1, 0.0);
                    is_airplay_alac_stream = 1;
                LABEL_181:
                    text_20 = s;
                    while (1) {
                        if (*text_20 == 105) {
                            if (text_20[1] == 61) {
                                text_20 += 2;
                                value_53 = 0;
                                do {
                                    value_54 = value_53;
                                    value_55 = (uint8)text_20[value_53];
                                    if (value_55 <= 0xD) {
                                        value_56 = 9217;
                                        if (_bittest(&value_56, value_55))
                                            break;
                                    }
                                    value_53 = value_54 + 1;
                                } while (value_54 != 1023);
                                memcpy(&buf, text_20, value_54);
                                *((uint8 *)buf.m256_f32 + value_54) = 0;
                            LABEL_203:
                                if (*(uint64 *)&ymmword_54A1610.m256_f32[4])
                                    (*(void (**)(Vec256 *, char *, double))&ymmword_54A1610.m256_f32[4])(&buf, text_20, 0.0);
                                if ((uint32)(airplay_sample_rate - 192001) <= 0xFFFD313E)
                                    airplay_sample_rate = 44100;
                                log_airplay_receiver("announce: %s, %d frames/packet, %d Hz, %s, from \"%s\"");
                                value_15 = 200;
                                break;
                            }
                        } else if (!*text_20) {
                        LABEL_186:
                            LOW8(buf.m256_f32[0]) = 0;
                            goto LABEL_203;
                        }
                        text_21 = strchr(text_20, 10);
                        text_20 = text_21 + 1;
                        if (!text_21)
                            goto LABEL_186;
                    }
                }
            LABEL_133:
                free_thunk(s);
            LABEL_135:
                pointer_1 = (uint16 *)value_72;
                if (value_15 > 414)
                    goto LABEL_136;
                if (value_15 != 200) {
                    text_4 = "Bad Request";
                    goto LABEL_45;
                }
            LABEL_44:
                text_4 = "OK";
            LABEL_45:
                value_16 = snprintf(
                    (char *)&buf, 0x800u,
                    "RTSP/1.0 %d %s\r\nCSeq: %s\r\nServer: AirTunes/105.1\r\nAudio-Jack-Status: connected; type=analog\r\n%s\r\n%s",
                    value_15, text_4, (char *)&wide_2, (char *)addr_len, (char *)&vector_8);
                if (value_16 - 1 <= 0x7FE)
                    send(fd, &buf, value_16, 0);
                value_17 = *(uint64 *)buffer_3;
                if ((uint64)wide_3 ^ 0x415241505F544553LL | *(uint64 *)((char *)&wide_3 + 6) ^ 0x524554454D4152LL &&
                    (uint64)wide_3 ^ 0x415241505F544547LL | *(uint64 *)((char *)&wide_3 + 6) ^ 0x524554454D4152LL) {
                    log_airplay_receiver("rtsp: %s -> %d");
                }
            }
            value_4 = n;
            text_2 = (char *)pointer_1 + value_17;
            malloc_thunk_4 = (char *)dest;
            memmove(dest, text_2, n);
            malloc_thunk_4[value_4] = 0;
            text_1 = strstr(malloc_thunk_4, "\r\n\r\n");
            if (!text_1)
                goto LABEL_24;
        }
        snprintf((char *)addr_len + (uint64)text_3, 1024LL - (uint64)text_3,
                 "Public: ANNOUNCE, SETUP, RECORD, PAUSE, FLUSH, TEARDOWN, OPTIONS, GET_PARAMETER, SET_PARAMETER\r\n", 0x534E4F4954504FLL,
                 text_3, 0.0);
        goto LABEL_43;
    }
LABEL_3:
    if (value_1 >= 0)
        close(value_1);
LABEL_6:
    end_rtsp_session();
    free_thunk(malloc_thunk_3);
    return 0;
}

// Returns the stream's sample rate, 44100 by default.
int64 get_airplay_sample_rate(void) {
    int64 result;

    result = 44100;
    if (airplay_sample_rate)
        return (uint32)airplay_sample_rate;
    return result;
}

// Sends a remote control command back to the sender.
int64 send_dacp_command(const char *text_1) {
    __int64 _AX;
    char value_1;
    int value_2, value_3, value_4, value_5, value_7, value_8, value_9, value_11, value_12;
    uint64 value_6, value_10;
    int128 optval;
    Vec256 current_dacp_remote_id, current_dacp_active_remote;
    int64 current_dacp_client_ip;
    char *text_2;
    char *text_3;
    char *text_4;
    char buf[256];
    char buffer_1[9];
    char nptr[247];
    char s[96];
    uint64 addr[7];

    value_1 = *text_1;
    if (*text_1) {
        text_2 = text_1 + 1;
        while ((uint8)(value_1 - 97) < 0x1Au || value_1 == 95) {
            value_1 = *text_2++;
            if (!value_1)
                goto LABEL_5;
        }
        return (uint32)-1;
    }
LABEL_5:
    pthread_mutex_lock(&airplay_receiver_lock);
    current_dacp_client_ip = dacp_client_ip;
    current_dacp_active_remote = dacp_active_remote;
    current_dacp_remote_id = dacp_remote_id;
    pthread_mutex_unlock(&airplay_receiver_lock);
    if (!LOW8(current_dacp_remote_id.m256_f32[0]) || !(uint32)current_dacp_client_ip) {
        log_airplay_receiver("dacp: no sender with a DACP-ID");
        return (uint32)-1;
    }
    snprintf(s, 0x60u, "iTunes_Ctrl_%s._dacp._tcp.local", (char *)&current_dacp_remote_id);
    value_2 = HIGH32(current_dacp_client_ip);
    if (!HIGH32(current_dacp_client_ip)) {
        HIGH32(current_dacp_client_ip) = ((int64 (*)())resolve_dacp_service)(s);
        if (HIGH_INT32(current_dacp_client_ip) <= 0)
            goto LABEL_32;
    }
    value_3 = socket(2, 1, 0);
    if (value_3 < 0)
        return (uint32)-3;
    value_4 = value_3;
    _AX = WORD2(current_dacp_client_ip);
    LOW16(addr[0]) = 512;
    *(uint16 *)((char *)&addr + 2) = __builtin_bswap16(_AX);
    optval = block_ab7330;
    HIGH32(addr[0]) = current_dacp_client_ip;
    addr[1] = 0;
    setsockopt(value_4, 0xFFFF, 4102, &optval, 0x10u);
    value_5 = -3;
    if (!connect(value_4, addr, 0x10u)) {
        text_3 = __inet_ntoa(AS(struct in_addr, AS(unsigned int, HIGH32(addr[0]))));
        value_6 = snprintf(buf, 0x100u, "GET /ctrl-int/1/%s HTTP/1.1\r\nHost: %s:%d\r\nActive-Remote: %s\r\n\r\n", text_1, text_3,
                           HIGH32(current_dacp_client_ip), (char *)&current_dacp_active_remote.m256_f32[2]);
        value_5 = -3;
        if (send(value_4, buf, value_6, 0) == value_6) {
            value_7 = recv(value_4, buffer_1, 0xFFu, 0);
            if (value_7 >= 13) {
                buffer_1[value_7 & 0x7FFFFFFF] = 0;
                value_5 = atoi(nptr);
            }
        }
    }
    close(value_4);
    if (!value_2 || value_5 > 0)
        goto LABEL_23;
    HIGH32(current_dacp_client_ip) = 0;
    HIGH32(current_dacp_client_ip) = ((int64 (*)())resolve_dacp_service)(s);
    if (HIGH_INT32(current_dacp_client_ip) <= 0) {
    LABEL_32:
        log_airplay_receiver("dacp: %s not found");
        return (uint32)-2;
    }
    value_8 = socket(2, 1, 0);
    if (value_8 < 0)
        return (uint32)-3;
    value_9 = value_8;
    _AX = WORD2(current_dacp_client_ip);
    LOW16(addr[0]) = 512;
    *(uint16 *)((char *)&addr + 2) = __builtin_bswap16(_AX);
    optval = block_ab7330;
    HIGH32(addr[0]) = current_dacp_client_ip;
    addr[1] = 0;
    setsockopt(value_9, 0xFFFF, 4102, &optval, 0x10u);
    if (!connect(value_9, addr, 0x10u)) {
        text_4 = __inet_ntoa(AS(struct in_addr, AS(unsigned int, HIGH32(addr[0]))));
        value_10 = snprintf(buf, 0x100u, "GET /ctrl-int/1/%s HTTP/1.1\r\nHost: %s:%d\r\nActive-Remote: %s\r\n\r\n", text_1, text_4,
                            HIGH32(current_dacp_client_ip), (char *)&current_dacp_active_remote.m256_f32[2]);
        if (send(value_9, buf, value_10, 0) == value_10) {
            value_11 = recv(value_9, buffer_1, 0xFFu, 0);
            if (value_11 >= 13) {
                buffer_1[value_11 & 0x7FFFFFFF] = 0;
                value_5 = atoi(nptr);
            }
        }
    }
    close(value_9);
LABEL_23:
    pthread_mutex_lock(&airplay_receiver_lock);
    if (!strcmp((char *)&dacp_remote_id, (char *)&current_dacp_remote_id)) {
        value_12 = 0;
        if (value_5 > 0)
            value_12 = HIGH32(current_dacp_client_ip);
        HIGH32(dacp_client_ip) = value_12;
    }
    pthread_mutex_unlock(&airplay_receiver_lock);
    log_airplay_receiver("dacp: %s -> %d");
    return (uint32)value_5;
}

extern Vec256 ymmword_54A1610;

// Stops the audio thread, closes the sockets and frees the session. Careful: this C does not know where the
// original gets al from; the ELF uses the exact code.
int64 end_rtsp_session() {
    char value_1;
    int64 result;

    if (is_airplay_session_running) {
        is_airplay_session_running = 0;
        pthread_join(airplay_rtp_thread, 0);
        log_airplay_receiver("session: ended (%u packets, %u resent, %u lost)", value_1);
    }
    if (airplay_control_port_socket >= 0)
        close(airplay_control_port_socket);
    if (*(&airplay_control_port_socket + 1) >= 0)
        close(*(&airplay_control_port_socket + 1));
    if (airplay_resend_socket >= 0)
        close(airplay_resend_socket);
    airplay_resend_socket = -1;
    *(uint64 *)&airplay_control_port_socket = -1;
    free_thunk(airplay_packet_buffers);
    free_thunk(*(&airplay_packet_buffers + 1));
    result = *(uint64 *)ymmword_54A1610.m256_f32;
    *(uint128 *)&airplay_packet_buffers = 0u;
    if (is_airplay_timeout_armed != 0 && *(uint64 *)ymmword_54A1610.m256_f32 != 0)
        result = (*(int64(**)(void))ymmword_54A1610.m256_f32)();
    is_airplay_timeout_armed = 0;
    airplay_client_ports = 0;
    return result;
}

// Copies the value of a named request header.
int64 get_rtsp_header(char *haystack, char *s2, void *malloc_thunk_2, int arg_1) {
    uint64 value_1, value_2;
    int64 result;
    char *text_1;
    char *text_2;

    value_1 = strlen(s2);
    text_1 = strstr(haystack, "\r\n");
    result = 0;
    if (text_1) {
        while (strncasecmp(text_1 + 2, s2, value_1) || text_1[value_1 + 2] != 58) {
            text_1 = strstr(text_1 + 2, "\r\n");
            if (!text_1)
                return 0;
        }
        text_2 = &text_1[value_1 + 3];
        while (*text_2++ == 32)
            ;
        value_2 = 0;
        while (text_2[value_2 - 1] && text_2[value_2 - 1] != 13) {
            if (arg_1 == ++value_2) {
                value_2 = (uint32)(arg_1 - 1);
                break;
            }
        }
        memcpy(malloc_thunk_2, text_2 - 1, value_2);
        *((uint8 *)malloc_thunk_2 + value_2) = 0;
        return 1;
    }
    return result;
}

// Reads title, artist and album from DMAP tagged data.
void parse_dmap_track_info(int64 arg_1, uint32 arg_2, void *pointer_1, void *pointer_2, void *pointer_3) {
    uint32 i, value_1, value_4, value_5, value_7;
    int64 value_2, value_3, value_6;
    void *pointer_4;
    void *pointer_5;
    char *text_1;

    if (arg_2 >= 8) {
        pointer_4 = pointer_3;
        for (i = arg_2; i > 7; i = i - value_4 - 8) {
            value_4 = swap_bytes32(AT(uint32, arg_1, 4));
            if (value_4 > i - 8)
                break;
            pointer_5 = pointer_1;
            if (*(uint32 *)arg_1 != 1835952493) {
                pointer_5 = pointer_2;
                if (*(uint32 *)arg_1 != 1918989153) {
                    pointer_5 = 0;
                    if (*(uint32 *)arg_1 == 1818325857)
                        pointer_5 = pointer_4;
                }
            }
            value_3 = value_4;
            if (*(uint32 *)arg_1 == 1953066093) {
                parse_dmap_track_info(arg_1 + 8, value_4, pointer_1, pointer_2, pointer_4);
                value_3 = value_4;
            } else if (pointer_5) {
                value_1 = 255;
                if (value_4 < 0xFF)
                    value_1 = value_4;
                if (value_4 != 0 && ((AT(uint8, arg_1, 4) << 24) | (AT(uint8, arg_1, 5) << 16) | (AT(uint8, arg_1, 6) << 8)) != 0) {
                    value_5 = value_1 - 1;
                    value_6 = 255;
                    if (value_4 < 0xFFuLL)
                        value_6 = value_4;
                    value_7 = value_5;
                    text_1 = (char *)(arg_1 + value_6 + 8);
                    while (1) {
                        value_1 = value_7;
                        if (*text_1 > -65)
                            break;
                        --value_7;
                        if (value_1) {
                            --text_1;
                            if (value_1 < value_4)
                                continue;
                        }
                        goto LABEL_4;
                    }
                    value_1 = value_7 + 1;
                }
            LABEL_4:
                value_2 = value_1;
                memcpy(pointer_5, (void *)(arg_1 + 8), value_1);
                *((uint8 *)pointer_5 + value_2) = 0;
                value_3 = value_4;
                pointer_4 = pointer_3;
            }
            arg_1 += value_3 + 8;
        }
    }
}

// ============================================================================
//  Audio Packets
// ============================================================================

// Opens a UDP socket on a free port and returns the port.
int64 bind_udp_port(uint32 *pointer_1) {
    __int64 _AX;
    int value_1, len;
    uint32 value_2;
    uint8 addr[24];
    int optval[5];

    value_1 = socket(2, 2, 0);
    if (value_1 >= 0) {
        value_2 = value_1;
        len = 16;
        optval[0] = 0x80000;
        *(uint128 *)addr = airplay_or_streams_block_ab7b30;
        setsockopt(value_1, 0xFFFF, 4098, optval, 4u);
        if (!bind(value_2, addr, 0x10u) && !getsockname(value_2, addr, &len)) {
            _AX = __builtin_bswap16(*(uint16 *)((char *)&addr + 2));
            *pointer_1 = _AX;
            return value_2;
        }
        close(value_2);
    }
    return (uint32)-1;
}

extern Vec256 ymmword_AE9C80;

// Receives audio, control and timing packets of the AirPlay session.
void *rtp_receive_thread() {
    __int64 _AX;
    uint64 value_1;
    int128 *p_tp;
    int128 wide_1; // rcx OVERLAPPED
    uint64 value_2;
    void *pointer_1;
    int64 value_3;
    int16 value_4;
    int value_5;
    uint128 *pointer_2;
    bool value_6;
    int64 value_7;
    void *pointer_3;
    int64 value_8;
    int64 value_9;
    int value_10;
    int64 value_11;
    int64 value_12;
    int128 addr;
    int value_13;
    int64 value_14;
    uint64 value_15;
    uint64 value_16;
    int128 tp;
    int current_airplay_resend_socket;
    int value_17;
    uint32 addr_len;
    Vec256 buf;

    clock_gettime(4, &buf);
    if (is_airplay_session_running) {
        p_tp = &tp;
        value_16 = 0;
        value_1 = ((uint64)((*(uint64 *)&buf.m256_f32[2] * (uint128)0LL) >> 64) >> 18) + 1000LL * *(uint64 *)buf.m256_f32;
        while (1) {
            *((uint64 *)&wide_1 + 1) = p_tp;
            clock_gettime(4, &buf);
            value_2 = 1000LL * *(uint64 *)buf.m256_f32 + *(uint64 *)&buf.m256_f32[2] / 0xF4240uLL;
            if (value_2 >= value_16 && HIGH32(airplay_client_ports)) {
                value_15 = value_1;
                pointer_1 = (void *)*((uint64 *)&wide_1 + 1);
                buf = airplay_or_streams_block_aea540;
                clock_gettime(0, *((void **)&wide_1 + 1));
                value_3 = (*((uint64 *)&tp + 1) << 23) & 0x7FFFFFFFFFFFFFLL;
                wide_1 = 0u;
                value_4 = tp + 32384;
                *(uint64 *)&wide_1 = (uint64)((*(int128 *)((char *)&wide_1 - 8) * (uint128)0LL) >> 64) >> 11;
                LOW8(buf.m256_f32[6]) = (uint32)(tp - 2085978496) >> 24;
                LOW8(buf.m256_f32[7]) = BYTE3(wide_1);
                BYTE1(buf.m256_f32[6]) = (uint32)(tp - 2085978496) >> 16;
                tp = airplay_client_address;
                BYTE1(buf.m256_f32[7]) = BYTE2(wide_1);
                BYTE2(buf.m256_f32[6]) = HIGH8(value_4);
                BYTE2(buf.m256_f32[7]) = BYTE1(wide_1);
                HIGH8(buf.m256_f32[6]) = value_4;
                _AX = WORD2(airplay_client_ports);
                HIGH8(buf.m256_f32[7]) = wide_1;
                *(uint16 *)((char *)&tp + 2) = __builtin_bswap16(_AX);
                if (HIGH_INT32(airplay_client_ports) > 0)
                    sendto(airplay_resend_socket, &buf, 0x20u, 0, pointer_1, 0x10u);
                value_1 = value_15;
                value_16 = value_2 + 3000;
            }
            if (value_2 - value_1 >= 0x7530 && is_airplay_timeout_armed) {
                log_airplay_receiver("rtp: %u packets, %u resent, %u lost", DWORD1(airplay_packet_stats), HIGH32(airplay_packet_stats),
                                     DWORD2(airplay_packet_stats));
                value_1 = value_2;
            }
            *(uint64 *)&tp = (uint32)airplay_control_port_socket | 0x100000000LL;
            *((uint64 *)&tp + 1) = (uint32) * (&airplay_control_port_socket + 1) | 0x100000000LL;
            current_airplay_resend_socket = airplay_resend_socket;
            value_17 = 1;
            value_5 = poll(*((void **)&wide_1 + 1), 3u, 100);
            if (is_airplay_flush_pending) {
                is_airplay_flush_pending = 0;
                pointer_2 = *(&airplay_packet_buffers + 1);
                *((uint128 *)*(&airplay_packet_buffers + 1) + 30) = 0u;
                pointer_2[31] = 0u;
                pointer_2[28] = 0u;
                pointer_2[29] = 0u;
                pointer_2[26] = 0u;
                pointer_2[27] = 0u;
                pointer_2[24] = 0u;
                pointer_2[25] = 0u;
                pointer_2[22] = 0u;
                pointer_2[23] = 0u;
                pointer_2[20] = 0u;
                pointer_2[21] = 0u;
                pointer_2[18] = 0u;
                pointer_2[19] = 0u;
                pointer_2[16] = 0u;
                pointer_2[17] = 0u;
                pointer_2[14] = 0u;
                pointer_2[15] = 0u;
                pointer_2[12] = 0u;
                pointer_2[13] = 0u;
                pointer_2[10] = 0u;
                pointer_2[11] = 0u;
                pointer_2[8] = 0u;
                pointer_2[9] = 0u;
                pointer_2[6] = 0u;
                pointer_2[7] = 0u;
                pointer_2[4] = 0u;
                pointer_2[5] = 0u;
                pointer_2[2] = 0u;
                pointer_2[3] = 0u;
                *pointer_2 = 0u;
                pointer_2[1] = 0u;
                has_airplay_audio_arrived = 0;
                LOW32(airplay_packet_stats) = airplay_or_streams_int_36868ec;
            }
            value_6 = value_5 <= 0;
            p_tp = (int128 *)*((uint64 *)&wide_1 + 1);
            if (!value_6)
                break;
        LABEL_3:
            if (!is_airplay_session_running)
                return 0;
        }
        value_7 = 0;
        while (1) {
            if ((*((uint8 *)&tp + value_7 + 6) & 1) == 0)
                goto LABEL_19;
            value_10 = *(uint32 *)((char *)&tp + value_7);
            addr_len = 16;
            value_11 = recvfrom(value_10, &airplay_or_streams_data_54a16b0, 0x4010u, 0, &addr, &addr_len);
            if (value_11 >= 4 && DWORD1(addr) == airplay_or_streams_data_36868c0) {
                if (value_7) {
                    if (value_7 != 8 || (airplay_or_streams_byte_54a16b1 & 0x7F) != 86) {
                        if ((uint64)value_11 >= 0x20 && value_7 == 16 && (airplay_or_streams_byte_54a16b1 & 0x7F) == 0x52) {
                            *(uint64 *)buf.m256_f32 = 117494656;
                            *(uint128 *)&buf.m256_f32[4] = *(uint128 *)&ymmword_AE9C80.m256_f32[4];
                            *(uint64 *)&buf.m256_f32[2] = airplay_or_streams_long_54a16c8;
                            clock_gettime(0, &value_13);
                            value_12 = (value_14 << 23) & 0x7FFFFFFFFFFFFFLL;
                            wide_1 = 0u;
                            *(uint64 *)&wide_1 = (uint64)((*(int128 *)((char *)&wide_1 - 8) * (uint128)0LL) >> 64) >> 11;
                            LOW8(buf.m256_f32[4]) = (uint32)(value_13 - 2085978496) >> 24;
                            LOW8(buf.m256_f32[5]) = BYTE3(wide_1);
                            BYTE1(buf.m256_f32[4]) = (uint32)(value_13 - 2085978496) >> 16;
                            BYTE1(buf.m256_f32[5]) = BYTE2(wide_1);
                            BYTE2(buf.m256_f32[4]) = (uint16)(value_13 + 32384) >> 8;
                            BYTE2(buf.m256_f32[5]) = BYTE1(wide_1);
                            HIGH8(buf.m256_f32[4]) = value_13 + 0x80;
                            HIGH8(buf.m256_f32[5]) = wide_1;
                            *(uint64 *)&buf.m256_f32[6] = *(uint64 *)&buf.m256_f32[4];
                            sendto(airplay_resend_socket, &buf, 0x20u, 0, &addr, addr_len);
                        }
                        goto LABEL_18;
                    }
                    pointer_3 = &airplay_or_streams_data_54a16b4;
                    value_9 = 1;
                    value_8 = (uint32)(value_11 - 4);
                } else {
                    pointer_3 = &airplay_or_streams_data_54a16b0;
                    value_8 = (uint32)value_11;
                    value_9 = 0;
                }
                ((void (*)())handle_rtp_audio_packet)(pointer_3, value_8, value_9);
            }
        LABEL_18:
            p_tp = (int128 *)*((uint64 *)&wide_1 + 1);
        LABEL_19:
            value_7 += 8;
            if (value_7 == 24)
                goto LABEL_3;
        }
    }
    return 0;
}

extern Vec256 ymmword_54A15D0;
extern Vec256 ymmword_AED460;

// Orders, decrypts and decodes an audio packet and requests missing ones.
// clang-format off
void  handle_rtp_audio_packet(int64 _RDI, uint32 arg_1, int arg_2, vec_f4 vector_1_in)
{
  __int64 _RBP;
  __int64 _CX;
  __int64 _R10D;
  __int64 _R13;
  __int64 _EAX;
  __int64 _RDX;
  __int64 _RBX;
  Vec128 vector_1 = {.f4 = vector_1_in};
  int16 current_airplay_next_sequence, value_21, value_25;
  int value_1, alac_decode_frame_2, value_7, value_9, i, value_13, value_19;
  int64 value_2, value_6, value_8, value_10, value_12, value_14, value_15, value_16, value_17, value_18, value_26;
  uint64 value_3, value_4;
  uint32 value_5, value_20;
  Vec128 vector_2, vector_3, vector_4, vector_5, vector_7, vector_8, vector_9;
  Vec256 vector_6, vector_10, vector_11, vector_12, vector_13, vector_14, vector_15, vector_16;
  int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, current_airplay_client_address;
  char value_22, current_airplay_sequence_cursor, value_23, value_24;
  uint128 *pointer_1;
  char *current_airplay_packet_buffers;
  void ( *value_11)(char *);
  char *text_1;
  char *text_2;

  if ( (int)arg_1 >= 13 && (AT(uint8, _RDI, 1) & 0x7F) == 0x60 )
  {
    if ( !arg_2 )
      airplay_start_timestamp = swap_bytes32(AT(uint32, _RDI, 4));
    _RBP = &value_26;
    __asm { movbe   r13w, [rdi+2] }
    if ( (int)airplay_packet_stats >= 0 )
    {
      if ( (int16)(_R13 - airplay_packet_stats) < 0 )
        return;
      LOW32(airplay_packet_stats) = -1;
    }
    if ( has_airplay_audio_arrived )
    {
      current_airplay_next_sequence = airplay_next_sequence;
    }
    else
    {
      current_airplay_next_sequence = _R13;
      has_airplay_audio_arrived = 1;
      airplay_last_sequence = _R13;
      airplay_next_sequence = _R13;
    }
    if ( (int16)(_R13 - current_airplay_next_sequence) >= 0 )
    {
      if ( (uint16)(_R13 - current_airplay_next_sequence) <= 0x7Fu )
      {
        pointer_1 = *(&airplay_packet_buffers + 1);
      }
      else
      {
        value_1 = arg_2;
        log_airplay_receiver("rtp: jump %u -> %u, resync");
        pointer_1 = *(&airplay_packet_buffers + 1);
        vector_1 = AS(Vec128, 0u);
        arg_2 = value_1;
        *((uint128 *)*(&airplay_packet_buffers + 1) + 30) = 0u;
        pointer_1[31] = 0u;
        pointer_1[28] = 0u;
        pointer_1[29] = 0u;
        pointer_1[26] = 0u;
        pointer_1[27] = 0u;
        pointer_1[24] = 0u;
        pointer_1[25] = 0u;
        pointer_1[22] = 0u;
        pointer_1[23] = 0u;
        pointer_1[20] = 0u;
        pointer_1[21] = 0u;
        pointer_1[18] = 0u;
        pointer_1[19] = 0u;
        pointer_1[16] = 0u;
        pointer_1[17] = 0u;
        pointer_1[14] = 0u;
        pointer_1[15] = 0u;
        pointer_1[12] = 0u;
        pointer_1[13] = 0u;
        pointer_1[10] = 0u;
        pointer_1[11] = 0u;
        pointer_1[8] = 0u;
        pointer_1[9] = 0u;
        pointer_1[6] = 0u;
        pointer_1[7] = 0u;
        pointer_1[4] = 0u;
        pointer_1[5] = 0u;
        pointer_1[2] = 0u;
        pointer_1[3] = 0u;
        *pointer_1 = 0u;
        pointer_1[1] = 0u;
        has_airplay_audio_arrived = 1;
        airplay_last_sequence = _R13;
        airplay_next_sequence = _R13;
      }
      value_2 = _R13 & 0x7F;
      if ( !*((uint32 *)pointer_1 + value_2) && arg_1 <= 0x400C )
      {
        value_19 = arg_2;
        value_3 = arg_1 - 12;
        value_20 = arg_1 - 12;
        memcpy(airplay_decrypted_packet, (void *)(_RDI + 12), value_3);
        if ( is_airplay_alac_stream )
          vector_1.m128_u64[0] = AS(Vec128, aes_cbc_decrypt(airplay_or_streams_data_367a7c8, &airplay_or_streams_data_367a878, AS(vec_f4, vector_1), airplay_decrypted_packet, value_3)).m128_u64[0];
        current_airplay_packet_buffers = (char *)airplay_packet_buffers;
        value_4 = HIGH_INT32(airplay_stream_format) * (uint64)(uint32)(4 * value_2);
        _RBX = (char *)airplay_packet_buffers + value_4;
        if ( (uint32)airplay_stream_format )
        {
          value_5 = value_20 >> 2;
          if ( (int)(value_20 >> 2) >= HIGH_INT32(airplay_stream_format) )
            value_5 = HIGH32(airplay_stream_format);
          if ( (int)value_5 > 0 )
          {
            value_6 = 2 * value_5;
            if ( value_5 < 4 || _RBX < &airplay_decrypted_packet[2 * value_6] && &((char *)_RBX)[2 * value_6] > airplay_decrypted_packet )
            {
              _RDX = 0;
              do
              {
LABEL_27:
                _CX = *(uint16 *)&airplay_decrypted_packet[2 * _RDX];
                __asm { movbe   [rbx+rdx*2], cx }
                ++_RDX;
              }
              while ( value_6 != _RDX );
LABEL_28:
              alac_decode_frame_2 = value_5;
LABEL_32:
              value_7 = value_19;
              ++DWORD1(airplay_packet_stats);
              HIGH32(airplay_packet_stats) += value_19;
              if ( !alac_decode_frame_2 )
              {
                memset(_RBX, 0, 4LL * HIGH_INT32(airplay_stream_format));
                value_7 = value_19;
                alac_decode_frame_2 = HIGH32(airplay_stream_format);
              }
              value_8 = (int64)*(&airplay_packet_buffers + 1);
              *((uint32 *)*(&airplay_packet_buffers + 1) + value_2) = alac_decode_frame_2;
              if ( (int16)(_R13 - airplay_last_sequence) > 0 )
              {
                _R10D = airplay_client_ports;
                if ( _R13 - airplay_last_sequence != 1 && value_7 == 0 && (uint32)airplay_client_ports != 0 )
                {
                  value_21 = -10880;
                  value_22 = HIGH8(airplay_sequence_cursor);
                  current_airplay_sequence_cursor = airplay_sequence_cursor;
                  value_23 = (uint16)(airplay_last_sequence + 1) >> 8;
                  value_24 = airplay_last_sequence + 1;
                  LOW8(value_25) = (uint16)(_R13 - airplay_last_sequence - 1) >> 8;
                  HIGH8(value_25) = _R13 - airplay_last_sequence - 1;
                  ++airplay_sequence_cursor;
                  vector_1.m128_u64[0] = airplay_client_address;
                  value_9 = *(&airplay_control_port_socket + 1);
                  current_airplay_client_address = airplay_client_address;
                  __asm { movbe   [rbp-4Eh], r10w }
                  if ( _R10D > 0 )
                  {
                    sendto(value_9, &value_21, 8u, 0, &current_airplay_client_address, 0x10u);
                    value_8 = (int64)*(&airplay_packet_buffers + 1);
                  }
                }
                airplay_last_sequence = _R13;
              }
              for ( i = (uint16)airplay_next_sequence; ; airplay_next_sequence = i )
              {
                value_10 = i & 0x7F;
                if ( *(uint32 *)(value_8 + 4 * value_10) )
                {
                  value_11 = *(void ( **)(char *))&ymmword_54A15D0.m256_f32[6];
                  do
                  {
                    if ( value_11 )
                    {
                      value_11((char *)airplay_packet_buffers + HIGH_INT32(airplay_stream_format) * (uint64)(4 * (uint32)(uint16)value_10));
                      i = (uint16)airplay_next_sequence;
                      value_11 = *(void ( **)(char *))&ymmword_54A15D0.m256_f32[6];
                      value_8 = (int64)*(&airplay_packet_buffers + 1);
                    }
                    else
                    {
                      value_11 = 0;
                    }
                    ++i;
                    *(uint32 *)(value_8 + 4LL * (uint16)value_10) = 0;
                    airplay_next_sequence = i;
                    value_10 = i & 0x7F;
                  }
                  while ( *(uint32 *)(value_8 + 4 * value_10) );
                }
                if ( (int16)(airplay_last_sequence - i) <= 63 )
                  break;
                if ( *(uint64 *)&ymmword_54A15D0.m256_f32[6] )
                {
                  value_12 = HIGH32(airplay_stream_format);
                  if ( HIGH_INT32(airplay_stream_format) >= 4096 )
                    value_12 = 4096;
                  (*(void ( **)(void *, int64, double))&ymmword_54A15D0.m256_f32[6])(&airplay_or_streams_data_54a96e0, value_12, *(double *)vector_1.m128_u64);
                  i = (uint16)airplay_next_sequence;
                  value_8 = (int64)*(&airplay_packet_buffers + 1);
                }
                ++DWORD2(airplay_packet_stats);
                ++i;
              }
              if ( (int16)(airplay_last_sequence - i) >= 32 )
              {
                _EAX = airplay_client_ports;
                if ( airplay_or_streams_short_368690a != (int16)i && (uint32)airplay_client_ports != 0 )
                {
                  value_21 = -10880;
                  value_22 = HIGH8(airplay_sequence_cursor);
                  current_airplay_sequence_cursor = airplay_sequence_cursor;
                  value_23 = BYTE1(i);
                  value_24 = i;
                  value_25 = 256;
                  ++airplay_sequence_cursor;
                  airplay_or_streams_short_368690a = i;
                  value_13 = *(&airplay_control_port_socket + 1);
                  current_airplay_client_address = airplay_client_address;
                  __asm { movbe   [rbp-4Eh], ax }
                  if ( _EAX > 0 )
                    sendto(value_13, &value_21, 8u, 0, &current_airplay_client_address, 0x10u);
                }
              }
              return;
            }
            if ( value_5 >= 0x20 )
            {
              vector_1.m128_u64[0] = 0xF0D0B0907050301LL;
              text_1 = (char *)airplay_packet_buffers + value_4 + 96;
              value_14 = 0;
              _RDX = value_6 & 0x7FFFFFC0;
              do
              {
                vector_2 = *(Vec128 *)&airplay_decrypted_packet[value_14 + 32];
                vector_3 = *(Vec128 *)&airplay_decrypted_packet[value_14 + 48];
                vector_4 = *(Vec128 *)&airplay_decrypted_packet[value_14 + 64];
                vector_5 = (Vec128)(*(uint128 *)&vector_2 & *(uint128 *)ymmword_AED460.m256_f32);
                vector_6 = v256_psllw(*(Vec256 *)&airplay_decrypted_packet[value_14 + 96], 8);
                vector_7 = (Vec128)(*(uint128 *)&vector_3 & *(uint128 *)ymmword_AED460.m256_f32);
                vector_8 = v_punpcklqdq(v_pshufb(vector_2, (Vec128)0xF0D0B0907050301uLL), v_pshufb(vector_3, (Vec128)0xF0D0B0907050301uLL));
                vector_9 = *(Vec128 *)&airplay_decrypted_packet[value_14 + 80];
                vector_10 = v256_pmovzxbw(
                        v_punpcklqdq(
                          v_pshufb(*(Vec128 *)&airplay_decrypted_packet[value_14], (Vec128)0xF0D0B0907050301uLL),
                          v_pshufb(*(Vec128 *)&airplay_decrypted_packet[value_14 + 16], (Vec128)0xF0D0B0907050301uLL)));
                vector_11 = v256_pmovzxbw(vector_8);
                vector_12 = v256_psllw(v256_pmovzxbw(v_packuswb(vector_5, vector_7)), 8);
                *(uint64 *)&wide_1 = vector_12.m256i_i64[0] | vector_11.m256i_i64[0];
                *((uint64 *)&wide_1 + 1) = vector_12.m256i_i64[1] | vector_11.m256i_i64[1];
                *(uint64 *)&wide_2 = vector_12.m256i_i64[2] | vector_11.m256i_i64[2];
                *((uint64 *)&wide_2 + 1) = vector_12.m256i_i64[3] | vector_11.m256i_i64[3];
                vector_13 = v256_pmovzxbw(v_punpcklqdq(v_pshufb(vector_4, (Vec128)0xF0D0B0907050301uLL), v_pshufb(vector_9, (Vec128)0xF0D0B0907050301uLL)));
                vector_14 = v256_psllw(
                        v256_pmovzxbw(
                          v_packuswb(
                            (Vec128)(*(uint128 *)&vector_4 & *(uint128 *)ymmword_AED460.m256_f32),
                            (Vec128)(*(uint128 *)&vector_9 & *(uint128 *)ymmword_AED460.m256_f32))),
                        8);
                *(uint64 *)&wide_3 = vector_14.m256i_i64[0] | vector_13.m256i_i64[0];
                *((uint64 *)&wide_3 + 1) = vector_14.m256i_i64[1] | vector_13.m256i_i64[1];
                *(uint64 *)&wide_4 = vector_14.m256i_i64[2] | vector_13.m256i_i64[2];
                *((uint64 *)&wide_4 + 1) = vector_14.m256i_i64[3] | vector_13.m256i_i64[3];
                vector_15 = v256_pmovzxbw(
                        v_punpcklqdq(
                          v_pshufb(*(Vec128 *)&airplay_decrypted_packet[value_14 + 96], (Vec128)0xF0D0B0907050301uLL),
                          v_pshufb(*(Vec128 *)&airplay_decrypted_packet[value_14 + 112], (Vec128)0xF0D0B0907050301uLL)));
                *(uint64 *)&wide_5 = vector_6.m256i_i64[0] | vector_15.m256i_i64[0];
                *((uint64 *)&wide_5 + 1) = vector_6.m256i_i64[1] | vector_15.m256i_i64[1];
                *(uint64 *)&wide_6 = vector_6.m256i_i64[2] | vector_15.m256i_i64[2];
                *((uint64 *)&wide_6 + 1) = vector_6.m256i_i64[3] | vector_15.m256i_i64[3];
                vector_16 = v256_psllw(*(Vec256 *)&airplay_decrypted_packet[value_14], 8);
                *(uint64 *)&wide_7 = vector_16.m256i_i64[0] | vector_10.m256i_i64[0];
                *((uint64 *)&wide_7 + 1) = vector_16.m256i_i64[1] | vector_10.m256i_i64[1];
                *(uint64 *)&wide_8 = vector_16.m256i_i64[2] | vector_10.m256i_i64[2];
                *((uint64 *)&wide_8 + 1) = vector_16.m256i_i64[3] | vector_10.m256i_i64[3];
                *(uint128 *)&current_airplay_packet_buffers[value_4 + value_14] = wide_7;
                *(uint128 *)&current_airplay_packet_buffers[value_4 + 16 + value_14] = wide_8;
                *(uint128 *)&text_1[value_14 - 64] = wide_1;
                *(uint128 *)&text_1[value_14 - 48] = wide_2;
                *(uint128 *)&text_1[value_14 - 32] = wide_3;
                *(uint128 *)&text_1[value_14 - 16] = wide_4;
                *(uint128 *)&text_1[value_14] = wide_5;
                *(uint128 *)&text_1[value_14 + 16] = wide_6;
                value_14 += 128;
              }
              while ( (uint32)value_6 >> 6 << 7 != value_14 );
              if ( (uint32)_RDX == (uint32)value_6 )
                goto LABEL_28;
              if ( ((2 * (uint8)value_5) & 0x38) == 0 )
                goto LABEL_27;
            }
            else
            {
              _RDX = 0;
            }
            vector_1.m128_u64[0] = 0x607040502030001LL;
            value_15 = _RDX;
            _RDX = value_6 & 0x7FFFFFF8;
            value_16 = _RDX - value_15;
            value_17 = (uint32)(2 * value_15);
            text_2 = &current_airplay_packet_buffers[value_17 + value_4];
            value_18 = 0;
            do
            {
              *(Vec128 *)&text_2[2 * value_18] = v_pshufb(*(Vec128 *)&airplay_decrypted_packet[2 * value_18 + value_17], (Vec128)block_ab6960);
              value_18 += 8;
            }
            while ( value_16 != value_18 );
            if ( (uint32)_RDX == (uint32)value_6 )
              goto LABEL_28;
            goto LABEL_27;
          }
        }
        else
        {
          alac_decode_frame_2 = alac_decode_frame(airplay_or_streams_data_367a888, airplay_decrypted_packet, value_20, _RBX, HIGH_INT32(airplay_stream_format));
          if ( alac_decode_frame_2 > 0 )
            goto LABEL_32;
        }
        clock_gettime(4, &current_airplay_client_address);
        alac_decode_frame_2 = 0;
        if ( 1000LL * (uint64)current_airplay_client_address + *((uint64 *)&current_airplay_client_address + 1) / 0xF4240uLL - airplay_or_streams_long_54a96d0 >= 0x1389 )
        {
          clock_gettime(4, &current_airplay_client_address);
          alac_decode_frame_2 = 0;
          airplay_or_streams_long_54a96d0 = 1000 * current_airplay_client_address + *((uint64 *)&current_airplay_client_address + 1) / 0xF4240uLL;
          log_airplay_receiver("rtp: decode failed (%d) seq %u len %d");
        }
        goto LABEL_32;
      }
    }
  }
}
// clang-format on

// ============================================================================
//  Network Announcement
// ============================================================================

// Builds the AirPlay service name from an ID and the speaker name.
int format_raop_service_name(const char *text_1, uint32 arg_1, char *text_2, int arg_2) {
    return snprintf(text_2, arg_2, "024C%02X%02X%02X%02X@%s", (uint8)arg_1, BYTE1(arg_1), BYTE2(arg_1), HIGH8(arg_1), text_1);
}

extern _UNKNOWN rcx;

// Parses a multicast DNS query and builds the reply for our names.
// clang-format off
int64  answer_mdns_query(int64 arg_1, int arg_2, int64 arg_3, int64 arg_4, int arg_5)
{
  __int64 _AX;
  __int64 _RCX;
  __int64 _CX;
  __int64 _R14;
  int64 result, value_2, value_5, value_12, value_31, value_32, value_36;
  int value_1, mdns_response, value_33, value_34, value_35;
  char value_3, value_4, value_6, value_8, value_9, value_10, value_11, value_13, value_15, value_16, value_17, value_18, value_19, value_20;
  char value_22, value_24, value_25, value_26, value_27, value_29, value_30;
  uint8 value_7, value_14, value_23, value_28;
  bool value_21;
  char *text_1;
  char *current_mdns_service_name;
  char *text_2;
  char *current_mdns_host_name;
  uint8 buffer_1[255];

  result = 0;
  if ( arg_2 >= 12 )
  {
    _R14 = (void *)arg_1;
    if ( AT(char, arg_1, 2) >= 0 )
    {
      __asm { movbe   ax, [r14+4] }
      value_35 = 12;
      if ( _AX )
      {
        value_1 = 0;
        value_32 = arg_4;
        value_34 = arg_5;
        value_31 = arg_3;
        value_36 = 0;
        value_33 = _AX;
        while ( 1 )
        {
          if ( (uint32)read_dns_name(_R14, (uint32)arg_2, &value_35, &value_30) )
            return 0;
          _RCX = value_35;
          if ( value_35 + 4 > arg_2 )
            return 0;
          _CX = __builtin_bswap16(*(uint16 *)((char *)&rcx + _R14 * 1 + 0));
          value_3 = value_30;
          value_35 += 4;
          if ( value_30 )
          {
            value_4 = value_30;
            value_5 = 0;
            while ( value_5 != 28 )
            {
              value_6 = ((char *)&aServicesDnsSdU)[value_5];
              value_7 = value_4 - 65;
              value_8 = value_4;
              value_9 = value_4 | 0x20;
              if ( value_7 >= 0x1Au )
                value_9 = value_8;
              value_10 = value_6 | 0x20;
              if ( (uint8)(value_6 - 65) >= 0x1Au )
                value_10 = ((char *)&aServicesDnsSdU)[value_5];
              if ( value_9 != value_10 )
                goto LABEL_26;
              value_4 = buffer_1[value_5++];
              if ( !value_4 )
              {
                if ( !((char *)&aServicesDnsSdU)[value_5] )
                  goto LABEL_24;
                goto LABEL_26;
              }
            }
            if ( value_4 != ((char *)&aServicesDnsSdU)[28] )
              goto LABEL_26;
          }
          else if ( ((char *)&aServicesDnsSdU)[0] )
          {
            goto LABEL_26;
          }
LABEL_24:
          if ( _CX == 255 || _CX == 12 )
          {
            value_2 = (uint32)value_36 | 1;
            goto LABEL_6;
          }
LABEL_26:
          if ( value_30 )
          {
            value_11 = value_30;
            value_12 = 0;
            while ( value_12 != 16 )
            {
              value_13 = ((const char *)&aRaopTcpLocal)[value_12];
              value_14 = value_11 - 65;
              value_15 = value_11;
              value_16 = value_11 | 0x20;
              if ( value_14 >= 0x1Au )
                value_16 = value_15;
              value_17 = value_13 | 0x20;
              if ( (uint8)(value_13 - 65) >= 0x1Au )
                value_17 = ((const char *)&aRaopTcpLocal)[value_12];
              if ( value_16 != value_17 )
                goto LABEL_43;
              value_11 = buffer_1[value_12++];
              if ( !value_11 )
              {
                if ( !((const char *)&aRaopTcpLocal)[value_12] )
                  goto LABEL_40;
                goto LABEL_43;
              }
            }
            if ( value_11 != ((const char *)&aRaopTcpLocal)[16] )
              goto LABEL_43;
LABEL_40:
            if ( _CX == 255 || _CX == 12 )
            {
              value_2 = (uint32)value_36 | 2;
              goto LABEL_6;
            }
            goto LABEL_43;
          }
          if ( !((const char *)&aRaopTcpLocal)[0] )
            goto LABEL_40;
LABEL_43:
          if ( value_30 )
          {
            text_1 = buffer_1;
            value_18 = value_30;
            current_mdns_service_name = &mdns_service_name;
            while ( 1 )
            {
              value_19 = *current_mdns_service_name;
              if ( !*current_mdns_service_name )
                break;
              value_20 = value_18;
              value_21 = (uint8)(value_18 - 65) < 0x1Au;
              value_22 = value_18 | 0x20;
              value_23 = value_19 - 65;
              if ( !value_21 )
                value_22 = value_20;
              value_24 = value_19 | 0x20;
              if ( value_23 >= 0x1Au )
                value_24 = *current_mdns_service_name;
              if ( value_22 != value_24 )
                goto LABEL_56;
              value_18 = *text_1;
              ++current_mdns_service_name;
              ++text_1;
              if ( !value_18 )
              {
                value_18 = 0;
                break;
              }
            }
            if ( value_18 == *current_mdns_service_name )
            {
LABEL_54:
              value_36 = (4 * (_CX == 255 || _CX == 33) + 8 * (_CX == 255 || _CX == 16)) | (uint32)value_36;
              goto LABEL_7;
            }
          }
          else if ( !mdns_service_name )
          {
            goto LABEL_54;
          }
LABEL_56:
          if ( value_30 )
          {
            text_2 = buffer_1;
            current_mdns_host_name = mdns_host_name;
            while ( 1 )
            {
              value_25 = *current_mdns_host_name;
              if ( !*current_mdns_host_name )
                break;
              value_26 = value_3;
              value_21 = (uint8)(value_3 - 65) < 0x1Au;
              value_27 = value_3 | 0x20;
              value_28 = value_25 - 65;
              if ( !value_21 )
                value_27 = value_26;
              value_29 = value_25 | 0x20;
              if ( value_28 >= 0x1Au )
                value_29 = *current_mdns_host_name;
              if ( value_27 != value_29 )
                goto LABEL_7;
              value_3 = *text_2;
              ++current_mdns_host_name;
              ++text_2;
              if ( !value_3 )
              {
                value_3 = 0;
                break;
              }
            }
          }
          else
          {
            value_3 = 0;
            current_mdns_host_name = mdns_host_name;
          }
          if ( value_3 != *current_mdns_host_name || _CX != 255 && _CX != 1 )
            goto LABEL_7;
          value_2 = (uint32)value_36 | 0x10;
LABEL_6:
          value_36 = value_2;
LABEL_7:
          if ( ++value_1 == value_33 )
          {
            if ( !(uint32)value_36 )
              return 0;
            mdns_response = build_mdns_response(
                    value_32,
                    value_34,
                    value_36,
                    (((int)((uint32)value_36 << 30) >> 31) & 0x1C | (4 * (uint8)value_36) & 0x10) & (uint32)~(uint32)value_36,
                    0,
                    (int64)_R14);
            return mdns_response & (uint32)~(mdns_response >> 31);
          }
        }
      }
      return 0;
    }
  }
  return result;
}
// clang-format on

extern Vec256 ymmword_AEC0E0;

// Reads a possibly compressed name from a DNS packet.
int64 read_dns_name(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3) {
    int value_1, value_2, value_3, value_4, value_5, value_8;
    int64 result, value_6, value_7, value_9, value_10, value_11, value_12;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10;
    char value_13, value_14;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13;
    char *text_1;

    value_1 = *(uint32 *)arg_2;
    result = 0xFFFFFFFFLL;
    if (*(uint32 *)arg_2 >= (int)arg_1)
        return result;
    wide_1 = *(uint128 *)ymmword_AEC0E0.m256_f32;
    wide_2 = *(uint128 *)&ymmword_AEC0E0.m256_f32[4];
    value_2 = 0;
    value_3 = 0;
    value_4 = 0;
    while (1) {
        value_6 = *((uint8 *)pointer_1 + value_1);
        if ((*((uint8 *)pointer_1 + value_1) & 0xC0) != 0) {
            if ((*((uint8 *)pointer_1 + value_1) & 0xC0) != 0xC0)
                return 0xFFFFFFFFLL;
            value_7 = value_1 + 1LL;
            if ((int)value_7 >= (int)arg_1 || value_3 > 15)
                return 0xFFFFFFFFLL;
            if (!value_4)
                *(uint32 *)arg_2 = value_1 + 2;
            ++value_3;
            value_4 = 1;
            value_5 = ((value_6 & 0x3F) << 8) | *((uint8 *)pointer_1 + value_7);
            goto LABEL_4;
        }
        value_8 = value_1 + 1;
        if (!value_6)
            break;
        value_5 = value_8 + value_6;
        if (value_8 + (int)value_6 > (int)arg_1 || value_2 + (int)value_6 > 254)
            return 0xFFFFFFFFLL;
        if (value_2) {
            AT(uint8, arg_3, value_2) = 46;
            value_9 = value_2 + 1;
        } else {
            value_9 = 0;
        }
        if ((value_6 & 0x80u) == 0LL || (uint64)(value_9 + arg_3 - (uint64)pointer_1 - value_8) < 0x80) {
            value_10 = 0;
        LABEL_20:
            text_1 = (char *)pointer_1 + value_8 + value_10;
            value_11 = value_6 - value_10;
            value_12 = 0;
            do {
                value_13 = text_1[value_12];
                value_14 = value_13 + 32;
                if ((uint8)(value_13 - 65) >= 0x1Au)
                    value_14 = text_1[value_12];
                *(uint8 *)(arg_3 + value_9 + value_12++) = value_14;
            } while (value_11 != value_12);
            value_2 = value_12 + value_9;
            goto LABEL_4;
        }
        vector_1 = *(Vec256 *)((char *)pointer_1 + value_8);
        vector_2 = *(Vec256 *)((char *)pointer_1 + value_8 + 32);
        vector_3 = *(Vec256 *)((char *)pointer_1 + value_8 + 64);
        vector_4 = *(Vec256 *)((char *)pointer_1 + value_8 + 96);
        value_2 = value_9 + 128;
        value_10 = 128;
        vector_5 = v256_paddb(vector_1, (Vec256)airplay_or_streams_block_aeb860);
        vector_6 = v256_paddb(vector_2, (Vec256)airplay_or_streams_block_aeb860);
        vector_7 = v256_paddb(vector_3, (Vec256)airplay_or_streams_block_aeb860);
        vector_8 = v256_paddb(vector_4, (Vec256)airplay_or_streams_block_aeb860);
        vector_9 = v256_pcmpeqb(v256_pminub(vector_5, (Vec256)airplay_or_streams_block_aece40), vector_5);
        vector_10 = v256_pcmpeqb(vector_6, v256_pminub(vector_6, (Vec256)airplay_or_streams_block_aece40));
        *(uint64 *)&wide_3 = vector_9.m256i_i64[0] & 0x2020202020202020LL;
        *((uint64 *)&wide_3 + 1) = vector_9.m256i_i64[1] & *((uint64 *)&wide_1 + 1);
        *(uint64 *)&wide_4 = vector_9.m256i_i64[2] & 0x2020202020202020LL;
        *((uint64 *)&wide_4 + 1) = vector_9.m256i_i64[3] & *((uint64 *)&wide_2 + 1);
        *(uint128 *)vector_9.m256i_i8 = wide_3;
        *(uint128 *)&vector_9.m256i_u64[2] = wide_4;
        vector_11 = v256_pcmpeqb(vector_7, v256_pminub(vector_7, (Vec256)airplay_or_streams_block_aece40));
        vector_12 = v256_pcmpeqb(vector_8, v256_pminub(vector_8, (Vec256)airplay_or_streams_block_aece40));
        *(uint64 *)&wide_5 = vector_10.m256i_i64[0] & 0x2020202020202020LL;
        *((uint64 *)&wide_5 + 1) = vector_10.m256i_i64[1] & *((uint64 *)&wide_1 + 1);
        *(uint64 *)&wide_6 = vector_10.m256i_i64[2] & 0x2020202020202020LL;
        *((uint64 *)&wide_6 + 1) = vector_10.m256i_i64[3] & *((uint64 *)&wide_2 + 1);
        *(uint128 *)vector_13.m256i_i8 = wide_5;
        *(uint128 *)&vector_13.m256i_u64[2] = wide_6;
        *(uint64 *)&wide_7 = vector_11.m256i_i64[0] & 0x2020202020202020LL;
        *((uint64 *)&wide_7 + 1) = vector_11.m256i_i64[1] & *((uint64 *)&wide_1 + 1);
        *(uint64 *)&wide_8 = vector_11.m256i_i64[2] & 0x2020202020202020LL;
        *((uint64 *)&wide_8 + 1) = vector_11.m256i_i64[3] & *((uint64 *)&wide_2 + 1);
        *(uint128 *)vector_11.m256i_i8 = wide_7;
        *(uint128 *)&vector_11.m256i_u64[2] = wide_8;
        AT(Vec256, arg_3, value_9) = v256_paddb(vector_1, vector_9);
        *(uint64 *)&wide_9 = vector_12.m256i_i64[0] & 0x2020202020202020LL;
        *((uint64 *)&wide_9 + 1) = vector_12.m256i_i64[1] & *((uint64 *)&wide_1 + 1);
        *(uint64 *)&wide_10 = vector_12.m256i_i64[2] & 0x2020202020202020LL;
        *((uint64 *)&wide_10 + 1) = vector_12.m256i_i64[3] & *((uint64 *)&wide_2 + 1);
        *(uint128 *)vector_10.m256i_i8 = wide_9;
        *(uint128 *)&vector_10.m256i_u64[2] = wide_10;
        *(Vec256 *)(arg_3 + value_9 + 32) = v256_paddb(vector_13, vector_2);
        *(Vec256 *)(arg_3 + value_9 + 64) = v256_paddb(vector_11, vector_3);
        *(Vec256 *)(arg_3 + value_9 + 96) = v256_paddb(vector_10, vector_4);
        value_9 += 128;
        if ((uint32)value_6 != 128)
            goto LABEL_20;
    LABEL_4:
        value_1 = value_5;
        if (value_5 >= (int)arg_1)
            return 0xFFFFFFFFLL;
    }
    result = 0;
    AT(uint8, arg_3, value_2) = 0;
    if (!value_4)
        *(uint32 *)arg_2 = value_8;
    return result;
}

extern _UNKNOWN r9;
extern _UNKNOWN rax;

// Builds a DNS answer with the service records.
int64 build_mdns_response(int64 arg_1, int arg_2, int arg_3, int arg_4, int arg_5, int64 arg_6) {
    __int64 _R9;
    __int64 _AX;
    __int64 _RAX;
    __int64 _CX;
    __int64 _RBX;
    int value_1, value_2, value_3, value_4, value_5, value_8, value_11, value_12, value_13, value_15, value_21, value_22, value_25,
        value_27;
    int value_28, value_29, value_32, value_34, write_dns_name_2, value_36, value_39, value_43, value_45, value_47, value_53, value_54,
        value_58, value_59;
    char value_6, value_7, value_16, value_20, value_42, value_44, value_48, value_49, value_52, value_55;
    bool value_9, value_50, value_57;
    int16 value_10, value_18, value_19, value_41, value_46, value_56;
    int64 value_14, value_23, value_24, value_26, value_30, value_31, value_33, value_37, value_38, value_40, value_51;
    uint32 value_17, value_35;
    char *text;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text_5;
    char *current_mdns_service_name;
    char *text_6;
    char *text_7;

    if (arg_2 < 12)
        return (uint32)-1;
    value_1 = value_59;
    _RBX = (uint8 *)arg_1;
    *(uint64 *)arg_1 = 0;
    AT(uint32, arg_1, 8) = 0;
    AT(uint8, arg_1, 2) = -124;
    if (value_59) {
        value_2 = value_58;
        *(uint16 *)arg_1 = *(uint16 *)arg_6;
        AT(uint8, arg_1, 4) = AT(uint8, arg_6, 4);
        AT(uint8, arg_1, 5) = AT(uint8, arg_6, 5);
        if (value_58 > arg_2)
            return (uint32)-1;
        value_3 = arg_3;
        value_4 = arg_5;
        value_5 = arg_4;
        memcpy((void *)(arg_1 + 12), (void *)(arg_6 + 12), value_58 - 12);
        value_1 = value_59;
        arg_3 = value_3;
        arg_4 = value_5;
        arg_5 = value_4;
    } else {
        value_2 = 12;
    }
    value_6 = 0;
    value_7 = 1;
    value_48 = 0;
    value_49 = 0;
    value_53 = arg_4;
    value_54 = arg_3;
    value_8 = arg_5 | value_1;
    value_9 = arg_5 == 0;
    value_10 = 10;
    if (!value_9)
        value_10 = 0;
    value_45 = value_8;
    value_46 = value_10;
    while (2) {
        value_11 = arg_4;
        value_52 = value_6;
        value_42 = value_7;
        if ((value_7 & 1) != 0)
            value_11 = arg_3;
        value_44 = value_6 ^ 1;
        value_12 = 1;
        value_43 = value_11;
        do {
            if ((value_11 & value_12) == 0)
                goto LABEL_19;
            value_9 = value_1 == 0;
            value_19 = 4500;
            value_20 = 12;
            value_50 = !value_9;
            if (value_12 == 16)
                value_19 = 120;
            if (value_12 == 4)
                value_19 = 120;
            if (value_8)
                value_19 = value_10;
            value_41 = value_19;
            value_57 = (value_12 & 0x1C) == 0;
            if (value_12 == 1) {
                text = "_services._dns-sd._udp.local";
            } else {
                text = mdns_host_name;
                if (value_12 == 16)
                    goto LABEL_33;
                if (value_12 == 2) {
                    text = "_raop._tcp.local";
                } else {
                    value_20 = 33;
                    text = &mdns_service_name;
                    if (value_12 != 4) {
                    LABEL_33:
                        value_20 = 1;
                        if (value_12 == 8)
                            value_20 = 16;
                    }
                }
            }
            value_55 = value_20;
            value_47 = value_12;
            if (*text) {
                while (1) {
                    text_1 = strchr(text, 46);
                    text_2 = text_1;
                    value_21 = text_1 ? (int)text_1 - (int)text : strlen(text);
                    if (value_21 > 63)
                        break;
                    value_22 = value_2 + value_21 + 1;
                    if (value_22 >= arg_2)
                        break;
                    value_23 = value_2;
                    value_24 = value_2 + 1;
                    value_25 = value_21;
                    ((char *)_RBX)[value_23] = value_21;
                    memcpy(&((char *)_RBX)[value_24], text, value_21);
                    value_26 = value_25 - ((text_2 == 0) - 1);
                    value_2 = value_22;
                    value_9 = text[value_26] == 0;
                    text += value_26;
                    if (value_9)
                        goto LABEL_44;
                }
                return (uint32)-1;
            }
            value_22 = value_2;
        LABEL_44:
            if (value_22 >= arg_2)
                return (uint32)-1;
            ((char *)_RBX)[value_22] = 0;
            if (value_22 < -1)
                return (uint32)-1;
            value_27 = value_22 + 3;
            if (value_22 + 3 > (uint32)arg_2)
                return (uint32)-1;
            ((char *)_RBX)[value_22 + 1] = 0;
            ((char *)_RBX)[value_22 + 2] = value_55;
            if (value_22 + 5 > (uint32)arg_2)
                return (uint32)-1;
            ((char *)_RBX)[value_27] = (!value_57 && !value_50) << 7;
            ((char *)_RBX)[value_27 + 1] = 1;
            if (value_22 + 7 > (uint32)arg_2)
                return (uint32)-1;
            value_17 = value_22 + 9;
            *(uint16 *)&((char *)_RBX)[value_22 + 5] = 0;
            if (value_22 + 9 > (uint32)arg_2)
                return (uint32)-1;
            _RAX = (uint32)(value_22 + 7);
            _CX = value_41;
            value_28 = value_22 + 11;
            *(uint16 *)((char *)&rax + _RBX * 1 + 0) = __builtin_bswap16(_CX);
            if (value_22 + 11 > (uint32)arg_2)
                return (uint32)-1;
            _R9 = value_17;
            *(uint16 *)&((char *)_RBX)[value_17] = 0;
            arg_3 = value_54;
            switch (_tzcnt_u32(value_47)) {
            case 0:
                text_3 = "_raop._tcp.local";
                value_51 = value_17;
                value_56 = value_22 + 9;
                while (1) {
                    text_4 = strchr(text_3, 46);
                    text_5 = text_4;
                    value_29 = text_4 ? (int)text_4 - (int)text_3 : strlen(text_3);
                    if (value_29 > 63)
                        break;
                    value_13 = value_28 + value_29 + 1;
                    if (value_13 >= arg_2)
                        break;
                    value_30 = value_28;
                    value_31 = value_28 + 1;
                    value_32 = value_29;
                    ((char *)_RBX)[value_30] = value_29;
                    memcpy(&((char *)_RBX)[value_31], text_3, value_29);
                    value_33 = value_32 - ((text_5 == 0) - 1);
                    value_28 = value_13;
                    value_9 = text_3[value_33] == 0;
                    text_3 += value_33;
                    if (value_9)
                        goto LABEL_16;
                }
                return (uint32)-1;
            case 1:
                value_51 = value_17;
                value_56 = value_22 + 9;
                if (mdns_service_name) {
                    current_mdns_service_name = &mdns_service_name;
                    while (1) {
                        text_6 = strchr(current_mdns_service_name, 46);
                        text_7 = text_6;
                        value_36 = text_6 ? (int)text_6 - (int)current_mdns_service_name : strlen(current_mdns_service_name);
                        if (value_36 > 63)
                            break;
                        value_13 = value_28 + value_36 + 1;
                        if (value_13 >= arg_2)
                            break;
                        value_37 = value_28;
                        value_38 = value_28 + 1;
                        value_39 = value_36;
                        ((char *)_RBX)[value_37] = value_36;
                        memcpy(&((char *)_RBX)[value_38], current_mdns_service_name, value_36);
                        value_40 = value_39 - ((text_7 == 0) - 1);
                        value_28 = value_13;
                        value_9 = current_mdns_service_name[value_40] == 0;
                        current_mdns_service_name += value_40;
                        if (value_9)
                            goto LABEL_15;
                    }
                    return (uint32)-1;
                }
                value_13 = value_22 + 11;
            LABEL_15:
                if (value_13 >= arg_2)
                    return (uint32)-1;
            LABEL_16:
                arg_4 = value_53;
                arg_3 = value_54;
                value_14 = value_13;
                value_15 = value_13 + 1;
                ((char *)_RBX)[value_14] = 0;
            LABEL_17:
                value_16 = value_52;
                LOW16(value_17) = value_56;
                _R9 = value_51;
                if (value_15 < 0)
                    return (uint32)-1;
            LABEL_18:
                value_18 = value_15;
                value_2 = value_15;
                value_48 += value_16;
                value_10 = value_46;
                value_11 = value_43;
                value_12 = value_47;
                _AX = value_18 - value_17;
                value_8 = value_45;
                _AX -= 2;
                *(uint16 *)((char *)&r9 + _RBX * 1 + 0) = __builtin_bswap16(_AX);
                value_7 = value_42;
                value_49 += value_44;
                value_1 = value_59;
                break;
            case 2:
                value_34 = value_22 + 13;
                if (value_22 + 13 > (uint32)arg_2)
                    return (uint32)-1;
                *(uint16 *)&((char *)_RBX)[value_28] = 0;
                LOW32(_RAX) = value_22 + 15;
                if (value_22 + 15 > (uint32)arg_2)
                    return (uint32)-1;
                value_35 = value_22 + 17;
                *(uint16 *)&((char *)_RBX)[value_34] = 0;
                if (value_35 > arg_2)
                    return (uint32)-1;
                _CX = airplay_or_streams_int_54ad9d8;
                _RAX = (uint32)_RAX;
                value_56 = value_17;
                value_51 = value_17;
                *(uint16 *)((char *)&rax + _RBX * 1 + 0) = __builtin_bswap16(_CX);
                write_dns_name_2 = write_dns_name(_RBX, value_35, (uint32)arg_2, mdns_host_name);
                arg_3 = value_54;
                value_15 = write_dns_name_2;
                arg_4 = value_53;
                goto LABEL_17;
            case 3:
                if (mdns_address_count + value_28 > arg_2)
                    return (uint32)-1;
                value_56 = value_22 + 9;
                value_51 = value_17;
                memcpy(&((char *)_RBX)[value_28], &airplay_or_streams_data_54ad7d0, mdns_address_count);
                arg_3 = value_54;
                arg_4 = value_53;
                value_15 = mdns_address_count + value_28;
                goto LABEL_17;
            case 4:
                value_15 = value_22 + 15;
                if (value_15 > arg_2)
                    return (uint32)-1;
                value_16 = value_52;
                *(uint32 *)&((char *)_RBX)[value_28] = airplay_or_streams_int_54ad9d4;
                arg_4 = value_53;
                goto LABEL_18;
            default:
                arg_4 = value_53;
                arg_3 = value_54;
                value_16 = value_52;
                value_15 = value_22 + 11;
                goto LABEL_18;
            }
        LABEL_19:
            value_12 *= 2;
        } while (value_12 < 17);
        value_6 = 1;
        value_9 = (value_7 & 1) == 0;
        value_7 = 0;
        if (!value_9)
            continue;
        break;
    }
    ((char *)_RBX)[7] = value_49;
    ((char *)_RBX)[11] = value_48;
    return (uint32)value_2;
}

// Sets up the service names, joins port 5353 and starts the responder.
int64 start_mdns_responder(const char *text_1, int arg_1, uint8 *pointer_1, int arg_2, const char *text_2, int64 arg_3) {
    int64 value_1, result, current_mdns_address_count, value_3, value_7;
    int value_2, value_5, value_6, optval;
    bool value_4;
    char *text_3;
    char *text_4;
    uint8 addr[24];
    char *text_5;
    uint32 buffer_1[2];
    uint32 buffer_2[2];
    char buffer_3[41];

    text_5 = text_1;
    value_7 = arg_3;
    memset(&mdns_service_name, 0, 0x318u);
    value_1 = value_7;
    buffer_2[1] = arg_2;
    LOW32(value_7) = arg_1;
    mdns_log_function = value_1;
    airplay_or_streams_int_54ad9d4 = arg_1;
    airplay_or_streams_int_54ad9d8 = arg_2;
    mdns_socket = -1;
    snprintf(&mdns_service_name, 0xA0u, "%02X%02X%02X%02X%02X%02X@%s._raop._tcp.local", *pointer_1, pointer_1[1], pointer_1[2],
             pointer_1[3], pointer_1[4], pointer_1[5], text_1);
    snprintf(mdns_host_name, 0x50u, "%s.local", text_1);
    if (*text_2) {
        while (1) {
            text_3 = strchr(text_2, 10);
            text_4 = text_3;
            value_2 = text_3 ? (int)text_3 - (int)text_2 : strlen(text_2);
            result = 0xFFFFFFFFLL;
            if (value_2 > 255)
                break;
            current_mdns_address_count = mdns_address_count;
            if (mdns_address_count + value_2 + 1 > 512)
                break;
            ++mdns_address_count;
            *(&mdns_service_name + current_mdns_address_count + 240) = value_2;
            memcpy(&mdns_service_name + mdns_address_count + 240, text_2, value_2);
            mdns_address_count += value_2;
            value_3 = value_2 - ((text_4 == 0) - 1);
            value_4 = text_2[value_3] == 0;
            text_2 += value_3;
            if (value_4)
                goto LABEL_8;
        }
    } else {
    LABEL_8:
        value_5 = socket(2, 2, 0);
        optval = 1;
        if (value_5 >= 0) {
            value_6 = value_5;
            setsockopt(value_5, 0xFFFF, 4, &optval, 4u);
            setsockopt(value_6, 0xFFFF, 512, &optval, 4u);
            buffer_1[0] = -83885856;
            buffer_3[0] = -1;
            buffer_1[1] = value_7;
            buffer_2[0] = value_7;
            *(uint128 *)addr = airplay_or_streams_block_ab5d80;
            if (bind(value_6, addr, 0x10u) || setsockopt(value_6, 0, 12, buffer_1, 8u)) {
                log_mdns("mdns: bind/join 5353 failed", addr[0]);
                close(value_6);
            } else {
                setsockopt(value_6, 0, 9, buffer_2, 4u);
                setsockopt(value_6, 0, 10, buffer_3, 1u);
                mdns_socket = value_6;
                if (!pthread_create(&airplay_or_streams_long_54ad9f0, 0, (void *(*)(void *))mdns_responder_thread, 0)) {
                    log_mdns("mdns: advertising %s -> %s:%d", addr[0]);
                    return 0;
                }
                close(value_6);
                mdns_socket = -1;
            }
        }
        return 0xFFFFFFFFLL;
    }
    return result;
}

// Announces the service and answers queries, saying goodbye at the end.
void *mdns_responder_thread() {
    int64 value_1; // rdx OVERLAPPED
    int mdns_response;
    int mdns_response_2;
    int128 wide_1; // rcx OVERLAPPED
    uint64 value_2;
    uint8 *pointer_1;
    uint32 value_3;
    uint64 value_4;
    int mdns_response_3;
    int64 value_5;
    int16 value_6;
    uint32 answer_mdns_query_2;
    uint8 tp[1512];
    uint32 fds[2];
    uint8 addr[20];
    uint32 addr_len[11];

    clock_gettime(4, tp);
    value_1 = *(uint64 *)&tp[8];
    if (!is_mdns_stopping) {
        wide_1 = 0u;
        value_2 = ((uint64)(*(uint128 *)&value_1 * 0LL) >> 64 >> 18) + 1000LL * *(uint64 *)tp;
        do {
            clock_gettime(4, tp);
            value_4 = 1000LL * *(uint64 *)tp + *(uint64 *)&tp[8] / 0xF4240uLL;
            if (value_4 >= value_2) {
                mdns_response_3 = build_mdns_response(tp, 1500, 31, 0, 0, 0);
                if (mdns_response_3 > 0) {
                    *(uint128 *)addr = airplay_or_streams_block_ab88c0;
                    sendto(mdns_socket, tp, (uint32)mdns_response_3, 0, addr, 0x10u);
                }
                *(uint64 *)&wide_1 = (uint32)(1000 * (DWORD2(wide_1) + 1));
                if (DWORD2(wide_1)++ >= 2)
                    *(uint64 *)&wide_1 = 60000;
                value_2 = wide_1 + value_4;
            }
            fds[0] = mdns_socket;
            fds[1] = 1;
            if (poll(fds, 1u, 200) > 0) {
                addr_len[0] = 16;
                value_5 = recvfrom(mdns_socket, &airplay_or_streams_data_54ada00, 0x2328u, 0, addr, addr_len);
                if (value_5 >= 12) {
                    value_6 = *(uint16 *)&addr[2];
                    answer_mdns_query_2 = answer_mdns_query(&airplay_or_streams_data_54ada00, value_5, *(uint16 *)&addr[2] != 0xE914,
                                                            &airplay_or_streams_data_54afd30, 1500);
                    if (answer_mdns_query_2) {
                        if (value_6 == -5868) {
                            pointer_1 = tp;
                            value_3 = 16;
                            *(uint128 *)tp = airplay_or_streams_block_ab88c0;
                        } else {
                            value_3 = addr_len[0];
                            pointer_1 = addr;
                        }
                        sendto(mdns_socket, &airplay_or_streams_data_54afd30, answer_mdns_query_2, 0, pointer_1, value_3);
                    }
                }
            }
        } while (!is_mdns_stopping);
    }
    mdns_response = build_mdns_response(tp, 1500, 31, 0, 1, 0);
    if (mdns_response > 0) {
        *(uint128 *)addr = airplay_or_streams_block_ab88c0;
        sendto(mdns_socket, tp, (uint32)mdns_response, 0, addr, 0x10u);
    }
    usleep(0x3D090u);
    mdns_response_2 = build_mdns_response(tp, 1500, 31, 0, 1, 0);
    if (mdns_response_2 > 0) {
        *(uint128 *)addr = airplay_or_streams_block_ab88c0;
        sendto(mdns_socket, tp, (uint32)mdns_response_2, 0, addr, 0x10u);
    }
    return 0;
}

// Stops the responder thread.
int64 stop_mdns_responder() {
    int64 result;
    char value_1;

    if (mdns_socket >= 0) {
        is_mdns_stopping = 1;
        pthread_join(airplay_or_streams_long_54ad9f0, 0);
        close(mdns_socket);
        mdns_socket = -1;
        return log_mdns("mdns: goodbye sent", value_1);
    }
    return result;
}

// Looks up the sender's remote control port by multicast DNS.
int64 resolve_dacp_service(char *src, int arg_1, int arg_2) {
    __int64 _R12W;
    __int64 _R13W;
    __int64 _R12;
    __int64 _R13;
    __int64 _RCX;
    __int64 _CX;
    __int64 _RAX;
    __int64 _AX;
    int value_1, value_2, value_4, value_5, value_6, value_7, value_9, value_16, value_17, value_20, value_21, value_23, value_32, optval;
    int fd;
    uint32 value_3, value_12, value_13, value_18, i, value_22;
    int64 value_8, value_10, value_14, value_15, dest;
    bool value_11, value_26;
    char value_19, value_24, value_25, value_27, value_29, value_30, value_31, value_34;
    uint8 value_28;
    int16 value_33;
    uint64 value_35, n, value_36;
    uint16 value_37;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text_5;
    uint128 tp[128];
    uint32 fds[2];
    char *text_6;
    uint32 buffer_1[11];

    value_1 = socket(2, 2, 0);
    if (value_1 >= 0) {
        value_2 = value_1;
        optval = arg_1;
        setsockopt(value_1, 0, 9, &optval, 4u);
        value_32 = 0;
        dest = 0;
        clock_gettime(4, tp);
        fd = value_2;
        text_6 = src;
        value_3 = 3635633 * (1000 * LOW32(tp[0]) + *((uint64 *)&tp[0] + 1) / 0xF4240uLL);
        LOW8(dest) = value_3 >> 15;
        BYTE1(dest) = value_3 >> 7;
        BYTE5(dest) = 1;
        if (*src) {
            LOW32(value_36) = arg_2;
            value_4 = 12;
            text_1 = src;
            value_5 = -1;
            do {
                text_2 = strchr(text_1, 46);
                text_3 = text_2;
                if (text_2) {
                    value_6 = (uint32)text_2 - (uint32)text_1;
                    if ((int)text_3 - (int)text_1 > 63)
                        goto LABEL_11;
                } else {
                    value_6 = strlen(text_1);
                    if (value_6 > 63)
                        goto LABEL_11;
                }
                value_7 = value_4 + value_6 + 1;
                if (value_7 > 299)
                    goto LABEL_11;
                *((uint8 *)&dest + value_4) = value_6;
                value_8 = value_4 + 1;
                value_9 = value_6;
                memcpy((char *)&dest + value_8, text_1, value_6);
                value_10 = value_9 - ((text_3 == 0) - 1);
                value_4 = value_7;
                value_11 = text_1[value_10] == 0;
                text_1 += value_10;
            } while (!value_11);
            *((uint8 *)&dest + value_7) = 0;
            if ((uint32)(value_7 - 298) < 0xFFFFFED5) {
            LABEL_11:
                value_2 = fd;
                goto LABEL_52;
            }
            value_2 = fd;
            *(uint16 *)((char *)&dest + value_7 + 1) = 8448;
            if (value_7 > 295)
                goto LABEL_52;
            arg_2 = value_36;
            value_12 = value_7 + 3;
            value_13 = value_7 + 5;
        } else {
            value_33 = 0;
            value_34 = 33;
            value_12 = 15;
            value_13 = 17;
        }
        *(uint16 *)((char *)&dest + value_12) = 256;
        clock_gettime(4, tp);
        value_36 = 0;
        n = value_13;
        value_35 = *((uint64 *)&tp[0] + 1) / 0xF4240uLL + 1000LL * *(uint64 *)&tp[0] + arg_2;
        while (1) {
            clock_gettime(4, tp);
            if (1000LL * *(uint64 *)&tp[0] + *((uint64 *)&tp[0] + 1) / 0xF4240uLL >= value_35)
                break;
            clock_gettime(4, tp);
            if (1000LL * *(uint64 *)&tp[0] + *((uint64 *)&tp[0] + 1) / 0xF4240uLL >= value_36) {
                tp[0] = airplay_or_streams_block_ab88c0;
                sendto(value_2, &dest, n, 0, tp, 0x10u);
                clock_gettime(4, tp);
                value_36 = 1000LL * *(uint64 *)&tp[0] + *((uint64 *)&tp[0] + 1) / 0xF4240uLL + 500;
            }
            fds[0] = value_2;
            fds[1] = 1;
            if (poll(fds, 1u, 100) > 0) {
                value_14 = recv(value_2, tp, 0x800u, 0);
                value_5 = -1;
                if (value_14 >= 12 && SBYTE2(tp[0]) < 0) {
                    value_15 = value_14;
                    _CX = __builtin_bswap16(*(uint16 *)((char *)&tp + 10));
                    _AX = __builtin_bswap16(*(uint16 *)((char *)&tp + 4));
                    _R12W = __builtin_bswap16(*(uint16 *)((char *)&tp + 6));
                    _R13W = __builtin_bswap16(*(uint16 *)((char *)&tp + 8));
                    buffer_1[0] = 12;
                    value_37 = _CX;
                    if (_AX) {
                        value_16 = _AX;
                        while (!(uint32)read_dns_name(tp, (uint32)value_15, buffer_1, &value_30)) {
                            buffer_1[0] += 4;
                            if (!--value_16)
                                goto LABEL_25;
                        }
                        value_5 = -1;
                    } else {
                    LABEL_25:
                        value_17 = _R12;
                        value_5 = -1;
                        value_18 = value_17 + _R13 + value_37;
                        if (value_18) {
                            for (i = 0; i < value_18; ++i) {
                                if ((uint32)read_dns_name(tp, (uint32)value_15, buffer_1, &value_30))
                                    break;
                                _RCX = buffer_1[0];
                                _RAX = buffer_1[0] + 10LL;
                                if (value_15 < _RAX)
                                    break;
                                value_20 = *((uint8 *)tp + buffer_1[0]);
                                value_21 = *((uint8 *)tp + buffer_1[0] + 1);
                                _CX = __builtin_bswap16(*(uint16 *)((char *)&tp + _RCX * 1 + 8));
                                buffer_1[0] += 10;
                                value_22 = _CX;
                                value_23 = _CX + (uint32)_RAX;
                                if (value_15 < value_23)
                                    break;
                                if ((value_21 | (value_20 << 8)) == 0x21 && value_22 >= 6) {
                                    value_19 = value_30;
                                    if (value_30) {
                                        text_4 = text_6;
                                        text_5 = &value_31;
                                        while (1) {
                                            value_24 = *text_4;
                                            if (!*text_4)
                                                break;
                                            value_25 = value_19;
                                            value_26 = (uint8)(value_19 - 65) < 0x1Au;
                                            value_27 = value_19 | 0x20;
                                            value_28 = value_24 - 65;
                                            if (!value_26)
                                                value_27 = value_25;
                                            value_29 = value_24 | 0x20;
                                            if (value_28 >= 0x1Au)
                                                value_29 = *text_4;
                                            if (value_27 != value_29)
                                                goto LABEL_30;
                                            value_19 = *text_5;
                                            ++text_4;
                                            ++text_5;
                                            if (!value_19)
                                                goto LABEL_28;
                                        }
                                    } else {
                                        text_4 = text_6;
                                    LABEL_28:
                                        value_19 = 0;
                                    }
                                    if (value_19 == *text_4) {
                                        _AX = __builtin_bswap16(*(uint16 *)((char *)&tp + _RAX * 1 + 4));
                                        value_5 = _AX;
                                        break;
                                    }
                                }
                            LABEL_30:
                                buffer_1[0] = value_23;
                            }
                        }
                    }
                    value_2 = fd;
                }
                if (value_5 >= 0)
                    goto LABEL_52;
            }
        }
        value_5 = -1;
    LABEL_52:
        close(value_2);
        return (uint32)value_5;
    }
    return (uint32)-1;
}

// Writes a dotted name as DNS labels.
int64 write_dns_name(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3) {
    int value_1, value_2, value_4, value_7, value_10;
    uint32 value_3;
    int64 value_5, value_6, value_8;
    bool value_9;
    char *text_1;
    char *text_2;
    char *text_3;

    value_1 = arg_1;
    value_10 = arg_2;
    if (*(uint8 *)arg_3) {
        text_1 = (char *)arg_3;
        while (1) {
            text_2 = strchr(text_1, 46);
            text_3 = text_2;
            value_2 = text_2 ? (int)text_2 - (int)text_1 : strlen(text_1);
            value_3 = -1;
            if (value_2 > 63)
                break;
            value_4 = value_1 + value_2 + 1;
            if (value_4 >= value_10)
                break;
            value_5 = value_1;
            value_6 = value_1 + 1;
            value_7 = value_2;
            *((uint8 *)pointer_1 + value_5) = value_2;
            memcpy((char *)pointer_1 + value_6, text_1, value_2);
            value_8 = value_7 - ((text_3 == 0) - 1);
            value_1 = value_4;
            value_9 = text_1[value_8] == 0;
            text_1 += value_8;
            if (value_9)
                goto LABEL_11;
        }
    } else {
        value_4 = arg_1;
    LABEL_11:
        value_3 = -1;
        if (value_4 < value_10) {
            value_3 = value_4 + 1;
            *((uint8 *)pointer_1 + value_4) = 0;
        }
    }
    return value_3;
}

// ============================================================================
//  Keys And Encoding
// ============================================================================

// Decodes base64 text into bytes.
int64 base64_decode(uint8 *pointer_1, int64 arg_1, int arg_2) {
    uint8 value_1;
    int value_2, value_3;
    uint32 value_4;
    int64 result, value_5, value_6;
    uint8 *pointer_2;
    void *pointer_3;
    void *pointer_4;

    value_1 = *pointer_1;
    if (*pointer_1) {
        value_2 = 0;
        value_3 = 0;
        value_4 = 0;
        pointer_2 = pointer_1 + 1;
        while (1) {
            pointer_3 = memchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/", (char)value_1, 0x41u);
            if (value_1 > 0x3Du || (value_5 = 0x2000000100002600LL, !_bittest64(&value_5, value_1))) {
                pointer_4 = pointer_3;
                result = 0xFFFFFFFFLL;
                if (!pointer_4)
                    return result;
                value_4 =
                    (value_4 << 6) | ((uint32)pointer_4 - AS(uint32, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"));
                if (value_3 < 2) {
                    value_3 += 6;
                } else {
                    if (value_2 >= arg_2)
                        return result;
                    value_3 -= 2;
                    value_6 = value_2++;
                    AT(uint8, arg_1, value_6) = value_4 >> value_3;
                }
            }
            value_1 = *pointer_2++;
            result = (uint32)value_2;
            if (!value_1)
                return result;
        }
    }
    return 0;
}

// Encodes bytes as base64 text.
int64 base64_encode(int64 arg_1, int arg_2, int64 arg_3) {
    int64 value_1, value_3, result, value_9;
    int value_2, value_5;
    uint32 value_4, value_6;
    char value_7, value_8;
    uint8 *pointer_1;

    if (arg_2 <= 0) {
        LOW32(result) = 0;
    } else {
        value_1 = (uint32)arg_2;
        value_2 = 0;
        value_3 = 0;
        value_4 = 0;
        LOW32(result) = 0;
        do {
            value_5 = AT(uint8, arg_1, value_3);
            value_4 = value_5 | (value_4 << 8);
            if (value_2 < -2) {
                value_2 += 8;
            } else {
                value_6 = value_2 + 14;
                pointer_1 = (uint8 *)(arg_3 + (int)result);
                do {
                    value_7 = value_6 - 12;
                    LOW32(result) = result + 1;
                    value_6 -= 6;
                    *pointer_1++ = ((char *)&aAbcdefghijklmn_2)[(value_4 >> value_7) & 0x3F];
                } while (value_6 > 0xB);
                value_2 = value_6 - 6;
            }
            ++value_3;
        } while (value_3 != value_1);
        if (value_2) {
            value_8 = ((char *)&aAbcdefghijklmn_2)[(value_5 << (6 - value_2)) & 0x3F];
            value_9 = (int)result;
            LOW32(result) = result + 1;
            AT(uint8, arg_3, value_9) = value_8;
        }
    }
    result = (int)result;
    *(uint8 *)(arg_3 + (int)result) = 0;
    return result;
}

extern Vec256 ymmword_AECE60;

// Builds the AES tables once and expands a 128 bit key.
char aes_set_decrypt_key(uint128 *pointer_1, uint128 *pointer_2) {
    char *current_aes_sbox;
    int64 value_1; // r11 OVERLAPPED
    uint32 value_2;
    uint32 value_3;
    char value_4;
    uint32 value_5;
    Vec256 vector_1;
    int128 wide_1;
    int128 wide_2;
    int64 value_6;
    Vec256 vector_2;
    Vec256 vector_3;
    Vec256 vector_4;
    int128 wide_3;
    int128 wide_4;
    int128 wide_5;
    int128 wide_6;
    Vec256 vector_5;
    Vec256 vector_6;
    int128 wide_7;
    int128 wide_8;
    int128 wide_9;
    int128 wide_10;
    Vec256 vector_7;
    Vec256 vector_8;
    int128 wide_11;
    int128 wide_12;
    int128 wide_13;
    int128 wide_14;
    int128 wide_15;
    int128 wide_16;
    int64 i;
    uint64 value_7;
    bool value_8;
    int64 value_9;  // r8 OVERLAPPED
    int64 value_10; // rsi OVERLAPPED
    int64 value_11; // r9 OVERLAPPED
    int64 value_12; // r10 OVERLAPPED
    int64 value_13;

    if (aes_sbox[0] != 99) {
        LOW8(value_2) = 1;
        LOW8(value_3) = 1;
        current_aes_sbox = aes_sbox;
        do {
            value_3 = ((uint32)(char)value_3 >> 7) & 0x1B ^ (uint8)value_3 ^ (2 * (uint8)value_3);
            value_4 = value_2 ^ (2 * value_2) ^ (4 * (value_2 ^ (2 * value_2)));
            value_5 = (uint8)(value_4 ^ (16 * value_4));
            value_2 = (uint8)(value_4 ^ (16 * value_4)) ^ 9;
            if ((value_5 & 0x80u) == 0)
                value_2 = value_5;
            value_1 = value_2;
            LOW8(value_1) = __ROL1__(value_2, 3);
            aes_sbox[(uint8)value_3] = value_2 ^ __ROL1__(value_2, 1) ^ __ROL1__(value_2, 2) ^ value_1 ^ __ROL1__(value_2, 4) ^ 0x63;
        } while ((uint8)value_3 != 1);
        vector_1 = (Vec256)block_aed120;
        wide_1 = *(uint128 *)ymmword_AECE60.m256_f32;
        wide_2 = *(uint128 *)&ymmword_AECE60.m256_f32[4];
        value_6 = 0;
        *(uint128 *)vector_2.m256i_i8 = 0u;
        vector_2.m256i_i64[2] = 0;
        vector_2.m256i_i64[3] = 0;
        do {
            vector_3 = v256_pcmpgtb(vector_2, vector_1);
            vector_4 = v256_paddb(vector_1, vector_1);
            *(uint64 *)&wide_3 = vector_3.m256i_i64[0] & 0x1B1B1B1B1B1B1B1BLL;
            *((uint64 *)&wide_3 + 1) = vector_3.m256i_i64[1] & *((uint64 *)&wide_1 + 1);
            *(uint64 *)&wide_4 = vector_3.m256i_i64[2] & 0x1B1B1B1B1B1B1B1BLL;
            *((uint64 *)&wide_4 + 1) = vector_3.m256i_i64[3] & *((uint64 *)&wide_2 + 1);
            *(uint128 *)vector_3.m256i_i8 = wide_3;
            *(uint128 *)&vector_3.m256i_u64[2] = wide_4;
            *(uint64 *)&wide_5 = wide_3 ^ vector_4.m256i_i64[0];
            *((uint64 *)&wide_5 + 1) = vector_3.m256i_i64[1] ^ vector_4.m256i_i64[1];
            *(uint64 *)&wide_6 = wide_4 ^ vector_4.m256i_i64[2];
            *((uint64 *)&wide_6 + 1) = vector_3.m256i_i64[3] ^ vector_4.m256i_i64[3];
            *(uint128 *)vector_3.m256i_i8 = wide_5;
            *(uint128 *)&vector_3.m256i_u64[2] = wide_6;
            vector_5 = v256_pcmpgtb(vector_2, vector_4);
            vector_6 = v256_paddb(vector_3, vector_3);
            *(uint64 *)&wide_7 = vector_5.m256i_i64[0] & 0x1B1B1B1B1B1B1B1BLL;
            *((uint64 *)&wide_7 + 1) = vector_5.m256i_i64[1] & *((uint64 *)&wide_1 + 1);
            *(uint64 *)&wide_8 = vector_5.m256i_i64[2] & 0x1B1B1B1B1B1B1B1BLL;
            *((uint64 *)&wide_8 + 1) = vector_5.m256i_i64[3] & *((uint64 *)&wide_2 + 1);
            *(uint128 *)vector_5.m256i_i8 = wide_7;
            *(uint128 *)&vector_5.m256i_u64[2] = wide_8;
            *(uint64 *)&wide_9 = vector_6.m256i_i64[0] ^ wide_7;
            *((uint64 *)&wide_9 + 1) = vector_6.m256i_i64[1] ^ vector_5.m256i_i64[1];
            *(uint64 *)&wide_10 = vector_6.m256i_i64[2] ^ wide_8;
            *((uint64 *)&wide_10 + 1) = vector_6.m256i_i64[3] ^ vector_5.m256i_i64[3];
            *(uint128 *)vector_5.m256i_i8 = wide_9;
            *(uint128 *)&vector_5.m256i_u64[2] = wide_10;
            vector_7 = v256_pcmpgtb(vector_2, vector_6);
            vector_8 = v256_paddb(vector_5, vector_5);
            *(uint64 *)&wide_11 = vector_7.m256i_i64[0] & 0x1B1B1B1B1B1B1B1BLL;
            *((uint64 *)&wide_11 + 1) = vector_7.m256i_i64[1] & *((uint64 *)&wide_1 + 1);
            *(uint64 *)&wide_12 = vector_7.m256i_i64[2] & 0x1B1B1B1B1B1B1B1BLL;
            *((uint64 *)&wide_12 + 1) = vector_7.m256i_i64[3] & *((uint64 *)&wide_2 + 1);
            *(uint128 *)vector_7.m256i_i8 = wide_11;
            *(uint128 *)&vector_7.m256i_u64[2] = wide_12;
            *(uint64 *)&wide_13 = wide_11 ^ vector_8.m256i_i64[0];
            *((uint64 *)&wide_13 + 1) = vector_7.m256i_i64[1] ^ vector_8.m256i_i64[1];
            *(uint64 *)&wide_14 = wide_12 ^ vector_8.m256i_i64[2];
            *((uint64 *)&wide_14 + 1) = vector_7.m256i_i64[3] ^ vector_8.m256i_i64[3];
            *(uint128 *)vector_7.m256i_i8 = wide_13;
            *(uint128 *)&vector_7.m256i_u64[2] = wide_14;
            *(uint64 *)&wide_15 = wide_11 ^ vector_8.m256i_i64[0] ^ vector_1.m256i_i64[0];
            *((uint64 *)&wide_15 + 1) = vector_7.m256i_i64[1] ^ vector_1.m256i_i64[1];
            *(uint64 *)&wide_16 = wide_12 ^ vector_8.m256i_i64[2] ^ vector_1.m256i_i64[2];
            *((uint64 *)&wide_16 + 1) = vector_7.m256i_i64[3] ^ vector_1.m256i_i64[3];
            *(uint128 *)vector_8.m256i_i8 = wide_15;
            *(uint128 *)&vector_8.m256i_u64[2] = wide_16;
            vector_1 = v256_paddb(vector_1, (Vec256)block_aec0e0);
            *(uint128 *)((char *)&aes_decrypt_table_a + value_6) = wide_15;
            *(uint128 *)((char *)&aes_decrypt_table_a + value_6 + 16) = wide_16;
            *(uint128 *)((char *)&aes_decrypt_table_b + value_6) =
                JOIN128(vector_8.m256i_u64[1], wide_15) ^ JOIN128(vector_3.m256i_u64[1], wide_5);
            *(uint128 *)((char *)&aes_decrypt_table_b + value_6 + 16) =
                JOIN128(vector_8.m256i_u64[3], wide_16) ^ JOIN128(vector_3.m256i_u64[3], wide_6);
            *(uint128 *)((char *)&aes_decrypt_table_c + value_6) =
                JOIN128(vector_8.m256i_u64[1], wide_15) ^ JOIN128(vector_5.m256i_u64[1], wide_9);
            *(uint128 *)((char *)&aes_decrypt_table_c + value_6 + 16) =
                JOIN128(vector_8.m256i_u64[3], wide_16) ^ JOIN128(vector_5.m256i_u64[3], wide_10);
            *(uint128 *)((char *)&aes_decrypt_table_d + value_6) =
                JOIN128(vector_7.m256i_u64[1], wide_13) ^ JOIN128(vector_3.m256i_u64[1], wide_5) ^ JOIN128(vector_5.m256i_u64[1], wide_9);
            *(uint128 *)((char *)&aes_decrypt_table_d + value_6 + 16) =
                JOIN128(vector_7.m256i_u64[3], wide_14) ^ JOIN128(vector_3.m256i_u64[3], wide_6) ^ JOIN128(vector_5.m256i_u64[3], wide_10);
            value_6 += 32;
        } while (value_6 != 256);
        for (i = 1; i != 256; ++i)
            aes_inverse_sbox[(uint8)aes_sbox[i]] = i;
        airplay_or_streams_byte_54b1123 = 0;
        aes_sbox[0] = 99;
    }
    LOW8(current_aes_sbox) = 1;
    value_7 = 16;
    *pointer_1 = *pointer_2;
    do {
        value_9 = *(uint32 *)((char *)pointer_1 + value_7 - 4);
        value_10 = BYTE3(value_9);
        value_11 = HIGH16(*(uint32 *)((char *)pointer_1 + value_7 - 4));
        value_12 = *(uint32 *)((char *)pointer_1 + value_7 - 4) >> 8;
        if ((value_7 & 0xC) == 0) {
            value_13 = (uint8)value_9;
            value_9 = (uint8)aes_sbox[BYTE1(*(uint32 *)((char *)pointer_1 + value_7 - 4))];
            value_12 = (uint8)aes_sbox[(uint8)BYTE2(*(uint32 *)((char *)pointer_1 + value_7 - 4))];
            value_11 = (uint8)aes_sbox[value_10];
            value_10 = (uint8)aes_sbox[value_13];
            value_1 = (uint32)(2 * (uint32)current_aes_sbox);
            LOW8(value_9) = (uint8)current_aes_sbox ^ value_9;
            LOW8(current_aes_sbox) = (2 * (uint8)current_aes_sbox) ^ ((char)current_aes_sbox >> 7) & 0x1B;
        }
        value_8 = value_7 < 0xAC;
        *(uint32 *)((char *)pointer_1 + value_7) =
            *(uint32 *)((char *)pointer_1 + value_7 - 16) ^
            v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint32)value_9, *(Vec128 *)(&value_1 - 1), 1), *(Vec128 *)&value_11, 2),
                     *(Vec128 *)&value_10, 3)
                .m128i_u32[0];
        value_7 += 4LL;
    } while (value_8);
    return (char)current_aes_sbox;
}

// Decrypts whole 16 byte blocks in place in CBC mode.
vec_f4 aes_cbc_decrypt(uint8 *pointer_1, Vec128 *pointer_2, vec_f4 result_in, int64 rdx0, uint64 arg_1) {
    Vec128 result = {.f4 = result_in};
    Vec128 vector_1;
    int16 value_1; // fps OVERLAPPED
    int64 value_2;
    Vec128 vector_2;
    Vec128 vector_3;
    Vec128 vector_4;
    uint8 value_3;
    uint8 value_4;
    uint8 value_5;
    uint8 value_6;
    uint8 value_7;
    uint8 value_8;
    uint8 value_9;
    uint8 value_10;
    int64 value_11; // rdi OVERLAPPED
    uint8 value_12;
    uint8 value_13;
    int64 value_14;
    int64 value_15; // r12 OVERLAPPED
    int64 value_16; // r14 OVERLAPPED
    int64 value_17; // r15 OVERLAPPED
    uint8 value_18;
    int64 value_19; // r8 OVERLAPPED
    int64 value_20; // r11 OVERLAPPED
    uint8 value_21;
    uint8 value_22;
    uint8 value_23;
    uint8 value_24;
    Vec128 vector_5; // rcx OVERLAPPED
    uint8 value_25;
    int64 value_26; // rbp OVERLAPPED
    uint8 value_27;
    uint8 value_28;
    int64 value_29;
    char value_30;
    int64 value_31;
    uint8 value_32;
    uint8 value_33;
    uint8 value_34;
    uint8 value_35;
    uint8 value_36;
    uint8 value_37;
    uint8 value_38;
    uint8 value_39;
    uint8 value_40;
    uint8 value_41;
    uint8 value_42;
    uint8 value_43;
    uint32 value_44;
    uint8 value_45;
    uint8 value_46;
    uint8 value_47;
    uint8 value_48;
    uint8 value_49;
    int64 value_50;
    uint8 value_51;
    uint8 value_52;
    uint8 value_53;
    uint8 value_54;
    uint8 value_55;
    int64 value_56;
    int64 value_57;

    vector_1.m128i_i64[1] = rdx0;
    if (arg_1 >= 0x10) {
        result = *pointer_2;
        vector_1.m128i_i64[0] = 16;
        value_50 = 0;
        do {
            value_57 = vector_1.m128i_i64[0];
            vector_4 = *(Vec128 *)(vector_1.m128i_i64[1] + value_50);
            value_3 = pointer_1[160] ^ vector_4.m128_i8[0];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50) = value_3;
            value_4 = pointer_1[161] ^ vector_4.m128_i8[1];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 1) = value_4;
            vector_1.m128i_i8[0] = pointer_1[162] ^ vector_4.m128_i8[2];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 2) = vector_1.m128i_i8[0];
            value_43 = vector_1.m128i_i8[0];
            vector_1.m128i_i8[0] = pointer_1[163] ^ vector_4.m128_i8[3];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 3) = vector_1.m128i_i8[0];
            value_53 = vector_1.m128i_i8[0];
            vector_1.m128i_i8[0] = pointer_1[164] ^ vector_4.m128_i8[4];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 4) = vector_1.m128i_i8[0];
            value_34 = vector_1.m128i_i8[0];
            vector_1.m128i_i8[0] = pointer_1[165] ^ vector_4.m128_i8[5];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 5) = vector_1.m128i_i8[0];
            value_41 = vector_1.m128i_i8[0];
            vector_1.m128i_i8[0] = pointer_1[166] ^ vector_4.m128_i8[6];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 6) = vector_1.m128i_i8[0];
            value_52 = vector_1.m128i_i8[0];
            vector_1.m128i_i8[0] = pointer_1[167] ^ vector_4.m128_i8[7];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 7) = vector_1.m128i_i8[0];
            value_51 = vector_1.m128i_i8[0];
            vector_1.m128i_i8[0] = pointer_1[168] ^ vector_4.m128_i8[8];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 8) = vector_1.m128i_i8[0];
            value_36 = vector_1.m128i_i8[0];
            vector_1.m128i_i8[0] = pointer_1[169] ^ vector_4.m128_i8[9];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 9) = vector_1.m128i_i8[0];
            value_39 = vector_1.m128i_i8[0];
            value_5 = pointer_1[170] ^ vector_4.m128_i8[10];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 10) = value_5;
            value_6 = pointer_1[171] ^ vector_4.m128_i8[11];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 11) = value_6;
            value_7 = pointer_1[172] ^ vector_4.m128_i8[12];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 12) = value_7;
            value_8 = pointer_1[173] ^ vector_4.m128_i8[13];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 13) = value_8;
            value_9 = pointer_1[174] ^ vector_4.m128_i8[14];
            *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 14) = value_9;
            value_10 = pointer_1[175] ^ vector_4.m128_i8[15];
            value_56 = 144;
            for (*(uint8 *)(vector_1.m128i_i64[1] + value_50 + 15) = value_10;;
                 *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 15) = value_10) {
                value_11 = (uint8)pointer_1[value_56];
                LOW8(value_11) = aes_inverse_sbox[value_3] ^ value_11;
                value_48 = aes_inverse_sbox[value_7];
                value_12 = aes_inverse_sbox[value_4];
                vector_1.m128i_i64[0] = aes_inverse_sbox[value_8];
                value_45 = aes_inverse_sbox[value_41];
                vector_5.m128i_i64[0] = aes_inverse_sbox[value_39];
                value_16 = aes_inverse_sbox[value_5];
                value_19 = aes_inverse_sbox[value_9];
                value_37 = aes_inverse_sbox[value_36];
                value_13 = aes_inverse_sbox[value_43];
                value_46 = aes_inverse_sbox[value_52];
                value_17 = aes_inverse_sbox[value_51];
                value_14 = value_6;
                vector_5.m128i_i64[1] = value_10;
                value_20 = aes_inverse_sbox[value_14];
                value_26 = aes_inverse_sbox[value_53];
                value_15 = value_50;
                value_44 = aes_inverse_sbox[vector_5.m128i_i64[1]];
                vector_5.m128i_i8[8] = aes_inverse_sbox[value_34];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50) = value_11;
                vector_1.m128i_i8[0] ^= pointer_1[value_56 + 1];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 1) = vector_1.m128i_i8[0];
                LOW8(value_16) = pointer_1[value_56 + 2] ^ value_16;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 2) = value_16;
                LOW8(value_17) = pointer_1[value_56 + 3] ^ value_17;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 3) = value_17;
                vector_5.m128i_i8[8] ^= pointer_1[value_56 + 4];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 4) = vector_5.m128i_i8[8];
                value_35 = vector_5.m128i_u8[8];
                vector_5.m128i_i64[1] = value_44;
                value_18 = pointer_1[value_56 + 5] ^ value_12;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 5) = value_18;
                value_42 = value_18;
                LOW8(value_19) = pointer_1[value_56 + 6] ^ value_19;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 6) = value_19;
                LOW8(value_20) = pointer_1[value_56 + 7] ^ value_20;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 7) = value_20;
                value_21 = pointer_1[value_56 + 8] ^ value_37;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 8) = value_21;
                value_38 = value_21;
                value_22 = pointer_1[value_56 + 9] ^ value_45;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 9) = value_22;
                value_23 = pointer_1[value_56 + 10] ^ value_13;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 10) = value_23;
                value_40 = value_23;
                vector_5.m128i_i8[8] = pointer_1[value_56 + 11] ^ value_44;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 11) = vector_5.m128i_i8[8];
                value_24 = pointer_1[value_56 + 12] ^ value_48;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 12) = value_24;
                value_49 = value_24;
                vector_5.m128i_i8[0] ^= pointer_1[value_56 + 13];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 13) = vector_5.m128i_i8[0];
                value_25 = pointer_1[value_56 + 14] ^ value_46;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 14) = value_25;
                value_47 = value_25;
                LOW8(value_26) = pointer_1[value_56 + 15] ^ value_26;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 15) = value_26;
                if (!value_56)
                    break;
                value_54 = vector_5.m128i_i8[0];
                value_56 -= 16;
                value_27 = aes_decrypt_table_a[(uint8)value_17] ^ aes_decrypt_table_c[(uint8)value_16] ^
                           aes_decrypt_table_d[(uint8)value_11] ^ aes_decrypt_table_b[vector_1.m128i_u8[0]];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50) = value_27;
                value_55 = value_27;
                value_28 = aes_decrypt_table_c[(uint8)value_17] ^ aes_decrypt_table_b[(uint8)value_16] ^
                           aes_decrypt_table_a[(uint8)value_11] ^ aes_decrypt_table_d[vector_1.m128i_u8[0]];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 1) = value_28;
                vector_5.m128i_i8[0] = aes_decrypt_table_b[(uint8)value_17] ^ aes_decrypt_table_d[(uint8)value_16] ^
                                       aes_decrypt_table_c[(uint8)value_11] ^ aes_decrypt_table_a[vector_1.m128i_u8[0]];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 2) = vector_5.m128i_i8[0];
                value_43 = vector_5.m128i_i8[0];
                value_29 = value_42;
                vector_1.m128i_i8[0] = aes_decrypt_table_d[(uint8)value_17] ^ aes_decrypt_table_a[(uint8)value_16] ^
                                       aes_decrypt_table_b[(uint8)value_11] ^ aes_decrypt_table_c[vector_1.m128i_u8[0]];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 3) = vector_1.m128i_i8[0];
                value_53 = vector_1.m128i_i8[0];
                vector_1.m128i_i64[0] = value_35;
                vector_5.m128i_i8[0] = aes_decrypt_table_a[(uint8)value_20] ^ aes_decrypt_table_c[(uint8)value_19] ^
                                       aes_decrypt_table_d[value_35] ^ aes_decrypt_table_b[value_42];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 4) = vector_5.m128i_i8[0];
                value_34 = vector_5.m128i_i8[0];
                vector_5.m128i_i8[0] = aes_decrypt_table_c[(uint8)value_20] ^ aes_decrypt_table_b[(uint8)value_19] ^
                                       aes_decrypt_table_a[vector_1.m128i_i64[0]] ^ aes_decrypt_table_d[value_42];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 5) = vector_5.m128i_i8[0];
                value_41 = vector_5.m128i_i8[0];
                vector_5.m128i_i8[0] = aes_decrypt_table_b[(uint8)value_20] ^ aes_decrypt_table_d[(uint8)value_19] ^
                                       aes_decrypt_table_c[vector_1.m128i_i64[0]] ^ aes_decrypt_table_a[value_29];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 6) = vector_5.m128i_i8[0];
                value_52 = vector_5.m128i_i8[0];
                value_30 = aes_decrypt_table_b[vector_1.m128i_i64[0]] ^ aes_decrypt_table_c[value_29];
                vector_1.m128i_i64[0] = value_38;
                value_31 = value_40;
                value_51 = aes_decrypt_table_d[(uint8)value_20] ^ aes_decrypt_table_a[(uint8)value_19] ^ value_30;
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 7) = value_51;
                value_32 = aes_decrypt_table_a[vector_5.m128i_u8[8]] ^ aes_decrypt_table_c[value_40] ^ aes_decrypt_table_d[value_38] ^
                           aes_decrypt_table_b[value_22];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 8) = value_32;
                value_36 = value_32;
                value_33 = aes_decrypt_table_c[vector_5.m128i_u8[8]] ^ aes_decrypt_table_b[value_40] ^
                           aes_decrypt_table_a[vector_1.m128i_i64[0]] ^ aes_decrypt_table_d[value_22];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 9) = value_33;
                value_39 = value_33;
                value_5 = aes_decrypt_table_b[vector_5.m128i_u8[8]] ^ aes_decrypt_table_d[value_31] ^
                          aes_decrypt_table_c[vector_1.m128i_i64[0]] ^ aes_decrypt_table_a[value_22];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 10) = value_5;
                value_6 = aes_decrypt_table_d[vector_5.m128i_u8[8]] ^ aes_decrypt_table_a[value_31] ^
                          aes_decrypt_table_b[vector_1.m128i_i64[0]] ^ aes_decrypt_table_c[value_22];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 11) = value_6;
                value_7 = aes_decrypt_table_a[(uint8)value_26] ^ aes_decrypt_table_c[value_47] ^ aes_decrypt_table_d[value_49] ^
                          aes_decrypt_table_b[value_54];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 12) = value_7;
                value_8 = aes_decrypt_table_c[(uint8)value_26] ^ aes_decrypt_table_b[value_47] ^ aes_decrypt_table_a[value_49] ^
                          aes_decrypt_table_d[value_54];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 13) = value_8;
                value_9 = aes_decrypt_table_b[(uint8)value_26] ^ aes_decrypt_table_d[value_47] ^ aes_decrypt_table_c[value_49] ^
                          aes_decrypt_table_a[value_54];
                *(uint8 *)(vector_1.m128i_i64[1] + value_50 + 14) = value_9;
                value_3 = value_55;
                value_10 = aes_decrypt_table_d[(uint8)value_26] ^ aes_decrypt_table_a[value_47] ^ aes_decrypt_table_b[value_49] ^
                           aes_decrypt_table_c[value_54];
                value_4 = value_28;
            }
            value_2 = value_57;
            vector_2 = v_pinsrb((Vec128)(uint32)value_11, vector_1, 1);
            vector_1.m128i_i64[0] = value_50;
            value_50 = value_57;
            vector_3 = v_pinsrb(
                v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(vector_2, *(Vec128 *)&value_16, 2),
                                                                                        *(Vec128 *)(&value_1 - 4), 3),
                                                                               (Vec128)value_35, 4),
                                                                      (Vec128)value_42, 5),
                                                             *(Vec128 *)&value_19, 6),
                                                    *(Vec128 *)&value_20, 7),
                                           (Vec128)value_38, 8),
                                  (Vec128)value_22, 9),
                         (Vec128)value_40, 10),
                *(Vec128 *)((char *)&vector_5 + 8), 11);
            *(uint128 *)(vector_1.m128i_i64[1] + vector_1.m128i_i64[0]) =
                *(uint128 *)&PUT_DOWN(
                    v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(vector_3, (Vec128)value_49, 12), vector_5, 13), (Vec128)value_25, 14),
                             *(Vec128 *)&value_26, 15)) ^
                *(uint128 *)&result;
            vector_1.m128i_i64[0] = value_57 + 16;
            result = vector_4;
        } while (value_57 + 16 <= arg_1);
    }
    return AS(vec_f4, result);
}

// Raises a big number to a power modulo another. Careful: this C does not know where the original gets xmm4_8,
// xmm5_8 from; the ELF uses the exact code.
int64 rsa_mod_exp(void *pointer_1, uint32 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    int value_1, value_4, value_5, value_11, value_19, value_24, value_25, value_26, value_31;
    int64 value_2, value_3, value_7, value_8, value_9, value_10, value_12, value_16, value_21, value_27, value_28, value_29, value_30;
    uint64 value_6, value_17, value_18;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec256 vector_15, vector_16, vector_17, vector_18;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9;
    float amount_1;
    uint32 value_13, value_20, value_22, value_23;
    bool value_14, value_15;
    double amount_2, amount_3, amount_4, amount_5, amount_6, amount_7;
    Vec256 vector_19, vector_20, vector_21, vector_22, vector_23, vector_24, vector_25, vector_26, src, vector_27, vector_28, vector_29,
        vector_30, vector_31;
    Vec256 vector_32, vector_33;
    uint8 buffer_1[256];
    uint32 s[132];
    uint32 dest[68];
    void *pointer_2;

    // Never set in the original either: leftovers of the registers.
    amount_2 = 0;
    amount_3 = 0;
    amount_4 = 0;
    amount_5 = 0;
    amount_6 = 0;
    amount_7 = 0;
    value_1 = *(uint32 *)arg_4;
    value_27 = arg_2;
    value_28 = *(uint64 *)&arg_1;
    pointer_2 = pointer_1;
    value_2 = (uint32)arg_5;
    value_31 = arg_3;
    memset(&vector_19, 0, sizeof(vector_19));
    memset(&vector_26, 0, sizeof(vector_26));
    memset(&vector_25, 0, sizeof(vector_25));
    memset(&vector_24, 0, sizeof(vector_24));
    memset(&vector_23, 0, sizeof(vector_23));
    memset(&vector_22, 0, sizeof(vector_22));
    memset(&vector_21, 0, sizeof(vector_21));
    memset(&vector_20, 0, sizeof(vector_20));
    LOW32(vector_19.m256_f32[0]) = 1;
    memset(s, 0, 0x204u);
    value_26 = 0;
    s[(uint32)(2 * value_2)] = 1;
    memset(&vector_33, 0, sizeof(vector_33));
    memset(&vector_32, 0, sizeof(vector_32));
    memset(&vector_31, 0, sizeof(vector_31));
    memset(&vector_30, 0, sizeof(vector_30));
    memset(&vector_29, 0, sizeof(vector_29));
    memset(&vector_28, 0, sizeof(vector_28));
    memset(&vector_27, 0, sizeof(vector_27));
    memset(&src, 0, sizeof(src));
    memset((char *)dest + (uint32)(4 * value_2), 0, 260LL - (uint32)(4 * value_2));
    value_30 = arg_4;
    memcpy(dest, (void *)arg_4, (uint32)(4 * value_2));
    value_3 = (uint32)(value_2 + 1);
    value_29 = value_2;
    value_4 = ((uint32)value_2 << 6) | 0x20;
    do {
        value_5 = value_4;
        value_6 = 0;
        *(uint128 *)vector_1.m256i_i8 = 0u;
        vector_1.m256i_i64[2] = 0;
        vector_1.m256i_i64[3] = 0;
        do {
            vector_2 = *(Vec256 *)((char *)&src + value_6);
            vector_3 = *(Vec256 *)((char *)&vector_27 + value_6);
            vector_4 = *(Vec256 *)((char *)&vector_28 + value_6);
            vector_5 = *(Vec256 *)((char *)&vector_29 + value_6);
            vector_6 = v256_psrld(vector_2, 31);
            vector_7 = v256_perm2i128(vector_1, vector_6, 33);
            vector_1 = v256_psrld(vector_5, 31);
            wide_1 = *(uint128 *)vector_1.m256i_i8;
            vector_8 = v256_palignr(vector_6, vector_7, 12);
            vector_9 = v256_perm2i128(vector_2, vector_3, 33);
            vector_10 = v256_paddd(vector_2, vector_2);
            *(uint64 *)&wide_2 = vector_10.m256i_i64[0] | vector_8.m256i_i64[0];
            *((uint64 *)&wide_2 + 1) = vector_10.m256i_i64[1] | vector_8.m256i_i64[1];
            *(uint64 *)&wide_3 = vector_10.m256i_i64[2] | vector_8.m256i_i64[2];
            *((uint64 *)&wide_3 + 1) = vector_10.m256i_i64[3] | vector_8.m256i_i64[3];
            value_7 = vector_10.m256i_i64[0] | vector_8.m256i_i64[0];
            *(uint128 *)&src.m256_f32[value_6 / 4] = wide_2;
            *(uint128 *)&src.m256_f32[value_6 / 4 + 4] = wide_3;
            vector_11 = v256_palignr(v256_psrld(vector_3, 31), v256_psrld(vector_9, 31), 12);
            vector_12 = v256_perm2i128(vector_3, vector_4, 33);
            vector_13 = v256_paddd(vector_3, vector_3);
            *(uint64 *)&wide_4 = vector_13.m256i_i64[0] | vector_11.m256i_i64[0];
            *((uint64 *)&wide_4 + 1) = vector_13.m256i_i64[1] | vector_11.m256i_i64[1];
            *(uint64 *)&wide_5 = vector_13.m256i_i64[2] | vector_11.m256i_i64[2];
            *((uint64 *)&wide_5 + 1) = vector_13.m256i_i64[3] | vector_11.m256i_i64[3];
            value_8 = vector_13.m256i_i64[0] | vector_11.m256i_i64[0];
            *(uint128 *)&vector_27.m256_f32[value_6 / 4] = wide_4;
            *(uint128 *)&vector_27.m256_f32[value_6 / 4 + 4] = wide_5;
            vector_14 = v256_palignr(v256_psrld(vector_4, 31), v256_psrld(vector_12, 31), 12);
            vector_15 = v256_perm2i128(vector_4, vector_5, 33);
            vector_16 = v256_paddd(vector_4, vector_4);
            vector_17 = v256_paddd(vector_5, vector_5);
            *(uint64 *)&wide_6 = vector_16.m256i_i64[0] | vector_14.m256i_i64[0];
            *((uint64 *)&wide_6 + 1) = vector_16.m256i_i64[1] | vector_14.m256i_i64[1];
            *(uint64 *)&wide_7 = vector_16.m256i_i64[2] | vector_14.m256i_i64[2];
            *((uint64 *)&wide_7 + 1) = vector_16.m256i_i64[3] | vector_14.m256i_i64[3];
            value_9 = vector_16.m256i_i64[0] | vector_14.m256i_i64[0];
            *(uint128 *)&vector_28.m256_f32[value_6 / 4] = wide_6;
            *(uint128 *)&vector_28.m256_f32[value_6 / 4 + 4] = wide_7;
            vector_18 = v256_palignr(vector_1, v256_psrld(vector_15, 31), 12);
            *(uint64 *)&wide_8 = vector_18.m256i_i64[0] | vector_17.m256i_i64[0];
            *((uint64 *)&wide_8 + 1) = vector_18.m256i_i64[1] | vector_17.m256i_i64[1];
            *(uint64 *)&wide_9 = vector_18.m256i_i64[2] | vector_17.m256i_i64[2];
            *((uint64 *)&wide_9 + 1) = vector_18.m256i_i64[3] | vector_17.m256i_i64[3];
            *(uint128 *)&vector_29.m256_f32[value_6 / 4] = wide_8;
            *(uint128 *)&vector_29.m256_f32[value_6 / 4 + 4] = wide_9;
            value_6 += 128LL;
        } while ((uint64)((uint32)value_3 >> 5) << 7 != value_6);
        if ((((uint8)value_2 + 1) & 0xE0) != (uint32)value_3) {
            wide_1 = *(uint128 *)&vector_1.m256i_u64[2];
            value_10 = (uint8)(value_2 + 1) & 0xE0;
            value_11 = HIGH32(wide_1);
            do {
                amount_1 = src.m256_f32[value_10];
                LOW32(src.m256_f32[value_10++]) = value_11 + 2 * LOW32(amount_1);
                value_11 = LOW32(amount_1) >> 31;
            } while (value_3 != value_10);
        }
        value_4 = value_5 - 1;
        LOW32(src.m256_f32[0]) |= (s[(uint32)(value_5 - 1) >> 5] >> (value_5 - 1)) & 1;
        value_12 = (uint32)(value_2 + 1);
        while (value_12 > 0) {
            value_13 = s[value_12 + 131];
            value_14 = LOW32(vector_26.m256_f32[value_12 + 7]) == value_13;
            value_15 = LOW32(vector_26.m256_f32[value_12-- + 7]) <= value_13;
            if (!value_14) {
                if (value_15)
                    goto LABEL_2;
                break;
            }
        }
        value_16 = 0;
        value_17 = 0;
        do {
            value_18 = LOW32(src.m256_f32[value_16]) - (value_17 + (uint32)dest[value_16]);
            LOW32(src.m256_f32[value_16]) = value_18;
            value_17 = value_18 >> 63;
            ++value_16;
        } while (value_3 != value_16);
    LABEL_2:;
    } while (value_5 > 1);
    value_19 = value_1 * (2 - value_1 * value_1) * (2 - value_1 * value_1 * (2 - value_1 * value_1)) *
               (2 - value_1 * value_1 * (2 - value_1 * value_1) * (2 - value_1 * value_1 * (2 - value_1 * value_1)));
    value_20 = value_19 * (value_19 * value_1 - 2);
    memcpy(buffer_1, &src, (uint32)(4 * value_2));
    value_21 = value_30;
    value_22 = value_29;
    ((void *(*)())rsa_montgomery_multiply)(&src, value_28, buffer_1, value_30, value_20, (uint32)value_29, *(double *)&wide_1,
                                           *(double *)&value_7, *(double *)&value_8, *(double *)&value_9, amount_2, amount_3,
                                           *(double *)vector_11.m256i_i64, *(double *)vector_14.m256i_i64);
    ((void *(*)())rsa_montgomery_multiply)(dest, &vector_19, buffer_1, value_21, value_20, value_22, *(double *)&wide_1,
                                           *(double *)&value_7, *(double *)&value_8, *(double *)&value_9, amount_4, amount_5,
                                           *(double *)vector_11.m256i_i64, *(double *)vector_14.m256i_i64);
    value_31 *= 8;
    value_23 = 0;
    value_24 = 0;
    do {
        value_25 = *(uint8 *)(value_27 + (value_23 >> 3));
        if (value_24)
            ((void *(*)())rsa_montgomery_multiply)(dest, dest, dest, value_30, value_20, value_29, *(double *)&wide_1, *(double *)&value_7,
                                                   *(double *)&value_8, *(double *)&value_9, amount_6, amount_7,
                                                   *(double *)vector_11.m256i_i64, *(double *)vector_14.m256i_i64);
        if (_bittest(&value_25, ~(uint8)value_23 & 7)) {
            ((void *(*)())rsa_montgomery_multiply)(dest, dest, &src, value_30, value_20, value_29, *(double *)&wide_1, *(double *)&value_7,
                                                   *(double *)&value_8, *(double *)&value_9, amount_6, amount_7,
                                                   *(double *)vector_11.m256i_i64, *(double *)vector_14.m256i_i64);
            value_24 = 1;
        }
        ++value_23;
    } while (value_31 != value_23);
    return ((void *(*)())rsa_montgomery_multiply)(pointer_2, dest, &vector_19, value_30, value_20, value_29, *(double *)&wide_1,
                                                  *(double *)&value_7, *(double *)&value_8, *(double *)&value_9, amount_6, amount_7,
                                                  *(double *)vector_11.m256i_i64, *(double *)vector_14.m256i_i64);
}

// Pads a short message and applies the RSA private key.
int64 rsa_sign_pkcs1(const void *pointer_1, uint32 arg_1, int64 arg_2) {
    int64 result;
    uint16 buffer_1[148];

    result = 0xFFFFFFFFLL;
    if (arg_1 <= 0xF5) {
        if (is_airport_key_loaded) {
            buffer_1[0] = 256;
            memset(&buffer_1[1], 255, 253 - arg_1);
            ((uint8 *)&buffer_1[127] - arg_1)[1] = 0;
            memcpy((char *)&buffer_1[128] - arg_1, pointer_1, arg_1);
            rsa_private_operation(buffer_1, arg_2);
            return 0;
        }
    }
    return result;
}

// Applies the RSA private key to one 256 byte block.
int64 rsa_private_operation(int64 arg_1, int64 arg_2) {
    int value_1, value_3, value_5, value_6, value_55, value_56;
    int64 value_2, value_9, value_12, value_17, value_19, value_24, value_26, value_30, value_31, value_32, value_35, value_36, value_37,
        value_42;
    int64 value_44, value_47, value_48, value_49, value_52, result;
    char value_4;
    uint32 value_7, value_8, value_15, value_16, value_22, value_23, value_40, value_41;
    Vec256 vector_1, vector_14, vector_27, vector_40, vector_61, vector_62, vector_63, vector_64, vector_65, vector_66, vector_67,
        vector_68, vector_69, vector_70;
    Vec256 vector_71, vector_72, vector_73, vector_74, vector_75, vector_76, vector_77, vector_78, vector_79, vector_80, vector_81,
        vector_82, vector_83, vector_84;
    Vec256 vector_85, vector_86, vector_87, vector_88, vector_89, vector_90, vector_91, vector_92, vector_93, vector_94, vector_95;
    Vec256 vector_96, vector_97, vector_98, vector_99, vector_100, vector_101, current_rsa_private_prime_p, vector_102, vector_103,
        vector_104, vector_105, vector_106, vector_107, vector_108;
    Vec256 vector_109, vector_110, vector_111, vector_112, vector_113, vector_114, vector_115, vector_116;
    Vec256 vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12, vector_13,
        vector_15, vector_16;
    Vec256 vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23, vector_24, vector_25, vector_26, vector_28,
        vector_29, vector_30, vector_31;
    Vec256 vector_32, vector_33, vector_34, vector_35, vector_36, vector_37, vector_38, vector_39, vector_41, vector_42, vector_43,
        vector_44, vector_45, vector_46;
    Vec256 vector_47, vector_48, vector_49, vector_50, vector_51, vector_52;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_29, wide_30, wide_31, wide_32, wide_33, wide_34, wide_35, wide_36, wide_37;
    float amount_1, amount_2, amount_3, amount_4;
    bool value_10, value_11, value_18, value_25, value_43;
    uint64 value_13, value_14, value_20, value_21, value_27, value_28, value_29, value_33, value_34, value_38, value_39, value_45, value_46,
        value_50;
    uint64 value_51, value_53, value_54;
    Vec128 vector_53, vector_54, vector_55, vector_56, vector_57, vector_58, vector_59, vector_60;
    uint8 *pointer_1;
    Vec256 *pointer_2;
    Vec256 *pointer_3;
    int32 *pointer_4;
    uint32 buffer_1[32];

    pointer_1 = (uint8 *)(arg_1 + 255);
    value_1 = 0;
    value_2 = 0;
    memset(&vector_97, 0, sizeof(vector_97));
    memset(&vector_96, 0, sizeof(vector_96));
    memset(&vector_95, 0, sizeof(vector_95));
    memset(&vector_94, 0, sizeof(vector_94));
    memset(&vector_93, 0, sizeof(vector_93));
    memset(&vector_92, 0, sizeof(vector_92));
    memset(&vector_91, 0, sizeof(vector_91));
    memset(&vector_90, 0, sizeof(vector_90));
    memset(&vector_73, 0, sizeof(vector_73));
    memset(&vector_74, 0, sizeof(vector_74));
    memset(&vector_75, 0, sizeof(vector_75));
    memset(&vector_76, 0, sizeof(vector_76));
    memset(&vector_77, 0, sizeof(vector_77));
    memset(&vector_78, 0, sizeof(vector_78));
    memset(&vector_79, 0, sizeof(vector_79));
    memset(&vector_80, 0, sizeof(vector_80));
    do {
        value_3 = *pointer_1;
        value_4 = value_1;
        value_1 += 8;
        --pointer_1;
        value_5 = value_3 << (value_4 & 0x18);
        value_6 = value_2++;
        *(uint32 *)((char *)vector_73.m256_f32 + (value_6 & 0xFFFFFFFC)) |= value_5;
    } while (value_2 != 256);
    value_55 = 0;
    value_7 = 2048;
    value_56 = 0;
    memset(&vector_108, 0, sizeof(vector_108));
    memset(&vector_107, 0, sizeof(vector_107));
    memset(&vector_106, 0, sizeof(vector_106));
    memset(&vector_105, 0, sizeof(vector_105));
    memset(&vector_116, 0, sizeof(vector_116));
    memset(&vector_115, 0, sizeof(vector_115));
    memset(&vector_114, 0, sizeof(vector_114));
    memset(&vector_113, 0, sizeof(vector_113));
    memset(&vector_112, 0, sizeof(vector_112));
    memset(&vector_111, 0, sizeof(vector_111));
    memset(&vector_110, 0, sizeof(vector_110));
    memset(&vector_109, 0, sizeof(vector_109));
    current_rsa_private_prime_p = rsa_private_prime_p;
    vector_102 = airplay_or_streams_block_54b0530;
    vector_103 = airplay_or_streams_block_54b0550;
    vector_104 = airplay_or_streams_block_54b0570;
    do {
        vector_1 = vector_109;
        value_8 = value_7;
        vector_2 = v256_psrld((Vec256)vector_112, 31);
        vector_3 =
            v256_palignr(v256_psrld((Vec256)vector_1, 31), v256_psrld(v256_perm2i128((Vec256)vector_1, (Vec256)vector_1, 10), 31), 12);
        vector_4 = v256_perm2i128((Vec256)vector_109, (Vec256)vector_110, 33);
        vector_5 = v256_paddd((Vec256)vector_1, (Vec256)vector_1);
        *(uint64 *)&wide_1 = vector_5.m256i_i64[0] | vector_3.m256i_i64[0];
        *((uint64 *)&wide_1 + 1) = vector_5.m256i_i64[1] | vector_3.m256i_i64[1];
        *(uint64 *)&wide_2 = vector_5.m256i_i64[2] | vector_3.m256i_i64[2];
        *((uint64 *)&wide_2 + 1) = vector_5.m256i_i64[3] | vector_3.m256i_i64[3];
        *(uint128 *)vector_109.m256_f32 = wide_1;
        *(uint128 *)&vector_109.m256_f32[4] = wide_2;
        wide_3 = *(uint128 *)&vector_2.m256i_u64[2];
        vector_6 = v256_palignr(v256_psrld((Vec256)vector_110, 31), v256_psrld(vector_4, 31), 12);
        vector_7 = v256_perm2i128((Vec256)vector_110, (Vec256)vector_111, 33);
        vector_8 = v256_paddd((Vec256)vector_110, (Vec256)vector_110);
        *(uint64 *)&wide_4 = vector_8.m256i_i64[0] | vector_6.m256i_i64[0];
        *((uint64 *)&wide_4 + 1) = vector_8.m256i_i64[1] | vector_6.m256i_i64[1];
        *(uint64 *)&wide_5 = vector_8.m256i_i64[2] | vector_6.m256i_i64[2];
        *((uint64 *)&wide_5 + 1) = vector_8.m256i_i64[3] | vector_6.m256i_i64[3];
        *(uint128 *)vector_110.m256_f32 = wide_4;
        *(uint128 *)&vector_110.m256_f32[4] = wide_5;
        vector_9 = v256_palignr(v256_psrld((Vec256)vector_111, 31), v256_psrld(vector_7, 31), 12);
        vector_10 = v256_perm2i128((Vec256)vector_111, (Vec256)vector_112, 33);
        vector_11 = v256_paddd((Vec256)vector_111, (Vec256)vector_111);
        vector_12 = v256_paddd((Vec256)vector_112, (Vec256)vector_112);
        *(uint64 *)&wide_6 = vector_11.m256i_i64[0] | vector_9.m256i_i64[0];
        *((uint64 *)&wide_6 + 1) = vector_11.m256i_i64[1] | vector_9.m256i_i64[1];
        *(uint64 *)&wide_7 = vector_11.m256i_i64[2] | vector_9.m256i_i64[2];
        *((uint64 *)&wide_7 + 1) = vector_11.m256i_i64[3] | vector_9.m256i_i64[3];
        *(uint128 *)vector_111.m256_f32 = wide_6;
        *(uint128 *)&vector_111.m256_f32[4] = wide_7;
        vector_13 = v256_palignr(vector_2, v256_psrld(vector_10, 31), 12);
        *(uint64 *)&wide_8 = vector_13.m256i_i64[0] | vector_12.m256i_i64[0];
        *((uint64 *)&wide_8 + 1) = vector_13.m256i_i64[1] | vector_12.m256i_i64[1];
        *(uint64 *)&wide_9 = vector_13.m256i_i64[2] | vector_12.m256i_i64[2];
        *((uint64 *)&wide_9 + 1) = vector_13.m256i_i64[3] | vector_12.m256i_i64[3];
        *(uint128 *)vector_112.m256_f32 = wide_8;
        *(uint128 *)&vector_112.m256_f32[4] = wide_9;
        LOW32(vector_113.m256_f32[0]) = HIGH32(wide_3) + 2 * LOW32(vector_113.m256_f32[0]);
        --value_7;
        LOW32(vector_109.m256_f32[0]) =
            (LOW32(vector_73.m256_f32[value_7 >> 5]) >> value_7) & 1 | vector_5.m256i_i32[0] | vector_3.m256i_i32[0];
        value_9 = 32;
        while (value_9 != -1) {
            amount_1 = current_rsa_private_prime_p.m256_f32[value_9];
            value_10 = LOW32(vector_109.m256_f32[value_9]) == LOW32(amount_1);
            value_11 = LOW32(vector_109.m256_f32[value_9--]) <= LOW32(amount_1);
            if (!value_10) {
                if (value_11)
                    goto LABEL_4;
                break;
            }
        }
        value_12 = 0;
        value_13 = 0;
        do {
            value_14 = LOW32(vector_109.m256_f32[value_12]) - (value_13 + LOW32(current_rsa_private_prime_p.m256_f32[value_12]));
            LOW32(vector_109.m256_f32[value_12]) = value_14;
            value_13 = value_14 >> 63;
            ++value_12;
        } while (value_12 != 33);
    LABEL_4:;
    } while (value_8 > 1);
    value_55 = 0;
    value_15 = 2048;
    value_56 = 0;
    vector_63 = vector_111;
    vector_62 = vector_110;
    vector_61 = vector_109;
    vector_64 = vector_112;
    memset(&vector_108, 0, sizeof(vector_108));
    memset(&vector_107, 0, sizeof(vector_107));
    memset(&vector_106, 0, sizeof(vector_106));
    memset(&vector_105, 0, sizeof(vector_105));
    memset(&vector_116, 0, sizeof(vector_116));
    memset(&vector_115, 0, sizeof(vector_115));
    memset(&vector_114, 0, sizeof(vector_114));
    memset(&vector_113, 0, sizeof(vector_113));
    memset(&vector_112, 0, sizeof(vector_112));
    memset(&vector_111, 0, sizeof(vector_111));
    memset(&vector_110, 0, sizeof(vector_110));
    memset(&vector_109, 0, sizeof(vector_109));
    current_rsa_private_prime_p = rsa_private_prime_q;
    vector_102 = airplay_or_streams_block_54b05b0;
    vector_103 = airplay_or_streams_block_54b05d0;
    vector_104 = airplay_or_streams_block_54b05f0;
    do {
        vector_14 = vector_109;
        value_16 = value_15;
        vector_15 = v256_psrld((Vec256)vector_112, 31);
        vector_16 =
            v256_palignr(v256_psrld((Vec256)vector_14, 31), v256_psrld(v256_perm2i128((Vec256)vector_14, (Vec256)vector_14, 10), 31), 12);
        vector_17 = v256_perm2i128((Vec256)vector_109, (Vec256)vector_110, 33);
        vector_18 = v256_paddd((Vec256)vector_14, (Vec256)vector_14);
        *(uint64 *)&wide_10 = vector_18.m256i_i64[0] | vector_16.m256i_i64[0];
        *((uint64 *)&wide_10 + 1) = vector_18.m256i_i64[1] | vector_16.m256i_i64[1];
        *(uint64 *)&wide_11 = vector_18.m256i_i64[2] | vector_16.m256i_i64[2];
        *((uint64 *)&wide_11 + 1) = vector_18.m256i_i64[3] | vector_16.m256i_i64[3];
        *(uint128 *)vector_109.m256_f32 = wide_10;
        *(uint128 *)&vector_109.m256_f32[4] = wide_11;
        wide_12 = *(uint128 *)&vector_15.m256i_u64[2];
        vector_19 = v256_palignr(v256_psrld((Vec256)vector_110, 31), v256_psrld(vector_17, 31), 12);
        vector_20 = v256_perm2i128((Vec256)vector_110, (Vec256)vector_111, 33);
        vector_21 = v256_paddd((Vec256)vector_110, (Vec256)vector_110);
        *(uint64 *)&wide_13 = vector_21.m256i_i64[0] | vector_19.m256i_i64[0];
        *((uint64 *)&wide_13 + 1) = vector_21.m256i_i64[1] | vector_19.m256i_i64[1];
        *(uint64 *)&wide_14 = vector_21.m256i_i64[2] | vector_19.m256i_i64[2];
        *((uint64 *)&wide_14 + 1) = vector_21.m256i_i64[3] | vector_19.m256i_i64[3];
        *(uint128 *)vector_110.m256_f32 = wide_13;
        *(uint128 *)&vector_110.m256_f32[4] = wide_14;
        vector_22 = v256_palignr(v256_psrld((Vec256)vector_111, 31), v256_psrld(vector_20, 31), 12);
        vector_23 = v256_perm2i128((Vec256)vector_111, (Vec256)vector_112, 33);
        vector_24 = v256_paddd((Vec256)vector_111, (Vec256)vector_111);
        vector_25 = v256_paddd((Vec256)vector_112, (Vec256)vector_112);
        *(uint64 *)&wide_15 = vector_24.m256i_i64[0] | vector_22.m256i_i64[0];
        *((uint64 *)&wide_15 + 1) = vector_24.m256i_i64[1] | vector_22.m256i_i64[1];
        *(uint64 *)&wide_16 = vector_24.m256i_i64[2] | vector_22.m256i_i64[2];
        *((uint64 *)&wide_16 + 1) = vector_24.m256i_i64[3] | vector_22.m256i_i64[3];
        *(uint128 *)vector_111.m256_f32 = wide_15;
        *(uint128 *)&vector_111.m256_f32[4] = wide_16;
        vector_26 = v256_palignr(vector_15, v256_psrld(vector_23, 31), 12);
        *(uint64 *)&wide_17 = vector_26.m256i_i64[0] | vector_25.m256i_i64[0];
        *((uint64 *)&wide_17 + 1) = vector_26.m256i_i64[1] | vector_25.m256i_i64[1];
        *(uint64 *)&wide_18 = vector_26.m256i_i64[2] | vector_25.m256i_i64[2];
        *((uint64 *)&wide_18 + 1) = vector_26.m256i_i64[3] | vector_25.m256i_i64[3];
        *(uint128 *)vector_112.m256_f32 = wide_17;
        *(uint128 *)&vector_112.m256_f32[4] = wide_18;
        LOW32(vector_113.m256_f32[0]) = HIGH32(wide_12) + 2 * LOW32(vector_113.m256_f32[0]);
        --value_15;
        LOW32(vector_109.m256_f32[0]) =
            (LOW32(vector_73.m256_f32[value_15 >> 5]) >> value_15) & 1 | vector_18.m256i_i32[0] | vector_16.m256i_i32[0];
        value_17 = 32;
        while (value_17 != -1) {
            amount_2 = current_rsa_private_prime_p.m256_f32[value_17];
            value_10 = LOW32(vector_109.m256_f32[value_17]) == LOW32(amount_2);
            value_18 = LOW32(vector_109.m256_f32[value_17--]) <= LOW32(amount_2);
            if (!value_10) {
                if (value_18)
                    goto LABEL_13;
                break;
            }
        }
        value_19 = 0;
        value_20 = 0;
        do {
            value_21 = LOW32(vector_109.m256_f32[value_19]) - (value_20 + LOW32(current_rsa_private_prime_p.m256_f32[value_19]));
            LOW32(vector_109.m256_f32[value_19]) = value_21;
            value_20 = value_21 >> 63;
            ++value_19;
        } while (value_19 != 33);
    LABEL_13:;
    } while (value_16 > 1);
    vector_68 = vector_112;
    vector_67 = vector_111;
    vector_66 = vector_110;
    vector_65 = vector_109;
    rsa_mod_exp(buffer_1, (uint32)&vector_61, &rsa_private_exponent_p, 128, &rsa_private_prime_p, 32);
    rsa_mod_exp(&vector_89, (uint32)&vector_65, &rsa_private_exponent_q, 128, &rsa_private_prime_q, 32);
    value_55 = 0;
    value_22 = 1024;
    value_56 = 0;
    memset(&vector_108, 0, sizeof(vector_108));
    memset(&vector_107, 0, sizeof(vector_107));
    memset(&vector_106, 0, sizeof(vector_106));
    memset(&vector_105, 0, sizeof(vector_105));
    memset(&vector_116, 0, sizeof(vector_116));
    memset(&vector_115, 0, sizeof(vector_115));
    memset(&vector_114, 0, sizeof(vector_114));
    memset(&vector_113, 0, sizeof(vector_113));
    memset(&vector_112, 0, sizeof(vector_112));
    memset(&vector_111, 0, sizeof(vector_111));
    memset(&vector_110, 0, sizeof(vector_110));
    memset(&vector_109, 0, sizeof(vector_109));
    current_rsa_private_prime_p = rsa_private_prime_p;
    vector_102 = airplay_or_streams_block_54b0530;
    vector_103 = airplay_or_streams_block_54b0550;
    vector_104 = airplay_or_streams_block_54b0570;
    do {
        vector_27 = vector_109;
        value_23 = value_22;
        vector_28 = v256_psrld((Vec256)vector_112, 31);
        vector_29 =
            v256_palignr(v256_psrld((Vec256)vector_27, 31), v256_psrld(v256_perm2i128((Vec256)vector_27, (Vec256)vector_27, 10), 31), 12);
        vector_30 = v256_perm2i128((Vec256)vector_109, (Vec256)vector_110, 33);
        vector_31 = v256_paddd((Vec256)vector_27, (Vec256)vector_27);
        *(uint64 *)&wide_19 = vector_31.m256i_i64[0] | vector_29.m256i_i64[0];
        *((uint64 *)&wide_19 + 1) = vector_31.m256i_i64[1] | vector_29.m256i_i64[1];
        *(uint64 *)&wide_20 = vector_31.m256i_i64[2] | vector_29.m256i_i64[2];
        *((uint64 *)&wide_20 + 1) = vector_31.m256i_i64[3] | vector_29.m256i_i64[3];
        *(uint128 *)vector_109.m256_f32 = wide_19;
        *(uint128 *)&vector_109.m256_f32[4] = wide_20;
        wide_21 = *(uint128 *)&vector_28.m256i_u64[2];
        vector_32 = v256_palignr(v256_psrld((Vec256)vector_110, 31), v256_psrld(vector_30, 31), 12);
        vector_33 = v256_perm2i128((Vec256)vector_110, (Vec256)vector_111, 33);
        vector_34 = v256_paddd((Vec256)vector_110, (Vec256)vector_110);
        *(uint64 *)&wide_22 = vector_34.m256i_i64[0] | vector_32.m256i_i64[0];
        *((uint64 *)&wide_22 + 1) = vector_34.m256i_i64[1] | vector_32.m256i_i64[1];
        *(uint64 *)&wide_23 = vector_34.m256i_i64[2] | vector_32.m256i_i64[2];
        *((uint64 *)&wide_23 + 1) = vector_34.m256i_i64[3] | vector_32.m256i_i64[3];
        *(uint128 *)vector_110.m256_f32 = wide_22;
        *(uint128 *)&vector_110.m256_f32[4] = wide_23;
        vector_35 = v256_palignr(v256_psrld((Vec256)vector_111, 31), v256_psrld(vector_33, 31), 12);
        vector_36 = v256_perm2i128((Vec256)vector_111, (Vec256)vector_112, 33);
        vector_37 = v256_paddd((Vec256)vector_111, (Vec256)vector_111);
        vector_38 = v256_paddd((Vec256)vector_112, (Vec256)vector_112);
        *(uint64 *)&wide_24 = vector_37.m256i_i64[0] | vector_35.m256i_i64[0];
        *((uint64 *)&wide_24 + 1) = vector_37.m256i_i64[1] | vector_35.m256i_i64[1];
        *(uint64 *)&wide_25 = vector_37.m256i_i64[2] | vector_35.m256i_i64[2];
        *((uint64 *)&wide_25 + 1) = vector_37.m256i_i64[3] | vector_35.m256i_i64[3];
        *(uint128 *)vector_111.m256_f32 = wide_24;
        *(uint128 *)&vector_111.m256_f32[4] = wide_25;
        vector_39 = v256_palignr(vector_28, v256_psrld(vector_36, 31), 12);
        *(uint64 *)&wide_26 = vector_39.m256i_i64[0] | vector_38.m256i_i64[0];
        *((uint64 *)&wide_26 + 1) = vector_39.m256i_i64[1] | vector_38.m256i_i64[1];
        *(uint64 *)&wide_27 = vector_39.m256i_i64[2] | vector_38.m256i_i64[2];
        *((uint64 *)&wide_27 + 1) = vector_39.m256i_i64[3] | vector_38.m256i_i64[3];
        *(uint128 *)vector_112.m256_f32 = wide_26;
        *(uint128 *)&vector_112.m256_f32[4] = wide_27;
        LOW32(vector_113.m256_f32[0]) = HIGH32(wide_21) + 2 * LOW32(vector_113.m256_f32[0]);
        --value_22;
        LOW32(vector_109.m256_f32[0]) =
            (LOW32(vector_89.m256_f32[value_22 >> 5]) >> value_22) & 1 | vector_31.m256i_i32[0] | vector_29.m256i_i32[0];
        value_24 = 32;
        while (value_24 != -1) {
            amount_3 = current_rsa_private_prime_p.m256_f32[value_24];
            value_10 = LOW32(vector_109.m256_f32[value_24]) == LOW32(amount_3);
            value_25 = LOW32(vector_109.m256_f32[value_24--]) <= LOW32(amount_3);
            if (!value_10) {
                if (value_25)
                    goto LABEL_22;
                break;
            }
        }
        value_26 = 0;
        value_27 = 0;
        do {
            value_28 = LOW32(vector_109.m256_f32[value_26]) - (value_27 + LOW32(current_rsa_private_prime_p.m256_f32[value_26]));
            LOW32(vector_109.m256_f32[value_26]) = value_28;
            value_27 = value_28 >> 63;
            ++value_26;
        } while (value_26 != 33);
    LABEL_22:;
    } while (value_23 > 1);
    value_29 = 0;
    value_30 = 0;
    vector_101 = vector_112;
    vector_100 = vector_111;
    vector_99 = vector_110;
    vector_98 = vector_109;
    do {
        value_31 = (uint32)buffer_1[value_30] - (value_29 + LOW32(vector_98.m256_f32[value_30]));
        LOW32(vector_98.m256_f32[value_30++]) = value_31;
        value_29 = (uint64)value_31 >> 63;
    } while (value_30 != 32);
    if (value_31 < 0) {
        value_32 = 0;
        value_33 = 0;
        do {
            value_34 = value_33 + LOW32(vector_98.m256_f32[value_32]) + *((uint32 *)&rsa_private_modulus + value_32 + 64);
            LOW32(vector_98.m256_f32[value_32]) = value_34;
            value_33 = HIGH32(value_34);
            ++value_32;
        } while (value_32 != 32);
    }
    pointer_2 = &vector_81;
    value_35 = 0;
    memset(&vector_88, 0, sizeof(vector_88));
    memset(&vector_87, 0, sizeof(vector_87));
    memset(&vector_86, 0, sizeof(vector_86));
    memset(&vector_85, 0, sizeof(vector_85));
    memset(&vector_84, 0, sizeof(vector_84));
    memset(&vector_83, 0, sizeof(vector_83));
    memset(&vector_82, 0, sizeof(vector_82));
    memset(&vector_81, 0, sizeof(vector_81));
    do {
        value_36 = LOW32(vector_98.m256_f32[value_35]);
        value_37 = 0;
        value_38 = 0;
        do {
            value_39 = value_36 * *((uint32 *)&rsa_private_modulus + value_37 + 128) + value_38 + LOW32(pointer_2->m256_f32[value_37]);
            LOW32(pointer_2->m256_f32[value_37++]) = value_39;
            value_38 = HIGH32(value_39);
        } while (value_37 != 32);
        vector_85.m256_f32[value_35++] = *((float *)&value_39 + 1);
        pointer_2 = (Vec256 *)((char *)pointer_2 + 4);
    } while (value_35 != 32);
    value_55 = 0;
    value_40 = 2048;
    value_56 = 0;
    memset(&vector_108, 0, sizeof(vector_108));
    memset(&vector_107, 0, sizeof(vector_107));
    memset(&vector_106, 0, sizeof(vector_106));
    memset(&vector_105, 0, sizeof(vector_105));
    memset(&vector_116, 0, sizeof(vector_116));
    memset(&vector_115, 0, sizeof(vector_115));
    memset(&vector_114, 0, sizeof(vector_114));
    memset(&vector_113, 0, sizeof(vector_113));
    memset(&vector_112, 0, sizeof(vector_112));
    memset(&vector_111, 0, sizeof(vector_111));
    memset(&vector_110, 0, sizeof(vector_110));
    memset(&vector_109, 0, sizeof(vector_109));
    current_rsa_private_prime_p = rsa_private_prime_p;
    vector_102 = airplay_or_streams_block_54b0530;
    vector_103 = airplay_or_streams_block_54b0550;
    vector_104 = airplay_or_streams_block_54b0570;
    do {
        vector_40 = vector_109;
        value_41 = value_40;
        vector_41 = v256_psrld((Vec256)vector_112, 31);
        vector_42 =
            v256_palignr(v256_psrld((Vec256)vector_40, 31), v256_psrld(v256_perm2i128((Vec256)vector_40, (Vec256)vector_40, 10), 31), 12);
        vector_43 = v256_perm2i128((Vec256)vector_109, (Vec256)vector_110, 33);
        vector_44 = v256_paddd((Vec256)vector_40, (Vec256)vector_40);
        *(uint64 *)&wide_28 = vector_44.m256i_i64[0] | vector_42.m256i_i64[0];
        *((uint64 *)&wide_28 + 1) = vector_44.m256i_i64[1] | vector_42.m256i_i64[1];
        *(uint64 *)&wide_29 = vector_44.m256i_i64[2] | vector_42.m256i_i64[2];
        *((uint64 *)&wide_29 + 1) = vector_44.m256i_i64[3] | vector_42.m256i_i64[3];
        *(uint128 *)vector_109.m256_f32 = wide_28;
        *(uint128 *)&vector_109.m256_f32[4] = wide_29;
        wide_30 = *(uint128 *)&vector_41.m256i_u64[2];
        vector_45 = v256_palignr(v256_psrld((Vec256)vector_110, 31), v256_psrld(vector_43, 31), 12);
        vector_46 = v256_perm2i128((Vec256)vector_110, (Vec256)vector_111, 33);
        vector_47 = v256_paddd((Vec256)vector_110, (Vec256)vector_110);
        *(uint64 *)&wide_31 = vector_47.m256i_i64[0] | vector_45.m256i_i64[0];
        *((uint64 *)&wide_31 + 1) = vector_47.m256i_i64[1] | vector_45.m256i_i64[1];
        *(uint64 *)&wide_32 = vector_47.m256i_i64[2] | vector_45.m256i_i64[2];
        *((uint64 *)&wide_32 + 1) = vector_47.m256i_i64[3] | vector_45.m256i_i64[3];
        *(uint128 *)vector_110.m256_f32 = wide_31;
        *(uint128 *)&vector_110.m256_f32[4] = wide_32;
        vector_48 = v256_palignr(v256_psrld((Vec256)vector_111, 31), v256_psrld(vector_46, 31), 12);
        vector_49 = v256_perm2i128((Vec256)vector_111, (Vec256)vector_112, 33);
        vector_50 = v256_paddd((Vec256)vector_111, (Vec256)vector_111);
        vector_51 = v256_paddd((Vec256)vector_112, (Vec256)vector_112);
        *(uint64 *)&wide_33 = vector_50.m256i_i64[0] | vector_48.m256i_i64[0];
        *((uint64 *)&wide_33 + 1) = vector_50.m256i_i64[1] | vector_48.m256i_i64[1];
        *(uint64 *)&wide_34 = vector_50.m256i_i64[2] | vector_48.m256i_i64[2];
        *((uint64 *)&wide_34 + 1) = vector_50.m256i_i64[3] | vector_48.m256i_i64[3];
        *(uint128 *)vector_111.m256_f32 = wide_33;
        *(uint128 *)&vector_111.m256_f32[4] = wide_34;
        vector_52 = v256_palignr(vector_41, v256_psrld(vector_49, 31), 12);
        *(uint64 *)&wide_35 = vector_52.m256i_i64[0] | vector_51.m256i_i64[0];
        *((uint64 *)&wide_35 + 1) = vector_52.m256i_i64[1] | vector_51.m256i_i64[1];
        *(uint64 *)&wide_36 = vector_52.m256i_i64[2] | vector_51.m256i_i64[2];
        *((uint64 *)&wide_36 + 1) = vector_52.m256i_i64[3] | vector_51.m256i_i64[3];
        *(uint128 *)vector_112.m256_f32 = wide_35;
        *(uint128 *)&vector_112.m256_f32[4] = wide_36;
        LOW32(vector_113.m256_f32[0]) = HIGH32(wide_30) + 2 * LOW32(vector_113.m256_f32[0]);
        --value_40;
        LOW32(vector_109.m256_f32[0]) =
            (LOW32(vector_81.m256_f32[value_40 >> 5]) >> value_40) & 1 | vector_44.m256i_i32[0] | vector_42.m256i_i32[0];
        value_42 = 32;
        while (value_42 != -1) {
            amount_4 = current_rsa_private_prime_p.m256_f32[value_42];
            value_10 = LOW32(vector_109.m256_f32[value_42]) == LOW32(amount_4);
            value_43 = LOW32(vector_109.m256_f32[value_42--]) <= LOW32(amount_4);
            if (!value_10) {
                if (value_43)
                    goto LABEL_40;
                break;
            }
        }
        value_44 = 0;
        value_45 = 0;
        do {
            value_46 = LOW32(vector_109.m256_f32[value_44]) - (value_45 + LOW32(current_rsa_private_prime_p.m256_f32[value_44]));
            LOW32(vector_109.m256_f32[value_44]) = value_46;
            value_45 = value_46 >> 63;
            ++value_44;
        } while (value_44 != 33);
    LABEL_40:;
    } while (value_41 > 1);
    pointer_3 = &vector_109;
    value_47 = 0;
    vector_69 = vector_109;
    vector_72 = vector_112;
    vector_71 = vector_111;
    vector_70 = vector_110;
    memset(&vector_109, 0, sizeof(vector_109));
    memset(&vector_110, 0, sizeof(vector_110));
    memset(&vector_111, 0, sizeof(vector_111));
    memset(&vector_112, 0, sizeof(vector_112));
    memset(&vector_113, 0, sizeof(vector_113));
    memset(&vector_114, 0, sizeof(vector_114));
    memset(&vector_115, 0, sizeof(vector_115));
    memset(&vector_116, 0, sizeof(vector_116));
    do {
        value_48 = LOW32(vector_69.m256_f32[value_47]);
        value_49 = 0;
        value_50 = 0;
        do {
            value_51 = value_48 * *((uint32 *)&rsa_private_modulus + value_49 + 96) + value_50 + LOW32(pointer_3->m256_f32[value_49]);
            LOW32(pointer_3->m256_f32[value_49++]) = value_51;
            value_50 = HIGH32(value_51);
        } while (value_49 != 32);
        vector_113.m256_f32[value_47++] = *((float *)&value_51 + 1);
        pointer_3 = (Vec256 *)((char *)pointer_3 + 4);
    } while (value_47 != 32);
    value_52 = 0;
    value_53 = 0;
    vector_90 = vector_89;
    do {
        value_54 = value_53 + LOW32(vector_109.m256_f32[value_52]) + LOW32(vector_90.m256_f32[value_52]);
        LOW32(vector_109.m256_f32[value_52]) = value_54;
        value_53 = HIGH32(value_54);
        ++value_52;
    } while (value_52 != 64);
    vector_53 = (Vec128)block_ab6780;
    LOW32(wide_37) = 24;
    DWORD1(wide_37) = 24;
    DWORD2(wide_37) = 24;
    HIGH32(wide_37) = 24;
    vector_54.m128i_i32[0] = 16;
    vector_54.m128i_i32[1] = 16;
    vector_54.m128i_i32[2] = 16;
    vector_54.m128i_i32[3] = 16;
    result = 256;
    pointer_4 = (int32 *)&vector_109.m256_f32[3];
    do {
        vector_55.m128i_i32[0] = *(pointer_4 - 3);
        vector_55.m128i_i32[1] = vector_55.m128i_i32[0];
        vector_55.m128i_i32[2] = vector_55.m128i_i32[0];
        vector_55.m128i_i32[3] = vector_55.m128i_i32[0];
        vector_56.m128i_i32[0] = *(pointer_4 - 2);
        vector_56.m128i_i32[1] = vector_56.m128i_i32[0];
        vector_56.m128i_i32[2] = vector_56.m128i_i32[0];
        vector_56.m128i_i32[3] = vector_56.m128i_i32[0];
        vector_57.m128i_i32[0] = *(pointer_4 - 1);
        vector_57.m128i_i32[1] = vector_57.m128i_i32[0];
        vector_57.m128i_i32[2] = vector_57.m128i_i32[0];
        vector_57.m128i_i32[3] = vector_57.m128i_i32[0];
        vector_58.m128i_i32[0] = *pointer_4;
        vector_58.m128i_i32[1] = *pointer_4;
        vector_58.m128i_i32[2] = *pointer_4;
        vector_58.m128i_i32[3] = *pointer_4;
        vector_59 = v_pshufd(vector_53, 27);
        vector_53 = v_paddd(vector_53, vector_54);
        pointer_4 += 4;
        vector_60 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslld(vector_59, 3)) & wide_37);
        *(Vec128 *)(arg_2 + result - 16) = v_pblendd(v_punpckldq(v_pshufb(v_psrlvd(vector_58, vector_60), (Vec128)0xC080400u),
                                                                 v_pshufb(v_psrlvd(vector_57, vector_60), (Vec128)0xC080400u)),
                                                     v_punpckldq(v_pshufb(v_psrlvd(vector_56, vector_60), (Vec128)0xC0804000C080400uLL),
                                                                 v_pshufb(v_psrlvd(vector_55, vector_60), (Vec128)0xC0804000C080400uLL)),
                                                     12);
        result -= 16;
    } while (result);
    return result;
}

extern _UNKNOWN __SET_PAIR__;

// RSA decrypts a block and removes its OAEP padding.
int64 rsa_oaep_decrypt(void *pointer_1, int arg_1, int64 arg_2) {
    int64 value_1, value_2, value_3, value_5, value_6, value_7, value_8, value_10, value_12, value_14, result, value_17, value_28, value_29;
    int64 value_30;
    uint64 value_4, value_9, value_11, value_16, value_27;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13;
    int32 value_13, value_33;
    char value_15, value_25;
    uint128 wide_1;
    int value_18, value_19, value_24, value_26;
    bool value_20;
    uint8 value_21;
    uint32 value_22, value_23;
    int128 wide_2, wide_3, wide_4, wide_5, wide_6;
    uint32 value_31;
    int value_32;
    char *text_1;
    char *text_2;
    int8 *pointer_2;
    char *text_3;
    Vec128 *pointer_3;
    uint128 buffer_1[12];
    uint8 buffer_2[27];
    uint128 buffer_3[11];
    uint8 buffer_4[27];
    char *text_4;
    void *pointer_4;

    // Never set in the original either: leftovers of the registers.
    value_1 = 0;
    value_2 = 0;
    if (!is_airport_key_loaded)
        return 0xFFFFFFFFLL;
    pointer_4 = *(void **)&arg_1;
    value_32 = arg_2;
    rsa_private_operation(pointer_1, &value_25);
    buffer_1[2] = buffer_3[1];
    buffer_1[3] = buffer_3[2];
    buffer_1[4] = buffer_3[3];
    buffer_1[5] = buffer_3[4];
    buffer_1[0] = wide_4;
    buffer_1[1] = buffer_3[0];
    buffer_1[6] = buffer_3[5];
    buffer_1[7] = buffer_3[6];
    buffer_1[8] = buffer_3[7];
    buffer_1[9] = buffer_3[8];
    buffer_1[10] = buffer_3[9];
    buffer_1[11] = buffer_3[10];
    *(uint128 *)buffer_2 = *(uint128 *)buffer_4;
    *(uint128 *)&buffer_2[11] = *(uint128 *)&buffer_4[11];
    wide_2 = wide_5;
    value_24 = 0;
    sha1_hash(buffer_1, 239, &wide_6);
    text_1 = (char *)&wide_4 + 4;
    value_3 = 0;
    value_4 = 235;
    value_5 = 234;
    text_2 = (char *)&wide_4 + 1;
    wide_3 ^= wide_6;
    value_26 ^= value_33;
    do {
        value_6 = 19;
        value_28 = value_5;
        value_27 = value_4;
        value_29 = value_3;
        text_4 = text_2;
        value_33 = -1009589776;
        if (value_4 < 0x13)
            value_6 = value_4;
        pointer_2 = &vector_13.m128i_i8[value_6 + 1];
        text_3 = &text_2[value_6];
        value_7 = 19 - value_6;
        value_8 = value_5 - value_6;
        value_30 = value_6 + 1;
        wide_6 = block_3480480;
        memset((char *)&buffer_1[1] + 8, 0, 104);
        LOW32(buffer_1[1]) = value_26;
        buffer_1[0] = wide_3;
        vector_1.m128i_i32[0] = value_3;
        vector_1.m128i_i32[1] = value_3;
        vector_1.m128i_i32[2] = value_3;
        vector_1.m128i_i32[3] = value_3;
        DWORD1(buffer_1[1]) = v_pshufb(vector_1, (Vec128)0xC090603u).m128i_u32[0];
        BYTE8(buffer_1[1]) = 0x80;
        HIGH8(buffer_1[3]) = -64;
        *(uint32 *)((char *)&buffer_1[3] + 11) = 0;
        DWORD2(buffer_1[3]) = 0;
        ((void (*)(int128 *, uint128 *, char *, char *, int64, int64))sha1_transform)(&wide_6, buffer_1, text_2, &value_25, value_1,
                                                                                      value_2);
        vector_2.m128i_i32[0] = wide_6;
        vector_2.m128i_i32[1] = wide_6;
        ((long (*)())__SET_PAIR__)(vector_3.m128i_u32[0], vector_2.m128i_u32[2], wide_6);
        vector_3.m128i_i32[1] = DWORD1(wide_6);
        vector_2.m128i_i32[3] = wide_6;
        ((long (*)())__SET_PAIR__)(vector_4.m128i_u32[0], vector_3.m128i_u32[2], *(uint64 *)((char *)&wide_6 + 4));
        vector_4.m128i_i32[1] = DWORD2(wide_6);
        vector_3.m128i_i32[3] = DWORD1(wide_6);
        ((long (*)())__SET_PAIR__)(vector_5.m128i_u32[0], vector_4.m128i_u32[2], *((uint64 *)&wide_6 + 1));
        vector_5.m128i_i32[1] = HIGH32(wide_6);
        value_9 = *((uint64 *)&wide_6 + 1);
        vector_5.m128i_i32[2] = HIGH32(value_9);
        vector_4.m128i_i32[3] = value_9;
        vector_5.m128i_i32[3] = HIGH32(wide_6);
        value_10 = value_30 & 7;
        if ((value_30 & 7) == 0)
            value_10 = 8;
        value_11 = 0;
        value_12 = value_30 - value_10;
        vector_13 =
            v_pblendd(v_punpckldq(v_pshufb(vector_2, (Vec128)0xC090603u), v_pshufb(vector_3, (Vec128)0xC090603u)),
                      v_punpckldq(v_pshufb(vector_4, (Vec128)0xC0906030C090603uLL), v_pshufb(vector_5, (Vec128)0xC0906030C090603uLL)), 12);
        vector_6.m128i_i32[0] = value_33;
        vector_6.m128i_i32[1] = value_33;
        vector_6.m128i_i32[2] = value_33;
        vector_6.m128i_i32[3] = value_33;
        value_31 = v_pshufb(vector_6, (Vec128)0xC090603u).m128i_u32[0];
        do {
            value_13 = vector_13.m128i_i32[value_11 / 4 + 1];
            *(uint32 *)&text_1[value_11 - 4] ^= vector_13.m128i_u64[value_11 / 8];
            *(uint32 *)&text_1[value_11] ^= value_13;
            value_11 += 8LL;
        } while (value_12 != value_11);
        value_14 = -value_10;
        do {
            if (value_14 == value_8)
                break;
            value_15 = pointer_2[value_14];
            ++pointer_2;
            --value_7;
            --value_8;
            text_3[value_14] ^= value_15;
            ++text_3;
        } while (value_14 != value_7);
        text_1 += 20;
        value_4 = value_27 - 20;
        text_2 = text_4 + 20;
        value_5 = value_28 - 20;
        value_3 = (uint32)(value_29 + 1);
    } while ((uint32)value_29 != 11);
    value_33 = -1009589776;
    wide_6 = block_3480480;
    memset(buffer_1, 0, 128);
    LOW8(buffer_1[0]) = 0x80;
    ((void (*)(int128 *, uint128 *, char *, uint64, int64, int64))sha1_transform)(&wide_6, buffer_1, text_2, value_4, value_1, value_2);
    vector_7.m128i_i32[0] = wide_6;
    vector_7.m128i_i32[1] = wide_6;
    ((long (*)())__SET_PAIR__)(vector_8.m128i_u32[0], vector_7.m128i_u32[2], wide_6);
    vector_8.m128i_i32[1] = DWORD1(wide_6);
    vector_7.m128i_i32[3] = wide_6;
    ((long (*)())__SET_PAIR__)(vector_9.m128i_u32[0], vector_8.m128i_u32[2], *(uint64 *)((char *)&wide_6 + 4));
    vector_9.m128i_i32[1] = DWORD2(wide_6);
    vector_8.m128i_i32[3] = DWORD1(wide_6);
    ((long (*)())__SET_PAIR__)(vector_10.m128i_u32[0], vector_9.m128i_u32[2], *((uint64 *)&wide_6 + 1));
    vector_10.m128i_i32[1] = HIGH32(wide_6);
    value_16 = *((uint64 *)&wide_6 + 1);
    vector_10.m128i_i32[2] = HIGH32(value_16);
    vector_9.m128i_i32[3] = value_16;
    vector_10.m128i_i32[3] = HIGH32(wide_6);
    result = 0xFFFFFFFFLL;
    vector_13 =
        v_pblendd(v_punpckldq(v_pshufb(vector_7, (Vec128)0xC090603u), v_pshufb(vector_8, (Vec128)0xC090603u)),
                  v_punpckldq(v_pshufb(vector_9, (Vec128)0xC0906030C090603uLL), v_pshufb(vector_10, (Vec128)0xC0906030C090603uLL)), 12);
    vector_7.m128i_i32[0] = value_33;
    vector_7.m128i_i32[1] = value_33;
    vector_7.m128i_i32[2] = value_33;
    vector_7.m128i_i32[3] = value_33;
    value_31 = v_pshufb(vector_7, (Vec128)0xC090603u).m128i_u32[0];
    if (!value_25) {
        wide_1 = LOW32(buffer_3[0]) ^ (uint128)value_31 | wide_4 ^ *(uint128 *)&vector_13;
        if (v_ptestz((Vec128)wide_1, (Vec128)wide_1)) {
            value_17 = -25;
            pointer_3 = (Vec128 *)((char *)buffer_3 + 4);
            do {
                vector_11 = *pointer_3;
                value_18 = value_17 - 16;
                value_19 = mm_movemask_epi8(v_pcmpeqb(*pointer_3, (Vec128)0LL)) ^ 0xFFFF;
                if (value_19)
                    break;
                ++pointer_3;
                value_20 = value_17 == -217;
                value_17 -= 16;
            } while (!value_20);
            if ((uint16)value_19) {
                vector_12 = v_pandn(v_pcmpeqb(vector_11, (Vec128)0), (Vec128)airplay_or_streams_block_ab95b0);
                value_21 = vector_12.m128i_u8[1];
                if (vector_12.m128i_i8[0] > (uint32)vector_12.m128i_i8[1])
                    value_21 = vector_12.m128i_i8[0];
                if (value_21 <= (uint32)vector_12.m128i_i8[2])
                    value_21 = vector_12.m128i_u8[2];
                if (value_21 <= (uint32)vector_12.m128i_i8[3])
                    value_21 = vector_12.m128i_u8[3];
                if (value_21 <= (uint32)vector_12.m128i_i8[4])
                    value_21 = vector_12.m128i_u8[4];
                if (value_21 <= (uint32)vector_12.m128i_i8[5])
                    value_21 = vector_12.m128i_u8[5];
                if (value_21 <= (uint32)vector_12.m128i_i8[6])
                    value_21 = vector_12.m128i_u8[6];
                if (value_21 <= (uint32)vector_12.m128i_i8[7])
                    value_21 = vector_12.m128i_u8[7];
                if (value_21 <= (uint32)vector_12.m128i_i8[8])
                    value_21 = vector_12.m128i_u8[8];
                if (value_21 <= (uint32)vector_12.m128i_i8[9])
                    value_21 = vector_12.m128i_u8[9];
                if (value_21 <= (uint32)vector_12.m128i_i8[10])
                    value_21 = vector_12.m128i_u8[10];
                if (value_21 <= (uint32)vector_12.m128i_i8[11])
                    value_21 = vector_12.m128i_u8[11];
                if (value_21 <= (uint32)vector_12.m128i_i8[12])
                    value_21 = vector_12.m128i_u8[12];
                if (value_21 <= (uint32)vector_12.m128i_i8[13])
                    value_21 = vector_12.m128i_u8[13];
                if (value_21 <= (uint32)vector_12.m128i_i8[14])
                    value_21 = vector_12.m128i_u8[14];
                if (value_21 <= (uint32)vector_12.m128i_i8[15])
                    value_21 = vector_12.m128i_u8[15];
                value_22 = (uint8)(16 - value_21) - value_18;
            } else {
                value_22 = 249;
                if (!BYTE9(wide_5)) {
                    value_22 = 250;
                    if (!BYTE10(wide_5)) {
                        value_22 = 251;
                        if (!BYTE11(wide_5)) {
                            value_22 = 252;
                            if (!BYTE12(wide_5)) {
                                value_22 = 253;
                                if (!BYTE13(wide_5)) {
                                    value_22 = 254;
                                    if (!BYTE14(wide_5)) {
                                        value_22 = 255;
                                        if (!HIGH8(wide_5))
                                            return result;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (*(&value_25 + value_22) == 1) {
                value_23 = 255 - value_22;
                if ((int)(255 - value_22) <= value_32) {
                    memcpy(pointer_4, &value_25 + value_22 + 1, value_23);
                    return value_23;
                }
            }
        }
    }
    return result;
}

extern Vec256 ymmword_54B0430;
extern Vec256 ymmword_54B0450;
extern Vec256 ymmword_54B0470;
extern Vec256 ymmword_54B0490;
extern Vec256 ymmword_54B04B0;
extern Vec256 ymmword_54B04D0;
extern Vec256 ymmword_54B04F0;
extern Vec256 ymmword_54B0510;
extern Vec256 ymmword_54B0530;
extern Vec256 ymmword_54B0550;
extern Vec256 ymmword_54B0570;
extern Vec256 ymmword_54B0590;
extern Vec256 ymmword_54B05B0;
extern Vec256 ymmword_54B05D0;
extern Vec256 ymmword_54B05F0;
extern Vec256 ymmword_54B0610;
extern Vec256 ymmword_54B0630;
extern Vec256 ymmword_54B0650;
extern Vec256 ymmword_54B0670;
extern Vec256 ymmword_54B0770;
extern Vec256 ymmword_54B0750;
extern Vec256 ymmword_54B0730;
extern Vec256 ymmword_54B0710;
extern Vec256 ymmword_54B06F0;
extern Vec256 ymmword_54B06D0;
extern Vec256 ymmword_54B06B0;
extern Vec256 ymmword_54B0410;
extern Vec256 ymmword_AEC320;
extern Vec256 ymmword_54B0690;

// Decodes the built in AirPort RSA key and checks it with a round trip.
int64 load_airport_rsa_key(void) {
    int64 result, value_4, value_5, value_6, value_9, value_10, value_12, value_13, value_16, value_17, value_18, value_20, value_25,
        value_26;
    int64 value_31, value_32, value_37, value_38, value_39, value_44, value_45, value_46, i, value_50, value_55, value_56;
    uint32 value_1, value_11;
    char value_2, value_22, value_28, value_34, value_41, value_52;
    int value_3, value_8, value_14, value_15, value_19, value_21, value_23, value_24, value_27, value_29, value_30, value_33, value_35,
        value_36;
    int value_40, value_42, value_43, value_49, value_51, value_53, value_54, value_57, value_58;
    uint64 value_7, value_47, value_48;
    Vec128 vector_1, vector_2, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_13, vector_14;
    Vec256 vector_3, vector_12;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5;
    char *text;
    void *pointer_1;
    uint8 *pointer_2;
    char *text_1;
    uint8 *pointer_3;
    uint8 *pointer_4;
    uint8 *pointer_5;
    uint8 *pointer_6;
    uint8 *pointer_7;
    uint8 *pointer_8;
    uint128 *pointer_9;
    uint8 *pointer_10;
    int32 *pointer_11;
    uint8 buffer_1[255];
    uint8 buffer_2[225];
    uint128 buffer_3[8];
    uint128 buffer_4[8];
    uint32 buffer_5[88];

    result = 0;
    if (!is_airport_key_loaded) {
        value_1 = 0;
        value_2 = 77;
        text =
            "IIEpQIBAAKCAQEA59dE8qLieItsH1WgjrcFRKj6eUWqi+bGLOX1HL3U3GhC/j0Qg90u3sG/"
            "1CUtwC5vOYvfDmFI6oSFXi5ELabWJmT2dKHzBJKa3k9ok+8t9ucRqMd6DZHJ2YCCLlDRKSKv6kDqnw4UwPdpOMXziC/AMj3Z/"
            "lUVX1G7WSHCAWKf1zNS1eLvqr+boEjXuBOitnZ/bDzPHrTOZz0Dew0uowxf/+sG+NCK3eQJVxqcaJ/"
            "vEHKIVd2M+5qL71yJQ+87X6oV3eaYvt3zWZYD6z5vYTcrtij2VZ9Zmni/UAaHqn9JdsBWLUEpVviYnhimNVvYFZeCXg/"
            "IdTQ+x4IRdiXNv5hEewIDAQABAoIBAQDl8Axy9XfWBLmkzkEiqoSwF0PsmVrPzH9KsnwLGH+"
            "QZlvjWd8SWYGN7u1507HvhF5N3drJoVU3O14nDY4TFQAaLlJ9VM35AApXaLyY1ERrN7u9ALKd2LUwYhM7Km539O4yUFYikE2nIPscEsA5ltpxOgUGCY7b7ez5NtD6n"
            "L1ZKauw7aNXmVAvmJTcuPxWmoktF3gDJKK2wxZuNGcJE0uFQEG4Z3BrWP7yoNuSK3dii2jmlpPHr0O/KnPQtzI3eguhe0TwUem/eYSdyzMyVx/"
            "YpwkzwtYL3sR5k0o9rKQLtvLzfAqdBxBurcizaaA/"
            "L0HIgAmOit1GJA2saMxTVPNhAoGBAPfgv1oeZxgxmotiCcMXFEQEWflzhWYTsXrhUIuz5jFua39GLS99ZEErhLdrwj8rDDViRVJ5skOp9zFvlYAHs0xh92ji1E7V/"
            "ysnKBfsMrPkk5KSKPrnjndMoPdevWnVkgJ5jxFuNgxkOLMuG9i53B4yMvDTCRiIPMQ++N2iLDaRAoGBAO9v//"
            "mU8eVkQaoANf0ZoMjW8CN4xwWA2cSEIHkd9AfFkftuv8oyLDCG3ZAf0vrhrrtkrfa7ef+AUb69DNggq4mHQAYBp7L+k5DKzJrKuO0r+R0YbY9pZD1+/"
            "g9dVt91d6LQNepUE/yY2PP5CNoFmjedpLHMOPFdVgqDzDFxU8hLAoGBANDrr7xAJbqBjHVwIzQ4To9pb4BNeqDndk5Qe7fT3+/H1njGaC0/"
            "rXE0Qb7q5ySgnsCb3DvAcJyRM9SJ7OKlGt0FMSdJD5KG0XPIpAVNwgpXXH5MDJg09KHeh0kXo+QA6viFBi21y340NonnEfdf54PX4ZGS/"
            "Xac1UK+pLkBB+zRAoGAf0AY3H3qKS2lMEI4bzEFoHeK3G895pDaK3TFBVmD7fV0Zhov17fegFPMwOII8MisYm9ZfT2Z0s5Ro3s5rkt+nvLAdfC/"
            "PYPKzTLalpGSwomSNYJcB9HNMlmhkGzc1JnLYT4iyUyx6pcZBmCd8bD0iwY/"
            "FzcgNDaUmbX9+XDvRA0CgYEAkE7pIPlE71qvfJQgoA9em0gILAuE4Pu13aKiJnfft7hIjbK+"
            "5kyb3TysZvoyDnb3HOKvInK7vXbKuU4ISgxB2bB3HcYzQMGsz1qJ2gG0N5hvJpzwwhbhXqFKA4zaaSrw622wDniAK5MlIE0tIAKKP4yxNGjoD2QYjhBGuhvkWKY=";
        value_3 = 0;
        vector_14.m128i_i32[0] = 0;
        do {
            pointer_1 = memchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/", value_2, 0x41u);
            if ((uint8)value_2 > 0x3Du || (value_4 = 0x2000000100002600LL, !_bittest64(&value_4, (uint8)value_2))) {
                if (!pointer_1)
                    return 0xFFFFFFFFLL;
                value_1 =
                    (value_1 << 6) | ((uint32)pointer_1 - AS(uint32, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"));
                if (value_3 < 2) {
                    value_3 += 6;
                } else {
                    if (vector_14.m128i_i32[0] > 1299)
                        return 0xFFFFFFFFLL;
                    value_3 -= 2;
                    value_5 = vector_14.m128i_i32[0]++;
                    airport_key_der_bytes[value_5] = value_1 >> value_3;
                }
            }
            value_2 = *text++;
        } while (value_2);
        result = 0xFFFFFFFFLL;
        if (vector_14.m128i_i32[0] >= 10 && airport_key_der_bytes[0] == 48) {
            pointer_2 = &airplay_or_streams_data_54b07a4;
            value_6 = 0;
            text_1 = &airport_key_der_bytes[vector_14.m128i_u32[0]];
            result = 0xFFFFFFFFLL;
            while (1) {
                value_7 = (uint8 *)(text_1) - (uint8 *)(pointer_2);
                if ((uint8 *)(text_1) - (uint8 *)(pointer_2) < 2 || *pointer_2 != 2)
                    break;
                value_8 = (uint8)pointer_2[1];
                if ((value_8 & 0x80u) != 0) {
                    value_10 = value_8 & 0x7F;
                    if ((uint32)(value_10 - 3) < 0xFFFFFFFE)
                        return result;
                    value_11 = value_10 + 2;
                    if (value_7 < value_10 + 2)
                        return result;
                    value_12 = (uint32)value_10;
                    value_8 = 0;
                    value_13 = 0;
                    do {
                        value_14 = value_8;
                        value_15 = (uint8)pointer_2[value_13++ + 2];
                        value_8 = (value_14 << 8) | value_15;
                    } while (value_12 != value_13);
                    value_9 = value_11;
                } else {
                    value_9 = 2;
                }
                value_16 = value_8;
                if ((int64)(value_7 - value_9) < value_8)
                    break;
                pointer_3 = &pointer_2[value_9];
                if (value_8 < 2) {
                    value_17 = (int64)pointer_3;
                } else {
                    pointer_4 = pointer_3;
                    value_17 = (int64)&pointer_3[value_8 - 1];
                    do {
                        if (*pointer_4) {
                            buffer_5[value_6 + 84] = value_8;
                            *(uint64 *)&buffer_5[2 * value_6 + 64] = pointer_4;
                            goto LABEL_15;
                        }
                        ++pointer_4;
                    } while (value_8-- > 2);
                    value_8 = 1;
                }
                buffer_5[value_6 + 84] = value_8;
                *(uint64 *)&buffer_5[2 * value_6 + 64] = value_17;
                if (!value_17)
                    break;
            LABEL_15:
                pointer_2 = &pointer_3[value_16];
                if (++value_6 == 9) {
                    vector_1 = vector_13;
                    vector_2.m128i_i32[0] = 128;
                    vector_2.m128i_i32[1] = 128;
                    vector_2.m128i_i32[2] = 128;
                    vector_2.m128i_i32[3] = 128;
                    if (!((value_58 >= 129) | ((buffer_5[85] ^ 0x100 | mm_movemask_ps((Vec128)v_pcmpgtd(vector_13, vector_2))) != 0))) {
                        value_18 = (uint32)value_58;
                        pointer_5 = (uint8 *)(*(uint64 *)&buffer_5[66] + 255LL);
                        value_19 = 0;
                        value_20 = 0;
                        *(uint128 *)ymmword_54B0410.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0410.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0430.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0430.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0450.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0450.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0470.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0470.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0490.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0490.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B04B0.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B04B0.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B04D0.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B04D0.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B04F0.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B04F0.m256_f32[4] = 0u;
                        do {
                            value_21 = *pointer_5;
                            value_22 = value_19;
                            value_19 += 8;
                            --pointer_5;
                            value_23 = value_21 << (value_22 & 0x18);
                            value_24 = value_20++;
                            *(uint32 *)((char *)ymmword_54B0410.m256_f32 + (value_24 & 0xFFFFFFFC)) |= value_23;
                        } while (value_20 != 256);
                        *(uint128 *)ymmword_54B0510.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0510.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0530.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0530.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0550.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0550.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0570.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0570.m256_f32[4] = 0u;
                        if (vector_1.m128i_i32[0] > 0) {
                            value_25 = 0;
                            value_26 = 0;
                            pointer_6 = (uint8 *)(vector_1.m128i_u32[0] + *(uint64 *)&buffer_5[72] - 1LL);
                            do {
                                value_27 = *pointer_6;
                                value_28 = value_25;
                                value_25 += 8;
                                --pointer_6;
                                value_29 = value_27 << (value_28 & 0x18);
                                value_30 = value_26++;
                                *(uint32 *)((char *)&rsa_private_modulus + (value_30 & 0xFFFFFFFC) + 256) |= value_29;
                            } while (8LL * vector_1.m128i_u32[0] != value_25);
                        }
                        *(uint128 *)ymmword_54B0590.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0590.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B05B0.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B05B0.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B05D0.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B05D0.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B05F0.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B05F0.m256_f32[4] = 0u;
                        if (vector_1.m128i_i32[1] > 0) {
                            value_31 = 0;
                            value_32 = 0;
                            pointer_7 = (uint8 *)(vector_1.m128i_u32[1] + *(uint64 *)&buffer_5[74] - 1LL);
                            do {
                                value_33 = *pointer_7;
                                value_34 = value_31;
                                value_31 += 8;
                                --pointer_7;
                                value_35 = value_33 << (value_34 & 0x18);
                                value_36 = value_32++;
                                *(uint32 *)((char *)&rsa_private_modulus + (value_36 & 0xFFFFFFFC) + 384) |= value_35;
                            } while (8LL * vector_1.m128i_u32[1] != value_31);
                        }
                        *(uint128 *)ymmword_54B0610.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0610.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0630.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0630.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0650.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0650.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0670.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0670.m256_f32[4] = 0u;
                        if ((int)value_18 > 0) {
                            pointer_8 = (uint8 *)(value_18 + *(uint64 *)&buffer_5[80] - 1);
                            value_37 = 8 * value_18;
                            value_38 = 0;
                            value_39 = 0;
                            do {
                                value_40 = *pointer_8;
                                value_41 = value_38;
                                value_38 += 8;
                                --pointer_8;
                                value_42 = value_40 << (value_41 & 0x18);
                                value_43 = value_39++;
                                *(uint32 *)((char *)&rsa_private_modulus + (value_43 & 0xFFFFFFFC) + 512) |= value_42;
                            } while (value_37 != value_38);
                        }
                        *(uint128 *)ymmword_54B0770.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0770.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0750.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0750.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0730.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0730.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0710.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0710.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B06F0.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B06F0.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B06D0.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B06D0.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B06B0.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B06B0.m256_f32[4] = 0u;
                        *(uint128 *)ymmword_54B0690.m256_f32 = 0u;
                        *(uint128 *)&ymmword_54B0690.m256_f32[4] = 0u;
                        vector_14 = vector_1;
                        memcpy((char *)&rsa_private_exponent_q - vector_1.m128i_i32[2], *(void **)&buffer_5[76], vector_1.m128i_i32[2]);
                        memcpy((char *)&rsa_private_modulus - vector_14.m128i_i32[3] + 896, *(void **)&buffer_5[78],
                               vector_14.m128i_i32[3]);
                        *(uint128 *)vector_3.m256i_i8 = 0u;
                        vector_3.m256i_i64[2] = 0;
                        vector_3.m256i_i64[3] = 0;
                        pointer_9 = buffer_3;
                        value_44 = 0;
                        buffer_4[6] = 0u;
                        buffer_4[7] = *(uint128 *)&vector_3.m256i_u64[2];
                        buffer_4[4] = 0u;
                        buffer_4[5] = *(uint128 *)&vector_3.m256i_u64[2];
                        buffer_4[2] = 0u;
                        buffer_4[3] = *(uint128 *)&vector_3.m256i_u64[2];
                        buffer_4[0] = 0u;
                        buffer_4[1] = *(uint128 *)&vector_3.m256i_u64[2];
                        buffer_3[6] = 0u;
                        buffer_3[7] = *(uint128 *)&vector_3.m256i_u64[2];
                        buffer_3[4] = 0u;
                        buffer_3[5] = *(uint128 *)&vector_3.m256i_u64[2];
                        buffer_3[2] = 0u;
                        buffer_3[3] = *(uint128 *)&vector_3.m256i_u64[2];
                        buffer_3[0] = 0u;
                        buffer_3[1] = *(uint128 *)&vector_3.m256i_u64[2];
                        do {
                            value_45 = *((uint32 *)&rsa_private_modulus + value_44 + 64);
                            value_46 = 0;
                            value_47 = 0;
                            do {
                                value_48 = value_45 * *((uint32 *)&rsa_private_modulus + value_46 + 96) + value_47 +
                                           *((uint32 *)pointer_9 + value_46);
                                *((uint32 *)pointer_9 + value_46++) = value_48;
                                value_47 = HIGH32(value_48);
                            } while (value_46 != 32);
                            *((uint32 *)buffer_4 + value_44++) = HIGH32(value_48);
                            pointer_9 = (uint128 *)((char *)pointer_9 + 4);
                        } while (value_44 != 32);
                        for (i = 63; i != -1; --i) {
                            if (*((uint32 *)buffer_3 + i) != LOW32(ymmword_54B0410.m256_f32[i]))
                                return 4294967294LL;
                        }
                        LOW16(buffer_5[0]) = 256;
                        is_airport_key_loaded = 1;
                        *(Vec256 *)((char *)&buffer_5[40] + 2) = v256_pcmpeqd(vector_3, vector_3);
                        *(Vec256 *)((char *)buffer_5 + 2) = *(Vec256 *)((char *)&buffer_5[40] + 2);
                        *(Vec256 *)((char *)&buffer_5[8] + 2) = *(Vec256 *)((char *)&buffer_5[40] + 2);
                        *(Vec256 *)((char *)&buffer_5[16] + 2) = *(Vec256 *)((char *)&buffer_5[40] + 2);
                        *(Vec256 *)((char *)&buffer_5[24] + 2) = *(Vec256 *)((char *)&buffer_5[40] + 2);
                        *(Vec256 *)((char *)&buffer_5[32] + 2) = *(Vec256 *)((char *)&buffer_5[40] + 2);
                        *(Vec256 *)((char *)&buffer_5[47] + 3) = *(Vec256 *)((char *)&buffer_5[40] + 2);
                        HIGH8(buffer_5[55]) = 0;
                        *(Vec256 *)&buffer_5[56] = airplay_or_streams_block_aec320;
                        rsa_private_operation(buffer_5, buffer_1);
                        value_49 = 0;
                        pointer_10 = buffer_2;
                        value_50 = 0;
                        memset(buffer_5, 0, 256);
                        do {
                            value_51 = *pointer_10;
                            value_52 = value_49;
                            value_49 += 8;
                            --pointer_10;
                            value_53 = value_51 << (value_52 & 0x18);
                            value_54 = value_50++;
                            *(uint32 *)((char *)buffer_5 + (value_54 & 0xFFFFFFFC)) |= value_53;
                        } while (value_50 != 256);
                        rsa_mod_exp(&value_56, (uint32)buffer_5, &airplay_or_streams_data_3480494, 3, &rsa_private_modulus, 64);
                        vector_4 = (Vec128)block_ab6780;
                        LOW32(wide_1) = 24;
                        DWORD1(wide_1) = 24;
                        DWORD2(wide_1) = 24;
                        HIGH32(wide_1) = 24;
                        vector_5.m128i_i32[0] = 16;
                        vector_5.m128i_i32[1] = 16;
                        vector_5.m128i_i32[2] = 16;
                        vector_5.m128i_i32[3] = 16;
                        value_55 = 256;
                        pointer_11 = &value_57;
                        do {
                            vector_6.m128i_i32[0] = *(pointer_11 - 3);
                            vector_6.m128i_i32[1] = vector_6.m128i_i32[0];
                            vector_6.m128i_i32[2] = vector_6.m128i_i32[0];
                            vector_6.m128i_i32[3] = vector_6.m128i_i32[0];
                            vector_7.m128i_i32[0] = *(pointer_11 - 2);
                            vector_7.m128i_i32[1] = vector_7.m128i_i32[0];
                            vector_7.m128i_i32[2] = vector_7.m128i_i32[0];
                            vector_7.m128i_i32[3] = vector_7.m128i_i32[0];
                            vector_8.m128i_i32[0] = *(pointer_11 - 1);
                            vector_8.m128i_i32[1] = vector_8.m128i_i32[0];
                            vector_8.m128i_i32[2] = vector_8.m128i_i32[0];
                            vector_8.m128i_i32[3] = vector_8.m128i_i32[0];
                            vector_9.m128i_i32[0] = *pointer_11;
                            vector_9.m128i_i32[1] = *pointer_11;
                            vector_9.m128i_i32[2] = *pointer_11;
                            vector_9.m128i_i32[3] = *pointer_11;
                            vector_10 = v_pshufd(vector_4, 27);
                            vector_4 = v_paddd(vector_4, vector_5);
                            pointer_11 += 4;
                            vector_11 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslld(vector_10, 3)) & wide_1);
                            *(Vec128 *)&buffer_1[value_55 + 240] =
                                v_pblendd(v_punpckldq(v_pshufb(v_psrlvd(vector_9, vector_11), (Vec128)0xC080400u),
                                                      v_pshufb(v_psrlvd(vector_8, vector_11), (Vec128)0xC080400u)),
                                          v_punpckldq(v_pshufb(v_psrlvd(vector_7, vector_11), (Vec128)0xC0804000C080400uLL),
                                                      v_pshufb(v_psrlvd(vector_6, vector_11), (Vec128)0xC0804000C080400uLL)),
                                          12);
                            value_55 -= 16;
                        } while (value_55);
                        if (!buffer_2[1] && buffer_2[2] == 1 &&
                            (wide_2 = wide_4, wide_3 = wide_5,
                             *(uint128 *)vector_12.m256i_i8 =
                                 JOIN128(*((uint64 *)&wide_2 + 1), wide_4) ^ *(uint128 *)ymmword_AEC320.m256_f32,
                             *(uint128 *)&vector_12.m256i_u64[2] =
                                 JOIN128(*((uint64 *)&wide_3 + 1), wide_5) ^ *(uint128 *)&ymmword_AEC320.m256_f32[4],
                             v256_ptestz(vector_12, vector_12))) {
                            return 0;
                        } else {
                            result = 4294967293LL;
                            is_airport_key_loaded = 0;
                        }
                    }
                    return result;
                }
            }
        }
    }
    return result;
}

// Montgomery multiplication of two big numbers.
void *rsa_montgomery_multiply(void *pointer_1, int64 arg_1, int64 arg_2, uint32 *pointer_2, int arg_3, uint32 arg_4) {
    int64 value_1, value_2, value_3, value_4, value_5, value_8, value_9, value_15, value_17, value_22;
    uint64 value_6, value_7, value_10, value_11, value_12, value_14, value_16;
    int value_13, value_21;
    uint32 value_18;
    bool value_19, value_20;
    Vec256 src, vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7;

    value_22 = 0;
    value_1 = arg_4;
    value_2 = 0;
    memset(&vector_7, 0, sizeof(vector_7));
    memset(&vector_6, 0, sizeof(vector_6));
    memset(&vector_5, 0, sizeof(vector_5));
    memset(&vector_4, 0, sizeof(vector_4));
    memset(&vector_3, 0, sizeof(vector_3));
    memset(&vector_2, 0, sizeof(vector_2));
    memset(&vector_1, 0, sizeof(vector_1));
    memset(&src, 0, sizeof(src));
    value_3 = *pointer_2;
    do {
        value_4 = *(uint32 *)(arg_2 + 4 * value_2);
        value_5 = 0;
        value_6 = 0;
        do {
            value_7 = value_4 * *(uint32 *)(arg_1 + 4 * value_5) + value_6 + LOW32(src.m256_f32[value_5]);
            LOW32(src.m256_f32[value_5++]) = value_7;
            value_6 = HIGH32(value_7);
        } while (value_1 != value_5);
        *(uint64 *)&src.m256_f32[value_1] = LOW32(src.m256_f32[value_1]) + value_6;
        value_8 = (uint32)(arg_3 * LOW32(src.m256_f32[0]));
        value_9 = 1;
        value_10 = ((uint64)LOW32(src.m256_f32[0]) + value_3 * value_8) >> 32;
        do {
            value_11 = value_8 * pointer_2[value_9] + value_10 + LOW32(src.m256_f32[value_9]);
            *(&value_21 + value_9++) = value_11;
            value_10 = HIGH32(value_11);
        } while (value_1 != value_9);
        ++value_2;
        value_12 = LOW32(src.m256_f32[value_1]) + value_10;
        *(&value_21 + value_1) = value_12;
        value_13 = LOW32(src.m256_f32[value_1 + 1]) + HIGH32(value_12);
        LOW32(src.m256_f32[value_1]) = value_13;
    } while (value_2 != value_1);
    if (!value_13) {
        value_17 = value_1;
        while (value_17 > 0) {
            value_18 = pointer_2[value_17 - 1];
            value_19 = *(&value_21 + value_17) == value_18;
            value_20 = *(&value_21 + value_17--) <= value_18;
            if (!value_19) {
                if (!value_20)
                    break;
                return memcpy(pointer_1, &src, 4 * value_1);
            }
        }
    }
    value_14 = 0;
    value_15 = 0;
    do {
        value_16 = LOW32(src.m256_f32[value_15]) - (value_14 + pointer_2[value_15]);
        LOW32(src.m256_f32[value_15]) = value_16;
        value_14 = value_16 >> 63;
        ++value_15;
    } while (value_1 != value_15);
    return memcpy(pointer_1, &src, 4 * value_1);
}

// ============================================================================
//  Built Again For Game 1.003.001
// ============================================================================

// Starts the airplay receiver thread when kernel memory copies are available.
int64 start_airplay_receiver_89b00() {
    int64 result;
    char value_1;

    if (is_direct_memory_access_enabled_v1003) {
        start_media_helper_thread(game_process_pid_v1003, copy_game_memory_direct_944a0);
        return log_printf_7eef0("airplay: receiver %s (/data/leonida/airplay_rx.log)", value_1);
    } else {
        LOW32(result) = log_line_7ede0("airplay: not started (game memory via ps5debug, the receiver needs kernel copies)");
    }
    return result;
}

// Probably: shuts a socket, joins its thread and frees two buffers.
void stop_airplay_receiver_92500(void) {
    if (web_render_thread_state_v1003) {
        is_web_render_running_v1003 = 0;
        if (web_render_socket_v1003 >= 0)
            shutdown(web_render_socket_v1003, 2);
        pthread_join(long_35e7578, 0);
        web_render_thread_state_v1003 = 0;
        free_thunk(data_35e75b8);
        free_thunk(data_35e75c0);
        data_35e75b8 = 0u;
    }
}
