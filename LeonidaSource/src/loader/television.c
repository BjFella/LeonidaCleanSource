// ============================================================================
//  Television
//  Plays TV channels and movie files: playlists, HLS downloads, stream
//  threads and resume positions.
//
//  In this file:
//    Playback Control                             4
//    Channel Lists                                3
//    Stream Players                               5
//    Stream Downloading                           4
//    HLS Playlists                                4
//    Movie Files                                  6
//    Built Again For Game 1.003.001               24
// ============================================================================

#include "functions.h"

// ============================================================================
//  Playback Control
// ============================================================================

extern Vec256 ymmword_35E71AC;
extern Vec256 ymmword_401A638;
extern Vec256 ymmword_35E718C;
extern Vec256 ymmword_35E7208;
extern Vec256 ymmword_35E7228;
extern Vec256 ymmword_35E714C;
extern Vec256 ymmword_35E716C;
extern Vec256 ymmword_35E712C;

// Runs the movie player: takes menu commands, starts decoder threads and writes state.
int64 service_movie_playback(int64 arg_1) {
    uint64 current_tv_next_open_at;
    int128 wide_1; // rcx OVERLAPPED
    uint32 value_1;
    int64 current_tv_video_decoder;
    int64 value_2;
    uint64 current_tv_channel_mark_address;
    uint32 game_memory;
    int64 current_tv_video_stream;
    int64 current_tv_video_decoder_2;
    Vec128 current_game_memory;
    int128 wide_2;
    int64 current_tv_video_stream_2;
    int64 current_tv_video_decoder_3;
    Vec256 vector_1;
    int64 current_tv_video_stream_3;
    int64 current_tv_video_decoder_4;
    int value_3;
    bool value_4;
    int64 current_tv_video_stream_4;
    int64 current_tv_video_decoder_5;
    float amount_1;
    int64 current_tv_video_decoder_6;
    int64 current_tv_video_stream_5; // r15 OVERLAPPED
    int64 value_5;
    uint64 value_6;
    int64 value_7;
    int64 value_8;
    int64 current_tv_requested_start_ms;
    int64 current_tv_position_ms;
    int64 value_9;
    int64 value_10;
    int value_11;
    int64 current_tv_video_stream_6;
    int value_12;
    int value_13;
    int value_14;
    char *text_1;
    char value_15;
    int value_16;
    char value_17;
    bool value_18;
    int value_19;
    char value_20;
    int value_21;
    int value_22;
    char value_23;
    bool value_24;
    int value_25;
    char *current_tv_channel_table;
    char *text_2;
    char *text_3;
    char *text_4;
    int value_26;
    int64 value_27;
    uint64 *started;
    int64 current_tv_video_stream_7;
    int64 value_28;
    int64 value_29; // rdx OVERLAPPED
    uint64 value_30;
    int value_31;
    int value_32;
    uint32 value_33;
    int value_34;
    int value_35;
    uint64 value_36;
    uint64 value_37;
    int value_38;
    uint64 value_39;
    bool value_40;
    int64 value_41;
    uint64 value_42;
    int64 value_43;
    int64 value_44;
    uint64 value_45;
    uint32 value_46;
    int value_47;
    uint64 value_48;
    int64 value_49;
    int64 value_50;
    int64 value_51;
    int64 value_52;
    int64 value_53;
    uint64 value_54;
    int64 value_55;
    uint32 value_56;
    uint64 value_57;
    int64 current_tv_audio_samples_written;
    int64 current_tv_audio_position;
    int64 value_58;
    int64 value_59;
    uint32 current_tv_requested_start_ms_2;
    uint32 current_tv_requested_start_ms_3;
    int64 value_60;
    int value_61;
    uint32 current_tv_requested_start_ms_4;
    uint32 current_tv_requested_start_ms_5;
    int value_62;
    int64 value_63;
    uint32 current_tv_requested_start_ms_6;
    int64 current_tv_video_stream_8;
    int value_64;
    uint32 current_tv_requested_start_ms_7;
    int64 value_65;
    int64 value_66;
    int value_67;
    uint32 value_68;
    int value_69;
    int64 value_70;
    float *pointer_1;
    uint32 value_71;
    int game_memory_direct;
    int64 current_tv_channel_mark_address_2;
    float amount_2;
    int value_72;
    uint32 value_73;
    int64 value_74;
    int64 value_75;
    uint64 value_76;
    int value_77;
    int value_78;
    int value_79;
    int64 value_80;
    BOOL value_81;
    uint32 value_82;
    int value_83;
    int64 text;
    int64 value_84;
    uint32 value_85;
    int game_memory_direct_2;
    float amount_3;
    int16 value_86;
    uint64 value_87;
    float *pointer_2;
    uint32 value_88;
    uint32 value_89;
    int game_memory_direct_3;
    float amount_4;
    int64 current_tv_channel_mark_address_3;
    uint64 value_90;
    float *pointer_3;
    uint32 value_91;
    uint32 value_92;
    int game_memory_direct_4;
    int current_tv_first_entry_index;
    float amount_5;
    uint64 value_93;
    float *pointer_4;
    uint32 value_94;
    uint32 value_95;
    int game_memory_direct_5;
    uint64 value_96;
    int64 value_97;
    int64 current_tv_position_ms_2;
    int value_98;
    int value_99;
    int64 current_tv_video_decoder_7;
    int64 current_tv_video_stream_9;
    int64 value_100;
    uint32 value_101;
    void *pointer_5;
    void *malloc_thunk_2;
    bool value_102;
    uint64 value_103;
    void *malloc_thunk_3;
    bool value_104;
    void *malloc_thunk_4;
    void *malloc_thunk_5;
    char value_105;
    void *malloc_thunk_6;
    char value_106;
    uint32 value_107;
    int value_108;
    int value_109;
    void *current_tv_channel_table_2;
    int64 value_110;
    char value_111;
    bool value_112;
    char value_113;
    uint32 value_114;
    int64 text_5;
    int64 value_115;
    int64 value_116;
    int64 value_117;
    int64 value_118;
    int value_119;
    int64 current_tv_video_stream_10;
    int64 value_120;
    int64 value_121;
    int64 current_tv_video_decoder_8;
    float amount_6;
    char *text_6;
    int64 value_122;
    int64 value_123;
    uint64 value_124;
    int64 value_125;
    uint64 value_126;
    int128 wide_3;
    int64 value_127; // rcx OVERLAPPED
    int64 value_128;
    int64 value_129;
    uint64 value_130;
    char *text_7;
    int64 value_131;
    int128 wide_4;
    int64 value_132; // rcx OVERLAPPED
    uint64 value_133;
    int64 value_134;
    char *text_8;
    char *text_9;
    char *text_10;
    int64 value_135;
    char s[16];
    uint8 tp[20];
    int value_136;
    float amount_7;
    int value_137;
    int value_138;
    uint16 value_139;
    uint16 value_140;
    int value_141;
    int value_142;
    int value_143;
    int value_144;
    uint32 value_145;
    int value_146;
    int value_147;
    uint32 value_148;
    uint64 value_149;
    uint32 value_150;
    int64 current_tv_requested_start_ms_8;
    uint64 buffer_1[3];
    int64 value_151;
    int64 value_152;
    int64 value_153;
    uint32 value_154;
    int64 value_155;
    int64 value_156;

    clock_gettime(4, tp);
    current_tv_next_open_at = tv_next_open_at;
    *((uint64 *)&wide_1 + 1) = (1000000LL * *(uint64 *)tp + *(uint64 *)&tp[8] / 0x3E8uLL) / 0x3E8;
    if (!tv_video_stream && (uint64)tv_next_open_at > *((uint64 *)&wide_1 + 1))
        return (uint32)(tv_next_open_at - DWORD2(wide_1));
    if ((uint64)tv_next_open_at > *((uint64 *)&wide_1 + 1)) {
        current_tv_channel_mark_address = tv_channel_mark_address;
        if (tv_channel_mark_address)
            goto LABEL_20;
        return 250;
    }
    tv_next_open_at = *((uint64 *)&wide_1 + 1) + 250LL;
    current_tv_video_decoder = tv_video_decoder;
    if (tv_video_decoder && AT(uint32, tv_video_decoder, 20) && AT(uint32, tv_video_decoder, 24)) {
        pthread_join(*(void **)tv_video_decoder, 0);
        pthread_join(*(void **)(current_tv_video_decoder + 8), 0);
        free_stream_player(current_tv_video_decoder);
        tv_video_decoder = 0;
    }
    value_2 = arg_1 + 65408;
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct(value_2, tp, 0x10u, 0))
            goto LABEL_22;
    } else if ((uint32)read_game_memory((void *)pid, value_2, tp, 16)) {
        goto LABEL_22;
    }
    if (*(uint32 *)tp == 827151956) {
        current_tv_channel_mark_address = *(uint64 *)&tp[8];
        if (*(uint64 *)&tp[8] >= 0x10000u && (*(uint16 *)&tp[8] & 0xFFF) == 0) {
            if (*(uint64 *)&tp[8] != tv_channel_mark_address)
                goto LABEL_23;
            goto LABEL_19;
        }
    }
LABEL_22:
    current_tv_channel_mark_address = 0;
    *(uint64 *)&tp[8] = 0;
    if (!tv_channel_mark_address) {
    LABEL_19:
        if (current_tv_channel_mark_address)
            goto LABEL_20;
        return 250;
    }
LABEL_23:
    current_tv_video_stream = tv_video_stream;
    if (tv_video_stream) {
        AT(uint32, tv_video_stream, 16) = 1;
        if (AT(uint32, current_tv_video_stream, 160) >= 0 && *(uint64 *)&ymmword_401A638.m256_f32[4] != 0)
            (*(void (**)(void))&ymmword_401A638.m256_f32[4])();
        tv_video_stream = 0;
        current_tv_video_decoder_2 = tv_video_decoder;
        if (tv_video_decoder) {
            value_156 = *((uint64 *)&wide_1 + 1);
            pthread_join(*(void **)tv_video_decoder, 0);
            pthread_join(*(void **)(current_tv_video_decoder_2 + 8), 0);
            *((uint64 *)&wide_1 + 1) = value_156;
            free_stream_player(current_tv_video_decoder_2);
        }
        current_tv_channel_mark_address = *(uint64 *)&tp[8];
        tv_video_decoder = current_tv_video_stream;
        LOW32(tv_playback_flags) = 0;
    }
    tv_channel_mark_address = current_tv_channel_mark_address;
    tv_publish_state = 0;
    if (!current_tv_channel_mark_address)
        return 250;
LABEL_20:
    if (is_direct_memory_access_enabled)
        game_memory = copy_game_memory_direct(current_tv_channel_mark_address, tp, 0x7Cu, 0);
    else
        game_memory = read_game_memory((void *)pid, current_tv_channel_mark_address, tp, 124);
    current_game_memory = (Vec128)game_memory;
    current_game_memory.m128i_i32[1] = *(uint32 *)tp;
    wide_2 = *(uint128 *)&PUT_DOWN(v_punpcklqdq(current_game_memory, *(Vec128 *)&tp[4])) ^ television_block_ab8680;
    if (!v_ptestz((Vec128)wide_2, (Vec128)wide_2) || value_141 != 966656 || value_142 != 0x20000 || value_139 > 0x400u ||
        (uint16)(value_140 - 1025) < 0xFC0Fu || value_139 < 0x10u ||
        value_140 * value_139 + ((value_140 * (uint32)value_139) >> 1) >= 0xEC001) {
        if (tv_publish_state)
            log_tv_message("block: control page not ours any more, let go");
        current_tv_video_stream_2 = tv_video_stream;
        if (tv_video_stream) {
            AT(uint32, tv_video_stream, 16) = 1;
            if (AT(uint32, current_tv_video_stream_2, 160) >= 0 && *(uint64 *)&ymmword_401A638.m256_f32[4] != 0)
                (*(void (**)(void))&ymmword_401A638.m256_f32[4])();
            tv_video_stream = 0;
            current_tv_video_decoder_3 = tv_video_decoder;
            if (tv_video_decoder) {
                pthread_join(*(void **)tv_video_decoder, 0);
                pthread_join(*(void **)(current_tv_video_decoder_3 + 8), 0);
                free_stream_player(current_tv_video_decoder_3);
            }
            tv_video_decoder = current_tv_video_stream_2;
            LOW32(tv_playback_flags) = 0;
        }
        tv_publish_state = 0;
        DWORD1(tv_queued_entry) = -2;
        return 250;
    }
    if (!tv_publish_state) {
        *(uint128 *)vector_1.m256i_i8 = 0u;
        vector_1.m256i_i64[2] = 0;
        vector_1.m256i_i64[3] = 0;
        *(uint128 *)&ymmword_35E71AC.m256_f32[7] = 0u;
        data_35e71d8 = *(uint128 *)&vector_1.m256i_u64[2];
        *(uint128 *)ymmword_35E714C.m256_f32 = 0u;
        *(uint128 *)&ymmword_35E714C.m256_f32[4] = *(uint128 *)&vector_1.m256i_u64[2];
        *(uint128 *)ymmword_35E71AC.m256_f32 = 0u;
        *(uint128 *)&ymmword_35E71AC.m256_f32[4] = *(uint128 *)&vector_1.m256i_u64[2];
        *(uint128 *)ymmword_35E718C.m256_f32 = 0u;
        *(uint128 *)&ymmword_35E718C.m256_f32[4] = *(uint128 *)&vector_1.m256i_u64[2];
        *(uint128 *)ymmword_35E716C.m256_f32 = 0u;
        *(uint128 *)&ymmword_35E716C.m256_f32[4] = *(uint128 *)&vector_1.m256i_u64[2];
        *(uint128 *)ymmword_35E712C.m256_f32 = 0u;
        *(uint128 *)&ymmword_35E712C.m256_f32[4] = *(uint128 *)&vector_1.m256i_u64[2];
        tv_published_block_e = v256_pcmpeqd(vector_1, vector_1);
        tv_published_block_a = (Vec256)tv_published_block_e;
        tv_published_block_b = (Vec256)tv_published_block_e;
        tv_published_block_c = (Vec256)tv_published_block_e;
        television_block_35e7248 = (Vec256)tv_published_block_e;
        television_data_35e7284 = (Vec256)tv_published_block_e;
        ymmword_35E714C.m256_f32[2] = NAN;
        tv_publish_state = 1;
        DWORD1(tv_queued_entry) = -2;
        tv_last_request_serial = value_138;
        tv_playback_thread_value = *(uint32 *)&tp[12];
        tv_stream_started_at = *((uint64 *)&wide_1 + 1);
        load_tv_playlists();
        ymmword_35E712C.m256_f32[3] = 0.0;
        *(uint64 *)ymmword_35E712C.m256_f32 = 0x2534D5654LL;
        log_tv_message("block: 0x%lx taken, view %ux%u", tv_channel_mark_address, value_139, value_140);
    }
    if (*(uint32 *)&tp[12] != tv_playback_thread_value) {
        tv_playback_thread_value = *(uint32 *)&tp[12];
        tv_stream_started_at = *((uint64 *)&wide_1 + 1);
    }
    if (current_tv_next_open_at <= *((uint64 *)&wide_1 + 1))
        ++LOW32(ymmword_35E712C.m256_f32[2]);
    if (value_138 != tv_last_request_serial) {
        tv_last_request_serial = value_138;
        current_tv_video_stream_3 = tv_video_stream;
        if (tv_video_stream) {
            AT(uint32, tv_video_stream, 16) = 1;
            if (AT(uint32, current_tv_video_stream_3, 160) >= 0 && *(uint64 *)&ymmword_401A638.m256_f32[4] != 0)
                (*(void (**)(void))&ymmword_401A638.m256_f32[4])();
            tv_video_stream = 0;
            current_tv_video_decoder_4 = tv_video_decoder;
            if (tv_video_decoder) {
                pthread_join(*(void **)tv_video_decoder, 0);
                pthread_join(*(void **)(current_tv_video_decoder_4 + 8), 0);
                free_stream_player(current_tv_video_decoder_4);
            }
            tv_video_decoder = current_tv_video_stream_3;
            LOW32(tv_playback_flags) = 0;
        }
        DWORD1(tv_queued_entry) = -2;
        load_tv_playlists();
    }
    value_3 = -1;
    value_4 = *(uint32 *)&tp[16] != 0 && (uint64)(*((uint64 *)&wide_1 + 1) - tv_stream_started_at) < 0xBB8;
    if (value_4 && LOW32(ymmword_35E712C.m256_f32[7]) && value_137 == LOW32(ymmword_35E712C.m256_f32[6]))
        value_3 = value_136 < 0 || (uint32)value_136 >= LOW32(ymmword_35E712C.m256_f32[7]) ? -1 : value_136;
    current_tv_video_stream_4 = tv_video_stream;
    if (tv_video_stream && (AT(uint32, tv_video_stream, 48) != value_139 || AT(uint32, tv_video_stream, 52) != value_140))
        DWORD1(tv_queued_entry) = -2;
    if (LOW32(ymmword_35E712C.m256_f32[7]) != 0 && value_4) {
        if (value_3 != DWORD1(tv_queued_entry) || value_3 >= 0 && LOW32(amount_7) != HIGH32(tv_queued_entry)) {
            if (tv_video_stream) {
                AT(uint32, tv_video_stream, 16) = 1;
                if (AT(uint32, current_tv_video_stream_4, 160) >= 0 && *(uint64 *)&ymmword_401A638.m256_f32[4] != 0)
                    (*(void (**)(void))&ymmword_401A638.m256_f32[4])();
                tv_video_stream = 0;
                current_tv_video_decoder_5 = tv_video_decoder;
                if (tv_video_decoder) {
                    value_156 = *((uint64 *)&wide_1 + 1);
                    pthread_join(*(void **)tv_video_decoder, 0);
                    pthread_join(*(void **)(current_tv_video_decoder_5 + 8), 0);
                    *((uint64 *)&wide_1 + 1) = value_156;
                    free_stream_player(current_tv_video_decoder_5);
                }
                tv_video_decoder = current_tv_video_stream_4;
                LOW32(tv_playback_flags) = 0;
            }
            tv_retry_at = 0;
            tv_queued_entry = (int128)AS(long, v_shufps((Vec128)(uint32)value_3, (Vec128)LOW32(amount_7), 17));
            LOW32(ymmword_35E714C.m256_f32[2]) = value_3;
            ymmword_35E714C.m256_f32[3] = amount_7;
            *(uint64 *)&ymmword_35E712C.m256_f32[4] = 0;
            if (value_3 < 0) {
                LOW32(ymmword_35E712C.m256_f32[3]) = 2;
            } else {
                LOW32(ymmword_35E712C.m256_f32[3]) = 3;
                ++LOW32(ymmword_35E716C.m256_f32[0]);
                LOW8(ymmword_35E718C.m256_f32[7]) = 0;
                *(uint64 *)&ymmword_35E716C.m256_f32[5] = 0;
                *(uint128 *)&ymmword_35E716C.m256_f32[1] = 0u;
            }
        }
    } else {
        LOW32(amount_1) = value_4;
        if (DWORD1(tv_queued_entry) != -2 || LOW32(ymmword_35E712C.m256_f32[3]) != value_4) {
            if (tv_video_stream) {
                AT(uint32, tv_video_stream, 16) = 1;
                if (AT(uint32, current_tv_video_stream_4, 160) >= 0 && *(uint64 *)&ymmword_401A638.m256_f32[4] != 0)
                    (*(void (**)(void))&ymmword_401A638.m256_f32[4])();
                tv_video_stream = 0;
                current_tv_video_decoder_6 = tv_video_decoder;
                if (tv_video_decoder) {
                    value_156 = *((uint64 *)&wide_1 + 1);
                    pthread_join(*(void **)tv_video_decoder, 0);
                    pthread_join(*(void **)(current_tv_video_decoder_6 + 8), 0);
                    *((uint64 *)&wide_1 + 1) = value_156;
                    free_stream_player(current_tv_video_decoder_6);
                }
                tv_video_decoder = current_tv_video_stream_4;
                LOW32(tv_playback_flags) = 0;
            }
            DWORD1(tv_queued_entry) = -2;
            ymmword_35E712C.m256_f32[3] = amount_1;
            ymmword_35E714C.m256_f32[2] = NAN;
        }
    }
    current_tv_video_stream_5 = tv_video_stream;
    if (tv_video_stream) {
        if (AT(uint32, tv_video_stream, 24)) {
            if (!AT(uint32, tv_video_stream, 20) && !AT(uint32, tv_video_stream, 16)) {
                AT(uint32, tv_video_stream, 16) = 1;
                if (AT(uint32, current_tv_video_stream_5, 160) >= 0 && *(uint64 *)&ymmword_401A638.m256_f32[4] != 0) {
                    (*(void (**)(void))&ymmword_401A638.m256_f32[4])();
                    current_tv_video_stream_5 = tv_video_stream;
                }
            }
        }
    } else {
        current_tv_video_stream_5 = 0;
    }
    clock_gettime(4, buffer_1);
    value_5 = buffer_1[1] >> 3;
    value_6 = ((buffer_1[1] >> 3) * (uint128)0x20C49BA5E353F7CFuLL) >> 64;
    if (tv_channel_table) {
        LOW32(value_5) = tv_first_entry_index;
        if (SDWORD1(tv_queued_entry) >= tv_first_entry_index) {
            LOW32(value_5) = tv_current_entry_info + tv_first_entry_index;
            if (DWORD1(tv_queued_entry) < (uint32)(tv_current_entry_info + tv_first_entry_index) &&
                DWORD1(tv_queued_entry) < *((uint32 *)tv_channel_table + 37376)) {
                value_5 = (int64)SDWORD1(tv_queued_entry) << 6;
                if (*((uint8 *)tv_channel_table + value_5 + 2102) == 5) {
                    value_7 = 1000000LL * buffer_1[0];
                    if (DWORD1(tv_queued_entry) != DWORD2(tv_current_entry_info) ||
                        (LOW32(value_5) = HIGH32(tv_queued_entry), HIGH32(tv_queued_entry) != television_int_35e73a4)) {
                        if (DWORD2(tv_current_entry_info) == -2)
                            tv_last_time_step = value_145 >> 8;
                        DWORD2(tv_current_entry_info) = DWORD1(tv_queued_entry);
                        television_int_35e73a4 = HIGH32(tv_queued_entry);
                        start_movie_entry(SDWORD1(tv_queued_entry),
                                          1000LL * *(int *)(tv_resume_positions + 4LL * (DWORD1(tv_queued_entry) - tv_first_entry_index)),
                                          0, *((int64 *)&wide_1 + 1));
                    }
                    if ((uint32)tv_playback_flags != 0 && current_tv_video_stream_5 != 0) {
                        value_8 = -14400;
                        current_tv_requested_start_ms = tv_requested_start_ms;
                        if (!value_144)
                            value_8 = 0;
                        value_5 = (uint128)(0x2AAAAAAAAAAAAAABLL * (int128)(tv_audio_samples_written + value_8)) >> 64;
                        current_tv_position_ms = tv_requested_start_ms + (tv_audio_samples_written + value_8) / 48;
                        tv_position_ms = current_tv_position_ms;
                    } else {
                        current_tv_position_ms = tv_position_ms;
                        current_tv_requested_start_ms = tv_requested_start_ms;
                    }
                    if (current_tv_position_ms < current_tv_requested_start_ms) {
                        current_tv_position_ms = current_tv_requested_start_ms;
                        tv_position_ms = current_tv_requested_start_ms;
                    }
                    value_42 = value_6 >> 4;
                    if (current_tv_video_stream_5) {
                        if (AT(uint32, current_tv_video_stream_5, 28)) {
                            value_5 = AT(uint64, current_tv_video_stream_5, 144) / 1000LL;
                            value_153 = value_5;
                        } else {
                            value_153 = 0;
                        }
                        if ((uint32)tv_playback_flags == 0 && AT(uint32, current_tv_video_stream_5, 28) != 0) {
                            value_5 = AT(uint64, current_tv_video_stream_5, 152) / 1000LL;
                            if (value_5 != current_tv_requested_start_ms) {
                                current_tv_position_ms = AT(uint64, current_tv_video_stream_5, 152) / 1000LL;
                                tv_position_ms = current_tv_position_ms;
                                tv_requested_start_ms = value_5;
                            }
                        }
                    } else {
                        value_153 = 0;
                    }
                    value_155 = value_7 + value_42;
                    value_77 = (value_145 >> 8) - tv_last_time_step;
                    if (value_145 >> 8 != tv_last_time_step) {
                        value_78 = (uint8)value_145;
                        tv_last_time_step = value_145 >> 8;
                        log_tv_message("movies: command %d at %d s", (uint8)value_145, (int)current_tv_position_ms / 1000);
                        value_79 = DWORD1(tv_current_entry_info);
                        if (SDWORD1(tv_current_entry_info) < 0)
                            value_78 = 0;
                        if (value_78 == 3) {
                            if (HIGH32(tv_entry_change_state)) {
                            LABEL_331:
                                value_80 = 0;
                                value_81 = 0;
                            LABEL_332:
                                start_movie_entry(value_79, value_80, value_81, *((int64 *)&wide_1 + 1));
                                goto LABEL_411;
                            }
                            LOW8(tv_entry_change_state) = tv_entry_change_state ^ 1;
                            tv_duration_value = value_155;
                            tv_progress_saved_at = *((uint64 *)&wide_1 + 1);
                        } else if ((uint32)(value_78 - 11) >= 2 && (value_78 & 0xFFFFFFFC) != 4) {
                            switch (value_78) {
                            case 10:
                                value_99 = tv_entry_number_base + 4;
                                if (tv_entry_number_base + 1 >= 0)
                                    value_99 = tv_entry_number_base + 1;
                                LOW32(value_5) = -(value_99 & 0xFFFFFFFC);
                                tv_entry_number_base += value_5 + 1;
                                break;
                            case 9:
                                if (tv_position_ms <= 10000) {
                                    value_98 = tv_first_entry_index + tv_current_entry_info;
                                    if (SDWORD1(tv_current_entry_info) < tv_first_entry_index + (int)tv_current_entry_info)
                                        value_98 = DWORD1(tv_current_entry_info);
                                    if (SDWORD1(tv_current_entry_info) <= tv_first_entry_index)
                                        value_98 = tv_first_entry_index + tv_current_entry_info;
                                    value_79 = value_98 - 1;
                                }
                                goto LABEL_331;
                            case 8:
                                current_tv_first_entry_index = tv_first_entry_index;
                                if (DWORD1(tv_current_entry_info) + 1 < tv_first_entry_index + (int)tv_current_entry_info)
                                    current_tv_first_entry_index = DWORD1(tv_current_entry_info) + 1;
                                if (DWORD1(tv_current_entry_info) + 1 < tv_first_entry_index)
                                    current_tv_first_entry_index = tv_first_entry_index;
                                if (current_tv_first_entry_index >= 0) {
                                    value_79 = current_tv_first_entry_index;
                                    goto LABEL_331;
                                }
                                break;
                            }
                        } else {
                            value_82 = value_77 & 0xFFFFFF;
                            if ((uint32)(value_78 - 4) >= 4) {
                                value_83 = -1000;
                                if (value_78 == 11)
                                    value_83 = 1000;
                            } else {
                                value_83 = television_data_ab78f0[value_78 - 4];
                            }
                            value_97 = 60;
                            if (value_82 < 0x3C)
                                value_97 = value_82;
                            value_80 = current_tv_position_ms + value_83 * value_97;
                            if (value_83 > 0) {
                                if (value_153) {
                                    current_tv_position_ms_2 = value_153 - 3000;
                                    if (value_80 > value_153 - 3000) {
                                        if (tv_position_ms > current_tv_position_ms_2)
                                            current_tv_position_ms_2 = tv_position_ms;
                                        value_80 = current_tv_position_ms_2;
                                    }
                                }
                            }
                            if (!HIGH32(tv_entry_change_state)) {
                                value_81 = LOW32(ymmword_35E712C.m256_f32[3]) == 4;
                                goto LABEL_332;
                            }
                        }
                    }
                LABEL_411:
                    if (HIGH32(tv_current_entry_info)) {
                        current_tv_video_decoder_7 = tv_video_decoder;
                        if (tv_video_decoder) {
                            if (!AT(uint32, tv_video_decoder, 20) || !AT(uint32, tv_video_decoder, 24)) {
                                value_100 = value_155;
                                goto LABEL_426;
                            }
                            pthread_join(*(void **)tv_video_decoder, 0);
                            pthread_join(*(void **)(current_tv_video_decoder_7 + 8), 0);
                            free_stream_player(current_tv_video_decoder_7);
                            tv_video_decoder = 0;
                        }
                        current_tv_video_stream_9 = tv_video_stream;
                        value_100 = value_155;
                        if (tv_video_stream) {
                        LABEL_427:
                            value_108 = DWORD1(tv_current_entry_info);
                            if (!current_tv_video_stream_9 && !HIGH32(tv_current_entry_info) &&
                                (SDWORD1(tv_current_entry_info) & 0x80000000) == 0 && !HIGH32(tv_entry_change_state))
                                HIGH32(tv_entry_change_state) = 1;
                            LOW8(value_5) = 1;
                            if (!current_tv_video_stream_5)
                                goto LABEL_486;
                            if (AT(uint32, current_tv_video_stream_5, 24)) {
                                if ((value_109 = AT(uint32, current_tv_video_stream_5, 36), value_109 != 6) ||
                                    AT(uint32, current_tv_video_stream_5, 74092) == AT(uint32, current_tv_video_stream_5, 74088) &&
                                        AT(uint32, current_tv_video_stream_5, 74108) == AT(uint32, current_tv_video_stream_5, 74104) ||
                                    (uint64)(*((uint64 *)&wide_1 + 1) - tv_play_requested_at) >= 0xBB9) {
                                    current_tv_channel_table_2 = tv_channel_table;
                                    value_110 = (int64)SDWORD1(tv_current_entry_info) << 6;
                                    value_111 = *((uint8 *)tv_channel_table + value_110 + 2103);
                                    value_112 = (uint32)tv_playback_flags == 0 || value_109 != 6;
                                    value_113 = value_111 & 0xFD | (2 * ((uint32)tv_playback_flags == 0));
                                    *((uint8 *)tv_channel_table + value_110 + 2103) = value_113;
                                    if (value_113 != value_111) {
                                        value_114 = (value_108 << 6) + 10295;
                                        if (tv_channel_mark_address != 0 && value_114 >= 0x1000 &&
                                            (uint32)((value_108 << 6) + 10296) < 0x130001 && (value_108 << 6) + 10296 >= value_114) {
                                            text_5 = (int64)current_tv_channel_table_2 + value_110 + 2103;
                                            value_115 = value_114 + tv_channel_mark_address;
                                            if (is_direct_memory_access_enabled)
                                                copy_game_memory_direct(value_115, text_5, 1u, 1);
                                            else
                                                write_game_memory((void *)pid, value_115, text_5, 1);
                                        }
                                    }
                                    if (value_112 || (tv_position_ms = 0, value_119 = value_108, tv_entry_number_base != 1) &&
                                                         (tv_entry_number_base == 3 ||
                                                          ((value_119 = value_108 + 1, value_108 + 1 < tv_first_entry_index) ||
                                                           value_119 >= tv_first_entry_index + (int)tv_current_entry_info) &&
                                                              (value_119 = tv_first_entry_index, tv_entry_number_base != 2))) {
                                        log_tv_message("movies: %d ended (error %d), next %d", value_108,
                                                       AT(uint32, current_tv_video_stream_5, 36), -1);
                                    } else {
                                        log_tv_message("movies: %d ended (error %d), next %d", value_108,
                                                       AT(uint32, current_tv_video_stream_5, 36), value_119);
                                        if (value_119 >= 0) {
                                            start_movie_entry(value_119, 0, 1, *((int64 *)&wide_1 + 1));
                                        LABEL_485:
                                            LOW8(value_5) = 1;
                                            tv_video_stream = 0;
                                        LABEL_486:
                                            current_tv_video_stream_5 = 0;
                                        LABEL_487:
                                            if ((SDWORD1(tv_current_entry_info) & 0x80000000) == 0 && !HIGH32(tv_entry_change_state)) {
                                                LOW32(value_156) = value_5;
                                                text_6 = "%d:%02d";
                                                value_122 = tv_position_ms / 1000;
                                                current_tv_requested_start_ms_8 = tv_position_ms / 1000;
                                                value_123 = (uint128)(0x20C49BA5E353F7CFLL * (int128)value_153) >> 64;
                                                value_124 = (uint64)value_123 >> 63;
                                                value_125 = value_123 >> 7;
                                                if (tv_position_ms < 3600000) {
                                                    value_127 = tv_position_ms / 60000 % 60;
                                                    value_128 = value_122 % 60;
                                                    value_129 = value_128;
                                                } else {
                                                    text_6 = "%d:%02d:%02d";
                                                    value_126 = (uint64)(((uint64)value_122 * (uint128)0LL) >> 64) >> 5;
                                                    *(uint128 *)(&value_127 - 1) = value_126;
                                                    wide_3 = 0x888888888888889uLL;
                                                    value_128 = -60LL * value_126;
                                                    value_129 =
                                                        value_126 -
                                                        60 * ((uint64)(*(uint128 *)(&value_127 - 1) * 0x888888888888889LL) >> 64 >> 1);
                                                }
                                                value_130 = value_124 + value_125;
                                                snprintf((char *)buffer_1, 0x10u, text_6, value_127, value_129, value_128);
                                                text_7 = "%d:%02d";
                                                if (value_153 < 3600000) {
                                                    value_131 = value_153;
                                                    value_132 = value_153 / 60000 % 60;
                                                    value_133 = (int64)value_130 % 60;
                                                    value_134 = (int64)value_130 % 60;
                                                } else {
                                                    text_7 = "%d:%02d:%02d";
                                                    value_131 = value_153;
                                                    *(uint128 *)(&current_tv_video_stream_5 - 1) = 0x8888888888888889LL;
                                                    *(uint128 *)(&value_132 - 1) = value_130 / 0x3C;
                                                    wide_4 = 0x888888888888889uLL;
                                                    value_133 = value_130 % 0x3C;
                                                    value_134 =
                                                        value_130 / 0x3C -
                                                        60 * ((uint64)(*(uint128 *)(&value_132 - 1) * 0x888888888888889LL) >> 64 >> 1);
                                                }
                                                snprintf(s, 0x10u, text_7, value_132, value_134, value_133);
                                                text_8 = "?";
                                                text_9 = ", paused";
                                                if ((uint64)(value_131 + 999) >= 0x7CF)
                                                    text_8 = s;
                                                if (!(uint32)tv_entry_change_state)
                                                    text_9 = &byte_a816a4;
                                                if ((uint8)value_156) {
                                                    text_10 = "...";
                                                } else {
                                                    text_10 = "...";
                                                    if (AT(uint32, current_tv_video_stream_5, 28))
                                                        text_10 = (char *)(current_tv_video_stream_5 + 76);
                                                }
                                                value_100 = value_155;
                                                snprintf((char *)&ymmword_35E718C.m256_f32[7], 0x40u, "%s / %s%s%s | %s", (char *)buffer_1,
                                                         text_8, text_9,
                                                         (char *)&television_data_b06208 +
                                                             *((int *)&television_data_b06208 + tv_entry_number_base),
                                                         text_10);
                                                LOW32(value_5) = value_156;
                                                LOW32(ymmword_35E718C.m256_f32[4]) = current_tv_requested_start_ms_8;
                                                LOW32(ymmword_35E718C.m256_f32[5]) = value_130;
                                            }
                                            LOW8(value_5) = ((uint32)tv_entry_change_state == 0) | value_5;
                                            LOW32(ymmword_35E718C.m256_f32[6]) =
                                                tv_entry_number_base | (16 * ((uint32)tv_entry_change_state != 0));
                                            if (!(uint8)value_5) {
                                                value_135 = value_100 - tv_duration_value;
                                                tv_duration_value = value_100;
                                                tv_elapsed_total += value_135;
                                                tv_play_requested_at = *((uint64 *)&wide_1 + 1);
                                                if (LOW32(ymmword_35E714C.m256_f32[4])) {
                                                    if ((uint64)(*((uint64 *)&wide_1 + 1) - tv_progress_saved_at) >= 0x3E8) {
                                                        tv_progress_saved_at = *((uint64 *)&wide_1 + 1);
                                                        LOW32(ymmword_35E714C.m256_f32[4]) += 2;
                                                    }
                                                }
                                            }
                                            value_11 = DWORD1(tv_queued_entry);
                                            value_23 = 1;
                                            goto LABEL_154;
                                        }
                                    }
                                    LOW8(value_156) = value_112;
                                    current_tv_video_stream_10 = tv_video_stream;
                                    if ((SDWORD1(tv_current_entry_info) & 0x80000000) == 0) {
                                        value_120 = tv_position_ms / 1000;
                                        if (tv_video_stream && AT(uint32, tv_video_stream, 28))
                                            value_5 = AT(uint64, tv_video_stream, 144) / 1000000LL;
                                        else
                                            value_5 = 0;
                                        value_121 = SDWORD1(tv_current_entry_info) - (int64)tv_first_entry_index;
                                        if ((int)value_120 < 15 ||
                                            value_5 && (value_5 -= 60, ((tv_position_ms / 1000) & 0x7FFFFFFF) > value_5))
                                            LOW32(value_120) = 0;
                                        if ((uint32)value_120 != *(uint32 *)(tv_resume_positions + 4 * value_121)) {
                                            *(uint32 *)(tv_resume_positions + 4 * value_121) = value_120;
                                            is_tv_playback_stopped = 1;
                                        }
                                    }
                                    if (current_tv_video_stream_10) {
                                        AT(uint32, current_tv_video_stream_10, 16) = 1;
                                        if (AT(uint32, current_tv_video_stream_10, 160) >= 0 &&
                                            *(uint64 *)&ymmword_401A638.m256_f32[4] != 0)
                                            (*(void (**)(void))&ymmword_401A638.m256_f32[4])();
                                        tv_video_stream = 0;
                                        current_tv_video_decoder_8 = tv_video_decoder;
                                        if (tv_video_decoder) {
                                            pthread_join(*(void **)tv_video_decoder, 0);
                                            pthread_join(*(void **)(current_tv_video_decoder_8 + 8), 0);
                                            value_100 = value_155;
                                            free_stream_player(current_tv_video_decoder_8);
                                        }
                                        tv_video_decoder = current_tv_video_stream_10;
                                        LOW32(tv_playback_flags) = 0;
                                    }
                                    ymmword_35E714C.m256_f32[2] = NAN;
                                    HIGH32(tv_entry_change_state) = 1;
                                    LOW32(ymmword_35E712C.m256_f32[3]) = 3 * (uint8)value_156 + 2;
                                    amount_6 = 0.0;
                                    if ((uint8)value_156) {
                                        LOW32(amount_6) = 4;
                                        if (AT(int, current_tv_video_stream_5, 36) > 0)
                                            amount_6 = AT(float, current_tv_video_stream_5, 36);
                                    }
                                    ymmword_35E712C.m256_f32[4] = amount_6;
                                    goto LABEL_485;
                                }
                            }
                            if ((uint64)(*((uint64 *)&wide_1 + 1) - television_long_35e73d0) >= 0x7531) {
                                television_long_35e73d0 = *((uint64 *)&wide_1 + 1);
                                if (SDWORD1(tv_current_entry_info) < 0)
                                    goto LABEL_454;
                                value_116 = tv_position_ms / 1000;
                                if (current_tv_video_stream_9 && AT(uint32, current_tv_video_stream_9, 28))
                                    value_117 = AT(uint64, current_tv_video_stream_9, 144) / 1000000LL;
                                else
                                    value_117 = 0;
                                value_118 = SDWORD1(tv_current_entry_info) - (int64)tv_first_entry_index;
                                if ((int)value_116 < 15 || value_117 && ((tv_position_ms / 1000) & 0x7FFFFFFF) > value_117 - 60)
                                    LOW32(value_116) = 0;
                                if ((uint32)value_116 == *(uint32 *)(tv_resume_positions + 4 * value_118)) {
                                LABEL_454:
                                    if (!is_tv_playback_stopped)
                                        goto LABEL_458;
                                } else {
                                    *(uint32 *)(tv_resume_positions + 4 * value_118) = value_116;
                                    is_tv_playback_stopped = 1;
                                }
                                save_movie_resume_positions();
                            }
                        LABEL_458:
                            LOW32(value_5) = 0;
                            goto LABEL_487;
                        }
                        HIGH32(tv_current_entry_info) = 0;
                        value_101 = value_139;
                        LOW32(value_156) = value_140;
                        value_151 = SDWORD1(tv_current_entry_info);
                        current_tv_requested_start_ms_8 = tv_requested_start_ms;
                        pointer_5 = calloc(1u, 0x1E290u);
                        if (pointer_5) {
                            current_tv_video_stream_9 = (int64)pointer_5;
                            malloc_thunk_2 = malloc_thunk(0x40000u);
                            AT(uint64, current_tv_video_stream_9, 74096) = malloc_thunk_2;
                            value_102 = malloc_thunk_2 == 0;
                            value_103 = value_101 * (uint32)value_156 + (uint64)((value_101 * (uint32)value_156) >> 1);
                            malloc_thunk_3 = malloc_thunk(value_103);
                            value_154 = value_101;
                            AT(uint64, current_tv_video_stream_9, 73992) = malloc_thunk_3;
                            value_104 = value_102 || malloc_thunk_3 == 0;
                            malloc_thunk_4 = malloc_thunk(value_103);
                            *(uint64 *)((char *)0x12120LL + current_tv_video_stream_9) = malloc_thunk_4;
                            LOW8(value_152) = malloc_thunk_4 == 0;
                            malloc_thunk_5 = malloc_thunk(value_103);
                            AT(uint64, current_tv_video_stream_9, 74040) = malloc_thunk_5;
                            value_105 = value_104 | value_152 | (malloc_thunk_5 == 0);
                            malloc_thunk_6 = malloc_thunk(value_103);
                            AT(uint64, current_tv_video_stream_9, 74064) = malloc_thunk_6;
                            value_106 = value_105 | (malloc_thunk_6 == 0);
                            snprintf(&((char *)0x1E1C8LL)[current_tv_video_stream_9], 0xC8u, "%s",
                                     &tv_entry_paths[200 * (value_151 - tv_first_entry_index)]);
                            AT(uint64, current_tv_video_stream_9, 123328) = 1000 * current_tv_requested_start_ms_8;
                            value_107 = value_154;
                            AT(uint32, current_tv_video_stream_9, 123320) = -1;
                            AT(uint32, current_tv_video_stream_9, 48) = value_107;
                            AT(uint32, current_tv_video_stream_9, 52) = value_156;
                            AT(uint32, current_tv_video_stream_9, 160) = -1;
                            pthread_attr_init(buffer_1);
                            pthread_attr_setstacksize(buffer_1, 0x100000u);
                            if (!value_106 && !pthread_create((void *)current_tv_video_stream_9, buffer_1,
                                                              (void *(*)(void *))request_stream_stop, (void *)current_tv_video_stream_9)) {
                                if (!pthread_create((void *)(current_tv_video_stream_9 + 8), buffer_1, run_movie_file_thread,
                                                    (void *)current_tv_video_stream_9)) {
                                    pthread_attr_destroy(buffer_1);
                                    value_100 = value_155;
                                    tv_video_stream = current_tv_video_stream_9;
                                    current_tv_video_stream_5 = current_tv_video_stream_9;
                                    goto LABEL_427;
                                }
                                AT(uint32, current_tv_video_stream_9, 16) = 1;
                                pthread_join(*(void **)current_tv_video_stream_9, 0);
                            }
                            pthread_attr_destroy(buffer_1);
                            free_stream_player(current_tv_video_stream_9);
                            value_100 = value_155;
                        }
                        tv_video_stream = 0;
                        HIGH32(tv_entry_change_state) = 1;
                        current_tv_video_stream_5 = 0;
                        *(uint64 *)&ymmword_35E712C.m256_f32[3] = 0x100000005LL;
                        log_tv_message("movies: no memory / thread");
                    } else {
                        value_100 = value_155;
                    }
                LABEL_426:
                    current_tv_video_stream_9 = tv_video_stream;
                    goto LABEL_427;
                }
            }
        }
    }
    if ((SDWORD1(tv_current_entry_info) & 0x80000000) == 0 || DWORD2(tv_current_entry_info) != -2) {
        if (SDWORD1(tv_current_entry_info) < 0)
            goto LABEL_125;
        value_9 = tv_position_ms / 1000;
        if (tv_video_stream && AT(uint32, tv_video_stream, 28))
            value_5 = AT(uint64, tv_video_stream, 144) / 1000000LL;
        else
            value_5 = 0;
        value_10 = SDWORD1(tv_current_entry_info) - (int64)tv_first_entry_index;
        if ((int)value_9 < 15 || value_5 && (value_5 -= 60, ((tv_position_ms / 1000) & 0x7FFFFFFF) > value_5))
            LOW32(value_9) = 0;
        if ((uint32)value_9 == *(uint32 *)(tv_resume_positions + 4 * value_10)) {
        LABEL_125:
            if (!is_tv_playback_stopped)
                goto LABEL_129;
        } else {
            *(uint32 *)(tv_resume_positions + 4 * value_10) = value_9;
            is_tv_playback_stopped = 1;
        }
        save_movie_resume_positions();
    LABEL_129:
        HIGH32(tv_entry_change_state) = 0;
        *(int128 *)((char *)&tv_current_entry_info + 4) = 0xFFFFFFFEFFFFFFFFLL;
    }
    value_11 = DWORD1(tv_queued_entry);
    current_tv_video_stream_6 = tv_video_stream;
    LOW8(value_5) = 1;
    if (SDWORD1(tv_queued_entry) < 0 || tv_video_stream == 0 || !AT(uint32, tv_video_stream, 20) || !AT(uint32, tv_video_stream, 24))
        goto LABEL_155;
    value_12 = AT(uint32, tv_video_stream, 32);
    if (value_12 == 6 || value_12 <= 0) {
        value_13 = AT(uint32, tv_video_stream, 36);
        if (value_13 != 6 && value_13 > 0) {
            value_12 = AT(uint32, tv_video_stream, 36);
        } else {
            value_14 = 1;
            if (value_13 > 0)
                value_14 = AT(uint32, tv_video_stream, 36);
            if (value_12 <= 0)
                value_12 = value_14;
        }
    }
    text_1 = (char *)tv_channel_table + 64 * (int64)SDWORD1(tv_queued_entry) + 2048;
    value_15 = *((uint8 *)tv_channel_table + 64 * (int64)SDWORD1(tv_queued_entry) + 2103);
    value_16 = AT(uint32, tv_video_stream, 44);
    if (value_16) {
        value_17 = *((uint8 *)tv_channel_table + 64 * (int64)SDWORD1(tv_queued_entry) + 2102);
        *((uint8 *)tv_channel_table + 64 * (int64)SDWORD1(tv_queued_entry) + 2102) = value_16;
        value_18 = value_17 == (char)value_16;
    } else {
        value_18 = 1;
    }
    value_19 = DWORD2(tv_queued_entry);
    value_20 = value_15 & 0xFD | (2 * (DWORD2(tv_queued_entry) == 0));
    text_1[55] = value_20;
    if (value_20 != value_15 || !value_18) {
        publish_channel_mark(value_11);
        value_19 = DWORD2(tv_queued_entry);
    }
    LOW32(ymmword_35E712C.m256_f32[3]) = 5;
    LOW32(ymmword_35E712C.m256_f32[4]) = value_12;
    LOW32(wide_1) = AT(uint32, current_tv_video_stream_6, 40);
    LOW32(ymmword_35E712C.m256_f32[5]) = wide_1;
    value_21 = 2 << tv_queued_entry;
    if ((int)tv_queued_entry >= 4)
        value_21 = 30;
    value_22 = tv_queued_entry + 1;
    value_23 = 0;
    value_24 = value_19 == 0;
    value_25 = 1;
    if (value_24)
        value_25 = value_21;
    else
        value_22 = 0;
    LOW32(tv_queued_entry) = value_22;
    DWORD2(tv_queued_entry) = 0;
    if ((value_12 & 0xFFFFFFFE) == 4)
        value_25 = 30;
    tv_retry_at = *((uint64 *)&wide_1 + 1) + 1000LL * value_25;
    log_tv_message("play: entry %d stopped: error %d (http %d), next try in %d s", DWORD1(tv_queued_entry), value_12, (uint32)wide_1,
                   value_25);
    stop_video_stream();
    value_11 = DWORD1(tv_queued_entry);
    LOW8(value_5) = 1;
LABEL_154:
    current_tv_video_stream_6 = tv_video_stream;
    if (value_23)
        goto LABEL_167;
LABEL_155:
    if (value_11 >= 0 && !current_tv_video_stream_6 && !tv_video_decoder && *((uint64 *)&wide_1 + 1) >= (uint64)tv_retry_at) {
        LOW32(ymmword_35E712C.m256_f32[3]) = 3;
        LOW32(tv_playback_flags) = 0;
        has_tv_entry_started = 0;
        television_long_35e72f8 = *((uint64 *)&wide_1 + 1);
        tv_play_requested_at = *((uint64 *)&wide_1 + 1);
        LOW32(value_156) = value_5;
        current_tv_channel_table = (char *)tv_channel_table;
        text_2 = (char *)*((uint64 *)tv_channel_table + (uint32)value_11 + 16640);
        text_3 = strstr(text_2, "://");
        text_4 = &current_tv_channel_table[64 * (uint64)(uint32)value_11 + 2048];
        if (text_3)
            value_26 = (uint32)text_3 + 3 - (uint32)text_2 + strcspn(text_3 + 3, "/?#");
        else
            value_26 = 0;
        log_tv_message("play: entry %d \"%s\": %.*s", value_11, text_4, value_26, text_2);
        if ((uint8)(*((uint8 *)tv_channel_table + 64 * (int64)SDWORD1(tv_queued_entry) + 2102) - 3) > 1u) {
            value_27 = value_139;
            started = start_video_stream(text_2, value_139, value_140);
            LOW8(value_5) = value_156;
            tv_video_stream = (int64)started;
            if (started)
                goto LABEL_167;
            *(uint64 *)&ymmword_35E712C.m256_f32[3] = 0x100000005LL;
            tv_retry_at = *((uint64 *)&wide_1 + 1) + 5000LL;
            log_tv_message("play: no memory / thread", value_27, (uint32)value_156);
        } else {
            *(uint64 *)&ymmword_35E712C.m256_f32[3] = 0x400000005LL;
            tv_retry_at = (int64)0x36EE80LL + *((uint64 *)&wide_1 + 1);
        }
        LOW8(value_5) = value_156;
    }
LABEL_167:
    current_tv_video_stream_7 = tv_video_stream;
    if (!((tv_video_stream == 0) | (uint8)value_5 ^ 1)) {
        clock_gettime(4, buffer_1);
        value_28 = 1000000LL * buffer_1[0];
        value_29 = buffer_1[1] >> 3;
        value_30 = ((buffer_1[1] >> 3) * (uint128)0x20C49BA5E353F7CFuLL) >> 64;
        if (!AT(uint32, current_tv_video_stream_7, 28))
            goto LABEL_315;
        if (!has_tv_entry_started) {
            has_tv_entry_started = 1;
            tv_audio_sample_rate = AT(uint32, current_tv_video_stream_7, 60);
            *(uint64 *)&ymmword_35E716C.m256_f32[1] = AT(uint64, current_tv_video_stream_7, 64);
            ymmword_35E716C.m256_f32[3] = AT(float, current_tv_video_stream_7, 72);
            snprintf((char *)&ymmword_35E718C.m256_f32[7], 0x40u, "%s", (char *)(current_tv_video_stream_7 + 76));
            log_tv_message("play: entry %d: %s", LOW32(ymmword_35E714C.m256_f32[2]), (char *)&ymmword_35E718C.m256_f32[7]);
        }
        value_31 = AT(uint32, current_tv_video_stream_7, 74092);
        value_32 = AT(uint32, current_tv_video_stream_7, 74088);
        value_33 = AT(uint32, current_tv_video_stream_7, 74108) - AT(uint32, current_tv_video_stream_7, 74104);
        value_34 = value_144;
        if (value_144 && !television_int_35e7324)
            ++LOW32(ymmword_35E716C.m256_f32[0]);
        value_147 = value_31;
        value_146 = value_32;
        value_35 = value_31 - value_32;
        LOW32(value_36) = value_142;
        television_int_35e7324 = value_144;
        LOW32(value_156) = value_142;
        if (value_143 != television_int_35e7350) {
            television_int_35e7350 = value_143;
            tv_position_saved_at = *((uint64 *)&wide_1 + 1);
        }
        value_37 = value_30 >> 4;
        if (value_35 == 0 || value_33 != 0)
            tv_status_published_at = *((uint64 *)&wide_1 + 1);
        value_38 = AT(uint32, current_tv_video_stream_7, 56);
        value_39 = value_28 + value_37;
        if (value_38) {
            if (!value_35) {
                is_tv_stream_opening = 0;
                if ((uint32)tv_playback_flags) {
                    LOW32(value_36) = 0;
                    goto LABEL_200;
                }
                goto LABEL_315;
            }
            if (tv_audio_sample_rate == 0 || value_33 >= 0xBB80) {
                is_tv_stream_opening = 1;
                LOW8(value_36) = 1;
                if ((uint32)tv_playback_flags)
                    goto LABEL_200;
                goto LABEL_190;
            }
            LOW32(value_36) = DWORD2(wide_1) - tv_status_published_at;
            value_40 = (uint64)(*((uint64 *)&wide_1 + 1) - tv_status_published_at) < 0x5DD;
        } else {
            value_40 = value_33 < 0xBB80;
        }
        LOW8(value_36) = !value_40;
        LOW32(value_29) = !value_40;
        is_tv_stream_opening = value_29;
        if ((uint32)tv_playback_flags)
            goto LABEL_200;
        if (!value_40) {
            if (!value_38) {
                value_41 = 0;
                goto LABEL_199;
            }
        LABEL_190:
            value_41 = *(uint64 *)(current_tv_video_stream_7 + 24LL * (AT(uint32, current_tv_video_stream_7, 74088) & 3) + 74008);
        LABEL_199:
            tv_playback_flags = 0x100000001LL;
            tv_audio_samples_written = value_41;
            tv_audio_position = 0;
            value_43 = ((uint128)(0x513CC1E098EAD65BLL * (int128)(1000000 * value_41)) >> 64) - 1000000 * value_41;
            value_44 = value_43 >> 15;
            value_36 = (uint64)value_43 >> 63;
            value_45 = value_36 + value_44;
            LOW8(value_36) = 1;
            value_29 = value_39 + value_45;
            tv_elapsed_total = value_29;
            tv_position_saved_at = *((uint64 *)&wide_1 + 1);
            television_long_35e7340 = 0;
        LABEL_200:
            value_46 = LOW32(ymmword_35E714C.m256_f32[7]) - value_143;
            if (value_144 == 0 || tv_audio_sample_rate == 0 || LOW32(ymmword_35E714C.m256_f32[7]) - value_143 > (uint32)value_156) {
                value_47 = HIGH32(tv_playback_flags);
            } else {
                value_47 = HIGH32(tv_playback_flags);
                if (LOW32(ymmword_35E714C.m256_f32[7]) == value_143 || (uint64)(*((uint64 *)&wide_1 + 1) - tv_position_saved_at) <= 0x3E7) {
                    value_49 = tv_audio_samples_written - (value_46 >> 2);
                    LOW8(wide_1) = HIGH32(tv_playback_flags) == 0;
                    value_155 = value_49;
                    LOW8(value_49) = 1;
                    if (HIGH32(tv_playback_flags) != 0 && value_33 == 0) {
                        LOW8(value_49) = 1;
                        if (LOW32(ymmword_35E714C.m256_f32[7]) != value_143) {
                            value_48 = value_155;
                            value_55 = ((uint128)(0x513CC1E098EAD65BLL * (int128)(1000000 * value_155)) >> 64) - 1000000 * value_155;
                            tv_elapsed_total = value_39 + ((uint64)value_55 >> 63) + (value_55 >> 15);
                        LABEL_224:
                            value_50 = 14400;
                            LOW8(value_49) = 1;
                            LOW32(value_152) = 0;
                        LABEL_225:
                            value_56 = 0;
                            value_149 = value_50;
                            value_155 = value_48;
                            value_57 = value_48 + value_50;
                            LOW32(value_153) = value_35;
                            if ((uint32)value_156 >= value_46)
                                value_56 = ((uint32)value_156 - value_46) >> 2;
                            value_150 = ((uint32)value_156 - value_46) >> 2;
                            current_tv_audio_samples_written = tv_audio_samples_written;
                            LOW32(current_tv_requested_start_ms_8) = (uint32)value_156 >> 2;
                            current_tv_audio_position = tv_audio_position;
                            if (value_33 != 0 && tv_audio_samples_written > tv_audio_position) {
                                value_58 = value_33;
                                if (tv_audio_samples_written - tv_audio_position < value_33)
                                    value_58 = tv_audio_samples_written - tv_audio_position;
                                AT(uint32, current_tv_video_stream_7, 74104) += value_58;
                                current_tv_audio_position += value_58;
                                value_33 -= value_58;
                                tv_audio_position = current_tv_audio_position;
                            }
                            LOW8(value_49) = value_49 ^ 1;
                            value_59 = value_57 - current_tv_audio_samples_written;
                            value_24 = value_34 == 0;
                            current_tv_requested_start_ms_2 = value_56;
                            current_tv_requested_start_ms_3 = 0x2000;
                            value_60 = value_155;
                            if (value_24)
                                current_tv_requested_start_ms_2 = current_tv_requested_start_ms_8;
                            value_151 = value_49;
                            if ((uint64)value_59 < 0x2000)
                                current_tv_requested_start_ms_3 = value_59;
                            if (current_tv_requested_start_ms_3 >= value_33)
                                current_tv_requested_start_ms_3 = value_33;
                            if (current_tv_requested_start_ms_3 >= current_tv_requested_start_ms_2)
                                current_tv_requested_start_ms_3 = current_tv_requested_start_ms_2;
                            if (value_47 && value_59 > 0 && current_tv_audio_position == current_tv_audio_samples_written &&
                                current_tv_requested_start_ms_3) {
                                value_148 = value_56;
                                value_154 = value_33;
                                value_61 = (uint16)AT(uint32, current_tv_video_stream_7, 74104);
                                current_tv_requested_start_ms_4 = 0x10000 - value_61;
                                if (current_tv_requested_start_ms_3 < 0x10000 - value_61)
                                    current_tv_requested_start_ms_4 = current_tv_requested_start_ms_3;
                                write_menu_audio((char *)(AT(uint64, current_tv_video_stream_7, 74096) + (uint32)(4 * value_61)),
                                                 current_tv_requested_start_ms_4, value_156);
                                if (0x10000 - value_61 < current_tv_requested_start_ms_3)
                                    write_menu_audio(*(char **)(current_tv_video_stream_7 + 74096),
                                                     current_tv_requested_start_ms_3 - current_tv_requested_start_ms_4, value_156);
                                AT(uint32, current_tv_video_stream_7, 74104) += current_tv_requested_start_ms_3;
                                current_tv_audio_position = tv_audio_position + current_tv_requested_start_ms_3;
                                LOW8(value_49) = value_151;
                                value_60 = value_155;
                                value_56 = value_148;
                                value_33 = value_154 - current_tv_requested_start_ms_3;
                                tv_audio_position = current_tv_audio_position;
                                tv_play_requested_at = *((uint64 *)&wide_1 + 1);
                                value_47 = HIGH32(tv_playback_flags);
                                current_tv_audio_samples_written = tv_audio_samples_written;
                            }
                            if (((uint8)value_49 & (value_47 != 0)) == 1) {
                                current_tv_requested_start_ms_5 = value_56;
                                value_62 = value_153;
                                if (current_tv_audio_samples_written < value_60) {
                                    tv_audio_samples_written = value_60;
                                    if (value_60 > current_tv_audio_position && value_33) {
                                        value_63 = value_33;
                                        if (value_60 - current_tv_audio_position < value_33)
                                            value_63 = value_60 - current_tv_audio_position;
                                        AT(uint32, current_tv_video_stream_7, 74104) += value_63;
                                        current_tv_audio_position += value_63;
                                        value_33 -= value_63;
                                        tv_audio_position = current_tv_audio_position;
                                    }
                                    current_tv_requested_start_ms_6 = 0x2000;
                                    if (!value_144)
                                        current_tv_requested_start_ms_5 = current_tv_requested_start_ms_8;
                                    if (value_149 < 0x2000)
                                        current_tv_requested_start_ms_6 = value_149;
                                    if (current_tv_requested_start_ms_6 >= value_33)
                                        current_tv_requested_start_ms_6 = value_33;
                                    if (current_tv_requested_start_ms_6 >= current_tv_requested_start_ms_5)
                                        current_tv_requested_start_ms_6 = current_tv_requested_start_ms_5;
                                    if ((current_tv_audio_position != value_60) | (uint8)value_152 || !current_tv_requested_start_ms_6) {
                                        LOW8(value_49) = value_151;
                                    } else {
                                        value_154 = value_33;
                                        current_tv_video_stream_8 = current_tv_video_stream_7;
                                        value_64 = (uint16)AT(uint32, current_tv_video_stream_7, 74104);
                                        current_tv_requested_start_ms_7 = 0x10000 - value_64;
                                        if (current_tv_requested_start_ms_6 < 0x10000 - value_64)
                                            current_tv_requested_start_ms_7 = current_tv_requested_start_ms_6;
                                        write_menu_audio((char *)(AT(uint64, current_tv_video_stream_8, 74096) + (uint32)(4 * value_64)),
                                                         current_tv_requested_start_ms_7, value_156);
                                        if (0x10000 - value_64 < current_tv_requested_start_ms_6)
                                            write_menu_audio(*(char **)(current_tv_video_stream_8 + 74096),
                                                             current_tv_requested_start_ms_6 - current_tv_requested_start_ms_7, value_156);
                                        AT(uint32, current_tv_video_stream_8, 74104) += current_tv_requested_start_ms_6;
                                        current_tv_video_stream_7 = current_tv_video_stream_8;
                                        tv_audio_position += current_tv_requested_start_ms_6;
                                        tv_play_requested_at = *((uint64 *)&wide_1 + 1);
                                        value_33 = value_154 - current_tv_requested_start_ms_6;
                                        if (!HIGH32(tv_playback_flags)) {
                                            value_62 = value_153;
                                            LOW8(value_49) = value_151;
                                            value_60 = value_155;
                                            if (!(uint32)value_153)
                                                goto LABEL_313;
                                            goto LABEL_277;
                                        }
                                        value_60 = value_155;
                                        value_62 = value_153;
                                        LOW8(value_49) = value_151;
                                        if (tv_audio_samples_written < value_155) {
                                            tv_audio_samples_written = value_155;
                                            if (!(uint32)value_153)
                                                goto LABEL_313;
                                            goto LABEL_277;
                                        }
                                    }
                                }
                                if (!value_62)
                                    goto LABEL_313;
                                goto LABEL_277;
                            }
                            value_62 = value_153;
                            if (!(uint32)value_153) {
                            LABEL_313:
                                if (value_33)
                                    television_long_35e7340 = 0;
                                goto LABEL_315;
                            }
                        LABEL_277:
                            if (*(uint64 *)(current_tv_video_stream_7 + 24LL * (AT(uint32, current_tv_video_stream_7, 74088) & 3) + 74008) >
                                value_60 + 240)
                                goto LABEL_301;
                            value_65 = current_tv_video_stream_7 + 24LL * (AT(uint32, current_tv_video_stream_7, 74088) & 3) + 73992;
                            if (value_62 != 1) {
                                value_66 = current_tv_video_stream_7 + 73992;
                                value_67 = LOW32(ymmword_35E716C.m256_f32[5]) + 1;
                                value_62 = value_147 + ~value_146;
                                do {
                                    if (*(uint64 *)(value_66 + 24LL * (((uint8)AT(uint32, current_tv_video_stream_7, 74088) + 1) & 3) +
                                                    16) > value_60)
                                        break;
                                    ++AT(uint32, current_tv_video_stream_7, 74088);
                                    LOW32(ymmword_35E716C.m256_f32[5]) = value_67;
                                    if (*(uint64 *)(value_66 + 24LL * (AT(uint32, current_tv_video_stream_7, 74088) & 3) + 16) >
                                        value_60 + 240)
                                        goto LABEL_301;
                                    ++value_67;
                                    value_65 = value_66 + 24LL * (AT(uint32, current_tv_video_stream_7, 74088) & 3);
                                    --value_62;
                                } while (value_62);
                                ++value_62;
                            }
                            value_154 = value_33;
                            value_155 = current_tv_video_stream_7;
                            value_68 = 4;
                            clock_gettime(4, buffer_1);
                            current_tv_requested_start_ms_8 = buffer_1[0];
                            value_69 = LOW32(ymmword_35E714C.m256_f32[4])++;
                            if (!tv_channel_mark_address) {
                            LABEL_297:
                                LOW32(ymmword_35E714C.m256_f32[4]) = value_69;
                            LABEL_298:
                                current_tv_video_stream_7 = value_155;
                                --value_62;
                                ++AT(uint32, value_155, 74088);
                                tv_play_requested_at = *((uint64 *)&wide_1 + 1);
                                television_long_35e7340 = 0;
                                if (LOW32(ymmword_35E712C.m256_f32[3]) != 4) {
                                    *(uint64 *)&ymmword_35E712C.m256_f32[3] = 4;
                                    DWORD2(tv_queued_entry) = 1;
                                }
                                value_33 = value_154;
                                LOW8(value_49) = value_151;
                            LABEL_301:
                                if (!((value_62 != 4) | (uint8)value_49) && !value_33) {
                                    if (tv_audio_position >= tv_audio_samples_written) {
                                        value_74 = television_long_35e7340;
                                        if (!television_long_35e7340) {
                                            value_74 = *((uint64 *)&wide_1 + 1);
                                            television_long_35e7340 = *((uint64 *)&wide_1 + 1);
                                        }
                                        LOW32(wide_1) = AT(uint32, current_tv_video_stream_7, 74088);
                                        if ((uint64)(*((uint64 *)&wide_1 + 1) - value_74) >= 0x5DD) {
                                            value_75 = *(uint64 *)(current_tv_video_stream_7 + 24 * (wide_1 & 3) + 74008) -
                                                       tv_audio_samples_written;
                                            if (value_75 >= -1919) {
                                                if (value_150) {
                                                    value_76 = value_75 + 1920;
                                                    if (value_76 >= value_150)
                                                        LOW32(value_76) = value_150;
                                                    write_menu_audio(0, value_76, value_156);
                                                }
                                            }
                                        }
                                    }
                                    goto LABEL_315;
                                }
                                goto LABEL_313;
                            }
                            LOW32(value_153) = value_62;
                            value_70 = tv_channel_mark_address + 4144;
                            pointer_1 = &ymmword_35E714C.m256_f32[4];
                            value_152 = value_65;
                            value_149 = buffer_1[1] / 0x3E8uLL;
                            do {
                                value_71 = 4096 - (value_70 & 0xFFF);
                                if (value_71 >= value_68)
                                    value_71 = value_68;
                                if (is_direct_memory_access_enabled)
                                    game_memory_direct = copy_game_memory_direct(value_70, pointer_1, value_71, 1);
                                else
                                    game_memory_direct = write_game_memory((void *)pid, value_70, pointer_1, value_71);
                                if (game_memory_direct) {
                                    value_62 = value_153;
                                    value_69 = LOW32(ymmword_35E714C.m256_f32[4]) - 1;
                                    goto LABEL_297;
                                }
                                value_70 += value_71;
                                pointer_1 = (float *)((char *)pointer_1 + value_71);
                                value_68 -= value_71;
                            } while (value_68);
                            current_tv_channel_mark_address_2 = tv_channel_mark_address;
                            amount_2 = AT(float, value_152, 8);
                            value_72 = AT(uint32, value_152, 12);
                            if (tv_channel_mark_address) {
                                value_73 = (uint32)(3 * value_72 * LOW32(amount_2)) >> 1;
                                if (value_73 == 0 || (uint32)(3 * value_72 * LOW32(amount_2)) >= 0x1D8002) {
                                    LOW16(ymmword_35E714C.m256_f32[5]) = AT(uint32, value_152, 8);
                                    HIGH16(ymmword_35E714C.m256_f32[5]) = value_72;
                                    ymmword_35E714C.m256_f32[6] = amount_2;
                                    LOW32(ymmword_35E716C.m256_f32[7]) = 1;
                                LABEL_346:
                                    value_87 = current_tv_channel_mark_address_2 + 4148;
                                    pointer_2 = &ymmword_35E714C.m256_f32[5];
                                    value_88 = 8;
                                    do {
                                        value_89 = 4096 - (value_87 & 0xFFF);
                                        if (value_89 >= value_88)
                                            value_89 = value_88;
                                        if (is_direct_memory_access_enabled)
                                            game_memory_direct_3 = copy_game_memory_direct(value_87, pointer_2, value_89, 1);
                                        else
                                            game_memory_direct_3 = write_game_memory((void *)pid, value_87, pointer_2, value_89);
                                        if (game_memory_direct_3)
                                            break;
                                        value_87 += value_89;
                                        pointer_2 = (float *)((char *)pointer_2 + value_89);
                                        value_88 -= value_89;
                                    } while (value_88);
                                    amount_4 = ymmword_35E716C.m256_f32[7];
                                    current_tv_channel_mark_address_3 = tv_channel_mark_address;
                                    goto LABEL_356;
                                }
                                text = *(uint64 *)value_152;
                                value_84 = tv_channel_mark_address + 278528;
                                do {
                                    value_85 = 4096 - (value_84 & 0xFFF);
                                    if (value_85 >= value_73)
                                        value_85 = value_73;
                                    if (is_direct_memory_access_enabled)
                                        game_memory_direct_2 = copy_game_memory_direct(value_84, text, value_85, 1);
                                    else
                                        game_memory_direct_2 = write_game_memory((void *)pid, value_84, text, value_85);
                                    if (game_memory_direct_2)
                                        break;
                                    value_84 += value_85;
                                    text += value_85;
                                    value_73 -= value_85;
                                } while (value_73);
                                current_tv_channel_mark_address_2 = tv_channel_mark_address;
                                amount_3 = AT(float, value_152, 8);
                                value_86 = AT(uint16, value_152, 12);
                                LOW16(ymmword_35E714C.m256_f32[5]) = LOW16(amount_3);
                                HIGH16(ymmword_35E714C.m256_f32[5]) = value_86;
                                ymmword_35E714C.m256_f32[6] = amount_3;
                                LOW32(ymmword_35E716C.m256_f32[7]) = 1;
                                if (tv_channel_mark_address)
                                    goto LABEL_346;
                            } else {
                                LOW16(ymmword_35E714C.m256_f32[5]) = AT(uint32, value_152, 8);
                                HIGH16(ymmword_35E714C.m256_f32[5]) = value_72;
                                ymmword_35E714C.m256_f32[6] = amount_2;
                                LOW32(ymmword_35E716C.m256_f32[7]) = 1;
                            }
                            LOW32(amount_4) = 1;
                            current_tv_channel_mark_address_3 = 0;
                        LABEL_356:
                            value_62 = value_153;
                            if (LOW32(ymmword_35E7228.m256_f32[7]) != LOW32(amount_4)) {
                                if (current_tv_channel_mark_address_3) {
                                    value_90 = current_tv_channel_mark_address_3 + 4188;
                                    pointer_3 = &ymmword_35E716C.m256_f32[7];
                                    value_91 = 4;
                                    do {
                                        value_92 = 4096 - (value_90 & 0xFFF);
                                        if (value_92 >= value_91)
                                            value_92 = value_91;
                                        if (is_direct_memory_access_enabled)
                                            game_memory_direct_4 = copy_game_memory_direct(value_90, pointer_3, value_92, 1);
                                        else
                                            game_memory_direct_4 = write_game_memory((void *)pid, value_90, pointer_3, value_92);
                                        if (game_memory_direct_4)
                                            break;
                                        value_90 += value_92;
                                        pointer_3 = (float *)((char *)pointer_3 + value_92);
                                        value_91 -= value_92;
                                    } while (value_91);
                                    current_tv_channel_mark_address_3 = tv_channel_mark_address;
                                    value_62 = value_153;
                                } else {
                                    current_tv_channel_mark_address_3 = 0;
                                }
                            }
                            LOW32(amount_5) = ++LOW32(ymmword_35E714C.m256_f32[4]);
                            ++LOW32(ymmword_35E716C.m256_f32[4]);
                            if (current_tv_channel_mark_address_3) {
                                value_93 = current_tv_channel_mark_address_3 + 4144;
                                pointer_4 = &ymmword_35E714C.m256_f32[4];
                                value_94 = 4;
                                do {
                                    value_95 = 4096 - (value_93 & 0xFFF);
                                    if (value_95 >= value_94)
                                        value_95 = value_94;
                                    if (is_direct_memory_access_enabled)
                                        game_memory_direct_5 = copy_game_memory_direct(value_93, pointer_4, value_95, 1);
                                    else
                                        game_memory_direct_5 = write_game_memory((void *)pid, value_93, pointer_4, value_95);
                                    if (game_memory_direct_5)
                                        break;
                                    value_93 += value_95;
                                    pointer_4 = (float *)((char *)pointer_4 + value_95);
                                    value_94 -= value_95;
                                } while (value_94);
                                amount_5 = ymmword_35E714C.m256_f32[4];
                                value_62 = value_153;
                            }
                            ymmword_35E7208.m256_f32[4] = amount_5;
                            *(uint64 *)&ymmword_35E7208.m256_f32[5] = *(uint64 *)&ymmword_35E714C.m256_f32[5];
                            ymmword_35E7228.m256_f32[7] = ymmword_35E716C.m256_f32[7];
                            clock_gettime(4, buffer_1);
                            value_96 = television_long_35e7360 + buffer_1[1] / 0x3E8uLL - value_149 +
                                       1000000 * (buffer_1[0] - current_tv_requested_start_ms_8);
                            television_long_35e7360 = value_96;
                            if (++television_int_35e7368 == 250) {
                                log_tv_message("play: 250 frames %ux%u, %u us a frame written, %u dropped, %u sound gaps",
                                               LOW16(ymmword_35E714C.m256_f32[5]), HIGH16(ymmword_35E714C.m256_f32[5]), value_96 / 0xFA,
                                               LOW32(ymmword_35E716C.m256_f32[5]), LOW32(ymmword_35E716C.m256_f32[6]));
                                television_int_35e7368 = 0;
                                television_long_35e7360 = 0;
                            }
                            goto LABEL_298;
                        }
                        value_48 = value_155;
                    LABEL_213:
                        if (!AT(uint32, current_tv_video_stream_7, 20) || !AT(uint32, current_tv_video_stream_7, 24)) {
                            HIGH32(tv_playback_flags) = 0;
                            if (LOW32(ymmword_35E712C.m256_f32[3]) == 4)
                                ++LOW32(ymmword_35E716C.m256_f32[6]);
                            value_47 = 0;
                            value_52 = ((uint128)(0x513CC1E098EAD65BLL * (int128)(int64)(1000000 * value_48)) >> 64) - 1000000 * value_48;
                            value_53 = value_52 >> 15;
                            value_54 = (uint64)value_52 >> 63;
                            tv_elapsed_total = value_39 + value_54 + value_53;
                            if ((uint8)value_49)
                                goto LABEL_224;
                            LOW8(value_54) = 1;
                            LOW32(value_152) = value_54;
                            goto LABEL_222;
                        }
                    LABEL_215:
                        LOW8(value_29) = 1;
                        LOW32(value_152) = value_29;
                        if (((value_47 != 0) & (uint8) ~(uint8)value_49) == 0) {
                            value_51 = ((uint128)(0x513CC1E098EAD65BLL * (int128)(int64)(1000000 * value_48)) >> 64) - 1000000 * value_48;
                            tv_elapsed_total = value_39 + ((uint64)value_51 >> 63) + (value_51 >> 15);
                            if ((uint8)value_49)
                                goto LABEL_224;
                        }
                    LABEL_222:
                        value_49 = 0;
                        value_50 = 0;
                        goto LABEL_225;
                    }
                    value_48 = value_155;
                LABEL_209:
                    if (((uint8)value_36 & (uint8)wide_1) == 1) {
                        value_47 = 1;
                        HIGH32(tv_playback_flags) = 1;
                    }
                    goto LABEL_215;
                }
            }
            value_29 = 48000 * (value_39 - tv_elapsed_total);
            wide_1 = 0u;
            value_48 = (uint64)((*(int128 *)((char *)&wide_1 - 8) * (uint128)0LL) >> 64) >> 18;
            LOW8(wide_1) = value_47 == 0;
            value_49 = 0;
            if (value_47 != 0 && value_33 == 0) {
                if (value_35) {
                    LOW8(value_36) = 1;
                    value_50 = 0;
                    LOW32(value_152) = value_36;
                    goto LABEL_225;
                }
                goto LABEL_213;
            }
            goto LABEL_209;
        }
    LABEL_315:
        if ((uint64)(*((uint64 *)&wide_1 + 1) - tv_play_requested_at) >= 0x2EE1 &&
            (!AT(uint32, tv_video_stream, 20) || !AT(uint32, tv_video_stream, 24))) {
            log_tv_message("play: entry %d: nothing for %d s, restarting", DWORD1(tv_queued_entry), 12);
            *(uint64 *)&ymmword_35E712C.m256_f32[3] = 0x600000005LL;
            tv_retry_at = *((uint64 *)&wide_1 + 1) + 1000LL;
            stop_video_stream();
        }
    }
    publish_television_state();
    value_1 = 4;
    if (!tv_video_stream)
        return 250;
    return value_1;
}

extern Vec256 ymmword_401A638;

// Saves the playback position and joins the movie threads.
void stop_movie_playback(int64 text, int64 arg_1, int64 arg_2) {
    int64 value_1, value_2, value_3, current_tv_video_stream, value_4, current_tv_video_decoder;

    if ((SDWORD1(tv_current_entry_info) & 0x80000000) == 0) {
        value_1 = tv_position_ms / 1000;
        if (tv_video_stream && AT(uint32, tv_video_stream, 28))
            value_2 = AT(uint64, tv_video_stream, 144) / 1000000LL;
        else
            value_2 = 0;
        value_3 = SDWORD1(tv_current_entry_info) - (int64)tv_first_entry_index;
        if ((int)value_1 < 15 || value_2 && ((tv_position_ms / 1000) & 0x7FFFFFFF) > value_2 - 60)
            LOW32(value_1) = 0;
        if ((uint32)value_1 != *(uint32 *)(tv_resume_positions + 4 * value_3)) {
            *(uint32 *)(tv_resume_positions + 4 * value_3) = value_1;
            is_tv_playback_stopped = 1;
            goto LABEL_14;
        }
    }
    if (is_tv_playback_stopped)
    LABEL_14:
        save_movie_resume_positions();
    current_tv_video_stream = tv_video_stream;
    HIGH32(tv_entry_change_state) = 0;
    *(int128 *)((char *)&tv_current_entry_info + 4) = 0xFFFFFFFEFFFFFFFFLL;
    if (tv_video_stream) {
        AT(uint32, tv_video_stream, 16) = 1;
        value_4 = AT(uint32, current_tv_video_stream, 160);
        if ((int)value_4 >= 0 && *(uint64 *)&ymmword_401A638.m256_f32[4] != 0)
            (*(void (**)(int64))&ymmword_401A638.m256_f32[4])(value_4);
        tv_video_stream = 0;
        current_tv_video_decoder = tv_video_decoder;
        if (tv_video_decoder) {
            pthread_join(*(void **)tv_video_decoder, 0);
            pthread_join(*(void **)(current_tv_video_decoder + 8), 0);
            free_stream_player(current_tv_video_decoder);
        }
        tv_video_decoder = current_tv_video_stream;
        LOW32(tv_playback_flags) = 0;
        goto LABEL_22;
    }
    current_tv_video_stream = tv_video_decoder;
    if (tv_video_decoder) {
    LABEL_22:
        pthread_join(*(void **)current_tv_video_stream, 0);
        pthread_join(*(void **)(current_tv_video_stream + 8), 0);
        free_stream_player(current_tv_video_stream);
        tv_video_decoder = 0;
    }
    free_thunk(ptr_);
    ptr_ = 0;
    tv_channel_mark_address = 0;
    tv_publish_state = 0;
}

extern Vec256 ymmword_35E7268;
extern Vec256 ymmword_35E71AC;

// Writes the player status block to the menu when it changes.
void publish_television_state(void) {
    int64 value_1;
    uint32 value_2, value_3;
    Vec256 *current_tv_status_block_a;

    if (tv_publish_state) {
        current_tv_status_block_a = &tv_status_block_a;
        if (memcmp(&tv_status_block_a, &tv_published_block_a, 0xBCu)) {
            if (tv_channel_mark_address) {
                value_1 = tv_channel_mark_address + 4096;
                value_2 = 188;
                do {
                    value_3 = 4096 - (value_1 & 0xFFF);
                    if (value_3 >= value_2)
                        value_3 = value_2;
                    if (is_direct_memory_access_enabled) {
                        if ((uint32)copy_game_memory_direct(value_1, current_tv_status_block_a, value_3, 1))
                            return;
                    } else if ((uint32)write_game_memory((void *)pid, value_1, current_tv_status_block_a, value_3)) {
                        return;
                    }
                    value_1 += value_3;
                    current_tv_status_block_a = (Vec256 *)((char *)current_tv_status_block_a + value_3);
                    value_2 -= value_3;
                } while (value_2);
                *(uint128 *)&ymmword_35E7268.m256_f32[7] = *(uint128 *)&ymmword_35E71AC.m256_f32[7];
                data_35e7294 = data_35e71d8;
                tv_published_block_e = tv_status_block_e;
                television_block_35e7248 = tv_status_block_d;
                tv_published_block_c = tv_status_block_c;
                tv_published_block_b = tv_status_block_b;
                tv_published_block_a = tv_status_block_a;
            }
        }
    }
}

// Decoder callback that returns the cancel flag.
int64 is_playback_cancelled(int64 arg_1) {
    return AT(uint32, arg_1, 16);
}

// ============================================================================
//  Channel Lists
// ============================================================================

extern Vec256 ymmword_35E714C;
extern Vec256 ymmword_35E712C;

// Reads the M3U files and builds the channel and group list.
int64 load_tv_playlists(void) {
    int value_1, value_4, value_21, value_28, value_34, value_47, list_movie_folder_4, value_56, value_71;
    uint64 value_2, value_3, value_6, value_9, value_11, value_14, value_15, value_17, value_18, value_19, value_20, value_27, value_29,
        value_36;
    uint64 value_37, value_38, value_39, value_40, value_41, value_42, value_43, value_45, value_55, value_60, value_61, value_62, n,
        value_74;
    uint64 value_79, value_80;
    int64 value_5, value_7, value_8, value_10, value_13, value_16, value_23, value_25, value_32, value_44, value_46, value_48, value_49,
        value_50;
    int64 value_51, value_52, value_53, value_54, k, value_57, value_58, value_59, current_tv_current_entry_info, value_63, value_64, text,
        value_68, value_70;
    int64 value_72, value_73, value_75, value_76, value_77, value_78;
    uint32 value_12, value_30, list_movie_folder_3, value_65, value_66, value_67, value_69;
    int64 value_22;
    int64 value_24, value_26;
    bool value_31;
    int16 value_33;
    char value_35;
    int list_movie_folder_2;
    float amount_1;
    Vec256 vector_1, vector_2;
    void *pointer_1;
    void *pointer_2;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text_5;
    uint64 *pointer_3;
    void *pointer_4;
    void *pointer_5;
    void *pointer_6;
    void *pointer_7;
    void *pointer_8;
    char *text_6;
    void *pointer_9;
    char *text_7;
    FILE *pointer_10;
    uint32 *pointer_11;
    char *text_8;
    FILE *pointer_12;
    char *text_9;
    char *text_10;
    char *text_11;
    char *text_12;
    uint32 *pointer_13;
    char *text_13;
    uint32 *pointer_14;
    char *i;
    char *text_14;
    char *text_15;
    char *text_16;
    char *text_17;
    char *text_18;
    void *pointer_15;
    char *j;
    uint8 *pointer_16;
    char *text_19;
    uint32 *pointer_17;
    char *text_20;
    uint32 *pointer_18;
    char *text_21;
    uint64 *current_tv_channel_table;
    char *current_tv_entry_paths;
    void *current_tv_resume_positions;
    char *malloc_thunk_2;
    char *text_22;
    FILE *current_tv_entry_paths_2;
    char *text_23;
    char *text_24;
    char *text_25;
    char *text_26;
    char *text_27;
    char *text_28;
    char *text_29;
    char *text_30;
    char *text_31;
    FILE *pointer_19;
    FILE *pointer_20;
    char *text_32;
    char *text_33;
    char *current_tv_entry_paths_3;
    char *text_34;
    char *current_tv_channel_table_2;
    char *current_tv_channel_table_3;
    char nptr[8];
    uint64 base[64];
    char filename[512];
    char s2[64];
    char src[32];
    char *text_35;
    char *s1;
    char *text_36;
    char *text_37;
    char *text_38;
    FILE *stream;
    void *s;

    *(uint128 *)&ymmword_35E712C.m256_f32[6] = LOW32(ymmword_35E712C.m256_f32[6]) | 1u;
    publish_television_state();
    if (!tv_channel_table)
        tv_channel_table = calloc(1u, 0x24810u);
    free_thunk(ptr_);
    ptr_ = 0;
    value_73 = 0;
    s = tv_channel_table;
    if (!tv_channel_table)
        goto LABEL_255;
    pointer_1 = opendir("/data/leonida/mods/tv/m3u");
    if (pointer_1) {
        pointer_2 = pointer_1;
        value_73 = 0;
        do {
            text_2 = (char *)readdir(pointer_2);
            if (!text_2)
                break;
            text_3 = text_2;
            text_4 = text_2 + 8;
            value_2 = strlen(text_2 + 8);
            if (text_3[8] != 46 && value_2 >= 5 &&
                (!strcasecmp(&text_4[value_2 - 4], ".m3u") || value_2 >= 6 && !strcasecmp(&text_4[value_2 - 5], ".m3u8"))) {
                text_1 = strdup(text_4);
                value_1 = value_73;
                base[(int)value_73] = text_1;
                value_73 = value_1 - ((uint32)(text_1 == 0) - 1);
            }
        } while ((int)value_73 < 64);
        closedir(pointer_2);
    }
    text_5 = (char *)(int)value_73;
    qsort(base, (int)value_73, 8u, compare_string_pointers);
    pointer_3 = s;
    value_3 = 0;
    memset(s, 0, 0x800u);
    pointer_3[18688] = 0x100000000LL;
    *(uint32 *)((char *)0x24808LL + (uint64)pointer_3) = 0;
    value_4 = ((uint32)text_5 == 0) + (uint32)text_5;
    if (value_4 <= 0) {
    LABEL_170:
        if ((int)value_73 <= 0)
            goto LABEL_173;
        goto LABEL_171;
    }
    text_38 = text_5;
    value_5 = 0;
    value_6 = 0;
    value_74 = (uint32)value_4;
    do {
        if (value_5 >= (int64)text_38)
            strcpy(filename, "/data/leonida/tv.m3u");
        else
            snprintf(filename, 0x200u, "%s/%s", "/data/leonida/mods/tv/m3u", (char *)base[value_5]);
        pointer_4 = fopen(filename, "rb");
        if (pointer_4) {
            pointer_5 = pointer_4;
            value_7 = 0;
            if (!fseek(pointer_4, 0, 2)) {
                value_8 = ftell(pointer_5);
                value_7 = value_8 & ~(value_8 >> 63);
            }
            fclose(pointer_5);
        } else {
            value_7 = 0;
        }
        *(uint64 *)&nptr[8 * value_5] = value_7;
        if (value_6 + value_7 - 0x800000 > 0xFFFFFFFFFF7FFFFELL) {
            value_6 += value_7 + 1;
        } else {
            pointer_6 = s;
            *(uint64 *)&nptr[8 * value_5] = 0;
            *(uint32 *)((char *)0x24808LL + (uint64)pointer_6) = 1;
        }
        ++value_5;
    } while (value_74 != value_5);
    if (value_6 <= value_74) {
        text_5 = text_38;
        value_3 = 0;
        if ((int)value_73 <= 0)
            goto LABEL_173;
        goto LABEL_171;
    }
    value_3 = 0;
    ptr_ = malloc_thunk(value_6);
    if (ptr_) {
        text_5 = text_38;
        value_9 = 0;
        value_71 = 0;
        s1 = (char *)s + 32;
        value_10 = 0;
        text_35 = (char *)s + 2048;
        while (1) {
            value_11 = *(uint64 *)&nptr[8 * value_10];
            value_70 = value_10;
            n = value_11;
            if (value_11) {
                value_79 = value_9;
                if (value_10 >= (int64)text_5)
                    strcpy(filename, "/data/leonida/tv.m3u");
                else
                    snprintf(filename, 0x200u, "%s/%s", "/data/leonida/mods/tv/m3u", (char *)base[value_10]);
                pointer_7 = fopen(filename, "rb");
                memset(&vector_2, 0, sizeof(vector_2));
                memset(&vector_1, 0, sizeof(vector_1));
                if (pointer_7) {
                    pointer_8 = pointer_7;
                    value_80 = fread((char *)ptr_ + value_79, 1u, n, pointer_7);
                    fclose(pointer_8);
                    if (value_70 >= (int64)text_5) {
                        value_13 = (int64)ptr_;
                    } else {
                        text_6 = (char *)base[value_70];
                        value_12 = (uint32)strrchr(text_6, 46);
                        snprintf((char *)&vector_1, 0x40u, "%.*s", value_12 - (uint32)text_6, text_6);
                        value_13 = (int64)ptr_;
                        if (LOW8(vector_1.m256_f32[0])) {
                            pointer_9 = ptr_;
                            value_14 = strlen((char *)&vector_1);
                            if (copy_clean_title(s2, 0x20u, &vector_1, value_14)) {
                                value_15 = *((uint32 *)s + 37377);
                                if (value_15 < 2) {
                                LABEL_55:
                                    pointer_11 = s;
                                    strcpy((char *)s + 32 * value_15, s2);
                                    value_78 = (uint32)pointer_11[37377];
                                    pointer_11[37377] = value_78 + 1;
                                } else {
                                    text_7 = s1;
                                    value_16 = 1;
                                    while (1) {
                                        value_78 = value_16;
                                        if (!(uint32)strcmp(text_7, s2))
                                            break;
                                        text_7 += 32;
                                        value_16 = value_78 + 1;
                                        if (value_15 == value_78 + 1) {
                                            if ((uint32)value_15 <= 0x3F)
                                                goto LABEL_55;
                                            goto LABEL_51;
                                        }
                                    }
                                }
                            } else {
                            LABEL_51:
                                value_78 = 0;
                            }
                            value_17 = value_79;
                            pointer_10 = (FILE *)value_80;
                            value_13 = (int64)pointer_9;
                            goto LABEL_57;
                        }
                    }
                    value_17 = value_79;
                    pointer_10 = (FILE *)value_80;
                    value_78 = 0;
                LABEL_57:
                    value_18 = value_13 + value_17;
                    if ((uint64)pointer_10 < 3)
                        value_19 = 0;
                    else
                        value_19 = 3LL * ((*(uint16 *)value_18 ^ 0xBBEF | AT(uint8, value_18, 2) ^ 0xBF) == 0);
                    *((uint8 *)pointer_10 + value_18) = 0;
                    if (value_19 < (uint64)pointer_10) {
                        value_77 = 0;
                        LOW32(text_36) = 0;
                        value_76 = value_13;
                        text_37 = (char *)(value_13 + value_17);
                        value_72 = -value_13;
                        value_75 = value_78;
                        while (1) {
                            while (1) {
                                text_8 = (char *)(value_19 + 1);
                                value_20 = value_19;
                                pointer_12 = (FILE *)(value_19 + 1);
                                if ((uint64)pointer_10 > value_19 + 1)
                                    pointer_12 = pointer_10;
                                while (1) {
                                    value_21 = (uint8)text_8[value_18 - 1];
                                    if (value_21 == 10 || value_21 == 13)
                                        break;
                                    if (text_8++ >= (char *)pointer_10) {
                                        stream = pointer_10;
                                        goto LABEL_75;
                                    }
                                }
                                if (text_8 >= (char *)pointer_10) {
                                    value_22 = 0;
                                } else {
                                    value_22 = 0;
                                    if ((uint8)value_21 == 13)
                                        value_22 = text_8[value_18] == 10;
                                }
                                stream = (FILE *)&text_8[value_22];
                                pointer_12 = (FILE *)(text_8 - 1);
                            LABEL_75:
                                text_9 = (char *)(value_18 + value_19);
                                if (value_20 < (uint64)pointer_12) {
                                    do {
                                        if ((uint8)*text_9 > 0x20u)
                                            break;
                                        ++text_9;
                                    } while (text_9 < (char *)pointer_12 + value_18);
                                }
                                text_10 = (char *)pointer_12 + value_13;
                                value_23 = -((int64)pointer_12 + value_13);
                                value_24 = &text_9[value_72] - (char *)pointer_12;
                                do {
                                    text_11 = text_10;
                                    value_25 = value_23;
                                    value_26 = value_24;
                                    value_27 = (uint64)&text_10[value_17];
                                    if (&text_10[value_17] <= text_9)
                                        break;
                                    --text_10;
                                    ++value_23;
                                    ++value_24;
                                } while ((uint8)text_11[value_17 - 1] < 0x21u);
                                text_11[value_17] = 0;
                                if ((char *)value_27 != text_9)
                                    break;
                                text_5 = text_38;
                            LABEL_63:
                                value_19 = (uint64)stream;
                                if (stream >= pointer_10)
                                    goto LABEL_36;
                            }
                            if (*text_9 != 35)
                                break;
                            if (!strncasecmp(text_9, "#EXTINF:", 8u)) {
                                for (i = &text_11[value_79 - 2]; i >= text_9; --i) {
                                    if (*i == 34 && i[1] == 44) {
                                        value_38 = (uint64)(i + 2);
                                        value_39 = value_79 - value_25;
                                        goto LABEL_131;
                                    }
                                }
                                if (memchr(text_9, 34, value_79 - value_26))
                                    text_14 = strrchr(text_9, 44);
                                else
                                    text_14 = strchr(text_9, 44);
                                value_38 = (uint64)(text_14 + 1);
                                value_39 = value_79 - value_25;
                                if (!text_14)
                                    value_38 = value_27;
                            LABEL_131:
                                copy_clean_title(s2, 0x34u, value_38, value_39 - value_38);
                                text_5 = text_38;
                                pointer_15 = text_9 + 21;
                                LOW32(text_36) = 1;
                                if ((uint64)(text_9 + 21) <= value_38) {
                                    if (!strncasecmp(text_9 + 8, "group-title", 0xBu) && text_9[19] == 61 && text_9[20] == 34) {
                                    LABEL_145:
                                        pointer_16 = memchr(pointer_15, 34, value_38 - (uint64)pointer_15);
                                        value_19 = (uint64)stream;
                                        if (pointer_16) {
                                            if (copy_clean_title(src, 0x20u, pointer_15, pointer_16 - (uint8 *)pointer_15)) {
                                                value_45 = *((uint32 *)s + 37377);
                                                if (value_45 < 2) {
                                                LABEL_167:
                                                    pointer_18 = s;
                                                    strcpy((char *)s + 32 * value_45, src);
                                                    value_77 = (uint32)pointer_18[37377];
                                                    pointer_18[37377] = value_77 + 1;
                                                } else {
                                                    text_19 = s1;
                                                    value_46 = 1;
                                                    while (1) {
                                                        value_77 = value_46;
                                                        if (!(uint32)strcmp(text_19, src))
                                                            break;
                                                        text_19 += 32;
                                                        value_46 = value_77 + 1;
                                                        if (value_45 == value_77 + 1) {
                                                            if ((uint32)value_45 <= 0x3F)
                                                                goto LABEL_167;
                                                            goto LABEL_152;
                                                        }
                                                    }
                                                }
                                                LOW32(text_36) = 2;
                                            } else {
                                            LABEL_152:
                                                value_77 = 0;
                                                LOW32(text_36) = 2;
                                            }
                                        } else {
                                            value_77 = 0;
                                        }
                                        goto LABEL_155;
                                    }
                                    for (j = text_9 + 22; (uint64)j <= value_38; ++j) {
                                        if (!strncasecmp(j - 13, "group-title", 0xBu) && *(j - 2) == 61 && *(j - 1) == 34) {
                                            value_43 = (uint8) * (j - 14);
                                            if (value_43 <= 0x3A) {
                                                value_44 = 0x400000100000200LL;
                                                if (_bittest64(&value_44, value_43)) {
                                                    pointer_15 = j;
                                                    goto LABEL_145;
                                                }
                                            }
                                        }
                                    }
                                }
                                value_77 = 0;
                                goto LABEL_159;
                            }
                            value_28 = strncasecmp(text_9, "#EXTGRP:", 8u);
                            text_5 = text_38;
                            if (value_28)
                                goto LABEL_159;
                            if (copy_clean_title(src, 0x20u, (int64)(text_9 + 8), value_79 - value_26 - 8)) {
                                value_19 = (uint64)stream;
                                value_29 = *((uint32 *)s + 37377);
                                if (value_29 < 2) {
                                LABEL_91:
                                    pointer_13 = s;
                                    strcpy((char *)s + 32 * value_29, src);
                                    value_75 = (uint32)pointer_13[37377];
                                    pointer_13[37377] = value_75 + 1;
                                } else {
                                    text_12 = s1;
                                    value_75 = 1;
                                    while ((uint32)strcmp(text_12, src)) {
                                        text_12 += 32;
                                        if (value_29 == ++value_75) {
                                            if ((uint32)value_29 > 0x3F)
                                                goto LABEL_154;
                                            goto LABEL_91;
                                        }
                                    }
                                }
                            } else {
                                value_19 = (uint64)stream;
                            LABEL_154:
                                value_75 = 0;
                            }
                        LABEL_155:
                            value_17 = value_79;
                            pointer_10 = (FILE *)value_80;
                            value_13 = value_76;
                            value_18 = (uint64)text_37;
                            if (value_19 >= value_80)
                                goto LABEL_36;
                        }
                        value_30 = *((uint32 *)s + 37376);
                        if (value_30 >= 0x800) {
                            text_5 = text_38;
                            *(uint32 *)((char *)0x24808LL + (uint64)s) = 1;
                            goto LABEL_36;
                        }
                        text_13 = strchr(text_9, 124);
                        text_5 = text_38;
                        if (text_13) {
                            pointer_14 = s;
                            *text_13 = 0;
                            value_30 = pointer_14[37376];
                        }
                        value_31 = (uint32)text_36 == 0;
                        value_32 = (int64)&text_35[64 * (uint64)value_30];
                        AT(uint128, value_32, 32) = 0u;
                        AT(uint128, value_32, 48) = 0u;
                        *(uint128 *)value_32 = 0u;
                        AT(uint128, value_32, 16) = 0u;
                        if (value_31 || !s2[0]) {
                            if ((uint32)text_36) {
                                if (*(uint8 *)value_32)
                                    goto LABEL_101;
                            } else {
                                text_16 = strstr(text_9, "://");
                                text_17 = text_16 + 3;
                                if (!text_16)
                                    text_17 = text_9;
                                value_40 = strcspn(text_17, "?#");
                                if (value_40) {
                                    value_41 = value_40;
                                    do {
                                        if (text_17[value_41 - 1] != 47)
                                            break;
                                        value_42 = (uint64)&text_17[--value_41];
                                    } while (value_42 > (uint64)text_17);
                                    text_18 = &text_17[value_41];
                                } else {
                                    text_18 = text_17;
                                    value_41 = 0;
                                }
                                text_20 = (char *)(&text_17[value_41] - text_18);
                                do {
                                    value_50 = (int64)text_18;
                                    value_51 = (int64)text_20;
                                    if (text_18 <= text_17)
                                        break;
                                    --text_18;
                                    ++text_20;
                                } while (*(uint8 *)(value_50 - 1) != 47);
                                copy_clean_title(value_32, 0x34u, value_50, value_51);
                                if (*(uint8 *)value_32)
                                    goto LABEL_101;
                            }
                        LABEL_98:
                            snprintf((char *)value_32, 0x34u, "Channel %u", *((uint32 *)s + 37376) + 1);
                            goto LABEL_101;
                        }
                        strcpy((char *)value_32, s2);
                        if (!*(uint8 *)value_32)
                            goto LABEL_98;
                    LABEL_101:
                        value_33 = value_75;
                        if ((uint32)text_36 == 2)
                            value_33 = value_77;
                        AT(uint16, value_32, 52) = value_33;
                        if (!strncasecmp(text_9, "http://", 7u) ||
                            (value_34 = strncasecmp(text_9, "https://", 8u), value_35 = 4, !value_34)) {
                            value_36 = strcspn(text_9, "?#");
                            value_37 = value_36;
                            if (value_36 < 5) {
                                if (value_36 == 4)
                                    goto LABEL_117;
                            } else {
                                if (!strncasecmp(&text_9[value_36 - 5], ".m3u8", 5u)) {
                                LABEL_120:
                                    value_35 = 1;
                                    goto LABEL_158;
                                }
                            LABEL_117:
                                text_15 = &text_9[value_37 - 4];
                                if (!strncasecmp(text_15, ".m3u", 4u))
                                    goto LABEL_120;
                                if (!strncasecmp(text_15, ".mpd", 4u)) {
                                    value_35 = 3;
                                    goto LABEL_158;
                                }
                            }
                            value_35 = 2;
                        }
                    LABEL_158:
                        AT(uint8, value_32, 54) = value_35;
                        value_47 = strncasecmp(text_9, "https:", 6u);
                        pointer_17 = s;
                        LOW32(text_36) = 0;
                        AT(uint8, value_32, 55) = value_47 == 0;
                        value_48 = (uint32)pointer_17[37376];
                        pointer_17[37376] = value_48 + 1;
                        value_49 = value_78;
                        *(uint64 *)&pointer_17[2 * value_48 + 33280] = text_9;
                        value_75 = value_49;
                    LABEL_159:
                        value_17 = value_79;
                        pointer_10 = (FILE *)value_80;
                        value_13 = value_76;
                        value_18 = (uint64)text_37;
                        goto LABEL_63;
                    }
                LABEL_36:
                    ++value_71;
                    value_9 = value_17 + n + 1;
                    goto LABEL_37;
                }
                value_9 = value_79;
            }
        LABEL_37:
            value_10 = value_70 + 1;
            if (value_70 + 1 == value_74) {
                value_3 = value_71;
                goto LABEL_170;
            }
        }
    }
    text_5 = text_38;
    if ((int)value_73 > 0) {
    LABEL_171:
        text_21 = 0;
        do
            free_thunk(base[(uint64)text_21++]);
        while (text_5 != text_21);
    }
LABEL_173:
    current_tv_channel_table = tv_channel_table;
    if (!tv_channel_table)
        goto LABEL_255;
    if (!ptr_) {
        memset(tv_channel_table, 0, 0x800u);
        current_tv_channel_table[18688] = 0x100000000LL;
        *(uint32 *)((char *)0x24808LL + (uint64)current_tv_channel_table) = 0;
    }
    if ((SDWORD1(tv_current_entry_info) & 0x80000000) == 0) {
        value_52 = tv_position_ms / 1000;
        if (tv_video_stream && AT(uint32, tv_video_stream, 28))
            value_53 = AT(uint64, tv_video_stream, 144) / 1000000LL;
        else
            value_53 = 0;
        value_54 = SDWORD1(tv_current_entry_info) - (int64)tv_first_entry_index;
        if ((int)value_52 < 15 || value_53 && ((tv_position_ms / 1000) & 0x7FFFFFFF) > value_53 - 60)
            LOW32(value_52) = 0;
        if ((uint32)value_52 != *(uint32 *)(tv_resume_positions + 4 * value_54)) {
            *(uint32 *)(tv_resume_positions + 4 * value_54) = value_52;
            is_tv_playback_stopped = 1;
            goto LABEL_189;
        }
    }
    if (is_tv_playback_stopped)
    LABEL_189:
        save_movie_resume_positions();
    tv_entry_change_state = 0;
    s = current_tv_channel_table;
    tv_first_entry_index = *((uint32 *)current_tv_channel_table + 37376);
    tv_current_entry_info = television_block_ab6bf0;
    current_tv_entry_paths = tv_entry_paths;
    if (tv_entry_paths) {
        current_tv_resume_positions = (void *)tv_resume_positions;
    } else {
        current_tv_entry_paths = (char *)malloc_thunk(0x186A0u);
        tv_entry_paths = current_tv_entry_paths;
        current_tv_resume_positions = malloc_thunk(0x7D0u);
        tv_resume_positions = (int64)current_tv_resume_positions;
        if (!current_tv_entry_paths)
            goto LABEL_243;
    }
    if (current_tv_resume_positions) {
        malloc_thunk_2 = (char *)malloc_thunk(0xC800u);
        list_movie_folder_2 = list_movie_folder("/data/leonida/mods/tv/movies", &byte_a816a4, 0, current_tv_entry_paths, 0, 500);
        value_80 = value_3;
        if (malloc_thunk_2) {
            list_movie_folder_3 = list_movie_folder("/data/leonida/mods/tv/movies", &byte_a816a4, 1, malloc_thunk_2, 0, 256);
            LOW32(value_78) = list_movie_folder_3;
            if ((int)list_movie_folder_3 > 0 && list_movie_folder_2 < 500) {
                value_55 = 1;
                text_38 = malloc_thunk_2;
                stream = (FILE *)list_movie_folder_3;
                while (1) {
                    snprintf(filename, 0x200u, "%s/%s", "/data/leonida/mods/tv/movies", malloc_thunk_2);
                    snprintf((char *)&vector_1, 0x50u, "%s/", malloc_thunk_2);
                    list_movie_folder_4 = list_movie_folder(filename, (char *)&vector_1, 0, tv_entry_paths, list_movie_folder_2, 500);
                    if (value_55 >= (uint64)stream)
                        break;
                    ++value_55;
                    malloc_thunk_2 += 200;
                    list_movie_folder_2 = list_movie_folder_4;
                    if (list_movie_folder_4 >= 500) {
                        LOW32(value_74) = list_movie_folder_4;
                        goto LABEL_206;
                    }
                }
                LOW32(value_74) = list_movie_folder_4;
            LABEL_206:
                text_22 = (char *)s;
                malloc_thunk_2 = text_38;
                goto LABEL_207;
            }
            LOW32(value_74) = list_movie_folder_2;
        } else {
            LOW32(value_74) = list_movie_folder_2;
            LOW32(value_78) = 0;
        }
        text_22 = (char *)s;
    LABEL_207:
        free_thunk(malloc_thunk_2);
        LOW32(value_76) = 2048 - *((uint32 *)text_22 + 37376);
        value_56 = value_76;
        if ((uint32)value_74 < (uint32)value_76)
            value_56 = value_74;
        LOW32(text_37) = (uint32)value_74 > (uint32)value_76;
        LOW32(value_72) = value_56;
        if (value_56 > 0) {
            current_tv_entry_paths_2 = (FILE *)tv_entry_paths;
            value_75 = (int64)(text_22 + 2048);
            value_79 = (uint32)value_72;
            text_36 = text_22 + 32;
            text_23 = 0;
            do {
                value_58 = *((uint32 *)text_22 + 37376);
                stream = current_tv_entry_paths_2;
                text_38 = text_23;
                text_26 = (char *)current_tv_entry_paths_2 + 200 * (uint64)text_23;
                text_27 = strchr(text_26, 47);
                text_28 = text_27 + 1;
                text_29 = text_27;
                if (!text_27)
                    text_28 = text_26;
                text_30 = strrchr(text_28, 46);
                if (text_29) {
                    snprintf((char *)base, 0x50u, "%.*s/", (uint32)text_29 - (uint32)text_26, text_26);
                    stream = (FILE *)tv_entry_paths;
                } else {
                    strcpy((char *)base, "My videos");
                }
                value_59 = value_75 + (value_58 << 6);
                AT(uint128, value_59, 32) = 0u;
                AT(uint128, value_59, 48) = 0u;
                *(uint128 *)value_59 = 0u;
                AT(uint128, value_59, 16) = 0u;
                copy_clean_title(value_59, 0x34u, text_28, text_30 - text_28);
                if (!*(uint8 *)value_59) {
                    value_60 = strlen(text_28);
                    copy_clean_title(value_59, 0x34u, text_28, value_60);
                }
                value_61 = strlen((char *)base);
                if (copy_clean_title(nptr, 0x20u, base, value_61)) {
                    text_22 = (char *)s;
                    value_62 = *((uint32 *)s + 37377);
                    if (value_62 < 2) {
                    LABEL_211:
                        strcpy(&text_22[32 * value_62], nptr);
                        LOW32(k) = *((uint32 *)text_22 + 37377);
                        *((uint32 *)text_22 + 37377) = k + 1;
                    } else {
                        text_31 = text_36;
                        for (k = 1; k != value_62; ++k) {
                            if (!(uint32)strcmp(text_31, nptr)) {
                                text_22 = (char *)s;
                                goto LABEL_212;
                            }
                            text_31 += 32;
                        }
                        text_22 = (char *)s;
                        if ((uint32)value_62 <= 0x3F)
                            goto LABEL_211;
                        LOW16(k) = 0;
                    }
                } else {
                    text_22 = (char *)s;
                    LOW16(k) = 0;
                }
            LABEL_212:
                AT(uint16, value_59, 52) = k;
                AT(uint8, value_59, 54) = 5;
                value_57 = *((uint32 *)text_22 + 37376);
                *((uint32 *)text_22 + 37376) = value_57 + 1;
                *(uint64 *)&text_22[8 * value_57 + 133120] = text_26;
                text_24 = text_38;
                *(uint32 *)(tv_resume_positions + 4LL * (uint64)text_38) = 0;
                text_25 = text_24;
                current_tv_entry_paths_2 = stream;
                text_23 = text_25 + 1;
            } while (text_23 != (char *)value_79);
        }
        LOW32(tv_current_entry_info) = value_72;
        *(uint32 *)((char *)0x24808LL + (uint64)text_22) |= (uint32)text_37;
        snprintf((char *)base, 0x200u, "%s/.resume", "/data/leonida/mods/tv/movies");
        pointer_19 = (FILE *)fopen((char *)base, "r");
        if (pointer_19) {
            pointer_20 = pointer_19;
            if (fgets(nptr, 232, pointer_19)) {
                stream = pointer_20;
                do {
                    text_32 = strchr(nptr, 9);
                    if (text_32) {
                        text_33 = text_32;
                        text_32[strcspn(text_32, "\r\n")] = 0;
                        current_tv_current_entry_info = (uint32)tv_current_entry_info;
                        if ((uint32)tv_current_entry_info) {
                            current_tv_entry_paths_3 = tv_entry_paths;
                            text_34 = text_33 + 1;
                            value_63 = 0;
                            while ((uint32)strcmp(current_tv_entry_paths_3, text_34)) {
                                ++value_63;
                                current_tv_entry_paths_3 += 200;
                                if (current_tv_current_entry_info == value_63)
                                    goto LABEL_232;
                            }
                            if ((int)value_63 >= 0)
                                *(uint32 *)(tv_resume_positions + 4 * value_63) = atoi(nptr);
                        }
                    }
                LABEL_232:
                    pointer_20 = stream;
                } while (fgets(nptr, 232, stream));
            }
            fclose(pointer_20);
        }
        log_tv_message("movies: %d files in %s and %d folders%s", nptr[0]);
        value_3 = value_80;
    }
LABEL_243:
    current_tv_channel_table_2 = (char *)tv_channel_table;
    if (tv_channel_table && *((uint32 *)tv_channel_table + 37376) && tv_channel_mark_address) {
        value_80 = value_3;
        value_64 = tv_channel_mark_address + 0x2000;
        value_65 = 2048;
        current_tv_channel_table_3 = (char *)tv_channel_table;
        do {
            value_66 = 4096 - (value_64 & 0xFFF);
            if (value_66 >= value_65)
                value_66 = value_65;
            if (is_direct_memory_access_enabled) {
                if ((uint32)copy_game_memory_direct(value_64, current_tv_channel_table_3, value_66, 1))
                    goto LABEL_255;
            } else if ((uint32)write_game_memory((void *)pid, value_64, current_tv_channel_table_3, value_66)) {
                goto LABEL_255;
            }
            value_64 += value_66;
            current_tv_channel_table_3 += value_66;
            value_65 -= value_66;
        } while (value_65);
        amount_1 = *((float *)current_tv_channel_table_2 + 37376);
        value_67 = LOW32(amount_1) << 6;
        if (tv_channel_mark_address != 0 && LOW32(amount_1) << 6 < 0x12D801u) {
            if (value_67) {
                text = (int64)(current_tv_channel_table_2 + 2048);
                value_68 = tv_channel_mark_address + 10240;
                do {
                    value_69 = 4096 - (value_68 & 0xFFF);
                    if (value_69 >= value_67)
                        value_69 = value_67;
                    if (is_direct_memory_access_enabled) {
                        if ((uint32)copy_game_memory_direct(value_68, text, value_69, 1))
                            goto LABEL_255;
                    } else if ((uint32)write_game_memory((void *)pid, value_68, text, value_69)) {
                        goto LABEL_255;
                    }
                    value_68 += value_69;
                    text += value_69;
                    value_67 -= value_69;
                } while (value_67);
                amount_1 = *((float *)current_tv_channel_table_2 + 37376);
            }
            ymmword_35E712C.m256_f32[7] = amount_1;
            *(uint64 *)ymmword_35E714C.m256_f32 = AT(uint64, current_tv_channel_table_2, 149508);
        }
    }
LABEL_255:
    ++LOW32(ymmword_35E712C.m256_f32[6]);
    publish_television_state();
    return log_tv_message("list: %ld playlist file(s), %u entries, %u groups%s", nptr[0]);
}

// Probably: writes two bytes of one channel's entry to the menu.
int64 publish_channel_mark(int arg_1) {
    int64 result, value_3;
    uint32 value_1, value_2, value_4;
    char *text;

    result = (int64)tv_channel_table;
    if (tv_channel_table != 0 && arg_1 >= 0 && (uint32)arg_1 < *((uint32 *)tv_channel_table + 37376)) {
        value_1 = (arg_1 << 6) + 10294;
        if (tv_channel_mark_address != 0 && value_1 >= 0x1000 && (uint32)((arg_1 << 6) + 10296) < 0x130001 &&
            (arg_1 << 6) + 10296 >= value_1) {
            value_2 = 2;
            text = (char *)tv_channel_table + 64 * (uint64)(uint32)arg_1 + 2102;
            value_3 = value_1 + tv_channel_mark_address;
            do {
                value_4 = 4096 - (value_3 & 0xFFF);
                if (value_4 >= value_2)
                    value_4 = value_2;
                if (is_direct_memory_access_enabled) {
                    result = copy_game_memory_direct(value_3, text, value_4, 1);
                    if ((uint32)result)
                        return result;
                } else {
                    result = write_game_memory((void *)pid, value_3, text, value_4);
                    if ((uint32)result)
                        return result;
                }
                result = value_4;
                value_3 += value_4;
                text += value_4;
                value_2 -= value_4;
            } while (value_2);
        }
    }
    return result;
}

// Copies a trimmed UTF-8 title, dropping unwanted characters.
int64 copy_clean_title(int64 arg_1, uint64 arg_2, int64 arg_3, int64 arg_4) {
    int64 value_1, value_3, value_9, value_12, value_13, value_15;
    uint64 value_2, value_5, value_7, value_14, value_16;
    int value_4;
    bool value_6, value_8;
    char value_10, value_11;

    value_1 = 0;
    if (arg_4) {
        while (*(uint8 *)(arg_3 + arg_4 - 1) < 0x21u) {
            if (!--arg_4)
                goto LABEL_48;
        }
        value_1 = 0;
        value_2 = 0;
        while (AT(uint8, arg_3, value_2) <= 0x20u) {
            if (arg_4 == ++value_2)
                goto LABEL_48;
        }
        if (value_2 < arg_4) {
            value_3 = 0;
            value_15 = arg_1;
            value_16 = arg_2;
            while (1) {
                value_4 = AT(uint8, arg_3, value_2);
                value_5 = arg_3 + value_2;
                if ((value_4 & 0x80u) == 0) {
                    value_6 = value_2 < arg_4;
                    value_7 = 1;
                LABEL_16:
                    value_8 = value_6;
                    goto LABEL_17;
                }
                if ((uint8)(value_4 + 62) >= 0x1Eu) {
                    if ((value_4 & 0xF0) == 0xE0) {
                        value_7 = 3;
                        value_10 = 1;
                        value_11 = 0;
                    } else {
                        value_10 = 0;
                        if ((uint8)(value_4 + 16) > 4u) {
                            value_7 = 0;
                            value_8 = 0;
                            goto LABEL_17;
                        }
                        value_7 = 4;
                        value_11 = 1;
                    }
                } else {
                    value_7 = 2;
                    value_10 = 0;
                    value_11 = 0;
                }
                if (value_7 + value_2 <= arg_4) {
                    value_14 = 2;
                    do {
                        value_8 = *(uint8 *)(value_5 + value_14 - 1) < 0xC0;
                        if (*(char *)(value_5 + value_14 - 1) >= -64)
                            break;
                        value_6 = value_14++ < value_7;
                    } while (value_6);
                } else {
                    value_8 = 0;
                }
                if ((value_8 & (uint8)value_10) != 0) {
                    value_7 = 3;
                    if (value_4 == 237) {
                        value_6 = AT(uint8, value_5, 1) < 0xA0u;
                        goto LABEL_16;
                    }
                    value_8 = 1;
                    if (value_4 == 224)
                        value_8 = AT(uint8, value_5, 1) >= 0xA0u;
                } else if ((value_8 & (uint8)value_11) == 1) {
                    value_7 = 4;
                    if (value_4 == 244) {
                        value_6 = AT(uint8, value_5, 1) < 0x90u;
                        goto LABEL_16;
                    }
                    value_8 = 1;
                    if (value_4 == 240)
                        value_8 = AT(uint8, value_5, 1) >= 0x90u;
                }
            LABEL_17:
                value_9 = 1;
                if (value_8)
                    value_9 = value_7;
                value_1 = value_9 + value_3;
                if (value_9 + value_3 >= arg_2) {
                    value_1 = value_3;
                    goto LABEL_48;
                }
                if (value_8) {
                    if (value_4 != 127 && (uint8)value_4 >= 0x20u) {
                        value_12 = arg_3;
                        value_13 = arg_4;
                        memcpy((void *)(arg_1 + value_3), (void *)(arg_3 + value_2), value_7);
                        arg_2 = value_16;
                        arg_1 = value_15;
                        arg_3 = value_12;
                        arg_4 = value_13;
                        goto LABEL_13;
                    }
                    AT(uint8, arg_1, value_3) = 32;
                } else {
                    AT(uint8, arg_1, value_3) = 63;
                }
                value_1 = value_3 + 1;
            LABEL_13:
                value_2 += value_9;
                value_3 = value_1;
                if (value_2 >= arg_4)
                    goto LABEL_48;
            }
        }
        value_1 = 0;
    }
LABEL_48:
    AT(uint8, arg_1, value_1) = 0;
    return value_1;
}

// ============================================================================
//  Stream Players
// ============================================================================

extern Vec256 ymmword_401A638;

// Cancels the current stream player, joins its threads and frees it.
int64 stop_video_stream(void) {
    int64 current_tv_video_stream, value_1, result, current_tv_video_decoder;

    current_tv_video_stream = tv_video_stream;
    if (tv_video_stream) {
        AT(uint32, tv_video_stream, 16) = 1;
        value_1 = AT(uint32, current_tv_video_stream, 160);
        result = *(uint64 *)&ymmword_401A638.m256_f32[4];
        if ((int)value_1 >= 0 && *(uint64 *)&ymmword_401A638.m256_f32[4] != 0)
            result = (*(int64(**)(int64)) & ymmword_401A638.m256_f32[4])(value_1);
        tv_video_stream = 0;
        current_tv_video_decoder = tv_video_decoder;
        if (tv_video_decoder) {
            pthread_join(*(void **)tv_video_decoder, 0);
            pthread_join(*(void **)(current_tv_video_decoder + 8), 0);
            free_stream_player(current_tv_video_decoder);
        }
        tv_video_decoder = current_tv_video_stream;
        LOW32(tv_playback_flags) = 0;
    }
    return result;
}

// Allocates a stream player and starts its download and decode threads.
uint64 *start_video_stream(const char *text_1, int arg_1, int arg_2) {
    int64 value_1, malloc_thunk_2, malloc_thunk_3, malloc_thunk_4, malloc_thunk_5;
    uint64 value_2;
    Vec128 vector_1;
    Vec256 vector_2, vector_3, vector_4;
    void *pointer_1;
    char *text_2;
    uint8 attr[152];

    log_tv_message("diag: ts_start %dx%d", arg_1, arg_2);
    pointer_1 = calloc(1u, 0x1E1B8u);
    if (pointer_1) {
        value_1 = (int64)pointer_1;
        *(uint64 *)&attr[48] = malloc_thunk(0x400000);
        *(uint64 *)((char *)0x120F0LL + value_1) = *(uint64 *)&attr[48];
        *(uint64 *)&attr[32] = malloc_thunk(0x40000);
        AT(uint64, value_1, 74096) = *(uint64 *)&attr[32];
        *(uint64 *)&attr[24] = malloc_thunk(0x80000);
        AT(uint64, value_1, 73952) = *(uint64 *)&attr[24];
        *(uint64 *)&attr[16] = malloc_thunk(99768);
        *(int64 *)((char *)((int64 *)0x120E8LL) + value_1) = *(uint64 *)&attr[16];
        *(uint64 *)&attr[40] = text_1;
        value_2 = (uint32)(arg_1 * arg_2) + (uint64)((uint32)(arg_1 * arg_2) >> 1);
        *(uint32 *)&attr[12] = arg_1;
        malloc_thunk_2 = malloc_thunk(value_2);
        AT(uint64, value_1, 73992) = malloc_thunk_2;
        malloc_thunk_3 = malloc_thunk(value_2);
        *(uint64 *)((char *)0x12120LL + value_1) = malloc_thunk_3;
        *(uint32 *)&attr[8] = arg_2;
        malloc_thunk_4 = malloc_thunk(value_2);
        AT(uint64, value_1, 74040) = malloc_thunk_4;
        malloc_thunk_5 = malloc_thunk(value_2);
        vector_1 = (Vec128) * (uint64 *)&attr[16];
        text_2 = *(char **)&attr[40];
        AT(uint64, value_1, 74064) = malloc_thunk_5;
        *(Vec128 *)vector_2.m256i_i8 = v_punpcklqdq((Vec128)(uint64)malloc_thunk_2, (Vec128)(uint64)malloc_thunk_3);
        *(Vec128 *)&vector_2.m256i_u64[2] = v_punpcklqdq((Vec128)(uint64)malloc_thunk_4, (Vec128)(uint64)malloc_thunk_5);
        *(Vec128 *)vector_3.m256i_i8 = v_punpcklqdq((Vec128) * (uint64 *)&attr[48], (Vec128) * (uint64 *)&attr[32]);
        *(Vec128 *)&vector_3.m256i_u64[2] = v_punpcklqdq((Vec128) * (uint64 *)&attr[24], vector_1);
        *(uint128 *)vector_4.m256i_i8 = 0u;
        vector_4.m256i_i64[2] = 0;
        vector_4.m256i_i64[3] = 0;
        *(Vec256 *)&attr[48] = v256_packssdw(v256_pcmpeqq(vector_3, vector_4), v256_pcmpeqq(vector_2, vector_4));
        snprintf((char *)(value_1 + 41184), 0x2000u, "%s", text_2);
        AT(uint32, value_1, 48) = *(uint32 *)&attr[12];
        AT(uint32, value_1, 52) = *(uint32 *)&attr[8];
        AT(uint32, value_1, 160) = -1;
        pthread_attr_init(attr);
        pthread_attr_setstacksize(attr, 0x100000u);
        if (v256_testpsz(*(Vec256 *)&attr[48], *(Vec256 *)&attr[48]) &&
            !pthread_create((void *)value_1, attr, (void *(*)(void *))run_stream_fetch_thread, (void *)value_1)) {
            if (!pthread_create((void *)(value_1 + 8), attr, (void *(*)(void *))run_stream_decode_thread, (void *)value_1)) {
                pthread_attr_destroy(attr);
                log_tv_message("diag: ts_start threads %d", 1);
                return (uint64 *)value_1;
            }
            AT(uint32, value_1, 16) = 1;
            pthread_join(*(void **)value_1, 0);
        }
        pthread_attr_destroy(attr);
        log_tv_message("diag: ts_start threads %d", 0);
        free_stream_player(value_1);
    }
    return 0;
}

// Frees the buffers of a stream player.
void free_stream_player(int64 arg_1) {
    free_thunk(AT(uint64, arg_1, 73992));
    free_thunk(*(uint64 *)((char *)0x12120LL + arg_1));
    free_thunk(AT(uint64, arg_1, 74040));
    free_thunk(AT(uint64, arg_1, 74064));
    free_thunk(*(uint64 *)((char *)0x120F0LL + arg_1));
    free_thunk(AT(uint64, arg_1, 74096));
    free_thunk(AT(uint64, arg_1, 73952));
    free_thunk(*(int64 *)((char *)((int64 *)0x120E8LL) + arg_1));
    free_thunk(*(uint64 *)((char *)0x12180LL + arg_1));
    free_thunk(AT(uint64, arg_1, 74136));
    free_thunk(AT(uint64, arg_1, 74144));
    free_thunk(arg_1);
}

// Sets the stop flags of a stream player.
void *request_stream_stop(uint32 *pointer_1) {
    void *result;

    result = 0;
    pointer_1[5] = 1;
    pointer_1[18496] = 1;
    return result;
}

extern Vec256 ymmword_401A638;

// Thread that downloads a channel's playlist and segments into the buffers. Careful: this C does not know where
// the original gets xmm4_8, xmm5_8 from; the ELF uses the exact code.
void *run_stream_fetch_thread(char *text_1, double amount_1, double amount_2, double amount_3, vec_f4 vector_1_in, double amount_4,
                              double amount_5, vec_f4 vector_2_in) {
    Vec128 vector_1 = {.f4 = vector_1_in};
    Vec128 vector_2 = {.f4 = vector_2_in};
    uint32 value_1, value_13, value_17, value_21;
    int http_request, value_2, http_request_2, value_4, value_5, value_10, value_12, value_16, value_20, value_22, value_25;
    int64 value_3, value_6, value_7, value_9, i, value_11, value_14, value_18, value_23, value_24, value_26;
    char value_8;
    uint64 value_15, value_19;
    char *text_2;
    char *text_3;
    char *text;
    uint32 *pointer_1;
    char *p_src;
    char *text_4;
    uint32 *pointer_2;
    int128 wide_1; // rdx OVERLAPPED
    uint64 value_27;
    char *text_5;
    bool value_28;
    int value_29;
    uint32 *pointer_3;
    int64 value_30;
    int64 value_31;
    int64 value_32;
    uint32 *pointer_4;
    uint8 *pointer_5;
    uint64 value_33;
    char value_34;
    int strcmp_2;
    uint32 *pointer_6;
    int value_35;
    int64 value_36;
    uint32 value_37;
    uint32 value_38;
    void *pointer_7;
    uint32 *pointer_8;
    uint64 value_39;
    int64 value_40;
    uint64 value_41;
    uint64 value_42;
    uint32 value_43;
    int64 value_44;
    int64 value_45;
    int64 value_46;
    uint64 value_47;
    uint64 value_48;
    uint32 value_49;
    int64 value_50;
    int64 value_51;
    bool value_52;
    int value_53; // r14d OVERLAPPED
    int separate_sound_segments;
    uint32 *pointer_9;
    int128 wide_2; // rdx OVERLAPPED
    int64 value_54;
    void *pointer_10;
    int value_55;
    int value_56;
    uint64 value_57;
    double amount_6;
    double amount_7;
    uint64 value_58;
    bool value_59;
    int value_60;
    int value_61;
    double amount_8;
    double amount_9;
    int64 value_62;
    uint32 *pointer_11;
    int128 wide_3;
    int128 wide_4;
    uint64 value_63;
    int128 wide_5;
    int128 wide_6;
    int128 wide_7;
    int128 wide_8;
    int128 wide_9;
    int128 wide_10;
    int128 wide_11;
    int128 wide_12;
    int128 wide_13;
    int128 wide_14;
    Vec128 vector_3;
    int128 wide_15;
    int128 wide_16;
    int128 wide_17;
    Vec256 vector_4;
    int128 wide_18;
    int128 wide_19;
    int128 wide_20;
    int128 wide_21;
    Vec256 vector_5;
    int128 wide_22;
    int128 wide_23;
    int128 wide_24;
    int128 wide_25;
    Vec256 vector_6;
    int128 wide_26;
    int128 wide_27;
    int128 wide_28;
    int128 wide_29;
    Vec256 vector_7;
    int128 wide_30;
    int128 wide_31;
    int128 wide_32;
    int128 wide_33;
    Vec128 vector_8;
    Vec128 vector_9;
    Vec128 vector_10;
    Vec128 vector_11;
    Vec256 vector_12;
    int128 wide_34;
    int128 wide_35;
    int128 wide_36;
    int128 wide_37;
    Vec256 vector_13;
    int128 wide_38;
    int128 wide_39;
    int128 wide_40;
    int128 wide_41;
    Vec256 vector_14;
    int128 wide_42;
    int128 wide_43;
    Vec128 vector_15;
    int128 wide_44;
    Vec256 vector_16;
    int128 wide_45;
    int128 wide_46;
    int128 wide_47;
    int128 wide_48;
    uint128 wide_49;
    uint128 wide_50;
    uint128 wide_51;
    uint128 wide_52;
    uint128 wide_53;
    uint128 wide_54;
    int128 wide_55;
    int128 wide_56;
    Vec128 vector_17;
    uint128 wide_57;
    uint128 wide_58;
    int128 wide_59;
    int128 wide_60;
    int128 wide_61;
    int128 wide_62;
    int128 wide_63;
    int128 wide_64;
    Vec128 vector_18;
    int128 wide_65;
    int64 value_64;
    Vec128 vector_19;
    Vec128 vector_20;
    int64 value_65;
    int64 value_66;
    uint8 *pointer_12;
    Vec128 vector_21;
    Vec128 vector_22;
    Vec128 vector_23;
    int64 value_67;
    uint8 *pointer_13;
    BOOL value_68;
    uint32 *pointer_14;
    int value_69;
    int64 value_70;
    int value_71;
    uint32 *pointer_15;
    int value_72;
    int value_73;
    bool value_74;
    uint32 value_75;
    uint32 value_76;
    uint32 *pointer_16;
    uint32 *pointer_17;
    int64 value_77;
    uint64 value_78;
    char value_79;
    void *pointer_18;
    uint32 *pointer_19;
    char *text_6;
    int redirect_location;
    char *text_7;
    int *pointer_20;
    int value_80;
    char *text_8;
    void *malloc_thunk_2;
    void *malloc_thunk_3;
    int value_81;
    uint32 *pointer_21;
    uint32 *pointer_22;
    int download_stream_data_2;
    int32 buffer_1[16];
    int64 src;
    uint64 value_82;
    int value_83;
    int value_84;
    int value_85;
    uint64 value_86;
    char *text_9;
    uint32 *pointer_23;
    char *text_10;
    int64 value_87;
    int64 value_88;
    char *s1;
    void *dest;
    uint32 *pointer_24;
    int value_89;
    int value_90;
    uint64 value_91;
    uint64 value_92;
    int64 value_93;
    int64 value_94;
    void *pointer_25;
    uint32 *pointer_26;

    // Never set in the original either: leftovers of the registers.
    value_9 = 0;
    amount_6 = 0;
    amount_7 = 0;
    amount_8 = 0;
    amount_9 = 0;
    text_2 = text_1;
    value_1 = 0;
    log_tv_message("diag: fetch thread up", amount_1, amount_2, amount_3, *(double *)vector_1.m128i_i64, amount_4, amount_5,
                   *(double *)vector_2.m128i_i64);
    http_request = open_http_request(text_2 + 160, text_2 + 41184, text_2 + 49376, &value_85, text_2 + 16);
    value_2 = value_85;
    http_request_2 = http_request;
    log_tv_message("diag: first open %d http %d", http_request, value_85);
    if (http_request_2) {
        *((uint32 *)text_1 + 10) = value_2;
        goto LABEL_3;
    }
    text_10 = text_1 + 16;
    s1 = text_1 + 49376;
    while (1) {
        value_3 = *((uint64 *)text_1 + 9244);
        if (*((int *)text_1 + 40) < 0)
            break;
        value_4 = (*(int64(**)(uint64, int64, uint64)) & ymmword_401A638.m256_f32[2])(*((uint32 *)text_1 + 40), value_1 + value_3,
                                                                                      value_1 ^ 0x7FFFF);
        ++*((uint32 *)text_1 + 42);
        value_5 = value_4;
        *((uint32 *)text_1 + 44) = value_4;
        if (value_4 > 0) {
            *((uint32 *)text_1 + 43) += value_4;
            value_1 += value_4;
            if (value_1 < 0x800)
                continue;
        }
        value_3 = *((uint64 *)text_1 + 9244);
        goto LABEL_10;
    }
    ++*((uint32 *)text_1 + 42);
    *((uint32 *)text_1 + 44) = -1;
    value_5 = -1;
LABEL_10:
    AT(uint8, value_3, value_1) = 0;
    value_6 = *((uint64 *)text_1 + 9244);
    if (*(uint16 *)value_6 == 0xBBEF)
        value_7 = 3LL * (AT(uint8, value_6, 2) == 0xBF);
    else
        value_7 = 0;
    text_3 = (char *)(value_7 + value_6 - 1);
    do
        value_8 = *++text_3;
    while ((uint8)(value_8 - 1) < 0x20u);
    text = "#EXTM3U";
    if (strncmp(text_3, "#EXTM3U", 7u)) {
        value_10 = -1;
        for (i = 0; i != 188; ++i) {
            value_11 = i + 564;
            if (i + 564 >= (uint64)value_1 || value_10 >= 0)
                break;
            if (AT(uint8, value_6, i) == 71 && *(uint8 *)(value_6 + i + 188) == 71 && *(uint8 *)(value_6 + i + 376) == 71 &&
                *(uint8 *)(value_6 + i + 564) == 71)
                value_10 = i;
        }
        if (value_10 < 0) {
            value_24 = *((uint32 *)text_2 + 40);
            *((uint32 *)text_2 + 40) = -1;
            if ((int)value_24 >= 0) {
                (*(void (**)(int64, char *, int64))&ymmword_401A638.m256_f32[6])(value_24, "#EXTM3U", value_11);
                http_delete_connection(*((uint32 *)text_2 + 41));
                value_6 = *((uint64 *)text_2 + 9244);
            }
            text_4 = strstr((char *)value_6, "<MPD");
            value_25 = 3;
            if (text_4 || (value_25 = 4, value_1))
                *((uint32 *)text_2 + 11) = value_25;
            http_request_2 = 3 * (value_1 != 0) + 1;
            goto LABEL_3;
        }
        *((uint32 *)text_2 + 11) = 2;
        if (value_1) {
            pointer_26 = *(uint32 **)((char *)0x120F0LL + (uint64)text_2);
            while (1) {
                value_12 = *((uint32 *)text_2 + 18495);
                value_13 = *((uint32 *)text_2 + 18494) - value_12 + 0x400000;
                if (value_1 < value_13)
                    value_13 = value_1;
                if (*((uint32 *)text_2 + 4))
                    break;
                if (*((uint32 *)text_2 + 18494) - *((uint32 *)text_2 + 18495) == -4194304) {
                    usleep(0x1388u);
                } else {
                    value_14 = value_12 & 0x3FFFFF;
                    text = (char *)value_6;
                    value_15 = (uint32)(0x400000 - value_14);
                    if (value_13 < (uint32)value_15)
                        value_15 = value_13;
                    memcpy((char *)pointer_26 + value_14, (void *)value_6, value_15);
                    *((uint32 *)text_2 + 18495) += value_15;
                    value_6 += value_15;
                    value_1 -= value_15;
                    if (!value_1)
                        goto LABEL_37;
                }
            }
        } else {
        LABEL_37:
            pointer_1 = text_2 + 160;
            if (*((int *)text_2 + 40) < 0) {
            LABEL_50:
                ++*((uint32 *)text_2 + 42);
                value_5 = -1;
                *((uint32 *)text_2 + 44) = -1;
            LABEL_57:
                value_23 = (uint32)*pointer_1;
                *pointer_1 = -1;
                if ((int)value_23 >= 0) {
                    (*(void (**)(int64, char *, int64))&ymmword_401A638.m256_f32[6])(value_23, text, value_11);
                    http_delete_connection(*((uint32 *)text_2 + 41));
                }
                http_request_2 = -100;
                if (!*((uint32 *)text_2 + 4))
                    http_request_2 = 5 * (value_5 >= 0) + 1;
                goto LABEL_3;
            }
            p_src = (char *)&src;
        LABEL_39:
            text = (char *)&src;
            value_16 = (*(int64(**)(uint64, int64 *, int64)) & ymmword_401A638.m256_f32[2])(*((uint32 *)text_2 + 40), &src, 0x4000);
            ++*((uint32 *)text_2 + 42);
            value_5 = value_16;
            *((uint32 *)text_2 + 44) = value_16;
            if (value_16 <= 0)
                goto LABEL_57;
            *((uint32 *)text_2 + 43) += value_16;
            value_17 = value_16;
            pointer_26 = *(uint32 **)((char *)0x120F0LL + (uint64)text_2);
            while (1) {
                value_20 = *((uint32 *)text_2 + 18495);
                value_21 = *((uint32 *)text_2 + 18494) - value_20 + 0x400000;
                if (value_17 < value_21)
                    value_21 = value_17;
                if (*((uint32 *)text_2 + 4))
                    break;
                if (*((uint32 *)text_2 + 18494) - *((uint32 *)text_2 + 18495) == -4194304) {
                    usleep(0x1388u);
                } else {
                    value_18 = value_20 & 0x3FFFFF;
                    text = p_src;
                    value_19 = (uint32)(0x400000 - value_18);
                    if (value_21 < (uint32)value_19)
                        value_19 = value_21;
                    memcpy((char *)pointer_26 + value_18, p_src, value_19);
                    *((uint32 *)text_2 + 18495) += value_19;
                    p_src += value_19;
                    value_17 -= value_19;
                    if (!value_17) {
                        pointer_1 = text_2 + 160;
                        p_src = (char *)&src;
                        if (*((int *)text_2 + 40) >= 0)
                            goto LABEL_39;
                        goto LABEL_50;
                    }
                }
            }
        }
        pointer_1 = text_2 + 160;
        goto LABEL_57;
    }
    *((uint32 *)text_2 + 11) = 1;
    if (value_5 > 0 && value_1 < 0x7FFFF) {
        while (1) {
            value_6 = *((uint64 *)text_2 + 9244);
            if (*((int *)text_2 + 40) < 0)
                break;
            text = (char *)(value_1 + value_6);
            value_22 =
                (*(int64(**)(uint64, char *, uint64)) & ymmword_401A638.m256_f32[2])(*((uint32 *)text_2 + 40), text, 0x7FFFF - value_1);
            ++*((uint32 *)text_2 + 42);
            *((uint32 *)text_2 + 44) = value_22;
            if (value_22 > 0) {
                *((uint32 *)text_2 + 43) += value_22;
                value_1 += value_22;
                if (value_1 < 0x7FFFF)
                    continue;
            }
            value_6 = *((uint64 *)text_2 + 9244);
            goto LABEL_69;
        }
        ++*((uint32 *)text_2 + 42);
        *((uint32 *)text_2 + 44) = -1;
    }
LABEL_69:
    AT(uint8, value_6, value_1) = 0;
    value_26 = *((uint32 *)text_2 + 40);
    *((uint32 *)text_2 + 40) = -1;
    if ((int)value_26 >= 0) {
        (*(void (**)(int64, char *, int64))&ymmword_401A638.m256_f32[6])(value_26, text, value_9);
        amount_1 = http_delete_connection(*((uint32 *)text_2 + 41));
    }
    pointer_2 = *(uint32 **)((char *)((int64 *)0x120E8LL) + (uint64)text_2);
    value_91 = 0;
    value_86 = 0;
    clock_gettime(4, &src);
    value_87 = 1000000 * src;
    wide_1 = value_82 >> 3;
    *(int128 *)((char *)&wide_1 - 8) = 0x20C49BA5E353F7CFuLL;
    value_27 = (wide_1 * (uint128)0x20C49BA5E353F7CFuLL) >> 64;
    value_83 = 0;
    value_84 = 0;
    snprintf(text_2 + 74152, 0x2000u, "%s", 0);
    text_5 = text_2 + 16;
    if ((uint32)parse_hls_playlist(*((uint8 **)text_2 + 9244), pointer_2))
        goto LABEL_72;
    value_28 = *pointer_2 == 0;
    pointer_26 = pointer_2;
    if (value_28) {
        value_92 = value_27;
        dest = text_2 + 74152;
        goto LABEL_87;
    }
    value_93 = (uint32)pointer_2[24588];
    if (!value_93)
        goto LABEL_72;
    value_29 = *((uint32 *)text_2 + 13);
    value_92 = value_27;
    pointer_3 = pointer_2 + 24590;
    value_30 = 0;
    dest = text_2 + 74152;
    LOW32(pointer_25) = 0;
    text_9 = text_2;
    pointer_23 = pointer_2 + 24590;
    LOW32(pointer_24) = value_29;
    value_31 = (uint32)pointer_2[24589];
    value_32 = value_93;
    value_88 = value_31;
    value_94 = 24 * value_31;
    do {
        value_28 = value_88 == 0;
        pointer_4 = &pointer_3[8 * value_30];
        *((uint8 *)pointer_4 + 25) = 0;
        if (value_28)
            goto LABEL_76;
        pointer_5 = (uint8 *)*((uint64 *)pointer_4 + 1);
        value_33 = 0;
        value_34 = 0;
        do {
            if (!*pointer_5)
                break;
            strcmp_2 = strcmp(*(uint64 *)&pointer_26[value_33 / 4 + 24846], pointer_5);
            value_33 += 24LL;
            value_34 |= strcmp_2 == 0;
            *((uint8 *)pointer_4 + 25) = value_34;
        } while (value_94 != value_33);
        value_32 = value_93;
        value_28 = value_34 == 0;
        pointer_3 = pointer_23;
        if (value_28)
        LABEL_76:
            LOW32(pointer_25) = (*((uint8 *)pointer_4 + 24) == 0) | (uint32)pointer_25;
        ++value_30;
    } while (value_30 != value_32);
    if ((uint32)value_32 >= 4) {
        pointer_6 = pointer_26;
        value_35 = (int)pointer_24;
        if ((uint32)value_32 >= 0x20) {
            pointer_11 = pointer_26 + 24844;
            wide_3 = 0u;
            wide_4 = 0u;
            value_63 = 0;
            vector_2 = v_pcmpeqd(vector_2, vector_2);
            wide_5 = 0u;
            wide_6 = 0u;
            wide_7 = 0u;
            wide_8 = 0u;
            wide_9 = 0u;
            wide_10 = 0u;
            wide_11 = 0u;
            wide_12 = 0u;
            wide_13 = 0u;
            wide_14 = 0u;
            vector_3 = AS(Vec128, 0u);
            wide_15 = 0u;
            wide_16 = 0u;
            wide_17 = 0u;
            value_36 = (uint32)value_32 & 0xFFFFFFE0;
            do {
                vector_4 = v256_pmovzxwd(
                    (Vec128)(*(uint128 *)&PUT_DOWN(v_pcmpeqw(
                                 v_pinsrw(
                                     v_pinsrw(
                                         v_pinsrw(
                                             v_pinsrw(
                                                 v_pinsrw(v_pinsrw(v_pinsrw((Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 248] - 1),
                                                                            (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 240] - 1), 1),
                                                                   (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 232] - 1), 2),
                                                          (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 224] - 1), 3),
                                                 (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 216] - 1), 4),
                                             (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 208] - 1), 5),
                                         (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 200] - 1), 6),
                                     (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 192] - 1), 7),
                                 (Vec128)0LL)) ^
                             *(uint128 *)&vector_2));
                *(uint64 *)&wide_18 = vector_4.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_18 + 1) = vector_4.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_19 = vector_4.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_19 + 1) = vector_4.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_4.m256i_i8 = wide_18;
                *(uint128 *)&vector_4.m256i_u64[2] = wide_19;
                *(uint64 *)&wide_20 = wide_18 | wide_3;
                *((uint64 *)&wide_20 + 1) = vector_4.m256i_i64[1] | *((uint64 *)&wide_3 + 1);
                *(uint64 *)&wide_21 = wide_19 | wide_4;
                *((uint64 *)&wide_21 + 1) = vector_4.m256i_i64[3] | *((uint64 *)&wide_4 + 1);
                wide_3 = wide_20;
                wide_4 = wide_21;
                vector_5 = v256_pmovzxwd(
                    (Vec128)(*(uint128 *)&PUT_DOWN(v_pcmpeqw(
                                 v_pinsrw(
                                     v_pinsrw(
                                         v_pinsrw(
                                             v_pinsrw(
                                                 v_pinsrw(v_pinsrw(v_pinsrw((Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 184] - 1),
                                                                            (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 176] - 1), 1),
                                                                   (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 168] - 1), 2),
                                                          (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 160] - 1), 3),
                                                 (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 152] - 1), 4),
                                             (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 144] - 1), 5),
                                         (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 136] - 1), 6),
                                     (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 128] - 1), 7),
                                 (Vec128)0LL)) ^
                             *(uint128 *)&vector_2));
                *(uint64 *)&wide_22 = vector_5.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_22 + 1) = vector_5.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_23 = vector_5.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_23 + 1) = vector_5.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_5.m256i_i8 = wide_22;
                *(uint128 *)&vector_5.m256i_u64[2] = wide_23;
                *(uint64 *)&wide_24 = wide_5 | wide_22;
                *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_5 + 1) | vector_5.m256i_i64[1];
                *(uint64 *)&wide_25 = wide_6 | wide_23;
                *((uint64 *)&wide_25 + 1) = *((uint64 *)&wide_6 + 1) | vector_5.m256i_i64[3];
                wide_5 = wide_24;
                wide_6 = wide_25;
                vector_6 = v256_pmovzxwd(
                    (Vec128)(*(uint128 *)&PUT_DOWN(v_pcmpeqw(
                                 v_pinsrw(
                                     v_pinsrw(
                                         v_pinsrw(
                                             v_pinsrw(
                                                 v_pinsrw(v_pinsrw(v_pinsrw((Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 120] - 1),
                                                                            (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 112] - 1), 1),
                                                                   (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 104] - 1), 2),
                                                          (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 96] - 1), 3),
                                                 (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 88] - 1), 4),
                                             (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 80] - 1), 5),
                                         (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 72] - 1), 6),
                                     (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 64] - 1), 7),
                                 (Vec128)0LL)) ^
                             *(uint128 *)&vector_2));
                *(uint64 *)&wide_26 = vector_6.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_26 + 1) = vector_6.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_27 = vector_6.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_27 + 1) = vector_6.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_6.m256i_i8 = wide_26;
                *(uint128 *)&vector_6.m256i_u64[2] = wide_27;
                *(uint64 *)&wide_28 = wide_7 | wide_26;
                *((uint64 *)&wide_28 + 1) = *((uint64 *)&wide_7 + 1) | vector_6.m256i_i64[1];
                *(uint64 *)&wide_29 = wide_8 | wide_27;
                *((uint64 *)&wide_29 + 1) = *((uint64 *)&wide_8 + 1) | vector_6.m256i_i64[3];
                wide_7 = wide_28;
                wide_8 = wide_29;
                vector_7 = v256_pmovzxwd(
                    (Vec128)(*(uint128 *)&PUT_DOWN(v_pcmpeqw(
                                 v_pinsrw(
                                     v_pinsrw(
                                         v_pinsrw(
                                             v_pinsrw(
                                                 v_pinsrw(v_pinsrw(v_pinsrw((Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 56] - 1),
                                                                            (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 48] - 1), 1),
                                                                   (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 40] - 1), 2),
                                                          (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 32] - 1), 3),
                                                 (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 24] - 1), 4),
                                             (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 16] - 1), 5),
                                         (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 8] - 1), 6),
                                     (Vec128)HIGH16(pointer_11[value_63 / 4 - 1]), 7),
                                 (Vec128)0LL)) ^
                             *(uint128 *)&vector_2));
                *(uint64 *)&wide_30 = vector_7.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_30 + 1) = vector_7.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_31 = vector_7.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_31 + 1) = vector_7.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_7.m256i_i8 = wide_30;
                *(uint128 *)&vector_7.m256i_u64[2] = wide_31;
                *(uint64 *)&wide_32 = wide_9 | wide_30;
                *((uint64 *)&wide_32 + 1) = *((uint64 *)&wide_9 + 1) | vector_7.m256i_i64[1];
                *(uint64 *)&wide_33 = wide_10 | wide_31;
                *((uint64 *)&wide_33 + 1) = *((uint64 *)&wide_10 + 1) | vector_7.m256i_i64[3];
                wide_9 = wide_32;
                wide_10 = wide_33;
                vector_8 = v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint32)pointer_11[value_63 / 4 - 184],
                                                                                          (Vec128)LOW8(pointer_11[value_63 / 4 - 176]), 1),
                                                                                 (Vec128)LOW8(pointer_11[value_63 / 4 - 168]), 2),
                                                                        (Vec128)LOW8(pointer_11[value_63 / 4 - 160]), 3),
                                                               (Vec128)LOW8(pointer_11[value_63 / 4 - 152]), 4),
                                                      (Vec128)LOW8(pointer_11[value_63 / 4 - 144]), 5),
                                             (Vec128)LOW8(pointer_11[value_63 / 4 - 136]), 6),
                                    (Vec128)LOW8(pointer_11[value_63 / 4 - 128]), 7);
                vector_9 = v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint32)pointer_11[value_63 / 4 - 120],
                                                                                          (Vec128)LOW8(pointer_11[value_63 / 4 - 112]), 1),
                                                                                 (Vec128)LOW8(pointer_11[value_63 / 4 - 104]), 2),
                                                                        (Vec128)LOW8(pointer_11[value_63 / 4 - 96]), 3),
                                                               (Vec128)LOW8(pointer_11[value_63 / 4 - 88]), 4),
                                                      (Vec128)LOW8(pointer_11[value_63 / 4 - 80]), 5),
                                             (Vec128)LOW8(pointer_11[value_63 / 4 - 72]), 6),
                                    (Vec128)LOW8(pointer_11[value_63 / 4 - 64]), 7);
                vector_10 = v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint32)pointer_11[value_63 / 4 - 56],
                                                                                           (Vec128)LOW8(pointer_11[value_63 / 4 - 48]), 1),
                                                                                  (Vec128)LOW8(pointer_11[value_63 / 4 - 40]), 2),
                                                                         (Vec128)LOW8(pointer_11[value_63 / 4 - 32]), 3),
                                                                (Vec128)LOW8(pointer_11[value_63 / 4 - 24]), 4),
                                                       (Vec128)LOW8(pointer_11[value_63 / 4 - 16]), 5),
                                              (Vec128)LOW8(pointer_11[value_63 / 4 - 8]), 6),
                                     (Vec128)LOW8(pointer_11[value_63 / 4]), 7);
                vector_11 = v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint32)pointer_11[value_63 / 4 - 248],
                                                                                           (Vec128)LOW8(pointer_11[value_63 / 4 - 240]), 1),
                                                                                  (Vec128)LOW8(pointer_11[value_63 / 4 - 232]), 2),
                                                                         (Vec128)LOW8(pointer_11[value_63 / 4 - 224]), 3),
                                                                (Vec128)LOW8(pointer_11[value_63 / 4 - 216]), 4),
                                                       (Vec128)LOW8(pointer_11[value_63 / 4 - 208]), 5),
                                              (Vec128)LOW8(pointer_11[value_63 / 4 - 200]), 6),
                                     (Vec128)LOW8(pointer_11[value_63 / 4 - 192]), 7);
                value_63 += 1024LL;
                vector_12 = v256_pmovzxbd(v_pcmpeqb(vector_11, (Vec128)0LL));
                *(uint64 *)&wide_34 = vector_12.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_34 + 1) = vector_12.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_35 = vector_12.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_35 + 1) = vector_12.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_12.m256i_i8 = wide_34;
                *(uint128 *)&vector_12.m256i_u64[2] = wide_35;
                *(uint64 *)&wide_36 = wide_34 | wide_11;
                *((uint64 *)&wide_36 + 1) = vector_12.m256i_i64[1] | *((uint64 *)&wide_11 + 1);
                *(uint64 *)&wide_37 = wide_35 | wide_12;
                *((uint64 *)&wide_37 + 1) = vector_12.m256i_i64[3] | *((uint64 *)&wide_12 + 1);
                wide_11 = wide_36;
                wide_12 = wide_37;
                vector_13 = v256_pmovzxbd(v_pcmpeqb(vector_8, (Vec128)0LL));
                *(uint64 *)&wide_38 = vector_13.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_38 + 1) = vector_13.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_39 = vector_13.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_39 + 1) = vector_13.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_13.m256i_i8 = wide_38;
                *(uint128 *)&vector_13.m256i_u64[2] = wide_39;
                *(uint64 *)&wide_40 = wide_38 | wide_13;
                *((uint64 *)&wide_40 + 1) = vector_13.m256i_i64[1] | *((uint64 *)&wide_13 + 1);
                *(uint64 *)&wide_41 = wide_39 | wide_14;
                *((uint64 *)&wide_41 + 1) = vector_13.m256i_i64[3] | *((uint64 *)&wide_14 + 1);
                wide_13 = wide_40;
                wide_14 = wide_41;
                amount_3 = *(double *)&wide_40;
                vector_14 = v256_pmovzxbd(v_pcmpeqb(vector_9, (Vec128)0LL));
                *(uint64 *)&wide_42 = vector_14.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_42 + 1) = vector_14.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_43 = vector_14.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_43 + 1) = vector_14.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_14.m256i_i8 = wide_42;
                *(uint128 *)&vector_14.m256i_u64[2] = wide_43;
                vector_15.m128i_i64[0] = wide_42 | vector_3.m128i_i64[0];
                vector_15.m128i_i64[1] = vector_14.m256i_i64[1] | vector_3.m128i_i64[1];
                *(uint64 *)&wide_44 = wide_43 | wide_15;
                *((uint64 *)&wide_44 + 1) = vector_14.m256i_i64[3] | *((uint64 *)&wide_15 + 1);
                vector_3 = vector_15;
                wide_15 = wide_44;
                vector_1 = vector_15;
                vector_16 = v256_pmovzxbd(v_pcmpeqb(vector_10, (Vec128)0LL));
                *(uint64 *)&wide_45 = vector_16.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_45 + 1) = vector_16.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_46 = vector_16.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_46 + 1) = vector_16.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_16.m256i_i8 = wide_45;
                *(uint128 *)&vector_16.m256i_u64[2] = wide_46;
                *(uint64 *)&wide_47 = wide_45 | wide_16;
                *((uint64 *)&wide_47 + 1) = vector_16.m256i_i64[1] | *((uint64 *)&wide_16 + 1);
                *(uint64 *)&wide_48 = wide_46 | wide_17;
                *((uint64 *)&wide_48 + 1) = vector_16.m256i_i64[3] | *((uint64 *)&wide_17 + 1);
                wide_16 = wide_47;
                wide_17 = wide_48;
            } while ((uint64)((uint32)value_32 >> 5) << 10 != value_63);
            wide_51 = JOIN128(*((uint64 *)&wide_5 + 1), wide_24) | JOIN128(*((uint64 *)&wide_3 + 1), wide_20);
            wide_52 = JOIN128(*((uint64 *)&wide_6 + 1), wide_25) | JOIN128(*((uint64 *)&wide_4 + 1), wide_21);
            wide_49 = wide_51;
            wide_50 = wide_52;
            wide_53 = JOIN128(*((uint64 *)&wide_7 + 1), wide_28) | JOIN128(*((uint64 *)&wide_49 + 1), wide_51);
            wide_54 = JOIN128(*((uint64 *)&wide_8 + 1), wide_29) | JOIN128(*((uint64 *)&wide_50 + 1), wide_52);
            *(uint64 *)&wide_55 = wide_32 | wide_28 | wide_51;
            *((uint64 *)&wide_55 + 1) = *((uint64 *)&wide_9 + 1) | *((uint64 *)&wide_53 + 1);
            *(uint64 *)&wide_56 = wide_33 | wide_29 | wide_52;
            *((uint64 *)&wide_56 + 1) = *((uint64 *)&wide_10 + 1) | *((uint64 *)&wide_54 + 1);
            vector_17 = (Vec128)(wide_55 | wide_56 | *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(wide_55 | wide_56), 238)));
            value_37 = vector_17.m128i_i32[0] | v_pshufd(vector_17, 85).m128i_u32[0];
            wide_57 = JOIN128(*((uint64 *)&wide_13 + 1), wide_40) | JOIN128(*((uint64 *)&wide_11 + 1), wide_36);
            wide_58 = JOIN128(*((uint64 *)&wide_14 + 1), wide_41) | JOIN128(*((uint64 *)&wide_12 + 1), wide_37);
            *(uint64 *)&wide_61 = vector_15.m128i_i64[0] | wide_40 | wide_36;
            *((uint64 *)&wide_61 + 1) = vector_3.m128i_i64[1] | *((uint64 *)&wide_57 + 1);
            *(uint64 *)&wide_62 = wide_44 | wide_41 | wide_37;
            *((uint64 *)&wide_62 + 1) = *((uint64 *)&wide_15 + 1) | *((uint64 *)&wide_58 + 1);
            wide_59 = wide_61;
            wide_60 = wide_62;
            *(uint64 *)&wide_63 = wide_47 | wide_61;
            *((uint64 *)&wide_63 + 1) = *((uint64 *)&wide_16 + 1) | *((uint64 *)&wide_59 + 1);
            *(uint64 *)&wide_64 = wide_48 | wide_62;
            *((uint64 *)&wide_64 + 1) = *((uint64 *)&wide_17 + 1) | *((uint64 *)&wide_60 + 1);
            vector_18 = (Vec128)(wide_63 | wide_64 | *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(wide_63 | wide_64), 238)));
            *(uint64 *)&amount_2 = v_pshufd(vector_18, 85).m128i_u64[0];
            value_38 = vector_18.m128i_i32[0] | LOW32(amount_2);
            if ((uint32)value_36 == (uint32)value_32)
                goto LABEL_173;
            if ((value_32 & 0x1C) == 0)
                goto LABEL_171;
        } else {
            value_36 = 0;
            value_37 = 0;
            value_38 = 0;
        }
        LOW32(wide_65) = 1;
        DWORD1(wide_65) = 1;
        DWORD2(wide_65) = 1;
        HIGH32(wide_65) = 1;
        value_64 = value_36;
        vector_19 = (Vec128)value_37;
        vector_20 = (Vec128)value_38;
        vector_1 = v_pcmpeqd(vector_1, vector_1);
        value_36 = (uint32)value_32 & 0xFFFFFFFC;
        value_65 = 8 * value_64;
        value_66 = value_64 - value_36;
        pointer_12 = (uint8 *)&pointer_26[value_65 + 24620];
        do {
            *(uint128 *)&vector_19 |=
                *(uint128 *)&PUT_DOWN(v_pmovzxwd(
                    (Vec128)(*(uint128 *)&PUT_DOWN(v_pcmpeqw(v_pinsrw(v_pinsrw(v_pinsrw((Vec128) * ((uint16 *)pointer_12 - 49),
                                                                                        (Vec128) * ((uint16 *)pointer_12 - 33), 1),
                                                                               (Vec128) * ((uint16 *)pointer_12 - 17), 2),
                                                                      (Vec128) * ((uint16 *)pointer_12 - 1), 3),
                                                             (Vec128)0LL)) ^
                             *(uint128 *)&vector_1))) &
                wide_65;
            vector_21 = v_pinsrb(v_pinsrb(v_pinsrb((Vec128) * ((uint32 *)pointer_12 - 24), (Vec128) * (pointer_12 - 64), 1),
                                          (Vec128) * (pointer_12 - 32), 2),
                                 (Vec128)*pointer_12, 3);
            pointer_12 += 128;
            value_28 = value_66 == -4;
            value_66 += 4;
            *(uint128 *)&vector_20 |= *(uint128 *)&PUT_DOWN(v_pmovzxbd(v_pcmpeqb(vector_21, (Vec128)0LL))) & wide_65;
        } while (!value_28);
        vector_22 = (Vec128)(*(uint128 *)&vector_19 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_19, 238)));
        *(uint64 *)&amount_3 = v_pshufd(vector_22, 85).m128i_u64[0];
        value_37 = vector_22.m128i_i32[0] | LOW32(amount_3);
        vector_23 = (Vec128)(*(uint128 *)&vector_20 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_20, 238)));
        *(uint64 *)&amount_2 = v_pshufd(vector_23, 85).m128i_u64[0];
        value_38 = vector_23.m128i_i32[0] | LOW32(amount_2);
        if ((uint32)value_36 == (uint32)value_32)
            goto LABEL_173;
        goto LABEL_171;
    }
    pointer_6 = pointer_26;
    value_35 = (int)pointer_24;
    value_36 = 0;
    value_37 = 0;
    value_38 = 0;
LABEL_171:
    value_67 = value_32 - value_36;
    pointer_13 = &pointer_6[8 * value_36 + 24596];
    do {
        value_37 |= *((uint16 *)pointer_13 - 1) != 0;
        value_68 = *pointer_13 == 0;
        pointer_13 += 32;
        value_38 |= value_68;
        --value_67;
    } while (value_67);
LABEL_173:
    pointer_14 = pointer_6 + 24594;
    value_69 = -1;
    value_70 = 0;
    do {
        value_71 = value_69;
        if ((!value_38 || !*((uint8 *)pointer_14 + 8)) && (!(uint32)pointer_25 || !*((uint8 *)pointer_14 + 9))) {
            pointer_15 = &pointer_3[8 * value_69];
            if (!value_37) {
                if (value_69 >= 0) {
                    value_75 = *pointer_14;
                    value_76 = pointer_15[4];
                    value_74 = *pointer_14 >= 0xAAE60;
                    if (value_74 == value_76 < 0xAAE60)
                        goto LABEL_195;
                    if (value_75 < 0xAAE60) {
                        if (value_75 <= value_76)
                            goto LABEL_174;
                    } else if (value_75 >= value_76) {
                        goto LABEL_174;
                    }
                }
            LABEL_200:
                value_69 = value_70;
                goto LABEL_174;
            }
            value_72 = *((uint16 *)pointer_14 + 3);
            value_69 = value_70;
            if (value_71 >= 0)
                value_69 = value_71;
            if (*((uint16 *)pointer_14 + 3)) {
                value_69 = value_70;
                if (value_71 >= 0) {
                    value_73 = *((uint16 *)pointer_15 + 11);
                    value_74 = value_35 <= value_72;
                    if (*((uint16 *)pointer_15 + 11)) {
                        value_32 = value_93;
                        if (value_35 <= value_72 != value_35 > value_73) {
                            if (value_35 <= value_72 || (uint16)value_72 == (uint16)value_73) {
                                value_69 = value_71;
                                if (*pointer_14 >= pointer_15[4])
                                    goto LABEL_174;
                            } else {
                                value_69 = value_71;
                                if ((uint16)value_72 <= (uint16)value_73)
                                    goto LABEL_174;
                            }
                            goto LABEL_200;
                        }
                    LABEL_195:
                        value_69 = value_71;
                        if (!value_74)
                            goto LABEL_174;
                    }
                    goto LABEL_200;
                }
            }
        }
    LABEL_174:
        text_2 = text_9;
        ++value_70;
        pointer_14 += 8;
    } while (value_32 != value_70);
    if (value_69 < 0)
        goto LABEL_72;
    pointer_16 = &pointer_3[8 * value_69];
    if (!value_88 || (pointer_17 = pointer_26, !*((uint8 *)pointer_16 + 25))) {
        pointer_25 = 0;
        goto LABEL_212;
    }
    value_77 = *((uint64 *)pointer_16 + 1);
    value_78 = 0;
    pointer_25 = 0;
    while (2) {
        if ((uint32)strcmp(*(uint64 *)&pointer_17[value_78 / 4 + 24846], value_77)) {
        LABEL_206:
            value_78 += 24LL;
            if (value_94 == value_78)
                goto LABEL_212;
            continue;
        }
        break;
    }
    value_79 = *((uint8 *)0x18448LL + (uint64)&pointer_17[value_78 / 4]);
    if (!pointer_25) {
        pointer_25 = *(void **)&pointer_17[value_78 / 4 + 24848];
        if (value_79)
            goto LABEL_212;
        goto LABEL_206;
    }
    if (!value_79)
        goto LABEL_206;
    pointer_25 = *(void **)&pointer_17[value_78 / 4 + 24848];
LABEL_212:
    pointer_18 = *(void **)pointer_16;
    pointer_19 = pointer_16;
    text_6 = s1;
    if ((uint32)resolve_redirect_location(s1, pointer_18, dest))
        goto LABEL_72;
    if (pointer_25) {
        redirect_location = resolve_redirect_location(text_6, pointer_25, (char *)0x141A8LL + (uint64)text_2);
        text_7 = ", its sound is a separate playlist";
        if (redirect_location)
            text_7 = &byte_a816a4;
        LOW8(value_94) = redirect_location != 0;
    } else {
        text_7 = &byte_a816a4;
        LOW8(value_94) = 1;
    }
    pointer_20 = pointer_26;
    text_5 = text_10;
    log_tv_message("hls: %u variants, took %ux%u %u kbit/s%s", pointer_26[24588], *((uint16 *)pointer_19 + 10),
                   *((uint16 *)pointer_19 + 11), pointer_19[4] / 0x3E8u, text_7);
    amount_1 = 0.0;
    http_request_2 = download_stream_data((uint32)text_2, (uint32)dest, (uint32)text_6, 0, *((uint64 *)text_2 + 9244), 0, 0, 0);
    if (http_request_2)
        goto LABEL_3;
    if ((uint32)parse_hls_playlist(*((uint8 **)text_2 + 9244), pointer_20))
        goto LABEL_72;
    value_80 = *pointer_20;
    LOW8(value_94) = (*pointer_20 != 0) | value_94;
    if ((uint8)value_94) {
        if (!value_80)
            goto LABEL_87;
    LABEL_72:
        http_request_2 = 4;
        goto LABEL_3;
    }
    malloc_thunk_2 = malloc_thunk(0x100000u);
    *(uint64 *)((char *)0x12180LL + (uint64)text_2) = malloc_thunk_2;
    if (malloc_thunk_2 && (malloc_thunk_3 = malloc_thunk(0x80000u), (*((uint64 *)text_2 + 9267) = malloc_thunk_3) != 0) &&
        (value_81 = (int)malloc_thunk_3, pointer_21 = malloc_thunk(0x185B8u), (*((uint64 *)text_2 + 9268) = pointer_21) != 0)) {
        amount_1 = 0.0;
        pointer_22 = pointer_21;
        download_stream_data_2 =
            download_stream_data((uint32)text_2, (uint8 *)((char *)0x141A8LL + (uint64)text_2), (int)text_2 + 90536, 0, value_81, 0, 0, 0);
        if (download_stream_data_2 || (uint32)parse_hls_playlist(*((uint8 **)text_2 + 9267), pointer_22) || *pointer_22 || !pointer_22[6]) {
            value_94 = 0;
            log_tv_message("hls: the sound playlist failed (%d): picture only", download_stream_data_2);
        } else {
            value_94 = (int64)pointer_22;
            atomic_or(buffer_1, 0);
            *((uint32 *)text_2 + 18533) = 1;
        }
    } else {
    LABEL_87:
        value_94 = 0;
    }
    pointer_7 = 0;
    snprintf(text_2 + 57568, 0x2000u, "%s", s1);
    pointer_8 = pointer_26;
    http_request_2 = 4;
    if (!pointer_26[6])
        goto LABEL_3;
    value_93 = 0;
    pointer_24 = pointer_26 + 390;
    pointer_23 = pointer_26 + 18;
    value_39 = value_87 + (value_92 >> 4);
    value_87 = (int64)(pointer_26 + 102);
    value_92 = value_39;
    while (2) {
        if (pointer_8[2]) {
        LABEL_223:
            text_8 = "DRM segments (SAMPLE-AES)";
            goto LABEL_229;
        }
        if (!pointer_8[4]) {
            value_40 = value_94;
            pointer_25 = pointer_7;
            if (value_94) {
                if (AT(uint32, value_94, 8))
                    goto LABEL_223;
                if (AT(uint32, value_94, 16)) {
                    text_8 = "byte ranges";
                    goto LABEL_229;
                }
            }
            clock_gettime(4, &src);
            value_88 = src;
            value_89 = 0;
            value_90 = 0;
            text_9 = (char *)(((value_82 >> 3) * (uint128)0x20C49BA5E353F7CFuLL) >> 64);
            value_41 = value_91;
            value_42 = *((uint64 *)pointer_26 + 4);
            if (value_91 < value_42) {
                if (pointer_26[1] || (value_43 = pointer_26[10], value_43 < 4))
                    value_44 = 0;
                else
                    value_44 = value_43 - 3;
                goto LABEL_99;
            }
            value_45 = (uint32)pointer_26[10];
            if (value_91 > value_42 + value_45) {
                if ((int)value_93 < 2) {
                    value_46 = (uint32)(value_93 + 1);
                    goto LABEL_104;
                }
                value_44 = (uint32)(value_45 - 3);
                if (pointer_26[1])
                    value_44 = 0;
                if ((uint32)value_45 < 4)
                    value_44 = 0;
            LABEL_99:
                value_41 = value_42 + value_44;
            }
            value_46 = 0;
        LABEL_104:
            value_93 = value_46;
            value_91 = value_41;
            if (value_40) {
                value_47 = value_86;
                value_48 = AT(uint64, value_40, 32);
                if (value_86 >= value_48) {
                    value_51 = AT(uint32, value_40, 40);
                    if (value_86 <= value_48 + value_51)
                        goto LABEL_113;
                    if ((int)pointer_25 >= 2) {
                        value_62 = (uint32)(value_51 - 3);
                        if (AT(uint32, value_40, 4))
                            value_62 = 0;
                        if ((uint32)value_51 < 4)
                            value_62 = 0;
                        pointer_25 = 0;
                        value_47 = value_48 + value_62;
                    } else {
                        pointer_25 = (void *)(uint32)((uint32)pointer_25 + 1);
                    }
                } else {
                    if (AT(uint32, value_40, 4) || (value_49 = AT(uint32, value_40, 40), value_49 < 4))
                        value_50 = 0;
                    else
                        value_50 = value_49 - 3;
                    value_47 = value_48 + value_50;
                LABEL_113:
                    pointer_25 = 0;
                }
                value_86 = value_47;
            }
            if (value_41 == -1) {
                value_52 = 0;
                value_53 = 0;
            } else {
                do {
                    if (*(uint32 *)text_5)
                        break;
                    separate_sound_segments = feed_separate_sound_segments((uint32)text_2, (uint32)pointer_26, (uint32)s1, 1,
                                                                           (uint32)&value_91, (int)value_41 + 1, &value_83, &value_89);
                    if (separate_sound_segments)
                        goto LABEL_163;
                    if (value_94) {
                        separate_sound_segments = feed_separate_sound_segments((uint32)text_2, value_94, (int)text_2 + 90536, 2,
                                                                               (uint32)&value_86, -1, &value_84, &value_90);
                        if (separate_sound_segments)
                            goto LABEL_163;
                    }
                    value_28 = value_91 == value_41;
                    value_41 = value_91;
                } while (!value_28);
                value_53 = value_89;
                value_52 = value_90 != 0;
            }
            if (value_53 || value_52) {
                clock_gettime(4, &src);
                *(uint128 *)(&value_53 - 2) = 0x20C49BA5E353F7CFuLL;
                value_92 = 1000000 * src + value_82 / 0x3E8;
            }
            http_request_2 = -100;
            if (*(uint32 *)text_5)
                goto LABEL_3;
            pointer_9 = pointer_26;
            http_request_2 = 6;
            if (pointer_26[1])
                goto LABEL_3;
            clock_gettime(4, &src);
            wide_2 = value_82 >> 3;
            *(int128 *)((char *)&wide_2 - 8) = 0x20C49BA5E353F7CFuLL;
            value_54 = (uint32)pointer_9[6];
            pointer_10 = dest;
            if (((uint64)((wide_2 * (uint128)0x20C49BA5E353F7CFuLL) >> 64) >> 4) - value_92 > 3000000 * value_54 + 30000000)
                goto LABEL_3;
            if (value_53 && (value_55 = pointer_26[10]) != 0) {
                value_56 = pointer_26[12 * (value_55 - 1) + 18];
            } else {
                value_56 = 500 * value_54;
                if (!(uint32)value_54)
                    value_56 = 2000;
            }
            value_57 = (uint64)text_9 >> 4;
            if (value_56 < 1001)
                value_56 = 1000;
            if (value_56 >= 10000)
                value_56 = 10000;
            clock_gettime(4, &src);
            value_58 = 1000000 * (src - value_88) + value_82 / 0x3E8 - value_57;
            text_5 = text_10;
            value_59 = value_56 <= (int)(value_58 / 0x3E8);
            value_60 = value_56 - value_58 / 0x3E8;
            if (!value_59) {
                value_61 = value_60 + 10;
                do {
                    if (*(uint32 *)text_5)
                        break;
                    usleep(0x2710u);
                    value_61 -= 10;
                } while (value_61 > 10);
            }
            http_request_2 = -100;
            if (*(uint32 *)text_5)
                goto LABEL_3;
            separate_sound_segments = ((int64 (*)())reload_hls_playlist)(
                text_2, text_2 + 57568, s1, pointer_10, *((uint64 *)text_2 + 9244), pointer_26, amount_1, amount_2, amount_3,
                *(double *)vector_1.m128i_i64, amount_6, amount_7, *(double *)vector_2.m128i_i64);
            if (separate_sound_segments ||
                value_94 && (separate_sound_segments = ((int64 (*)())reload_hls_playlist)(
                                 text_2, text_2 + 90536, text_2 + 90536, (char *)0x141A8LL + (uint64)text_2, *((uint64 *)text_2 + 9267),
                                 value_94, amount_1, amount_2, amount_3, *(double *)vector_1.m128i_i64, amount_8, amount_9,
                                 *(double *)vector_2.m128i_i64)) != 0) {
            LABEL_163:
                http_request_2 = separate_sound_segments;
                goto LABEL_3;
            }
            pointer_8 = pointer_26;
            pointer_7 = pointer_25;
            http_request_2 = 4;
            if (!pointer_26[6])
                goto LABEL_3;
            continue;
        }
        break;
    }
    text_8 = "byte ranges";
    if (value_94) {
        text_8 = "DRM segments (SAMPLE-AES)";
        if (!AT(uint32, value_94, 8))
            text_8 = "byte ranges";
    }
LABEL_229:
    log_tv_message("hls: %s: not supported", text_8);
    http_request_2 = 4;
LABEL_3:
    *((uint32 *)text_2 + 8) = http_request_2;
    *((uint32 *)text_2 + 18532) = 1;
    *((uint32 *)text_2 + 18496) = 1;
    *((uint32 *)text_2 + 5) = 1;
    return 0;
}

// ============================================================================
//  Stream Downloading
// ============================================================================

extern Vec256 ymmword_401A638;

// Downloads one playlist or segment, decrypting it when a key is given.
int64 download_stream_data(uint32 *pointer_1, int64 arg_1, int64 arg_2, uint32 arg_3, int64 arg_4, uint32 *pointer_2, int64 arg_5,
                           int64 arg_6) {
    int64 result, value_1, value_2, value_3, value_4, value_5, value_7, value_15, value_17, value_23, value_28, value_29, value_30,
        value_31;
    int64 value_34, value_35, value_37;
    int value_6, value_9, value_11, value_12, value_13, value_20, value_25, value_32, value_36, value_39;
    uint32 value_8, value_10, value_14, value_16, value_18, value_19, value_24, value_26, value_33, value_38;
    uint64 value_21;
    bool value_22;
    uint8 value_27;
    uint32 *pointer_3;
    uint8 *pointer_4;
    uint8 *pointer_5;
    uint32 *pointer_6;
    char *text_1;
    uint8 src[15];
    uint8 buffer_1[256];
    uint32 *pointer_7;
    uint32 *pointer_8;
    void *pointer_9;

    pointer_3 = pointer_1;
    result = open_http_request(pointer_1 + 40, arg_1, arg_2, &value_32, pointer_1 + 4);
    if ((uint32)result) {
        pointer_1[10] = value_32;
        return result;
    }
    value_38 = arg_3;
    value_28 = arg_4;
    pointer_7 = pointer_1 + 4;
    pointer_8 = pointer_2;
    if (arg_5)
        result = br_aes_ct_cbcdec_init(buffer_1, arg_5, 16);
    value_1 = value_38;
    value_2 = 74112;
    value_3 = 74120;
    LOW8(result) = value_38 != 0;
    value_39 = result;
    if (value_38 == 1)
        value_2 = 73968;
    value_30 = value_2;
    value_4 = 0x100000;
    if (value_38 == 1) {
        value_4 = 0x400000;
        value_3 = 73976;
    }
    value_37 = value_4;
    value_29 = value_3;
    value_5 = 74124;
    if (value_38 == 1)
        value_5 = 73980;
    value_6 = value_4 - 1;
    value_7 = value_38;
    value_8 = 0;
    value_36 = value_6;
    value_9 = 0;
    value_35 = value_5;
LABEL_12:
    while (2) {
        while (1) {
            LOW32(pointer_9) = value_9;
            pointer_4 = &src[value_9];
            while (1) {
                if ((int)pointer_3[40] < 0) {
                    ++pointer_3[42];
                    pointer_6 = pointer_8;
                    LOW8(value_21) = value_39;
                    pointer_3[44] = -1;
                    value_13 = -1;
                    goto LABEL_50;
                }
                value_1 = value_28 + value_8;
                value_10 = value_7;
                value_11 = 0x7FFFF - value_8;
                if ((uint32)value_7) {
                    value_11 = 0x4000;
                    value_1 = (int64)pointer_4;
                }
                value_12 = (*(int64(**)(uint64, int64, uint64)) & ymmword_401A638.m256_f32[2])((uint32)pointer_3[40], value_1, value_11);
                ++pointer_3[42];
                value_13 = value_12;
                pointer_3[44] = value_12;
                if (value_12 <= 0) {
                    LOW32(value_21) = value_39;
                    value_5 = (uint32)pointer_9;
                    goto LABEL_43;
                }
                pointer_3[43] += value_12;
                value_8 += value_12;
                value_7 = value_10;
                if (value_10)
                    break;
                if (value_8 > 0x7FFFE) {
                    LOW8(value_21) = 0;
                LABEL_41:
                    pointer_6 = pointer_8;
                    goto LABEL_50;
                }
            }
            value_5 = (uint32)(value_12 + (uint32)pointer_9);
            if (!arg_5)
                break;
            value_14 = (value_5 & 0xFFFFFFF0) - 16;
            if ((value_5 & 0xFFFFFFF0) == 0)
                value_14 = 0;
            if ((value_5 & 0xFFFFFFF0) != (uint32)value_5)
                value_14 = value_5 & 0xFFFFFFF0;
            value_9 = value_12 + (uint32)pointer_9;
            if (value_14) {
                value_1 = arg_6;
                value_15 = (uint32)(value_13 + (uint32)pointer_9);
                br_aes_ct_cbcdec_run(buffer_1, arg_6, src, value_14);
                value_5 = value_15;
                goto LABEL_28;
            }
        }
        value_9 = 0;
        value_14 = value_5;
        if (!(uint32)value_5)
            continue;
        break;
    }
LABEL_28:
    if (pointer_3[4]) {
        LOW8(value_21) = 1;
        goto LABEL_41;
    }
    value_33 = value_14;
    value_16 = value_14;
    LOW32(value_21) = value_37;
    pointer_9 = pointer_3;
    value_31 = value_5;
    value_17 = *(uint64 *)((char *)pointer_3 + value_30);
    pointer_5 = src;
    value_34 = value_17;
    while (1) {
        value_1 = (int64)pointer_9;
        value_18 = value_36 & *(uint32 *)((uint8 *)pointer_9 + value_35);
        value_7 = (uint32)(value_21 + *(uint32 *)((char *)pointer_9 + value_29) - *(uint32 *)((char *)pointer_9 + value_35));
        value_19 = value_21 + *(uint32 *)((char *)pointer_9 + value_29) - *(uint32 *)((char *)pointer_9 + value_35);
        if (value_16 < (uint32)value_7)
            value_19 = value_16;
        if (*((uint32 *)pointer_9 + 4))
            break;
        if ((uint32)value_7) {
            value_21 = (uint32)value_37 - value_18;
            if (value_19 < (uint32)value_21)
                value_21 = value_19;
            memcpy((void *)(value_34 + value_18), pointer_5, value_21);
            pointer_5 += value_21;
            value_16 -= value_21;
            *(uint32 *)((char *)pointer_9 + value_35) += value_21;
            LOW32(value_21) = value_37;
            if (!value_16) {
            LABEL_38:
                value_20 = value_31 - value_33;
                value_1 = (int64)&src[value_33];
                memmove(src, (void *)value_1, (uint32)value_31 - value_33);
                value_7 = value_38;
                pointer_3 = pointer_9;
                value_9 = value_20;
                goto LABEL_12;
            }
        } else {
            usleep(0x1388u);
            if (!value_16)
                goto LABEL_38;
        }
    }
    value_5 = value_31;
    pointer_3 = pointer_9;
    LOW8(value_21) = 1;
LABEL_43:
    pointer_6 = pointer_8;
    LOW8(value_7) = arg_5 != 0;
    value_22 = arg_5 != 0 && value_13 == 0;
    if (value_22 && (uint32)value_5 == 16) {
        if (!pointer_3[4]) {
            value_1 = arg_6;
            pointer_9 = src;
            br_aes_ct_cbcdec_run(buffer_1, arg_6, src, 16);
            value_13 = 0;
            value_7 = (uint32)value_27 - 1;
            if ((uint8)(value_27 - 1) <= 0xFu && value_27 != 16) {
                value_39 = value_21;
                value_24 = 16 - value_27;
                value_34 = *(uint64 *)((char *)pointer_3 + value_30);
                while (1) {
                    value_25 = *(uint32 *)((char *)pointer_3 + value_35);
                    value_7 = (uint32)(value_37 + *(uint32 *)((char *)pointer_3 + value_29) - value_25);
                    value_26 = value_36 & value_25;
                    value_5 = (uint32)value_7;
                    if (value_24 < (uint32)value_7)
                        value_5 = value_24;
                    if (pointer_3[4])
                        goto LABEL_41;
                    if ((uint32)value_7) {
                        value_21 = (uint32)value_37 - value_26;
                        value_38 = value_24;
                        text_1 = (char *)pointer_9;
                        if ((uint32)value_5 < (uint32)value_21)
                            value_21 = (uint32)value_5;
                        value_1 = (int64)pointer_9;
                        memcpy((void *)(value_34 + value_26), pointer_9, value_21);
                        *(uint32 *)((char *)pointer_3 + value_35) += value_21;
                        pointer_9 = &text_1[value_21];
                        value_24 = value_38 - value_21;
                        LOW8(value_21) = value_39;
                        if (!value_24)
                            goto LABEL_41;
                    } else {
                        usleep(0x1388u);
                        if (!value_24)
                            goto LABEL_41;
                    }
                }
            }
            goto LABEL_50;
        }
        value_5 = 16;
        value_22 = 1;
    }
    if (value_22 && (uint32)value_5)
        value_13 = pointer_3[4] == 0 ? -1 : value_13;
LABEL_50:
    value_23 = (uint32)pointer_3[40];
    pointer_3[40] = -1;
    if ((int)value_23 >= 0) {
        (*(void (**)(int64, int64, int64, int64))&ymmword_401A638.m256_f32[6])(value_23, value_1, value_5, value_7);
        http_delete_connection((uint32)pointer_3[41]);
    }
    if (!(uint8)value_21)
        AT(uint8, value_28, value_8) = 0;
    if (pointer_6)
        *pointer_6 = value_8;
    result = 4294967196LL;
    if (!*pointer_7)
        return (value_13 < 0) & (uint8)((value_8 == 0) | value_21);
    return result;
}

extern Vec256 ymmword_401A638;

// Probably: downloads the segments of a second playlist up to a given position.
int64 feed_separate_sound_segments(int64 arg_1, int64 arg_2, char *text_1, uint32 arg_3, uint64 *pointer_1, uint64 arg_4, uint32 *pointer_2,
                                   uint32 *pointer_3) {
    uint64 value_1, value_14;
    int64 value_2, value_3, value_4, value_5, value_15, value_17;
    uint32 download_stream_data_2, download_stream_data_3, http_request, value_20;
    int value_6, value_7, i, value_8, value_9, value_11, value_12, value_16, value_19;
    bool value_10, value_13;
    int128 wide_1, wide_2;
    char value_18;
    char *text_2;
    void *pointer_4;
    void *pointer_5;
    uint8 *pointer_6;
    uint8 *pointer_7;
    char buffer_1[8192];
    char s1[8192];
    uint64 *pointer_8;
    char *text_3;
    char *s2;

    value_1 = *pointer_1;
    value_20 = arg_3;
    text_3 = text_1;
    pointer_8 = pointer_1;
    value_17 = 0;
    value_14 = arg_4;
    if (value_1 < arg_4) {
        value_2 = AT(uint64, arg_2, 32);
        if (value_1 < value_2 + (uint64)AT(uint32, arg_2, 40)) {
            text_2 = (char *)(arg_1 + 65760);
            value_17 = 0;
            value_15 = arg_2;
            s2 = (char *)(arg_1 + ((uint64)value_20 << 13) + 90536);
            while (1) {
                if (AT(uint32, arg_1, 16))
                    return value_17;
                value_19 = 0;
                wide_2 = 0u;
                value_3 = arg_2 + 48;
                value_4 = 48 * (value_1 - value_2);
                pointer_4 = *(void **)(arg_2 + 48 + value_4 + 8);
                value_5 = value_3 + value_4;
                if (pointer_4) {
                    if (!(uint32)resolve_redirect_location(text_3, pointer_4, text_2)) {
                        if ((uint32)strcmp(text_2, s2)) {
                            snprintf(s2, 0x2000u, "%s", text_2);
                            download_stream_data_3 =
                                download_stream_data(arg_1, (uint32)text_2, (uint32)text_2, value_20, 0, (uint32)&value_19, 0, 0);
                            if (download_stream_data_3) {
                                download_stream_data_2 = download_stream_data_3;
                                *s2 = 0;
                                goto LABEL_27;
                            }
                        }
                    }
                }
                pointer_5 = *(void **)(value_5 + 16);
                if (!pointer_5)
                    goto LABEL_19;
                download_stream_data_2 = 4;
                if (!(uint32)resolve_redirect_location(text_3, pointer_5, s1))
                    break;
            LABEL_9:
                if (AT(uint8, value_5, 29)) {
                    wide_2 = AT(uint128, value_5, 30);
                    if (download_stream_data_2)
                        goto LABEL_27;
                } else {
                    *(uint64 *)&wide_2 = 0;
                    BYTE8(wide_2) = HIGH8(value_1);
                    BYTE9(wide_2) = BYTE6(value_1);
                    BYTE10(wide_2) = BYTE5(value_1);
                    BYTE11(wide_2) = BYTE4(value_1);
                    BYTE12(wide_2) = BYTE3(value_1);
                    BYTE13(wide_2) = BYTE2(value_1);
                    BYTE14(wide_2) = BYTE1(value_1);
                    HIGH8(wide_2) = value_1;
                    if (download_stream_data_2)
                        goto LABEL_27;
                }
            LABEL_19:
                if ((uint32)resolve_redirect_location(text_3, *(void **)value_5, text_2))
                    return 4;
                wide_1 = wide_2;
                pointer_6 = *(uint8 **)(value_5 + 16);
                if (pointer_6)
                    pointer_6 = &((uint8 *)0x1E1A7LL)[arg_1 + 1];
                download_stream_data_2 =
                    download_stream_data(arg_1, (uint32)text_2, (uint32)text_2, value_20, 0, (uint32)&value_19, pointer_6, &wide_2);
                value_6 = AT(uint32, arg_1, 16);
                if (!download_stream_data_2) {
                    if (value_6)
                        return 0;
                LABEL_32:
                    *pointer_2 = 0;
                    goto LABEL_33;
                }
                if (!(value_19 | value_6)) {
                    wide_2 = wide_1;
                    pointer_7 = *(uint8 **)(value_5 + 16);
                    if (pointer_7)
                        pointer_7 = &((uint8 *)0x1E1A7LL)[arg_1 + 1];
                    download_stream_data_2 =
                        download_stream_data(arg_1, (uint32)text_2, (uint32)text_2, value_20, 0, (uint32)&value_19, pointer_7, &wide_2);
                }
            LABEL_27:
                if (AT(uint32, arg_1, 16))
                    return 0;
                if (!download_stream_data_2)
                    goto LABEL_32;
                value_7 = (*pointer_2)++;
                if (value_7 > 1)
                    return download_stream_data_2;
            LABEL_33:
                *pointer_8 = ++value_1;
                *pointer_3 = 1;
                if (value_1 < value_14) {
                    arg_2 = value_15;
                    value_2 = AT(uint64, value_15, 32);
                    if (value_1 < value_2 + (uint64)AT(uint32, value_15, 40))
                        continue;
                }
                return value_17;
            }
            if (!(uint32)strcmp(s1, arg_1 + 115112)) {
                download_stream_data_2 = 0;
                goto LABEL_9;
            }
            http_request = open_http_request(arg_1 + 160, s1, buffer_1, &value_16, arg_1 + 16);
            if (http_request) {
                download_stream_data_2 = http_request;
                AT(uint32, arg_1, 40) = value_16;
                goto LABEL_9;
            }
            for (i = 0; i < 16; i += value_8) {
                if (AT(int, arg_1, 160) < 0) {
                    ++AT(uint32, arg_1, 168);
                    AT(uint32, arg_1, 176) = -1;
                LABEL_46:
                    value_10 = 1;
                    goto LABEL_47;
                }
                value_8 = (*(int64(**)(uint64, uint8 *, uint64)) & ymmword_401A638.m256_f32[2])(
                    AT(uint32, arg_1, 160), &((uint8 *)0x1E1A7LL)[arg_1 + 1 + (uint32)i], (uint32)(16 - i));
                value_9 = AT(uint32, arg_1, 168);
                AT(uint32, arg_1, 168) = value_9 + 1;
                AT(uint32, arg_1, 176) = value_8;
                if (value_8 <= 0)
                    goto LABEL_46;
                AT(uint32, arg_1, 172) += value_8;
            }
            value_10 = 1;
            if (i != 16)
                goto LABEL_47;
            if (AT(int, arg_1, 160) < 0) {
                AT(uint32, arg_1, 168) = value_9 + 2;
                AT(uint32, arg_1, 176) = -1;
            } else {
                value_11 = (*(int64(**)(uint64, char *, int64)) & ymmword_401A638.m256_f32[2])(AT(uint32, arg_1, 160), &value_18, 1);
                ++AT(uint32, arg_1, 168);
                AT(uint32, arg_1, 176) = value_11;
                if (value_11 <= 0)
                    goto LABEL_53;
                AT(uint32, arg_1, 172) += value_11;
            }
            value_11 = -1;
        LABEL_53:
            value_10 = value_11 != 0;
        LABEL_47:
            value_12 = AT(uint32, arg_1, 160);
            AT(uint32, arg_1, 160) = -1;
            if (value_12 >= 0) {
                value_13 = value_10;
                (*(void (**)(void))&ymmword_401A638.m256_f32[6])();
                http_delete_connection(AT(uint32, arg_1, 164));
                value_10 = value_13;
            }
            download_stream_data_2 = 4;
            if (!value_10) {
                download_stream_data_2 = 0;
                snprintf((char *)(arg_1 + 115112), 0x2000u, "%s", s1);
            }
            goto LABEL_9;
        }
    }
    return value_17;
}

// Decoder callback that reads from the video download ring.
int64 read_video_stream_buffer(uint32 *pointer_1, void *pointer_2, uint32 arg_1) {
    int value_1;
    uint64 value_2;
    uint32 value_3;
    int64 value_4;

    if ((arg_1 & 0x80000000) != 0) {
        LOW32(value_2) = 0x40000000;
        if (!pointer_1[18496])
            LOW32(value_2) = pointer_1[18495] - pointer_1[18494];
    } else {
        value_1 = pointer_1[18494];
        LOW32(value_2) = -1;
        if (!pointer_1[4]) {
            value_3 = pointer_1[18495] - pointer_1[18494];
            if (arg_1 < value_3)
                value_3 = arg_1;
            if (value_3) {
            LABEL_6:
                value_4 = value_1 & 0x3FFFFF;
                value_2 = (uint32)(0x400000 - value_4);
                if (value_3 < (uint32)value_2)
                    value_2 = value_3;
                memcpy(pointer_2, (void *)(*(uint64 *)((char *)0x120F0LL + (uint64)pointer_1) + value_4), value_2);
                pointer_1[18494] += value_2;
            } else {
                while (!pointer_1[18496] || pointer_1[18495] != pointer_1[18494]) {
                    usleep(0xBB8u);
                    value_1 = pointer_1[18494];
                    if (pointer_1[4])
                        return (uint32)value_2;
                    value_3 = pointer_1[18495] - pointer_1[18494];
                    if (arg_1 < value_3)
                        value_3 = arg_1;
                    if (value_3)
                        goto LABEL_6;
                }
                LOW32(value_2) = 0;
            }
        }
    }
    return (uint32)value_2;
}

// Decoder callback that reads from the sound download ring.
int64 read_sound_stream_buffer(uint32 *pointer_1, void *pointer_2, uint32 arg_1) {
    int value_1, value_2, value_3;
    uint64 value_4;
    uint32 value_5;
    int64 value_6;

    if (arg_1) {
        if ((arg_1 & 0x80000000) != 0) {
            LOW32(value_4) = 0x40000000;
            if (!pointer_1[18532])
                LOW32(value_4) = pointer_1[18531] - pointer_1[18530];
        } else {
            value_1 = pointer_1[18531];
            value_2 = pointer_1[18530];
            value_3 = value_2;
            LOW32(value_4) = -1;
            if (!pointer_1[4]) {
                if (value_1 == value_2) {
                    while (!pointer_1[18532] || pointer_1[18531] != pointer_1[18530]) {
                        usleep(0xBB8u);
                        value_1 = pointer_1[18531];
                        value_2 = pointer_1[18530];
                        value_3 = value_2;
                        if (pointer_1[4])
                            return (uint32)value_4;
                        if (value_1 != value_2)
                            goto LABEL_9;
                    }
                    LOW32(value_4) = 0;
                } else {
                LABEL_9:
                    value_5 = value_1 - value_2;
                    value_6 = value_3 & 0xFFFFF;
                    if (arg_1 < value_5)
                        value_5 = arg_1;
                    value_4 = (uint32)(0x100000 - value_6);
                    if (value_5 < (uint32)value_4)
                        value_4 = value_5;
                    memcpy(pointer_2, (void *)(*(uint64 *)((char *)0x12180LL + (uint64)pointer_1) + value_6), value_4);
                    pointer_1[18530] += value_4;
                }
            }
        }
    } else {
        LOW32(value_4) = pointer_1[18533];
    }
    return (uint32)value_4;
}

// ============================================================================
//  HLS Playlists
// ============================================================================

// Parses an M3U8 playlist into variants or segments.
int64 parse_hls_playlist(uint8 *pointer_1, int64 arg_1) {
    int64 value_1, result, current_hls_attribute, value_6, value_7, value_8, value_10, value_13, value_14, value_18, value_20, value_23,
        value_26, value_28;
    int64 value_33, value_35, value_37, value_39, value_42, value_45, hex_key_value, hls_attribute, value_47, value_48, value_49, value_50,
        value_51, value_52;
    int64 value_53, value_54, value_56, value_58, current_hls_attribute_2, value_60, value_61;
    char value_2;
    int value_3, value_5, value_12, value_15, value_16, value_21, value_29, value_30, value_62;
    uint64 value_4, value_9, value_11, value_17, value_19, value_22, value_24, value_25, value_27, value_31, value_32, value_34, value_36,
        value_38;
    uint64 value_41, value_43, value_44, value_46, value_55, value_57, value_59;
    bool value_40;
    int128 wide_1;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text_8;
    char *text_9;
    char *text_10;
    char *text_11;
    char *i;
    char *text_12;
    char *text_13;
    char *text_14;
    char *text_15;
    char *text_16;
    char *text_17;
    char *text_18;
    char *text_19;
    char *text_20;
    char *text_21;
    char *text_22;
    char *text_23;
    char *text_24;
    char *text_25;
    char *text_26;
    char *text_27;
    char *text_28;
    char *text_29;
    char *n;
    char *text_30;
    char *text_31;
    char *text_32;
    char *text_33;
    char *j;
    char *text_34;
    char *text_35;
    char *text_36;
    char *k;
    char *text_37;
    char *text_38;
    char *text_39;
    char *m;
    char *text_40;
    char *endptr;
    char *s;
    uint32 buffer_1[2];
    char *text_41;
    char *haystack;
    char *text_42;

    AT(uint128, arg_1, 16) = 0u;
    AT(uint128, arg_1, 32) = 0u;
    *(uint128 *)arg_1 = 0u;
    AT(uint128, arg_1, 16) = 0u;
    AT(uint32, arg_1, 98352) = 0;
    if (*(uint16 *)pointer_1 == 0xBBEF)
        value_1 = 3LL * (pointer_1[2] == 0xBF);
    else
        value_1 = 0;
    text_1 = &pointer_1[value_1 - 1];
    do
        value_2 = *++text_1;
    while ((uint8)(value_2 - 1) < 0x20u);
    value_3 = strncmp(text_1, "#EXTM3U", 7u);
    result = 0xFFFFFFFFLL;
    if (!value_3) {
        value_61 = arg_1;
        memset(buffer_1, 0, 7);
        wide_1 = 0u;
        if (value_2) {
            text_2 = 0;
            text_3 = 0;
            value_55 = 0;
            value_57 = 0;
            value_59 = 0;
            value_62 = 0;
            LOW32(text_41) = 0;
            value_58 = 0;
            value_56 = 0;
            current_hls_attribute_2 = 0;
            value_60 = 0;
            value_54 = value_61 + 99384;
            value_52 = value_61 + 98360;
            value_53 = value_61 + 48;
            while (1) {
                text_4 = text_1;
                text_42 = text_3;
                text_5 = &text_1[strcspn(text_1, "\r\n")];
                text_1 = &text_5[strspn(text_5, "\r\n")];
                do {
                    text_6 = text_5;
                    if (text_5 <= text_4)
                        break;
                    --text_5;
                } while (*(text_6 - 1) < 0x21u);
                *text_6 = 0;
                while (2) {
                    switch (*text_4) {
                    case 0:
                        goto LABEL_10;
                    case 9:
                    case 0x20:
                        ++text_4;
                        continue;
                    case 0x23:
                        if (!strncmp(text_4, "#EXT-X-STREAM-INF:", 0x12u)) {
                            text_8 = text_4 + 18;
                            memset(buffer_1, 0, 7);
                            *(uint32 *)value_61 = 1;
                            text_9 = strstr(text_8, "BANDWIDTH");
                            value_55 = 0;
                            while (text_9) {
                                if (text_8 == text_9 || (value_9 = (uint8) * (text_9 - 1), value_9 <= 0x3A) &&
                                                            (value_10 = 0x400100100000000LL, _bittest64(&value_10, value_9))) {
                                    if (text_9[9] == 61) {
                                        value_55 = strtoul(text_9 + 10, 0, 10);
                                        break;
                                    }
                                }
                                text_9 = strstr(text_9 + 9, "BANDWIDTH");
                            }
                            for (i = text_8;; i = text_12 + 10) {
                                text_12 = strstr(i, "RESOLUTION");
                                if (!text_12) {
                                    value_59 = 0;
                                    value_57 = 0;
                                    goto LABEL_85;
                                }
                                if (text_8 != text_12) {
                                    value_22 = (uint8) * (text_12 - 1);
                                    if (value_22 > 0x3A)
                                        continue;
                                    value_23 = 0x400100100000000LL;
                                    if (!_bittest64(&value_23, value_22))
                                        continue;
                                }
                                if (text_12[10] == 61)
                                    break;
                            }
                            value_57 = strtoul(text_12 + 11, &endptr, 10);
                            if (((uint8)*endptr | 0x20) == 0x78)
                                value_59 = strtoul(endptr + 1, 0, 10);
                            else
                                value_59 = 0;
                        LABEL_85:
                            text_14 = strstr(text_8, "CODECS");
                            if (!text_14)
                                goto LABEL_106;
                            while (1) {
                                if (text_8 == text_14 || (value_27 = (uint8) * (text_14 - 1), value_27 <= 0x3A) &&
                                                             (value_28 = 0x400100100000000LL, _bittest64(&value_28, value_27))) {
                                    if (text_14[6] == 61)
                                        break;
                                }
                                text_14 = strstr(text_14 + 6, "CODECS");
                                if (!text_14)
                                    goto LABEL_106;
                            }
                            if (text_14[7] == 34) {
                                text_15 = text_14 + 8;
                                text_17 = strchr(text_14 + 8, 34);
                                text_16 = text_17;
                                LOW8(text_17) = 1;
                                value_62 = (int)text_17;
                                if (text_15 < text_16) {
                                    text_18 = text_15;
                                    LOW8(text_17) = 1;
                                    haystack = text_16;
                                    value_62 = (int)text_17;
                                    do {
                                        while (*text_18++ == 32)
                                            ;
                                        text_19 = text_18 - 1;
                                        text_41 = text_18;
                                        if (strncasecmp(text_18 - 1, "mp4a", 4u) && strncasecmp(text_19, "ac-3", 4u) &&
                                            strncasecmp(text_19, "ec-3", 4u)) {
                                            value_29 = strncasecmp(text_19, "opus", 4u);
                                            value_30 = (uint8)value_62;
                                            if (value_29)
                                                value_30 = 0;
                                            value_62 = value_30;
                                        }
                                        value_31 = strcspn(text_19, ",\"");
                                        if (!haystack)
                                            break;
                                        text_18 = &text_41[value_31];
                                    } while (&text_41[value_31] < haystack);
                                }
                            } else {
                            LABEL_106:
                                value_62 = 0;
                            }
                            text_20 = strstr(text_8, "AUDIO");
                            if (!text_20)
                                goto LABEL_118;
                            text_21 = text_20;
                            while (1) {
                                if (text_8 == text_21 || (value_32 = (uint8) * (text_21 - 1), value_32 <= 0x3A) &&
                                                             (value_33 = 0x400100100000000LL, _bittest64(&value_33, value_32))) {
                                    if (text_21[5] == 61)
                                        break;
                                }
                                text_21 = strstr(text_21 + 5, "AUDIO");
                                if (!text_21)
                                    goto LABEL_118;
                            }
                            if (text_21[6] == 34 && (text_2 = text_21 + 7, (text_22 = strchr(text_2, 34)) != 0))
                                *text_22 = 0;
                            else
                            LABEL_118:
                                text_2 = 0;
                            text_3 = text_42;
                            LOW32(text_41) = 1;
                            if (!text_2)
                                text_2 = &byte_a816a4;
                        } else {
                            if (strncmp(text_4, "#EXT-X-MEDIA:", 0xDu))
                                goto LABEL_24;
                            haystack = (char *)(text_4 + 13);
                            text_10 = strstr(text_4 + 13, "TYPE");
                            if (!text_10)
                                goto LABEL_24;
                            text_11 = text_10;
                            while (1) {
                                if (text_4 + 13 == text_10 || (value_17 = (uint8) * (text_10 - 1), value_17 <= 0x3A) &&
                                                                  (value_18 = 0x400100100000000LL, _bittest64(&value_18, value_17))) {
                                    if (text_10[4] == 61)
                                        break;
                                }
                                text_10 = strstr(text_10 + 4, "TYPE");
                                if (!text_10)
                                    goto LABEL_24;
                            }
                            while (1) {
                                if (text_4 + 13 == text_11 || (value_19 = (uint8) * (text_11 - 1), value_19 <= 0x3A) &&
                                                                  (value_20 = 0x400100100000000LL, _bittest64(&value_20, value_19))) {
                                    if (text_11[4] == 61)
                                        break;
                                }
                                text_11 = strstr(text_11 + 4, "TYPE");
                            }
                            if (!strncmp(text_11 + 5, "AUDIO", 5u) && AT(uint32, value_61, 98356) <= 0xFu) {
                                text_13 = strstr(haystack, "DEFAULT");
                                if (!text_13)
                                    goto LABEL_165;
                                while (1) {
                                    if (haystack == text_13 || (value_25 = (uint8) * (text_13 - 1), value_25 <= 0x3A) &&
                                                                   (value_26 = 0x400100100000000LL, _bittest64(&value_26, value_25))) {
                                        if (text_13[7] == 61)
                                            break;
                                    }
                                    text_13 = strstr(text_13 + 7, "DEFAULT");
                                    if (!text_13)
                                        goto LABEL_165;
                                }
                                if (text_13[8] == 89 && text_13[9] == 69)
                                    value_40 = text_13[10] == 83;
                                else
                                LABEL_165:
                                    value_40 = 0;
                                for (j = haystack;; j = text_34 + 8) {
                                    text_34 = strstr(j, "GROUP-ID");
                                    if (!text_34)
                                        goto LABEL_10;
                                    if (haystack != text_34) {
                                        value_41 = (uint8) * (text_34 - 1);
                                        if (value_41 > 0x3A)
                                            continue;
                                        value_42 = 0x400100100000000LL;
                                        if (!_bittest64(&value_42, value_41))
                                            continue;
                                    }
                                    if (text_34[8] == 61)
                                        break;
                                }
                                if (text_34[9] == 34) {
                                    s = text_34 + 10;
                                    text_35 = strchr(text_34 + 10, 34);
                                    if (text_35) {
                                        text_36 = s;
                                        *text_35 = 0;
                                        value_43 = (uint64)&text_36[strlen(text_36) + 1];
                                        for (k = (char *)value_43;; k = text_37 + 3) {
                                            text_37 = strstr(k, "URI");
                                            if (!text_37)
                                                goto LABEL_188;
                                            if (text_37 != (char *)value_43) {
                                                value_44 = (uint8) * (text_37 - 1);
                                                if (value_44 > 0x3A)
                                                    continue;
                                                value_45 = 0x400100100000000LL;
                                                if (!_bittest64(&value_45, value_44))
                                                    continue;
                                            }
                                            if (text_37[3] == 61)
                                                break;
                                        }
                                        if (text_37[4] == 34) {
                                            text_38 = text_37 + 5;
                                            text_39 = strchr(text_37 + 5, 34);
                                            if (text_39) {
                                            LABEL_198:
                                                value_48 = value_61;
                                                *text_39 = 0;
                                                value_49 = value_54;
                                                value_50 = AT(uint32, value_48, 98356);
                                                AT(uint32, value_48, 98356) = value_50 + 1;
                                                value_51 = 3 * value_50;
                                                *(uint64 *)(value_49 + 8 * value_51) = s;
                                                *(uint64 *)(value_49 + 8 * value_51 + 8) = text_38;
                                                *(uint8 *)(value_49 + 8 * value_51 + 16) = value_40;
                                                *(uint32 *)(value_49 + 8 * value_51 + 17) = 0;
                                                *(uint32 *)(value_49 + 8 * value_51 + 20) = 0;
                                                goto LABEL_10;
                                            }
                                        }
                                    LABEL_188:
                                        for (m = haystack;; m = text_40 + 3) {
                                            text_40 = strstr(m, "URI");
                                            if (!text_40)
                                                goto LABEL_10;
                                            if (haystack != text_40) {
                                                value_46 = (uint8) * (text_40 - 1);
                                                if (value_46 > 0x3A)
                                                    continue;
                                                value_47 = 0x400100100000000LL;
                                                if (!_bittest64(&value_47, value_46))
                                                    continue;
                                            }
                                            if (text_40[3] == 61)
                                                break;
                                        }
                                        if (text_40[4] == 34) {
                                            text_38 = text_40 + 5;
                                            text_39 = strchr(text_40 + 5, 34);
                                            if (text_39)
                                                goto LABEL_198;
                                        }
                                    }
                                }
                            LABEL_10:
                                text_3 = text_42;
                            } else {
                            LABEL_24:
                                if (!strncmp(text_4, "#EXTINF:", 8u)) {
                                    value_56 = (int64)(strtod(text_4 + 8, 0) * 1000.0 + 0.5);
                                    goto LABEL_10;
                                }
                                if (!strncmp(text_4, "#EXT-X-TARGETDURATION:", 0x16u)) {
                                    value_21 = strtoul(text_4 + 22, 0, 10);
                                    AT(uint32, value_61, 24) = value_21;
                                    goto LABEL_10;
                                }
                                if (!strncmp(text_4, "#EXT-X-MEDIA-SEQUENCE:", 0x16u)) {
                                    value_24 = strtoull(text_4 + 22, 0, 10);
                                    AT(uint64, value_61, 32) = value_24;
                                    goto LABEL_10;
                                }
                                LOW32(value_8) = strncmp(text_4, "#EXT-X-DISCONTINUITY", 0x14u);
                                if (!(uint32)value_8 && text_4[20] != 45) {
                                    LOW8(value_8) = 1;
                                    value_58 = value_8;
                                    goto LABEL_10;
                                }
                                if (!strncmp(text_4, "#EXT-X-ENDLIST", 0xEu)) {
                                    AT(uint32, value_61, 4) = 1;
                                    goto LABEL_10;
                                }
                                if (!strncmp(text_4, "#EXT-X-KEY:", 0xBu)) {
                                    text_23 = (char *)(text_4 + 11);
                                    text_24 = strstr(text_23, "METHOD");
                                    if (text_24) {
                                        text_25 = text_24;
                                        while (1) {
                                            if (text_23 == text_25 ||
                                                (value_34 = (uint8) * (text_25 - 1), value_34 <= 0x3A) &&
                                                    (value_35 = 0x400100100000000LL, _bittest64(&value_35, value_34))) {
                                                if (text_25[6] == 61)
                                                    break;
                                            }
                                            text_25 = strstr(text_25 + 6, "METHOD");
                                            if (!text_25)
                                                goto LABEL_131;
                                        }
                                        text_26 = text_25 + 7;
                                    } else {
                                    LABEL_131:
                                        text_26 = 0;
                                    }
                                    for (n = text_23;; n = text_30 + 2) {
                                        text_30 = strstr(n, "IV");
                                        if (!text_30)
                                            break;
                                        if (text_23 != text_30) {
                                            value_38 = (uint8) * (text_30 - 1);
                                            if (value_38 > 0x3A)
                                                continue;
                                            value_39 = 0x400100100000000LL;
                                            if (!_bittest64(&value_39, value_38))
                                                continue;
                                        }
                                        if (text_30[2] == 61) {
                                            text_31 = text_30 + 3;
                                            if (text_26)
                                                goto LABEL_152;
                                        LABEL_157:
                                            value_60 = 0;
                                            current_hls_attribute_2 = 0;
                                            goto LABEL_10;
                                        }
                                    }
                                    text_31 = 0;
                                    if (!text_26)
                                        goto LABEL_157;
                                LABEL_152:
                                    haystack = text_31;
                                    if (strncmp(text_26, "AES-128", 7u) || text_26[7] == 45) {
                                        if (!strncmp(text_26, "NONE", 4u))
                                            goto LABEL_157;
                                        text_3 = text_42;
                                        value_60 = 0;
                                    LABEL_156:
                                        current_hls_attribute_2 = 0;
                                        AT(uint32, value_61, 8) = 1;
                                        goto LABEL_11;
                                    }
                                    hex_key_value = parse_hex_key_value(haystack, &wide_1);
                                    LOW8(hex_key_value) = (uint32)hex_key_value == 0;
                                    value_60 = hex_key_value;
                                    hls_attribute = find_hls_attribute(text_23, "URI");
                                    text_3 = text_42;
                                    current_hls_attribute_2 = hls_attribute;
                                    if (!hls_attribute)
                                        goto LABEL_156;
                                } else {
                                    if (strncmp(text_4, "#EXT-X-MAP:", 0xBu)) {
                                        if (!strncmp(text_4, "#EXT-X-BYTERANGE:", 0x11u))
                                            AT(uint32, value_61, 16) = 1;
                                        goto LABEL_10;
                                    }
                                    text_27 = text_4 + 11;
                                    AT(uint32, value_61, 12) = 1;
                                    text_28 = strstr(text_27, "URI");
                                    if (!text_28)
                                        goto LABEL_161;
                                    text_29 = text_28;
                                    while (1) {
                                        if (text_27 == text_29 || (value_36 = (uint8) * (text_29 - 1), value_36 <= 0x3A) &&
                                                                      (value_37 = 0x400100100000000LL, _bittest64(&value_37, value_36))) {
                                            if (text_29[3] == 61)
                                                break;
                                        }
                                        text_29 = strstr(text_29 + 3, "URI");
                                        if (!text_29)
                                            goto LABEL_161;
                                    }
                                    if (text_29[4] == 34 && (text_32 = text_29 + 5, (text_33 = strchr(text_32, 34)) != 0)) {
                                        *text_33 = 0;
                                        text_3 = text_32;
                                    } else {
                                    LABEL_161:
                                        text_3 = 0;
                                    }
                                }
                            }
                        }
                    LABEL_11:
                        if (!*text_1)
                            return 0;
                        break;
                    default:
                        if ((uint32)text_41) {
                            LOW32(text_41) = 0;
                            value_11 = AT(uint32, value_61, 98352);
                            if (value_11 <= 0x1F) {
                                value_12 = value_11 + 1;
                                value_13 = value_52;
                                value_14 = 32 * value_11;
                                AT(uint32, value_61, 98352) = value_12;
                                value_15 = value_55;
                                AT(uint64, value_13, value_14) = text_4;
                                *(uint64 *)(value_13 + value_14 + 8) = text_2;
                                *(uint32 *)(value_13 + value_14 + 16) = value_15;
                                *(uint16 *)(value_13 + value_14 + 20) = value_57;
                                *(uint16 *)(value_13 + value_14 + 22) = value_59;
                                *(uint8 *)(value_13 + value_14 + 24) = value_62;
                                value_16 = *(uint32 *)((char *)buffer_1 + 3);
                                *(uint32 *)(value_13 + value_14 + 25) = buffer_1[0];
                                *(uint32 *)(value_13 + value_14 + 28) = value_16;
                            }
                        } else {
                            LOW32(text_41) = 0;
                            if (*(uint32 *)value_61)
                                goto LABEL_10;
                            value_4 = AT(uint32, value_61, 40);
                            if (value_4 <= 0x7FF) {
                                text_7 = text_42;
                                current_hls_attribute = current_hls_attribute_2;
                                LOW32(text_41) = 0;
                                AT(uint32, value_61, 40) = value_4 + 1;
                                value_5 = value_56;
                                value_6 = value_53;
                                value_7 = 48 * value_4;
                                value_56 = 0;
                                AT(uint64, value_53, value_7) = text_4;
                                *(uint64 *)(value_6 + value_7 + 8) = text_7;
                                *(uint64 *)(value_6 + value_7 + 16) = current_hls_attribute;
                                *(uint32 *)(value_6 + value_7 + 24) = value_5;
                                LOW8(value_5) = value_58;
                                value_58 = 0;
                                *(uint8 *)(value_6 + value_7 + 28) = value_5;
                                text_3 = text_7;
                                *(uint8 *)(value_6 + value_7 + 29) = value_60;
                                *(uint16 *)(value_6 + value_7 + 46) = 0;
                                *(uint128 *)(value_6 + value_7 + 30) = wide_1;
                                goto LABEL_11;
                            }
                            AT(uint32, value_61, 20) = 1;
                            value_56 = 0;
                            value_58 = 0;
                            LOW32(text_41) = 0;
                        }
                        goto LABEL_10;
                    }
                    break;
                }
            }
        }
        return 0;
    }
    return result;
}

// Downloads and parses a playlist again with retries.
int64 reload_hls_playlist(int64 arg_1, char *text_1, const char *text_2, int arg_2, uint8 *pointer_1, uint32 *pointer_2) {
    int value_1, value_2, value_4;
    uint32 value_3, download_stream_data_2, i;
    char *text_3;

    value_1 = (int)text_1;
    value_2 = 0;
    value_3 = -100;
    text_3 = text_2;
    while (1) {
        value_4 = arg_2;
        if ((value_2 & 1) == 0)
            value_4 = value_1;
        download_stream_data_2 = download_stream_data(arg_1, value_4, (uint32)text_2, 0, (uint32)pointer_1, 0, 0, 0);
        if (!download_stream_data_2 && !(uint32)parse_hls_playlist(pointer_1, pointer_2) && !*pointer_2)
            break;
        if (AT(uint32, arg_1, 16))
            return value_3;
        if (value_2 == 4) {
            value_3 = 4;
            if (download_stream_data_2)
                return download_stream_data_2;
            return value_3;
        }
        for (i = 1010; i > 0xA; i -= 10) {
            if (AT(uint32, arg_1, 16))
                break;
            usleep(0x2710u);
        }
        ++value_2;
        LOW32(text_2) = (uint32)text_3;
        value_1 = (int)text_1;
        if (AT(uint32, arg_1, 16))
            return value_3;
    }
    value_3 = 0;
    if (text_1 != text_3)
        snprintf(text_1, 0x2000u, "%s", text_3);
    return value_3;
}

// Returns the quoted value of a named playlist attribute.
const char *find_hls_attribute(char *haystack, char *needle) {
    uint64 value_1, value_3;
    int64 value_2;
    char *text_1;
    char *value_4;
    char *text_2;

    value_1 = strlen(needle);
    text_1 = strstr(haystack, needle);
    if (!text_1)
        return 0;
    value_2 = 0x400100100000000LL;
    while (1) {
        if (text_1 == haystack || (value_3 = (uint8) * (text_1 - 1), value_3 <= 0x3A) && _bittest64(&value_2, value_3)) {
            if (text_1[value_1] == 61)
                break;
        }
        text_1 = strstr(&text_1[value_1], needle);
        if (!text_1)
            return 0;
    }
    if (text_1[value_1 + 1] != 34)
        return 0;
    value_4 = &text_1[value_1 + 2];
    text_2 = strchr(value_4, 34);
    if (!text_2)
        return 0;
    *text_2 = 0;
    return value_4;
}

// Converts a 0x hex string into 16 bytes.
int64 parse_hex_key_value(void *pointer_1, int64 arg_1) {
    int64 result;
    uint64 value_1, value_3, value_10;
    char value_2, value_4, value_5, value_7, value_8, value_9;
    bool value_6;
    uint8 *pointer_2;

    result = 0xFFFFFFFFLL;
    if (pointer_1) {
        if (*(uint8 *)pointer_1 == 48 && (*((uint8 *)pointer_1 + 1) & 0xDF) == 0x58) {
            value_1 = strspn((char *)pointer_1 + 2, "0123456789abcdefABCDEF");
            result = 0xFFFFFFFFLL;
            if (value_1 - 33 >= 0xFFFFFFFFFFFFFFE0LL) {
                result = 0;
                value_2 = 0;
                value_3 = 0;
                pointer_2 = pointer_1;
                *(uint128 *)arg_1 = 0u;
                do {
                    value_4 = pointer_2[value_1 + 1];
                    value_5 = (value_4 | 0x20) - 87;
                    value_6 = value_4 < 58;
                    value_7 = value_4 - 48;
                    value_8 = value_5;
                    if (value_6)
                        value_8 = value_7;
                    value_9 = value_2;
                    value_10 = value_3++ >> 1;
                    value_2 += 4;
                    *(uint8 *)(arg_1 - value_10 + 15) |= value_8 << (value_9 & 4);
                    --value_1;
                } while (value_1);
            }
        }
    }
    return result;
}

// ============================================================================
//  Movie Files
// ============================================================================

// Lists video files or subfolders of a folder and sorts them.
int64 list_movie_folder(const char *text, const char *text_1, int arg_1, int64 arg_2, int arg_3, int arg_4) {
    uint64 value_1, value_3, value_7;
    char value_2, value_5, value_6;
    int64 value_4, value_8;
    int value_9, value_11;
    int value_10, value_12;
    void *pointer_1;
    void *pointer_2;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text_8;
    char needle[8];
    void *pointer_3;

    value_8 = arg_2;
    pointer_1 = opendir(text);
    if (pointer_1) {
        pointer_2 = pointer_1;
        value_11 = arg_3;
        if (arg_3 < arg_4) {
            arg_3 = value_11;
            value_10 = arg_4;
            value_12 = arg_1;
            pointer_3 = pointer_1;
            value_7 = ((uint8)(arg_1 == 0) << 6) + 64LL;
            do {
                text_2 = (char *)readdir(pointer_2);
                if (!text_2)
                    break;
                text_3 = text_2;
                if (arg_1 == (text_2[6] == 4)) {
                    value_9 = arg_3;
                    text_4 = text_2 + 8;
                    value_1 = strlen(text_2 + 8);
                    text_5 = strrchr(text_3 + 8, 46);
                    if (value_1) {
                        value_2 = *text_4;
                        if (*text_4 != 46 && value_1 < value_7) {
                            if (value_12)
                                goto LABEL_12;
                            text_8 = text_5;
                            if (text_5) {
                                value_3 = strlen(text_5);
                                if (value_3 - 6 >= 0xFFFFFFFFFFFFFFFDLL) {
                                    value_4 = 0;
                                    do {
                                        value_5 = text_8[value_4];
                                        value_6 = value_5 + 32;
                                        if ((uint8)(value_5 - 65) >= 0x1Au)
                                            value_6 = text_8[value_4];
                                        needle[value_4++] = value_6;
                                    } while (value_3 + 1 != value_4);
                                    *(uint16 *)&needle[value_3] = 46;
                                    if (strstr(".mp4.m4v.mov.mkv.webm.avi.ts.m2ts.mts.", needle)) {
                                    LABEL_12:
                                        if (!value_2) {
                                        LABEL_17:
                                            text_7 = text_4;
                                            arg_3 = value_9 + 1;
                                            snprintf((char *)(value_8 + 200LL * value_9), 0xC8u, "%s%s", text_1, text_7);
                                            arg_4 = value_10;
                                            arg_1 = value_12;
                                            pointer_2 = pointer_3;
                                            continue;
                                        }
                                        text_6 = text_3 + 9;
                                        while ((uint8)value_2 >= 0x20u && !memchr("\"/\\:*?<>|", value_2, 0xAu)) {
                                            value_2 = *text_6++;
                                            if (!value_2)
                                                goto LABEL_17;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    arg_4 = value_10;
                    arg_1 = value_12;
                    pointer_2 = pointer_3;
                    arg_3 = value_9;
                }
            } while (arg_3 < arg_4);
        }
        closedir(pointer_2);
        qsort((void *)(200LL * value_11 + value_8), arg_3 - value_11, 0xC8u, strcmp);
    }
    return (uint32)arg_3;
}

// Writes the resume position of each movie to the .resume file.
int save_movie_resume_positions(void) {
    uint32 current_tv_current_entry_info;
    int64 current_tv_resume_positions, value_1;
    uint64 value_2;
    int value_3;
    void *pointer_1;
    void *pointer_2;
    char filename[528];
    char s[560];

    snprintf(s, 0x200u, "%s/.resume", "/data/leonida/mods/tv/movies");
    snprintf(filename, 0x208u, "%s.tmp", s);
    pointer_1 = fopen(filename, "w");
    if (pointer_1) {
        pointer_2 = pointer_1;
        current_tv_current_entry_info = tv_current_entry_info;
        if ((uint32)tv_current_entry_info) {
            current_tv_resume_positions = tv_resume_positions;
            value_1 = 0;
            value_2 = 0;
            do {
                value_3 = *(uint32 *)(current_tv_resume_positions + 4 * value_2);
                if (value_3 > 0) {
                    fprintf(pointer_2, "%d\t%s\n", value_3, &tv_entry_paths[value_1]);
                    current_tv_resume_positions = tv_resume_positions;
                    current_tv_current_entry_info = tv_current_entry_info;
                }
                ++value_2;
                value_1 += 200;
            } while (value_2 < current_tv_current_entry_info);
        }
        LOW32(pointer_1) = fclose(pointer_2);
        if (!(uint32)pointer_1)
            LOW32(pointer_1) = rename(filename, s);
        is_tv_playback_stopped = 0;
    }
    return (int)pointer_1;
}

extern Vec256 ymmword_401A638;
extern Vec256 ymmword_35E714C;
extern Vec256 ymmword_35E712C;
extern Vec256 ymmword_35E718C;
extern Vec256 ymmword_35E716C;

// Saves the old position and starts playing the chosen movie.
int64 start_movie_entry(int arg_1, int64 arg_2, int arg_3, int64 arg_4) {
    int64 value_1, value_2, value_3, current_tv_video_stream, current_tv_video_decoder, value_4;
    char value_5;

    if ((SDWORD1(tv_current_entry_info) & 0x80000000) == 0) {
        value_1 = tv_position_ms / 1000;
        if (tv_video_stream && AT(uint32, tv_video_stream, 28))
            value_2 = AT(uint64, tv_video_stream, 144) / 1000000LL;
        else
            value_2 = 0;
        value_3 = SDWORD1(tv_current_entry_info) - (int64)tv_first_entry_index;
        if ((int)value_1 < 15 || value_2 && ((tv_position_ms / 1000) & 0x7FFFFFFF) > value_2 - 60)
            LOW32(value_1) = 0;
        if ((uint32)value_1 != *(uint32 *)(tv_resume_positions + 4 * value_3)) {
            *(uint32 *)(tv_resume_positions + 4 * value_3) = value_1;
            is_tv_playback_stopped = 1;
            goto LABEL_14;
        }
    }
    if (is_tv_playback_stopped)
    LABEL_14:
        save_movie_resume_positions();
    current_tv_video_stream = tv_video_stream;
    if (tv_video_stream) {
        value_4 = arg_4;
        AT(uint32, tv_video_stream, 16) = 1;
        if (AT(uint32, current_tv_video_stream, 160) >= 0 && *(uint64 *)&ymmword_401A638.m256_f32[4] != 0)
            (*(void (**)(void))&ymmword_401A638.m256_f32[4])();
        tv_video_stream = 0;
        current_tv_video_decoder = tv_video_decoder;
        if (tv_video_decoder) {
            pthread_join(*(void **)tv_video_decoder, 0);
            pthread_join(*(void **)(current_tv_video_decoder + 8), 0);
            free_stream_player(current_tv_video_decoder);
        }
        arg_4 = value_4;
        tv_video_decoder = current_tv_video_stream;
    }
    LOW32(ymmword_35E714C.m256_f32[2]) = arg_1;
    ++LOW32(ymmword_35E716C.m256_f32[0]);
    LOW32(tv_playback_flags) = 0;
    has_tv_entry_started = 0;
    television_long_35e72f8 = arg_4;
    DWORD1(tv_current_entry_info) = arg_1;
    tv_play_requested_at = arg_4;
    tv_position_ms = arg_2 & ~(arg_2 >> 63);
    tv_requested_start_ms = arg_2 & ~(arg_2 >> 63);
    *(uint64 *)((char *)&tv_current_entry_info + 12) = 1;
    HIGH32(tv_entry_change_state) = 0;
    if (!arg_3) {
        LOW32(ymmword_35E712C.m256_f32[3]) = 3;
        LOW8(ymmword_35E718C.m256_f32[7]) = 0;
        *(uint64 *)&ymmword_35E718C.m256_f32[4] = 0;
        *(uint64 *)&ymmword_35E716C.m256_f32[5] = 0;
        *(uint128 *)&ymmword_35E716C.m256_f32[1] = 0u;
    }
    return log_tv_message("movies: %d \"%s\" from %d s", value_5);
}

// Thread that opens a local movie file and decodes it.
void *run_movie_file_thread(void *pointer_1) {
    int value_1;
    int64 value_2;
    char *text_1;
    char *text;
    char s[512];
    uint64 buffer_1[14];

    text_1 = &((char *)0x1E1C8LL)[(uint64)pointer_1];
    snprintf(s, 0x200u, "%s/%s", "/data/leonida/mods/tv/movies", &((char *)0x1E1C8LL)[(uint64)pointer_1]);
    value_1 = open(s, 0);
    *((uint32 *)pointer_1 + 30830) = value_1;
    if (value_1 < 0) {
        *((uint32 *)pointer_1 + 9) = 4;
        log_tv_message("movies: %s: cannot open", text_1);
    } else {
        buffer_1[0] = pointer_1;
        buffer_1[1] = read_movie_file;
        buffer_1[2] = is_playback_cancelled;
        buffer_1[3] = store_video_format;
        buffer_1[4] = get_free_video_frame;
        buffer_1[5] = submit_video_frame;
        buffer_1[6] = get_audio_queue_space;
        buffer_1[7] = write_audio_queue;
        buffer_1[8] = seek_movie_file;
        buffer_1[9] = *((uint64 *)pointer_1 + 15416);
        buffer_1[10] = 0;
        *((uint32 *)pointer_1 + 9) = run_media_decoder(buffer_1, *((uint32 *)pointer_1 + 12), *((uint32 *)pointer_1 + 13));
        close(*((uint32 *)pointer_1 + 30830));
        value_2 = *((uint32 *)pointer_1 + 9);
        if ((uint32)value_2 && (uint32)value_2 != 6) {
            text = "-";
            if (*((uint32 *)pointer_1 + 7))
                text = (char *)pointer_1 + 76;
            log_tv_message("movies: %s: error %d (%s)", text_1, value_2, text);
        }
    }
    *((uint32 *)pointer_1 + 6) = 1;
    return 0;
}

// Decoder callback that reads from the movie file.
int64 read_movie_file(void *pointer_1, int arg_1, int64 arg_2) {
    int64 result;

    result = read(*((uint32 *)pointer_1 + 30830), *(void **)&arg_1, (int)arg_2);
    if (result < 0)
        return -1;
    return result;
}

// Decoder callback that seeks in the movie file or returns its size.
int64 seek_movie_file(int64 arg_1, int64 arg_2, int arg_3) {
    int value_1, value_2;
    uint64 buffer_1[16];

    value_1 = AT(uint32, arg_1, 123320);
    if (arg_3 != 0x10000)
        return lseek(value_1, arg_2, arg_3);
    value_2 = fstat(value_1, buffer_1);
    return buffer_1[9] | -(int64)(value_2 != 0);
}

// ============================================================================
//  Built Again For Game 1.003.001
// ============================================================================

extern Vec256 ymmword_367A55C;
extern Vec256 ymmword_4DF0B58;
extern Vec256 ymmword_367A53C;
extern Vec256 ymmword_367A5B8;
extern Vec256 ymmword_367A5D8;
extern Vec256 ymmword_367A4FC;
extern Vec256 ymmword_367A51C;
extern Vec256 ymmword_367A4DC;

// Runs the movie player: takes menu commands, starts decoder threads and writes state.
int64 service_movie_playback_8df00(int64 arg_1) {
    uint64 current_tv_next_open_at_v1003;
    int128 wide_1; // rcx OVERLAPPED
    uint32 value_1;
    void **current_tv_video_decoder_v1003;
    void *pointer_1;
    void *current_tv_channel_mark_address_v1003;
    uint32 game_memory_81670;
    int64 current_tv_video_stream_v1003;
    void **current_tv_video_decoder_v1003_2;
    Vec128 vector_1;
    int128 wide_2;
    int64 current_tv_video_stream_v1003_2;
    void **current_tv_video_decoder_v1003_3;
    Vec256 vector_2;
    int64 current_tv_video_stream_v1003_3;
    void **current_tv_video_decoder_v1003_4;
    int value_2;
    bool value_3;
    int64 current_tv_video_stream_v1003_4;
    void **current_tv_video_decoder_v1003_5;
    float amount_1;
    void **current_tv_video_decoder_v1003_6;
    int64 current_tv_video_stream_v1003_5; // r15 OVERLAPPED
    int64 value_4;
    uint64 value_5;
    int64 value_6;
    int64 value_7;
    int64 current_tv_requested_start_ms_v1003;
    int64 current_tv_position_ms_v1003;
    int64 value_8;
    int64 value_9;
    int value_10;
    int64 current_tv_video_stream_v1003_6;
    int value_11;
    int value_12;
    int value_13;
    char *text_1;
    char value_14;
    int value_15;
    char value_16;
    bool value_17;
    int value_18;
    char value_19;
    int value_20;
    int value_21;
    char value_22;
    bool value_23;
    int value_24;
    char *current_tv_channel_table_v1003;
    char *text_2;
    char *text_3;
    char *text_4;
    int value_25;
    int64 value_26;
    uint64 *started;
    int64 current_tv_video_stream_v1003_7;
    int64 value_27;
    int64 value_28; // rdx OVERLAPPED
    uint64 value_29;
    int value_30;
    int value_31;
    uint32 value_32;
    int value_33;
    int value_34;
    uint64 value_35;
    uint64 value_36;
    int value_37;
    uint64 value_38;
    bool value_39;
    int64 value_40;
    uint64 value_41;
    int64 value_42;
    int64 value_43;
    uint64 value_44;
    uint32 value_45;
    int value_46;
    uint64 value_47;
    int64 value_48;
    int64 value_49;
    int64 value_50;
    int64 value_51;
    int64 value_52;
    uint64 value_53;
    int64 value_54;
    uint32 value_55;
    uint64 value_56;
    int64 tv_audio_samples_written_v1003_2;
    int64 current_tv_audio_position_v1003;
    int64 value_57;
    int64 value_58;
    uint32 current_tv_requested_start_ms_v1003_2;
    uint32 current_tv_requested_start_ms_v1003_3;
    int64 value_59;
    int value_60;
    uint32 current_tv_requested_start_ms_v1003_4;
    uint32 current_tv_requested_start_ms_v1003_5;
    int value_61;
    int64 value_62;
    uint32 current_tv_requested_start_ms_v1003_6;
    int64 current_tv_video_stream_v1003_8;
    int value_63;
    uint32 current_tv_requested_start_ms_v1003_7;
    int64 value_64;
    int64 value_65;
    int value_66;
    uint32 value_67;
    int value_68;
    int64 value_69;
    float *pointer_2;
    uint32 value_70;
    int game_memory_direct;
    int64 current_tv_channel_mark_address_v1003_2;
    float amount_2;
    int value_71;
    uint32 value_72;
    int64 value_73;
    int64 value_74;
    uint64 value_75;
    int value_76;
    int value_77;
    int value_78;
    int64 value_79;
    BOOL value_80;
    uint32 value_81;
    int value_82;
    int64 text;
    int64 value_83;
    uint32 value_84;
    int game_memory_direct_2;
    float amount_3;
    int16 value_85;
    char *text_5;
    float *pointer_3;
    uint32 value_86;
    uint32 value_87;
    int game_memory_direct_3;
    float amount_4;
    int64 current_tv_channel_mark_address_v1003_3;
    char *text_6;
    float *pointer_4;
    uint32 value_88;
    uint32 value_89;
    int game_memory_direct_4;
    int current_tv_first_entry_index_v1003;
    float amount_5;
    char *text_7;
    float *pointer_5;
    uint32 value_90;
    uint32 value_91;
    int game_memory_direct_5;
    uint64 value_92;
    int64 value_93;
    int64 current_tv_position_ms_v1003_2;
    int value_94;
    int value_95;
    void **current_tv_video_decoder_v1003_7;
    int64 current_tv_video_stream_v1003_9;
    int64 value_96;
    uint32 value_97;
    void *pointer_6;
    int64 malloc_thunk_2;
    bool value_98;
    uint64 value_99;
    int64 malloc_thunk_3;
    bool value_100;
    int64 malloc_thunk_4;
    int64 malloc_thunk_5;
    char value_101;
    int64 malloc_thunk_6;
    char value_102;
    uint32 value_103;
    int value_104;
    int value_105;
    void *current_tv_channel_table_v1003_2;
    int64 value_106;
    char value_107;
    bool value_108;
    char value_109;
    uint32 value_110;
    int64 text_8;
    void *pointer_7;
    int64 value_111;
    int64 value_112;
    int64 value_113;
    int value_114;
    int64 current_tv_video_stream_v1003_10;
    int64 value_115;
    int64 value_116;
    void **current_tv_video_decoder_v1003_8;
    float amount_6;
    char *text_9;
    int64 value_117;
    int64 value_118;
    uint64 value_119;
    int64 value_120;
    uint64 value_121;
    int128 wide_3;
    int64 value_122; // rcx OVERLAPPED
    int64 value_123;
    int64 value_124;
    uint64 value_125;
    char *text_10;
    int64 value_126;
    int128 wide_4;
    int64 value_127; // rcx OVERLAPPED
    uint64 value_128;
    int64 value_129;
    char *text_11;
    char *text_12;
    char *text_13;
    int64 value_130;
    char s[16];
    uint8 tp[20];
    int value_131;
    float amount_7;
    int value_132;
    int value_133;
    uint16 value_134;
    uint16 value_135;
    int value_136;
    int value_137;
    int value_138;
    int value_139;
    uint32 value_140;
    int value_141;
    int value_142;
    uint32 value_143;
    uint64 value_144;
    uint32 value_145;
    int64 current_tv_requested_start_ms_v1003_8;
    uint64 buffer_1[3];
    int64 value_146;
    int64 value_147;
    int64 value_148;
    uint32 value_149;
    int64 value_150;
    int64 value_151;

    clock_gettime(4, tp);
    current_tv_next_open_at_v1003 = tv_next_open_at_v1003;
    *((uint64 *)&wide_1 + 1) = (1000000LL * *(uint64 *)tp + *(uint64 *)&tp[8] / 0x3E8uLL) / 0x3E8;
    if (!tv_video_stream_v1003 && (uint64)tv_next_open_at_v1003 > *((uint64 *)&wide_1 + 1))
        return (uint32)(tv_next_open_at_v1003 - DWORD2(wide_1));
    if ((uint64)tv_next_open_at_v1003 > *((uint64 *)&wide_1 + 1)) {
        current_tv_channel_mark_address_v1003 = (void *)tv_channel_mark_address_v1003;
        if (tv_channel_mark_address_v1003)
            goto LABEL_20;
        return 250;
    }
    tv_next_open_at_v1003 = *((uint64 *)&wide_1 + 1) + 250LL;
    current_tv_video_decoder_v1003 = (void **)tv_video_decoder_v1003;
    if (tv_video_decoder_v1003 && AT(uint32, tv_video_decoder_v1003, 20) && AT(uint32, tv_video_decoder_v1003, 24)) {
        pthread_join(*(void **)tv_video_decoder_v1003, 0);
        pthread_join(current_tv_video_decoder_v1003[1], 0);
        free_tv_stream(current_tv_video_decoder_v1003);
        tv_video_decoder_v1003 = 0;
    }
    pointer_1 = (void *)(arg_1 + 65408);
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0(pointer_1, (uint32)tp, 16, 0))
            goto LABEL_22;
    } else if ((uint32)read_game_memory_81670((void *)game_process_pid_v1003, (uint32)pointer_1, tp, 16)) {
        goto LABEL_22;
    }
    if (*(uint32 *)tp == 827151956) {
        current_tv_channel_mark_address_v1003 = *(void **)&tp[8];
        if (*(uint64 *)&tp[8] >= 0x10000u && (*(uint16 *)&tp[8] & 0xFFF) == 0) {
            if (*(uint64 *)&tp[8] != tv_channel_mark_address_v1003)
                goto LABEL_23;
            goto LABEL_19;
        }
    }
LABEL_22:
    current_tv_channel_mark_address_v1003 = 0;
    *(uint64 *)&tp[8] = 0;
    if (!tv_channel_mark_address_v1003) {
    LABEL_19:
        if (current_tv_channel_mark_address_v1003)
            goto LABEL_20;
        return 250;
    }
LABEL_23:
    current_tv_video_stream_v1003 = tv_video_stream_v1003;
    if (tv_video_stream_v1003) {
        AT(uint32, tv_video_stream_v1003, 16) = 1;
        if (AT(uint32, current_tv_video_stream_v1003, 160) >= 0 && *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0)
            (*(void (**)(void))&ymmword_4DF0B58.m256_f32[4])();
        tv_video_stream_v1003 = 0;
        current_tv_video_decoder_v1003_2 = (void **)tv_video_decoder_v1003;
        if (tv_video_decoder_v1003) {
            value_151 = *((uint64 *)&wide_1 + 1);
            pthread_join(*(void **)tv_video_decoder_v1003, 0);
            pthread_join(current_tv_video_decoder_v1003_2[1], 0);
            *((uint64 *)&wide_1 + 1) = value_151;
            free_tv_stream(current_tv_video_decoder_v1003_2);
        }
        current_tv_channel_mark_address_v1003 = *(void **)&tp[8];
        tv_video_decoder_v1003 = current_tv_video_stream_v1003;
        LOW32(tv_playback_flags_v1003) = 0;
    }
    tv_channel_mark_address_v1003 = (int64)current_tv_channel_mark_address_v1003;
    tv_publish_state_v1003 = 0;
    if (!current_tv_channel_mark_address_v1003)
        return 250;
LABEL_20:
    if (is_direct_memory_access_enabled_v1003)
        game_memory_81670 = copy_game_memory_direct_944a0(current_tv_channel_mark_address_v1003, (uint32)tp, 124, 0);
    else
        game_memory_81670 = read_game_memory_81670((void *)game_process_pid_v1003, (uint32)current_tv_channel_mark_address_v1003, tp, 124);
    vector_1 = (Vec128)game_memory_81670;
    vector_1.m128i_i32[1] = *(uint32 *)tp;
    wide_2 = *(uint128 *)&PUT_DOWN(v_punpcklqdq(vector_1, *(Vec128 *)&tp[4])) ^ television_block_ab8680;
    if (!v_ptestz((Vec128)wide_2, (Vec128)wide_2) || value_136 != 966656 || value_137 != 0x20000 || value_134 > 0x400u ||
        (uint16)(value_135 - 1025) < 0xFC0Fu || value_134 < 0x10u ||
        value_135 * value_134 + ((value_135 * (uint32)value_134) >> 1) >= 0xEC001) {
        if (tv_publish_state_v1003)
            log_tv_message_947f0("block: control page not ours any more, let go");
        current_tv_video_stream_v1003_2 = tv_video_stream_v1003;
        if (tv_video_stream_v1003) {
            AT(uint32, tv_video_stream_v1003, 16) = 1;
            if (AT(uint32, current_tv_video_stream_v1003_2, 160) >= 0 && *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0)
                (*(void (**)(void))&ymmword_4DF0B58.m256_f32[4])();
            tv_video_stream_v1003 = 0;
            current_tv_video_decoder_v1003_3 = (void **)tv_video_decoder_v1003;
            if (tv_video_decoder_v1003) {
                pthread_join(*(void **)tv_video_decoder_v1003, 0);
                pthread_join(current_tv_video_decoder_v1003_3[1], 0);
                free_tv_stream(current_tv_video_decoder_v1003_3);
            }
            tv_video_decoder_v1003 = current_tv_video_stream_v1003_2;
            LOW32(tv_playback_flags_v1003) = 0;
        }
        tv_publish_state_v1003 = 0;
        DWORD1(tv_queued_entry_v1003) = -2;
        return 250;
    }
    if (!tv_publish_state_v1003) {
        *(uint128 *)vector_2.m256i_i8 = 0u;
        vector_2.m256i_i64[2] = 0;
        vector_2.m256i_i64[3] = 0;
        *(uint128 *)&ymmword_367A55C.m256_f32[7] = 0u;
        data_367a588 = *(uint128 *)&vector_2.m256i_u64[2];
        *(uint128 *)ymmword_367A4FC.m256_f32 = 0u;
        *(uint128 *)&ymmword_367A4FC.m256_f32[4] = *(uint128 *)&vector_2.m256i_u64[2];
        *(uint128 *)ymmword_367A55C.m256_f32 = 0u;
        *(uint128 *)&ymmword_367A55C.m256_f32[4] = *(uint128 *)&vector_2.m256i_u64[2];
        *(uint128 *)ymmword_367A53C.m256_f32 = 0u;
        *(uint128 *)&ymmword_367A53C.m256_f32[4] = *(uint128 *)&vector_2.m256i_u64[2];
        *(uint128 *)ymmword_367A51C.m256_f32 = 0u;
        *(uint128 *)&ymmword_367A51C.m256_f32[4] = *(uint128 *)&vector_2.m256i_u64[2];
        *(uint128 *)ymmword_367A4DC.m256_f32 = 0u;
        *(uint128 *)&ymmword_367A4DC.m256_f32[4] = *(uint128 *)&vector_2.m256i_u64[2];
        tv_published_block_e_v1003 = v256_pcmpeqd(vector_2, vector_2);
        tv_published_block_a_v1003 = (Vec256)tv_published_block_e_v1003;
        tv_published_block_b_v1003 = (Vec256)tv_published_block_e_v1003;
        tv_published_block_c_v1003 = (Vec256)tv_published_block_e_v1003;
        television_block_367a5f8 = (Vec256)tv_published_block_e_v1003;
        television_data_367a634 = (Vec256)tv_published_block_e_v1003;
        ymmword_367A4FC.m256_f32[2] = NAN;
        tv_publish_state_v1003 = 1;
        DWORD1(tv_queued_entry_v1003) = -2;
        tv_last_request_serial_v1003 = value_133;
        tv_playback_thread_value_v1003 = *(uint32 *)&tp[12];
        tv_stream_started_at_v1003 = *((uint64 *)&wide_1 + 1);
        load_tv_channel_list();
        ymmword_367A4DC.m256_f32[3] = 0.0;
        *(uint64 *)ymmword_367A4DC.m256_f32 = 0x2534D5654LL;
        log_tv_message_947f0("block: 0x%lx taken, view %ux%u", tv_channel_mark_address_v1003, value_134, value_135);
    }
    if (*(uint32 *)&tp[12] != tv_playback_thread_value_v1003) {
        tv_playback_thread_value_v1003 = *(uint32 *)&tp[12];
        tv_stream_started_at_v1003 = *((uint64 *)&wide_1 + 1);
    }
    if (current_tv_next_open_at_v1003 <= *((uint64 *)&wide_1 + 1))
        ++LOW32(ymmword_367A4DC.m256_f32[2]);
    if (value_133 != tv_last_request_serial_v1003) {
        tv_last_request_serial_v1003 = value_133;
        current_tv_video_stream_v1003_3 = tv_video_stream_v1003;
        if (tv_video_stream_v1003) {
            AT(uint32, tv_video_stream_v1003, 16) = 1;
            if (AT(uint32, current_tv_video_stream_v1003_3, 160) >= 0 && *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0)
                (*(void (**)(void))&ymmword_4DF0B58.m256_f32[4])();
            tv_video_stream_v1003 = 0;
            current_tv_video_decoder_v1003_4 = (void **)tv_video_decoder_v1003;
            if (tv_video_decoder_v1003) {
                pthread_join(*(void **)tv_video_decoder_v1003, 0);
                pthread_join(current_tv_video_decoder_v1003_4[1], 0);
                free_tv_stream(current_tv_video_decoder_v1003_4);
            }
            tv_video_decoder_v1003 = current_tv_video_stream_v1003_3;
            LOW32(tv_playback_flags_v1003) = 0;
        }
        DWORD1(tv_queued_entry_v1003) = -2;
        load_tv_channel_list();
    }
    value_2 = -1;
    value_3 = *(uint32 *)&tp[16] != 0 && (uint64)(*((uint64 *)&wide_1 + 1) - tv_stream_started_at_v1003) < 0xBB8;
    if (value_3 && LOW32(ymmword_367A4DC.m256_f32[7]) && value_132 == LOW32(ymmword_367A4DC.m256_f32[6]))
        value_2 = value_131 < 0 || (uint32)value_131 >= LOW32(ymmword_367A4DC.m256_f32[7]) ? -1 : value_131;
    current_tv_video_stream_v1003_4 = tv_video_stream_v1003;
    if (tv_video_stream_v1003 && (AT(uint32, tv_video_stream_v1003, 48) != value_134 || AT(uint32, tv_video_stream_v1003, 52) != value_135))
        DWORD1(tv_queued_entry_v1003) = -2;
    if (LOW32(ymmword_367A4DC.m256_f32[7]) != 0 && value_3) {
        if (value_2 != DWORD1(tv_queued_entry_v1003) || value_2 >= 0 && LOW32(amount_7) != HIGH32(tv_queued_entry_v1003)) {
            if (tv_video_stream_v1003) {
                AT(uint32, tv_video_stream_v1003, 16) = 1;
                if (AT(uint32, current_tv_video_stream_v1003_4, 160) >= 0 && *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0)
                    (*(void (**)(void))&ymmword_4DF0B58.m256_f32[4])();
                tv_video_stream_v1003 = 0;
                current_tv_video_decoder_v1003_5 = (void **)tv_video_decoder_v1003;
                if (tv_video_decoder_v1003) {
                    value_151 = *((uint64 *)&wide_1 + 1);
                    pthread_join(*(void **)tv_video_decoder_v1003, 0);
                    pthread_join(current_tv_video_decoder_v1003_5[1], 0);
                    *((uint64 *)&wide_1 + 1) = value_151;
                    free_tv_stream(current_tv_video_decoder_v1003_5);
                }
                tv_video_decoder_v1003 = current_tv_video_stream_v1003_4;
                LOW32(tv_playback_flags_v1003) = 0;
            }
            tv_retry_at_v1003 = 0;
            tv_queued_entry_v1003 = (int128)AS(long, v_shufps((Vec128)(uint32)value_2, (Vec128)LOW32(amount_7), 17));
            LOW32(ymmword_367A4FC.m256_f32[2]) = value_2;
            ymmword_367A4FC.m256_f32[3] = amount_7;
            *(uint64 *)&ymmword_367A4DC.m256_f32[4] = 0;
            if (value_2 < 0) {
                LOW32(ymmword_367A4DC.m256_f32[3]) = 2;
            } else {
                LOW32(ymmword_367A4DC.m256_f32[3]) = 3;
                ++LOW32(ymmword_367A51C.m256_f32[0]);
                LOW8(ymmword_367A53C.m256_f32[7]) = 0;
                *(uint64 *)&ymmword_367A51C.m256_f32[5] = 0;
                *(uint128 *)&ymmword_367A51C.m256_f32[1] = 0u;
            }
        }
    } else {
        LOW32(amount_1) = value_3;
        if (DWORD1(tv_queued_entry_v1003) != -2 || LOW32(ymmword_367A4DC.m256_f32[3]) != value_3) {
            if (tv_video_stream_v1003) {
                AT(uint32, tv_video_stream_v1003, 16) = 1;
                if (AT(uint32, current_tv_video_stream_v1003_4, 160) >= 0 && *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0)
                    (*(void (**)(void))&ymmword_4DF0B58.m256_f32[4])();
                tv_video_stream_v1003 = 0;
                current_tv_video_decoder_v1003_6 = (void **)tv_video_decoder_v1003;
                if (tv_video_decoder_v1003) {
                    value_151 = *((uint64 *)&wide_1 + 1);
                    pthread_join(*(void **)tv_video_decoder_v1003, 0);
                    pthread_join(current_tv_video_decoder_v1003_6[1], 0);
                    *((uint64 *)&wide_1 + 1) = value_151;
                    free_tv_stream(current_tv_video_decoder_v1003_6);
                }
                tv_video_decoder_v1003 = current_tv_video_stream_v1003_4;
                LOW32(tv_playback_flags_v1003) = 0;
            }
            DWORD1(tv_queued_entry_v1003) = -2;
            ymmword_367A4DC.m256_f32[3] = amount_1;
            ymmword_367A4FC.m256_f32[2] = NAN;
        }
    }
    current_tv_video_stream_v1003_5 = tv_video_stream_v1003;
    if (tv_video_stream_v1003) {
        if (AT(uint32, tv_video_stream_v1003, 24)) {
            if (!AT(uint32, tv_video_stream_v1003, 20) && !AT(uint32, tv_video_stream_v1003, 16)) {
                AT(uint32, tv_video_stream_v1003, 16) = 1;
                if (AT(uint32, current_tv_video_stream_v1003_5, 160) >= 0 && *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0) {
                    (*(void (**)(void))&ymmword_4DF0B58.m256_f32[4])();
                    current_tv_video_stream_v1003_5 = tv_video_stream_v1003;
                }
            }
        }
    } else {
        current_tv_video_stream_v1003_5 = 0;
    }
    clock_gettime(4, buffer_1);
    value_4 = buffer_1[1] >> 3;
    value_5 = ((buffer_1[1] >> 3) * (uint128)0x20C49BA5E353F7CFuLL) >> 64;
    if (tv_channel_table_v1003) {
        LOW32(value_4) = tv_first_entry_index_v1003;
        if (SDWORD1(tv_queued_entry_v1003) >= tv_first_entry_index_v1003) {
            LOW32(value_4) = tv_current_entry_info_v1003 + tv_first_entry_index_v1003;
            if (DWORD1(tv_queued_entry_v1003) < (uint32)(tv_current_entry_info_v1003 + tv_first_entry_index_v1003) &&
                DWORD1(tv_queued_entry_v1003) < *((uint32 *)tv_channel_table_v1003 + 37376)) {
                value_4 = (int64)SDWORD1(tv_queued_entry_v1003) << 6;
                if (*((uint8 *)tv_channel_table_v1003 + value_4 + 2102) == 5) {
                    value_6 = 1000000LL * buffer_1[0];
                    if (DWORD1(tv_queued_entry_v1003) != DWORD2(tv_current_entry_info_v1003) ||
                        (LOW32(value_4) = HIGH32(tv_queued_entry_v1003), HIGH32(tv_queued_entry_v1003) != television_int_367a754)) {
                        if (DWORD2(tv_current_entry_info_v1003) == -2)
                            tv_last_time_step_v1003 = value_140 >> 8;
                        DWORD2(tv_current_entry_info_v1003) = DWORD1(tv_queued_entry_v1003);
                        television_int_367a754 = HIGH32(tv_queued_entry_v1003);
                        play_movie(SDWORD1(tv_queued_entry_v1003),
                                   1000LL * *(int *)(tv_resume_positions_v1003 +
                                                     4LL * (DWORD1(tv_queued_entry_v1003) - tv_first_entry_index_v1003)),
                                   0, *((int64 *)&wide_1 + 1));
                    }
                    if ((uint32)tv_playback_flags_v1003 != 0 && current_tv_video_stream_v1003_5 != 0) {
                        value_7 = -14400;
                        current_tv_requested_start_ms_v1003 = tv_requested_start_ms_v1003;
                        if (!value_139)
                            value_7 = 0;
                        value_4 = (uint128)(0x2AAAAAAAAAAAAAABLL * (int128)(tv_audio_samples_written_v1003 + value_7)) >> 64;
                        current_tv_position_ms_v1003 = tv_requested_start_ms_v1003 + (tv_audio_samples_written_v1003 + value_7) / 48;
                        tv_position_ms_v1003 = current_tv_position_ms_v1003;
                    } else {
                        current_tv_position_ms_v1003 = tv_position_ms_v1003;
                        current_tv_requested_start_ms_v1003 = tv_requested_start_ms_v1003;
                    }
                    if (current_tv_position_ms_v1003 < current_tv_requested_start_ms_v1003) {
                        current_tv_position_ms_v1003 = current_tv_requested_start_ms_v1003;
                        tv_position_ms_v1003 = current_tv_requested_start_ms_v1003;
                    }
                    value_41 = value_5 >> 4;
                    if (current_tv_video_stream_v1003_5) {
                        if (AT(uint32, current_tv_video_stream_v1003_5, 28)) {
                            value_4 = AT(uint64, current_tv_video_stream_v1003_5, 144) / 1000LL;
                            value_148 = value_4;
                        } else {
                            value_148 = 0;
                        }
                        if ((uint32)tv_playback_flags_v1003 == 0 && AT(uint32, current_tv_video_stream_v1003_5, 28) != 0) {
                            value_4 = AT(uint64, current_tv_video_stream_v1003_5, 152) / 1000LL;
                            if (value_4 != current_tv_requested_start_ms_v1003) {
                                current_tv_position_ms_v1003 = AT(uint64, current_tv_video_stream_v1003_5, 152) / 1000LL;
                                tv_position_ms_v1003 = current_tv_position_ms_v1003;
                                tv_requested_start_ms_v1003 = value_4;
                            }
                        }
                    } else {
                        value_148 = 0;
                    }
                    value_150 = value_6 + value_41;
                    value_76 = (value_140 >> 8) - tv_last_time_step_v1003;
                    if (value_140 >> 8 != tv_last_time_step_v1003) {
                        value_77 = (uint8)value_140;
                        tv_last_time_step_v1003 = value_140 >> 8;
                        log_tv_message_947f0("movies: command %d at %d s", (uint8)value_140, (int)current_tv_position_ms_v1003 / 1000);
                        value_78 = DWORD1(tv_current_entry_info_v1003);
                        if (SDWORD1(tv_current_entry_info_v1003) < 0)
                            value_77 = 0;
                        if (value_77 == 3) {
                            if (HIGH32(tv_entry_change_state_v1003)) {
                            LABEL_331:
                                value_79 = 0;
                                value_80 = 0;
                            LABEL_332:
                                play_movie(value_78, value_79, value_80, *((int64 *)&wide_1 + 1));
                                goto LABEL_411;
                            }
                            LOW8(tv_entry_change_state_v1003) = tv_entry_change_state_v1003 ^ 1;
                            tv_duration_value_v1003 = value_150;
                            tv_progress_saved_at_v1003 = *((uint64 *)&wide_1 + 1);
                        } else if ((uint32)(value_77 - 11) >= 2 && (value_77 & 0xFFFFFFFC) != 4) {
                            switch (value_77) {
                            case 10:
                                value_95 = tv_entry_number_base_v1003 + 4;
                                if (tv_entry_number_base_v1003 + 1 >= 0)
                                    value_95 = tv_entry_number_base_v1003 + 1;
                                LOW32(value_4) = -(value_95 & 0xFFFFFFFC);
                                tv_entry_number_base_v1003 += value_4 + 1;
                                break;
                            case 9:
                                if (tv_position_ms_v1003 <= 10000) {
                                    value_94 = tv_first_entry_index_v1003 + tv_current_entry_info_v1003;
                                    if (SDWORD1(tv_current_entry_info_v1003) <
                                        tv_first_entry_index_v1003 + (int)tv_current_entry_info_v1003)
                                        value_94 = DWORD1(tv_current_entry_info_v1003);
                                    if (SDWORD1(tv_current_entry_info_v1003) <= tv_first_entry_index_v1003)
                                        value_94 = tv_first_entry_index_v1003 + tv_current_entry_info_v1003;
                                    value_78 = value_94 - 1;
                                }
                                goto LABEL_331;
                            case 8:
                                current_tv_first_entry_index_v1003 = tv_first_entry_index_v1003;
                                if (DWORD1(tv_current_entry_info_v1003) + 1 < tv_first_entry_index_v1003 + (int)tv_current_entry_info_v1003)
                                    current_tv_first_entry_index_v1003 = DWORD1(tv_current_entry_info_v1003) + 1;
                                if (DWORD1(tv_current_entry_info_v1003) + 1 < tv_first_entry_index_v1003)
                                    current_tv_first_entry_index_v1003 = tv_first_entry_index_v1003;
                                if (current_tv_first_entry_index_v1003 >= 0) {
                                    value_78 = current_tv_first_entry_index_v1003;
                                    goto LABEL_331;
                                }
                                break;
                            }
                        } else {
                            value_81 = value_76 & 0xFFFFFF;
                            if ((uint32)(value_77 - 4) >= 4) {
                                value_82 = -1000;
                                if (value_77 == 11)
                                    value_82 = 1000;
                            } else {
                                value_82 = television_data_ab78f0[value_77 - 4];
                            }
                            value_93 = 60;
                            if (value_81 < 0x3C)
                                value_93 = value_81;
                            value_79 = current_tv_position_ms_v1003 + value_82 * value_93;
                            if (value_82 > 0) {
                                if (value_148) {
                                    current_tv_position_ms_v1003_2 = value_148 - 3000;
                                    if (value_79 > value_148 - 3000) {
                                        if (tv_position_ms_v1003 > current_tv_position_ms_v1003_2)
                                            current_tv_position_ms_v1003_2 = tv_position_ms_v1003;
                                        value_79 = current_tv_position_ms_v1003_2;
                                    }
                                }
                            }
                            if (!HIGH32(tv_entry_change_state_v1003)) {
                                value_80 = LOW32(ymmword_367A4DC.m256_f32[3]) == 4;
                                goto LABEL_332;
                            }
                        }
                    }
                LABEL_411:
                    if (HIGH32(tv_current_entry_info_v1003)) {
                        current_tv_video_decoder_v1003_7 = (void **)tv_video_decoder_v1003;
                        if (tv_video_decoder_v1003) {
                            if (!AT(uint32, tv_video_decoder_v1003, 20) || !AT(uint32, tv_video_decoder_v1003, 24)) {
                                value_96 = value_150;
                                goto LABEL_426;
                            }
                            pthread_join(*(void **)tv_video_decoder_v1003, 0);
                            pthread_join(current_tv_video_decoder_v1003_7[1], 0);
                            free_tv_stream(current_tv_video_decoder_v1003_7);
                            tv_video_decoder_v1003 = 0;
                        }
                        current_tv_video_stream_v1003_9 = tv_video_stream_v1003;
                        value_96 = value_150;
                        if (tv_video_stream_v1003) {
                        LABEL_427:
                            value_104 = DWORD1(tv_current_entry_info_v1003);
                            if (!current_tv_video_stream_v1003_9 && !HIGH32(tv_current_entry_info_v1003) &&
                                (SDWORD1(tv_current_entry_info_v1003) & 0x80000000) == 0 && !HIGH32(tv_entry_change_state_v1003))
                                HIGH32(tv_entry_change_state_v1003) = 1;
                            LOW8(value_4) = 1;
                            if (!current_tv_video_stream_v1003_5)
                                goto LABEL_486;
                            if (AT(uint32, current_tv_video_stream_v1003_5, 24)) {
                                if ((value_105 = AT(uint32, current_tv_video_stream_v1003_5, 36), value_105 != 6) ||
                                    AT(uint32, current_tv_video_stream_v1003_5, 74092) ==
                                            AT(uint32, current_tv_video_stream_v1003_5, 74088) &&
                                        AT(uint32, current_tv_video_stream_v1003_5, 74108) ==
                                            AT(uint32, current_tv_video_stream_v1003_5, 74104) ||
                                    (uint64)(*((uint64 *)&wide_1 + 1) - tv_play_requested_at_v1003) >= 0xBB9) {
                                    current_tv_channel_table_v1003_2 = tv_channel_table_v1003;
                                    value_106 = (int64)SDWORD1(tv_current_entry_info_v1003) << 6;
                                    value_107 = *((uint8 *)tv_channel_table_v1003 + value_106 + 2103);
                                    value_108 = (uint32)tv_playback_flags_v1003 == 0 || value_105 != 6;
                                    value_109 = value_107 & 0xFD | (2 * ((uint32)tv_playback_flags_v1003 == 0));
                                    *((uint8 *)tv_channel_table_v1003 + value_106 + 2103) = value_109;
                                    if (value_109 != value_107) {
                                        value_110 = (value_104 << 6) + 10295;
                                        if (tv_channel_mark_address_v1003 != 0 && value_110 >= 0x1000 &&
                                            (uint32)((value_104 << 6) + 10296) < 0x130001 && (value_104 << 6) + 10296 >= value_110) {
                                            text_8 = (int64)current_tv_channel_table_v1003_2 + value_106 + 2103;
                                            pointer_7 = (void *)(value_110 + tv_channel_mark_address_v1003);
                                            if (is_direct_memory_access_enabled_v1003)
                                                copy_game_memory_direct_944a0(pointer_7, text_8, 1, 1);
                                            else
                                                write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)pointer_7, text_8, 1);
                                        }
                                    }
                                    if (value_108 || (tv_position_ms_v1003 = 0, value_114 = value_104, tv_entry_number_base_v1003 != 1) &&
                                                         (tv_entry_number_base_v1003 == 3 ||
                                                          ((value_114 = value_104 + 1, value_104 + 1 < tv_first_entry_index_v1003) ||
                                                           value_114 >= tv_first_entry_index_v1003 + (int)tv_current_entry_info_v1003) &&
                                                              (value_114 = tv_first_entry_index_v1003, tv_entry_number_base_v1003 != 2))) {
                                        log_tv_message_947f0("movies: %d ended (error %d), next %d", value_104,
                                                             AT(uint32, current_tv_video_stream_v1003_5, 36), -1);
                                    } else {
                                        log_tv_message_947f0("movies: %d ended (error %d), next %d", value_104,
                                                             AT(uint32, current_tv_video_stream_v1003_5, 36), value_114);
                                        if (value_114 >= 0) {
                                            play_movie(value_114, 0, 1, *((int64 *)&wide_1 + 1));
                                        LABEL_485:
                                            LOW8(value_4) = 1;
                                            tv_video_stream_v1003 = 0;
                                        LABEL_486:
                                            current_tv_video_stream_v1003_5 = 0;
                                        LABEL_487:
                                            if ((SDWORD1(tv_current_entry_info_v1003) & 0x80000000) == 0 &&
                                                !HIGH32(tv_entry_change_state_v1003)) {
                                                LOW32(value_151) = value_4;
                                                text_9 = "%d:%02d";
                                                value_117 = tv_position_ms_v1003 / 1000;
                                                current_tv_requested_start_ms_v1003_8 = tv_position_ms_v1003 / 1000;
                                                value_118 = (uint128)(0x20C49BA5E353F7CFLL * (int128)value_148) >> 64;
                                                value_119 = (uint64)value_118 >> 63;
                                                value_120 = value_118 >> 7;
                                                if (tv_position_ms_v1003 < 3600000) {
                                                    value_122 = tv_position_ms_v1003 / 60000 % 60;
                                                    value_123 = value_117 % 60;
                                                    value_124 = value_123;
                                                } else {
                                                    text_9 = "%d:%02d:%02d";
                                                    value_121 = (uint64)(((uint64)value_117 * (uint128)0LL) >> 64) >> 5;
                                                    *(uint128 *)(&value_122 - 1) = value_121;
                                                    wide_3 = 0x888888888888889uLL;
                                                    value_123 = -60LL * value_121;
                                                    value_124 =
                                                        value_121 -
                                                        60 * ((uint64)(*(uint128 *)(&value_122 - 1) * 0x888888888888889LL) >> 64 >> 1);
                                                }
                                                value_125 = value_119 + value_120;
                                                snprintf((char *)buffer_1, 0x10u, text_9, value_122, value_124, value_123);
                                                text_10 = "%d:%02d";
                                                if (value_148 < 3600000) {
                                                    value_126 = value_148;
                                                    value_127 = value_148 / 60000 % 60;
                                                    value_128 = (int64)value_125 % 60;
                                                    value_129 = (int64)value_125 % 60;
                                                } else {
                                                    text_10 = "%d:%02d:%02d";
                                                    value_126 = value_148;
                                                    *(uint128 *)(&current_tv_video_stream_v1003_5 - 1) = 0x8888888888888889LL;
                                                    *(uint128 *)(&value_127 - 1) = value_125 / 0x3C;
                                                    wide_4 = 0x888888888888889uLL;
                                                    value_128 = value_125 % 0x3C;
                                                    value_129 =
                                                        value_125 / 0x3C -
                                                        60 * ((uint64)(*(uint128 *)(&value_127 - 1) * 0x888888888888889LL) >> 64 >> 1);
                                                }
                                                snprintf(s, 0x10u, text_10, value_127, value_129, value_128);
                                                text_11 = "?";
                                                text_12 = ", paused";
                                                if ((uint64)(value_126 + 999) >= 0x7CF)
                                                    text_11 = s;
                                                if (!(uint32)tv_entry_change_state_v1003)
                                                    text_12 = &byte_a816a4;
                                                if ((uint8)value_151) {
                                                    text_13 = "...";
                                                } else {
                                                    text_13 = "...";
                                                    if (AT(uint32, current_tv_video_stream_v1003_5, 28))
                                                        text_13 = (char *)(current_tv_video_stream_v1003_5 + 76);
                                                }
                                                value_96 = value_150;
                                                snprintf((char *)&ymmword_367A53C.m256_f32[7], 0x40u, "%s / %s%s%s | %s", (char *)buffer_1,
                                                         text_11, text_12,
                                                         (char *)&television_data_b4bea8 +
                                                             *((int *)&television_data_b4bea8 + tv_entry_number_base_v1003),
                                                         text_13);
                                                LOW32(value_4) = value_151;
                                                LOW32(ymmword_367A53C.m256_f32[4]) = current_tv_requested_start_ms_v1003_8;
                                                LOW32(ymmword_367A53C.m256_f32[5]) = value_125;
                                            }
                                            LOW8(value_4) = ((uint32)tv_entry_change_state_v1003 == 0) | value_4;
                                            LOW32(ymmword_367A53C.m256_f32[6]) =
                                                tv_entry_number_base_v1003 | (16 * ((uint32)tv_entry_change_state_v1003 != 0));
                                            if (!(uint8)value_4) {
                                                value_130 = value_96 - tv_duration_value_v1003;
                                                tv_duration_value_v1003 = value_96;
                                                tv_elapsed_total_v1003 += value_130;
                                                tv_play_requested_at_v1003 = *((uint64 *)&wide_1 + 1);
                                                if (LOW32(ymmword_367A4FC.m256_f32[4])) {
                                                    if ((uint64)(*((uint64 *)&wide_1 + 1) - tv_progress_saved_at_v1003) >= 0x3E8) {
                                                        tv_progress_saved_at_v1003 = *((uint64 *)&wide_1 + 1);
                                                        LOW32(ymmword_367A4FC.m256_f32[4]) += 2;
                                                    }
                                                }
                                            }
                                            value_10 = DWORD1(tv_queued_entry_v1003);
                                            value_22 = 1;
                                            goto LABEL_154;
                                        }
                                    }
                                    LOW8(value_151) = value_108;
                                    current_tv_video_stream_v1003_10 = tv_video_stream_v1003;
                                    if ((SDWORD1(tv_current_entry_info_v1003) & 0x80000000) == 0) {
                                        value_115 = tv_position_ms_v1003 / 1000;
                                        if (tv_video_stream_v1003 && AT(uint32, tv_video_stream_v1003, 28))
                                            value_4 = AT(uint64, tv_video_stream_v1003, 144) / 1000000LL;
                                        else
                                            value_4 = 0;
                                        value_116 = SDWORD1(tv_current_entry_info_v1003) - (int64)tv_first_entry_index_v1003;
                                        if ((int)value_115 < 15 ||
                                            value_4 && (value_4 -= 60, ((tv_position_ms_v1003 / 1000) & 0x7FFFFFFF) > value_4))
                                            LOW32(value_115) = 0;
                                        if ((uint32)value_115 != *(uint32 *)(tv_resume_positions_v1003 + 4 * value_116)) {
                                            *(uint32 *)(tv_resume_positions_v1003 + 4 * value_116) = value_115;
                                            is_tv_playback_stopped_v1003 = 1;
                                        }
                                    }
                                    if (current_tv_video_stream_v1003_10) {
                                        AT(uint32, current_tv_video_stream_v1003_10, 16) = 1;
                                        if (AT(uint32, current_tv_video_stream_v1003_10, 160) >= 0 &&
                                            *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0)
                                            (*(void (**)(void))&ymmword_4DF0B58.m256_f32[4])();
                                        tv_video_stream_v1003 = 0;
                                        current_tv_video_decoder_v1003_8 = (void **)tv_video_decoder_v1003;
                                        if (tv_video_decoder_v1003) {
                                            pthread_join(*(void **)tv_video_decoder_v1003, 0);
                                            pthread_join(current_tv_video_decoder_v1003_8[1], 0);
                                            value_96 = value_150;
                                            free_tv_stream(current_tv_video_decoder_v1003_8);
                                        }
                                        tv_video_decoder_v1003 = current_tv_video_stream_v1003_10;
                                        LOW32(tv_playback_flags_v1003) = 0;
                                    }
                                    ymmword_367A4FC.m256_f32[2] = NAN;
                                    HIGH32(tv_entry_change_state_v1003) = 1;
                                    LOW32(ymmword_367A4DC.m256_f32[3]) = 3 * (uint8)value_151 + 2;
                                    amount_6 = 0.0;
                                    if ((uint8)value_151) {
                                        LOW32(amount_6) = 4;
                                        if (AT(int, current_tv_video_stream_v1003_5, 36) > 0)
                                            amount_6 = AT(float, current_tv_video_stream_v1003_5, 36);
                                    }
                                    ymmword_367A4DC.m256_f32[4] = amount_6;
                                    goto LABEL_485;
                                }
                            }
                            if ((uint64)(*((uint64 *)&wide_1 + 1) - television_long_367a780) >= 0x7531) {
                                television_long_367a780 = *((uint64 *)&wide_1 + 1);
                                if (SDWORD1(tv_current_entry_info_v1003) < 0)
                                    goto LABEL_454;
                                value_111 = tv_position_ms_v1003 / 1000;
                                if (current_tv_video_stream_v1003_9 && AT(uint32, current_tv_video_stream_v1003_9, 28))
                                    value_112 = AT(uint64, current_tv_video_stream_v1003_9, 144) / 1000000LL;
                                else
                                    value_112 = 0;
                                value_113 = SDWORD1(tv_current_entry_info_v1003) - (int64)tv_first_entry_index_v1003;
                                if ((int)value_111 < 15 || value_112 && ((tv_position_ms_v1003 / 1000) & 0x7FFFFFFF) > value_112 - 60)
                                    LOW32(value_111) = 0;
                                if ((uint32)value_111 == *(uint32 *)(tv_resume_positions_v1003 + 4 * value_113)) {
                                LABEL_454:
                                    if (!is_tv_playback_stopped_v1003)
                                        goto LABEL_458;
                                } else {
                                    *(uint32 *)(tv_resume_positions_v1003 + 4 * value_113) = value_111;
                                    is_tv_playback_stopped_v1003 = 1;
                                }
                                save_movie_resume_positions_db220();
                            }
                        LABEL_458:
                            LOW32(value_4) = 0;
                            goto LABEL_487;
                        }
                        HIGH32(tv_current_entry_info_v1003) = 0;
                        value_97 = value_134;
                        LOW32(value_151) = value_135;
                        value_146 = SDWORD1(tv_current_entry_info_v1003);
                        current_tv_requested_start_ms_v1003_8 = tv_requested_start_ms_v1003;
                        pointer_6 = calloc(1u, 0x1E290u);
                        if (pointer_6) {
                            current_tv_video_stream_v1003_9 = (int64)pointer_6;
                            malloc_thunk_2 = malloc_thunk(0x40000);
                            AT(uint64, current_tv_video_stream_v1003_9, 74096) = malloc_thunk_2;
                            value_98 = malloc_thunk_2 == 0;
                            value_99 = value_97 * (uint32)value_151 + (uint64)((value_97 * (uint32)value_151) >> 1);
                            malloc_thunk_3 = malloc_thunk(value_99);
                            value_149 = value_97;
                            AT(uint64, current_tv_video_stream_v1003_9, 73992) = malloc_thunk_3;
                            value_100 = value_98 || malloc_thunk_3 == 0;
                            malloc_thunk_4 = malloc_thunk(value_99);
                            *(uint64 *)((char *)0x12120LL + current_tv_video_stream_v1003_9) = malloc_thunk_4;
                            LOW8(value_147) = malloc_thunk_4 == 0;
                            malloc_thunk_5 = malloc_thunk(value_99);
                            AT(uint64, current_tv_video_stream_v1003_9, 74040) = malloc_thunk_5;
                            value_101 = value_100 | value_147 | (malloc_thunk_5 == 0);
                            malloc_thunk_6 = malloc_thunk(value_99);
                            AT(uint64, current_tv_video_stream_v1003_9, 74064) = malloc_thunk_6;
                            value_102 = value_101 | (malloc_thunk_6 == 0);
                            snprintf(&((char *)0x1E1C8LL)[current_tv_video_stream_v1003_9], 0xC8u, "%s",
                                     &tv_entry_paths_v1003[200 * (value_146 - tv_first_entry_index_v1003)]);
                            AT(uint64, current_tv_video_stream_v1003_9, 123328) = 1000 * current_tv_requested_start_ms_v1003_8;
                            value_103 = value_149;
                            AT(uint32, current_tv_video_stream_v1003_9, 123320) = -1;
                            AT(uint32, current_tv_video_stream_v1003_9, 48) = value_103;
                            AT(uint32, current_tv_video_stream_v1003_9, 52) = value_151;
                            AT(uint32, current_tv_video_stream_v1003_9, 160) = -1;
                            pthread_attr_init(buffer_1);
                            pthread_attr_setstacksize(buffer_1, 0x100000u);
                            if (!value_102 &&
                                !pthread_create((void *)current_tv_video_stream_v1003_9, buffer_1,
                                                (void *(*)(void *))request_stream_stop_db590, (void *)current_tv_video_stream_v1003_9)) {
                                if (!pthread_create((void *)(current_tv_video_stream_v1003_9 + 8), buffer_1, play_movie_file_thread,
                                                    (void *)current_tv_video_stream_v1003_9)) {
                                    pthread_attr_destroy(buffer_1);
                                    value_96 = value_150;
                                    tv_video_stream_v1003 = current_tv_video_stream_v1003_9;
                                    current_tv_video_stream_v1003_5 = current_tv_video_stream_v1003_9;
                                    goto LABEL_427;
                                }
                                AT(uint32, current_tv_video_stream_v1003_9, 16) = 1;
                                pthread_join(*(void **)current_tv_video_stream_v1003_9, 0);
                            }
                            pthread_attr_destroy(buffer_1);
                            free_tv_stream((void **)current_tv_video_stream_v1003_9);
                            value_96 = value_150;
                        }
                        tv_video_stream_v1003 = 0;
                        HIGH32(tv_entry_change_state_v1003) = 1;
                        current_tv_video_stream_v1003_5 = 0;
                        *(uint64 *)&ymmword_367A4DC.m256_f32[3] = 0x100000005LL;
                        log_tv_message_947f0("movies: no memory / thread");
                    } else {
                        value_96 = value_150;
                    }
                LABEL_426:
                    current_tv_video_stream_v1003_9 = tv_video_stream_v1003;
                    goto LABEL_427;
                }
            }
        }
    }
    if ((SDWORD1(tv_current_entry_info_v1003) & 0x80000000) == 0 || DWORD2(tv_current_entry_info_v1003) != -2) {
        if (SDWORD1(tv_current_entry_info_v1003) < 0)
            goto LABEL_125;
        value_8 = tv_position_ms_v1003 / 1000;
        if (tv_video_stream_v1003 && AT(uint32, tv_video_stream_v1003, 28))
            value_4 = AT(uint64, tv_video_stream_v1003, 144) / 1000000LL;
        else
            value_4 = 0;
        value_9 = SDWORD1(tv_current_entry_info_v1003) - (int64)tv_first_entry_index_v1003;
        if ((int)value_8 < 15 || value_4 && (value_4 -= 60, ((tv_position_ms_v1003 / 1000) & 0x7FFFFFFF) > value_4))
            LOW32(value_8) = 0;
        if ((uint32)value_8 == *(uint32 *)(tv_resume_positions_v1003 + 4 * value_9)) {
        LABEL_125:
            if (!is_tv_playback_stopped_v1003)
                goto LABEL_129;
        } else {
            *(uint32 *)(tv_resume_positions_v1003 + 4 * value_9) = value_8;
            is_tv_playback_stopped_v1003 = 1;
        }
        save_movie_resume_positions_db220();
    LABEL_129:
        HIGH32(tv_entry_change_state_v1003) = 0;
        *(int128 *)((char *)&tv_current_entry_info_v1003 + 4) = 0xFFFFFFFEFFFFFFFFLL;
    }
    value_10 = DWORD1(tv_queued_entry_v1003);
    current_tv_video_stream_v1003_6 = tv_video_stream_v1003;
    LOW8(value_4) = 1;
    if (SDWORD1(tv_queued_entry_v1003) < 0 || tv_video_stream_v1003 == 0 || !AT(uint32, tv_video_stream_v1003, 20) ||
        !AT(uint32, tv_video_stream_v1003, 24))
        goto LABEL_155;
    value_11 = AT(uint32, tv_video_stream_v1003, 32);
    if (value_11 == 6 || value_11 <= 0) {
        value_12 = AT(uint32, tv_video_stream_v1003, 36);
        if (value_12 != 6 && value_12 > 0) {
            value_11 = AT(uint32, tv_video_stream_v1003, 36);
        } else {
            value_13 = 1;
            if (value_12 > 0)
                value_13 = AT(uint32, tv_video_stream_v1003, 36);
            if (value_11 <= 0)
                value_11 = value_13;
        }
    }
    text_1 = (char *)tv_channel_table_v1003 + 64 * (int64)SDWORD1(tv_queued_entry_v1003) + 2048;
    value_14 = *((uint8 *)tv_channel_table_v1003 + 64 * (int64)SDWORD1(tv_queued_entry_v1003) + 2103);
    value_15 = AT(uint32, tv_video_stream_v1003, 44);
    if (value_15) {
        value_16 = *((uint8 *)tv_channel_table_v1003 + 64 * (int64)SDWORD1(tv_queued_entry_v1003) + 2102);
        *((uint8 *)tv_channel_table_v1003 + 64 * (int64)SDWORD1(tv_queued_entry_v1003) + 2102) = value_15;
        value_17 = value_16 == (char)value_15;
    } else {
        value_17 = 1;
    }
    value_18 = DWORD2(tv_queued_entry_v1003);
    value_19 = value_14 & 0xFD | (2 * (DWORD2(tv_queued_entry_v1003) == 0));
    text_1[55] = value_19;
    if (value_19 != value_14 || !value_17) {
        write_channel_name_to_game(value_10);
        value_18 = DWORD2(tv_queued_entry_v1003);
    }
    LOW32(ymmword_367A4DC.m256_f32[3]) = 5;
    LOW32(ymmword_367A4DC.m256_f32[4]) = value_11;
    LOW32(wide_1) = AT(uint32, current_tv_video_stream_v1003_6, 40);
    LOW32(ymmword_367A4DC.m256_f32[5]) = wide_1;
    value_20 = 2 << tv_queued_entry_v1003;
    if ((int)tv_queued_entry_v1003 >= 4)
        value_20 = 30;
    value_21 = tv_queued_entry_v1003 + 1;
    value_22 = 0;
    value_23 = value_18 == 0;
    value_24 = 1;
    if (value_23)
        value_24 = value_20;
    else
        value_21 = 0;
    LOW32(tv_queued_entry_v1003) = value_21;
    DWORD2(tv_queued_entry_v1003) = 0;
    if ((value_11 & 0xFFFFFFFE) == 4)
        value_24 = 30;
    tv_retry_at_v1003 = *((uint64 *)&wide_1 + 1) + 1000LL * value_24;
    log_tv_message_947f0("play: entry %d stopped: error %d (http %d), next try in %d s", DWORD1(tv_queued_entry_v1003), value_11,
                         (uint32)wide_1, value_24);
    stop_tv_stream();
    value_10 = DWORD1(tv_queued_entry_v1003);
    LOW8(value_4) = 1;
LABEL_154:
    current_tv_video_stream_v1003_6 = tv_video_stream_v1003;
    if (value_22)
        goto LABEL_167;
LABEL_155:
    if (value_10 >= 0 && !current_tv_video_stream_v1003_6 && !tv_video_decoder_v1003 &&
        *((uint64 *)&wide_1 + 1) >= (uint64)tv_retry_at_v1003) {
        LOW32(ymmword_367A4DC.m256_f32[3]) = 3;
        LOW32(tv_playback_flags_v1003) = 0;
        has_tv_entry_started_v1003 = 0;
        television_long_367a6a8 = *((uint64 *)&wide_1 + 1);
        tv_play_requested_at_v1003 = *((uint64 *)&wide_1 + 1);
        LOW32(value_151) = value_4;
        current_tv_channel_table_v1003 = (char *)tv_channel_table_v1003;
        text_2 = (char *)*((uint64 *)tv_channel_table_v1003 + (uint32)value_10 + 16640);
        text_3 = strstr(text_2, "://");
        text_4 = &current_tv_channel_table_v1003[64 * (uint64)(uint32)value_10 + 2048];
        if (text_3)
            value_25 = (uint32)text_3 + 3 - (uint32)text_2 + strcspn(text_3 + 3, "/?#");
        else
            value_25 = 0;
        log_tv_message_947f0("play: entry %d \"%s\": %.*s", value_10, text_4, value_25, text_2);
        if ((uint8)(*((uint8 *)tv_channel_table_v1003 + 64 * (int64)SDWORD1(tv_queued_entry_v1003) + 2102) - 3) > 1u) {
            value_26 = value_134;
            started = start_tv_stream(text_2, value_134, value_135);
            LOW8(value_4) = value_151;
            tv_video_stream_v1003 = (int64)started;
            if (started)
                goto LABEL_167;
            *(uint64 *)&ymmword_367A4DC.m256_f32[3] = 0x100000005LL;
            tv_retry_at_v1003 = *((uint64 *)&wide_1 + 1) + 5000LL;
            log_tv_message_947f0("play: no memory / thread", value_26, (uint32)value_151);
        } else {
            *(uint64 *)&ymmword_367A4DC.m256_f32[3] = 0x400000005LL;
            tv_retry_at_v1003 = (int64)0x36EE80LL + *((uint64 *)&wide_1 + 1);
        }
        LOW8(value_4) = value_151;
    }
LABEL_167:
    current_tv_video_stream_v1003_7 = tv_video_stream_v1003;
    if (!((tv_video_stream_v1003 == 0) | (uint8)value_4 ^ 1)) {
        clock_gettime(4, buffer_1);
        value_27 = 1000000LL * buffer_1[0];
        value_28 = buffer_1[1] >> 3;
        value_29 = ((buffer_1[1] >> 3) * (uint128)0x20C49BA5E353F7CFuLL) >> 64;
        if (!AT(uint32, current_tv_video_stream_v1003_7, 28))
            goto LABEL_315;
        if (!has_tv_entry_started_v1003) {
            has_tv_entry_started_v1003 = 1;
            tv_audio_sample_rate_v1003 = AT(uint32, current_tv_video_stream_v1003_7, 60);
            *(uint64 *)&ymmword_367A51C.m256_f32[1] = AT(uint64, current_tv_video_stream_v1003_7, 64);
            ymmword_367A51C.m256_f32[3] = AT(float, current_tv_video_stream_v1003_7, 72);
            snprintf((char *)&ymmword_367A53C.m256_f32[7], 0x40u, "%s", (char *)(current_tv_video_stream_v1003_7 + 76));
            log_tv_message_947f0("play: entry %d: %s", LOW32(ymmword_367A4FC.m256_f32[2]), (char *)&ymmword_367A53C.m256_f32[7]);
        }
        value_30 = AT(uint32, current_tv_video_stream_v1003_7, 74092);
        value_31 = AT(uint32, current_tv_video_stream_v1003_7, 74088);
        value_32 = AT(uint32, current_tv_video_stream_v1003_7, 74108) - AT(uint32, current_tv_video_stream_v1003_7, 74104);
        value_33 = value_139;
        if (value_139 && !television_int_367a6d4)
            ++LOW32(ymmword_367A51C.m256_f32[0]);
        value_142 = value_30;
        value_141 = value_31;
        value_34 = value_30 - value_31;
        LOW32(value_35) = value_137;
        television_int_367a6d4 = value_139;
        LOW32(value_151) = value_137;
        if (value_138 != television_int_367a700) {
            television_int_367a700 = value_138;
            tv_position_saved_at_v1003 = *((uint64 *)&wide_1 + 1);
        }
        value_36 = value_29 >> 4;
        if (value_34 == 0 || value_32 != 0)
            tv_status_published_at_v1003 = *((uint64 *)&wide_1 + 1);
        value_37 = AT(uint32, current_tv_video_stream_v1003_7, 56);
        value_38 = value_27 + value_36;
        if (value_37) {
            if (!value_34) {
                is_tv_stream_opening_v1003 = 0;
                if ((uint32)tv_playback_flags_v1003) {
                    LOW32(value_35) = 0;
                    goto LABEL_200;
                }
                goto LABEL_315;
            }
            if (tv_audio_sample_rate_v1003 == 0 || value_32 >= 0xBB80) {
                is_tv_stream_opening_v1003 = 1;
                LOW8(value_35) = 1;
                if ((uint32)tv_playback_flags_v1003)
                    goto LABEL_200;
                goto LABEL_190;
            }
            LOW32(value_35) = DWORD2(wide_1) - tv_status_published_at_v1003;
            value_39 = (uint64)(*((uint64 *)&wide_1 + 1) - tv_status_published_at_v1003) < 0x5DD;
        } else {
            value_39 = value_32 < 0xBB80;
        }
        LOW8(value_35) = !value_39;
        LOW32(value_28) = !value_39;
        is_tv_stream_opening_v1003 = value_28;
        if ((uint32)tv_playback_flags_v1003)
            goto LABEL_200;
        if (!value_39) {
            if (!value_37) {
                value_40 = 0;
                goto LABEL_199;
            }
        LABEL_190:
            value_40 =
                *(uint64 *)(current_tv_video_stream_v1003_7 + 24LL * (AT(uint32, current_tv_video_stream_v1003_7, 74088) & 3) + 74008);
        LABEL_199:
            tv_playback_flags_v1003 = 0x100000001LL;
            tv_audio_samples_written_v1003 = value_40;
            tv_audio_position_v1003 = 0;
            value_42 = ((uint128)(0x513CC1E098EAD65BLL * (int128)(1000000 * value_40)) >> 64) - 1000000 * value_40;
            value_43 = value_42 >> 15;
            value_35 = (uint64)value_42 >> 63;
            value_44 = value_35 + value_43;
            LOW8(value_35) = 1;
            value_28 = value_38 + value_44;
            tv_elapsed_total_v1003 = value_28;
            tv_position_saved_at_v1003 = *((uint64 *)&wide_1 + 1);
            television_long_367a6f0 = 0;
        LABEL_200:
            value_45 = LOW32(ymmword_367A4FC.m256_f32[7]) - value_138;
            if (value_139 == 0 || tv_audio_sample_rate_v1003 == 0 || LOW32(ymmword_367A4FC.m256_f32[7]) - value_138 > (uint32)value_151) {
                value_46 = HIGH32(tv_playback_flags_v1003);
            } else {
                value_46 = HIGH32(tv_playback_flags_v1003);
                if (LOW32(ymmword_367A4FC.m256_f32[7]) == value_138 ||
                    (uint64)(*((uint64 *)&wide_1 + 1) - tv_position_saved_at_v1003) <= 0x3E7) {
                    value_48 = tv_audio_samples_written_v1003 - (value_45 >> 2);
                    LOW8(wide_1) = HIGH32(tv_playback_flags_v1003) == 0;
                    value_150 = value_48;
                    LOW8(value_48) = 1;
                    if (HIGH32(tv_playback_flags_v1003) != 0 && value_32 == 0) {
                        LOW8(value_48) = 1;
                        if (LOW32(ymmword_367A4FC.m256_f32[7]) != value_138) {
                            value_47 = value_150;
                            value_54 = ((uint128)(0x513CC1E098EAD65BLL * (int128)(1000000 * value_150)) >> 64) - 1000000 * value_150;
                            tv_elapsed_total_v1003 = value_38 + ((uint64)value_54 >> 63) + (value_54 >> 15);
                        LABEL_224:
                            value_49 = 14400;
                            LOW8(value_48) = 1;
                            LOW32(value_147) = 0;
                        LABEL_225:
                            value_55 = 0;
                            value_144 = value_49;
                            value_150 = value_47;
                            value_56 = value_47 + value_49;
                            LOW32(value_148) = value_34;
                            if ((uint32)value_151 >= value_45)
                                value_55 = ((uint32)value_151 - value_45) >> 2;
                            value_145 = ((uint32)value_151 - value_45) >> 2;
                            tv_audio_samples_written_v1003_2 = tv_audio_samples_written_v1003;
                            LOW32(current_tv_requested_start_ms_v1003_8) = (uint32)value_151 >> 2;
                            current_tv_audio_position_v1003 = tv_audio_position_v1003;
                            if (value_32 != 0 && tv_audio_samples_written_v1003 > tv_audio_position_v1003) {
                                value_57 = value_32;
                                if (tv_audio_samples_written_v1003 - tv_audio_position_v1003 < value_32)
                                    value_57 = tv_audio_samples_written_v1003 - tv_audio_position_v1003;
                                AT(uint32, current_tv_video_stream_v1003_7, 74104) += value_57;
                                current_tv_audio_position_v1003 += value_57;
                                value_32 -= value_57;
                                tv_audio_position_v1003 = current_tv_audio_position_v1003;
                            }
                            LOW8(value_48) = value_48 ^ 1;
                            value_58 = value_56 - tv_audio_samples_written_v1003_2;
                            value_23 = value_33 == 0;
                            current_tv_requested_start_ms_v1003_2 = value_55;
                            current_tv_requested_start_ms_v1003_3 = 0x2000;
                            value_59 = value_150;
                            if (value_23)
                                current_tv_requested_start_ms_v1003_2 = current_tv_requested_start_ms_v1003_8;
                            value_146 = value_48;
                            if ((uint64)value_58 < 0x2000)
                                current_tv_requested_start_ms_v1003_3 = value_58;
                            if (current_tv_requested_start_ms_v1003_3 >= value_32)
                                current_tv_requested_start_ms_v1003_3 = value_32;
                            if (current_tv_requested_start_ms_v1003_3 >= current_tv_requested_start_ms_v1003_2)
                                current_tv_requested_start_ms_v1003_3 = current_tv_requested_start_ms_v1003_2;
                            if (value_46 && value_58 > 0 && current_tv_audio_position_v1003 == tv_audio_samples_written_v1003_2 &&
                                current_tv_requested_start_ms_v1003_3) {
                                value_143 = value_55;
                                value_149 = value_32;
                                value_60 = (uint16)AT(uint32, current_tv_video_stream_v1003_7, 74104);
                                current_tv_requested_start_ms_v1003_4 = 0x10000 - value_60;
                                if (current_tv_requested_start_ms_v1003_3 < 0x10000 - value_60)
                                    current_tv_requested_start_ms_v1003_4 = current_tv_requested_start_ms_v1003_3;
                                write_tv_audio_to_game(
                                    (char *)(AT(uint64, current_tv_video_stream_v1003_7, 74096) + (uint32)(4 * value_60)),
                                    current_tv_requested_start_ms_v1003_4, value_151);
                                if (0x10000 - value_60 < current_tv_requested_start_ms_v1003_3)
                                    write_tv_audio_to_game(*(char **)(current_tv_video_stream_v1003_7 + 74096),
                                                           current_tv_requested_start_ms_v1003_3 - current_tv_requested_start_ms_v1003_4,
                                                           value_151);
                                AT(uint32, current_tv_video_stream_v1003_7, 74104) += current_tv_requested_start_ms_v1003_3;
                                current_tv_audio_position_v1003 = tv_audio_position_v1003 + current_tv_requested_start_ms_v1003_3;
                                LOW8(value_48) = value_146;
                                value_59 = value_150;
                                value_55 = value_143;
                                value_32 = value_149 - current_tv_requested_start_ms_v1003_3;
                                tv_audio_position_v1003 = current_tv_audio_position_v1003;
                                tv_play_requested_at_v1003 = *((uint64 *)&wide_1 + 1);
                                value_46 = HIGH32(tv_playback_flags_v1003);
                                tv_audio_samples_written_v1003_2 = tv_audio_samples_written_v1003;
                            }
                            if (((uint8)value_48 & (value_46 != 0)) == 1) {
                                current_tv_requested_start_ms_v1003_5 = value_55;
                                value_61 = value_148;
                                if (tv_audio_samples_written_v1003_2 < value_59) {
                                    tv_audio_samples_written_v1003 = value_59;
                                    if (value_59 > current_tv_audio_position_v1003 && value_32) {
                                        value_62 = value_32;
                                        if (value_59 - current_tv_audio_position_v1003 < value_32)
                                            value_62 = value_59 - current_tv_audio_position_v1003;
                                        AT(uint32, current_tv_video_stream_v1003_7, 74104) += value_62;
                                        current_tv_audio_position_v1003 += value_62;
                                        value_32 -= value_62;
                                        tv_audio_position_v1003 = current_tv_audio_position_v1003;
                                    }
                                    current_tv_requested_start_ms_v1003_6 = 0x2000;
                                    if (!value_139)
                                        current_tv_requested_start_ms_v1003_5 = current_tv_requested_start_ms_v1003_8;
                                    if (value_144 < 0x2000)
                                        current_tv_requested_start_ms_v1003_6 = value_144;
                                    if (current_tv_requested_start_ms_v1003_6 >= value_32)
                                        current_tv_requested_start_ms_v1003_6 = value_32;
                                    if (current_tv_requested_start_ms_v1003_6 >= current_tv_requested_start_ms_v1003_5)
                                        current_tv_requested_start_ms_v1003_6 = current_tv_requested_start_ms_v1003_5;
                                    if ((current_tv_audio_position_v1003 != value_59) | (uint8)value_147 ||
                                        !current_tv_requested_start_ms_v1003_6) {
                                        LOW8(value_48) = value_146;
                                    } else {
                                        value_149 = value_32;
                                        current_tv_video_stream_v1003_8 = current_tv_video_stream_v1003_7;
                                        value_63 = (uint16)AT(uint32, current_tv_video_stream_v1003_7, 74104);
                                        current_tv_requested_start_ms_v1003_7 = 0x10000 - value_63;
                                        if (current_tv_requested_start_ms_v1003_6 < 0x10000 - value_63)
                                            current_tv_requested_start_ms_v1003_7 = current_tv_requested_start_ms_v1003_6;
                                        write_tv_audio_to_game(
                                            (char *)(AT(uint64, current_tv_video_stream_v1003_8, 74096) + (uint32)(4 * value_63)),
                                            current_tv_requested_start_ms_v1003_7, value_151);
                                        if (0x10000 - value_63 < current_tv_requested_start_ms_v1003_6)
                                            write_tv_audio_to_game(
                                                *(char **)(current_tv_video_stream_v1003_8 + 74096),
                                                current_tv_requested_start_ms_v1003_6 - current_tv_requested_start_ms_v1003_7, value_151);
                                        AT(uint32, current_tv_video_stream_v1003_8, 74104) += current_tv_requested_start_ms_v1003_6;
                                        current_tv_video_stream_v1003_7 = current_tv_video_stream_v1003_8;
                                        tv_audio_position_v1003 += current_tv_requested_start_ms_v1003_6;
                                        tv_play_requested_at_v1003 = *((uint64 *)&wide_1 + 1);
                                        value_32 = value_149 - current_tv_requested_start_ms_v1003_6;
                                        if (!HIGH32(tv_playback_flags_v1003)) {
                                            value_61 = value_148;
                                            LOW8(value_48) = value_146;
                                            value_59 = value_150;
                                            if (!(uint32)value_148)
                                                goto LABEL_313;
                                            goto LABEL_277;
                                        }
                                        value_59 = value_150;
                                        value_61 = value_148;
                                        LOW8(value_48) = value_146;
                                        if (tv_audio_samples_written_v1003 < value_150) {
                                            tv_audio_samples_written_v1003 = value_150;
                                            if (!(uint32)value_148)
                                                goto LABEL_313;
                                            goto LABEL_277;
                                        }
                                    }
                                }
                                if (!value_61)
                                    goto LABEL_313;
                                goto LABEL_277;
                            }
                            value_61 = value_148;
                            if (!(uint32)value_148) {
                            LABEL_313:
                                if (value_32)
                                    television_long_367a6f0 = 0;
                                goto LABEL_315;
                            }
                        LABEL_277:
                            if (*(uint64 *)(current_tv_video_stream_v1003_7 +
                                            24LL * (AT(uint32, current_tv_video_stream_v1003_7, 74088) & 3) + 74008) > value_59 + 240)
                                goto LABEL_301;
                            value_64 =
                                current_tv_video_stream_v1003_7 + 24LL * (AT(uint32, current_tv_video_stream_v1003_7, 74088) & 3) + 73992;
                            if (value_61 != 1) {
                                value_65 = current_tv_video_stream_v1003_7 + 73992;
                                value_66 = LOW32(ymmword_367A51C.m256_f32[5]) + 1;
                                value_61 = value_142 + ~value_141;
                                do {
                                    if (*(uint64 *)(value_65 +
                                                    24LL * (((uint8)AT(uint32, current_tv_video_stream_v1003_7, 74088) + 1) & 3) + 16) >
                                        value_59)
                                        break;
                                    ++AT(uint32, current_tv_video_stream_v1003_7, 74088);
                                    LOW32(ymmword_367A51C.m256_f32[5]) = value_66;
                                    if (*(uint64 *)(value_65 + 24LL * (AT(uint32, current_tv_video_stream_v1003_7, 74088) & 3) + 16) >
                                        value_59 + 240)
                                        goto LABEL_301;
                                    ++value_66;
                                    value_64 = value_65 + 24LL * (AT(uint32, current_tv_video_stream_v1003_7, 74088) & 3);
                                    --value_61;
                                } while (value_61);
                                ++value_61;
                            }
                            value_149 = value_32;
                            value_150 = current_tv_video_stream_v1003_7;
                            value_67 = 4;
                            clock_gettime(4, buffer_1);
                            current_tv_requested_start_ms_v1003_8 = buffer_1[0];
                            value_68 = LOW32(ymmword_367A4FC.m256_f32[4])++;
                            if (!tv_channel_mark_address_v1003) {
                            LABEL_297:
                                LOW32(ymmword_367A4FC.m256_f32[4]) = value_68;
                            LABEL_298:
                                current_tv_video_stream_v1003_7 = value_150;
                                --value_61;
                                ++AT(uint32, value_150, 74088);
                                tv_play_requested_at_v1003 = *((uint64 *)&wide_1 + 1);
                                television_long_367a6f0 = 0;
                                if (LOW32(ymmword_367A4DC.m256_f32[3]) != 4) {
                                    *(uint64 *)&ymmword_367A4DC.m256_f32[3] = 4;
                                    DWORD2(tv_queued_entry_v1003) = 1;
                                }
                                value_32 = value_149;
                                LOW8(value_48) = value_146;
                            LABEL_301:
                                if (!((value_61 != 4) | (uint8)value_48) && !value_32) {
                                    if (tv_audio_position_v1003 >= tv_audio_samples_written_v1003) {
                                        value_73 = television_long_367a6f0;
                                        if (!television_long_367a6f0) {
                                            value_73 = *((uint64 *)&wide_1 + 1);
                                            television_long_367a6f0 = *((uint64 *)&wide_1 + 1);
                                        }
                                        LOW32(wide_1) = AT(uint32, current_tv_video_stream_v1003_7, 74088);
                                        if ((uint64)(*((uint64 *)&wide_1 + 1) - value_73) >= 0x5DD) {
                                            value_74 = *(uint64 *)(current_tv_video_stream_v1003_7 + 24 * (wide_1 & 3) + 74008) -
                                                       tv_audio_samples_written_v1003;
                                            if (value_74 >= -1919) {
                                                if (value_145) {
                                                    value_75 = value_74 + 1920;
                                                    if (value_75 >= value_145)
                                                        LOW32(value_75) = value_145;
                                                    write_tv_audio_to_game(0, value_75, value_151);
                                                }
                                            }
                                        }
                                    }
                                    goto LABEL_315;
                                }
                                goto LABEL_313;
                            }
                            LOW32(value_148) = value_61;
                            value_69 = tv_channel_mark_address_v1003 + 4144;
                            pointer_2 = &ymmword_367A4FC.m256_f32[4];
                            value_147 = value_64;
                            value_144 = buffer_1[1] / 0x3E8uLL;
                            do {
                                value_70 = 4096 - (value_69 & 0xFFF);
                                if (value_70 >= value_67)
                                    value_70 = value_67;
                                if (is_direct_memory_access_enabled_v1003)
                                    game_memory_direct = copy_game_memory_direct_944a0((void *)value_69, (uint32)pointer_2, value_70, 1);
                                else
                                    game_memory_direct =
                                        write_game_memory_83b50((void *)game_process_pid_v1003, value_69, pointer_2, value_70);
                                if (game_memory_direct) {
                                    value_61 = value_148;
                                    value_68 = LOW32(ymmword_367A4FC.m256_f32[4]) - 1;
                                    goto LABEL_297;
                                }
                                value_69 += value_70;
                                pointer_2 = (float *)((char *)pointer_2 + value_70);
                                value_67 -= value_70;
                            } while (value_67);
                            current_tv_channel_mark_address_v1003_2 = tv_channel_mark_address_v1003;
                            amount_2 = AT(float, value_147, 8);
                            value_71 = AT(uint32, value_147, 12);
                            if (tv_channel_mark_address_v1003) {
                                value_72 = (uint32)(3 * value_71 * LOW32(amount_2)) >> 1;
                                if (value_72 == 0 || (uint32)(3 * value_71 * LOW32(amount_2)) >= 0x1D8002) {
                                    LOW16(ymmword_367A4FC.m256_f32[5]) = AT(uint32, value_147, 8);
                                    HIGH16(ymmword_367A4FC.m256_f32[5]) = value_71;
                                    ymmword_367A4FC.m256_f32[6] = amount_2;
                                    LOW32(ymmword_367A51C.m256_f32[7]) = 1;
                                LABEL_346:
                                    text_5 = (char *)(current_tv_channel_mark_address_v1003_2 + 4148);
                                    pointer_3 = &ymmword_367A4FC.m256_f32[5];
                                    value_86 = 8;
                                    do {
                                        value_87 = 4096 - ((uint16)text_5 & 0xFFF);
                                        if (value_87 >= value_86)
                                            value_87 = value_86;
                                        if (is_direct_memory_access_enabled_v1003)
                                            game_memory_direct_3 = copy_game_memory_direct_944a0(text_5, (uint32)pointer_3, value_87, 1);
                                        else
                                            game_memory_direct_3 = write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)text_5,
                                                                                           pointer_3, value_87);
                                        if (game_memory_direct_3)
                                            break;
                                        text_5 += value_87;
                                        pointer_3 = (float *)((char *)pointer_3 + value_87);
                                        value_86 -= value_87;
                                    } while (value_86);
                                    amount_4 = ymmword_367A51C.m256_f32[7];
                                    current_tv_channel_mark_address_v1003_3 = tv_channel_mark_address_v1003;
                                    goto LABEL_356;
                                }
                                text = *(uint64 *)value_147;
                                value_83 = tv_channel_mark_address_v1003 + 278528;
                                do {
                                    value_84 = 4096 - (value_83 & 0xFFF);
                                    if (value_84 >= value_72)
                                        value_84 = value_72;
                                    if (is_direct_memory_access_enabled_v1003)
                                        game_memory_direct_2 = copy_game_memory_direct_944a0((void *)value_83, text, value_84, 1);
                                    else
                                        game_memory_direct_2 =
                                            write_game_memory_83b50((void *)game_process_pid_v1003, value_83, text, value_84);
                                    if (game_memory_direct_2)
                                        break;
                                    value_83 += value_84;
                                    text += value_84;
                                    value_72 -= value_84;
                                } while (value_72);
                                current_tv_channel_mark_address_v1003_2 = tv_channel_mark_address_v1003;
                                amount_3 = AT(float, value_147, 8);
                                value_85 = AT(uint16, value_147, 12);
                                LOW16(ymmword_367A4FC.m256_f32[5]) = LOW16(amount_3);
                                HIGH16(ymmword_367A4FC.m256_f32[5]) = value_85;
                                ymmword_367A4FC.m256_f32[6] = amount_3;
                                LOW32(ymmword_367A51C.m256_f32[7]) = 1;
                                if (tv_channel_mark_address_v1003)
                                    goto LABEL_346;
                            } else {
                                LOW16(ymmword_367A4FC.m256_f32[5]) = AT(uint32, value_147, 8);
                                HIGH16(ymmword_367A4FC.m256_f32[5]) = value_71;
                                ymmword_367A4FC.m256_f32[6] = amount_2;
                                LOW32(ymmword_367A51C.m256_f32[7]) = 1;
                            }
                            LOW32(amount_4) = 1;
                            current_tv_channel_mark_address_v1003_3 = 0;
                        LABEL_356:
                            value_61 = value_148;
                            if (LOW32(ymmword_367A5D8.m256_f32[7]) != LOW32(amount_4)) {
                                if (current_tv_channel_mark_address_v1003_3) {
                                    text_6 = (char *)(current_tv_channel_mark_address_v1003_3 + 4188);
                                    pointer_4 = &ymmword_367A51C.m256_f32[7];
                                    value_88 = 4;
                                    do {
                                        value_89 = 4096 - ((uint16)text_6 & 0xFFF);
                                        if (value_89 >= value_88)
                                            value_89 = value_88;
                                        if (is_direct_memory_access_enabled_v1003)
                                            game_memory_direct_4 = copy_game_memory_direct_944a0(text_6, (uint32)pointer_4, value_89, 1);
                                        else
                                            game_memory_direct_4 = write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)text_6,
                                                                                           pointer_4, value_89);
                                        if (game_memory_direct_4)
                                            break;
                                        text_6 += value_89;
                                        pointer_4 = (float *)((char *)pointer_4 + value_89);
                                        value_88 -= value_89;
                                    } while (value_88);
                                    current_tv_channel_mark_address_v1003_3 = tv_channel_mark_address_v1003;
                                    value_61 = value_148;
                                } else {
                                    current_tv_channel_mark_address_v1003_3 = 0;
                                }
                            }
                            LOW32(amount_5) = ++LOW32(ymmword_367A4FC.m256_f32[4]);
                            ++LOW32(ymmword_367A51C.m256_f32[4]);
                            if (current_tv_channel_mark_address_v1003_3) {
                                text_7 = (char *)(current_tv_channel_mark_address_v1003_3 + 4144);
                                pointer_5 = &ymmword_367A4FC.m256_f32[4];
                                value_90 = 4;
                                do {
                                    value_91 = 4096 - ((uint16)text_7 & 0xFFF);
                                    if (value_91 >= value_90)
                                        value_91 = value_90;
                                    if (is_direct_memory_access_enabled_v1003)
                                        game_memory_direct_5 = copy_game_memory_direct_944a0(text_7, (uint32)pointer_5, value_91, 1);
                                    else
                                        game_memory_direct_5 =
                                            write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)text_7, pointer_5, value_91);
                                    if (game_memory_direct_5)
                                        break;
                                    text_7 += value_91;
                                    pointer_5 = (float *)((char *)pointer_5 + value_91);
                                    value_90 -= value_91;
                                } while (value_90);
                                amount_5 = ymmword_367A4FC.m256_f32[4];
                                value_61 = value_148;
                            }
                            ymmword_367A5B8.m256_f32[4] = amount_5;
                            *(uint64 *)&ymmword_367A5B8.m256_f32[5] = *(uint64 *)&ymmword_367A4FC.m256_f32[5];
                            ymmword_367A5D8.m256_f32[7] = ymmword_367A51C.m256_f32[7];
                            clock_gettime(4, buffer_1);
                            value_92 = television_long_367a710 + buffer_1[1] / 0x3E8uLL - value_144 +
                                       1000000 * (buffer_1[0] - current_tv_requested_start_ms_v1003_8);
                            television_long_367a710 = value_92;
                            if (++television_int_367a718 == 250) {
                                log_tv_message_947f0("play: 250 frames %ux%u, %u us a frame written, %u dropped, %u sound gaps",
                                                     LOW16(ymmword_367A4FC.m256_f32[5]), HIGH16(ymmword_367A4FC.m256_f32[5]),
                                                     value_92 / 0xFA, LOW32(ymmword_367A51C.m256_f32[5]),
                                                     LOW32(ymmword_367A51C.m256_f32[6]));
                                television_int_367a718 = 0;
                                television_long_367a710 = 0;
                            }
                            goto LABEL_298;
                        }
                        value_47 = value_150;
                    LABEL_213:
                        if (!AT(uint32, current_tv_video_stream_v1003_7, 20) || !AT(uint32, current_tv_video_stream_v1003_7, 24)) {
                            HIGH32(tv_playback_flags_v1003) = 0;
                            if (LOW32(ymmword_367A4DC.m256_f32[3]) == 4)
                                ++LOW32(ymmword_367A51C.m256_f32[6]);
                            value_46 = 0;
                            value_51 = ((uint128)(0x513CC1E098EAD65BLL * (int128)(int64)(1000000 * value_47)) >> 64) - 1000000 * value_47;
                            value_52 = value_51 >> 15;
                            value_53 = (uint64)value_51 >> 63;
                            tv_elapsed_total_v1003 = value_38 + value_53 + value_52;
                            if ((uint8)value_48)
                                goto LABEL_224;
                            LOW8(value_53) = 1;
                            LOW32(value_147) = value_53;
                            goto LABEL_222;
                        }
                    LABEL_215:
                        LOW8(value_28) = 1;
                        LOW32(value_147) = value_28;
                        if (((value_46 != 0) & (uint8) ~(uint8)value_48) == 0) {
                            value_50 = ((uint128)(0x513CC1E098EAD65BLL * (int128)(int64)(1000000 * value_47)) >> 64) - 1000000 * value_47;
                            tv_elapsed_total_v1003 = value_38 + ((uint64)value_50 >> 63) + (value_50 >> 15);
                            if ((uint8)value_48)
                                goto LABEL_224;
                        }
                    LABEL_222:
                        value_48 = 0;
                        value_49 = 0;
                        goto LABEL_225;
                    }
                    value_47 = value_150;
                LABEL_209:
                    if (((uint8)value_35 & (uint8)wide_1) == 1) {
                        value_46 = 1;
                        HIGH32(tv_playback_flags_v1003) = 1;
                    }
                    goto LABEL_215;
                }
            }
            value_28 = 48000 * (value_38 - tv_elapsed_total_v1003);
            wide_1 = 0u;
            value_47 = (uint64)((*(int128 *)((char *)&wide_1 - 8) * (uint128)0LL) >> 64) >> 18;
            LOW8(wide_1) = value_46 == 0;
            value_48 = 0;
            if (value_46 != 0 && value_32 == 0) {
                if (value_34) {
                    LOW8(value_35) = 1;
                    value_49 = 0;
                    LOW32(value_147) = value_35;
                    goto LABEL_225;
                }
                goto LABEL_213;
            }
            goto LABEL_209;
        }
    LABEL_315:
        if ((uint64)(*((uint64 *)&wide_1 + 1) - tv_play_requested_at_v1003) >= 0x2EE1 &&
            (!AT(uint32, tv_video_stream_v1003, 20) || !AT(uint32, tv_video_stream_v1003, 24))) {
            log_tv_message_947f0("play: entry %d: nothing for %d s, restarting", DWORD1(tv_queued_entry_v1003), 12);
            *(uint64 *)&ymmword_367A4DC.m256_f32[3] = 0x600000005LL;
            tv_retry_at_v1003 = *((uint64 *)&wide_1 + 1) + 1000LL;
            stop_tv_stream();
        }
    }
    publish_tv_status();
    value_1 = 4;
    if (!tv_video_stream_v1003)
        return 250;
    return value_1;
}

extern Vec256 ymmword_4DF0B58;

// Saves the playback position and joins the movie threads.
void stop_movie_playback_92580(int64 text, int64 arg_1, int64 arg_2) {
    int64 value_1, value_2, value_3, current_tv_video_stream_v1003, value_4;
    void **current_tv_video_decoder_v1003;

    if ((SDWORD1(tv_current_entry_info_v1003) & 0x80000000) == 0) {
        value_1 = tv_position_ms_v1003 / 1000;
        if (tv_video_stream_v1003 && AT(uint32, tv_video_stream_v1003, 28))
            value_2 = AT(uint64, tv_video_stream_v1003, 144) / 1000000LL;
        else
            value_2 = 0;
        value_3 = SDWORD1(tv_current_entry_info_v1003) - (int64)tv_first_entry_index_v1003;
        if ((int)value_1 < 15 || value_2 && ((tv_position_ms_v1003 / 1000) & 0x7FFFFFFF) > value_2 - 60)
            LOW32(value_1) = 0;
        if ((uint32)value_1 != *(uint32 *)(tv_resume_positions_v1003 + 4 * value_3)) {
            *(uint32 *)(tv_resume_positions_v1003 + 4 * value_3) = value_1;
            is_tv_playback_stopped_v1003 = 1;
            goto LABEL_14;
        }
    }
    if (is_tv_playback_stopped_v1003)
    LABEL_14:
        save_movie_resume_positions_db220();
    current_tv_video_stream_v1003 = tv_video_stream_v1003;
    HIGH32(tv_entry_change_state_v1003) = 0;
    *(int128 *)((char *)&tv_current_entry_info_v1003 + 4) = 0xFFFFFFFEFFFFFFFFLL;
    if (tv_video_stream_v1003) {
        AT(uint32, tv_video_stream_v1003, 16) = 1;
        value_4 = AT(uint32, current_tv_video_stream_v1003, 160);
        if ((int)value_4 >= 0 && *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0)
            (*(void (**)(int64))&ymmword_4DF0B58.m256_f32[4])(value_4);
        tv_video_stream_v1003 = 0;
        current_tv_video_decoder_v1003 = (void **)tv_video_decoder_v1003;
        if (tv_video_decoder_v1003) {
            pthread_join(*(void **)tv_video_decoder_v1003, 0);
            pthread_join(current_tv_video_decoder_v1003[1], 0);
            free_tv_stream(current_tv_video_decoder_v1003);
        }
        tv_video_decoder_v1003 = current_tv_video_stream_v1003;
        LOW32(tv_playback_flags_v1003) = 0;
        goto LABEL_22;
    }
    current_tv_video_stream_v1003 = tv_video_decoder_v1003;
    if (tv_video_decoder_v1003) {
    LABEL_22:
        pthread_join(*(void **)current_tv_video_stream_v1003, 0);
        pthread_join(*(void **)(current_tv_video_stream_v1003 + 8), 0);
        free_tv_stream((void **)current_tv_video_stream_v1003);
        tv_video_decoder_v1003 = 0;
    }
    free_thunk(tv_channel_list_stamp_v1003);
    tv_channel_list_stamp_v1003 = 0;
    tv_channel_mark_address_v1003 = 0;
    tv_publish_state_v1003 = 0;
}

extern Vec256 ymmword_4DF0B58;

// Stops the running TV stream, joins its threads and frees it.
int64 stop_tv_stream(void) {
    int64 current_tv_video_stream_v1003, value_1, result;
    void **current_tv_video_decoder_v1003;

    current_tv_video_stream_v1003 = tv_video_stream_v1003;
    if (tv_video_stream_v1003) {
        AT(uint32, tv_video_stream_v1003, 16) = 1;
        value_1 = AT(uint32, current_tv_video_stream_v1003, 160);
        result = *(uint64 *)&ymmword_4DF0B58.m256_f32[4];
        if ((int)value_1 >= 0 && *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0)
            result = (*(int64(**)(int64)) & ymmword_4DF0B58.m256_f32[4])(value_1);
        tv_video_stream_v1003 = 0;
        current_tv_video_decoder_v1003 = (void **)tv_video_decoder_v1003;
        if (tv_video_decoder_v1003) {
            pthread_join(*(void **)tv_video_decoder_v1003, 0);
            pthread_join(current_tv_video_decoder_v1003[1], 0);
            free_tv_stream(current_tv_video_decoder_v1003);
        }
        tv_video_decoder_v1003 = current_tv_video_stream_v1003;
        LOW32(tv_playback_flags_v1003) = 0;
    }
    return result;
}

extern Vec256 ymmword_367A4DC;
extern Vec256 ymmword_367A4FC;

// Reads all m3u playlists into the channel and group list.
int64 load_tv_channel_list(void) {
    int value_1, value_4, value_20, value_27, value_33, value_46, list_movie_folder_2, list_movie_folder_4,
        current_tv_channel_list_stamp_v1003_3, value_69;
    uint64 value_2, value_3, value_6, value_9, value_11, value_13, value_14, value_16, value_17, value_18, value_19, value_26, value_28,
        value_35;
    uint64 value_36, value_37, value_38, value_39, value_40, value_41, value_42, value_44, value_54, value_58, value_59, value_60, n,
        value_72;
    uint64 value_76, value_77;
    int64 value_5, value_7, value_8, value_10, current_tv_channel_list_stamp_v1003, value_15, value_22, value_24, value_31, value_43,
        value_45, value_47, value_48, value_49;
    int64 value_50, value_51, value_52, value_53, current_tv_resume_positions_v1003, k, value_55, value_56, value_57,
        current_tv_current_entry_info_v1003, value_61, value_62, result, text_36;
    int64 value_66, value_68, value_70, value_71, value_73, current_tv_channel_list_stamp_v1003_4, value_74, value_75;
    uint32 value_12, value_29, list_movie_folder_3, value_63, value_64, value_65, value_67;
    int64 value_21;
    int64 value_23, value_25;
    bool value_30;
    int16 value_32;
    char value_34;
    float amount_1;
    Vec256 vector_1, vector_2;
    void *pointer_1;
    void *pointer_2;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text_5;
    uint64 *pointer_3;
    void *pointer_4;
    void *pointer_5;
    void *pointer_6;
    void *pointer_7;
    void *pointer_8;
    char *text_6;
    void *current_tv_channel_list_stamp_v1003_2;
    char *text_7;
    FILE *pointer_9;
    uint32 *pointer_10;
    char *text_8;
    FILE *pointer_11;
    char *text_9;
    char *text_10;
    char *text_11;
    char *text_12;
    uint32 *pointer_12;
    char *text_13;
    uint32 *pointer_13;
    char *i;
    char *text_14;
    char *text_15;
    char *text_16;
    char *text_17;
    char *text_18;
    void *pointer_14;
    char *j;
    uint8 *pointer_15;
    char *text_19;
    uint32 *pointer_16;
    char *text_20;
    uint32 *pointer_17;
    char *text_21;
    uint64 *current_tv_channel_table_v1003;
    char *current_tv_entry_paths_v1003;
    char *malloc_thunk_2;
    char *text_22;
    FILE *current_tv_entry_paths_v1003_2;
    char *text_23;
    char *text_24;
    char *text_25;
    char *text_26;
    char *text_27;
    char *text_28;
    char *text_29;
    char *text_30;
    char *text_31;
    FILE *pointer_18;
    FILE *pointer_19;
    char *text_32;
    char *text_33;
    char *current_tv_entry_paths_v1003_3;
    char *text_34;
    char *text;
    char *current_tv_channel_table_v1003_2;
    char *current_tv_channel_table_v1003_3;
    char *text_35;
    char nptr[8];
    uint64 base[64];
    char filename[512];
    char s2[64];
    char src[32];
    char *text_37;
    char *s1;
    char *text_38;
    char *text_39;
    char *text_40;
    FILE *stream;
    void *s;

    *(uint128 *)&ymmword_367A4DC.m256_f32[6] = LOW32(ymmword_367A4DC.m256_f32[6]) | 1u;
    publish_tv_status();
    if (!tv_channel_table_v1003)
        tv_channel_table_v1003 = calloc(1u, 0x24810u);
    free_thunk(tv_channel_list_stamp_v1003);
    tv_channel_list_stamp_v1003 = 0;
    value_71 = 0;
    s = tv_channel_table_v1003;
    if (!tv_channel_table_v1003) {
        value_3 = 0;
        goto LABEL_260;
    }
    pointer_1 = opendir("/data/leonida/mods/tv/m3u");
    if (pointer_1) {
        pointer_2 = pointer_1;
        value_71 = 0;
        do {
            text_2 = (char *)readdir(pointer_2);
            if (!text_2)
                break;
            text_3 = text_2;
            text_4 = text_2 + 8;
            value_2 = strlen(text_2 + 8);
            if (text_3[8] != 46 && value_2 >= 5 &&
                (!strcasecmp(&text_4[value_2 - 4], ".m3u") || value_2 >= 6 && !strcasecmp(&text_4[value_2 - 5], ".m3u8"))) {
                text_1 = strdup(text_4);
                value_1 = value_71;
                base[(int)value_71] = text_1;
                value_71 = value_1 - ((uint32)(text_1 == 0) - 1);
            }
        } while ((int)value_71 < 64);
        closedir(pointer_2);
    }
    text_5 = (char *)(int)value_71;
    qsort(base, (int)value_71, 8u, compare_channel_names);
    pointer_3 = s;
    value_3 = 0;
    memset(s, 0, 0x800u);
    pointer_3[18688] = 0x100000000LL;
    *(uint32 *)((char *)0x24808LL + (uint64)pointer_3) = 0;
    value_4 = ((uint32)text_5 == 0) + (uint32)text_5;
    if (value_4 <= 0) {
    LABEL_170:
        if ((int)value_71 <= 0)
            goto LABEL_173;
        goto LABEL_171;
    }
    text_40 = text_5;
    value_5 = 0;
    value_6 = 0;
    value_72 = (uint32)value_4;
    do {
        if (value_5 >= (int64)text_40)
            strcpy(filename, "/data/leonida/tv.m3u");
        else
            snprintf(filename, 0x200u, "%s/%s", "/data/leonida/mods/tv/m3u", (char *)base[value_5]);
        pointer_4 = fopen(filename, "rb");
        if (pointer_4) {
            pointer_5 = pointer_4;
            value_7 = 0;
            if (!fseek(pointer_4, 0, 2)) {
                value_8 = ftell(pointer_5);
                value_7 = value_8 & ~(value_8 >> 63);
            }
            fclose(pointer_5);
        } else {
            value_7 = 0;
        }
        *(uint64 *)&nptr[8 * value_5] = value_7;
        if (value_6 + value_7 - 0x800000 > 0xFFFFFFFFFF7FFFFELL) {
            value_6 += value_7 + 1;
        } else {
            pointer_6 = s;
            *(uint64 *)&nptr[8 * value_5] = 0;
            *(uint32 *)((char *)0x24808LL + (uint64)pointer_6) = 1;
        }
        ++value_5;
    } while (value_72 != value_5);
    if (value_6 <= value_72) {
        text_5 = text_40;
        value_3 = 0;
        if ((int)value_71 <= 0)
            goto LABEL_173;
        goto LABEL_171;
    }
    value_3 = 0;
    tv_channel_list_stamp_v1003 = (void *)malloc_thunk(value_6);
    if (tv_channel_list_stamp_v1003) {
        text_5 = text_40;
        value_9 = 0;
        value_69 = 0;
        s1 = (char *)s + 32;
        value_10 = 0;
        text_37 = (char *)s + 2048;
        while (1) {
            value_11 = *(uint64 *)&nptr[8 * value_10];
            value_68 = value_10;
            n = value_11;
            if (value_11) {
                value_76 = value_9;
                if (value_10 >= (int64)text_5)
                    strcpy(filename, "/data/leonida/tv.m3u");
                else
                    snprintf(filename, 0x200u, "%s/%s", "/data/leonida/mods/tv/m3u", (char *)base[value_10]);
                pointer_7 = fopen(filename, "rb");
                memset(&vector_2, 0, sizeof(vector_2));
                memset(&vector_1, 0, sizeof(vector_1));
                if (pointer_7) {
                    pointer_8 = pointer_7;
                    value_77 = fread((char *)tv_channel_list_stamp_v1003 + value_76, 1u, n, pointer_7);
                    fclose(pointer_8);
                    if (value_68 >= (int64)text_5) {
                        current_tv_channel_list_stamp_v1003 = (int64)tv_channel_list_stamp_v1003;
                    } else {
                        text_6 = (char *)base[value_68];
                        value_12 = (uint32)strrchr(text_6, 46);
                        snprintf((char *)&vector_1, 0x40u, "%.*s", value_12 - (uint32)text_6, text_6);
                        current_tv_channel_list_stamp_v1003 = (int64)tv_channel_list_stamp_v1003;
                        if (LOW8(vector_1.m256_f32[0])) {
                            current_tv_channel_list_stamp_v1003_2 = tv_channel_list_stamp_v1003;
                            value_13 = strlen((char *)&vector_1);
                            if (copy_clean_utf8_name(s2, 0x20u, &vector_1, value_13)) {
                                value_14 = *((uint32 *)s + 37377);
                                if (value_14 < 2) {
                                LABEL_55:
                                    pointer_10 = s;
                                    strcpy((char *)s + 32 * value_14, s2);
                                    value_75 = (uint32)pointer_10[37377];
                                    pointer_10[37377] = value_75 + 1;
                                } else {
                                    text_7 = s1;
                                    value_15 = 1;
                                    while (1) {
                                        value_75 = value_15;
                                        if (!strcmp(text_7, s2))
                                            break;
                                        text_7 += 32;
                                        value_15 = value_75 + 1;
                                        if (value_14 == value_75 + 1) {
                                            if ((uint32)value_14 <= 0x3F)
                                                goto LABEL_55;
                                            goto LABEL_51;
                                        }
                                    }
                                }
                            } else {
                            LABEL_51:
                                value_75 = 0;
                            }
                            value_16 = value_76;
                            pointer_9 = (FILE *)value_77;
                            current_tv_channel_list_stamp_v1003 = (int64)current_tv_channel_list_stamp_v1003_2;
                            goto LABEL_57;
                        }
                    }
                    value_16 = value_76;
                    pointer_9 = (FILE *)value_77;
                    value_75 = 0;
                LABEL_57:
                    value_17 = current_tv_channel_list_stamp_v1003 + value_16;
                    if ((uint64)pointer_9 < 3)
                        value_18 = 0;
                    else
                        value_18 = 3LL * ((*(uint16 *)value_17 ^ 0xBBEF | AT(uint8, value_17, 2) ^ 0xBF) == 0);
                    *((uint8 *)pointer_9 + value_17) = 0;
                    if (value_18 < (uint64)pointer_9) {
                        value_74 = 0;
                        LOW32(text_38) = 0;
                        current_tv_channel_list_stamp_v1003_4 = current_tv_channel_list_stamp_v1003;
                        text_39 = (char *)(current_tv_channel_list_stamp_v1003 + value_16);
                        value_70 = -current_tv_channel_list_stamp_v1003;
                        value_73 = value_75;
                        while (1) {
                            while (1) {
                                text_8 = (char *)(value_18 + 1);
                                value_19 = value_18;
                                pointer_11 = (FILE *)(value_18 + 1);
                                if ((uint64)pointer_9 > value_18 + 1)
                                    pointer_11 = pointer_9;
                                while (1) {
                                    value_20 = (uint8)text_8[value_17 - 1];
                                    if (value_20 == 10 || value_20 == 13)
                                        break;
                                    if (text_8++ >= (char *)pointer_9) {
                                        stream = pointer_9;
                                        goto LABEL_75;
                                    }
                                }
                                if (text_8 >= (char *)pointer_9) {
                                    value_21 = 0;
                                } else {
                                    value_21 = 0;
                                    if ((uint8)value_20 == 13)
                                        value_21 = text_8[value_17] == 10;
                                }
                                stream = (FILE *)&text_8[value_21];
                                pointer_11 = (FILE *)(text_8 - 1);
                            LABEL_75:
                                text_9 = (char *)(value_17 + value_18);
                                if (value_19 < (uint64)pointer_11) {
                                    do {
                                        if ((uint8)*text_9 > 0x20u)
                                            break;
                                        ++text_9;
                                    } while (text_9 < (char *)pointer_11 + value_17);
                                }
                                text_10 = (char *)pointer_11 + current_tv_channel_list_stamp_v1003;
                                value_22 = -((int64)pointer_11 + current_tv_channel_list_stamp_v1003);
                                value_23 = &text_9[value_70] - (char *)pointer_11;
                                do {
                                    text_11 = text_10;
                                    value_24 = value_22;
                                    value_25 = value_23;
                                    value_26 = (uint64)&text_10[value_16];
                                    if (&text_10[value_16] <= text_9)
                                        break;
                                    --text_10;
                                    ++value_22;
                                    ++value_23;
                                } while ((uint8)text_11[value_16 - 1] < 0x21u);
                                text_11[value_16] = 0;
                                if ((char *)value_26 != text_9)
                                    break;
                                text_5 = text_40;
                            LABEL_63:
                                value_18 = (uint64)stream;
                                if (stream >= pointer_9)
                                    goto LABEL_36;
                            }
                            if (*text_9 != 35)
                                break;
                            if (!strncasecmp(text_9, "#EXTINF:", 8u)) {
                                for (i = &text_11[value_76 - 2]; i >= text_9; --i) {
                                    if (*i == 34 && i[1] == 44) {
                                        value_37 = (uint64)(i + 2);
                                        value_38 = value_76 - value_24;
                                        goto LABEL_131;
                                    }
                                }
                                if (memchr(text_9, 34, value_76 - value_25))
                                    text_14 = strrchr(text_9, 44);
                                else
                                    text_14 = strchr(text_9, 44);
                                value_37 = (uint64)(text_14 + 1);
                                value_38 = value_76 - value_24;
                                if (!text_14)
                                    value_37 = value_26;
                            LABEL_131:
                                copy_clean_utf8_name(s2, 0x34u, value_37, value_38 - value_37);
                                text_5 = text_40;
                                pointer_14 = text_9 + 21;
                                LOW32(text_38) = 1;
                                if ((uint64)(text_9 + 21) <= value_37) {
                                    if (!strncasecmp(text_9 + 8, "group-title", 0xBu) && text_9[19] == 61 && text_9[20] == 34) {
                                    LABEL_145:
                                        pointer_15 = memchr(pointer_14, 34, value_37 - (uint64)pointer_14);
                                        value_18 = (uint64)stream;
                                        if (pointer_15) {
                                            if (copy_clean_utf8_name(src, 0x20u, pointer_14, pointer_15 - (uint8 *)pointer_14)) {
                                                value_44 = *((uint32 *)s + 37377);
                                                if (value_44 < 2) {
                                                LABEL_167:
                                                    pointer_17 = s;
                                                    strcpy((char *)s + 32 * value_44, src);
                                                    value_74 = (uint32)pointer_17[37377];
                                                    pointer_17[37377] = value_74 + 1;
                                                } else {
                                                    text_19 = s1;
                                                    value_45 = 1;
                                                    while (1) {
                                                        value_74 = value_45;
                                                        if (!strcmp(text_19, src))
                                                            break;
                                                        text_19 += 32;
                                                        value_45 = value_74 + 1;
                                                        if (value_44 == value_74 + 1) {
                                                            if ((uint32)value_44 <= 0x3F)
                                                                goto LABEL_167;
                                                            goto LABEL_152;
                                                        }
                                                    }
                                                }
                                                LOW32(text_38) = 2;
                                            } else {
                                            LABEL_152:
                                                value_74 = 0;
                                                LOW32(text_38) = 2;
                                            }
                                        } else {
                                            value_74 = 0;
                                        }
                                        goto LABEL_155;
                                    }
                                    for (j = text_9 + 22; (uint64)j <= value_37; ++j) {
                                        if (!strncasecmp(j - 13, "group-title", 0xBu) && *(j - 2) == 61 && *(j - 1) == 34) {
                                            value_42 = (uint8) * (j - 14);
                                            if (value_42 <= 0x3A) {
                                                value_43 = 0x400000100000200LL;
                                                if (_bittest64(&value_43, value_42)) {
                                                    pointer_14 = j;
                                                    goto LABEL_145;
                                                }
                                            }
                                        }
                                    }
                                }
                                value_74 = 0;
                                goto LABEL_159;
                            }
                            value_27 = strncasecmp(text_9, "#EXTGRP:", 8u);
                            text_5 = text_40;
                            if (value_27)
                                goto LABEL_159;
                            if (copy_clean_utf8_name(src, 0x20u, (int64)(text_9 + 8), value_76 - value_25 - 8)) {
                                value_18 = (uint64)stream;
                                value_28 = *((uint32 *)s + 37377);
                                if (value_28 < 2) {
                                LABEL_91:
                                    pointer_12 = s;
                                    strcpy((char *)s + 32 * value_28, src);
                                    value_73 = (uint32)pointer_12[37377];
                                    pointer_12[37377] = value_73 + 1;
                                } else {
                                    text_12 = s1;
                                    value_73 = 1;
                                    while (strcmp(text_12, src)) {
                                        text_12 += 32;
                                        if (value_28 == ++value_73) {
                                            if ((uint32)value_28 > 0x3F)
                                                goto LABEL_154;
                                            goto LABEL_91;
                                        }
                                    }
                                }
                            } else {
                                value_18 = (uint64)stream;
                            LABEL_154:
                                value_73 = 0;
                            }
                        LABEL_155:
                            value_16 = value_76;
                            pointer_9 = (FILE *)value_77;
                            current_tv_channel_list_stamp_v1003 = current_tv_channel_list_stamp_v1003_4;
                            value_17 = (uint64)text_39;
                            if (value_18 >= value_77)
                                goto LABEL_36;
                        }
                        value_29 = *((uint32 *)s + 37376);
                        if (value_29 >= 0x800) {
                            text_5 = text_40;
                            *(uint32 *)((char *)0x24808LL + (uint64)s) = 1;
                            goto LABEL_36;
                        }
                        text_13 = strchr(text_9, 124);
                        text_5 = text_40;
                        if (text_13) {
                            pointer_13 = s;
                            *text_13 = 0;
                            value_29 = pointer_13[37376];
                        }
                        value_30 = (uint32)text_38 == 0;
                        value_31 = (int64)&text_37[64 * (uint64)value_29];
                        AT(uint128, value_31, 32) = 0u;
                        AT(uint128, value_31, 48) = 0u;
                        *(uint128 *)value_31 = 0u;
                        AT(uint128, value_31, 16) = 0u;
                        if (value_30 || !s2[0]) {
                            if ((uint32)text_38) {
                                if (*(uint8 *)value_31)
                                    goto LABEL_101;
                            } else {
                                text_16 = strstr(text_9, "://");
                                text_17 = text_16 + 3;
                                if (!text_16)
                                    text_17 = text_9;
                                value_39 = strcspn(text_17, "?#");
                                if (value_39) {
                                    value_40 = value_39;
                                    do {
                                        if (text_17[value_40 - 1] != 47)
                                            break;
                                        value_41 = (uint64)&text_17[--value_40];
                                    } while (value_41 > (uint64)text_17);
                                    text_18 = &text_17[value_40];
                                } else {
                                    text_18 = text_17;
                                    value_40 = 0;
                                }
                                text_20 = (char *)(&text_17[value_40] - text_18);
                                do {
                                    value_49 = (int64)text_18;
                                    value_50 = (int64)text_20;
                                    if (text_18 <= text_17)
                                        break;
                                    --text_18;
                                    ++text_20;
                                } while (*(uint8 *)(value_49 - 1) != 47);
                                copy_clean_utf8_name(value_31, 0x34u, value_49, value_50);
                                if (*(uint8 *)value_31)
                                    goto LABEL_101;
                            }
                        LABEL_98:
                            snprintf((char *)value_31, 0x34u, "Channel %u", *((uint32 *)s + 37376) + 1);
                            goto LABEL_101;
                        }
                        strcpy((char *)value_31, s2);
                        if (!*(uint8 *)value_31)
                            goto LABEL_98;
                    LABEL_101:
                        value_32 = value_73;
                        if ((uint32)text_38 == 2)
                            value_32 = value_74;
                        AT(uint16, value_31, 52) = value_32;
                        if (!strncasecmp(text_9, "http://", 7u) ||
                            (value_33 = strncasecmp(text_9, "https://", 8u), value_34 = 4, !value_33)) {
                            value_35 = strcspn(text_9, "?#");
                            value_36 = value_35;
                            if (value_35 < 5) {
                                if (value_35 == 4)
                                    goto LABEL_117;
                            } else {
                                if (!strncasecmp(&text_9[value_35 - 5], ".m3u8", 5u)) {
                                LABEL_120:
                                    value_34 = 1;
                                    goto LABEL_158;
                                }
                            LABEL_117:
                                text_15 = &text_9[value_36 - 4];
                                if (!strncasecmp(text_15, ".m3u", 4u))
                                    goto LABEL_120;
                                if (!strncasecmp(text_15, ".mpd", 4u)) {
                                    value_34 = 3;
                                    goto LABEL_158;
                                }
                            }
                            value_34 = 2;
                        }
                    LABEL_158:
                        AT(uint8, value_31, 54) = value_34;
                        value_46 = strncasecmp(text_9, "https:", 6u);
                        pointer_16 = s;
                        LOW32(text_38) = 0;
                        AT(uint8, value_31, 55) = value_46 == 0;
                        value_47 = (uint32)pointer_16[37376];
                        pointer_16[37376] = value_47 + 1;
                        value_48 = value_75;
                        *(uint64 *)&pointer_16[2 * value_47 + 33280] = text_9;
                        value_73 = value_48;
                    LABEL_159:
                        value_16 = value_76;
                        pointer_9 = (FILE *)value_77;
                        current_tv_channel_list_stamp_v1003 = current_tv_channel_list_stamp_v1003_4;
                        value_17 = (uint64)text_39;
                        goto LABEL_63;
                    }
                LABEL_36:
                    ++value_69;
                    value_9 = value_16 + n + 1;
                    goto LABEL_37;
                }
                value_9 = value_76;
            }
        LABEL_37:
            value_10 = value_68 + 1;
            if (value_68 + 1 == value_72) {
                value_3 = value_69;
                goto LABEL_170;
            }
        }
    }
    text_5 = text_40;
    if ((int)value_71 > 0) {
    LABEL_171:
        text_21 = 0;
        do
            free_thunk(base[(uint64)text_21++]);
        while (text_5 != text_21);
    }
LABEL_173:
    current_tv_channel_table_v1003 = tv_channel_table_v1003;
    if (!tv_channel_table_v1003)
        goto LABEL_260;
    if (!tv_channel_list_stamp_v1003) {
        memset(tv_channel_table_v1003, 0, 0x800u);
        current_tv_channel_table_v1003[18688] = 0x100000000LL;
        *(uint32 *)((char *)0x24808LL + (uint64)current_tv_channel_table_v1003) = 0;
    }
    if ((SDWORD1(tv_current_entry_info_v1003) & 0x80000000) == 0) {
        value_51 = tv_position_ms_v1003 / 1000;
        if (tv_video_stream_v1003 && AT(uint32, tv_video_stream_v1003, 28))
            value_52 = AT(uint64, tv_video_stream_v1003, 144) / 1000000LL;
        else
            value_52 = 0;
        value_53 = SDWORD1(tv_current_entry_info_v1003) - (int64)tv_first_entry_index_v1003;
        if ((int)value_51 < 15 || value_52 && ((tv_position_ms_v1003 / 1000) & 0x7FFFFFFF) > value_52 - 60)
            LOW32(value_51) = 0;
        if ((uint32)value_51 != *(uint32 *)(tv_resume_positions_v1003 + 4 * value_53)) {
            *(uint32 *)(tv_resume_positions_v1003 + 4 * value_53) = value_51;
            is_tv_playback_stopped_v1003 = 1;
            goto LABEL_189;
        }
    }
    if (is_tv_playback_stopped_v1003)
    LABEL_189:
        save_movie_resume_positions_db220();
    tv_entry_change_state_v1003 = 0;
    s = current_tv_channel_table_v1003;
    tv_first_entry_index_v1003 = *((uint32 *)current_tv_channel_table_v1003 + 37376);
    tv_current_entry_info_v1003 = television_block_ab6bf0;
    current_tv_entry_paths_v1003 = tv_entry_paths_v1003;
    if (tv_entry_paths_v1003) {
        current_tv_resume_positions_v1003 = tv_resume_positions_v1003;
    } else {
        current_tv_entry_paths_v1003 = (char *)malloc_thunk(100000);
        tv_entry_paths_v1003 = current_tv_entry_paths_v1003;
        current_tv_resume_positions_v1003 = malloc_thunk(2000);
        tv_resume_positions_v1003 = current_tv_resume_positions_v1003;
        if (!current_tv_entry_paths_v1003)
            goto LABEL_247;
    }
    if (current_tv_resume_positions_v1003) {
        malloc_thunk_2 = (char *)malloc_thunk(51200);
        list_movie_folder_2 =
            list_movie_folder_dafd0("/data/leonida/mods/tv/movies", &byte_a816a4, 0, current_tv_entry_paths_v1003, 0, 500);
        value_77 = value_3;
        if (malloc_thunk_2) {
            list_movie_folder_3 = list_movie_folder_dafd0("/data/leonida/mods/tv/movies", &byte_a816a4, 1, malloc_thunk_2, 0, 256);
            LOW32(value_75) = list_movie_folder_3;
            if ((int)list_movie_folder_3 > 0 && list_movie_folder_2 < 500) {
                value_54 = 1;
                text_40 = malloc_thunk_2;
                stream = (FILE *)list_movie_folder_3;
                while (1) {
                    snprintf(filename, 0x200u, "%s/%s", "/data/leonida/mods/tv/movies", malloc_thunk_2);
                    snprintf((char *)&vector_1, 0x50u, "%s/", malloc_thunk_2);
                    list_movie_folder_4 =
                        list_movie_folder_dafd0(filename, &vector_1, 0, tv_entry_paths_v1003, (uint32)list_movie_folder_2, 500);
                    if (value_54 >= (uint64)stream)
                        break;
                    ++value_54;
                    malloc_thunk_2 += 200;
                    list_movie_folder_2 = list_movie_folder_4;
                    if (list_movie_folder_4 >= 500) {
                        LOW32(value_72) = list_movie_folder_4;
                        goto LABEL_206;
                    }
                }
                LOW32(value_72) = list_movie_folder_4;
            LABEL_206:
                text_22 = (char *)s;
                malloc_thunk_2 = text_40;
                goto LABEL_207;
            }
            LOW32(value_72) = list_movie_folder_2;
        } else {
            LOW32(value_72) = list_movie_folder_2;
            LOW32(value_75) = 0;
        }
        text_22 = (char *)s;
    LABEL_207:
        free_thunk(malloc_thunk_2);
        LOW32(current_tv_channel_list_stamp_v1003_4) = 2048 - *((uint32 *)text_22 + 37376);
        current_tv_channel_list_stamp_v1003_3 = current_tv_channel_list_stamp_v1003_4;
        if ((uint32)value_72 < (uint32)current_tv_channel_list_stamp_v1003_4)
            current_tv_channel_list_stamp_v1003_3 = value_72;
        LOW32(text_39) = (uint32)value_72 > (uint32)current_tv_channel_list_stamp_v1003_4;
        LOW32(value_70) = current_tv_channel_list_stamp_v1003_3;
        if (current_tv_channel_list_stamp_v1003_3 > 0) {
            current_tv_entry_paths_v1003_2 = (FILE *)tv_entry_paths_v1003;
            value_73 = (int64)(text_22 + 2048);
            value_76 = (uint32)value_70;
            text_38 = text_22 + 32;
            text_23 = 0;
            do {
                value_56 = *((uint32 *)text_22 + 37376);
                stream = current_tv_entry_paths_v1003_2;
                text_40 = text_23;
                text_26 = (char *)current_tv_entry_paths_v1003_2 + 200 * (uint64)text_23;
                text_27 = strchr(text_26, 47);
                text_28 = text_27 + 1;
                text_29 = text_27;
                if (!text_27)
                    text_28 = text_26;
                text_30 = strrchr(text_28, 46);
                if (text_29) {
                    snprintf((char *)base, 0x50u, "%.*s/", (uint32)text_29 - (uint32)text_26, text_26);
                    stream = (FILE *)tv_entry_paths_v1003;
                } else {
                    strcpy((char *)base, "My videos");
                }
                value_57 = value_73 + (value_56 << 6);
                AT(uint128, value_57, 32) = 0u;
                AT(uint128, value_57, 48) = 0u;
                *(uint128 *)value_57 = 0u;
                AT(uint128, value_57, 16) = 0u;
                copy_clean_utf8_name(value_57, 0x34u, text_28, text_30 - text_28);
                if (!*(uint8 *)value_57) {
                    value_58 = strlen(text_28);
                    copy_clean_utf8_name(value_57, 0x34u, text_28, value_58);
                }
                value_59 = strlen((char *)base);
                if (copy_clean_utf8_name(nptr, 0x20u, base, value_59)) {
                    text_22 = (char *)s;
                    value_60 = *((uint32 *)s + 37377);
                    if (value_60 < 2) {
                    LABEL_211:
                        strcpy(&text_22[32 * value_60], nptr);
                        LOW32(k) = *((uint32 *)text_22 + 37377);
                        *((uint32 *)text_22 + 37377) = k + 1;
                    } else {
                        text_31 = text_38;
                        for (k = 1; k != value_60; ++k) {
                            if (!strcmp(text_31, nptr)) {
                                text_22 = (char *)s;
                                goto LABEL_212;
                            }
                            text_31 += 32;
                        }
                        text_22 = (char *)s;
                        if ((uint32)value_60 <= 0x3F)
                            goto LABEL_211;
                        LOW16(k) = 0;
                    }
                } else {
                    text_22 = (char *)s;
                    LOW16(k) = 0;
                }
            LABEL_212:
                AT(uint16, value_57, 52) = k;
                AT(uint8, value_57, 54) = 5;
                value_55 = *((uint32 *)text_22 + 37376);
                *((uint32 *)text_22 + 37376) = value_55 + 1;
                *(uint64 *)&text_22[8 * value_55 + 133120] = text_26;
                text_24 = text_40;
                *(uint32 *)(tv_resume_positions_v1003 + 4LL * (uint64)text_40) = 0;
                text_25 = text_24;
                current_tv_entry_paths_v1003_2 = stream;
                text_23 = text_25 + 1;
            } while (text_23 != (char *)value_76);
        }
        LOW32(tv_current_entry_info_v1003) = value_70;
        *(uint32 *)((char *)0x24808LL + (uint64)text_22) |= (uint32)text_39;
        snprintf((char *)base, 0x200u, "%s/.resume", "/data/leonida/mods/tv/movies");
        pointer_18 = (FILE *)fopen((char *)base, "r");
        if (pointer_18) {
            pointer_19 = pointer_18;
            if (fgets(nptr, 232, pointer_18)) {
                stream = pointer_19;
                do {
                    text_32 = strchr(nptr, 9);
                    if (text_32) {
                        text_33 = text_32;
                        text_32[strcspn(text_32, "\r\n")] = 0;
                        current_tv_current_entry_info_v1003 = (uint32)tv_current_entry_info_v1003;
                        if ((uint32)tv_current_entry_info_v1003) {
                            current_tv_entry_paths_v1003_3 = tv_entry_paths_v1003;
                            text_34 = text_33 + 1;
                            value_61 = 0;
                            while (strcmp(current_tv_entry_paths_v1003_3, text_34)) {
                                ++value_61;
                                current_tv_entry_paths_v1003_3 += 200;
                                if (current_tv_current_entry_info_v1003 == value_61)
                                    goto LABEL_232;
                            }
                            if ((int)value_61 >= 0)
                                *(uint32 *)(tv_resume_positions_v1003 + 4 * value_61) = atoi(nptr);
                        }
                    }
                LABEL_232:
                    pointer_19 = stream;
                } while (fgets(nptr, 232, stream));
            }
            fclose(pointer_19);
        }
        text = &byte_a816a4;
        if ((uint32)value_70 == 500)
            text = ", CUT";
        if ((uint32)value_72 > (uint32)current_tv_channel_list_stamp_v1003_4)
            text = ", CUT";
        log_tv_message_947f0("movies: %d files in %s and %d folders%s", (uint32)value_70, "/data/leonida/mods/tv/movies", (uint32)value_75,
                             text);
        value_3 = value_77;
    }
LABEL_247:
    current_tv_channel_table_v1003_2 = (char *)tv_channel_table_v1003;
    if (tv_channel_table_v1003 && *((uint32 *)tv_channel_table_v1003 + 37376) && tv_channel_mark_address_v1003) {
        value_77 = value_3;
        value_62 = tv_channel_mark_address_v1003 + 0x2000;
        value_63 = 2048;
        current_tv_channel_table_v1003_3 = (char *)tv_channel_table_v1003;
        do {
            value_64 = 4096 - (value_62 & 0xFFF);
            if (value_64 >= value_63)
                value_64 = value_63;
            if (is_direct_memory_access_enabled_v1003) {
                if ((uint32)copy_game_memory_direct_944a0((void *)value_62, (uint32)current_tv_channel_table_v1003_3, value_64, 1))
                    goto LABEL_259;
            } else if ((uint32)write_game_memory_83b50((void *)game_process_pid_v1003, value_62, current_tv_channel_table_v1003_3,
                                                       value_64)) {
                goto LABEL_259;
            }
            value_62 += value_64;
            current_tv_channel_table_v1003_3 += value_64;
            value_63 -= value_64;
        } while (value_63);
        amount_1 = *((float *)current_tv_channel_table_v1003_2 + 37376);
        value_65 = LOW32(amount_1) << 6;
        if (tv_channel_mark_address_v1003 == 0 || LOW32(amount_1) << 6 >= 0x12D801u) {
        LABEL_259:
            value_3 = value_77;
            goto LABEL_260;
        }
        if (value_65) {
            text_36 = (int64)(current_tv_channel_table_v1003_2 + 2048);
            value_66 = tv_channel_mark_address_v1003 + 10240;
            do {
                value_67 = 4096 - (value_66 & 0xFFF);
                if (value_67 >= value_65)
                    value_67 = value_65;
                if (is_direct_memory_access_enabled_v1003) {
                    if ((uint32)copy_game_memory_direct_944a0((void *)value_66, text_36, value_67, 1))
                        goto LABEL_259;
                } else if ((uint32)write_game_memory_83b50((void *)game_process_pid_v1003, value_66, text_36, value_67)) {
                    goto LABEL_259;
                }
                value_66 += value_67;
                text_36 += value_67;
                value_65 -= value_67;
            } while (value_65);
            amount_1 = *((float *)current_tv_channel_table_v1003_2 + 37376);
        }
        ymmword_367A4DC.m256_f32[7] = amount_1;
        value_3 = value_77;
        *(uint64 *)ymmword_367A4FC.m256_f32 = AT(uint64, current_tv_channel_table_v1003_2, 149508);
    }
LABEL_260:
    ++LOW32(ymmword_367A4DC.m256_f32[6]);
    publish_tv_status();
    text_35 = ", CUT";
    if (!LOW32(ymmword_367A4FC.m256_f32[1]))
        text_35 = &byte_a816a4;
    LOW32(result) = log_tv_message_947f0("list: %ld playlist file(s), %u entries, %u groups%s", value_3, LOW32(ymmword_367A4DC.m256_f32[7]),
                                         LOW32(ymmword_367A4FC.m256_f32[0]), text_35);
    return result;
}

// Writes one channel's name into the menu's memory in the game.
int64 write_channel_name_to_game(int arg_1) {
    int64 result, value_3;
    uint32 value_1, value_2, value_4;
    char *text;

    result = (int64)tv_channel_table_v1003;
    if (tv_channel_table_v1003 != 0 && arg_1 >= 0 && (uint32)arg_1 < *((uint32 *)tv_channel_table_v1003 + 37376)) {
        value_1 = (arg_1 << 6) + 10294;
        if (tv_channel_mark_address_v1003 != 0 && value_1 >= 0x1000 && (uint32)((arg_1 << 6) + 10296) < 0x130001 &&
            (arg_1 << 6) + 10296 >= value_1) {
            value_2 = 2;
            text = (char *)tv_channel_table_v1003 + 64 * (uint64)(uint32)arg_1 + 2102;
            value_3 = value_1 + tv_channel_mark_address_v1003;
            do {
                value_4 = 4096 - (value_3 & 0xFFF);
                if (value_4 >= value_2)
                    value_4 = value_2;
                if (is_direct_memory_access_enabled_v1003) {
                    result = copy_game_memory_direct_944a0((void *)value_3, (uint32)text, value_4, 1);
                    if ((uint32)result)
                        return result;
                } else {
                    result = write_game_memory_83b50((void *)game_process_pid_v1003, value_3, text, value_4);
                    if ((uint32)result)
                        return result;
                }
                result = value_4;
                value_3 += value_4;
                text += value_4;
                value_2 -= value_4;
            } while (value_2);
        }
    }
    return result;
}

// Allocates a stream and starts its download and decode threads.
uint64 *start_tv_stream(const char *text_1, int arg_1, int arg_2) {
    uint64 value_1;
    Vec128 vector_1;
    Vec256 vector_2, vector_3, vector_4;
    char *text_2;
    char *text_3;
    void *malloc_thunk_2;
    void *malloc_thunk_3;
    void *malloc_thunk_4;
    void *malloc_thunk_5;
    char *text_4;
    uint8 attr[152];

    log_tv_message_947f0("diag: ts_start %dx%d", arg_1, arg_2);
    text_2 = (char *)calloc(1u, 0x1E1B8u);
    if (text_2) {
        text_3 = text_2;
        *(uint64 *)&attr[48] = malloc_thunk(0x400000u);
        *(uint64 *)((char *)0x120F0LL + (uint64)text_3) = *(uint64 *)&attr[48];
        *(uint64 *)&attr[32] = malloc_thunk(0x40000u);
        *((uint64 *)text_3 + 9262) = *(uint64 *)&attr[32];
        *(uint64 *)&attr[24] = malloc_thunk(0x80000u);
        *((uint64 *)text_3 + 9244) = *(uint64 *)&attr[24];
        *(uint64 *)&attr[16] = malloc_thunk(0x185B8u);
        *(int64 *)((char *)((int64 *)0x120E8LL) + (uint64)text_3) = *(uint64 *)&attr[16];
        *(uint64 *)&attr[40] = text_1;
        value_1 = (uint32)(arg_1 * arg_2) + (uint64)((uint32)(arg_1 * arg_2) >> 1);
        *(uint32 *)&attr[12] = arg_1;
        malloc_thunk_2 = malloc_thunk(value_1);
        *((uint64 *)text_3 + 9249) = malloc_thunk_2;
        malloc_thunk_3 = malloc_thunk(value_1);
        *(uint64 *)((char *)0x12120LL + (uint64)text_3) = malloc_thunk_3;
        *(uint32 *)&attr[8] = arg_2;
        malloc_thunk_4 = malloc_thunk(value_1);
        *((uint64 *)text_3 + 9255) = malloc_thunk_4;
        malloc_thunk_5 = malloc_thunk(value_1);
        vector_1 = (Vec128) * (uint64 *)&attr[16];
        text_4 = *(char **)&attr[40];
        *((uint64 *)text_3 + 9258) = malloc_thunk_5;
        *(Vec128 *)vector_2.m256i_i8 = v_punpcklqdq((Vec128)(uint64)malloc_thunk_2, (Vec128)(uint64)malloc_thunk_3);
        *(Vec128 *)&vector_2.m256i_u64[2] = v_punpcklqdq((Vec128)(uint64)malloc_thunk_4, (Vec128)(uint64)malloc_thunk_5);
        *(Vec128 *)vector_3.m256i_i8 = v_punpcklqdq((Vec128) * (uint64 *)&attr[48], (Vec128) * (uint64 *)&attr[32]);
        *(Vec128 *)&vector_3.m256i_u64[2] = v_punpcklqdq((Vec128) * (uint64 *)&attr[24], vector_1);
        *(uint128 *)vector_4.m256i_i8 = 0u;
        vector_4.m256i_i64[2] = 0;
        vector_4.m256i_i64[3] = 0;
        *(Vec256 *)&attr[48] = v256_packssdw(v256_pcmpeqq(vector_3, vector_4), v256_pcmpeqq(vector_2, vector_4));
        snprintf(text_3 + 41184, 0x2000u, "%s", text_4);
        *((uint32 *)text_3 + 12) = *(uint32 *)&attr[12];
        *((uint32 *)text_3 + 13) = *(uint32 *)&attr[8];
        *((uint32 *)text_3 + 40) = -1;
        pthread_attr_init(attr);
        pthread_attr_setstacksize(attr, 0x100000u);
        if (v256_testpsz(*(Vec256 *)&attr[48], *(Vec256 *)&attr[48]) &&
            !pthread_create(text_3, attr, (void *(*)(void *))tv_fetch_thread, text_3)) {
            if (!pthread_create(text_3 + 8, attr, (void *(*)(void *))tv_decode_thread, text_3)) {
                pthread_attr_destroy(attr);
                log_tv_message_947f0("diag: ts_start threads %d", 1);
                return text_3;
            }
            *((uint32 *)text_3 + 4) = 1;
            pthread_join(*(void **)text_3, 0);
        }
        pthread_attr_destroy(attr);
        log_tv_message_947f0("diag: ts_start threads %d", 0);
        free_tv_stream((void **)text_3);
    }
    return 0;
}

extern Vec256 ymmword_367A618;
extern Vec256 ymmword_367A55C;

// Writes the TV status block to the game when it changed.
void publish_tv_status(void) {
    int64 value_1;
    uint32 value_2, value_3;
    Vec256 *current_tv_status_block_a_v1003;

    if (tv_publish_state_v1003) {
        current_tv_status_block_a_v1003 = &tv_status_block_a_v1003;
        if (memcmp(&tv_status_block_a_v1003, &tv_published_block_a_v1003, 0xBCu)) {
            if (tv_channel_mark_address_v1003) {
                value_1 = tv_channel_mark_address_v1003 + 4096;
                value_2 = 188;
                do {
                    value_3 = 4096 - (value_1 & 0xFFF);
                    if (value_3 >= value_2)
                        value_3 = value_2;
                    if (is_direct_memory_access_enabled_v1003) {
                        if ((uint32)copy_game_memory_direct_944a0((void *)value_1, (uint32)current_tv_status_block_a_v1003, value_3, 1))
                            return;
                    } else if ((uint32)write_game_memory_83b50((void *)game_process_pid_v1003, value_1, current_tv_status_block_a_v1003,
                                                               value_3)) {
                        return;
                    }
                    value_1 += value_3;
                    current_tv_status_block_a_v1003 = (Vec256 *)((char *)current_tv_status_block_a_v1003 + value_3);
                    value_2 -= value_3;
                } while (value_2);
                *(uint128 *)&ymmword_367A618.m256_f32[7] = *(uint128 *)&ymmword_367A55C.m256_f32[7];
                data_367a644 = data_367a588;
                tv_published_block_e_v1003 = tv_status_block_e_v1003;
                television_block_367a5f8 = tv_status_block_d_v1003;
                tv_published_block_c_v1003 = tv_status_block_c_v1003;
                tv_published_block_b_v1003 = tv_status_block_b_v1003;
                tv_published_block_a_v1003 = tv_status_block_a_v1003;
            }
        }
    }
}

// Frees the buffers of a TV stream.
void free_tv_stream(void **pointer_1) {
    free_thunk(pointer_1[9249]);
    free_thunk(*(uint64 *)((char *)0x12120LL + (uint64)pointer_1));
    free_thunk(pointer_1[9255]);
    free_thunk(pointer_1[9258]);
    free_thunk(*(uint64 *)((char *)0x120F0LL + (uint64)pointer_1));
    free_thunk(pointer_1[9262]);
    free_thunk(pointer_1[9244]);
    free_thunk(*(int64 *)((char *)((int64 *)0x120E8LL) + (uint64)pointer_1));
    free_thunk(*(uint64 *)((char *)0x12180LL + (uint64)pointer_1));
    free_thunk(pointer_1[9267]);
    free_thunk(pointer_1[9268]);
    free_thunk(pointer_1);
}

// Compares two names through pointers for sorting.
int64 compare_channel_names(uint64 *pointer_1, uint64 *pointer_2) {
    return strcmp(*pointer_1, *pointer_2);
}

// Trims a text and copies it as valid UTF-8 into a fixed buffer.
int64 copy_clean_utf8_name(int64 arg_1, uint64 arg_2, int64 arg_3, int64 arg_4) {
    int64 value_1, value_3, value_9, value_12, value_13, value_15;
    uint64 value_2, value_5, value_7, value_14, value_16;
    int value_4;
    bool value_6, value_8;
    char value_10, value_11;

    value_1 = 0;
    if (arg_4) {
        while (*(uint8 *)(arg_3 + arg_4 - 1) < 0x21u) {
            if (!--arg_4)
                goto LABEL_48;
        }
        value_1 = 0;
        value_2 = 0;
        while (AT(uint8, arg_3, value_2) <= 0x20u) {
            if (arg_4 == ++value_2)
                goto LABEL_48;
        }
        if (value_2 < arg_4) {
            value_3 = 0;
            value_15 = arg_1;
            value_16 = arg_2;
            while (1) {
                value_4 = AT(uint8, arg_3, value_2);
                value_5 = arg_3 + value_2;
                if ((value_4 & 0x80u) == 0) {
                    value_6 = value_2 < arg_4;
                    value_7 = 1;
                LABEL_16:
                    value_8 = value_6;
                    goto LABEL_17;
                }
                if ((uint8)(value_4 + 62) >= 0x1Eu) {
                    if ((value_4 & 0xF0) == 0xE0) {
                        value_7 = 3;
                        value_10 = 1;
                        value_11 = 0;
                    } else {
                        value_10 = 0;
                        if ((uint8)(value_4 + 16) > 4u) {
                            value_7 = 0;
                            value_8 = 0;
                            goto LABEL_17;
                        }
                        value_7 = 4;
                        value_11 = 1;
                    }
                } else {
                    value_7 = 2;
                    value_10 = 0;
                    value_11 = 0;
                }
                if (value_7 + value_2 <= arg_4) {
                    value_14 = 2;
                    do {
                        value_8 = *(uint8 *)(value_5 + value_14 - 1) < 0xC0;
                        if (*(char *)(value_5 + value_14 - 1) >= -64)
                            break;
                        value_6 = value_14++ < value_7;
                    } while (value_6);
                } else {
                    value_8 = 0;
                }
                if ((value_8 & (uint8)value_10) != 0) {
                    value_7 = 3;
                    if (value_4 == 237) {
                        value_6 = AT(uint8, value_5, 1) < 0xA0u;
                        goto LABEL_16;
                    }
                    value_8 = 1;
                    if (value_4 == 224)
                        value_8 = AT(uint8, value_5, 1) >= 0xA0u;
                } else if ((value_8 & (uint8)value_11) == 1) {
                    value_7 = 4;
                    if (value_4 == 244) {
                        value_6 = AT(uint8, value_5, 1) < 0x90u;
                        goto LABEL_16;
                    }
                    value_8 = 1;
                    if (value_4 == 240)
                        value_8 = AT(uint8, value_5, 1) >= 0x90u;
                }
            LABEL_17:
                value_9 = 1;
                if (value_8)
                    value_9 = value_7;
                value_1 = value_9 + value_3;
                if (value_9 + value_3 >= arg_2) {
                    value_1 = value_3;
                    goto LABEL_48;
                }
                if (value_8) {
                    if (value_4 != 127 && (uint8)value_4 >= 0x20u) {
                        value_12 = arg_3;
                        value_13 = arg_4;
                        memcpy((void *)(arg_1 + value_3), (void *)(arg_3 + value_2), value_7);
                        arg_2 = value_16;
                        arg_1 = value_15;
                        arg_3 = value_12;
                        arg_4 = value_13;
                        goto LABEL_13;
                    }
                    AT(uint8, arg_1, value_3) = 32;
                } else {
                    AT(uint8, arg_1, value_3) = 63;
                }
                value_1 = value_3 + 1;
            LABEL_13:
                value_2 += value_9;
                value_3 = value_1;
                if (value_2 >= arg_4)
                    goto LABEL_48;
            }
        }
        value_1 = 0;
    }
LABEL_48:
    AT(uint8, arg_1, value_1) = 0;
    return value_1;
}

// Lists and sorts folders or video files of one directory.
int64 list_movie_folder_dafd0(const char *text, const char *text_1, int arg_1, int64 arg_2, int arg_3, int arg_4) {
    uint64 value_1, value_3, value_7;
    char value_2, value_5, value_6;
    int64 value_4, value_8;
    int value_9, value_11;
    int value_10, value_12;
    void *pointer_1;
    void *pointer_2;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text_8;
    char needle[8];
    void *pointer_3;

    value_8 = arg_2;
    pointer_1 = opendir(text);
    if (pointer_1) {
        pointer_2 = pointer_1;
        value_11 = arg_3;
        if (arg_3 < arg_4) {
            arg_3 = value_11;
            value_10 = arg_4;
            value_12 = arg_1;
            pointer_3 = pointer_1;
            value_7 = ((uint8)(arg_1 == 0) << 6) + 64LL;
            do {
                text_2 = (char *)readdir(pointer_2);
                if (!text_2)
                    break;
                text_3 = text_2;
                if (arg_1 == (text_2[6] == 4)) {
                    value_9 = arg_3;
                    text_4 = text_2 + 8;
                    value_1 = strlen(text_2 + 8);
                    text_5 = strrchr(text_3 + 8, 46);
                    if (value_1) {
                        value_2 = *text_4;
                        if (*text_4 != 46 && value_1 < value_7) {
                            if (value_12)
                                goto LABEL_12;
                            text_8 = text_5;
                            if (text_5) {
                                value_3 = strlen(text_5);
                                if (value_3 - 6 >= 0xFFFFFFFFFFFFFFFDLL) {
                                    value_4 = 0;
                                    do {
                                        value_5 = text_8[value_4];
                                        value_6 = value_5 + 32;
                                        if ((uint8)(value_5 - 65) >= 0x1Au)
                                            value_6 = text_8[value_4];
                                        needle[value_4++] = value_6;
                                    } while (value_3 + 1 != value_4);
                                    *(uint16 *)&needle[value_3] = 46;
                                    if (strstr(".mp4.m4v.mov.mkv.webm.avi.ts.m2ts.mts.", needle)) {
                                    LABEL_12:
                                        if (!value_2) {
                                        LABEL_17:
                                            text_7 = text_4;
                                            arg_3 = value_9 + 1;
                                            snprintf((char *)(value_8 + 200LL * value_9), 0xC8u, "%s%s", text_1, text_7);
                                            arg_4 = value_10;
                                            arg_1 = value_12;
                                            pointer_2 = pointer_3;
                                            continue;
                                        }
                                        text_6 = text_3 + 9;
                                        while ((uint8)value_2 >= 0x20u && !memchr("\"/\\:*?<>|", value_2, 0xAu)) {
                                            value_2 = *text_6++;
                                            if (!value_2)
                                                goto LABEL_17;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    arg_4 = value_10;
                    arg_1 = value_12;
                    pointer_2 = pointer_3;
                    arg_3 = value_9;
                }
            } while (arg_3 < arg_4);
        }
        closedir(pointer_2);
        qsort((void *)(200LL * value_11 + value_8), arg_3 - value_11, 0xC8u, compare_movie_names);
    }
    return (uint32)arg_3;
}

// Writes the resume position of each movie to the .resume file.
int save_movie_resume_positions_db220(void) {
    uint32 current_tv_current_entry_info_v1003;
    int64 current_tv_resume_positions_v1003, value_1;
    uint64 value_2;
    int value_3;
    void *pointer_1;
    void *pointer_2;
    char filename[528];
    char s[560];

    snprintf(s, 0x200u, "%s/.resume", "/data/leonida/mods/tv/movies");
    snprintf(filename, 0x208u, "%s.tmp", s);
    pointer_1 = fopen(filename, "w");
    if (pointer_1) {
        pointer_2 = pointer_1;
        current_tv_current_entry_info_v1003 = tv_current_entry_info_v1003;
        if ((uint32)tv_current_entry_info_v1003) {
            current_tv_resume_positions_v1003 = tv_resume_positions_v1003;
            value_1 = 0;
            value_2 = 0;
            do {
                value_3 = *(uint32 *)(current_tv_resume_positions_v1003 + 4 * value_2);
                if (value_3 > 0) {
                    fprintf(pointer_2, "%d\t%s\n", value_3, &tv_entry_paths_v1003[value_1]);
                    current_tv_resume_positions_v1003 = tv_resume_positions_v1003;
                    current_tv_current_entry_info_v1003 = tv_current_entry_info_v1003;
                }
                ++value_2;
                value_1 += 200;
            } while (value_2 < current_tv_current_entry_info_v1003);
        }
        LOW32(pointer_1) = fclose(pointer_2);
        if (!(uint32)pointer_1)
            LOW32(pointer_1) = rename(filename, s);
        is_tv_playback_stopped_v1003 = 0;
    }
    return (int)pointer_1;
}

// Thunk to strcmp used to sort movie entries.
int compare_movie_names(const char *a, const char *b) {
    return strcmp(a, b);
}

extern Vec256 ymmword_4DF0B58;
extern Vec256 ymmword_367A4FC;
extern Vec256 ymmword_367A4DC;
extern Vec256 ymmword_367A53C;
extern Vec256 ymmword_367A51C;

// Saves the last position, starts the chosen movie from its resume point and logs it.
int play_movie(int arg_1, int64 arg_2, int arg_3, int64 arg_4) {
    int64 value_1, value_2, value_3, current_tv_video_stream_v1003, value_4;
    char value_5;
    void **current_tv_video_decoder_v1003;

    if ((SDWORD1(tv_current_entry_info_v1003) & 0x80000000) == 0) {
        value_1 = tv_position_ms_v1003 / 1000;
        if (tv_video_stream_v1003 && AT(uint32, tv_video_stream_v1003, 28))
            value_2 = AT(uint64, tv_video_stream_v1003, 144) / 1000000LL;
        else
            value_2 = 0;
        value_3 = SDWORD1(tv_current_entry_info_v1003) - (int64)tv_first_entry_index_v1003;
        if ((int)value_1 < 15 || value_2 && ((tv_position_ms_v1003 / 1000) & 0x7FFFFFFF) > value_2 - 60)
            LOW32(value_1) = 0;
        if ((uint32)value_1 != *(uint32 *)(tv_resume_positions_v1003 + 4 * value_3)) {
            *(uint32 *)(tv_resume_positions_v1003 + 4 * value_3) = value_1;
            is_tv_playback_stopped_v1003 = 1;
            goto LABEL_14;
        }
    }
    if (is_tv_playback_stopped_v1003)
    LABEL_14:
        save_movie_resume_positions_db220();
    current_tv_video_stream_v1003 = tv_video_stream_v1003;
    if (tv_video_stream_v1003) {
        value_4 = arg_4;
        AT(uint32, tv_video_stream_v1003, 16) = 1;
        if (AT(uint32, current_tv_video_stream_v1003, 160) >= 0 && *(uint64 *)&ymmword_4DF0B58.m256_f32[4] != 0)
            (*(void (**)(void))&ymmword_4DF0B58.m256_f32[4])();
        tv_video_stream_v1003 = 0;
        current_tv_video_decoder_v1003 = (void **)tv_video_decoder_v1003;
        if (tv_video_decoder_v1003) {
            pthread_join(*(void **)tv_video_decoder_v1003, 0);
            pthread_join(current_tv_video_decoder_v1003[1], 0);
            free_tv_stream(current_tv_video_decoder_v1003);
        }
        arg_4 = value_4;
        tv_video_decoder_v1003 = current_tv_video_stream_v1003;
    }
    LOW32(ymmword_367A4FC.m256_f32[2]) = arg_1;
    ++LOW32(ymmword_367A51C.m256_f32[0]);
    LOW32(tv_playback_flags_v1003) = 0;
    has_tv_entry_started_v1003 = 0;
    television_long_367a6a8 = arg_4;
    DWORD1(tv_current_entry_info_v1003) = arg_1;
    tv_play_requested_at_v1003 = arg_4;
    tv_position_ms_v1003 = arg_2 & ~(arg_2 >> 63);
    tv_requested_start_ms_v1003 = arg_2 & ~(arg_2 >> 63);
    *(uint64 *)((char *)&tv_current_entry_info_v1003 + 12) = 1;
    HIGH32(tv_entry_change_state_v1003) = 0;
    if (!arg_3) {
        LOW32(ymmword_367A4DC.m256_f32[3]) = 3;
        LOW8(ymmword_367A53C.m256_f32[7]) = 0;
        *(uint64 *)&ymmword_367A53C.m256_f32[4] = 0;
        *(uint64 *)&ymmword_367A51C.m256_f32[5] = 0;
        *(uint128 *)&ymmword_367A51C.m256_f32[1] = 0u;
    }
    return log_tv_message_947f0("movies: %d \"%s\" from %d s", value_5);
}

// Sets the stop flags of a stream.
void *request_stream_stop_db590(uint32 *pointer_1) {
    void *result;

    result = 0;
    pointer_1[5] = 1;
    pointer_1[18496] = 1;
    return result;
}

// Thread that opens a movie file and runs the decoder on it.
void *play_movie_file_thread(void *pointer_1) {
    int value_1;
    int64 value_2;
    char *text_1;
    char *text;
    char s[512];
    uint64 buffer_1[14];

    text_1 = &((char *)0x1E1C8LL)[(uint64)pointer_1];
    snprintf(s, 0x200u, "%s/%s", "/data/leonida/mods/tv/movies", &((char *)0x1E1C8LL)[(uint64)pointer_1]);
    value_1 = open(s, 0);
    *((uint32 *)pointer_1 + 30830) = value_1;
    if (value_1 < 0) {
        *((uint32 *)pointer_1 + 9) = 4;
        log_tv_message_947f0("movies: %s: cannot open", text_1);
    } else {
        buffer_1[0] = pointer_1;
        buffer_1[1] = read_movie_file_db700;
        buffer_1[2] = is_stream_stop_requested;
        buffer_1[3] = on_stream_format_known;
        buffer_1[4] = get_free_video_frame_db780;
        buffer_1[5] = commit_video_frame;
        buffer_1[6] = get_free_audio_space;
        buffer_1[7] = write_decoded_audio;
        buffer_1[8] = seek_movie_file_db8e0;
        buffer_1[9] = *((uint64 *)pointer_1 + 15416);
        buffer_1[10] = 0;
        *((uint32 *)pointer_1 + 9) = run_media_decoder(buffer_1, *((uint32 *)pointer_1 + 12), *((uint32 *)pointer_1 + 13));
        close(*((uint32 *)pointer_1 + 30830));
        value_2 = *((uint32 *)pointer_1 + 9);
        if ((uint32)value_2 && (uint32)value_2 != 6) {
            text = "-";
            if (*((uint32 *)pointer_1 + 7))
                text = (char *)pointer_1 + 76;
            log_tv_message_947f0("movies: %s: error %d (%s)", text_1, value_2, text);
        }
    }
    *((uint32 *)pointer_1 + 6) = 1;
    return 0;
}

extern Vec256 ymmword_4DF0B58;

// Thread that opens a channel address, reads HLS playlists and feeds the data buffers. Careful: this C does not
// know where the original gets xmm4_8, xmm5_8 from; the ELF uses the exact code.
void *tv_fetch_thread(char *text_1, double amount_1, double amount_2, double amount_3, vec_f4 vector_1_in, double amount_4, double amount_5,
                      vec_f4 vector_2_in) {
    Vec128 vector_1 = {.f4 = vector_1_in};
    Vec128 vector_2 = {.f4 = vector_2_in};
    uint32 value_1, value_13, value_17, value_21;
    int http_request, value_2, url_to_buffer, value_4, value_5, value_10, value_12, value_16, value_20, value_22, value_25;
    int64 value_3, value_6, value_7, value_9, i, value_11, value_14, value_18, value_23, value_24, value_26;
    char value_8;
    uint64 value_15, value_19;
    char *text_2;
    char *text_3;
    char *text;
    uint32 *pointer_1;
    char *p_src;
    char *text_4;
    uint32 *pointer_2;
    int128 wide_1; // rdx OVERLAPPED
    uint64 value_27;
    char *text_5;
    bool value_28;
    int value_29;
    uint32 *pointer_3;
    int64 value_30;
    int64 value_31;
    int64 value_32;
    uint32 *pointer_4;
    uint8 *pointer_5;
    uint64 value_33;
    char value_34;
    int strcmp_2;
    uint32 *pointer_6;
    int value_35;
    int64 value_36;
    uint32 value_37;
    uint32 value_38;
    void *pointer_7;
    uint32 *pointer_8;
    uint64 value_39;
    int64 value_40;
    uint64 value_41;
    uint64 value_42;
    uint32 value_43;
    int64 value_44;
    int64 value_45;
    int64 value_46;
    uint64 value_47;
    uint64 value_48;
    uint32 value_49;
    int64 value_50;
    int64 value_51;
    bool value_52;
    int value_53; // r14d OVERLAPPED
    int hls_playlist;
    uint32 *pointer_9;
    int128 wide_2; // rdx OVERLAPPED
    int64 value_54;
    void *pointer_10;
    int value_55;
    int value_56;
    uint64 value_57;
    double amount_6;
    double amount_7;
    uint64 value_58;
    bool value_59;
    int value_60;
    int value_61;
    double amount_8;
    double amount_9;
    int64 value_62;
    uint32 *pointer_11;
    int128 wide_3;
    int128 wide_4;
    uint64 value_63;
    int128 wide_5;
    int128 wide_6;
    int128 wide_7;
    int128 wide_8;
    int128 wide_9;
    int128 wide_10;
    int128 wide_11;
    int128 wide_12;
    int128 wide_13;
    int128 wide_14;
    Vec128 vector_3;
    int128 wide_15;
    int128 wide_16;
    int128 wide_17;
    Vec256 vector_4;
    int128 wide_18;
    int128 wide_19;
    int128 wide_20;
    int128 wide_21;
    Vec256 vector_5;
    int128 wide_22;
    int128 wide_23;
    int128 wide_24;
    int128 wide_25;
    Vec256 vector_6;
    int128 wide_26;
    int128 wide_27;
    int128 wide_28;
    int128 wide_29;
    Vec256 vector_7;
    int128 wide_30;
    int128 wide_31;
    int128 wide_32;
    int128 wide_33;
    Vec128 vector_8;
    Vec128 vector_9;
    Vec128 vector_10;
    Vec128 vector_11;
    Vec256 vector_12;
    int128 wide_34;
    int128 wide_35;
    int128 wide_36;
    int128 wide_37;
    Vec256 vector_13;
    int128 wide_38;
    int128 wide_39;
    int128 wide_40;
    int128 wide_41;
    Vec256 vector_14;
    int128 wide_42;
    int128 wide_43;
    Vec128 vector_15;
    int128 wide_44;
    Vec256 vector_16;
    int128 wide_45;
    int128 wide_46;
    int128 wide_47;
    int128 wide_48;
    uint128 wide_49;
    uint128 wide_50;
    uint128 wide_51;
    uint128 wide_52;
    uint128 wide_53;
    uint128 wide_54;
    int128 wide_55;
    int128 wide_56;
    Vec128 vector_17;
    uint128 wide_57;
    uint128 wide_58;
    int128 wide_59;
    int128 wide_60;
    int128 wide_61;
    int128 wide_62;
    int128 wide_63;
    int128 wide_64;
    Vec128 vector_18;
    int128 wide_65;
    int64 value_64;
    Vec128 vector_19;
    Vec128 vector_20;
    int64 value_65;
    int64 value_66;
    uint8 *pointer_12;
    Vec128 vector_21;
    Vec128 vector_22;
    Vec128 vector_23;
    int64 value_67;
    uint8 *pointer_13;
    BOOL value_68;
    uint32 *pointer_14;
    int value_69;
    int64 value_70;
    int value_71;
    uint32 *pointer_15;
    int value_72;
    int value_73;
    bool value_74;
    uint32 value_75;
    uint32 value_76;
    uint32 *pointer_16;
    uint32 *pointer_17;
    int64 value_77;
    uint64 value_78;
    char value_79;
    void *pointer_18;
    uint32 *pointer_19;
    char *text_6;
    int redirect_url;
    char *text_7;
    int *pointer_20;
    int value_80;
    char *text_8;
    int64 malloc_thunk_2;
    int64 malloc_thunk_3;
    int value_81;
    int64 value_82;
    uint32 *pointer_21;
    int url_to_buffer_2;
    int32 buffer_1[16];
    int64 src;
    uint64 value_83;
    int value_84;
    int value_85;
    int value_86;
    uint64 value_87;
    char *text_9;
    uint32 *pointer_22;
    char *text_10;
    int64 value_88;
    int64 value_89;
    char *s1;
    void *dest;
    uint32 *pointer_23;
    int value_90;
    int value_91;
    uint64 value_92;
    uint64 value_93;
    int64 value_94;
    int64 value_95;
    void *pointer_24;
    uint32 *pointer_25;

    // Never set in the original either: leftovers of the registers.
    value_9 = 0;
    amount_6 = 0;
    amount_7 = 0;
    amount_8 = 0;
    amount_9 = 0;
    text_2 = text_1;
    value_1 = 0;
    log_tv_message_947f0("diag: fetch thread up", amount_1, amount_2, amount_3, *(double *)vector_1.m128i_i64, amount_4, amount_5,
                         *(double *)vector_2.m128i_i64);
    http_request = open_http_request_d8090(text_2 + 160, text_2 + 41184, text_2 + 49376, &value_86, text_2 + 16);
    value_2 = value_86;
    url_to_buffer = http_request;
    log_tv_message_947f0("diag: first open %d http %d", http_request, value_86);
    if (url_to_buffer) {
        *((uint32 *)text_1 + 10) = value_2;
        goto LABEL_3;
    }
    text_10 = text_1 + 16;
    s1 = text_1 + 49376;
    while (1) {
        value_3 = *((uint64 *)text_1 + 9244);
        if (*((int *)text_1 + 40) < 0)
            break;
        value_4 = (*(int64(**)(uint64, int64, uint64)) & ymmword_4DF0B58.m256_f32[2])(*((uint32 *)text_1 + 40), value_1 + value_3,
                                                                                      value_1 ^ 0x7FFFF);
        ++*((uint32 *)text_1 + 42);
        value_5 = value_4;
        *((uint32 *)text_1 + 44) = value_4;
        if (value_4 > 0) {
            *((uint32 *)text_1 + 43) += value_4;
            value_1 += value_4;
            if (value_1 < 0x800)
                continue;
        }
        value_3 = *((uint64 *)text_1 + 9244);
        goto LABEL_10;
    }
    ++*((uint32 *)text_1 + 42);
    *((uint32 *)text_1 + 44) = -1;
    value_5 = -1;
LABEL_10:
    AT(uint8, value_3, value_1) = 0;
    value_6 = *((uint64 *)text_1 + 9244);
    if (*(uint16 *)value_6 == 0xBBEF)
        value_7 = 3LL * (AT(uint8, value_6, 2) == 0xBF);
    else
        value_7 = 0;
    text_3 = (char *)(value_7 + value_6 - 1);
    do
        value_8 = *++text_3;
    while ((uint8)(value_8 - 1) < 0x20u);
    text = "#EXTM3U";
    if (strncmp(text_3, "#EXTM3U", 7u)) {
        value_10 = -1;
        for (i = 0; i != 188; ++i) {
            value_11 = i + 564;
            if (i + 564 >= (uint64)value_1 || value_10 >= 0)
                break;
            if (AT(uint8, value_6, i) == 71 && *(uint8 *)(value_6 + i + 188) == 71 && *(uint8 *)(value_6 + i + 376) == 71 &&
                *(uint8 *)(value_6 + i + 564) == 71)
                value_10 = i;
        }
        if (value_10 < 0) {
            value_24 = *((uint32 *)text_2 + 40);
            *((uint32 *)text_2 + 40) = -1;
            if ((int)value_24 >= 0) {
                (*(void (**)(int64, char *, int64))&ymmword_4DF0B58.m256_f32[6])(value_24, "#EXTM3U", value_11);
                http_delete_connection_v1003(*((uint32 *)text_2 + 41));
                value_6 = *((uint64 *)text_2 + 9244);
            }
            text_4 = strstr((char *)value_6, "<MPD");
            value_25 = 3;
            if (text_4 || (value_25 = 4, value_1))
                *((uint32 *)text_2 + 11) = value_25;
            url_to_buffer = 3 * (value_1 != 0) + 1;
            goto LABEL_3;
        }
        *((uint32 *)text_2 + 11) = 2;
        if (value_1) {
            pointer_25 = *(uint32 **)((char *)0x120F0LL + (uint64)text_2);
            while (1) {
                value_12 = *((uint32 *)text_2 + 18495);
                value_13 = *((uint32 *)text_2 + 18494) - value_12 + 0x400000;
                if (value_1 < value_13)
                    value_13 = value_1;
                if (*((uint32 *)text_2 + 4))
                    break;
                if (*((uint32 *)text_2 + 18494) - *((uint32 *)text_2 + 18495) == -4194304) {
                    usleep(0x1388u);
                } else {
                    value_14 = value_12 & 0x3FFFFF;
                    text = (char *)value_6;
                    value_15 = (uint32)(0x400000 - value_14);
                    if (value_13 < (uint32)value_15)
                        value_15 = value_13;
                    memcpy((char *)pointer_25 + value_14, (void *)value_6, value_15);
                    *((uint32 *)text_2 + 18495) += value_15;
                    value_6 += value_15;
                    value_1 -= value_15;
                    if (!value_1)
                        goto LABEL_37;
                }
            }
        } else {
        LABEL_37:
            pointer_1 = text_2 + 160;
            if (*((int *)text_2 + 40) < 0) {
            LABEL_50:
                ++*((uint32 *)text_2 + 42);
                value_5 = -1;
                *((uint32 *)text_2 + 44) = -1;
            LABEL_57:
                value_23 = (uint32)*pointer_1;
                *pointer_1 = -1;
                if ((int)value_23 >= 0) {
                    (*(void (**)(int64, char *, int64))&ymmword_4DF0B58.m256_f32[6])(value_23, text, value_11);
                    http_delete_connection_v1003(*((uint32 *)text_2 + 41));
                }
                url_to_buffer = -100;
                if (!*((uint32 *)text_2 + 4))
                    url_to_buffer = 5 * (value_5 >= 0) + 1;
                goto LABEL_3;
            }
            p_src = (char *)&src;
        LABEL_39:
            text = (char *)&src;
            value_16 = (*(int64(**)(uint64, int64 *, int64)) & ymmword_4DF0B58.m256_f32[2])(*((uint32 *)text_2 + 40), &src, 0x4000);
            ++*((uint32 *)text_2 + 42);
            value_5 = value_16;
            *((uint32 *)text_2 + 44) = value_16;
            if (value_16 <= 0)
                goto LABEL_57;
            *((uint32 *)text_2 + 43) += value_16;
            value_17 = value_16;
            pointer_25 = *(uint32 **)((char *)0x120F0LL + (uint64)text_2);
            while (1) {
                value_20 = *((uint32 *)text_2 + 18495);
                value_21 = *((uint32 *)text_2 + 18494) - value_20 + 0x400000;
                if (value_17 < value_21)
                    value_21 = value_17;
                if (*((uint32 *)text_2 + 4))
                    break;
                if (*((uint32 *)text_2 + 18494) - *((uint32 *)text_2 + 18495) == -4194304) {
                    usleep(0x1388u);
                } else {
                    value_18 = value_20 & 0x3FFFFF;
                    text = p_src;
                    value_19 = (uint32)(0x400000 - value_18);
                    if (value_21 < (uint32)value_19)
                        value_19 = value_21;
                    memcpy((char *)pointer_25 + value_18, p_src, value_19);
                    *((uint32 *)text_2 + 18495) += value_19;
                    p_src += value_19;
                    value_17 -= value_19;
                    if (!value_17) {
                        pointer_1 = text_2 + 160;
                        p_src = (char *)&src;
                        if (*((int *)text_2 + 40) >= 0)
                            goto LABEL_39;
                        goto LABEL_50;
                    }
                }
            }
        }
        pointer_1 = text_2 + 160;
        goto LABEL_57;
    }
    *((uint32 *)text_2 + 11) = 1;
    if (value_5 > 0 && value_1 < 0x7FFFF) {
        while (1) {
            value_6 = *((uint64 *)text_2 + 9244);
            if (*((int *)text_2 + 40) < 0)
                break;
            text = (char *)(value_1 + value_6);
            value_22 =
                (*(int64(**)(uint64, char *, uint64)) & ymmword_4DF0B58.m256_f32[2])(*((uint32 *)text_2 + 40), text, 0x7FFFF - value_1);
            ++*((uint32 *)text_2 + 42);
            *((uint32 *)text_2 + 44) = value_22;
            if (value_22 > 0) {
                *((uint32 *)text_2 + 43) += value_22;
                value_1 += value_22;
                if (value_1 < 0x7FFFF)
                    continue;
            }
            value_6 = *((uint64 *)text_2 + 9244);
            goto LABEL_69;
        }
        ++*((uint32 *)text_2 + 42);
        *((uint32 *)text_2 + 44) = -1;
    }
LABEL_69:
    AT(uint8, value_6, value_1) = 0;
    value_26 = *((uint32 *)text_2 + 40);
    *((uint32 *)text_2 + 40) = -1;
    if ((int)value_26 >= 0) {
        (*(void (**)(int64, char *, int64))&ymmword_4DF0B58.m256_f32[6])(value_26, text, value_9);
        amount_1 = http_delete_connection_v1003(*((uint32 *)text_2 + 41));
    }
    pointer_2 = *(uint32 **)((char *)((int64 *)0x120E8LL) + (uint64)text_2);
    value_92 = 0;
    value_87 = 0;
    clock_gettime(4, &src);
    value_88 = 1000000 * src;
    wide_1 = value_83 >> 3;
    *(int128 *)((char *)&wide_1 - 8) = 0x20C49BA5E353F7CFuLL;
    value_27 = (wide_1 * (uint128)0x20C49BA5E353F7CFuLL) >> 64;
    value_84 = 0;
    value_85 = 0;
    snprintf(text_2 + 74152, 0x2000u, "%s", 0);
    text_5 = text_2 + 16;
    if ((uint32)parse_hls_playlist_dd230(*((uint8 **)text_2 + 9244), pointer_2))
        goto LABEL_72;
    value_28 = *pointer_2 == 0;
    pointer_25 = pointer_2;
    if (value_28) {
        value_93 = value_27;
        dest = text_2 + 74152;
        goto LABEL_87;
    }
    value_94 = (uint32)pointer_2[24588];
    if (!value_94)
        goto LABEL_72;
    value_29 = *((uint32 *)text_2 + 13);
    value_93 = value_27;
    pointer_3 = pointer_2 + 24590;
    value_30 = 0;
    dest = text_2 + 74152;
    LOW32(pointer_24) = 0;
    text_9 = text_2;
    pointer_22 = pointer_2 + 24590;
    LOW32(pointer_23) = value_29;
    value_31 = (uint32)pointer_2[24589];
    value_32 = value_94;
    value_89 = value_31;
    value_95 = 24 * value_31;
    do {
        value_28 = value_89 == 0;
        pointer_4 = &pointer_3[8 * value_30];
        *((uint8 *)pointer_4 + 25) = 0;
        if (value_28)
            goto LABEL_76;
        pointer_5 = (uint8 *)*((uint64 *)pointer_4 + 1);
        value_33 = 0;
        value_34 = 0;
        do {
            if (!*pointer_5)
                break;
            strcmp_2 = strcmp(*(uint64 *)&pointer_25[value_33 / 4 + 24846], pointer_5);
            value_33 += 24LL;
            value_34 |= strcmp_2 == 0;
            *((uint8 *)pointer_4 + 25) = value_34;
        } while (value_95 != value_33);
        value_32 = value_94;
        value_28 = value_34 == 0;
        pointer_3 = pointer_22;
        if (value_28)
        LABEL_76:
            LOW32(pointer_24) = (*((uint8 *)pointer_4 + 24) == 0) | (uint32)pointer_24;
        ++value_30;
    } while (value_30 != value_32);
    if ((uint32)value_32 >= 4) {
        pointer_6 = pointer_25;
        value_35 = (int)pointer_23;
        if ((uint32)value_32 >= 0x20) {
            pointer_11 = pointer_25 + 24844;
            wide_3 = 0u;
            wide_4 = 0u;
            value_63 = 0;
            vector_2 = v_pcmpeqd(vector_2, vector_2);
            wide_5 = 0u;
            wide_6 = 0u;
            wide_7 = 0u;
            wide_8 = 0u;
            wide_9 = 0u;
            wide_10 = 0u;
            wide_11 = 0u;
            wide_12 = 0u;
            wide_13 = 0u;
            wide_14 = 0u;
            vector_3 = AS(Vec128, 0u);
            wide_15 = 0u;
            wide_16 = 0u;
            wide_17 = 0u;
            value_36 = (uint32)value_32 & 0xFFFFFFE0;
            do {
                vector_4 = v256_pmovzxwd(
                    (Vec128)(*(uint128 *)&PUT_DOWN(v_pcmpeqw(
                                 v_pinsrw(
                                     v_pinsrw(
                                         v_pinsrw(
                                             v_pinsrw(
                                                 v_pinsrw(v_pinsrw(v_pinsrw((Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 248] - 1),
                                                                            (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 240] - 1), 1),
                                                                   (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 232] - 1), 2),
                                                          (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 224] - 1), 3),
                                                 (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 216] - 1), 4),
                                             (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 208] - 1), 5),
                                         (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 200] - 1), 6),
                                     (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 192] - 1), 7),
                                 (Vec128)0LL)) ^
                             *(uint128 *)&vector_2));
                *(uint64 *)&wide_18 = vector_4.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_18 + 1) = vector_4.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_19 = vector_4.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_19 + 1) = vector_4.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_4.m256i_i8 = wide_18;
                *(uint128 *)&vector_4.m256i_u64[2] = wide_19;
                *(uint64 *)&wide_20 = wide_18 | wide_3;
                *((uint64 *)&wide_20 + 1) = vector_4.m256i_i64[1] | *((uint64 *)&wide_3 + 1);
                *(uint64 *)&wide_21 = wide_19 | wide_4;
                *((uint64 *)&wide_21 + 1) = vector_4.m256i_i64[3] | *((uint64 *)&wide_4 + 1);
                wide_3 = wide_20;
                wide_4 = wide_21;
                vector_5 = v256_pmovzxwd(
                    (Vec128)(*(uint128 *)&PUT_DOWN(v_pcmpeqw(
                                 v_pinsrw(
                                     v_pinsrw(
                                         v_pinsrw(
                                             v_pinsrw(
                                                 v_pinsrw(v_pinsrw(v_pinsrw((Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 184] - 1),
                                                                            (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 176] - 1), 1),
                                                                   (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 168] - 1), 2),
                                                          (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 160] - 1), 3),
                                                 (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 152] - 1), 4),
                                             (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 144] - 1), 5),
                                         (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 136] - 1), 6),
                                     (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 128] - 1), 7),
                                 (Vec128)0LL)) ^
                             *(uint128 *)&vector_2));
                *(uint64 *)&wide_22 = vector_5.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_22 + 1) = vector_5.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_23 = vector_5.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_23 + 1) = vector_5.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_5.m256i_i8 = wide_22;
                *(uint128 *)&vector_5.m256i_u64[2] = wide_23;
                *(uint64 *)&wide_24 = wide_5 | wide_22;
                *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_5 + 1) | vector_5.m256i_i64[1];
                *(uint64 *)&wide_25 = wide_6 | wide_23;
                *((uint64 *)&wide_25 + 1) = *((uint64 *)&wide_6 + 1) | vector_5.m256i_i64[3];
                wide_5 = wide_24;
                wide_6 = wide_25;
                vector_6 = v256_pmovzxwd(
                    (Vec128)(*(uint128 *)&PUT_DOWN(v_pcmpeqw(
                                 v_pinsrw(
                                     v_pinsrw(
                                         v_pinsrw(
                                             v_pinsrw(
                                                 v_pinsrw(v_pinsrw(v_pinsrw((Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 120] - 1),
                                                                            (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 112] - 1), 1),
                                                                   (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 104] - 1), 2),
                                                          (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 96] - 1), 3),
                                                 (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 88] - 1), 4),
                                             (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 80] - 1), 5),
                                         (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 72] - 1), 6),
                                     (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 64] - 1), 7),
                                 (Vec128)0LL)) ^
                             *(uint128 *)&vector_2));
                *(uint64 *)&wide_26 = vector_6.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_26 + 1) = vector_6.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_27 = vector_6.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_27 + 1) = vector_6.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_6.m256i_i8 = wide_26;
                *(uint128 *)&vector_6.m256i_u64[2] = wide_27;
                *(uint64 *)&wide_28 = wide_7 | wide_26;
                *((uint64 *)&wide_28 + 1) = *((uint64 *)&wide_7 + 1) | vector_6.m256i_i64[1];
                *(uint64 *)&wide_29 = wide_8 | wide_27;
                *((uint64 *)&wide_29 + 1) = *((uint64 *)&wide_8 + 1) | vector_6.m256i_i64[3];
                wide_7 = wide_28;
                wide_8 = wide_29;
                vector_7 = v256_pmovzxwd(
                    (Vec128)(*(uint128 *)&PUT_DOWN(v_pcmpeqw(
                                 v_pinsrw(
                                     v_pinsrw(
                                         v_pinsrw(
                                             v_pinsrw(
                                                 v_pinsrw(v_pinsrw(v_pinsrw((Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 56] - 1),
                                                                            (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 48] - 1), 1),
                                                                   (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 40] - 1), 2),
                                                          (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 32] - 1), 3),
                                                 (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 24] - 1), 4),
                                             (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 16] - 1), 5),
                                         (Vec128) * ((uint16 *)&pointer_11[value_63 / 4 - 8] - 1), 6),
                                     (Vec128)HIGH16(pointer_11[value_63 / 4 - 1]), 7),
                                 (Vec128)0LL)) ^
                             *(uint128 *)&vector_2));
                *(uint64 *)&wide_30 = vector_7.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_30 + 1) = vector_7.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_31 = vector_7.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_31 + 1) = vector_7.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_7.m256i_i8 = wide_30;
                *(uint128 *)&vector_7.m256i_u64[2] = wide_31;
                *(uint64 *)&wide_32 = wide_9 | wide_30;
                *((uint64 *)&wide_32 + 1) = *((uint64 *)&wide_9 + 1) | vector_7.m256i_i64[1];
                *(uint64 *)&wide_33 = wide_10 | wide_31;
                *((uint64 *)&wide_33 + 1) = *((uint64 *)&wide_10 + 1) | vector_7.m256i_i64[3];
                wide_9 = wide_32;
                wide_10 = wide_33;
                vector_8 = v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint32)pointer_11[value_63 / 4 - 184],
                                                                                          (Vec128)LOW8(pointer_11[value_63 / 4 - 176]), 1),
                                                                                 (Vec128)LOW8(pointer_11[value_63 / 4 - 168]), 2),
                                                                        (Vec128)LOW8(pointer_11[value_63 / 4 - 160]), 3),
                                                               (Vec128)LOW8(pointer_11[value_63 / 4 - 152]), 4),
                                                      (Vec128)LOW8(pointer_11[value_63 / 4 - 144]), 5),
                                             (Vec128)LOW8(pointer_11[value_63 / 4 - 136]), 6),
                                    (Vec128)LOW8(pointer_11[value_63 / 4 - 128]), 7);
                vector_9 = v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint32)pointer_11[value_63 / 4 - 120],
                                                                                          (Vec128)LOW8(pointer_11[value_63 / 4 - 112]), 1),
                                                                                 (Vec128)LOW8(pointer_11[value_63 / 4 - 104]), 2),
                                                                        (Vec128)LOW8(pointer_11[value_63 / 4 - 96]), 3),
                                                               (Vec128)LOW8(pointer_11[value_63 / 4 - 88]), 4),
                                                      (Vec128)LOW8(pointer_11[value_63 / 4 - 80]), 5),
                                             (Vec128)LOW8(pointer_11[value_63 / 4 - 72]), 6),
                                    (Vec128)LOW8(pointer_11[value_63 / 4 - 64]), 7);
                vector_10 = v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint32)pointer_11[value_63 / 4 - 56],
                                                                                           (Vec128)LOW8(pointer_11[value_63 / 4 - 48]), 1),
                                                                                  (Vec128)LOW8(pointer_11[value_63 / 4 - 40]), 2),
                                                                         (Vec128)LOW8(pointer_11[value_63 / 4 - 32]), 3),
                                                                (Vec128)LOW8(pointer_11[value_63 / 4 - 24]), 4),
                                                       (Vec128)LOW8(pointer_11[value_63 / 4 - 16]), 5),
                                              (Vec128)LOW8(pointer_11[value_63 / 4 - 8]), 6),
                                     (Vec128)LOW8(pointer_11[value_63 / 4]), 7);
                vector_11 = v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint32)pointer_11[value_63 / 4 - 248],
                                                                                           (Vec128)LOW8(pointer_11[value_63 / 4 - 240]), 1),
                                                                                  (Vec128)LOW8(pointer_11[value_63 / 4 - 232]), 2),
                                                                         (Vec128)LOW8(pointer_11[value_63 / 4 - 224]), 3),
                                                                (Vec128)LOW8(pointer_11[value_63 / 4 - 216]), 4),
                                                       (Vec128)LOW8(pointer_11[value_63 / 4 - 208]), 5),
                                              (Vec128)LOW8(pointer_11[value_63 / 4 - 200]), 6),
                                     (Vec128)LOW8(pointer_11[value_63 / 4 - 192]), 7);
                value_63 += 1024LL;
                vector_12 = v256_pmovzxbd(v_pcmpeqb(vector_11, (Vec128)0LL));
                *(uint64 *)&wide_34 = vector_12.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_34 + 1) = vector_12.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_35 = vector_12.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_35 + 1) = vector_12.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_12.m256i_i8 = wide_34;
                *(uint128 *)&vector_12.m256i_u64[2] = wide_35;
                *(uint64 *)&wide_36 = wide_34 | wide_11;
                *((uint64 *)&wide_36 + 1) = vector_12.m256i_i64[1] | *((uint64 *)&wide_11 + 1);
                *(uint64 *)&wide_37 = wide_35 | wide_12;
                *((uint64 *)&wide_37 + 1) = vector_12.m256i_i64[3] | *((uint64 *)&wide_12 + 1);
                wide_11 = wide_36;
                wide_12 = wide_37;
                vector_13 = v256_pmovzxbd(v_pcmpeqb(vector_8, (Vec128)0LL));
                *(uint64 *)&wide_38 = vector_13.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_38 + 1) = vector_13.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_39 = vector_13.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_39 + 1) = vector_13.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_13.m256i_i8 = wide_38;
                *(uint128 *)&vector_13.m256i_u64[2] = wide_39;
                *(uint64 *)&wide_40 = wide_38 | wide_13;
                *((uint64 *)&wide_40 + 1) = vector_13.m256i_i64[1] | *((uint64 *)&wide_13 + 1);
                *(uint64 *)&wide_41 = wide_39 | wide_14;
                *((uint64 *)&wide_41 + 1) = vector_13.m256i_i64[3] | *((uint64 *)&wide_14 + 1);
                wide_13 = wide_40;
                wide_14 = wide_41;
                amount_3 = *(double *)&wide_40;
                vector_14 = v256_pmovzxbd(v_pcmpeqb(vector_9, (Vec128)0LL));
                *(uint64 *)&wide_42 = vector_14.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_42 + 1) = vector_14.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_43 = vector_14.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_43 + 1) = vector_14.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_14.m256i_i8 = wide_42;
                *(uint128 *)&vector_14.m256i_u64[2] = wide_43;
                vector_15.m128i_i64[0] = wide_42 | vector_3.m128i_i64[0];
                vector_15.m128i_i64[1] = vector_14.m256i_i64[1] | vector_3.m128i_i64[1];
                *(uint64 *)&wide_44 = wide_43 | wide_15;
                *((uint64 *)&wide_44 + 1) = vector_14.m256i_i64[3] | *((uint64 *)&wide_15 + 1);
                vector_3 = vector_15;
                wide_15 = wide_44;
                vector_1 = vector_15;
                vector_16 = v256_pmovzxbd(v_pcmpeqb(vector_10, (Vec128)0LL));
                *(uint64 *)&wide_45 = vector_16.m256i_i64[0] & 0x100000001LL;
                *((uint64 *)&wide_45 + 1) = vector_16.m256i_i64[1] & 0x100000001LL;
                *(uint64 *)&wide_46 = vector_16.m256i_i64[2] & 0x100000001LL;
                *((uint64 *)&wide_46 + 1) = vector_16.m256i_i64[3] & 0x100000001LL;
                *(uint128 *)vector_16.m256i_i8 = wide_45;
                *(uint128 *)&vector_16.m256i_u64[2] = wide_46;
                *(uint64 *)&wide_47 = wide_45 | wide_16;
                *((uint64 *)&wide_47 + 1) = vector_16.m256i_i64[1] | *((uint64 *)&wide_16 + 1);
                *(uint64 *)&wide_48 = wide_46 | wide_17;
                *((uint64 *)&wide_48 + 1) = vector_16.m256i_i64[3] | *((uint64 *)&wide_17 + 1);
                wide_16 = wide_47;
                wide_17 = wide_48;
            } while ((uint64)((uint32)value_32 >> 5) << 10 != value_63);
            wide_51 = JOIN128(*((uint64 *)&wide_5 + 1), wide_24) | JOIN128(*((uint64 *)&wide_3 + 1), wide_20);
            wide_52 = JOIN128(*((uint64 *)&wide_6 + 1), wide_25) | JOIN128(*((uint64 *)&wide_4 + 1), wide_21);
            wide_49 = wide_51;
            wide_50 = wide_52;
            wide_53 = JOIN128(*((uint64 *)&wide_7 + 1), wide_28) | JOIN128(*((uint64 *)&wide_49 + 1), wide_51);
            wide_54 = JOIN128(*((uint64 *)&wide_8 + 1), wide_29) | JOIN128(*((uint64 *)&wide_50 + 1), wide_52);
            *(uint64 *)&wide_55 = wide_32 | wide_28 | wide_51;
            *((uint64 *)&wide_55 + 1) = *((uint64 *)&wide_9 + 1) | *((uint64 *)&wide_53 + 1);
            *(uint64 *)&wide_56 = wide_33 | wide_29 | wide_52;
            *((uint64 *)&wide_56 + 1) = *((uint64 *)&wide_10 + 1) | *((uint64 *)&wide_54 + 1);
            vector_17 = (Vec128)(wide_55 | wide_56 | *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(wide_55 | wide_56), 238)));
            value_37 = vector_17.m128i_i32[0] | v_pshufd(vector_17, 85).m128i_u32[0];
            wide_57 = JOIN128(*((uint64 *)&wide_13 + 1), wide_40) | JOIN128(*((uint64 *)&wide_11 + 1), wide_36);
            wide_58 = JOIN128(*((uint64 *)&wide_14 + 1), wide_41) | JOIN128(*((uint64 *)&wide_12 + 1), wide_37);
            *(uint64 *)&wide_61 = vector_15.m128i_i64[0] | wide_40 | wide_36;
            *((uint64 *)&wide_61 + 1) = vector_3.m128i_i64[1] | *((uint64 *)&wide_57 + 1);
            *(uint64 *)&wide_62 = wide_44 | wide_41 | wide_37;
            *((uint64 *)&wide_62 + 1) = *((uint64 *)&wide_15 + 1) | *((uint64 *)&wide_58 + 1);
            wide_59 = wide_61;
            wide_60 = wide_62;
            *(uint64 *)&wide_63 = wide_47 | wide_61;
            *((uint64 *)&wide_63 + 1) = *((uint64 *)&wide_16 + 1) | *((uint64 *)&wide_59 + 1);
            *(uint64 *)&wide_64 = wide_48 | wide_62;
            *((uint64 *)&wide_64 + 1) = *((uint64 *)&wide_17 + 1) | *((uint64 *)&wide_60 + 1);
            vector_18 = (Vec128)(wide_63 | wide_64 | *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(wide_63 | wide_64), 238)));
            *(uint64 *)&amount_2 = v_pshufd(vector_18, 85).m128i_u64[0];
            value_38 = vector_18.m128i_i32[0] | LOW32(amount_2);
            if ((uint32)value_36 == (uint32)value_32)
                goto LABEL_173;
            if ((value_32 & 0x1C) == 0)
                goto LABEL_171;
        } else {
            value_36 = 0;
            value_37 = 0;
            value_38 = 0;
        }
        LOW32(wide_65) = 1;
        DWORD1(wide_65) = 1;
        DWORD2(wide_65) = 1;
        HIGH32(wide_65) = 1;
        value_64 = value_36;
        vector_19 = (Vec128)value_37;
        vector_20 = (Vec128)value_38;
        vector_1 = v_pcmpeqd(vector_1, vector_1);
        value_36 = (uint32)value_32 & 0xFFFFFFFC;
        value_65 = 8 * value_64;
        value_66 = value_64 - value_36;
        pointer_12 = (uint8 *)&pointer_25[value_65 + 24620];
        do {
            *(uint128 *)&vector_19 |=
                *(uint128 *)&PUT_DOWN(v_pmovzxwd(
                    (Vec128)(*(uint128 *)&PUT_DOWN(v_pcmpeqw(v_pinsrw(v_pinsrw(v_pinsrw((Vec128) * ((uint16 *)pointer_12 - 49),
                                                                                        (Vec128) * ((uint16 *)pointer_12 - 33), 1),
                                                                               (Vec128) * ((uint16 *)pointer_12 - 17), 2),
                                                                      (Vec128) * ((uint16 *)pointer_12 - 1), 3),
                                                             (Vec128)0LL)) ^
                             *(uint128 *)&vector_1))) &
                wide_65;
            vector_21 = v_pinsrb(v_pinsrb(v_pinsrb((Vec128) * ((uint32 *)pointer_12 - 24), (Vec128) * (pointer_12 - 64), 1),
                                          (Vec128) * (pointer_12 - 32), 2),
                                 (Vec128)*pointer_12, 3);
            pointer_12 += 128;
            value_28 = value_66 == -4;
            value_66 += 4;
            *(uint128 *)&vector_20 |= *(uint128 *)&PUT_DOWN(v_pmovzxbd(v_pcmpeqb(vector_21, (Vec128)0LL))) & wide_65;
        } while (!value_28);
        vector_22 = (Vec128)(*(uint128 *)&vector_19 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_19, 238)));
        *(uint64 *)&amount_3 = v_pshufd(vector_22, 85).m128i_u64[0];
        value_37 = vector_22.m128i_i32[0] | LOW32(amount_3);
        vector_23 = (Vec128)(*(uint128 *)&vector_20 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_20, 238)));
        *(uint64 *)&amount_2 = v_pshufd(vector_23, 85).m128i_u64[0];
        value_38 = vector_23.m128i_i32[0] | LOW32(amount_2);
        if ((uint32)value_36 == (uint32)value_32)
            goto LABEL_173;
        goto LABEL_171;
    }
    pointer_6 = pointer_25;
    value_35 = (int)pointer_23;
    value_36 = 0;
    value_37 = 0;
    value_38 = 0;
LABEL_171:
    value_67 = value_32 - value_36;
    pointer_13 = &pointer_6[8 * value_36 + 24596];
    do {
        value_37 |= *((uint16 *)pointer_13 - 1) != 0;
        value_68 = *pointer_13 == 0;
        pointer_13 += 32;
        value_38 |= value_68;
        --value_67;
    } while (value_67);
LABEL_173:
    pointer_14 = pointer_6 + 24594;
    value_69 = -1;
    value_70 = 0;
    do {
        value_71 = value_69;
        if ((!value_38 || !*((uint8 *)pointer_14 + 8)) && (!(uint32)pointer_24 || !*((uint8 *)pointer_14 + 9))) {
            pointer_15 = &pointer_3[8 * value_69];
            if (!value_37) {
                if (value_69 >= 0) {
                    value_75 = *pointer_14;
                    value_76 = pointer_15[4];
                    value_74 = *pointer_14 >= 0xAAE60;
                    if (value_74 == value_76 < 0xAAE60)
                        goto LABEL_195;
                    if (value_75 < 0xAAE60) {
                        if (value_75 <= value_76)
                            goto LABEL_174;
                    } else if (value_75 >= value_76) {
                        goto LABEL_174;
                    }
                }
            LABEL_200:
                value_69 = value_70;
                goto LABEL_174;
            }
            value_72 = *((uint16 *)pointer_14 + 3);
            value_69 = value_70;
            if (value_71 >= 0)
                value_69 = value_71;
            if (*((uint16 *)pointer_14 + 3)) {
                value_69 = value_70;
                if (value_71 >= 0) {
                    value_73 = *((uint16 *)pointer_15 + 11);
                    value_74 = value_35 <= value_72;
                    if (*((uint16 *)pointer_15 + 11)) {
                        value_32 = value_94;
                        if (value_35 <= value_72 != value_35 > value_73) {
                            if (value_35 <= value_72 || (uint16)value_72 == (uint16)value_73) {
                                value_69 = value_71;
                                if (*pointer_14 >= pointer_15[4])
                                    goto LABEL_174;
                            } else {
                                value_69 = value_71;
                                if ((uint16)value_72 <= (uint16)value_73)
                                    goto LABEL_174;
                            }
                            goto LABEL_200;
                        }
                    LABEL_195:
                        value_69 = value_71;
                        if (!value_74)
                            goto LABEL_174;
                    }
                    goto LABEL_200;
                }
            }
        }
    LABEL_174:
        text_2 = text_9;
        ++value_70;
        pointer_14 += 8;
    } while (value_32 != value_70);
    if (value_69 < 0)
        goto LABEL_72;
    pointer_16 = &pointer_3[8 * value_69];
    if (!value_89 || (pointer_17 = pointer_25, !*((uint8 *)pointer_16 + 25))) {
        pointer_24 = 0;
        goto LABEL_212;
    }
    value_77 = *((uint64 *)pointer_16 + 1);
    value_78 = 0;
    pointer_24 = 0;
    while (2) {
        if ((uint32)strcmp(*(uint64 *)&pointer_17[value_78 / 4 + 24846], value_77)) {
        LABEL_206:
            value_78 += 24LL;
            if (value_95 == value_78)
                goto LABEL_212;
            continue;
        }
        break;
    }
    value_79 = *((uint8 *)0x18448LL + (uint64)&pointer_17[value_78 / 4]);
    if (!pointer_24) {
        pointer_24 = *(void **)&pointer_17[value_78 / 4 + 24848];
        if (value_79)
            goto LABEL_212;
        goto LABEL_206;
    }
    if (!value_79)
        goto LABEL_206;
    pointer_24 = *(void **)&pointer_17[value_78 / 4 + 24848];
LABEL_212:
    pointer_18 = *(void **)pointer_16;
    pointer_19 = pointer_16;
    text_6 = s1;
    if ((uint32)resolve_redirect_url(s1, pointer_18, dest))
        goto LABEL_72;
    if (pointer_24) {
        redirect_url = resolve_redirect_url(text_6, pointer_24, (char *)0x141A8LL + (uint64)text_2);
        text_7 = ", its sound is a separate playlist";
        if (redirect_url)
            text_7 = &byte_a816a4;
        LOW8(value_95) = redirect_url != 0;
    } else {
        text_7 = &byte_a816a4;
        LOW8(value_95) = 1;
    }
    pointer_20 = pointer_25;
    text_5 = text_10;
    log_tv_message_947f0("hls: %u variants, took %ux%u %u kbit/s%s", pointer_25[24588], *((uint16 *)pointer_19 + 10),
                         *((uint16 *)pointer_19 + 11), pointer_19[4] / 0x3E8u, text_7);
    amount_1 = 0.0;
    url_to_buffer = fetch_url_to_buffer((uint32)text_2, (uint32)dest, (uint32)text_6, 0, *((uint64 *)text_2 + 9244), 0, 0, 0);
    if (url_to_buffer)
        goto LABEL_3;
    if ((uint32)parse_hls_playlist_dd230(*((uint8 **)text_2 + 9244), pointer_20))
        goto LABEL_72;
    value_80 = *pointer_20;
    LOW8(value_95) = (*pointer_20 != 0) | value_95;
    if ((uint8)value_95) {
        if (!value_80)
            goto LABEL_87;
    LABEL_72:
        url_to_buffer = 4;
        goto LABEL_3;
    }
    malloc_thunk_2 = malloc_thunk(0x100000);
    *(uint64 *)((char *)0x12180LL + (uint64)text_2) = malloc_thunk_2;
    if (malloc_thunk_2 && (malloc_thunk_3 = malloc_thunk(0x80000), (*((uint64 *)text_2 + 9267) = malloc_thunk_3) != 0) &&
        (value_81 = malloc_thunk_3, value_82 = malloc_thunk(99768), (*((uint64 *)text_2 + 9268) = value_82) != 0)) {
        amount_1 = 0.0;
        pointer_21 = (uint32 *)value_82;
        url_to_buffer_2 =
            fetch_url_to_buffer((uint32)text_2, (uint8 *)((char *)0x141A8LL + (uint64)text_2), (int)text_2 + 90536, 0, value_81, 0, 0, 0);
        if (url_to_buffer_2 || (uint32)parse_hls_playlist_dd230(*((uint8 **)text_2 + 9267), pointer_21) || *pointer_21 || !pointer_21[6]) {
            value_95 = 0;
            log_tv_message_947f0("hls: the sound playlist failed (%d): picture only", url_to_buffer_2);
        } else {
            value_95 = (int64)pointer_21;
            atomic_or(buffer_1, 0);
            *((uint32 *)text_2 + 18533) = 1;
        }
    } else {
    LABEL_87:
        value_95 = 0;
    }
    pointer_7 = 0;
    snprintf(text_2 + 57568, 0x2000u, "%s", s1);
    pointer_8 = pointer_25;
    url_to_buffer = 4;
    if (!pointer_25[6])
        goto LABEL_3;
    value_94 = 0;
    pointer_23 = pointer_25 + 390;
    pointer_22 = pointer_25 + 18;
    value_39 = value_88 + (value_93 >> 4);
    value_88 = (int64)(pointer_25 + 102);
    value_93 = value_39;
    while (2) {
        if (pointer_8[2]) {
        LABEL_223:
            text_8 = "DRM segments (SAMPLE-AES)";
            goto LABEL_229;
        }
        if (!pointer_8[4]) {
            value_40 = value_95;
            pointer_24 = pointer_7;
            if (value_95) {
                if (AT(uint32, value_95, 8))
                    goto LABEL_223;
                if (AT(uint32, value_95, 16)) {
                    text_8 = "byte ranges";
                    goto LABEL_229;
                }
            }
            clock_gettime(4, &src);
            value_89 = src;
            value_90 = 0;
            value_91 = 0;
            text_9 = (char *)(((value_83 >> 3) * (uint128)0x20C49BA5E353F7CFuLL) >> 64);
            value_41 = value_92;
            value_42 = *((uint64 *)pointer_25 + 4);
            if (value_92 < value_42) {
                if (pointer_25[1] || (value_43 = pointer_25[10], value_43 < 4))
                    value_44 = 0;
                else
                    value_44 = value_43 - 3;
                goto LABEL_99;
            }
            value_45 = (uint32)pointer_25[10];
            if (value_92 > value_42 + value_45) {
                if ((int)value_94 < 2) {
                    value_46 = (uint32)(value_94 + 1);
                    goto LABEL_104;
                }
                value_44 = (uint32)(value_45 - 3);
                if (pointer_25[1])
                    value_44 = 0;
                if ((uint32)value_45 < 4)
                    value_44 = 0;
            LABEL_99:
                value_41 = value_42 + value_44;
            }
            value_46 = 0;
        LABEL_104:
            value_94 = value_46;
            value_92 = value_41;
            if (value_40) {
                value_47 = value_87;
                value_48 = AT(uint64, value_40, 32);
                if (value_87 >= value_48) {
                    value_51 = AT(uint32, value_40, 40);
                    if (value_87 <= value_48 + value_51)
                        goto LABEL_113;
                    if ((int)pointer_24 >= 2) {
                        value_62 = (uint32)(value_51 - 3);
                        if (AT(uint32, value_40, 4))
                            value_62 = 0;
                        if ((uint32)value_51 < 4)
                            value_62 = 0;
                        pointer_24 = 0;
                        value_47 = value_48 + value_62;
                    } else {
                        pointer_24 = (void *)(uint32)((uint32)pointer_24 + 1);
                    }
                } else {
                    if (AT(uint32, value_40, 4) || (value_49 = AT(uint32, value_40, 40), value_49 < 4))
                        value_50 = 0;
                    else
                        value_50 = value_49 - 3;
                    value_47 = value_48 + value_50;
                LABEL_113:
                    pointer_24 = 0;
                }
                value_87 = value_47;
            }
            if (value_41 == -1) {
                value_52 = 0;
                value_53 = 0;
            } else {
                do {
                    if (*(uint32 *)text_5)
                        break;
                    hls_playlist = stream_hls_segment((uint32)text_2, (uint32)pointer_25, (uint32)s1, 1, (uint32)&value_92,
                                                      (int)value_41 + 1, &value_84, &value_90);
                    if (hls_playlist)
                        goto LABEL_163;
                    if (value_95) {
                        hls_playlist = stream_hls_segment((uint32)text_2, value_95, (int)text_2 + 90536, 2, (uint32)&value_87, -1,
                                                          &value_85, &value_91);
                        if (hls_playlist)
                            goto LABEL_163;
                    }
                    value_28 = value_92 == value_41;
                    value_41 = value_92;
                } while (!value_28);
                value_53 = value_90;
                value_52 = value_91 != 0;
            }
            if (value_53 || value_52) {
                clock_gettime(4, &src);
                *(uint128 *)(&value_53 - 2) = 0x20C49BA5E353F7CFuLL;
                value_93 = 1000000 * src + value_83 / 0x3E8;
            }
            url_to_buffer = -100;
            if (*(uint32 *)text_5)
                goto LABEL_3;
            pointer_9 = pointer_25;
            url_to_buffer = 6;
            if (pointer_25[1])
                goto LABEL_3;
            clock_gettime(4, &src);
            wide_2 = value_83 >> 3;
            *(int128 *)((char *)&wide_2 - 8) = 0x20C49BA5E353F7CFuLL;
            value_54 = (uint32)pointer_9[6];
            pointer_10 = dest;
            if (((uint64)((wide_2 * (uint128)0x20C49BA5E353F7CFuLL) >> 64) >> 4) - value_93 > 3000000 * value_54 + 30000000)
                goto LABEL_3;
            if (value_53 && (value_55 = pointer_25[10]) != 0) {
                value_56 = pointer_25[12 * (value_55 - 1) + 18];
            } else {
                value_56 = 500 * value_54;
                if (!(uint32)value_54)
                    value_56 = 2000;
            }
            value_57 = (uint64)text_9 >> 4;
            if (value_56 < 1001)
                value_56 = 1000;
            if (value_56 >= 10000)
                value_56 = 10000;
            clock_gettime(4, &src);
            value_58 = 1000000 * (src - value_89) + value_83 / 0x3E8 - value_57;
            text_5 = text_10;
            value_59 = value_56 <= (int)(value_58 / 0x3E8);
            value_60 = value_56 - value_58 / 0x3E8;
            if (!value_59) {
                value_61 = value_60 + 10;
                do {
                    if (*(uint32 *)text_5)
                        break;
                    usleep(0x2710u);
                    value_61 -= 10;
                } while (value_61 > 10);
            }
            url_to_buffer = -100;
            if (*(uint32 *)text_5)
                goto LABEL_3;
            hls_playlist = ((int64 (*)())load_hls_playlist)(text_2, text_2 + 57568, s1, pointer_10, *((uint64 *)text_2 + 9244), pointer_25,
                                                            amount_1, amount_2, amount_3, *(double *)vector_1.m128i_i64, amount_6, amount_7,
                                                            *(double *)vector_2.m128i_i64);
            if (hls_playlist || value_95 && (hls_playlist = ((int64 (*)())load_hls_playlist)(
                                                 text_2, text_2 + 90536, text_2 + 90536, (char *)0x141A8LL + (uint64)text_2,
                                                 *((uint64 *)text_2 + 9267), value_95, amount_1, amount_2, amount_3,
                                                 *(double *)vector_1.m128i_i64, amount_8, amount_9, *(double *)vector_2.m128i_i64)) != 0) {
            LABEL_163:
                url_to_buffer = hls_playlist;
                goto LABEL_3;
            }
            pointer_8 = pointer_25;
            pointer_7 = pointer_24;
            url_to_buffer = 4;
            if (!pointer_25[6])
                goto LABEL_3;
            continue;
        }
        break;
    }
    text_8 = "byte ranges";
    if (value_95) {
        text_8 = "DRM segments (SAMPLE-AES)";
        if (!AT(uint32, value_95, 8))
            text_8 = "byte ranges";
    }
LABEL_229:
    log_tv_message_947f0("hls: %s: not supported", text_8);
    url_to_buffer = 4;
LABEL_3:
    *((uint32 *)text_2 + 8) = url_to_buffer;
    *((uint32 *)text_2 + 18532) = 1;
    *((uint32 *)text_2 + 18496) = 1;
    *((uint32 *)text_2 + 5) = 1;
    return 0;
}

// Thread that runs the decoder on a TV stream.
void *tv_decode_thread(uint32 *pointer_1) {
    int128 wide_1;
    uint64 buffer_1[8];
    void *current_read_sound_stream_ring;

    log_tv_message_947f0("diag: decode thread up", buffer_1[0]);
    buffer_1[0] = pointer_1;
    buffer_1[1] = &read_picture_stream_ring;
    buffer_1[2] = is_stream_stop_requested;
    buffer_1[3] = on_stream_format_known;
    buffer_1[4] = get_free_video_frame_db780;
    buffer_1[5] = commit_video_frame;
    buffer_1[6] = get_free_audio_space;
    buffer_1[7] = write_decoded_audio;
    wide_1 = 0u;
    current_read_sound_stream_ring = &read_sound_stream_ring;
    pointer_1[9] = run_media_decoder(buffer_1, pointer_1[12], pointer_1[13]);
    pointer_1[6] = 1;
    return 0;
}

// Parses an m3u8 playlist into variants, segments and keys.
int64 parse_hls_playlist_dd230(uint8 *pointer_1, int64 arg_1) {
    int64 value_1, result, current_hls_attribute, value_6, value_7, value_8, value_10, value_13, value_14, value_18, value_20, value_23,
        value_26, value_28;
    int64 value_33, value_35, value_37, value_39, value_42, value_45, hls_key_iv, hls_attribute, value_47, value_48, value_49, value_50,
        value_51, value_52;
    int64 value_53, value_54, value_56, value_58, current_hls_attribute_2, value_60, value_61;
    char value_2;
    int value_3, value_5, value_12, value_15, value_16, value_21, value_29, value_30, value_62;
    uint64 value_4, value_9, value_11, value_17, value_19, value_22, value_24, value_25, value_27, value_31, value_32, value_34, value_36,
        value_38;
    uint64 value_41, value_43, value_44, value_46, value_55, value_57, value_59;
    bool value_40;
    int128 wide_1;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text_8;
    char *text_9;
    char *text_10;
    char *text_11;
    char *i;
    char *text_12;
    char *text_13;
    char *text_14;
    char *text_15;
    char *text_16;
    char *text_17;
    char *text_18;
    char *text_19;
    char *text_20;
    char *text_21;
    char *text_22;
    char *text_23;
    char *text_24;
    char *text_25;
    char *text_26;
    char *text_27;
    char *text_28;
    char *text_29;
    char *n;
    char *text_30;
    char *text_31;
    char *text_32;
    char *text_33;
    char *j;
    char *text_34;
    char *text_35;
    char *text_36;
    char *k;
    char *text_37;
    char *text_38;
    char *text_39;
    char *m;
    char *text_40;
    char *endptr;
    char *s;
    uint32 buffer_1[2];
    char *text_41;
    char *haystack;
    char *text_42;

    AT(uint128, arg_1, 16) = 0u;
    AT(uint128, arg_1, 32) = 0u;
    *(uint128 *)arg_1 = 0u;
    AT(uint128, arg_1, 16) = 0u;
    AT(uint32, arg_1, 98352) = 0;
    if (*(uint16 *)pointer_1 == 0xBBEF)
        value_1 = 3LL * (pointer_1[2] == 0xBF);
    else
        value_1 = 0;
    text_1 = &pointer_1[value_1 - 1];
    do
        value_2 = *++text_1;
    while ((uint8)(value_2 - 1) < 0x20u);
    value_3 = strncmp(text_1, "#EXTM3U", 7u);
    result = 0xFFFFFFFFLL;
    if (!value_3) {
        value_61 = arg_1;
        memset(buffer_1, 0, 7);
        wide_1 = 0u;
        if (value_2) {
            text_2 = 0;
            text_3 = 0;
            value_55 = 0;
            value_57 = 0;
            value_59 = 0;
            value_62 = 0;
            LOW32(text_41) = 0;
            value_58 = 0;
            value_56 = 0;
            current_hls_attribute_2 = 0;
            value_60 = 0;
            value_54 = value_61 + 99384;
            value_52 = value_61 + 98360;
            value_53 = value_61 + 48;
            while (1) {
                text_4 = text_1;
                text_42 = text_3;
                text_5 = &text_1[strcspn(text_1, "\r\n")];
                text_1 = &text_5[strspn(text_5, "\r\n")];
                do {
                    text_6 = text_5;
                    if (text_5 <= text_4)
                        break;
                    --text_5;
                } while (*(text_6 - 1) < 0x21u);
                *text_6 = 0;
                while (2) {
                    switch (*text_4) {
                    case 0:
                        goto LABEL_10;
                    case 9:
                    case 0x20:
                        ++text_4;
                        continue;
                    case 0x23:
                        if (!strncmp(text_4, "#EXT-X-STREAM-INF:", 0x12u)) {
                            text_8 = text_4 + 18;
                            memset(buffer_1, 0, 7);
                            *(uint32 *)value_61 = 1;
                            text_9 = strstr(text_8, "BANDWIDTH");
                            value_55 = 0;
                            while (text_9) {
                                if (text_8 == text_9 || (value_9 = (uint8) * (text_9 - 1), value_9 <= 0x3A) &&
                                                            (value_10 = 0x400100100000000LL, _bittest64(&value_10, value_9))) {
                                    if (text_9[9] == 61) {
                                        value_55 = strtoul(text_9 + 10, 0, 10);
                                        break;
                                    }
                                }
                                text_9 = strstr(text_9 + 9, "BANDWIDTH");
                            }
                            for (i = text_8;; i = text_12 + 10) {
                                text_12 = strstr(i, "RESOLUTION");
                                if (!text_12) {
                                    value_59 = 0;
                                    value_57 = 0;
                                    goto LABEL_85;
                                }
                                if (text_8 != text_12) {
                                    value_22 = (uint8) * (text_12 - 1);
                                    if (value_22 > 0x3A)
                                        continue;
                                    value_23 = 0x400100100000000LL;
                                    if (!_bittest64(&value_23, value_22))
                                        continue;
                                }
                                if (text_12[10] == 61)
                                    break;
                            }
                            value_57 = strtoul(text_12 + 11, &endptr, 10);
                            if (((uint8)*endptr | 0x20) == 0x78)
                                value_59 = strtoul(endptr + 1, 0, 10);
                            else
                                value_59 = 0;
                        LABEL_85:
                            text_14 = strstr(text_8, "CODECS");
                            if (!text_14)
                                goto LABEL_106;
                            while (1) {
                                if (text_8 == text_14 || (value_27 = (uint8) * (text_14 - 1), value_27 <= 0x3A) &&
                                                             (value_28 = 0x400100100000000LL, _bittest64(&value_28, value_27))) {
                                    if (text_14[6] == 61)
                                        break;
                                }
                                text_14 = strstr(text_14 + 6, "CODECS");
                                if (!text_14)
                                    goto LABEL_106;
                            }
                            if (text_14[7] == 34) {
                                text_15 = text_14 + 8;
                                text_17 = strchr(text_14 + 8, 34);
                                text_16 = text_17;
                                LOW8(text_17) = 1;
                                value_62 = (int)text_17;
                                if (text_15 < text_16) {
                                    text_18 = text_15;
                                    LOW8(text_17) = 1;
                                    haystack = text_16;
                                    value_62 = (int)text_17;
                                    do {
                                        while (*text_18++ == 32)
                                            ;
                                        text_19 = text_18 - 1;
                                        text_41 = text_18;
                                        if (strncasecmp(text_18 - 1, "mp4a", 4u) && strncasecmp(text_19, "ac-3", 4u) &&
                                            strncasecmp(text_19, "ec-3", 4u)) {
                                            value_29 = strncasecmp(text_19, "opus", 4u);
                                            value_30 = (uint8)value_62;
                                            if (value_29)
                                                value_30 = 0;
                                            value_62 = value_30;
                                        }
                                        value_31 = strcspn(text_19, ",\"");
                                        if (!haystack)
                                            break;
                                        text_18 = &text_41[value_31];
                                    } while (&text_41[value_31] < haystack);
                                }
                            } else {
                            LABEL_106:
                                value_62 = 0;
                            }
                            text_20 = strstr(text_8, "AUDIO");
                            if (!text_20)
                                goto LABEL_118;
                            text_21 = text_20;
                            while (1) {
                                if (text_8 == text_21 || (value_32 = (uint8) * (text_21 - 1), value_32 <= 0x3A) &&
                                                             (value_33 = 0x400100100000000LL, _bittest64(&value_33, value_32))) {
                                    if (text_21[5] == 61)
                                        break;
                                }
                                text_21 = strstr(text_21 + 5, "AUDIO");
                                if (!text_21)
                                    goto LABEL_118;
                            }
                            if (text_21[6] == 34 && (text_2 = text_21 + 7, (text_22 = strchr(text_2, 34)) != 0))
                                *text_22 = 0;
                            else
                            LABEL_118:
                                text_2 = 0;
                            text_3 = text_42;
                            LOW32(text_41) = 1;
                            if (!text_2)
                                text_2 = &byte_a816a4;
                        } else {
                            if (strncmp(text_4, "#EXT-X-MEDIA:", 0xDu))
                                goto LABEL_24;
                            haystack = (char *)(text_4 + 13);
                            text_10 = strstr(text_4 + 13, "TYPE");
                            if (!text_10)
                                goto LABEL_24;
                            text_11 = text_10;
                            while (1) {
                                if (text_4 + 13 == text_10 || (value_17 = (uint8) * (text_10 - 1), value_17 <= 0x3A) &&
                                                                  (value_18 = 0x400100100000000LL, _bittest64(&value_18, value_17))) {
                                    if (text_10[4] == 61)
                                        break;
                                }
                                text_10 = strstr(text_10 + 4, "TYPE");
                                if (!text_10)
                                    goto LABEL_24;
                            }
                            while (1) {
                                if (text_4 + 13 == text_11 || (value_19 = (uint8) * (text_11 - 1), value_19 <= 0x3A) &&
                                                                  (value_20 = 0x400100100000000LL, _bittest64(&value_20, value_19))) {
                                    if (text_11[4] == 61)
                                        break;
                                }
                                text_11 = strstr(text_11 + 4, "TYPE");
                            }
                            if (!strncmp(text_11 + 5, "AUDIO", 5u) && AT(uint32, value_61, 98356) <= 0xFu) {
                                text_13 = strstr(haystack, "DEFAULT");
                                if (!text_13)
                                    goto LABEL_165;
                                while (1) {
                                    if (haystack == text_13 || (value_25 = (uint8) * (text_13 - 1), value_25 <= 0x3A) &&
                                                                   (value_26 = 0x400100100000000LL, _bittest64(&value_26, value_25))) {
                                        if (text_13[7] == 61)
                                            break;
                                    }
                                    text_13 = strstr(text_13 + 7, "DEFAULT");
                                    if (!text_13)
                                        goto LABEL_165;
                                }
                                if (text_13[8] == 89 && text_13[9] == 69)
                                    value_40 = text_13[10] == 83;
                                else
                                LABEL_165:
                                    value_40 = 0;
                                for (j = haystack;; j = text_34 + 8) {
                                    text_34 = strstr(j, "GROUP-ID");
                                    if (!text_34)
                                        goto LABEL_10;
                                    if (haystack != text_34) {
                                        value_41 = (uint8) * (text_34 - 1);
                                        if (value_41 > 0x3A)
                                            continue;
                                        value_42 = 0x400100100000000LL;
                                        if (!_bittest64(&value_42, value_41))
                                            continue;
                                    }
                                    if (text_34[8] == 61)
                                        break;
                                }
                                if (text_34[9] == 34) {
                                    s = text_34 + 10;
                                    text_35 = strchr(text_34 + 10, 34);
                                    if (text_35) {
                                        text_36 = s;
                                        *text_35 = 0;
                                        value_43 = (uint64)&text_36[strlen(text_36) + 1];
                                        for (k = (char *)value_43;; k = text_37 + 3) {
                                            text_37 = strstr(k, "URI");
                                            if (!text_37)
                                                goto LABEL_188;
                                            if (text_37 != (char *)value_43) {
                                                value_44 = (uint8) * (text_37 - 1);
                                                if (value_44 > 0x3A)
                                                    continue;
                                                value_45 = 0x400100100000000LL;
                                                if (!_bittest64(&value_45, value_44))
                                                    continue;
                                            }
                                            if (text_37[3] == 61)
                                                break;
                                        }
                                        if (text_37[4] == 34) {
                                            text_38 = text_37 + 5;
                                            text_39 = strchr(text_37 + 5, 34);
                                            if (text_39) {
                                            LABEL_198:
                                                value_48 = value_61;
                                                *text_39 = 0;
                                                value_49 = value_54;
                                                value_50 = AT(uint32, value_48, 98356);
                                                AT(uint32, value_48, 98356) = value_50 + 1;
                                                value_51 = 3 * value_50;
                                                *(uint64 *)(value_49 + 8 * value_51) = s;
                                                *(uint64 *)(value_49 + 8 * value_51 + 8) = text_38;
                                                *(uint8 *)(value_49 + 8 * value_51 + 16) = value_40;
                                                *(uint32 *)(value_49 + 8 * value_51 + 17) = 0;
                                                *(uint32 *)(value_49 + 8 * value_51 + 20) = 0;
                                                goto LABEL_10;
                                            }
                                        }
                                    LABEL_188:
                                        for (m = haystack;; m = text_40 + 3) {
                                            text_40 = strstr(m, "URI");
                                            if (!text_40)
                                                goto LABEL_10;
                                            if (haystack != text_40) {
                                                value_46 = (uint8) * (text_40 - 1);
                                                if (value_46 > 0x3A)
                                                    continue;
                                                value_47 = 0x400100100000000LL;
                                                if (!_bittest64(&value_47, value_46))
                                                    continue;
                                            }
                                            if (text_40[3] == 61)
                                                break;
                                        }
                                        if (text_40[4] == 34) {
                                            text_38 = text_40 + 5;
                                            text_39 = strchr(text_40 + 5, 34);
                                            if (text_39)
                                                goto LABEL_198;
                                        }
                                    }
                                }
                            LABEL_10:
                                text_3 = text_42;
                            } else {
                            LABEL_24:
                                if (!strncmp(text_4, "#EXTINF:", 8u)) {
                                    value_56 = (int64)(strtod(text_4 + 8, 0) * 1000.0 + 0.5);
                                    goto LABEL_10;
                                }
                                if (!strncmp(text_4, "#EXT-X-TARGETDURATION:", 0x16u)) {
                                    value_21 = strtoul(text_4 + 22, 0, 10);
                                    AT(uint32, value_61, 24) = value_21;
                                    goto LABEL_10;
                                }
                                if (!strncmp(text_4, "#EXT-X-MEDIA-SEQUENCE:", 0x16u)) {
                                    value_24 = strtoull(text_4 + 22, 0, 10);
                                    AT(uint64, value_61, 32) = value_24;
                                    goto LABEL_10;
                                }
                                LOW32(value_8) = strncmp(text_4, "#EXT-X-DISCONTINUITY", 0x14u);
                                if (!(uint32)value_8 && text_4[20] != 45) {
                                    LOW8(value_8) = 1;
                                    value_58 = value_8;
                                    goto LABEL_10;
                                }
                                if (!strncmp(text_4, "#EXT-X-ENDLIST", 0xEu)) {
                                    AT(uint32, value_61, 4) = 1;
                                    goto LABEL_10;
                                }
                                if (!strncmp(text_4, "#EXT-X-KEY:", 0xBu)) {
                                    text_23 = (char *)(text_4 + 11);
                                    text_24 = strstr(text_23, "METHOD");
                                    if (text_24) {
                                        text_25 = text_24;
                                        while (1) {
                                            if (text_23 == text_25 ||
                                                (value_34 = (uint8) * (text_25 - 1), value_34 <= 0x3A) &&
                                                    (value_35 = 0x400100100000000LL, _bittest64(&value_35, value_34))) {
                                                if (text_25[6] == 61)
                                                    break;
                                            }
                                            text_25 = strstr(text_25 + 6, "METHOD");
                                            if (!text_25)
                                                goto LABEL_131;
                                        }
                                        text_26 = text_25 + 7;
                                    } else {
                                    LABEL_131:
                                        text_26 = 0;
                                    }
                                    for (n = text_23;; n = text_30 + 2) {
                                        text_30 = strstr(n, "IV");
                                        if (!text_30)
                                            break;
                                        if (text_23 != text_30) {
                                            value_38 = (uint8) * (text_30 - 1);
                                            if (value_38 > 0x3A)
                                                continue;
                                            value_39 = 0x400100100000000LL;
                                            if (!_bittest64(&value_39, value_38))
                                                continue;
                                        }
                                        if (text_30[2] == 61) {
                                            text_31 = text_30 + 3;
                                            if (text_26)
                                                goto LABEL_152;
                                        LABEL_157:
                                            value_60 = 0;
                                            current_hls_attribute_2 = 0;
                                            goto LABEL_10;
                                        }
                                    }
                                    text_31 = 0;
                                    if (!text_26)
                                        goto LABEL_157;
                                LABEL_152:
                                    haystack = text_31;
                                    if (strncmp(text_26, "AES-128", 7u) || text_26[7] == 45) {
                                        if (!strncmp(text_26, "NONE", 4u))
                                            goto LABEL_157;
                                        text_3 = text_42;
                                        value_60 = 0;
                                    LABEL_156:
                                        current_hls_attribute_2 = 0;
                                        AT(uint32, value_61, 8) = 1;
                                        goto LABEL_11;
                                    }
                                    hls_key_iv = parse_hls_key_iv(haystack, &wide_1);
                                    LOW8(hls_key_iv) = (uint32)hls_key_iv == 0;
                                    value_60 = hls_key_iv;
                                    hls_attribute = get_hls_attribute(text_23, "URI");
                                    text_3 = text_42;
                                    current_hls_attribute_2 = hls_attribute;
                                    if (!hls_attribute)
                                        goto LABEL_156;
                                } else {
                                    if (strncmp(text_4, "#EXT-X-MAP:", 0xBu)) {
                                        if (!strncmp(text_4, "#EXT-X-BYTERANGE:", 0x11u))
                                            AT(uint32, value_61, 16) = 1;
                                        goto LABEL_10;
                                    }
                                    text_27 = text_4 + 11;
                                    AT(uint32, value_61, 12) = 1;
                                    text_28 = strstr(text_27, "URI");
                                    if (!text_28)
                                        goto LABEL_161;
                                    text_29 = text_28;
                                    while (1) {
                                        if (text_27 == text_29 || (value_36 = (uint8) * (text_29 - 1), value_36 <= 0x3A) &&
                                                                      (value_37 = 0x400100100000000LL, _bittest64(&value_37, value_36))) {
                                            if (text_29[3] == 61)
                                                break;
                                        }
                                        text_29 = strstr(text_29 + 3, "URI");
                                        if (!text_29)
                                            goto LABEL_161;
                                    }
                                    if (text_29[4] == 34 && (text_32 = text_29 + 5, (text_33 = strchr(text_32, 34)) != 0)) {
                                        *text_33 = 0;
                                        text_3 = text_32;
                                    } else {
                                    LABEL_161:
                                        text_3 = 0;
                                    }
                                }
                            }
                        }
                    LABEL_11:
                        if (!*text_1)
                            return 0;
                        break;
                    default:
                        if ((uint32)text_41) {
                            LOW32(text_41) = 0;
                            value_11 = AT(uint32, value_61, 98352);
                            if (value_11 <= 0x1F) {
                                value_12 = value_11 + 1;
                                value_13 = value_52;
                                value_14 = 32 * value_11;
                                AT(uint32, value_61, 98352) = value_12;
                                value_15 = value_55;
                                AT(uint64, value_13, value_14) = text_4;
                                *(uint64 *)(value_13 + value_14 + 8) = text_2;
                                *(uint32 *)(value_13 + value_14 + 16) = value_15;
                                *(uint16 *)(value_13 + value_14 + 20) = value_57;
                                *(uint16 *)(value_13 + value_14 + 22) = value_59;
                                *(uint8 *)(value_13 + value_14 + 24) = value_62;
                                value_16 = *(uint32 *)((char *)buffer_1 + 3);
                                *(uint32 *)(value_13 + value_14 + 25) = buffer_1[0];
                                *(uint32 *)(value_13 + value_14 + 28) = value_16;
                            }
                        } else {
                            LOW32(text_41) = 0;
                            if (*(uint32 *)value_61)
                                goto LABEL_10;
                            value_4 = AT(uint32, value_61, 40);
                            if (value_4 <= 0x7FF) {
                                text_7 = text_42;
                                current_hls_attribute = current_hls_attribute_2;
                                LOW32(text_41) = 0;
                                AT(uint32, value_61, 40) = value_4 + 1;
                                value_5 = value_56;
                                value_6 = value_53;
                                value_7 = 48 * value_4;
                                value_56 = 0;
                                AT(uint64, value_53, value_7) = text_4;
                                *(uint64 *)(value_6 + value_7 + 8) = text_7;
                                *(uint64 *)(value_6 + value_7 + 16) = current_hls_attribute;
                                *(uint32 *)(value_6 + value_7 + 24) = value_5;
                                LOW8(value_5) = value_58;
                                value_58 = 0;
                                *(uint8 *)(value_6 + value_7 + 28) = value_5;
                                text_3 = text_7;
                                *(uint8 *)(value_6 + value_7 + 29) = value_60;
                                *(uint16 *)(value_6 + value_7 + 46) = 0;
                                *(uint128 *)(value_6 + value_7 + 30) = wide_1;
                                goto LABEL_11;
                            }
                            AT(uint32, value_61, 20) = 1;
                            value_56 = 0;
                            value_58 = 0;
                            LOW32(text_41) = 0;
                        }
                        goto LABEL_10;
                    }
                    break;
                }
            }
        }
        return 0;
    }
    return result;
}

extern Vec256 ymmword_4DF0B58;

// Downloads one address fully into a buffer, optionally decrypting it.
int64 fetch_url_to_buffer(uint32 *pointer_1, int64 arg_1, int64 arg_2, uint32 arg_3, int64 arg_4, uint32 *pointer_2, int64 arg_5,
                          int64 arg_6) {
    int64 result, value_1, value_2, value_3, value_4, value_5, value_7, value_15, value_17, value_23, value_28, value_29, value_30,
        value_31;
    int64 value_34, value_35, value_37;
    int value_6, value_9, value_11, value_12, value_13, value_20, value_25, value_32, value_36, value_39;
    uint32 value_8, value_10, value_14, value_16, value_18, value_19, value_24, value_26, value_33, value_38;
    uint64 value_21;
    bool value_22;
    uint8 value_27;
    uint32 *pointer_3;
    uint8 *pointer_4;
    uint8 *pointer_5;
    uint32 *pointer_6;
    char *text_1;
    uint8 src[15];
    uint8 buffer_1[256];
    uint32 *pointer_7;
    uint32 *pointer_8;
    void *pointer_9;

    pointer_3 = pointer_1;
    result = open_http_request_d8090(pointer_1 + 40, arg_1, arg_2, &value_32, pointer_1 + 4);
    if ((uint32)result) {
        pointer_1[10] = value_32;
        return result;
    }
    value_38 = arg_3;
    value_28 = arg_4;
    pointer_7 = pointer_1 + 4;
    pointer_8 = pointer_2;
    if (arg_5)
        result = br_aes_ct_cbcdec_init(buffer_1, arg_5, 16);
    value_1 = value_38;
    value_2 = 74112;
    value_3 = 74120;
    LOW8(result) = value_38 != 0;
    value_39 = result;
    if (value_38 == 1)
        value_2 = 73968;
    value_30 = value_2;
    value_4 = 0x100000;
    if (value_38 == 1) {
        value_4 = 0x400000;
        value_3 = 73976;
    }
    value_37 = value_4;
    value_29 = value_3;
    value_5 = 74124;
    if (value_38 == 1)
        value_5 = 73980;
    value_6 = value_4 - 1;
    value_7 = value_38;
    value_8 = 0;
    value_36 = value_6;
    value_9 = 0;
    value_35 = value_5;
LABEL_12:
    while (2) {
        while (1) {
            LOW32(pointer_9) = value_9;
            pointer_4 = &src[value_9];
            while (1) {
                if ((int)pointer_3[40] < 0) {
                    ++pointer_3[42];
                    pointer_6 = pointer_8;
                    LOW8(value_21) = value_39;
                    pointer_3[44] = -1;
                    value_13 = -1;
                    goto LABEL_50;
                }
                value_1 = value_28 + value_8;
                value_10 = value_7;
                value_11 = 0x7FFFF - value_8;
                if ((uint32)value_7) {
                    value_11 = 0x4000;
                    value_1 = (int64)pointer_4;
                }
                value_12 = (*(int64(**)(uint64, int64, uint64)) & ymmword_4DF0B58.m256_f32[2])((uint32)pointer_3[40], value_1, value_11);
                ++pointer_3[42];
                value_13 = value_12;
                pointer_3[44] = value_12;
                if (value_12 <= 0) {
                    LOW32(value_21) = value_39;
                    value_5 = (uint32)pointer_9;
                    goto LABEL_43;
                }
                pointer_3[43] += value_12;
                value_8 += value_12;
                value_7 = value_10;
                if (value_10)
                    break;
                if (value_8 > 0x7FFFE) {
                    LOW8(value_21) = 0;
                LABEL_41:
                    pointer_6 = pointer_8;
                    goto LABEL_50;
                }
            }
            value_5 = (uint32)(value_12 + (uint32)pointer_9);
            if (!arg_5)
                break;
            value_14 = (value_5 & 0xFFFFFFF0) - 16;
            if ((value_5 & 0xFFFFFFF0) == 0)
                value_14 = 0;
            if ((value_5 & 0xFFFFFFF0) != (uint32)value_5)
                value_14 = value_5 & 0xFFFFFFF0;
            value_9 = value_12 + (uint32)pointer_9;
            if (value_14) {
                value_1 = arg_6;
                value_15 = (uint32)(value_13 + (uint32)pointer_9);
                br_aes_ct_cbcdec_run(buffer_1, arg_6, src, value_14);
                value_5 = value_15;
                goto LABEL_28;
            }
        }
        value_9 = 0;
        value_14 = value_5;
        if (!(uint32)value_5)
            continue;
        break;
    }
LABEL_28:
    if (pointer_3[4]) {
        LOW8(value_21) = 1;
        goto LABEL_41;
    }
    value_33 = value_14;
    value_16 = value_14;
    LOW32(value_21) = value_37;
    pointer_9 = pointer_3;
    value_31 = value_5;
    value_17 = *(uint64 *)((char *)pointer_3 + value_30);
    pointer_5 = src;
    value_34 = value_17;
    while (1) {
        value_1 = (int64)pointer_9;
        value_18 = value_36 & *(uint32 *)((uint8 *)pointer_9 + value_35);
        value_7 = (uint32)(value_21 + *(uint32 *)((char *)pointer_9 + value_29) - *(uint32 *)((char *)pointer_9 + value_35));
        value_19 = value_21 + *(uint32 *)((char *)pointer_9 + value_29) - *(uint32 *)((char *)pointer_9 + value_35);
        if (value_16 < (uint32)value_7)
            value_19 = value_16;
        if (*((uint32 *)pointer_9 + 4))
            break;
        if ((uint32)value_7) {
            value_21 = (uint32)value_37 - value_18;
            if (value_19 < (uint32)value_21)
                value_21 = value_19;
            memcpy((void *)(value_34 + value_18), pointer_5, value_21);
            pointer_5 += value_21;
            value_16 -= value_21;
            *(uint32 *)((char *)pointer_9 + value_35) += value_21;
            LOW32(value_21) = value_37;
            if (!value_16) {
            LABEL_38:
                value_20 = value_31 - value_33;
                value_1 = (int64)&src[value_33];
                memmove(src, (void *)value_1, (uint32)value_31 - value_33);
                value_7 = value_38;
                pointer_3 = pointer_9;
                value_9 = value_20;
                goto LABEL_12;
            }
        } else {
            usleep(0x1388u);
            if (!value_16)
                goto LABEL_38;
        }
    }
    value_5 = value_31;
    pointer_3 = pointer_9;
    LOW8(value_21) = 1;
LABEL_43:
    pointer_6 = pointer_8;
    LOW8(value_7) = arg_5 != 0;
    value_22 = arg_5 != 0 && value_13 == 0;
    if (value_22 && (uint32)value_5 == 16) {
        if (!pointer_3[4]) {
            value_1 = arg_6;
            pointer_9 = src;
            br_aes_ct_cbcdec_run(buffer_1, arg_6, src, 16);
            value_13 = 0;
            value_7 = (uint32)value_27 - 1;
            if ((uint8)(value_27 - 1) <= 0xFu && value_27 != 16) {
                value_39 = value_21;
                value_24 = 16 - value_27;
                value_34 = *(uint64 *)((char *)pointer_3 + value_30);
                while (1) {
                    value_25 = *(uint32 *)((char *)pointer_3 + value_35);
                    value_7 = (uint32)(value_37 + *(uint32 *)((char *)pointer_3 + value_29) - value_25);
                    value_26 = value_36 & value_25;
                    value_5 = (uint32)value_7;
                    if (value_24 < (uint32)value_7)
                        value_5 = value_24;
                    if (pointer_3[4])
                        goto LABEL_41;
                    if ((uint32)value_7) {
                        value_21 = (uint32)value_37 - value_26;
                        value_38 = value_24;
                        text_1 = (char *)pointer_9;
                        if ((uint32)value_5 < (uint32)value_21)
                            value_21 = (uint32)value_5;
                        value_1 = (int64)pointer_9;
                        memcpy((void *)(value_34 + value_26), pointer_9, value_21);
                        *(uint32 *)((char *)pointer_3 + value_35) += value_21;
                        pointer_9 = &text_1[value_21];
                        value_24 = value_38 - value_21;
                        LOW8(value_21) = value_39;
                        if (!value_24)
                            goto LABEL_41;
                    } else {
                        usleep(0x1388u);
                        if (!value_24)
                            goto LABEL_41;
                    }
                }
            }
            goto LABEL_50;
        }
        value_5 = 16;
        value_22 = 1;
    }
    if (value_22 && (uint32)value_5)
        value_13 = pointer_3[4] == 0 ? -1 : value_13;
LABEL_50:
    value_23 = (uint32)pointer_3[40];
    pointer_3[40] = -1;
    if ((int)value_23 >= 0) {
        (*(void (**)(int64, int64, int64, int64))&ymmword_4DF0B58.m256_f32[6])(value_23, value_1, value_5, value_7);
        http_delete_connection_v1003((uint32)pointer_3[41]);
    }
    if (!(uint8)value_21)
        AT(uint8, value_28, value_8) = 0;
    if (pointer_6)
        *pointer_6 = value_8;
    result = 4294967196LL;
    if (!*pointer_7)
        return (value_13 < 0) & (uint8)((value_8 == 0) | value_21);
    return result;
}

extern Vec256 ymmword_4DF0B58;

// Downloads one media segment into the stream buffer, handling decryption and errors.
int64 stream_hls_segment(int64 arg_1, int64 arg_2, char *text_1, uint32 arg_3, uint64 *pointer_1, uint64 arg_4, uint32 *pointer_2,
                         uint32 *pointer_3) {
    uint64 value_1, value_14;
    int64 value_2, value_3, value_4, value_5, value_15, value_17;
    uint32 current_url_to_buffer, url_to_buffer, http_request, value_20;
    int value_6, value_7, i, value_8, value_9, value_11, value_12, value_16, value_19;
    bool value_10, value_13;
    int128 wide_1, wide_2;
    char value_18;
    char *text_2;
    void *pointer_4;
    void *pointer_5;
    uint8 *pointer_6;
    uint8 *pointer_7;
    char buffer_1[8192];
    char s1[8192];
    uint64 *pointer_8;
    char *text_3;
    char *s2;

    value_1 = *pointer_1;
    value_20 = arg_3;
    text_3 = text_1;
    pointer_8 = pointer_1;
    value_17 = 0;
    value_14 = arg_4;
    if (value_1 < arg_4) {
        value_2 = AT(uint64, arg_2, 32);
        if (value_1 < value_2 + (uint64)AT(uint32, arg_2, 40)) {
            text_2 = (char *)(arg_1 + 65760);
            value_17 = 0;
            value_15 = arg_2;
            s2 = (char *)(arg_1 + ((uint64)value_20 << 13) + 90536);
            while (1) {
                if (AT(uint32, arg_1, 16))
                    return value_17;
                value_19 = 0;
                wide_2 = 0u;
                value_3 = arg_2 + 48;
                value_4 = 48 * (value_1 - value_2);
                pointer_4 = *(void **)(arg_2 + 48 + value_4 + 8);
                value_5 = value_3 + value_4;
                if (pointer_4) {
                    if (!(uint32)resolve_redirect_url(text_3, pointer_4, text_2)) {
                        if ((uint32)((int (*)())strcmp)(text_2)) {
                            snprintf(s2, 0x2000u, "%s", text_2);
                            url_to_buffer =
                                fetch_url_to_buffer(arg_1, (uint32)text_2, (uint32)text_2, value_20, 0, (uint32)&value_19, 0, 0);
                            if (url_to_buffer) {
                                current_url_to_buffer = url_to_buffer;
                                *s2 = 0;
                                goto LABEL_27;
                            }
                        }
                    }
                }
                pointer_5 = *(void **)(value_5 + 16);
                if (!pointer_5)
                    goto LABEL_19;
                current_url_to_buffer = 4;
                if (!(uint32)resolve_redirect_url(text_3, pointer_5, s1))
                    break;
            LABEL_9:
                if (AT(uint8, value_5, 29)) {
                    wide_2 = AT(uint128, value_5, 30);
                    if (current_url_to_buffer)
                        goto LABEL_27;
                } else {
                    *(uint64 *)&wide_2 = 0;
                    BYTE8(wide_2) = HIGH8(value_1);
                    BYTE9(wide_2) = BYTE6(value_1);
                    BYTE10(wide_2) = BYTE5(value_1);
                    BYTE11(wide_2) = BYTE4(value_1);
                    BYTE12(wide_2) = BYTE3(value_1);
                    BYTE13(wide_2) = BYTE2(value_1);
                    BYTE14(wide_2) = BYTE1(value_1);
                    HIGH8(wide_2) = value_1;
                    if (current_url_to_buffer)
                        goto LABEL_27;
                }
            LABEL_19:
                if ((uint32)resolve_redirect_url(text_3, *(void **)value_5, text_2))
                    return 4;
                wide_1 = wide_2;
                pointer_6 = *(uint8 **)(value_5 + 16);
                if (pointer_6)
                    pointer_6 = &((uint8 *)0x1E1A7LL)[arg_1 + 1];
                current_url_to_buffer =
                    fetch_url_to_buffer(arg_1, (uint32)text_2, (uint32)text_2, value_20, 0, (uint32)&value_19, pointer_6, &wide_2);
                value_6 = AT(uint32, arg_1, 16);
                if (!current_url_to_buffer) {
                    if (value_6)
                        return 0;
                LABEL_32:
                    *pointer_2 = 0;
                    goto LABEL_33;
                }
                if (!(value_19 | value_6)) {
                    wide_2 = wide_1;
                    pointer_7 = *(uint8 **)(value_5 + 16);
                    if (pointer_7)
                        pointer_7 = &((uint8 *)0x1E1A7LL)[arg_1 + 1];
                    current_url_to_buffer =
                        fetch_url_to_buffer(arg_1, (uint32)text_2, (uint32)text_2, value_20, 0, (uint32)&value_19, pointer_7, &wide_2);
                }
            LABEL_27:
                if (AT(uint32, arg_1, 16))
                    return 0;
                if (!current_url_to_buffer)
                    goto LABEL_32;
                value_7 = (*pointer_2)++;
                if (value_7 > 1)
                    return current_url_to_buffer;
            LABEL_33:
                *pointer_8 = ++value_1;
                *pointer_3 = 1;
                if (value_1 < value_14) {
                    arg_2 = value_15;
                    value_2 = AT(uint64, value_15, 32);
                    if (value_1 < value_2 + (uint64)AT(uint32, value_15, 40))
                        continue;
                }
                return value_17;
            }
            if (!(uint32)((int (*)())strcmp)(s1)) {
                current_url_to_buffer = 0;
                goto LABEL_9;
            }
            http_request = open_http_request_d8090(arg_1 + 160, s1, buffer_1, &value_16, arg_1 + 16);
            if (http_request) {
                current_url_to_buffer = http_request;
                AT(uint32, arg_1, 40) = value_16;
                goto LABEL_9;
            }
            for (i = 0; i < 16; i += value_8) {
                if (AT(int, arg_1, 160) < 0) {
                    ++AT(uint32, arg_1, 168);
                    AT(uint32, arg_1, 176) = -1;
                LABEL_46:
                    value_10 = 1;
                    goto LABEL_47;
                }
                value_8 = (*(int64(**)(uint64, uint8 *, uint64)) & ymmword_4DF0B58.m256_f32[2])(
                    AT(uint32, arg_1, 160), &((uint8 *)0x1E1A7LL)[arg_1 + 1 + (uint32)i], (uint32)(16 - i));
                value_9 = AT(uint32, arg_1, 168);
                AT(uint32, arg_1, 168) = value_9 + 1;
                AT(uint32, arg_1, 176) = value_8;
                if (value_8 <= 0)
                    goto LABEL_46;
                AT(uint32, arg_1, 172) += value_8;
            }
            value_10 = 1;
            if (i != 16)
                goto LABEL_47;
            if (AT(int, arg_1, 160) < 0) {
                AT(uint32, arg_1, 168) = value_9 + 2;
                AT(uint32, arg_1, 176) = -1;
            } else {
                value_11 = (*(int64(**)(uint64, char *, int64)) & ymmword_4DF0B58.m256_f32[2])(AT(uint32, arg_1, 160), &value_18, 1);
                ++AT(uint32, arg_1, 168);
                AT(uint32, arg_1, 176) = value_11;
                if (value_11 <= 0)
                    goto LABEL_53;
                AT(uint32, arg_1, 172) += value_11;
            }
            value_11 = -1;
        LABEL_53:
            value_10 = value_11 != 0;
        LABEL_47:
            value_12 = AT(uint32, arg_1, 160);
            AT(uint32, arg_1, 160) = -1;
            if (value_12 >= 0) {
                value_13 = value_10;
                (*(void (**)(void))&ymmword_4DF0B58.m256_f32[6])();
                http_delete_connection_v1003(AT(uint32, arg_1, 164));
                value_10 = value_13;
            }
            current_url_to_buffer = 4;
            if (!value_10) {
                current_url_to_buffer = 0;
                snprintf((char *)(arg_1 + 115112), 0x2000u, "%s", s1);
            }
            goto LABEL_9;
        }
    }
    return value_17;
}

// Fetches and parses a playlist with a few retries and a fallback address.
int64 load_hls_playlist(int64 arg_1, char *text_1, const char *text_2, int arg_2, uint8 *pointer_1, uint32 *pointer_2) {
    int value_1, value_2, value_4;
    uint32 value_3, url_to_buffer, i;
    char *text_3;

    value_1 = (int)text_1;
    value_2 = 0;
    value_3 = -100;
    text_3 = text_2;
    while (1) {
        value_4 = arg_2;
        if ((value_2 & 1) == 0)
            value_4 = value_1;
        url_to_buffer = fetch_url_to_buffer(arg_1, value_4, (uint32)text_2, 0, (uint32)pointer_1, 0, 0, 0);
        if (!url_to_buffer && !(uint32)parse_hls_playlist_dd230(pointer_1, pointer_2) && !*pointer_2)
            break;
        if (AT(uint32, arg_1, 16))
            return value_3;
        if (value_2 == 4) {
            value_3 = 4;
            if (url_to_buffer)
                return url_to_buffer;
            return value_3;
        }
        for (i = 1010; i > 0xA; i -= 10) {
            if (AT(uint32, arg_1, 16))
                break;
            usleep(0x2710u);
        }
        ++value_2;
        LOW32(text_2) = (uint32)text_3;
        value_1 = (int)text_1;
        if (AT(uint32, arg_1, 16))
            return value_3;
    }
    value_3 = 0;
    if (text_1 != text_3)
        snprintf(text_1, 0x2000u, "%s", text_3);
    return value_3;
}

// Returns the quoted value of a named attribute in a playlist line.
const char *get_hls_attribute(char *haystack, char *needle) {
    uint64 value_1, value_3;
    int64 value_2;
    char *text_1;
    char *value_4;
    char *text_2;

    value_1 = strlen(needle);
    text_1 = strstr(haystack, needle);
    if (!text_1)
        return 0;
    value_2 = 0x400100100000000LL;
    while (1) {
        if (text_1 == haystack || (value_3 = (uint8) * (text_1 - 1), value_3 <= 0x3A) && _bittest64(&value_2, value_3)) {
            if (text_1[value_1] == 61)
                break;
        }
        text_1 = strstr(&text_1[value_1], needle);
        if (!text_1)
            return 0;
    }
    if (text_1[value_1 + 1] != 34)
        return 0;
    value_4 = &text_1[value_1 + 2];
    text_2 = strchr(value_4, 34);
    if (!text_2)
        return 0;
    *text_2 = 0;
    return value_4;
}

// Converts a 0x hexadecimal string into 16 bytes.
int64 parse_hls_key_iv(void *pointer_1, int64 arg_1) {
    int64 result;
    uint64 value_1, value_3, value_10;
    char value_2, value_4, value_5, value_7, value_8, value_9;
    bool value_6;
    uint8 *pointer_2;

    result = 0xFFFFFFFFLL;
    if (pointer_1) {
        if (*(uint8 *)pointer_1 == 48 && (*((uint8 *)pointer_1 + 1) & 0xDF) == 0x58) {
            value_1 = strspn((char *)pointer_1 + 2, "0123456789abcdefABCDEF");
            result = 0xFFFFFFFFLL;
            if (value_1 - 33 >= 0xFFFFFFFFFFFFFFE0LL) {
                result = 0;
                value_2 = 0;
                value_3 = 0;
                pointer_2 = pointer_1;
                *(uint128 *)arg_1 = 0u;
                do {
                    value_4 = pointer_2[value_1 + 1];
                    value_5 = (value_4 | 0x20) - 87;
                    value_6 = value_4 < 58;
                    value_7 = value_4 - 48;
                    value_8 = value_5;
                    if (value_6)
                        value_8 = value_7;
                    value_9 = value_2;
                    value_10 = value_3++ >> 1;
                    value_2 += 4;
                    *(uint8 *)(arg_1 - value_10 + 15) |= value_8 << (value_9 & 4);
                    --value_1;
                } while (value_1);
            }
        }
    }
    return result;
}
