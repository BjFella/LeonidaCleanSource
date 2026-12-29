// ============================================================================
//  Online Protocol
//  Builds, sends and reads the packets of the online and realtime sessions.
//
//  In this file:
//    Sending To Server                            3
//    Server Messages                              4
//    Realtime Sending                             6
//    Realtime Receiving                           6
//    Checking Received Data                       3
//    Built Again For Game 1.003.001               23
// ============================================================================

#include "functions.h"

// ============================================================================
//  Sending To Server
// ============================================================================

// Picks a transport and sends the first handshake packet.
int64 send_connect_request(int64 arg_1) {
    char value_1;
    int current_online_connect_server_index, value_2, current_online_connect_server_index_2;
    int64 result, value_3;
    bool server_transport;

    value_1 = BYTE1(online_server_index);
    current_online_connect_server_index = (uint8)online_connect_server_index;
    value_2 = BYTE1(online_server_index);
    if (_bittest(&value_2, (uint8)online_connect_server_index)) {
        if ((online_server_index & 0x200) != 0)
            goto LABEL_13;
        goto LABEL_3;
    }
    BYTE1(online_server_index) |= 1 << online_connect_server_index;
    if (!has_server_value_changed)
        connect_reply_server_value = connect_expected_server_value;
    if ((uint32)start_server_transport((uint8)online_connect_server_index)) {
        current_online_connect_server_index_2 = 1;
        if (current_online_connect_server_index == 1)
            goto LABEL_23;
        goto LABEL_22;
    }
    value_1 = BYTE1(online_server_index);
    LOW8(value_2) = BYTE1(online_server_index);
    if ((online_server_index & 0x200) == 0) {
    LABEL_3:
        BYTE1(online_server_index) = value_1 | 2;
        if (!has_server_value_changed)
            connect_reply_server_value = connect_expected_server_value;
        current_online_connect_server_index_2 = 1;
        if ((uint32)start_server_transport(1))
            goto LABEL_23;
        value_1 = BYTE1(online_server_index);
        LOW8(value_2) = BYTE1(online_server_index);
    }
LABEL_13:
    if ((value_2 & 4) == 0) {
        BYTE1(online_server_index) = value_1 | 4;
        if (!has_server_value_changed)
            connect_reply_server_value = connect_expected_server_value;
        current_online_connect_server_index = 2;
        if ((uint32)start_server_transport(2))
            goto LABEL_22;
        value_1 = BYTE1(online_server_index);
        LOW8(value_2) = BYTE1(online_server_index);
    }
    result = 0;
    if ((value_2 & 8) == 0) {
        BYTE1(online_server_index) = value_1 | 8;
        if (!has_server_value_changed)
            connect_reply_server_value = connect_expected_server_value;
        current_online_connect_server_index = 3;
        server_transport = (uint32)start_server_transport(3) == 0;
        result = 0;
        if (!server_transport) {
        LABEL_22:
            current_online_connect_server_index_2 = current_online_connect_server_index;
            log_printf("vi2gether: trying %s");
        LABEL_23:
            value_3 = *(uint16 *)((char *)&pointer_a36200 + (uint32)(16 * current_online_connect_server_index_2) + 10);
            online_connect_packet_tail = 0u;
            online_send_sequence = 1u;
            online_connect_sent_at = arg_1;
            online_next_connect_at = arg_1 + value_3;
            sendto(online_server_socket, &online_connect_packet, 0x60u, 0, &addr, 0x10u);
            return 1;
        }
    }
    return result;
}

// Encrypts a message and sends it to the server.
char send_encrypted_packet(void *pointer_1, int arg_1, int64 arg_2) {
    int current_online_server_socket, value_2, value_4;
    char result;
    int64 value_1;
    uint32 value_3;
    int16 current_online_session_id;
    uint8 buf[2];
    uint8 dest[1200];
    uint32 buffer_1[14];

    current_online_server_socket = online_server_socket;
    result = (int)arg_2 >= 1177;
    if (is_online_connected == 2 && online_server_socket >= 0 && (int)arg_2 < 1177 && HIGH32(online_session_id) < 0xFFFFFF00) {
        value_1 = (int)arg_2;
        buf[0] = (uint8)pointer_1;
        value_2 = HIGH32(online_session_id) + 1;
        value_3 = arg_2;
        buf[1] = 3;
        HIGH32(online_session_id) = value_2;
        current_online_session_id = online_session_id;
        value_4 = value_2;
        memcpy(dest, *(void **)&arg_1, (int)arg_2);
        buffer_1[0] = 0;
        buffer_1[2] = 0;
        buffer_1[1] = value_2;
        chacha20_xor(dest, value_3, &online_send_key, buffer_1);
        poly1305_aead_tag(&dest[value_1], &online_send_key, buffer_1, buf, 8, dest, value_3);
        return sendto(current_online_server_socket, buf, (int)(value_3 + 24), 0, &addr, 0x10u);
    }
    return result;
}

extern _UNKNOWN loc_2A;

// Probably: sends a server message of type 42.
int64 send_packet_type_42(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    LOW8(result) = send_encrypted_packet(&loc_2A, arg_2, arg_3);
    return result;
}

// ============================================================================
//  Server Messages
// ============================================================================

extern Vec256 ymmword_36C1320;
extern Vec256 ymmword_36C1300;

// Reads the member list after a rejoin and matches the players.
char handle_rejoin_member_list(int arg_1) {
    int value_1, value_2;
    uint32 value_3;
    int64 value_4, value_5, value_6, value_7, value_8;
    int128 wide_1, wide_2;
    char result;
    uint64 value_9;
    int64 *pointer_1;

    value_1 = arg_1 - 8;
    value_2 = arg_1 + 23;
    if (value_1 >= 0)
        value_2 = value_1;
    if (value_2 >> 5 != BYTE4(online_packet_header))
        return finish_session_rejoin(-13, 3);
    value_3 = (uint32)session_member_capacity >> 5;
    if ((uint32)session_member_capacity >> 5 >= BYTE4(online_packet_header))
        value_3 = BYTE4(online_packet_header);
    memcpy(&value_6, (char *)&online_packet_header + 8, 32 * value_3);
    if (value_3) {
        value_4 = value_3;
        pointer_1 = &value_7;
        do {
            sanitize_player_name(&wide_2, pointer_1, 24);
            wide_1 = wide_2;
            *(uint128 *)pointer_1 = wide_1;
            pointer_1 += 4;
            --value_4;
        } while (value_4);
    }
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct(0x9200000020uLL, &value_8, 0x10u, 0)) {
        LABEL_11:
            menu_arena_size = 0;
            return finish_session_rejoin(-13, 3);
        }
    } else if ((uint32)read_game_memory((void *)pid, 0x20u, &value_8, 16)) {
        goto LABEL_11;
    }
    menu_arena_start_address = value_8;
    value_5 = 0;
    if (value_9 < 0x1000001)
        value_5 = value_9;
    menu_arena_size = value_5;
    if (value_9 >= 0x1000001 || value_3 && (uint32)write_online_box(6, session_member_list_address, &value_6, 32 * value_3))
        return finish_session_rejoin(-13, 3);
    LOW16(ymmword_36C1320.m256_f32[1]) = value_3;
    HIGH16(ymmword_36C1320.m256_f32[1]) = WORD1(online_packet_header);
    ++LOW32(ymmword_36C1320.m256_f32[2]);
    result = session_phase;
    if (rejoin_deadline_at != 0 && (uint8)session_phase != 0) {
        session_phase = 0;
        result = log_printf("vi2gether: back in the session");
        BYTE2(ymmword_36C1300.m256_f32[1]) &= ~0x20u;
        rejoin_deadline_at = 0;
    } else if (LOW32(ymmword_36C1300.m256_f32[4]) == 1) {
        result = session_phase - 5;
        ymmword_36C1300.m256_f32[4] = 0.0;
        if ((uint8)(session_phase - 5) <= 0xFDu)
            session_descriptor = 0u;
        session_phase = 0;
    }
    return result;
}

// Applies the server's player list and session rules.
char handle_roster_packet(int arg_1, int64 arg_2) {
    int64 current_roster_packet_session, value_1, current_roster_update_stamp, value_2, current_roster_member_total_2, value_4, value_6,
        value_7, value_8, value_9, value_12, value_13, value_14, value_16;
    int64 value_19, value_20, current_roster_packet_session_2;
    uint16 current_roster_packet_sequence, value_3, current_roster_packet_sequence_3, current_roster_packet_sequence_4;
    char current_roster_packet_counts, current_roster_packet_counts_2;
    uint8 current_roster_member_total, value_18;
    int16 value_5;
    uint32 value_10;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_27, wide_28, wide_29, wide_30;
    int128 wide_31, wide_32, wide_33;
    uint64 value_11;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_10, vector_11, vector_12, vector_13, vector_14;
    Vec256 vector_6, vector_7, vector_8, vector_9;
    uint128 wide_25, wide_26;
    bool value_15;
    BOOL value_17;
    int current_roster_packet_sequence_2, current_session_member_count;
    int *pointer_1;
    uint16 *pointer_2;
    uint16 *pointer_3;
    char *text;

    current_roster_packet_session = roster_packet_session;
    LOW32(value_1) = (arg_1 - 20) / 26;
    if ((uint32)value_1 == roster_packet_session) {
        if (HIGH32(online_session_status)) {
            LOW8(value_1) = online_session_status;
            if ((uint32)online_session_status != 3) {
                if ((uint32)online_session_status) {
                    LOW8(value_1) = online_packet_header;
                    if (online_packet_header == own_session_member_id) {
                        current_roster_packet_counts_2 = roster_packet_counts;
                        LOW8(value_1) = roster_packet_first_index >= (uint8)roster_packet_counts;
                        if (roster_packet_first_index < (uint8)roster_packet_counts && (uint8)roster_packet_counts < 0x41u &&
                            HIGH8(roster_packet_counts) < 0x41u) {
                            current_roster_packet_sequence = roster_packet_sequence;
                            if (!has_roster_sequence || (LOW8(value_1) = roster_packet_sequence - last_roster_sequence,
                                                         (int16)(roster_packet_sequence - last_roster_sequence) > 0)) {
                                LOW8(value_1) = ((int *)&session_member_table)[0];
                                current_roster_packet_sequence_4 = roster_packet_sequence;
                                current_roster_packet_session_2 = roster_packet_session;
                                if (((int *)&session_member_table)[0] == JOIN32(roster_packet_counts, roster_packet_sequence)) {
                                    current_roster_update_stamp = roster_update_stamp;
                                    if (_bittest64(&current_roster_update_stamp, roster_packet_first_index))
                                        return value_1;
                                } else {
                                    LOW8(value_1) = (int16)(roster_packet_sequence - LOW16(((int *)&session_member_table)[0])) < 0;
                                    if (((uint8)value_1 & (BYTE2(((int *)&session_member_table)[0]) != 0)) != 0)
                                        return value_1;
                                    current_roster_update_stamp = 0;
                                    memset(session_member_table, 0, 0x810u);
                                    current_roster_packet_sequence = roster_packet_sequence;
                                    current_roster_packet_session = roster_packet_session;
                                    LOW8(value_1) = roster_packet_counts;
                                    LOW16(((int *)&session_member_table)[0]) = roster_packet_sequence;
                                    HIGH16(((int *)&session_member_table)[0]) = roster_packet_counts;
                                    if (_bittest64(&current_roster_update_stamp, roster_packet_first_index))
                                        return value_1;
                                }
                                current_roster_packet_counts = roster_packet_counts;
                                value_1 = 1LL << roster_packet_first_index;
                                if (current_roster_packet_session) {
                                    value_20 = 1LL << roster_packet_first_index;
                                    current_roster_member_total = roster_member_total;
                                    value_2 = 0;
                                    current_session_member_count = session_member_count;
                                    value_19 = 32LL * (uint32)session_member_count;
                                    do {
                                        LOW32(current_roster_member_total_2) = 0;
                                        value_3 = (uint8)online_receive_buffer[26 * value_2 + 28];
                                        if (current_roster_member_total) {
                                            pointer_1 = &((int *)&session_member_table)[8 * current_roster_member_total - 4];
                                            current_roster_member_total_2 = current_roster_member_total;
                                            while (*(uint16 *)pointer_1 >= value_3) {
                                                pointer_1 -= 8;
                                                if (!--current_roster_member_total_2) {
                                                    LOW32(current_roster_member_total_2) = 0;
                                                    break;
                                                }
                                            }
                                        }
                                        if ((uint8)value_3 && current_roster_member_total != 64 &&
                                            (current_roster_member_total <= (int)current_roster_member_total_2 ||
                                             LOW16(((int *)&session_member_table)[8 * (uint32)current_roster_member_total_2 + 4]) !=
                                                 value_3)) {
                                            value_4 = 8LL * (uint32)current_roster_member_total_2;
                                            memmove(&((int *)&session_member_table)[value_4 + 12],
                                                    &((int *)&session_member_table)[value_4 + 4],
                                                    32LL * (current_roster_member_total - (int)current_roster_member_total_2));
                                            LOW8(roster_member_total) = current_roster_member_total + 1;
                                            *(uint64 *)&((int *)&session_member_table)[value_4 + 4] = 0;
                                            LOW16(((int *)&session_member_table)[value_4 + 4]) = value_3;
                                            sanitize_player_name((int64) & ((int *)&session_member_table)[value_4 + 6],
                                                                 (int64)&online_receive_buffer[26 * value_2 + 30], 24);
                                            value_5 = -1;
                                            if (current_session_member_count <= 0) {
                                                current_roster_packet_sequence = current_roster_packet_sequence_4;
                                                current_roster_packet_session = current_roster_packet_session_2;
                                            } else {
                                                current_roster_packet_sequence = current_roster_packet_sequence_4;
                                                current_roster_packet_session = current_roster_packet_session_2;
                                                value_6 = 0;
                                                while (*(uint16 *)((char *)&session_member_slots + value_6) != value_3) {
                                                    value_6 += 32;
                                                    if (value_19 == value_6)
                                                        goto LABEL_17;
                                                }
                                                value_5 = *(uint16 *)((char *)&session_member_slots + value_6 + 2);
                                            }
                                        LABEL_17:
                                            current_roster_member_total = roster_member_total;
                                            HIGH16(((int *)&session_member_table)[value_4 + 4]) = value_5;
                                        }
                                        ++value_2;
                                    } while (value_2 != current_roster_packet_session);
                                    current_roster_update_stamp = roster_update_stamp;
                                    current_roster_packet_counts = current_roster_packet_counts_2;
                                    value_1 = value_20;
                                }
                                value_7 = value_1 | current_roster_update_stamp;
                                LOW8(value_1) = -1;
                                roster_update_stamp = value_7;
                                value_8 = ~(-1LL << current_roster_packet_counts);
                                if (current_roster_packet_counts_2 == 64)
                                    value_8 = -1;
                                if (value_7 == value_8) {
                                    if (!(uint8)roster_member_total)
                                        goto LABEL_60;
                                    if ((uint8)roster_member_total < 4u) {
                                        value_9 = 0;
                                        value_10 = 0;
                                        goto LABEL_50;
                                    }
                                    if ((uint8)roster_member_total >= 0x20u) {
                                        wide_1 = 0u;
                                        wide_2 = 0u;
                                        value_11 = 0;
                                        wide_3 = 0u;
                                        wide_4 = 0u;
                                        wide_5 = 0u;
                                        wide_6 = 0u;
                                        wide_7 = 0u;
                                        wide_8 = 0u;
                                        value_9 = (uint8)roster_member_total & 0xE0;
                                        vector_1 = v_pbroadcastw((Vec128)own_roster_id);
                                        do {
                                            vector_2 = v_pinsrw(
                                                v_pinsrw(
                                                    v_pinsrw(
                                                        v_pinsrw(
                                                            v_pinsrw(
                                                                v_pinsrw(
                                                                    v_pinsrw(
                                                                        (Vec128)(uint32)((int *)&session_member_table)[value_11 / 4 + 4],
                                                                        (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 12]),
                                                                        1),
                                                                    (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 20]), 2),
                                                                (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 28]), 3),
                                                            (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 36]), 4),
                                                        (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 44]), 5),
                                                    (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 52]), 6),
                                                (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 60]), 7);
                                            vector_3 = v_pinsrw(
                                                v_pinsrw(
                                                    v_pinsrw(
                                                        v_pinsrw(
                                                            v_pinsrw(
                                                                v_pinsrw(
                                                                    v_pinsrw(
                                                                        (Vec128)(uint32)((int *)&session_member_table)[value_11 / 4 + 68],
                                                                        (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 76]),
                                                                        1),
                                                                    (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 84]), 2),
                                                                (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 92]), 3),
                                                            (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 100]), 4),
                                                        (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 108]), 5),
                                                    (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 116]), 6),
                                                (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 124]), 7);
                                            vector_4 = v_pinsrw(
                                                v_pinsrw(
                                                    v_pinsrw(
                                                        v_pinsrw(
                                                            v_pinsrw(
                                                                v_pinsrw(
                                                                    v_pinsrw(
                                                                        (Vec128)(uint32)((int *)&session_member_table)[value_11 / 4 + 132],
                                                                        (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 140]),
                                                                        1),
                                                                    (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 148]), 2),
                                                                (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 156]), 3),
                                                            (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 164]), 4),
                                                        (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 172]), 5),
                                                    (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 180]), 6),
                                                (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 188]), 7);
                                            vector_5 = v_pinsrw(
                                                v_pinsrw(
                                                    v_pinsrw(
                                                        v_pinsrw(
                                                            v_pinsrw(
                                                                v_pinsrw(
                                                                    v_pinsrw(
                                                                        (Vec128)(uint32)((int *)&session_member_table)[value_11 / 4 + 196],
                                                                        (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 204]),
                                                                        1),
                                                                    (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 212]), 2),
                                                                (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 220]), 3),
                                                            (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 228]), 4),
                                                        (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 236]), 5),
                                                    (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 244]), 6),
                                                (Vec128)LOW16(((int *)&session_member_table)[value_11 / 4 + 252]), 7);
                                            value_11 += 1024LL;
                                            vector_6 = v256_pmovzxwd(v_pcmpeqw(vector_2, vector_1));
                                            *(uint64 *)&wide_9 = vector_6.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_9 + 1) = vector_6.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_10 = vector_6.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_10 + 1) = vector_6.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_6.m256i_i8 = wide_9;
                                            *(uint128 *)&vector_6.m256i_u64[2] = wide_10;
                                            *(uint64 *)&wide_11 = wide_1 | wide_9;
                                            *((uint64 *)&wide_11 + 1) = *((uint64 *)&wide_1 + 1) | vector_6.m256i_i64[1];
                                            *(uint64 *)&wide_12 = wide_2 | wide_10;
                                            *((uint64 *)&wide_12 + 1) = *((uint64 *)&wide_2 + 1) | vector_6.m256i_i64[3];
                                            wide_1 = wide_11;
                                            wide_2 = wide_12;
                                            vector_7 = v256_pmovzxwd(v_pcmpeqw(vector_3, vector_1));
                                            *(uint64 *)&wide_13 = vector_7.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_13 + 1) = vector_7.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_14 = vector_7.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_14 + 1) = vector_7.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_7.m256i_i8 = wide_13;
                                            *(uint128 *)&vector_7.m256i_u64[2] = wide_14;
                                            *(uint64 *)&wide_15 = wide_3 | wide_13;
                                            *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_3 + 1) | vector_7.m256i_i64[1];
                                            *(uint64 *)&wide_16 = wide_4 | wide_14;
                                            *((uint64 *)&wide_16 + 1) = *((uint64 *)&wide_4 + 1) | vector_7.m256i_i64[3];
                                            wide_3 = wide_15;
                                            wide_4 = wide_16;
                                            vector_8 = v256_pmovzxwd(v_pcmpeqw(vector_4, vector_1));
                                            *(uint64 *)&wide_17 = vector_8.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_17 + 1) = vector_8.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_18 = vector_8.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_18 + 1) = vector_8.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_8.m256i_i8 = wide_17;
                                            *(uint128 *)&vector_8.m256i_u64[2] = wide_18;
                                            *(uint64 *)&wide_19 = wide_5 | wide_17;
                                            *((uint64 *)&wide_19 + 1) = *((uint64 *)&wide_5 + 1) | vector_8.m256i_i64[1];
                                            *(uint64 *)&wide_20 = wide_6 | wide_18;
                                            *((uint64 *)&wide_20 + 1) = *((uint64 *)&wide_6 + 1) | vector_8.m256i_i64[3];
                                            wide_5 = wide_19;
                                            wide_6 = wide_20;
                                            vector_9 = v256_pmovzxwd(v_pcmpeqw(vector_5, vector_1));
                                            *(uint64 *)&wide_21 = vector_9.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_21 + 1) = vector_9.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_22 = vector_9.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_22 + 1) = vector_9.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_9.m256i_i8 = wide_21;
                                            *(uint128 *)&vector_9.m256i_u64[2] = wide_22;
                                            *(uint64 *)&wide_23 = wide_7 | wide_21;
                                            *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_7 + 1) | vector_9.m256i_i64[1];
                                            *(uint64 *)&wide_24 = wide_8 | wide_22;
                                            *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_8 + 1) | vector_9.m256i_i64[3];
                                            wide_7 = wide_23;
                                            wide_8 = wide_24;
                                        } while ((uint8)roster_member_total >> 5 << 10 != value_11);
                                        wide_25 = JOIN128(*((uint64 *)&wide_3 + 1), wide_15) | JOIN128(*((uint64 *)&wide_1 + 1), wide_11);
                                        wide_26 = JOIN128(*((uint64 *)&wide_4 + 1), wide_16) | JOIN128(*((uint64 *)&wide_2 + 1), wide_12);
                                        *(uint64 *)&wide_29 = wide_19 | wide_15 | wide_11;
                                        *((uint64 *)&wide_29 + 1) = *((uint64 *)&wide_5 + 1) | *((uint64 *)&wide_25 + 1);
                                        *(uint64 *)&wide_30 = wide_20 | wide_16 | wide_12;
                                        *((uint64 *)&wide_30 + 1) = *((uint64 *)&wide_6 + 1) | *((uint64 *)&wide_26 + 1);
                                        wide_27 = wide_29;
                                        wide_28 = wide_30;
                                        *(uint64 *)&wide_31 = wide_23 | wide_29;
                                        *((uint64 *)&wide_31 + 1) = *((uint64 *)&wide_7 + 1) | *((uint64 *)&wide_27 + 1);
                                        *(uint64 *)&wide_32 = wide_24 | wide_30;
                                        *((uint64 *)&wide_32 + 1) = *((uint64 *)&wide_8 + 1) | *((uint64 *)&wide_28 + 1);
                                        vector_10 =
                                            (Vec128)(wide_31 | wide_32 | *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(wide_31 | wide_32), 238)));
                                        value_10 = vector_10.m128i_i32[0] | v_pshufd(vector_10, 85).m128i_u32[0];
                                        if ((uint32)value_9 == (uint8)roster_member_total)
                                            goto LABEL_52;
                                        if ((roster_member_total & 0x1C) == 0) {
                                        LABEL_50:
                                            pointer_3 = (uint16 *)((char *)&((int *)&session_member_table)[4] + (uint32)(32 * value_9));
                                            value_16 = (uint8)roster_member_total - value_9;
                                            do {
                                                value_17 = *pointer_3 == own_roster_id;
                                                pointer_3 += 16;
                                                value_10 |= value_17;
                                                --value_16;
                                            } while (value_16);
                                            goto LABEL_52;
                                        }
                                    } else {
                                        value_9 = 0;
                                        value_10 = 0;
                                    }
                                    LOW32(wide_33) = 1;
                                    DWORD1(wide_33) = 1;
                                    DWORD2(wide_33) = 1;
                                    HIGH32(wide_33) = 1;
                                    value_12 = value_9;
                                    vector_11 = (Vec128)value_10;
                                    value_9 = (uint8)roster_member_total & 0xFC;
                                    value_13 = (uint32)(32 * value_12);
                                    value_14 = value_12 - value_9;
                                    vector_12 = v_pbroadcastw((Vec128)own_roster_id);
                                    pointer_2 = (uint16 *)((char *)&((int *)&session_member_table)[28] + value_13);
                                    do {
                                        vector_13 = v_pinsrw(
                                            v_pinsrw(v_pinsrw((Vec128) * ((uint32 *)pointer_2 - 24), (Vec128) * (pointer_2 - 32), 1),
                                                     (Vec128) * (pointer_2 - 16), 2),
                                            (Vec128)*pointer_2, 3);
                                        pointer_2 += 64;
                                        value_15 = value_14 == -4;
                                        value_14 += 4;
                                        *(uint128 *)&vector_11 |=
                                            *(uint128 *)&PUT_DOWN(v_pmovzxwd(v_pcmpeqw(vector_13, vector_12))) & wide_33;
                                    } while (!value_15);
                                    vector_14 = (Vec128)(*(uint128 *)&vector_11 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_11, 238)));
                                    value_10 = vector_14.m128i_i32[0] | v_pshufd(vector_14, 85).m128i_u32[0];
                                    if ((uint32)value_9 != (uint8)roster_member_total)
                                        goto LABEL_50;
                                LABEL_52:
                                    if (value_10) {
                                        current_roster_packet_sequence_2 = current_roster_packet_sequence;
                                        current_roster_packet_sequence_3 = current_roster_packet_sequence;
                                        memcpy(&session_member_slots, &online_protocol_data_42f5998, 0x800u);
                                        value_18 = data_411f764;
                                        last_roster_sequence = current_roster_packet_sequence_3;
                                        text = "public";
                                        session_member_count = (uint8)roster_member_total;
                                        data_36c1706 = data_411f75e;
                                        has_roster_sequence = 1;
                                        if (data_411f764 >= 0x41u)
                                            value_18 = 0;
                                        LOW8(session_player_counts) = online_protocol_data_411f763 & 1;
                                        BYTE1(session_player_counts) = value_18;
                                        HIGH8(session_player_counts) = online_protocol_data_411f769;
                                        LOW8(session_voice_state) = online_protocol_data_411f76a;
                                        HIGH8(session_voice_state) = online_protocol_data_411f765 & 0x3F;
                                        online_next_keepalive_at = arg_2;
                                        if ((online_protocol_data_411f763 & 1) == 0)
                                            text = "private";
                                        LOW8(value_1) = log_printf(
                                            "vi2gether: roster v%u: %d/%u players, host m%u epoch %u, %s %u, rules %u",
                                            current_roster_packet_sequence_2, (uint8)roster_member_total, value_18, (uint16)data_411f75e,
                                            HIGH16(data_411f75e), text, online_protocol_data_411f769, online_protocol_data_411f765 & 0x3F);
                                        if ((uint32)online_session_status == 1) {
                                            LOW32(online_session_status) = 2;
                                            LOW8(value_1) = finish_session_rejoin(0, 0);
                                        }
                                        return value_1;
                                    }
                                LABEL_60:
                                    LOW8(value_1) = leave_online_session("not in the roster any more", 11, arg_2);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return value_1;
}

// Takes per player values from a server table into the roster.
void update_player_pings(uint32 arg_1) {
    int current_session_member_count;
    int64 value_1, value_4;
    int16 value_2, value_3;
    char *text_1;

    if ((uint32)online_session_status == 2 && (uint32)online_packet_header == (uint32)own_session_member_id &&
        20 * BYTE4(online_packet_header) + 8 == arg_1 && arg_1 >= 9) {
        text_1 = (char *)&online_packet_header + 8;
        current_session_member_count = session_member_count;
        value_1 = 32LL * (uint32)session_member_count;
        do {
            if (current_session_member_count > 0 && *(uint16 *)text_1 != 0) {
                value_4 = 0;
                while (*(uint16 *)((char *)&session_member_slots + value_4) != *(uint16 *)text_1) {
                    value_4 += 32;
                    if (value_1 == value_4)
                        goto LABEL_9;
                }
                value_2 = (uint8)text_1[3];
                value_3 = 4 * value_2;
                if (value_2 == 255)
                    value_3 = -1;
                *(uint16 *)((char *)&session_member_slots + value_4 + 2) = value_3;
            }
        LABEL_9:
            text_1 += 20;
        } while (text_1 < &online_receive_buffer[arg_1 + 8]);
    }
}

extern Vec256 ymmword_411F78C;
extern Vec256 ymmword_36C1320;
extern Vec256 ymmword_36C1300;
extern Vec256 ymmword_411F76C;

// Handles server chat, notices, errors and login messages.
void handle_server_message(int arg_1, int64 arg_2, int64 arg_3) {
    uint32 value_1, value_19, value_20, value_33, current_notice_queue_read_count_2;
    int64 value_2, value_3, value_4, value_5, value_9, value_10, value_15, i, value_18, j, value_22, value_23, value_31, value_34;
    int64 value_36, value_38, value_46, value_47, value_48, value_49;
    int16 value_6, value_16;
    bool value_7, value_26, value_27, value_41, value_44;
    char value_8, value_11, value_25, value_29, value_40;
    int value_12, value_13, value_14, value_17, value_21, current_realtime_event_stage, current_notice_queue_read_count, value_32, value_35,
        value_37, value_42, value_45;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20;
    uint64 value_24, value_28, value_39, value_43;
    uint8 value_30;
    double amount_1;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5;
    char *text;
    char *text_2;
    char *text_3;
    uint64 *current_online_player_data;
    uint16 *pointer_1;
    uint16 *pointer_2;
    char *text_1;
    char *game_color_name;
    char *text_4;
    char *text_5;
    char *text_6;
    uint8 *pointer_3;
    char *text_7;
    uint128 buffer_1[2];

    if (arg_1 == 41) {
        if ((uint32)online_session_status == 2) {
            value_1 = BYTE4(online_packet_header);
            if ((uint32)online_packet_header == LOW32(ymmword_36C1300.m256_f32[6]) && BYTE4(online_packet_header) < 0x21u &&
                20 * BYTE4(online_packet_header) + 8 == (uint32)arg_2) {
                pthread_mutex_lock(&online_state_lock);
                if (received_roster_version != LOW32(ymmword_36C1300.m256_f32[6])) {
                    memset(&online_player_data, 0, 0x80800u);
                    received_roster_version = LOW32(ymmword_36C1300.m256_f32[6]);
                    avatar_download_hold = 0;
                }
                value_2 = 2500;
                if ((uint64)(arg_3 - last_server_message_at) < 0x9C4)
                    value_2 = arg_3 - last_server_message_at;
                value_3 = server_message_stamp + value_2;
                server_message_stamp = value_3;
                last_server_message_at = arg_3;
                value_49 = value_3;
                if (value_1) {
                    value_4 = value_3;
                    value_5 = 0;
                    value_48 = value_1;
                    do {
                        *(uint64 *)((char *)&vector_1.m256_f32[1] + 1) = 0;
                        *(uint64 *)vector_1.m256_f32 = 0;
                        value_15 = 20 * value_5;
                        value_16 = *(uint16 *)&online_receive_buffer[20 * value_5 + 16];
                        if ((uint8)(online_receive_buffer[20 * value_5 + 24] - 48) < 0xAu ||
                            (uint8)(online_receive_buffer[20 * value_5 + 24] - 65) < 0x1Au) {
                            LOW8(vector_1.m256_f32[0]) = online_receive_buffer[20 * value_5 + 24];
                            if ((uint8)(online_receive_buffer[value_15 + 25] - 65) < 0x1Au ||
                                (uint8)(online_receive_buffer[value_15 + 25] - 48) < 0xAu) {
                                BYTE1(vector_1.m256_f32[0]) = online_receive_buffer[value_15 + 25];
                                if ((uint8)(online_receive_buffer[value_15 + 26] - 65) < 0x1Au ||
                                    (uint8)(online_receive_buffer[value_15 + 26] - 48) < 0xAu) {
                                    BYTE2(vector_1.m256_f32[0]) = online_receive_buffer[value_15 + 26];
                                    if ((uint8)(online_receive_buffer[value_15 + 27] - 65) < 0x1Au ||
                                        (uint8)(online_receive_buffer[value_15 + 27] - 48) < 0xAu) {
                                        HIGH8(vector_1.m256_f32[0]) = online_receive_buffer[value_15 + 27];
                                        if ((uint8)(online_receive_buffer[value_15 + 28] - 65) < 0x1Au ||
                                            (uint8)(online_receive_buffer[value_15 + 28] - 48) < 0xAu) {
                                            LOW8(vector_1.m256_f32[1]) = online_receive_buffer[value_15 + 28];
                                            if ((uint8)(online_receive_buffer[value_15 + 29] - 65) < 0x1Au ||
                                                (uint8)(online_receive_buffer[value_15 + 29] - 48) < 0xAu) {
                                                BYTE1(vector_1.m256_f32[1]) = online_receive_buffer[value_15 + 29];
                                                if ((uint8)(online_receive_buffer[value_15 + 30] - 65) < 0x1Au ||
                                                    (uint8)(online_receive_buffer[value_15 + 30] - 48) < 0xAu) {
                                                    BYTE2(vector_1.m256_f32[1]) = online_receive_buffer[value_15 + 30];
                                                    if ((uint8)(online_receive_buffer[value_15 + 31] - 65) < 0x1Au ||
                                                        (uint8)(online_receive_buffer[value_15 + 31] - 48) < 0xAu) {
                                                        HIGH8(vector_1.m256_f32[1]) = online_receive_buffer[value_15 + 31];
                                                        if ((uint8)(online_receive_buffer[value_15 + 32] - 65) < 0x1Au ||
                                                            (uint8)(online_receive_buffer[value_15 + 32] - 48) < 0xAu) {
                                                            LOW8(vector_1.m256_f32[2]) = online_receive_buffer[value_15 + 32];
                                                            if ((uint8)(online_receive_buffer[value_15 + 33] - 65) < 0x1Au ||
                                                                (uint8)(online_receive_buffer[value_15 + 33] - 48) < 0xAu) {
                                                                BYTE1(vector_1.m256_f32[2]) = online_receive_buffer[value_15 + 33];
                                                                if ((uint8)(online_receive_buffer[value_15 + 34] - 65) < 0x1Au ||
                                                                    (uint8)(online_receive_buffer[value_15 + 34] - 48) < 0xAu) {
                                                                    BYTE2(vector_1.m256_f32[2]) = online_receive_buffer[value_15 + 34];
                                                                    if ((uint8)(online_receive_buffer[value_15 + 35] - 65) < 0x1Au ||
                                                                        (uint8)(online_receive_buffer[value_15 + 35] - 48) < 0xAu)
                                                                        HIGH8(vector_1.m256_f32[2]) = online_receive_buffer[value_15 + 35];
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
                        }
                        value_47 = 20 * value_5;
                        if (strlen((char *)&vector_1) != 12)
                            LOW8(vector_1.m256_f32[0]) = 0;
                        value_17 = -1;
                        current_online_player_data = &online_player_data;
                        for (i = 0; i != 32; ++i) {
                            if (*(uint16 *)current_online_player_data == value_16) {
                                if (!value_16)
                                    goto LABEL_42;
                                goto LABEL_77;
                            }
                            if (*(uint16 *)current_online_player_data) {
                                if (value_17 < 0 && (uint64)(value_4 - current_online_player_data[6]) >= 0xBB9)
                                    goto LABEL_59;
                            } else if (value_17 < 0 || *((uint16 *)&online_state_lock + 8224 * (uint32)value_17 + 48)) {
                            LABEL_59:
                                value_17 = i;
                            }
                            current_online_player_data += 2056;
                        }
                        if (!value_16 || value_17 < 0)
                            goto LABEL_42;
                        i = (uint32)value_17;
                        pointer_1 = (uint16 *)((char *)&online_state_lock + 16448 * (uint32)value_17 + 96);
                        if (*pointer_1 == value_16)
                            value_18 = *((uint64 *)&online_state_lock + 2056 * (uint32)value_17 + 19);
                        else
                            value_18 = 0;
                        memset(pointer_1, 0, 0x4040u);
                        *pointer_1 = value_16;
                        *((uint32 *)pointer_1 + 2) = 0xFFFFFF;
                        *((uint64 *)pointer_1 + 7) = value_18;
                        value_4 = value_49;
                        *((uint64 *)pointer_1 + 6) = value_49;
                    LABEL_77:
                        pointer_2 = (uint16 *)((char *)&online_state_lock + 16448 * i + 96);
                        if (*((uint8 *)&online_state_lock + 16448 * i + 101) &&
                            (uint32)strcmp((char *)&online_state_lock + 16448 * i + 116, &vector_1)) {
                            if (*pointer_2 == value_16)
                                value_9 = *((uint64 *)&online_state_lock + 2056 * i + 19);
                            else
                                value_9 = 0;
                            memset(pointer_2, 0, 0x4040u);
                            *pointer_2 = value_16;
                            *((uint64 *)&online_state_lock + 2056 * i + 19) = value_9;
                            value_4 = value_49;
                        }
                        value_10 = *(uint64 *)vector_1.m256_f32;
                        *(uint64 *)((char *)&online_state_lock + 16448 * i + 121) = *(uint64 *)((char *)&vector_1.m256_f32[1] + 1);
                        *(uint64 *)((char *)&online_state_lock + 16448 * i + 116) = value_10;
                        value_11 = online_receive_buffer[value_47 + 18];
                        value_12 = (uint8)online_receive_buffer[value_47 + 20];
                        *((uint8 *)&online_state_lock + 16448 * i + 101) = 1;
                        if ((uint8)value_11 >= 7u)
                            value_11 = 0;
                        value_13 = (uint8)online_receive_buffer[value_47 + 21];
                        value_14 = (uint8)online_receive_buffer[value_47 + 22];
                        *((uint8 *)&online_state_lock + 16448 * i + 98) = value_11;
                        *((uint32 *)&online_state_lock + 4112 * i + 26) = (value_12 << 16) | (value_13 << 8) | value_14;
                        *((uint64 *)&online_state_lock + 2056 * i + 18) = value_4;
                    LABEL_42:
                        ++value_5;
                    } while (value_5 != value_48);
                }
                for (j = 0; j != 526336; j += 16448) {
                    if (*(uint16 *)((char *)&online_state_lock + j + 96)) {
                        if ((uint64)(value_49 - *(uint64 *)((char *)&online_state_lock + j + 144)) >= 0x1B59)
                            memset((char *)&online_state_lock + j + 96, 0, 0x4040u);
                    }
                }
                pthread_mutex_unlock(&online_state_lock);
            }
        }
        return;
    }
    if ((arg_1 & 0xFE) != 0x26) {
        if (arg_1 != 31 || !(uint32)pending_social_request || (uint16)online_packet_header != social_request_token) {
            if (account_request_length && (uint16)online_packet_header == short_411e6b8) {
                if (arg_1 == 31) {
                    account_request_length = 0;
                    account_request_payload = 0;
                    account_request_payload_b = 0;
                    account_request_payload_c = 0;
                    account_request_payload_d = 0u;
                    text = "VI2GETHER error";
                    if (BYTE2(online_packet_header) == 16)
                        text = "Too many requests";
                    snprintf(online_status_text, 0x60u, "%s", text);
                    online_status_revision = 0;
                    log_printf("vi2gether: %s", text);
                    value_8 = 1;
                    if (online_menu_revision != -1)
                        value_8 = online_menu_revision + 1;
                    online_menu_revision = value_8;
                    online_status_revision = value_8;
                LABEL_27:
                    if (login_state != 4)
                        build_login_qr_code(0);
                } else if ((arg_1 == 35) != (account_request_type != 32)) {
                    account_request_length = 0;
                    account_request_payload = 0;
                    account_request_payload_b = 0;
                    account_request_payload_c = 0;
                    account_request_payload_d = 0u;
                    if (arg_1 == 35) {
                        if (BYTE2(online_packet_header) || !BYTE8(online_packet_header) || online_protocol_data_411f76b ||
                            LOW32(ymmword_411F76C.m256_f32[0]) != 1886680168 || HIGH8(ymmword_411F78C.m256_f32[7])) {
                        LABEL_125:
                            build_login_qr_code(0);
                            text_5 = "VI2GETHER error";
                            text_6 = "Discord login is not available on this server";
                            if (BYTE2(online_packet_header) == 18)
                                text_5 = "Server busy, try again";
                            if (BYTE2(online_packet_header) != 20)
                                text_6 = text_5;
                            set_online_status_text(text_6);
                        } else {
                            value_24 = 8;
                            while (1) {
                                value_25 = online_receive_buffer[value_24 + 8];
                                if (!value_25)
                                    break;
                                value_26 = (uint8)(value_25 - 48) < 0xAu || (uint8)(value_25 - 65) < 0x1Au;
                                if (value_26) {
                                    value_27 = value_24++ < 0x13;
                                    if (value_27)
                                        continue;
                                }
                                if (!value_26)
                                    goto LABEL_125;
                                break;
                            }
                            value_28 = 20;
                            while (1) {
                                value_29 = online_receive_buffer[value_28 + 8];
                                if (!value_29)
                                    break;
                                value_30 = value_29 - 33;
                                if (value_30 <= 0x5Du) {
                                    value_27 = value_28++ < 0x53;
                                    if (value_27)
                                        continue;
                                }
                                if (value_30 >= 0x5Eu)
                                    goto LABEL_125;
                                break;
                            }
                            ((char *)&online_status_text)[0] = 0;
                            int_411e670 = server_packet_body;
                            *(uint64 *)login_link_code = *((uint64 *)&online_packet_header + 1);
                            login_qr_data_a = server_packet_login_data;
                            amount_1 = *(double *)ymmword_411F78C.m256_f32;
                            value_31 = 300000;
                            if (WORD2(online_packet_header))
                                value_31 = 1000LL * WORD2(online_packet_header);
                            login_qr_data_b = server_packet_name_data;
                            login_code_expires_at = arg_3 + value_31;
                            account_poll_at = arg_3 + 2000;
                            build_login_qr_code(2);
                            log_printf("vi2gether: login code received", amount_1);
                        }
                    } else {
                        switch (BYTE2(online_packet_header)) {
                        case 1:
                            return;
                        case 2:
                            if (login_state == 2)
                                build_login_qr_code(3);
                            return;
                        case 3:
                            if (!(uint32)sanitize_player_name(&vector_1, (int64)&ymmword_411F76C.m256_f32[3], 24))
                                strcpy((char *)&vector_1, "Player");
                            value_39 = 0;
                            online_protocol_long_411e608 = *(uint64 *)&vector_1.m256_f32[4];
                            login_file_record = *(uint128 *)vector_1.m256_f32;
                            account_identity_block = server_packet_body;
                            is_logged_in = 1;
                            HIGH32(account_request_state) = 0;
                            published_session_id = online_session_id;
                            break;
                        case 4:
                            text_7 = "The code expired, try again";
                            if (account_request_type == 34)
                                text_7 = "Log in with Discord again";
                            goto LABEL_161;
                        case 5:
                            reset_discord_login("Discord login failed, try again");
                            return;
                        default:
                            if (account_request_type != 34)
                                goto LABEL_27;
                            text_7 = "Log in with Discord again";
                        LABEL_161:
                            reset_discord_login(text_7);
                            return;
                        }
                        while (1) {
                            value_40 = online_receive_buffer[value_39 + 64];
                            if (!value_40)
                                break;
                            value_41 = 1;
                            if ((uint8)(value_40 - 97) >= 0x1Au && (uint8)(value_40 - 48) >= 0xAu)
                                value_41 = value_40 == 95 || value_40 == 46;
                            value_42 = value_39 + 1;
                            if (value_41) {
                                value_27 = value_39++ < 0x1F;
                                if (value_27)
                                    continue;
                            }
                            LOW32(value_39) = 0;
                            if (value_41)
                                LOW32(value_39) = value_42;
                            break;
                        }
                        LOW32(value_43) = 0;
                        snprintf(&account_display_name, 0x21u, "%.*s", value_39, (char *)&ymmword_411F78C.m256_f32[1]);
                        if (server_packet_avatar_hash &&
                            ((uint8)(server_packet_avatar_hash - 97) < 6u || (uint8)(server_packet_avatar_hash - 48) < 0xAu)) {
                            if (server_packet_hash_next) {
                                if ((uint8)(server_packet_hash_next - 48) < 0xAu ||
                                    (((uint8)(server_packet_hash_next - 95) < 8u) & (0xFDu >> (server_packet_hash_next - 95))) == 1) {
                                    value_43 = 2;
                                    pointer_3 = &online_protocol_data_411f7ba;
                                    while (*pointer_3) {
                                        value_44 = (uint8)(*pointer_3 - 97) < 6u || (uint8)(*pointer_3 - 48) < 0xAu;
                                        value_45 = value_43 + 1;
                                        if (value_44) {
                                            ++pointer_3;
                                            value_27 = value_43++ < 0x21;
                                            if (value_27)
                                                continue;
                                        }
                                        LOW32(value_43) = 0;
                                        if (value_44)
                                            LOW32(value_43) = value_45;
                                        break;
                                    }
                                }
                            } else {
                                LOW32(value_43) = 1;
                            }
                        }
                        value_46 = 0;
                        snprintf(&account_avatar_hash, 0x24u, "%.*s", value_43, &server_packet_avatar_hash);
                        *(uint64 *)&account_discord_id = *((uint64 *)&online_packet_header + 1);
                        if (WORD2(online_packet_header))
                            value_46 = time(0) + 3600LL * WORD2(online_packet_header);
                        *((uint64 *)&account_discord_id + 1) = value_46;
                        request_account_avatar();
                        save_login_file(1);
                        build_login_qr_code(4);
                        ((char *)&online_status_text)[0] = 0;
                        if (BYTE2(ymmword_36C1300.m256_f32[5]) == 19) {
                            BYTE2(ymmword_36C1300.m256_f32[5]) = 0;
                            BYTE2(ymmword_36C1320.m256_f32[5]) = 0;
                        }
                        log_printf("vi2gether: logged in with Discord as '%s'", &vector_1);
                    }
                }
            }
            return;
        }
    LABEL_30:
        if ((uint16)online_packet_header == social_request_token) {
            LOW32(pending_social_request) = 0;
            if (BYTE2(online_packet_header) != 0 || arg_1 != 38) {
                text_2 = "Message not sent";
                text_3 = "Too many messages, wait a moment";
                if (BYTE2(online_packet_header) == 5)
                    text_2 = "Join a session first";
                if (BYTE2(online_packet_header) != 16)
                    text_3 = text_2;
                show_online_notice(text_3);
            }
        }
        return;
    }
    if (arg_1 != 39) {
        if (!(uint32)pending_social_request)
            return;
        goto LABEL_30;
    }
    value_6 = WORD2(online_packet_header);
    BYTE5(buffer_1[1]) = 0;
    WORD3(buffer_1[1]) = 0;
    strcpy((char *)buffer_1, "VI2GETHER Moderation");
    if (WORD2(online_packet_header)) {
        value_7 = 0;
        if ((uint32)online_session_status != 2)
            return;
    } else {
        value_7 = (HIGH32(online_packet_header) ^ 0x76726553 | *(uint32 *)((char *)&online_packet_header + 15) ^ 0x726576) == 0;
        if ((uint32)online_session_status != 2)
            return;
    }
    if ((uint32)online_packet_header == LOW32(ymmword_36C1300.m256_f32[6]) &&
        (!WORD2(online_packet_header) || (uint32)sanitize_player_name(buffer_1, (int64)&online_packet_header + 12, 24)) &&
        (uint32)sanitize_chat_name(&vector_1, (int64)&ymmword_411F76C.m256_f32[4], 159)) {
        if (value_7) {
            value_19 = chat_message_count++;
            value_20 = value_19 % 0xA;
            value_21 = strlen((char *)&vector_1);
            current_realtime_event_stage = realtime_event_stage;
            if (realtime_event_stage == 8) {
                memmove(&online_protocol_data_41b2472, &online_protocol_data_41b253b, 0x57Fu);
                current_realtime_event_stage = 7;
            }
            realtime_event_stage = current_realtime_event_stage + 1;
            snprintf((char *)&clock_sample_table + 201 * current_realtime_event_stage + 599874, 0xC9u, "%.*s", value_21, (char *)&vector_1);
            wide_1 = *(uint128 *)vector_2.m256_f32;
            wide_2 = *(uint128 *)&vector_2.m256_f32[4];
            wide_4 = *(uint128 *)&vector_1.m256_f32[4];
            wide_3 = *(uint128 *)vector_1.m256_f32;
            wide_6 = *(uint128 *)&vector_3.m256_f32[4];
            wide_5 = *(uint128 *)vector_3.m256_f32;
            wide_8 = *(uint128 *)&vector_4.m256_f32[4];
            wide_7 = *(uint128 *)vector_4.m256_f32;
            value_22 = 185LL * value_20;
            strcpy((char *)&server_member_list + value_22 + 212, "Server");
            *(uint128 *)((char *)&server_member_list + value_22 + 268) = wide_1;
            *(uint128 *)((char *)&server_member_list + value_22 + 284) = wide_2;
            wide_10 = *(uint128 *)&vector_5.m256_f32[4];
            wide_9 = *(uint128 *)vector_5.m256_f32;
            *(uint128 *)((char *)&server_member_list + value_22 + 236) = wide_3;
            *(uint128 *)((char *)&server_member_list + value_22 + 252) = wide_4;
            *(uint128 *)((char *)&server_member_list + value_22 + 300) = wide_5;
            *(uint128 *)((char *)&server_member_list + value_22 + 316) = wide_6;
            *(uint128 *)((char *)&server_member_list + value_22 + 332) = wide_7;
            *(uint128 *)((char *)&server_member_list + value_22 + 348) = wide_8;
            *(uint128 *)((char *)&server_member_list + value_22 + 364) = wide_9;
            *(uint128 *)((char *)&server_member_list + value_22 + 380) = wide_10;
            *((uint8 *)&server_member_list + value_22 + 396) = 0;
            current_notice_queue_read_count = notice_queue_read_count;
            if ((uint32)(notice_queue_read_count - notice_queue_write_count) >= 6)
                ++notice_queue_write_count;
            value_23 = notice_queue_read_count % 6u;
            online_notice_queue[value_23 + 1536] = 1;
            notice_queue_read_count = current_notice_queue_read_count + 1;
            snprintf(&online_notice_queue[(uint32)value_23 << 8], 0x100u, "~COLOR_GREY~Server~s~: %s", (char *)&vector_1);
            log_printf("vi2gether: server line received");
        } else {
            wide_12 = *(uint128 *)&vector_2.m256_f32[4];
            wide_11 = *(uint128 *)vector_2.m256_f32;
            wide_14 = *(uint128 *)&vector_3.m256_f32[4];
            wide_13 = *(uint128 *)vector_3.m256_f32;
            wide_16 = *(uint128 *)&vector_4.m256_f32[4];
            wide_15 = *(uint128 *)vector_4.m256_f32;
            wide_18 = *(uint128 *)&vector_5.m256_f32[4];
            wide_17 = *(uint128 *)vector_5.m256_f32;
            value_32 = BYTE9(online_packet_header);
            value_33 = chat_message_count++;
            value_34 = *(uint64 *)&buffer_1[1];
            value_35 = BYTE8(online_packet_header);
            value_36 = 185LL * (value_33 % 0xA);
            value_37 = BYTE10(online_packet_header);
            *(uint128 *)((char *)&server_member_list + value_36 + 212) = buffer_1[0];
            wide_20 = *(uint128 *)&vector_1.m256_f32[4];
            wide_19 = *(uint128 *)vector_1.m256_f32;
            *(int64 *)((char *)&server_member_list + value_36 + 228) = value_34;
            current_notice_queue_read_count_2 = notice_queue_read_count;
            *(uint128 *)((char *)&server_member_list + value_36 + 268) = wide_11;
            *(uint128 *)((char *)&server_member_list + value_36 + 284) = wide_12;
            *(uint128 *)((char *)&server_member_list + value_36 + 364) = wide_17;
            *(uint128 *)((char *)&server_member_list + value_36 + 380) = wide_18;
            *(uint128 *)((char *)&server_member_list + value_36 + 332) = wide_15;
            *(uint128 *)((char *)&server_member_list + value_36 + 348) = wide_16;
            *(uint128 *)((char *)&server_member_list + value_36 + 300) = wide_13;
            *(uint128 *)((char *)&server_member_list + value_36 + 316) = wide_14;
            *(uint128 *)((char *)&server_member_list + value_36 + 236) = wide_19;
            *(uint128 *)((char *)&server_member_list + value_36 + 252) = wide_20;
            *((uint8 *)&server_member_list + value_36 + 396) = value_6 == 0;
            if (current_notice_queue_read_count_2 - notice_queue_write_count >= 6)
                ++notice_queue_write_count;
            value_38 = current_notice_queue_read_count_2 % 6;
            online_notice_queue[value_38 + 1536] = (value_6 == 0) + 1;
            notice_queue_read_count = current_notice_queue_read_count_2 + 1;
            text_1 = &online_notice_queue[(uint32)value_38 << 8];
            if (value_6) {
                game_color_name = pick_game_color_name(value_37 | (value_35 << 16) | (uint32)(value_32 << 8));
                snprintf(text_1, 0x100u, "~COLOR_%s~%s~s~: %s", game_color_name, (char *)buffer_1, (char *)&vector_1);
                text_4 = &byte_a816a4;
            } else {
                snprintf(text_1, 0x100u, "~COLOR_RED~VI2GETHER Moderation:~s~ %s", (char *)&vector_1);
                text_4 = " (moderation)";
            }
            log_printf("vi2gether: chat line received%s", text_4);
        }
    }
}

// ============================================================================
//  Realtime Sending
// ============================================================================

extern Vec256 ymmword_4173C58;

// Builds a realtime packet and remembers its sequence number.
int64 build_keepalive_packet(void) {
    int64 value_1, value_7, value_13, value_14, current_reliable_queue_extra, value_15, result, value_18, value_19, value_21,
        current_reliable_queue_extra_2;
    int16 current_realtime_acknowledge_base;
    float amount_1;
    int value_2, value_3, value_4, value_5, value_6, value_8, value_12, value_16, value_17, value_20;
    uint64 current_reliable_queue_head, value_11;
    uint8 value_9;
    bool value_10;
    int128 wide_1;
    uint8 buffer_1[20];
    uint8 buffer_2[41];

    value_1 = (uint16)online_protocol_short_412070c;
    current_realtime_acknowledge_base = -1;
    ++online_protocol_short_412070c;
    LOW32(ymmword_4173C58.m256_f32[0]) = realtime_acknowledged_tick;
    LOW16(ymmword_4173C58.m256_f32[1]) = value_1;
    if (realtime_acknowledge_base >= 0)
        current_realtime_acknowledge_base = realtime_acknowledge_base;
    HIGH16(ymmword_4173C58.m256_f32[1]) = current_realtime_acknowledge_base;
    amount_1 = *(float *)&realtime_acknowledge_bits;
    if (realtime_acknowledge_base < 0)
        amount_1 = 0.0;
    ymmword_4173C58.m256_f32[2] = amount_1;
    BYTE1(ymmword_4173C58.m256_f32[3]) = 0;
    build_realtime_packet(buffer_2, 0, &value_16);
    value_2 = BYTE1(ymmword_4173C58.m256_f32[3]);
    value_18 = value_1;
    value_21 = 0;
    *(uint128 *)&buffer_1[4] = 0u;
    *(uint16 *)buffer_1 = value_1;
    current_reliable_queue_head = (uint8)reliable_queue_head;
    buffer_1[2] = 1;
    value_4 = (1171 - value_17) >> 31;
    value_3 = (1171 - value_17) & ~value_4;
    LOW8(value_4) = 1;
    if (value_17 >= 1173)
        value_3 = 0;
    value_19 = 0;
    current_reliable_queue_extra_2 = reliable_queue_extra;
    value_5 = BYTE1(ymmword_4173C58.m256_f32[3]);
    if (value_16 != -8)
        value_3 = 0;
    do {
        value_20 = value_4;
        if (current_reliable_queue_head && (uint8)value_5 <= 7u) {
            value_7 = 0;
            while (1) {
                value_8 = *((uint16 *)&clock_sample_table[1140] + *((uint16 *)&clock_sample_table[959] + value_7 + 1) + 2);
                if (!current_reliable_queue_extra_2)
                    goto LABEL_21;
                value_9 = *((uint8 *)&clock_sample_table[971] + value_7 + 2);
                if ((uint32)value_19 != (value_9 == 0) && value_3 >= value_8) {
                    value_10 = value_9 < 3u;
                    value_11 = 100000;
                    if (value_10)
                        value_11 = 15000;
                    if (current_reliable_queue_extra_2 - clock_sample_table[value_7 + 975] >= value_11) {
                    LABEL_21:
                        value_12 = value_3 - value_8;
                        if (value_3 < value_8)
                            goto LABEL_10;
                        value_13 = value_21;
                        value_14 = (uint8)value_21;
                        LOW8(value_13) = value_21 + 1;
                        *((uint8 *)&clock_sample_table[971] + value_7 + 2) += *((uint8 *)&clock_sample_table[971] + value_7 + 2) < 3u;
                        value_21 = value_13;
                        current_reliable_queue_extra = reliable_queue_extra;
                        clock_sample_table[value_7 + 975] = reliable_queue_extra;
                        current_reliable_queue_extra_2 = current_reliable_queue_extra;
                        LOW16(current_reliable_queue_extra) = *((uint16 *)&clock_sample_table[965] + value_7 + 1);
                        *(uint16 *)&buffer_1[2 * value_14 + 4] = current_reliable_queue_extra;
                        value_15 = BYTE1(ymmword_4173C58.m256_f32[3]);
                        value_2 = BYTE1(ymmword_4173C58.m256_f32[3]) + 1;
                        *((uint16 *)&clock_sample_table[42982] + BYTE1(ymmword_4173C58.m256_f32[3]) + 3) = current_reliable_queue_extra;
                        BYTE1(ymmword_4173C58.m256_f32[3]) = value_2;
                        memcpy((char *)0x53F48LL + (uint64)&clock_sample_table[102 * value_15],
                               &clock_sample_table[102 * *((uint16 *)&clock_sample_table[959] + value_7 + 1) + 1211], 0x330u);
                        value_3 = value_12;
                    }
                }
                if (++value_7 >= current_reliable_queue_head)
                    break;
                value_5 = value_2;
                value_6 = value_2;
                if ((uint8)value_2 >= 8u)
                    goto LABEL_11;
            }
            value_6 = value_2;
        } else {
        LABEL_10:
            value_6 = value_5;
        }
    LABEL_11:
        value_19 = 1;
        value_5 = value_6;
        value_4 = 0;
    } while (((current_reliable_queue_extra_2 != 0) & (uint8)value_20) != 0);
    buffer_1[3] = value_21;
    wide_1 = *(uint128 *)buffer_1;
    result = 5LL * (uint8)value_18;
    *((uint32 *)&clock_sample_table[321] + result) = *(uint32 *)&buffer_1[16];
    *(uint128 *)((char *)&clock_sample_table[319] + 4 * result) = wide_1;
    ++online_protocol_long_4173b88;
    return result;
}

extern Vec256 ymmword_4173C58;

// Serialises players, events and entities into an outgoing realtime packet.
int64 build_realtime_packet(int64 arg_1, uint64 arg_2, int64 arg_3) {
    int64 result, value_2, value_9, value_13;
    uint64 value_1, value_3, value_4, value_5, current_realtime_join_name, value_6, value_7, value_8, value_10, value_11, value_12;
    int128 wide_1, wide_2;
    char value_14;
    int value_15; // rcx^4
    uint8 value_16;
    uint64 value_17;
    uint64 value_18;
    uint64 value_19;
    int128 wide_3;
    uint64 value_20;
    Vec128 vector_1;
    int32 value_21;
    Vec128 vector_2;
    Vec128 vector_3;
    int128 wide_4;
    int128 wide_5;
    double amount_1;
    double amount_2;
    double amount_3;
    uint64 value_22;
    uint64 value_23;
    uint64 value_24;
    uint64 value_25;
    uint64 value_26;
    float amount_4;
    uint64 value_27;
    float amount_5;
    uint64 value_28;
    float amount_6;
    Vec128 vector_4;
    int64 value_29;
    Vec128 vector_5;
    Vec128 vector_6;
    uint64 value_30;
    uint64 value_31;
    uint64 value_32;
    int64 value_33;
    uint64 value_34;
    Vec128 vector_7;
    int64 value_35;
    int64 value_36;
    uint64 value_37;
    Vec128 vector_8;
    int64 value_38;
    int64 value_39;
    Vec128 vector_9;
    int value_40;
    Vec128 vector_10;
    uint64 value_41;
    Vec128 vector_11;
    int value_42;
    Vec128 vector_12;
    uint64 value_43;
    Vec128 vector_13;
    int value_44;
    Vec128 vector_14;
    uint16 current_realtime_payload_length;
    uint64 value_45;
    int value_46; // rdx^4
    uint64 value_47;
    uint64 value_48;
    uint64 value_49;
    uint64 value_50;
    uint64 value_51;
    void *pointer_1;
    char *text_1;
    int value_52; // rcx^4
    uint64 value_53;
    uint64 value_54;
    char current_realtime_join_name_2;
    uint64 value_55;
    int *current_realtime_payload_length_2;
    uint64 value_56;
    uint64 value_57;
    uint64 value_58;
    int64 value_59;
    uint64 value_60;
    uint64 value_61;
    uint64 value_62;
    uint64 value_63;
    bool value_64;
    int value_65; // rcx^4
    uint64 value_66;
    uint64 value_67;
    char value_68;
    uint64 value_69;
    char *text_2;
    uint64 value_70;
    uint64 value_71;
    uint64 value_72;
    uint64 value_73;
    int value_74; // rcx^4
    uint64 value_75;
    uint64 value_76;
    char value_77;
    uint64 value_78;
    int *pointer_2;
    uint64 value_79;
    uint64 value_80;
    uint64 value_81;
    uint64 value_82;
    Vec128 vector_15;
    int64 value_83;
    Vec128 vector_16;
    Vec128 vector_17;
    uint64 value_84;
    uint64 value_85;
    uint64 value_86;
    uint64 value_87;
    uint64 value_88;
    uint64 value_89;
    uint64 value_90;
    uint64 value_91;
    uint64 value_92;
    int value_93; // rcx^4
    uint64 value_94;
    uint64 value_95;
    char value_96;
    uint64 value_97;
    char *text_3;
    uint64 value_98;
    uint64 value_99;
    uint64 value_100;
    uint64 value_101;
    uint64 value_102;
    uint64 value_103;
    uint64 value_104;
    int64 current_realtime_join_name_3;
    uint64 value_105;
    uint64 value_106;
    char value_107;
    int value_108; // rsi^4
    uint8 value_109;
    uint64 value_110;
    uint64 value_111;
    uint64 value_112;
    int value_113;
    uint64 value_114;
    int value_115;
    uint64 value_116;
    uint64 value_117;
    uint64 value_118;
    uint64 value_119;
    int64 value_120;
    uint64 value_121;
    uint64 value_122;
    int64 value_123;
    uint64 value_124;
    uint64 value_125;
    int64 value_126;
    uint64 value_127;
    uint64 value_128;
    uint64 value_129;
    uint64 value_130;
    uint64 value_131;
    uint64 value_132;
    uint64 value_133;
    uint64 value_134;
    uint64 value_135;
    int value_136; // rcx^4
    uint64 value_137;
    int128 wide_6;
    int64 value_138;
    int64 value_139;
    uint64 value_140;
    uint64 value_141;

    *(uint128 *)arg_3 = 0u;
    if (BYTE1(ymmword_4173C58.m256_f32[3]) >= 9u) {
        *(uint32 *)arg_3 = -6;
        AT(uint64, arg_3, 8) = "too many reliable events";
        return 4294967290LL;
    }
    value_139 = arg_1;
    value_140 = arg_2;
    if (arg_2 < 4 || (*(uint32 *)arg_1 = 810964562, arg_2 <= 5)) {
        value_141 = 6;
    LABEL_6:
        value_141 = 12;
        goto LABEL_7;
    }
    AT(uint16, arg_1, 4) = 0;
    if (arg_2 == 6)
        goto LABEL_6;
    AT(uint8, arg_1, 6) = LOW8(ymmword_4173C58.m256_f32[3]);
    if (arg_2 < 8)
        goto LABEL_6;
    AT(uint8, arg_1, 7) = BYTE1(ymmword_4173C58.m256_f32[3]) != 0;
    if (arg_2 <= 0xB)
        goto LABEL_6;
    AT(float, arg_1, 8) = ymmword_4173C58.m256_f32[0];
    if (arg_2 >= 0xE) {
        AT(uint16, arg_1, 12) = LOW16(ymmword_4173C58.m256_f32[1]);
        if (arg_2 >= 0x10) {
            AT(uint16, arg_1, 14) = HIGH16(ymmword_4173C58.m256_f32[1]);
            if (arg_2 >= 0x14)
                AT(float, arg_1, 16) = ymmword_4173C58.m256_f32[2];
        }
    }
LABEL_7:
    value_1 = arg_2;
    value_141 = 20;
    if (BYTE1(ymmword_4173C58.m256_f32[3])) {
        value_1 = arg_2;
        if (arg_2 <= 0x14) {
            value_141 = 21;
            goto LABEL_11;
        }
        AT(uint8, arg_1, 20) = BYTE1(ymmword_4173C58.m256_f32[3]);
        value_141 = 21;
        if (BYTE1(ymmword_4173C58.m256_f32[3])) {
        LABEL_11:
            value_1 = arg_2;
            value_2 = 0;
            value_3 = 0;
            do {
                value_4 = value_141 + 2;
                if (value_141 + 2 <= value_1) {
                    AT(uint16, value_139, value_141) = *((uint16 *)&clock_sample_table[42982] + value_3 + 3);
                    value_1 = value_140;
                    value_4 = value_141 + 2;
                }
                value_141 = value_4;
                value_5 = value_4 + 2;
                if (value_4 + 2 <= value_1) {
                    AT(uint16, value_139, value_4) = 0;
                    value_5 = value_141 + 2;
                }
                value_141 = value_5;
                encode_realtime_event(&value_139, (char *)0x53F48LL + (uint64)&clock_sample_table[value_2]);
                value_1 = value_140;
                if (value_4 + 2 <= value_140)
                    AT(uint16, arg_1, value_4) = value_141 - value_4 - 2;
                ++value_3;
                value_2 += 102;
            } while (value_3 < BYTE1(ymmword_4173C58.m256_f32[3]));
        }
    }
    switch (LOW8(ymmword_4173C58.m256_f32[3])) {
    case 1:
        current_realtime_join_name = 24;
        if ((uint8)realtime_join_name < 0x18uLL)
            current_realtime_join_name = (uint8)realtime_join_name;
        if ((uint8)realtime_join_name > 0x18uLL) {
            do {
                if (*((char *)&clock_sample_table[43801] + current_realtime_join_name + 1) > -65)
                    break;
                if (!--current_realtime_join_name)
                    break;
            } while (current_realtime_join_name < (uint8)realtime_join_name);
        }
        value_6 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = current_realtime_join_name;
            value_1 = value_140;
            value_6 = value_141 + 1;
        }
        value_7 = value_6 + current_realtime_join_name;
        value_141 = value_6;
        if (value_6 + current_realtime_join_name <= value_1) {
            memcpy((void *)(value_139 + value_6), (char *)&realtime_join_name + 1, current_realtime_join_name);
            value_1 = value_140;
            value_7 = value_141 + current_realtime_join_name;
        }
        value_8 = value_7 + 32;
        if (value_7 + 32 <= value_1) {
            wide_1 = *(int128 *)((char *)&online_client_block_4175618 + 10);
            value_9 = value_139;
            AT(uint128, value_139, value_7) = *(uint128 *)((char *)&realtime_key_material + 6);
            *(uint128 *)(value_9 + value_7 + 16) = wide_1;
        }
        value_10 = value_7 + 34;
        value_141 = value_8;
        if (value_10 <= value_1) {
            AT(uint16, value_139, value_8) = HIGH16(online_client_int_4175630);
            value_1 = value_140;
            value_10 = value_141 + 2;
        }
        value_11 = value_10 + 2;
        value_141 = value_10;
        if (value_10 + 2 <= value_1) {
            AT(uint16, value_139, value_10) = realtime_packet_field;
            value_1 = value_140;
            value_11 = value_141 + 2;
        }
        value_12 = value_11 + 2;
        value_141 = value_11;
        if (value_11 + 2 <= value_1) {
            AT(uint16, value_139, value_11) = WORD1(realtime_packet_field);
            value_1 = value_140;
            value_12 = value_141 + 2;
        }
        if (value_12 + 32 <= value_1) {
            wide_2 = *(int128 *)((char *)&online_client_block_4175640 + 8);
            value_13 = value_139;
            AT(uint128, value_139, value_12) = *(uint128 *)((char *)&realtime_packet_field + 4);
            *(uint128 *)(value_13 + value_12 + 16) = wide_2;
        }
        value_141 = value_12 + 32;
        goto LABEL_236;
    case 2:
        value_51 = value_141 + 16;
        if (value_141 + 16 <= value_1) {
            AT(uint128, value_139, value_141) = realtime_join_name;
            value_51 = value_141 + 16;
        }
        goto LABEL_235;
    case 3:
        value_91 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = realtime_join_name;
            value_1 = value_140;
            value_91 = value_141 + 1;
        }
        value_92 = value_91 + 1;
        value_141 = value_91;
        if (value_91 + 1 <= value_1) {
            AT(uint8, value_139, value_91) = BYTE1(realtime_join_name);
            value_1 = value_140;
            value_92 = value_141 + 1;
        }
        value_93 = HIGH32(realtime_join_name);
        value_94 = value_92 + 4;
        value_141 = value_92;
        if (value_92 + 4 <= value_1) {
            AT(uint32, value_139, value_92) = DWORD2(realtime_join_name);
            value_1 = value_140;
            value_94 = value_141 + 4;
        }
        value_95 = value_94 + 4;
        value_141 = value_94;
        if (value_94 + 4 <= value_1) {
            AT(uint32, value_139, value_94) = value_93;
            value_1 = value_140;
            value_95 = value_141 + 4;
        }
        value_96 = BYTE2(realtime_join_name);
        value_97 = value_95 + 1;
        value_141 = value_95;
        if (value_95 + 1 <= value_1) {
            AT(uint8, value_139, value_95) = BYTE2(realtime_join_name);
            value_97 = value_141 + 1;
        }
        value_141 = value_97;
        if (value_96) {
            text_3 = (char *)&realtime_payload_length + 2;
            value_98 = 0;
            do {
                value_99 = value_97 + 1;
                if (value_97 + 1 <= value_140) {
                    AT(uint8, value_139, value_97) = *((uint8 *)&clock_sample_table[43803] + 27 * value_98);
                    value_99 = value_141 + 1;
                }
                value_100 = *((uint8 *)&clock_sample_table[43803] + 27 * value_98 + 1);
                value_141 = value_99;
                value_101 = 24;
                if (value_100 < 0x18)
                    value_101 = value_100;
                if (value_100 > 0x18) {
                    do {
                        if (text_3[value_101] > -65)
                            break;
                        if (!--value_101)
                            break;
                    } while (value_101 < value_100);
                }
                value_102 = value_140;
                value_103 = value_99 + 1;
                if (value_99 + 1 <= value_140) {
                    AT(uint8, value_139, value_99) = value_101;
                    value_102 = value_140;
                    value_103 = value_141 + 1;
                }
                value_97 = value_103 + value_101;
                value_141 = value_103;
                if (value_103 + value_101 <= value_102) {
                    memcpy((void *)(value_139 + value_103), (char *)&clock_sample_table[43803] + 27 * value_98 + 2, value_101);
                    value_97 = value_141 + value_101;
                }
                ++value_98;
                text_3 += 27;
                value_141 = value_97;
            } while (value_98 < BYTE2(realtime_join_name));
        }
        goto LABEL_236;
    case 4:
        value_88 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = realtime_join_name;
            value_88 = value_141 + 1;
        }
        value_141 = value_88;
        value_50 = 200;
        if (BYTE1(realtime_join_name) < 0xC8uLL)
            value_50 = BYTE1(realtime_join_name);
        if (BYTE1(realtime_join_name) > 0xC8uLL) {
            do {
                if (*((char *)&clock_sample_table[43801] + value_50 + 2) > -65)
                    break;
                if (!--value_50)
                    break;
            } while (value_50 < BYTE1(realtime_join_name));
        }
        value_89 = value_140;
        value_90 = value_88 + 1;
        if (value_88 + 1 <= value_140) {
            AT(uint8, value_139, value_88) = value_50;
            value_89 = value_140;
            value_90 = value_141 + 1;
        }
        value_51 = value_90 + value_50;
        value_141 = value_90;
        if (value_90 + value_50 > value_89)
            goto LABEL_235;
        pointer_1 = (void *)(value_139 + value_90);
        text_1 = (char *)&realtime_join_name + 2;
        goto LABEL_200;
    case 5:
        value_52 = DWORD1(realtime_join_name);
        value_53 = value_141 + 4;
        if (value_141 + 4 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name;
            value_1 = value_140;
            value_53 = value_141 + 4;
        }
        value_54 = value_53 + 4;
        value_141 = value_53;
        if (value_53 + 4 <= value_1) {
            AT(uint32, value_139, value_53) = value_52;
            value_54 = value_141 + 4;
        }
        value_141 = value_54;
        encode_entity_state(&value_139, (int64)&realtime_join_name + 8);
        goto LABEL_236;
    case 6:
        value_65 = DWORD1(realtime_join_name);
        value_66 = value_141 + 4;
        if (value_141 + 4 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name;
            value_1 = value_140;
            value_66 = value_141 + 4;
        }
        value_67 = value_66 + 4;
        value_141 = value_66;
        if (value_66 + 4 <= value_1) {
            AT(uint32, value_139, value_66) = value_65;
            value_1 = value_140;
            value_67 = value_141 + 4;
        }
        value_68 = BYTE8(realtime_join_name);
        value_69 = value_67 + 1;
        value_141 = value_67;
        if (value_67 + 1 <= value_1) {
            AT(uint8, value_139, value_67) = BYTE8(realtime_join_name);
            value_69 = value_141 + 1;
        }
        value_141 = value_69;
        if (value_68) {
            text_2 = (char *)&realtime_key_material + 4;
            value_70 = 0;
            do {
                value_71 = value_140;
                value_72 = value_141 + 1;
                if (value_141 + 1 <= value_140) {
                    AT(uint8, value_139, value_141) = *(text_2 - 8);
                    value_71 = value_140;
                    value_72 = value_141 + 1;
                }
                value_73 = value_72 + 2;
                value_141 = value_72;
                if (value_72 + 2 <= value_71) {
                    AT(uint16, value_139, value_72) = *((uint16 *)text_2 - 3);
                    value_73 = value_141 + 2;
                }
                value_141 = value_73;
                encode_entity_state(&value_139, text_2);
                if (value_70 + 1 >= BYTE8(realtime_join_name))
                    break;
                text_2 += 160;
                value_64 = value_70++ < 0x13;
            } while (value_64);
            if (BYTE8(realtime_join_name) > 0x14u)
                value_141 = 1173;
        }
        goto LABEL_236;
    case 7:
        value_104 = value_141;
        current_realtime_join_name_3 = realtime_join_name;
        value_105 = value_141 + 4;
        if (value_141 + 4 <= value_1)
            goto LABEL_229;
        goto LABEL_230;
    case 9:
        value_51 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = realtime_join_name;
            value_51 = value_141 + 1;
        }
        goto LABEL_235;
    case 0xA:
        value_136 = DWORD1(realtime_join_name);
        value_137 = value_141 + 4;
        if (value_141 + 4 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name;
            value_1 = value_140;
            value_137 = value_141 + 4;
        }
        value_104 = value_137 + 4;
        value_141 = value_137;
        if (value_137 + 4 <= value_1) {
            AT(uint32, value_139, value_137) = value_136;
            value_1 = value_140;
            value_104 = value_141 + 4;
        }
        current_realtime_join_name_3 = *((uint64 *)&realtime_join_name + 1);
        value_105 = value_104 + 4;
        value_141 = value_104;
        if (value_104 + 4 <= value_1) {
        LABEL_229:
            AT(uint32, value_139, value_104) = current_realtime_join_name_3;
            value_1 = value_140;
            value_105 = value_141 + 4;
        }
    LABEL_230:
        value_106 = value_105 + 4;
        value_141 = value_105;
        if (value_105 + 4 <= value_1) {
            AT(uint32, value_139, value_105) = HIGH32(current_realtime_join_name_3);
            value_106 = value_141 + 4;
        }
        value_141 = value_106;
        goto LABEL_236;
    case 0xB:
        value_107 = BYTE8(realtime_join_name);
        value_108 = DWORD1(realtime_join_name);
        value_109 = 12;
        value_110 = value_141 + 4;
        if (BYTE8(realtime_join_name) < 0xCu)
            value_109 = BYTE8(realtime_join_name);
        if (value_110 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name;
            value_1 = value_140;
            value_110 = value_141 + 4;
        }
        value_111 = value_110 + 4;
        value_141 = value_110;
        if (value_110 + 4 <= value_1) {
            AT(uint32, value_139, value_110) = value_108;
            value_1 = value_140;
            value_111 = value_141 + 4;
        }
        value_112 = value_111 + 1;
        value_141 = value_111;
        if (value_111 + 1 <= value_1) {
            AT(uint8, value_139, value_111) = value_109;
            value_112 = value_141 + 1;
        }
        value_141 = value_112;
        if (value_107) {
            value_113 = value_109;
            value_114 = 0;
            value_115 = value_113 << 6;
            do {
                value_116 = value_140;
                value_117 = value_112 + 2;
                if (value_112 + 2 <= value_140) {
                    AT(uint16, value_139, value_112) = clock_sample_table[value_114 / 8 + 43803];
                    value_116 = value_140;
                    value_117 = value_141 + 2;
                }
                value_118 = value_117 + 1;
                value_141 = value_117;
                if (value_117 + 1 <= value_116) {
                    AT(uint8, value_139, value_117) = BYTE2(clock_sample_table[value_114 / 8 + 43803]);
                    value_116 = value_140;
                    value_118 = value_141 + 1;
                }
                value_119 = value_118 + 4;
                value_141 = value_118;
                if (value_118 + 4 <= value_116) {
                    AT(uint32, value_139, value_118) = HIGH32(clock_sample_table[value_114 / 8 + 43803]);
                    value_116 = value_140;
                    value_119 = value_141 + 4;
                }
                value_120 = clock_sample_table[value_114 / 8 + 43804];
                value_121 = value_119 + 4;
                value_141 = value_119;
                if (value_119 + 4 <= value_116) {
                    AT(uint32, value_139, value_119) = value_120;
                    value_116 = value_140;
                    value_121 = value_141 + 4;
                }
                value_122 = value_121 + 4;
                value_141 = value_121;
                if (value_121 + 4 <= value_116) {
                    AT(uint32, value_139, value_121) = HIGH32(value_120);
                    value_116 = value_140;
                    value_122 = value_141 + 4;
                }
                value_123 = *(uint64 *)((char *)0x558E8LL + (uint64)&clock_sample_table[value_114 / 8]);
                value_124 = value_122 + 4;
                value_141 = value_122;
                if (value_122 + 4 <= value_116) {
                    AT(uint32, value_139, value_122) = value_123;
                    value_116 = value_140;
                    value_124 = value_141 + 4;
                }
                value_125 = value_124 + 4;
                value_141 = value_124;
                if (value_124 + 4 <= value_116) {
                    AT(uint32, value_139, value_124) = HIGH32(value_123);
                    value_116 = value_140;
                    value_125 = value_141 + 4;
                }
                value_126 = clock_sample_table[value_114 / 8 + 43806];
                value_127 = value_125 + 4;
                value_141 = value_125;
                if (value_125 + 4 <= value_116) {
                    AT(uint32, value_139, value_125) = value_126;
                    value_116 = value_140;
                    value_127 = value_141 + 4;
                }
                value_128 = value_127 + 4;
                value_141 = value_127;
                if (value_127 + 4 <= value_116) {
                    AT(uint32, value_139, value_127) = HIGH32(value_126);
                    value_116 = value_140;
                    value_128 = value_141 + 4;
                }
                value_129 = value_128 + 4;
                value_141 = value_128;
                if (value_128 + 4 <= value_116) {
                    AT(uint32, value_139, value_128) = clock_sample_table[value_114 / 8 + 43807];
                    value_116 = value_140;
                    value_129 = value_141 + 4;
                }
                value_130 = value_129 + 4;
                value_141 = value_129;
                if (value_129 + 4 <= value_116) {
                    AT(uint32, value_139, value_129) = *(uint32 *)((char *)0x558FCLL + (uint64)&clock_sample_table[value_114 / 8]);
                    value_116 = value_140;
                    value_130 = value_141 + 4;
                }
                value_131 = value_130 + 4;
                value_141 = value_130;
                if (value_130 + 4 <= value_116) {
                    AT(uint32, value_139, value_130) = clock_sample_table[value_114 / 8 + 43808];
                    value_116 = value_140;
                    value_131 = value_141 + 4;
                }
                value_132 = value_131 + 4;
                value_141 = value_131;
                if (value_131 + 4 <= value_116) {
                    AT(uint32, value_139, value_131) = *(uint32 *)((char *)0x55904LL + (uint64)&clock_sample_table[value_114 / 8]);
                    value_116 = value_140;
                    value_132 = value_141 + 4;
                }
                value_133 = value_132 + 4;
                value_141 = value_132;
                if (value_132 + 4 <= value_116) {
                    AT(uint32, value_139, value_132) = *(uint32 *)((char *)0x55908LL + (uint64)&clock_sample_table[value_114 / 8]);
                    value_116 = value_140;
                    value_133 = value_141 + 4;
                }
                value_134 = value_133 + 4;
                value_141 = value_133;
                if (value_133 + 4 <= value_116) {
                    AT(uint32, value_139, value_133) = *(uint32 *)((char *)0x5590CLL + (uint64)&clock_sample_table[value_114 / 8]);
                    value_116 = value_140;
                    value_134 = value_141 + 4;
                }
                value_135 = value_134 + 4;
                value_141 = value_134;
                if (value_134 + 4 <= value_116) {
                    AT(uint32, value_139, value_134) = clock_sample_table[value_114 / 8 + 43810];
                    value_116 = value_140;
                    value_135 = value_141 + 4;
                }
                value_112 = value_135 + 1;
                value_141 = value_135;
                if (value_135 + 1 <= value_116) {
                    AT(uint8, value_139, value_135) = *((uint8 *)0x55914LL + (uint64)&clock_sample_table[value_114 / 8]);
                    value_112 = value_141 + 1;
                }
                value_114 += 64LL;
                value_141 = value_112;
            } while (value_115 != value_114);
        }
        goto LABEL_236;
    case 0xC:
        current_realtime_payload_length = 960;
        if ((uint16)realtime_payload_length < 0x3C0u)
            current_realtime_payload_length = realtime_payload_length;
        value_45 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = realtime_join_name;
            value_1 = value_140;
            value_45 = value_141 + 1;
        }
        value_46 = HIGH32(realtime_join_name);
        value_47 = value_45 + 4;
        value_141 = value_45;
        if (value_45 + 4 <= value_1) {
            AT(uint32, value_139, value_45) = DWORD2(realtime_join_name);
            value_1 = value_140;
            value_47 = value_141 + 4;
        }
        value_48 = value_47 + 4;
        value_141 = value_47;
        if (value_47 + 4 <= value_1) {
            AT(uint32, value_139, value_47) = value_46;
            value_1 = value_140;
            value_48 = value_141 + 4;
        }
        value_49 = value_48 + 2;
        value_141 = value_48;
        if (value_48 + 2 <= value_1) {
            AT(uint16, value_139, value_48) = current_realtime_payload_length;
            value_1 = value_140;
            value_49 = value_141 + 2;
        }
        value_50 = current_realtime_payload_length;
        value_141 = value_49;
        value_51 = value_49 + current_realtime_payload_length;
        if (value_51 > value_1)
            goto LABEL_235;
        pointer_1 = (void *)(value_139 + value_49);
        text_1 = (char *)&realtime_payload_length + 2;
    LABEL_200:
        memcpy(pointer_1, text_1, value_50);
        value_51 = value_141 + value_50;
    LABEL_235:
        value_141 = value_51;
    LABEL_236:
        result = value_141;
        if (value_141 > arg_2) {
            *(uint32 *)arg_3 = -8;
            AT(uint32, arg_3, 4) = result;
            result = 4294967288LL;
        }
        break;
    case 0xD:
        value_74 = DWORD1(realtime_join_name);
        value_75 = value_141 + 4;
        if (value_141 + 4 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name;
            value_1 = value_140;
            value_75 = value_141 + 4;
        }
        value_76 = value_75 + 4;
        value_141 = value_75;
        if (value_75 + 4 <= value_1) {
            AT(uint32, value_139, value_75) = value_74;
            value_1 = value_140;
            value_76 = value_141 + 4;
        }
        value_77 = BYTE8(realtime_join_name);
        value_78 = value_76 + 1;
        value_141 = value_76;
        if (value_76 + 1 <= value_1) {
            AT(uint8, value_139, value_76) = BYTE8(realtime_join_name);
            value_78 = value_141 + 1;
        }
        value_141 = value_78;
        if (value_77) {
            pointer_2 = &int_4175614;
            value_79 = 0;
            do {
                value_80 = value_140;
                value_81 = value_78 + 1;
                if (value_78 + 1 <= value_140) {
                    AT(uint8, value_139, value_78) = *((uint8 *)pointer_2 - 16);
                    value_80 = value_140;
                    value_81 = value_141 + 1;
                }
                value_82 = value_81 + 1;
                value_141 = value_81;
                if (value_81 + 1 <= value_80) {
                    AT(uint8, value_139, value_81) = *((uint8 *)pointer_2 - 15);
                    value_82 = value_141 + 1;
                }
                vector_15 = (Vec128)(uint32) * (pointer_2 - 3);
                value_141 = value_82;
                if ((vector_15.m128_i32[0] & 0x7FFFFFFFu) <= 0x7F7FFFFF) {
                    vector_15.m128_f32[0] = fmodf(vector_15.m128_f32[0], 6.2831855);
                    vector_16 = vector_15;
                    vector_16.m128_f32[0] = vector_15.m128_f32[0] + 6.2831855;
                    vector_17 = v_blendvps(vector_15, vector_16, v_cmpltss(vector_15, (Vec128)0));
                    vector_17.m128_f32[0] =
                        (float)((float)(vector_17.m128_f32[0] / 6.2831855) * 65536.0) +
                        AS_FLOAT(AS_UINT32((float)(vector_17.m128_f32[0] / 6.2831855) * 65536.0) & 0x80000000 | 0x3EFFFFFF);
                    value_83 = (int64)v_roundss(vector_17, vector_17, 11).m128_f32[0];
                } else {
                    LOW16(value_83) = 0;
                }
                value_84 = value_140;
                value_85 = value_82 + 2;
                if (value_82 + 2 <= value_140) {
                    AT(uint16, value_139, value_82) = value_83;
                    value_84 = value_140;
                    value_85 = value_141 + 2;
                }
                value_86 = value_85 + 4;
                value_141 = value_85;
                if (value_85 + 4 <= value_84) {
                    AT(uint32, value_139, value_85) = *(pointer_2 - 2);
                    value_84 = value_140;
                    value_86 = value_141 + 4;
                }
                value_87 = value_86 + 4;
                value_141 = value_86;
                if (value_86 + 4 <= value_84) {
                    AT(uint32, value_139, value_86) = *(pointer_2 - 1);
                    value_84 = value_140;
                    value_87 = value_141 + 4;
                }
                value_78 = value_87 + 4;
                value_141 = value_87;
                if (value_87 + 4 <= value_84) {
                    AT(uint32, value_139, value_87) = *pointer_2;
                    value_78 = value_141 + 4;
                }
                value_141 = value_78;
                if (value_79 + 1 >= BYTE8(realtime_join_name))
                    break;
                pointer_2 += 5;
                value_64 = value_79++ < 0x3F;
            } while (value_64);
        }
        goto LABEL_236;
    case 0xE:
        current_realtime_join_name_2 = realtime_join_name;
        value_55 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = realtime_join_name;
            value_55 = value_141 + 1;
        }
        value_141 = value_55;
        if (current_realtime_join_name_2) {
            current_realtime_payload_length_2 = &realtime_payload_length;
            value_56 = 0;
            do {
                value_57 = value_140;
                value_58 = value_55 + 1;
                if (value_55 + 1 <= value_140) {
                    AT(uint8, value_139, value_55) = *((uint8 *)current_realtime_payload_length_2 - 8);
                    value_57 = value_140;
                    value_58 = value_141 + 1;
                }
                value_59 = *(uint64 *)current_realtime_payload_length_2;
                value_60 = value_58 + 4;
                value_141 = value_58;
                if (value_58 + 4 <= value_57) {
                    AT(uint32, value_139, value_58) = value_59;
                    value_57 = value_140;
                    value_60 = value_141 + 4;
                }
                value_61 = value_60 + 4;
                value_141 = value_60;
                if (value_60 + 4 <= value_57) {
                    AT(uint32, value_139, value_60) = HIGH32(value_59);
                    value_57 = value_140;
                    value_61 = value_141 + 4;
                }
                value_62 = value_61 + 2;
                value_141 = value_61;
                if (value_61 + 2 <= value_57) {
                    AT(uint16, value_139, value_61) = *((uint16 *)current_realtime_payload_length_2 - 2);
                    value_57 = value_140;
                    value_62 = value_141 + 2;
                }
                value_63 = *((uint16 *)current_realtime_payload_length_2 - 2);
                value_141 = value_62;
                value_55 = value_62 + value_63;
                if (value_62 + value_63 <= value_57) {
                    memcpy((void *)(value_139 + value_62),
                           (char *)&clock_sample_table[43834] + *((uint16 *)current_realtime_payload_length_2 - 3), value_63);
                    value_55 = value_141 + value_63;
                }
                value_141 = value_55;
                if (value_56 + 1 >= (uint8)realtime_join_name)
                    break;
                current_realtime_payload_length_2 += 4;
                value_64 = value_56++ < 0xF;
            } while (value_64);
        }
        goto LABEL_236;
    case 0xF:
        value_14 = BYTE8(realtime_join_name);
        value_15 = DWORD1(realtime_join_name);
        value_16 = 31;
        value_17 = value_141 + 4;
        if (BYTE8(realtime_join_name) < 0x1Fu)
            value_16 = BYTE8(realtime_join_name);
        if (value_17 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name;
            value_1 = value_140;
            value_17 = value_141 + 4;
        }
        value_18 = value_17 + 4;
        value_141 = value_17;
        if (value_17 + 4 <= value_1) {
            AT(uint32, value_139, value_17) = value_15;
            value_1 = value_140;
            value_18 = value_141 + 4;
        }
        value_19 = value_18 + 1;
        value_141 = value_18;
        if (value_18 + 1 <= value_1) {
            AT(uint8, value_139, value_18) = value_16;
            value_19 = value_141 + 1;
        }
        value_141 = value_19;
        if (value_14) {
            LOW32(wide_3) = 0x7FFFFFFF;
            DWORD1(wide_3) = 0x7FFFFFFF;
            DWORD2(wide_3) = 0x7FFFFFFF;
            HIGH32(wide_3) = 0x7FFFFFFF;
            value_20 = 0;
            value_138 = value_16 << 6;
            wide_6 = wide_3;
            do {
                vector_1 = (Vec128)(uint64)clock_sample_table[value_20 / 8 + 43808];
                if ((*((uint8 *)0x55914LL + (uint64)&clock_sample_table[value_20 / 8]) & 8) != 0) {
                    vector_2.m128_i32[0] = 228737632;
                    vector_2.m128_i32[1] = 228737632;
                    vector_2.m128_i32[2] = 228737632;
                    vector_2.m128_i32[3] = 228737632;
                    value_21 = vector_1.m128_i16[0] & 0xFFF | (vector_1.m128_i32[1] << 12) & 0xFFF000;
                    vector_3 = v_blendvps(vector_1, vector_2, v_cmpltps((Vec128)(*(uint128 *)&vector_1 & wide_6), vector_2));
                    LOW32(wide_4) = -4096;
                    DWORD1(wide_4) = -4096;
                    DWORD2(wide_4) = -4096;
                    HIGH32(wide_4) = -4096;
                    wide_5 = *(uint128 *)&vector_3 & wide_4;
                    LOW32(wide_4) = 2048;
                    DWORD1(wide_4) = 2048;
                    DWORD2(wide_4) = 2048;
                    HIGH32(wide_4) = 2048;
                    vector_1 = (Vec128)(wide_5 | wide_4);
                } else {
                    value_21 = 0;
                }
                amount_1 = *(double *)&clock_sample_table[value_20 / 8 + 43804];
                amount_2 = *(double *)((char *)0x558E8LL + (uint64)&clock_sample_table[value_20 / 8]);
                amount_3 = *(double *)&clock_sample_table[value_20 / 8 + 43806];
                value_22 = value_140;
                value_23 = value_19 + 2;
                if (value_19 + 2 <= value_140) {
                    AT(uint16, value_139, value_19) = clock_sample_table[value_20 / 8 + 43803];
                    value_22 = value_140;
                    value_23 = value_141 + 2;
                }
                value_24 = value_23 + 1;
                value_141 = value_23;
                if (value_23 + 1 <= value_22) {
                    AT(uint8, value_139, value_23) = (BYTE2(clock_sample_table[value_20 / 8 + 43803]) << 7) |
                                                     *((uint8 *)0x55914LL + (uint64)&clock_sample_table[value_20 / 8]) & 0x7F;
                    value_22 = value_140;
                    value_24 = value_141 + 1;
                }
                value_25 = value_24 + 4;
                value_141 = value_24;
                if (value_24 + 4 <= value_22) {
                    AT(uint32, value_139, value_24) = HIGH32(clock_sample_table[value_20 / 8 + 43803]);
                    value_22 = value_140;
                    value_25 = value_141 + 4;
                }
                value_26 = value_25 + 4;
                value_141 = value_25;
                if (value_25 + 4 <= value_22) {
                    amount_4 = amount_1;
                    AT(float, value_139, value_25) = amount_4;
                    value_22 = value_140;
                    value_26 = value_141 + 4;
                }
                value_27 = value_26 + 4;
                value_141 = value_26;
                if (value_26 + 4 <= value_22) {
                    amount_5 = amount_2;
                    AT(float, value_139, value_26) = amount_5;
                    value_22 = value_140;
                    value_27 = value_141 + 4;
                }
                value_28 = value_27 + 4;
                value_141 = value_27;
                if (value_27 + 4 <= value_22) {
                    amount_6 = amount_3;
                    AT(float, value_139, value_27) = amount_6;
                    value_28 = value_141 + 4;
                }
                vector_4.m128_u64[1] = vector_1.m128_u64[1];
                value_141 = value_28;
                *(double *)vector_4.m128_u64 = atan2(vector_1.m128_f32[0], vector_1.m128_f32[1]);
                *(double *)vector_4.m128_u64 = *(double *)vector_4.m128_u64 + *(double *)vector_4.m128_u64;
                vector_4.m128_f32[0] = *(double *)vector_4.m128_u64;
                if ((vector_4.m128_i32[0] & 0x7FFFFFFFu) <= 0x7F7FFFFF) {
                    vector_4.m128_f32[0] = fmodf(vector_4.m128_f32[0], 6.2831855);
                    vector_5 = vector_4;
                    vector_5.m128_f32[0] = vector_4.m128_f32[0] + 6.2831855;
                    vector_6 = v_blendvps(vector_4, vector_5, v_cmpltss(vector_4, (Vec128)0));
                    vector_6.m128_f32[0] =
                        (float)((float)(vector_6.m128_f32[0] / 6.2831855) * 65536.0) +
                        AS_FLOAT(AS_UINT32((float)(vector_6.m128_f32[0] / 6.2831855) * 65536.0) & 0x80000000 | 0x3EFFFFFF);
                    value_29 = (int64)v_roundss(vector_6, vector_6, 11).m128_f32[0];
                } else {
                    LOW16(value_29) = 0;
                }
                value_30 = value_140;
                value_31 = value_28 + 2;
                if (value_28 + 2 <= value_140) {
                    AT(uint16, value_139, value_28) = value_29;
                    value_30 = value_140;
                    value_31 = value_141 + 2;
                }
                value_32 = value_31 + 3;
                value_141 = value_31;
                if (value_31 + 3 <= value_30) {
                    value_33 = value_139;
                    AT(uint16, value_139, value_31) = value_21;
                    *(uint8 *)(value_33 + value_31 + 2) = BYTE2(value_21);
                    value_30 = value_140;
                    value_32 = value_141 + 3;
                }
                value_34 = value_32 + 3;
                value_141 = value_32;
                if (value_32 + 3 <= value_30) {
                    vector_7 = (Vec128)LOW32(clock_sample_table[value_20 / 8 + 43807]);
                    value_35 = value_139;
                    value_36 = (int64)vector_7.m128_f32[0];
                    if (v_roundss(vector_7, vector_7, 11).m128_f32[0] != vector_7.m128_f32[0])
                        LOW32(value_36) = 0;
                    if (vector_7.m128_f32[0] >= 16777216.0)
                        LOW32(value_36) = 0;
                    if (vector_7.m128_f32[0] < 0.0)
                        LOW32(value_36) = 0;
                    AT(uint8, value_139, value_32) = value_36;
                    *(uint8 *)(value_35 + value_32 + 1) = BYTE1(value_36);
                    *(uint8 *)(value_35 + value_32 + 2) = BYTE2(value_36);
                    value_30 = value_140;
                    value_34 = value_141 + 3;
                }
                value_37 = value_34 + 3;
                value_141 = value_34;
                if (value_34 + 3 <= value_30) {
                    vector_8 = (Vec128) * (uint32 *)((char *)0x558FCLL + (uint64)&clock_sample_table[value_20 / 8]);
                    value_38 = value_139;
                    value_39 = (int64)vector_8.m128_f32[0];
                    if (v_roundss(vector_8, vector_8, 11).m128_f32[0] != vector_8.m128_f32[0])
                        LOW32(value_39) = 0;
                    if (vector_8.m128_f32[0] >= 16777216.0)
                        LOW32(value_39) = 0;
                    if (vector_8.m128_f32[0] < 0.0)
                        LOW32(value_39) = 0;
                    AT(uint8, value_139, value_34) = value_39;
                    *(uint8 *)(value_38 + value_34 + 1) = BYTE1(value_39);
                    *(uint8 *)(value_38 + value_34 + 2) = BYTE2(value_39);
                    value_37 = value_141 + 3;
                }
                vector_9 = (Vec128) * (uint32 *)((char *)0x55908LL + (uint64)&clock_sample_table[value_20 / 8]);
                LOW16(value_40) = 0x7FFF;
                value_141 = value_37;
                vector_9.m128d_f64[0] = 100.0 * *(float *)vector_9.m128d_f64 + 0.5;
                vector_10 = v_roundsd(vector_9, vector_9, 9);
                if (vector_10.m128d_f64[0] < 32767.0) {
                    LOW16(value_40) = -32767;
                    if (vector_10.m128d_f64[0] > -32767.0)
                        value_40 =
                            (int)AS_DOUBLE(*(uint128 *)&PUT_DOWN(v_cmpordsd(vector_10, vector_10)) & *(uint64 *)&vector_10.m128d_f64[0]);
                }
                value_41 = value_37 + 2;
                if (value_37 + 2 <= value_140) {
                    AT(uint16, value_139, value_37) = value_40;
                    value_41 = value_141 + 2;
                }
                vector_11 = (Vec128) * (uint32 *)((char *)0x5590CLL + (uint64)&clock_sample_table[value_20 / 8]);
                LOW16(value_42) = 0x7FFF;
                value_141 = value_41;
                vector_11.m128d_f64[0] = 100.0 * *(float *)vector_11.m128d_f64 + 0.5;
                vector_12 = v_roundsd(vector_11, vector_11, 9);
                if (vector_12.m128d_f64[0] < 32767.0) {
                    LOW16(value_42) = -32767;
                    if (vector_12.m128d_f64[0] > -32767.0)
                        value_42 =
                            (int)AS_DOUBLE(*(uint128 *)&PUT_DOWN(v_cmpordsd(vector_12, vector_12)) & *(uint64 *)&vector_12.m128d_f64[0]);
                }
                value_43 = value_41 + 2;
                if (value_41 + 2 <= value_140) {
                    AT(uint16, value_139, value_41) = value_42;
                    value_43 = value_141 + 2;
                }
                vector_13 = (Vec128)LOW32(clock_sample_table[value_20 / 8 + 43810]);
                LOW16(value_44) = 0x7FFF;
                value_141 = value_43;
                vector_13.m128d_f64[0] = 100.0 * *(float *)vector_13.m128d_f64 + 0.5;
                vector_14 = v_roundsd(vector_13, vector_13, 9);
                if (vector_14.m128d_f64[0] < 32767.0) {
                    LOW16(value_44) = -32767;
                    if (vector_14.m128d_f64[0] > -32767.0)
                        value_44 =
                            (int)AS_DOUBLE(*(uint128 *)&PUT_DOWN(v_cmpordsd(vector_14, vector_14)) & *(uint64 *)&vector_14.m128d_f64[0]);
                }
                value_19 = value_43 + 2;
                if (value_43 + 2 <= value_140) {
                    AT(uint16, value_139, value_43) = value_44;
                    value_19 = value_141 + 2;
                }
                value_20 += 64LL;
                value_141 = value_19;
            } while (value_138 != value_20);
        }
        goto LABEL_236;
    default:
        goto LABEL_236;
    }
    return result;
}

// Serialises one event according to its type.
uint64 encode_realtime_event(uint64 *pointer_1, uint8 *pointer_2) {
    uint64 value_1, result, value_3, value_5, value_6, value_7, value_8, value_13, value_14, value_15, value_16, value_17, value_18,
        value_19;
    uint64 value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27, value_28, value_29, value_30, value_31, value_32,
        value_33;
    uint64 value_34, value_35, value_36, value_38, value_39, value_40, value_41, value_42, value_43, value_44, value_49, value_50, value_52,
        value_53;
    uint64 value_54, value_55, value_56, value_57, value_58, value_59, value_60, value_61, value_62, value_63, value_64, value_65, value_66,
        value_67;
    uint64 value_68, value_70, value_72, value_73, value_75;
    int value_2, value_69;
    uint8 value_4, value_9, value_10, value_45, value_46, value_71;
    int64 value_11, value_12, value_47, value_48, value_74;
    int16 value_37;
    uint16 value_51;
    char *text_1;

    value_1 = pointer_1[2];
    result = value_1 + 1;
    value_2 = *pointer_2;
    if (value_1 + 1 <= pointer_1[1]) {
        *(uint8 *)(*pointer_1 + value_1) = *pointer_2;
        result = pointer_1[2] + 1;
    }
    pointer_1[2] = result;
    switch (value_2) {
    case 1:
        value_20 = result + 1;
        if (result + 1 <= pointer_1[1]) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_20 = pointer_1[2] + 1;
        }
        pointer_1[2] = value_20;
        value_21 = 24;
        value_38 = pointer_2[9];
        text_1 = (char *)(pointer_2 + 10);
        if (value_38 < 0x18)
            value_21 = value_38;
        if (value_38 > 0x18) {
            do {
                if (text_1[value_21] > -65)
                    break;
                if (!--value_21)
                    break;
            } while (value_21 < value_38);
        }
        goto LABEL_104;
    case 2:
    case 4:
    case 12:
    case 25:
    case 27:
        value_3 = result + 1;
        if (result + 1 > pointer_1[1])
            goto LABEL_176;
        value_4 = pointer_2[8];
        goto LABEL_6;
    case 3:
        value_20 = result + 1;
        if (result + 1 <= pointer_1[1]) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_20 = pointer_1[2] + 1;
        }
        pointer_1[2] = value_20;
        value_21 = 200;
        value_41 = pointer_2[9];
        text_1 = (char *)(pointer_2 + 10);
        if (value_41 < 0xC8)
            value_21 = value_41;
        if (value_41 > 0xC8) {
            do {
                if (text_1[value_21] > -65)
                    break;
                if (!--value_21)
                    break;
            } while (value_21 < value_41);
        }
        goto LABEL_104;
    case 6:
        value_28 = result + 1;
        if (result + 1 <= pointer_1[1]) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_28 = pointer_1[2] + 1;
        }
        pointer_1[2] = value_28;
        encode_vector_fields(pointer_1, pointer_2 + 16);
        value_29 = pointer_1[2];
        value_30 = pointer_1[1];
        result = (uint64)pointer_2;
        value_31 = value_29 + 4;
        if (value_29 + 4 <= value_30) {
            *(uint32 *)(*pointer_1 + value_29) = *((uint32 *)pointer_2 + 10);
            value_30 = pointer_1[1];
            value_31 = pointer_1[2] + 4;
        }
        value_32 = value_31 + 4;
        pointer_1[2] = value_31;
        if (value_31 + 4 <= value_30) {
            *(uint32 *)(*pointer_1 + value_31) = *((uint32 *)pointer_2 + 11);
            value_30 = pointer_1[1];
            value_32 = pointer_1[2] + 4;
        }
        value_27 = value_32 + 4;
        pointer_1[2] = value_32;
        if (value_32 + 4 <= value_30) {
            *(uint32 *)(*pointer_1 + value_32) = *((uint32 *)pointer_2 + 12);
            value_30 = pointer_1[1];
            value_27 = pointer_1[2] + 4;
        }
        value_3 = value_27 + 4;
        pointer_1[2] = value_27;
        if (value_27 + 4 > value_30)
            goto LABEL_176;
        result = *((uint32 *)pointer_2 + 13);
        goto LABEL_67;
    case 7:
        value_39 = pointer_1[1];
        value_40 = result + 1;
        if (result + 1 <= value_39) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_39 = pointer_1[1];
            value_40 = pointer_1[2] + 1;
        }
        result = value_40 + 1;
        pointer_1[2] = value_40;
        if (value_40 + 1 <= value_39) {
            *(uint8 *)(*pointer_1 + value_40) = pointer_2[9];
            value_39 = pointer_1[1];
            result = pointer_1[2] + 1;
        }
        value_3 = result + 2;
        pointer_1[2] = result;
        if (result + 2 > value_39)
            goto LABEL_176;
        value_37 = *((uint16 *)pointer_2 + 5);
        goto LABEL_95;
    case 8:
        value_33 = pointer_1[1];
        value_34 = result + 4;
        if (result + 4 <= value_33) {
            *(uint32 *)(*pointer_1 + result) = *((uint32 *)pointer_2 + 2);
            value_33 = pointer_1[1];
            value_34 = pointer_1[2] + 4;
        }
        value_3 = value_34 + 4;
        pointer_1[2] = value_34;
        if (value_34 + 4 > value_33)
            goto LABEL_176;
        result = *pointer_1;
        value_21 = 4;
        *(uint32 *)(*pointer_1 + value_34) = *((uint32 *)pointer_2 + 3);
        goto LABEL_175;
    case 9:
        value_3 = result + 2;
        if (result + 2 > pointer_1[1])
            goto LABEL_176;
        value_37 = *((uint16 *)pointer_2 + 4);
    LABEL_95:
        value_21 = 2;
        *(uint16 *)(*pointer_1 + result) = value_37;
        goto LABEL_175;
    case 10:
        value_43 = pointer_1[1];
        value_44 = result + 1;
        if (result + 1 <= value_43) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_43 = pointer_1[1];
            value_44 = pointer_1[2] + 1;
        }
        pointer_1[2] = value_44;
        value_45 = 64;
        result = value_44 + 1;
        value_46 = pointer_2[9];
        if (value_46 < 0x40u)
            value_45 = pointer_2[9];
        if (result <= value_43) {
            *(uint8 *)(*pointer_1 + value_44) = value_45;
            result = pointer_1[2] + 1;
        }
        pointer_1[2] = result;
        if (value_46) {
            value_47 = value_45;
            value_48 = 0;
            do {
                value_49 = pointer_1[1];
                value_50 = result + 4;
                if (result + 4 <= value_49) {
                    *(uint32 *)(*pointer_1 + result) = *(uint32 *)&pointer_2[8 * value_48 + 12];
                    value_49 = pointer_1[1];
                    value_50 = pointer_1[2] + 4;
                }
                result = value_50 + 4;
                pointer_1[2] = value_50;
                if (value_50 + 4 <= value_49) {
                    *(uint32 *)(*pointer_1 + value_50) = *(uint32 *)&pointer_2[8 * value_48 + 16];
                    result = pointer_1[2] + 4;
                }
                ++value_48;
                pointer_1[2] = result;
            } while (value_47 != value_48);
        }
        return result;
    case 11:
        value_3 = result + 1;
        if (result + 1 > pointer_1[1])
            goto LABEL_176;
        *(uint8 *)(*pointer_1 + result) = pointer_2[8] != 0;
        goto LABEL_174;
    case 13:
        value_7 = pointer_1[1];
        value_8 = result + 2;
        if (result + 2 <= value_7) {
            *(uint16 *)(*pointer_1 + result) = *((uint16 *)pointer_2 + 4);
            value_7 = pointer_1[1];
            value_8 = pointer_1[2] + 2;
        }
        pointer_1[2] = value_8;
        value_9 = 64;
        result = value_8 + 1;
        value_10 = pointer_2[10];
        if (value_10 < 0x40u)
            value_9 = pointer_2[10];
        if (result <= value_7) {
            *(uint8 *)(*pointer_1 + value_8) = value_9;
            result = pointer_1[2] + 1;
        }
        pointer_1[2] = result;
        if (value_10) {
            value_11 = value_9;
            value_12 = 0;
            do {
                value_13 = pointer_1[1];
                value_14 = result + 4;
                if (result + 4 <= value_13) {
                    *(uint32 *)(*pointer_1 + result) = *(uint32 *)&pointer_2[8 * value_12 + 12];
                    value_13 = pointer_1[1];
                    value_14 = pointer_1[2] + 4;
                }
                result = value_14 + 4;
                pointer_1[2] = value_14;
                if (value_14 + 4 <= value_13) {
                    *(uint32 *)(*pointer_1 + value_14) = *(uint32 *)&pointer_2[8 * value_12 + 16];
                    result = pointer_1[2] + 4;
                }
                ++value_12;
                pointer_1[2] = result;
            } while (value_11 != value_12);
        }
        return result;
    case 14:
        value_56 = pointer_1[1];
        value_6 = result + 2;
        if (result + 2 <= value_56) {
            *(uint16 *)(*pointer_1 + result) = *((uint16 *)pointer_2 + 4);
            value_56 = pointer_1[1];
            value_6 = pointer_1[2] + 2;
        }
        value_3 = value_6 + 1;
        pointer_1[2] = value_6;
        if (value_6 + 1 > value_56)
            goto LABEL_176;
        result = pointer_2[10];
        goto LABEL_140;
    case 15:
        value_57 = pointer_1[1];
        value_58 = result + 4;
        if (result + 4 <= value_57) {
            *(uint32 *)(*pointer_1 + result) = *((uint32 *)pointer_2 + 2);
            value_57 = pointer_1[1];
            value_58 = pointer_1[2] + 4;
        }
        result = value_58 + 4;
        pointer_1[2] = value_58;
        if (value_58 + 4 <= value_57) {
            *(uint32 *)(*pointer_1 + value_58) = *((uint32 *)pointer_2 + 3);
            value_57 = pointer_1[1];
            result = pointer_1[2] + 4;
        }
        value_3 = result + 4;
        pointer_1[2] = result;
        if (result + 4 > value_57)
            goto LABEL_176;
        value_21 = 4;
        *(uint32 *)(*pointer_1 + result) = *((uint32 *)pointer_2 + 4);
        goto LABEL_175;
    case 16:
        value_63 = pointer_1[1];
        value_64 = result + 1;
        if (result + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_63 = pointer_1[1];
            value_64 = pointer_1[2] + 1;
        }
        value_65 = value_64 + 2;
        pointer_1[2] = value_64;
        if (value_64 + 2 <= value_63) {
            *(uint16 *)(*pointer_1 + value_64) = *((uint16 *)pointer_2 + 5);
            value_63 = pointer_1[1];
            value_65 = pointer_1[2] + 2;
        }
        value_66 = value_65 + 1;
        pointer_1[2] = value_65;
        if (value_65 + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + value_65) = pointer_2[12];
            value_63 = pointer_1[1];
            value_66 = pointer_1[2] + 1;
        }
        value_67 = value_66 + 1;
        pointer_1[2] = value_66;
        if (value_66 + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + value_66) = pointer_2[13];
            value_63 = pointer_1[1];
            value_67 = pointer_1[2] + 1;
        }
        value_68 = value_67 + 1;
        pointer_1[2] = value_67;
        if (value_67 + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + value_67) = pointer_2[14];
            value_63 = pointer_1[1];
            value_68 = pointer_1[2] + 1;
        }
        result = value_68 + 1;
        pointer_1[2] = value_68;
        if (value_68 + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + value_68) = pointer_2[15];
            value_63 = pointer_1[1];
            result = pointer_1[2] + 1;
        }
        value_19 = result + 1;
        pointer_1[2] = result;
        if (result + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[16];
            value_63 = pointer_1[1];
            value_19 = pointer_1[2] + 1;
        }
        value_3 = value_19 + 1;
        pointer_1[2] = value_19;
        if (value_19 + 1 > value_63)
            goto LABEL_176;
        result = pointer_2[17];
        goto LABEL_173;
    case 17:
        value_59 = pointer_1[1];
        value_60 = result + 2;
        if (result + 2 <= value_59) {
            *(uint16 *)(*pointer_1 + result) = *((uint16 *)pointer_2 + 4);
            value_59 = pointer_1[1];
            value_60 = pointer_1[2] + 2;
        }
        value_61 = value_60 + 4;
        pointer_1[2] = value_60;
        if (value_60 + 4 <= value_59) {
            *(uint32 *)(*pointer_1 + value_60) = *((uint32 *)pointer_2 + 3);
            value_59 = pointer_1[1];
            value_61 = pointer_1[2] + 4;
        }
        value_62 = value_61 + 1;
        pointer_1[2] = value_61;
        if (value_61 + 1 <= value_59) {
            *(uint8 *)(*pointer_1 + value_61) = pointer_2[16];
            value_59 = pointer_1[1];
            value_62 = pointer_1[2] + 1;
        }
        result = value_62 + 1;
        pointer_1[2] = value_62;
        if (value_62 + 1 <= value_59) {
            *(uint8 *)(*pointer_1 + value_62) = pointer_2[17];
            value_59 = pointer_1[1];
            result = pointer_1[2] + 1;
        }
        value_3 = result + 1;
        pointer_1[2] = result;
        if (result + 1 > value_59)
            goto LABEL_176;
        value_4 = pointer_2[18];
        goto LABEL_6;
    case 18:
    case 23:
        value_5 = pointer_1[1];
        value_6 = result + 1;
        if (result + 1 <= value_5) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_5 = pointer_1[1];
            value_6 = pointer_1[2] + 1;
        }
        value_3 = value_6 + 1;
        pointer_1[2] = value_6;
        if (value_6 + 1 > value_5)
            goto LABEL_176;
        result = pointer_2[9];
    LABEL_140:
        *(uint8 *)(*pointer_1 + value_6) = result;
        goto LABEL_174;
    case 19:
        value_69 = *((uint32 *)pointer_2 + 3);
        value_70 = pointer_1[1];
        value_71 = -56;
        value_72 = result + 1;
        if ((uint8)value_69 < 0xC8u)
            value_71 = *((uint32 *)pointer_2 + 3);
        if (value_72 <= value_70) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_70 = pointer_1[1];
            value_72 = pointer_1[2] + 1;
        }
        value_73 = value_72 + 2;
        pointer_1[2] = value_72;
        if (value_72 + 2 <= value_70) {
            *(uint16 *)(*pointer_1 + value_72) = *((uint16 *)pointer_2 + 5);
            value_70 = pointer_1[1];
            value_73 = pointer_1[2] + 2;
        }
        result = value_73 + 1;
        pointer_1[2] = value_73;
        if (value_73 + 1 <= value_70) {
            *(uint8 *)(*pointer_1 + value_73) = value_71;
            result = pointer_1[2] + 1;
        }
        pointer_1[2] = result;
        if ((uint8)value_69) {
            value_74 = 0;
            do {
                value_75 = result + 4;
                if (result + 4 <= pointer_1[1]) {
                    *(uint32 *)(*pointer_1 + result) = *(uint32 *)&pointer_2[4 * value_74 + 16];
                    value_75 = pointer_1[2] + 4;
                }
                ++value_74;
                result = value_75;
                pointer_1[2] = value_75;
            } while (value_71 != value_74);
        }
        return result;
    case 20:
        value_15 = pointer_1[1];
        value_16 = result + 1;
        if (result + 1 <= value_15) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_15 = pointer_1[1];
            value_16 = pointer_1[2] + 1;
        }
        value_17 = value_16 + 4;
        pointer_1[2] = value_16;
        if (value_16 + 4 <= value_15) {
            *(uint32 *)(*pointer_1 + value_16) = *((uint32 *)pointer_2 + 3);
            value_15 = pointer_1[1];
            value_17 = pointer_1[2] + 4;
        }
        value_18 = value_17 + 4;
        pointer_1[2] = value_17;
        if (value_17 + 4 <= value_15) {
            *(uint32 *)(*pointer_1 + value_17) = *((uint32 *)pointer_2 + 4);
            value_15 = pointer_1[1];
            value_18 = pointer_1[2] + 4;
        }
        result = value_18 + 4;
        pointer_1[2] = value_18;
        if (value_18 + 4 <= value_15) {
            *(uint32 *)(*pointer_1 + value_18) = *((uint32 *)pointer_2 + 5);
            value_15 = pointer_1[1];
            result = pointer_1[2] + 4;
        }
        value_19 = result + 4;
        pointer_1[2] = result;
        if (result + 4 <= value_15) {
            *(uint32 *)(*pointer_1 + result) = *((uint32 *)pointer_2 + 6);
            value_15 = pointer_1[1];
            value_19 = pointer_1[2] + 4;
        }
        value_3 = value_19 + 1;
        pointer_1[2] = value_19;
        if (value_19 + 1 > value_15)
            goto LABEL_176;
        result = pointer_2[28];
    LABEL_173:
        *(uint8 *)(*pointer_1 + value_19) = result;
        goto LABEL_174;
    case 21:
        value_35 = pointer_1[1];
        value_36 = result + 1;
        if (result + 1 <= value_35) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_35 = pointer_1[1];
            value_36 = pointer_1[2] + 1;
        }
        result = value_36 + 1;
        pointer_1[2] = value_36;
        if (value_36 + 1 <= value_35) {
            *(uint8 *)(*pointer_1 + value_36) = pointer_2[9];
            value_35 = pointer_1[1];
            result = pointer_1[2] + 1;
        }
        value_3 = result + 1;
        pointer_1[2] = result;
        if (result + 1 > value_35)
            goto LABEL_176;
        value_4 = pointer_2[10];
    LABEL_6:
        *(uint8 *)(*pointer_1 + result) = value_4;
    LABEL_174:
        value_21 = 1;
        goto LABEL_175;
    case 22:
        value_23 = pointer_1[1];
        value_24 = result + 1;
        if (result + 1 <= value_23) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_23 = pointer_1[1];
            value_24 = pointer_1[2] + 1;
        }
        value_25 = value_24 + 1;
        pointer_1[2] = value_24;
        if (value_24 + 1 <= value_23) {
            *(uint8 *)(*pointer_1 + value_24) = pointer_2[9];
            value_23 = pointer_1[1];
            value_25 = pointer_1[2] + 1;
        }
        value_26 = value_25 + 1;
        pointer_1[2] = value_25;
        if (value_25 + 1 <= value_23) {
            *(uint8 *)(*pointer_1 + value_25) = pointer_2[10];
            value_23 = pointer_1[1];
            value_26 = pointer_1[2] + 1;
        }
        result = value_26 + 4;
        pointer_1[2] = value_26;
        if (value_26 + 4 <= value_23) {
            *(uint32 *)(*pointer_1 + value_26) = *((uint32 *)pointer_2 + 3);
            value_23 = pointer_1[1];
            result = pointer_1[2] + 4;
        }
        value_27 = result + 4;
        pointer_1[2] = result;
        if (result + 4 <= value_23) {
            *(uint32 *)(*pointer_1 + result) = *((uint32 *)pointer_2 + 4);
            value_23 = pointer_1[1];
            value_27 = pointer_1[2] + 4;
        }
        value_3 = value_27 + 4;
        pointer_1[2] = value_27;
        if (value_27 + 4 > value_23)
            goto LABEL_176;
        result = *((uint32 *)pointer_2 + 5);
    LABEL_67:
        value_21 = 4;
        *(uint32 *)(*pointer_1 + value_27) = result;
        goto LABEL_175;
    case 24:
        value_51 = 480;
        value_52 = result + 1;
        if ((uint16) * ((uint32 *)pointer_2 + 3) < 0x1E0u)
            value_51 = *((uint32 *)pointer_2 + 3);
        value_53 = pointer_1[1];
        if (value_52 <= value_53) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_53 = pointer_1[1];
            value_52 = pointer_1[2] + 1;
        }
        value_54 = value_52 + 1;
        pointer_1[2] = value_52;
        if (value_52 + 1 <= value_53) {
            *(uint8 *)(*pointer_1 + value_52) = pointer_2[9];
            value_53 = pointer_1[1];
            value_54 = pointer_1[2] + 1;
        }
        value_55 = value_54 + 1;
        pointer_1[2] = value_54;
        if (value_54 + 1 <= value_53) {
            *(uint8 *)(*pointer_1 + value_54) = pointer_2[10];
            value_53 = pointer_1[1];
            value_55 = pointer_1[2] + 1;
        }
        result = value_55 + 2;
        pointer_1[2] = value_55;
        if (value_55 + 2 <= value_53) {
            *(uint16 *)(*pointer_1 + value_55) = value_51;
            value_53 = pointer_1[1];
            result = pointer_1[2] + 2;
        }
        value_21 = value_51;
        pointer_1[2] = result;
        value_3 = result + value_51;
        if (value_3 > value_53)
            goto LABEL_176;
        text_1 = (char *)(pointer_2 + 14);
        goto LABEL_133;
    case 26:
        value_20 = result + 1;
        if (result + 1 <= pointer_1[1]) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_20 = pointer_1[2] + 1;
        }
        pointer_1[2] = value_20;
        value_21 = 24;
        value_22 = pointer_2[9];
        text_1 = (char *)(pointer_2 + 10);
        if (value_22 < 0x18)
            value_21 = value_22;
        if (value_22 > 0x18) {
            do {
                if (text_1[value_21] > -65)
                    break;
                if (!--value_21)
                    break;
            } while (value_21 < value_22);
        }
    LABEL_104:
        value_42 = pointer_1[1];
        result = value_20 + 1;
        if (value_20 + 1 <= value_42) {
            *(uint8 *)(*pointer_1 + value_20) = value_21;
            value_42 = pointer_1[1];
            result = pointer_1[2] + 1;
        }
        value_3 = result + value_21;
        pointer_1[2] = result;
        if (result + value_21 > value_42)
            goto LABEL_176;
    LABEL_133:
        result = (uint64)memcpy((void *)(*pointer_1 + result), text_1, value_21);
    LABEL_175:
        value_3 = pointer_1[2] + value_21;
    LABEL_176:
        pointer_1[2] = value_3;
        break;
    default:
        return result;
    }
    return result;
}

// Appends a group of 32 bit values to a packet.
uint64 encode_vector_fields(uint64 *pointer_1, int64 *pointer_2) {
    uint64 value_1, result, value_3, value_4, value_5, value_7, value_8, value_10;
    int64 value_2, value_6, value_9;

    value_1 = pointer_1[2];
    value_2 = *pointer_2;
    result = pointer_1[1];
    value_3 = value_1 + 4;
    if (value_1 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_1) = value_2;
        result = pointer_1[1];
        value_3 = pointer_1[2] + 4;
    }
    value_4 = value_3 + 4;
    pointer_1[2] = value_3;
    if (value_3 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_3) = HIGH32(value_2);
        result = pointer_1[1];
        value_4 = pointer_1[2] + 4;
    }
    pointer_1[2] = value_4;
    value_5 = value_4 + 4;
    value_6 = pointer_2[1];
    if (value_4 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_4) = value_6;
        result = pointer_1[1];
        value_5 = pointer_1[2] + 4;
    }
    value_7 = value_5 + 4;
    pointer_1[2] = value_5;
    if (value_5 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_5) = HIGH32(value_6);
        result = pointer_1[1];
        value_7 = pointer_1[2] + 4;
    }
    pointer_1[2] = value_7;
    value_8 = value_7 + 4;
    value_9 = pointer_2[2];
    if (value_7 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_7) = value_9;
        result = pointer_1[1];
        value_8 = pointer_1[2] + 4;
    }
    value_10 = value_8 + 4;
    pointer_1[2] = value_8;
    if (value_8 + 4 <= result) {
        result = *pointer_1;
        *(uint32 *)(*pointer_1 + value_8) = HIGH32(value_9);
        value_10 = pointer_1[2] + 4;
    }
    pointer_1[2] = value_10;
    return result;
}

// Serialises one entity's state in compact form.
uint64 encode_entity_state(uint64 *pointer_1, int64 arg_1) {
    uint32 value_1;
    int64 value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_15, value_16,
        value_17;
    int64 value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27, value_28, value_29, value_30,
        value_31;
    int64 value_33;
    uint64 result, value_13, value_14;
    Vec128 vector_1, vector_2, vector_3, vector_4;
    int value_32;
    float amount_1;

    value_1 = (*(uint32 *)arg_1 & 0xFFFFE6FE) + 2048;
    if (!AT(uint8, arg_1, 9))
        value_1 = *(uint32 *)arg_1 & 0xFFFFE6FE;
    if (AT(uint8, arg_1, 7))
        LOW16(value_1) = ((AT(uint8, arg_1, 8) != 0) << 8) | value_1 | ((AT(uint8, arg_1, 138) != 0) << 12) | 1;
    value_2 = pointer_1[2];
    value_3 = value_2 + 2;
    if ((uint64)(value_2 + 2) <= pointer_1[1]) {
        *(uint16 *)(*pointer_1 + value_2) = value_1;
        value_3 = pointer_1[2] + 2LL;
    }
    pointer_1[2] = value_3;
    encode_vector_fields(pointer_1, arg_1 + 24);
    value_4 = pointer_1[2];
    result = pointer_1[1];
    value_5 = value_4 + 4;
    if (value_4 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_4) = AT(uint32, arg_1, 48);
        result = pointer_1[1];
        value_5 = pointer_1[2] + 4LL;
    }
    value_6 = value_5 + 4;
    pointer_1[2] = value_5;
    if (value_5 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_5) = AT(uint32, arg_1, 52);
        result = pointer_1[1];
        value_6 = pointer_1[2] + 4LL;
    }
    value_7 = value_6 + 4;
    pointer_1[2] = value_6;
    if (value_6 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_6) = AT(uint32, arg_1, 56);
        result = pointer_1[1];
        value_7 = pointer_1[2] + 4LL;
    }
    value_8 = value_7 + 4;
    pointer_1[2] = value_7;
    if (value_7 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_7) = AT(uint32, arg_1, 60);
        result = pointer_1[1];
        value_8 = pointer_1[2] + 4LL;
    }
    value_9 = value_8 + 1;
    pointer_1[2] = value_8;
    if (value_8 + 1 <= result) {
        *(uint8 *)(*pointer_1 + value_8) = AT(uint8, arg_1, 2);
        result = pointer_1[1];
        value_9 = pointer_1[2] + 1LL;
    }
    value_10 = value_9 + 4;
    pointer_1[2] = value_9;
    if (value_9 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_9) = AT(uint32, arg_1, 12);
        result = pointer_1[1];
        value_10 = pointer_1[2] + 4LL;
    }
    value_11 = value_10 + 1;
    pointer_1[2] = value_10;
    if (value_10 + 1 <= result) {
        *(uint8 *)(*pointer_1 + value_10) = AT(uint8, arg_1, 3);
        result = pointer_1[1];
        value_11 = pointer_1[2] + 1LL;
    }
    value_12 = value_11 + 1;
    pointer_1[2] = value_11;
    if (value_11 + 1 <= result) {
        *(uint8 *)(*pointer_1 + value_11) = AT(uint8, arg_1, 4);
        result = pointer_1[1];
        value_12 = pointer_1[2] + 1LL;
    }
    value_13 = value_12 + 4;
    pointer_1[2] = value_12;
    if (value_12 + 4 <= result) {
        result = AT(uint32, arg_1, 16);
        *(uint32 *)(*pointer_1 + value_12) = result;
        value_13 = pointer_1[2] + 4LL;
    }
    pointer_1[2] = value_13;
    if (AT(uint8, arg_1, 7)) {
        value_14 = pointer_1[1];
        value_15 = value_13 + 4;
        if (value_13 + 4 <= value_14) {
            *(uint32 *)(*pointer_1 + value_13) = AT(uint32, arg_1, 20);
            value_14 = pointer_1[1];
            value_15 = pointer_1[2] + 4LL;
        }
        value_16 = value_15 + 1;
        pointer_1[2] = value_15;
        if (value_15 + 1 <= value_14) {
            *(uint8 *)(*pointer_1 + value_15) = AT(uint8, arg_1, 5);
            value_14 = pointer_1[1];
            value_16 = pointer_1[2] + 1LL;
        }
        value_17 = value_16 + 1;
        pointer_1[2] = value_16;
        if (value_16 + 1 <= value_14) {
            *(uint8 *)(*pointer_1 + value_16) = AT(uint8, arg_1, 6);
            value_17 = pointer_1[2] + 1LL;
        }
        pointer_1[2] = value_17;
        encode_vector_fields(pointer_1, arg_1 + 64);
        value_18 = pointer_1[2];
        result = pointer_1[1];
        value_19 = value_18 + 4;
        if (value_18 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_18) = AT(uint32, arg_1, 88);
            result = pointer_1[1];
            value_19 = pointer_1[2] + 4LL;
        }
        value_20 = value_19 + 4;
        pointer_1[2] = value_19;
        if (value_19 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_19) = AT(uint32, arg_1, 92);
            result = pointer_1[1];
            value_20 = pointer_1[2] + 4LL;
        }
        value_21 = value_20 + 4;
        pointer_1[2] = value_20;
        if (value_20 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_20) = AT(uint32, arg_1, 96);
            result = pointer_1[1];
            value_21 = pointer_1[2] + 4LL;
        }
        value_22 = value_21 + 4;
        pointer_1[2] = value_21;
        if (value_21 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_21) = AT(uint32, arg_1, 100);
            result = pointer_1[1];
            value_22 = pointer_1[2] + 4LL;
        }
        value_23 = value_22 + 4;
        pointer_1[2] = value_22;
        if (value_22 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_22) = AT(uint32, arg_1, 104);
            result = pointer_1[1];
            value_23 = pointer_1[2] + 4LL;
        }
        value_24 = value_23 + 4;
        pointer_1[2] = value_23;
        if (value_23 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_23) = AT(uint32, arg_1, 108);
            result = pointer_1[1];
            value_24 = pointer_1[2] + 4LL;
        }
        value_25 = value_24 + 4;
        pointer_1[2] = value_24;
        if (value_24 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_24) = AT(uint32, arg_1, 112);
            result = pointer_1[1];
            value_25 = pointer_1[2] + 4LL;
        }
        value_26 = value_25 + 4;
        pointer_1[2] = value_25;
        if (value_25 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_25) = AT(uint32, arg_1, 116);
            result = pointer_1[1];
            value_26 = pointer_1[2] + 4LL;
        }
        value_27 = value_26 + 4;
        pointer_1[2] = value_26;
        if (value_26 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_26) = AT(uint32, arg_1, 120);
            result = pointer_1[1];
            value_27 = pointer_1[2] + 4LL;
        }
        value_28 = value_27 + 4;
        pointer_1[2] = value_27;
        if (value_27 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_27) = AT(uint32, arg_1, 124);
            result = pointer_1[1];
            value_28 = pointer_1[2] + 4LL;
        }
        value_29 = value_28 + 4;
        pointer_1[2] = value_28;
        if (value_28 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_28) = AT(uint32, arg_1, 128);
            result = pointer_1[1];
            value_29 = pointer_1[2] + 4LL;
        }
        value_30 = value_29 + 1;
        pointer_1[2] = value_29;
        if (value_29 + 1 <= result) {
            *(uint8 *)(*pointer_1 + value_29) = AT(uint8, arg_1, 132);
            result = pointer_1[1];
            value_30 = pointer_1[2] + 1LL;
        }
        value_13 = value_30 + 1;
        pointer_1[2] = value_30;
        if (value_30 + 1 <= result) {
            result = AT(uint8, arg_1, 133);
            *(uint8 *)(*pointer_1 + value_30) = result;
            value_13 = pointer_1[2] + 1LL;
        }
        pointer_1[2] = value_13;
        if (AT(uint8, arg_1, 8)) {
            result = value_13 + 4;
            if (value_13 + 4 <= pointer_1[1]) {
                *(uint32 *)(*pointer_1 + value_13) = AT(uint32, arg_1, 134);
                result = pointer_1[2] + 4LL;
            }
            value_13 = result;
            pointer_1[2] = result;
        }
        if (AT(uint8, arg_1, 138)) {
            result = value_13 + 2;
            if (value_13 + 2 <= pointer_1[1]) {
                *(uint16 *)(*pointer_1 + value_13) = AT(uint16, arg_1, 140);
                result = pointer_1[2] + 2LL;
            }
            value_13 = result;
            pointer_1[2] = result;
        }
    }
    if (AT(uint8, arg_1, 9)) {
        vector_1 = (Vec128)AT(uint32, arg_1, 144);
        if ((AT(uint32, arg_1, 144) & 0x7FFFFFFFu) <= 0x7F7FFFFF) {
            vector_1.m128_f32[0] = fmodf(vector_1.m128_f32[0], 6.2831855);
            vector_2 = vector_1;
            vector_2.m128_f32[0] = vector_1.m128_f32[0] + 6.2831855;
            vector_3 = v_blendvps(vector_1, vector_2, v_cmpltss(vector_1, (Vec128)0));
            vector_3.m128_f32[0] = (float)((float)(vector_3.m128_f32[0] / 6.2831855) * 65536.0) +
                                   AS_FLOAT(AS_UINT32((float)(vector_3.m128_f32[0] / 6.2831855) * 65536.0) & 0x80000000 | 0x3EFFFFFF);
            value_31 = (int64)v_roundss(vector_3, vector_3, 11).m128_f32[0];
        } else {
            LOW16(value_31) = 0;
        }
        result = value_13 + 2;
        if (value_13 + 2 <= pointer_1[1]) {
            *(uint16 *)(*pointer_1 + value_13) = value_31;
            result = pointer_1[2] + 2LL;
        }
        pointer_1[2] = result;
        if ((AT(uint32, arg_1, 148) & 0x7FFFFFFFu) <= 0x7F7FFFFF) {
            amount_1 = minf(1.5707964, maxf(-1.5707964, AT(float, arg_1, 148)));
            vector_4 = (Vec128)0x3FC90FDBu;
            vector_4.m128_f32[0] = (float)((float)(amount_1 / 1.5707964) * 32767.0) +
                                   AS_FLOAT(AS_UINT32((float)(amount_1 / 1.5707964) * 32767.0) & 0x80000000 | 0x3EFFFFFF);
            value_32 = (int)v_roundss(vector_4, vector_4, 11).m128_f32[0];
        } else {
            LOW16(value_32) = 0;
        }
        value_33 = result + 2;
        if (result + 2 <= pointer_1[1]) {
            *(uint16 *)(*pointer_1 + result) = value_32;
            value_33 = pointer_1[2] + 2LL;
        }
        pointer_1[2] = value_33;
    }
    return result;
}

extern Vec256 ymmword_4173C58;
extern Vec256 ymmword_411FD4A;
extern Vec256 ymmword_411FD8A;
extern Vec256 ymmword_411FDAA;

// Builds and sends the first realtime packet with the player's name and look.
int64 send_realtime_join_packet(void) {
    uint64 current_realtime_room_name_length;
    double amount_1;
    int64 result, value_1;
    Vec256 vector_1;
    int value_2;

    memset(&keepalive_packet_buffer, 0, 0x3498u);
    LOW8(ymmword_4173C58.m256_f32[3]) = 1;
    current_realtime_room_name_length = 24;
    if ((uint8)realtime_room_name_length < 0x18uLL)
        current_realtime_room_name_length = (uint8)realtime_room_name_length;
    if ((uint8)realtime_room_name_length > 0x18uLL) {
        do {
            if (*((char *)&clock_sample_table + current_realtime_room_name_length + 26) > -65)
                break;
            if (!--current_realtime_room_name_length)
                break;
        } while (current_realtime_room_name_length < (uint8)realtime_room_name_length);
    }
    memcpy((char *)&realtime_join_name + 1, &block_411fd4a, current_realtime_room_name_length);
    *((uint8 *)&clock_sample_table + current_realtime_room_name_length + 350409) = 0;
    LOW8(realtime_join_name) = current_realtime_room_name_length;
    if (online_protocol_byte_411fdd3) {
        value_1 = 0;
        value_2 = 0;
        vector_1 = block_ae98e0;
        update_sha256(&value_1, (int64)&ymmword_411FD4A.m256_f32[6] + 1, (uint8)byte_411fd49);
        update_sha256(&value_1, &online_protocol_block_411fe9d, 16);
        ((int64 (*)())finish_sha256)(&value_1, (char *)&realtime_key_material + 6, -1.56712498683446e-22);
    }
    online_protocol_data_4175636 = HIGH16(ymmword_411FD8A.m256_f32[7]);
    *(int *)((char *)&online_client_int_4175630 + 2) = *(uint32 *)((char *)&ymmword_411FD8A.m256_f32[6] + 2);
    amount_1 = *(double *)ymmword_411FDAA.m256_f32;
    online_protocol_data_4175638 = block_411fdaa;
    result = build_realtime_packet(&realtime_send_buffer, 0x494u, &value_1);
    if ((int)result < 0) {
        ++realtime_change_count;
    } else if (realtime_send_function) {
        return ((long (*)())realtime_send_function)(realtime_send_context, &realtime_send_buffer, (uint32)result, amount_1);
    }
    return result;
}

// ============================================================================
//  Realtime Receiving
// ============================================================================

extern Vec256 ymmword_4178AB2;
extern Vec256 ymmword_4178AD2;
extern Vec256 ymmword_4173C58;
extern Vec256 ymmword_411FE74;
extern Vec256 ymmword_4178B32;
extern Vec256 ymmword_4178A92;

// Parses an incoming realtime sync packet with poses, events and entities.
void handle_realtime_packet(uint32 arg_1, int64 arg_2) {
    Vec128 vector_1, vector_8, vector_19, vector_24, vector_25, vector_26, vector_27, vector_28, vector_29;
    char current_realtime_room_mode, value_11, value_12, value_14, value_15, value_40, value_44, value_60, value_83, value_119, value_130,
        value_139;
    int64 value_1, value_2, value_4, value_16, value_17, value_23, value_30, value_32, value_33, value_34, value_35, value_36, value_41,
        value_42;
    int64 value_43, value_45, value_46, value_47, current_realtime_peer_record, value_50, value_56, value_57, value_64, value_65,
        current_realtime_send_context, value_69, value_70, value_72;
    int64 value_73, value_74, value_76, value_77, current_reliable_queue_free_count, value_90, value_91, value_92, value_93, value_95,
        value_96, current_reliable_queue_free_count_2, value_105, value_106;
    int64 value_109, value_110, value_112, value_113, value_114, value_115, value_117, value_122, value_129, value_131, value_138,
        value_145, value_146, value_150;
    int64 value_151, value_156, value_157;
    uint64 value_3, value_5, value_7, value_9, value_19, value_26, value_28, value_29, value_31, value_37, value_39, value_48, value_51,
        value_52;
    uint64 value_53, value_54, value_55, value_59, value_61, value_62, value_63, i, value_80, value_82, value_103, value_116, value_118,
        value_126;
    uint64 value_127, value_133, value_134, value_140, value_143, current_realtime_peer_record_3, value_149, value_152, value_154,
        value_155, value_158, value_159, value_160, value_162;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_30;
    int128 wide_31, wide_32, wide_33, wide_34, wide_35, wide_36, wide_37, wide_38, wide_39, wide_40, wide_41, wide_42, wide_43, wide_44;
    int128 wide_45, wide_46, wide_47, wide_48, wide_49, wide_50, wide_51, wide_52, wide_53, wide_54, wide_55, wide_56, wide_57, wide_58;
    int128 wide_59, wide_60, wide_63, wide_64, wide_65, wide_66, wide_67, wide_68, wide_69, wide_70, wide_71, wide_72, wide_73, wide_74;
    int128 wide_75, wide_76, wide_77, wide_78, wide_79, wide_80, wide_81, wide_82, wide_83, wide_84, wide_85, wide_86, wide_87, wide_88;
    int128 current_realtime_peer_record_4, wide_89, wide_90, wide_91, wide_92, wide_93, wide_94, wide_95, wide_96;
    int16 value_6, value_13, value_79, value_81, value_98, current_realtime_last_sequence, value_104, value_121, value_135, value_144;
    bool value_8, value_25;
    int value_10, value_18, value_22, value_24, value_27, value_38, value_49, value_66, value_68, value_71, realtime_packet, value_85,
        value_88, value_89;
    int current_realtime_acknowledge_base, value_107, value_108, value_123, value_128, value_132, value_137, value_141, value_148,
        current_realtime_acknowledge_bits, value_161, value_163;
    uint8 value_20, value_21, current_reliable_queue_head, value_84, value_87, current_reliable_queue_head_2, value_120, value_136,
        current_realtime_peer_record_2, value_147, value_153;
    uint32 value_58, value_86, value_100, value_101, value_102, value_111, value_124;
    uint32 value_75, value_94, value_125;
    Vec128 vector_2, vector_6, vector_9, vector_10, vector_11, vector_12, vector_13, vector_17, vector_20, vector_21, vector_22, vector_23;
    Vec256 vector_3, vector_4, vector_5, vector_7, vector_14, vector_15, vector_16, vector_18;
    uint128 wide_28, wide_29, wide_61, wide_62;
    BOOL value_78, value_97;
    double amount_1, amount_2, amount_3, amount_5;
    uint16 value_99;
    float amount_4, amount_6, amount_7, amount_8, amount_9;
    int16 *pointer_1;
    int16 *pointer_2;
    int64 *pointer_3;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    int *pointer_4;
    int64 *pointer_5;
    int *pointer_6;
    char *text_5;
    uint32 *pointer_7;
    uint32 *pointer_8;
    char *text_6;
    uint8 *pointer_9;
    char *text_7;
    uint8 *pointer_10;
    char *text_8;
    uint8 *pointer_11;
    uint32 *pointer_12;
    uint32 *pointer_13;
    uint32 *pointer_14;
    uint32 *pointer_15;
    uint32 *pointer_16;
    uint64 *pointer_17;
    char *text_9;
    char *text_10;
    void (*value_67)(int64, int128 *, double);
    int128 *pointer_18;
    char *text_11;
    char *text_12;
    char *text_13;
    int128 *pointer_19;
    int128 *pointer_20;
    char *text_14;
    char *text_15;
    char *text_16;
    uint16 *pointer_21;
    uint16 *pointer_22;
    float *pointer_23;
    char *text_17;
    int16 *pointer_24;
    uint8 *pointer_25;
    uint8 *pointer_26;
    int16 *pointer_27;
    char *text_18;
    char *text_19;
    char *text_20;
    uint8 *pointer_28;
    int16 *pointer_29;
    int *pointer_30;
    uint32 *pointer_31;
    uint128 *pointer_32;
    void (*value_142)(int64, int128 *);
    uint64 *pointer_33;
    int128 *pointer_34;
    int16 *pointer_35;

    // Never set in the original either: leftovers of the registers.
    memset_zero(vector_1);
    if (!arg_1 || !LOW32(clock_sample_table[0]))
        return;
    memset(&online_protocol_int_41770f0, 0, 0x3498u);
    wide_93 = 0u;
    if (arg_1 > 0x494) {
    LABEL_12:
        ++*(uint64 *)realtime_stats;
        return;
    }
    if (arg_1 < 4)
        goto LABEL_5;
    if ((uint32)online_packet_header != 810964562)
        goto LABEL_12;
    if (arg_1 < 6)
        goto LABEL_5;
    if (WORD2(online_packet_header))
        goto LABEL_12;
    if (arg_1 == 6) {
    LABEL_5:
        realtime_room_mode = 0;
    LABEL_6:
        online_protocol_int_41770f0 = 0;
        LOW16(realtime_receive_gap) = 0;
        goto LABEL_7;
    }
    current_realtime_room_mode = BYTE6(online_packet_header);
    realtime_room_mode = BYTE6(online_packet_header);
    if (arg_1 == 7) {
        online_protocol_int_41770f0 = 0;
    LABEL_17:
        realtime_receive_gap = 0;
        goto LABEL_8;
    }
    if (arg_1 < 0xC)
        goto LABEL_6;
    online_protocol_int_41770f0 = DWORD2(online_packet_header);
    if (arg_1 < 0xE)
        goto LABEL_17;
    LOW16(realtime_receive_gap) = WORD6(online_packet_header);
    if (arg_1 < 0x10) {
    LABEL_7:
        HIGH16(realtime_receive_gap) = 0;
    LABEL_8:
        realtime_room_number = 0;
        goto LABEL_12;
    }
    HIGH16(realtime_receive_gap) = HIGH16(online_packet_header);
    if (arg_1 <= 0x13)
        goto LABEL_8;
    *(uint64 *)&wide_92 = (char *)&server_packet_body + 4;
    *((uint64 *)&wide_92 + 1) = arg_1 - 20LL;
    realtime_room_number = server_packet_body;
    if ((BYTE7(online_packet_header) & 1) == 0)
        goto LABEL_23;
    if (arg_1 == 20)
        goto LABEL_12;
    *(uint64 *)&wide_92 = (char *)&server_packet_body + 5;
    *((uint64 *)&wide_92 + 1) = arg_1 - 21LL;
    pointer_35 = (int16 *)BYTE4(server_packet_body);
    if ((uint8)(BYTE4(server_packet_body) - 9) < 0xF8u)
        goto LABEL_12;
    pointer_1 = 0;
    value_162 = (uint64)&online_protocol_data_4177120;
    while (2) {
        if ((uint32)wide_93 || (value_4 = *((uint64 *)&wide_92 + 1), *((uint64 *)&wide_92 + 1) < 2u)) {
            *((uint16 *)&clock_sample_table[44665] + (uint64)pointer_1 + 3) = 0;
            goto LABEL_12;
        }
        pointer_2 = (int16 *)wide_92;
        *(uint64 *)&wide_92 = wide_92 + 2;
        value_5 = *((uint64 *)&wide_92 + 1) - 2LL;
        *((uint64 *)&wide_92 + 1) -= 2LL;
        if (pointer_2)
            value_6 = *pointer_2;
        else
            value_6 = 0;
        *((uint16 *)&clock_sample_table[44665] + (uint64)pointer_1 + 3) = value_6;
        if (value_5 < 2)
            goto LABEL_12;
        *(uint64 *)&wide_92 = pointer_2 + 2;
        *((uint64 *)&wide_92 + 1) = value_4 - 4;
        value_7 = (uint16)pointer_2[1];
        value_8 = value_4 - 4 < value_7;
        value_9 = value_4 - 4 - value_7;
        if (value_8)
            goto LABEL_12;
        *(uint64 *)&wide_92 = (char *)pointer_2 + value_7 + 4;
        *((uint64 *)&wide_92 + 1) = value_9;
        pointer_3 = &clock_sample_table[102 * (uint64)pointer_1 + 44668];
        wide_84 = 0u;
        memset(pointer_3, 0, 0x330u);
        if (!value_7) {
            *(uint8 *)pointer_3 = 0;
        LABEL_265:
            *(uint64 *)&wide_84 = 0xFFFFFFFFLL;
        LABEL_268:
            *((uint64 *)&wide_84 + 1) = 0;
            goto LABEL_269;
        }
        *(uint64 *)&wide_83 = (char *)pointer_2 + 5;
        *((uint64 *)&wide_83 + 1) = value_7 - 1;
        value_10 = *((uint8 *)pointer_2 + 4);
        *(uint8 *)pointer_3 = value_10;
        switch (value_10) {
        case 1:
        case 26:
            if (value_7 == 1) {
                wide_84 = 0xFFFFFFFF;
                value_11 = 0;
            } else {
                *(uint64 *)&wide_83 = pointer_2 + 3;
                *((uint64 *)&wide_83 + 1) = value_7 - 2;
                value_11 = *((uint8 *)pointer_2 + 5);
            }
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = value_11;
            text_1 = (char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 1;
            text_2 = (char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 2;
            value_16 = 24;
            goto LABEL_135;
        case 2:
        case 4:
        case 12:
        case 25:
        case 27:
            if (value_7 == 1)
                goto LABEL_55;
            *(uint64 *)&wide_83 = pointer_2 + 3;
            *((uint64 *)&wide_83 + 1) = value_7 - 2;
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            goto LABEL_220;
        case 3:
            if (value_7 == 1) {
                wide_84 = 0xFFFFFFFF;
                value_15 = 0;
            } else {
                *(uint64 *)&wide_83 = pointer_2 + 3;
                *((uint64 *)&wide_83 + 1) = value_7 - 2;
                value_15 = *((uint8 *)pointer_2 + 5);
            }
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = value_15;
            text_1 = (char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 1;
            text_2 = (char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 2;
            value_16 = 200;
        LABEL_135:
            decode_packet_string(&wide_83, value_16, text_1, text_2);
            goto LABEL_220;
        case 5:
            goto LABEL_220;
        case 6:
            if (value_7 == 1) {
                wide_84 = 0xFFFFFFFF;
                value_12 = 0;
            } else {
                *(uint64 *)&wide_83 = pointer_2 + 3;
                *((uint64 *)&wide_83 + 1) = value_7 - 2;
                value_12 = *((uint8 *)pointer_2 + 5);
            }
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = value_12;
            decode_packet_value_group(&wide_83, &clock_sample_table[102 * (uint64)pointer_1 + 44670]);
            if ((uint32)wide_84)
                goto LABEL_122;
            value_17 = *((uint64 *)&wide_83 + 1);
            if (*((uint64 *)&wide_83 + 1) <= 3u) {
                wide_84 = 0xFFFFFFFF;
            LABEL_122:
                LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44673]) = 0;
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44673]) = 0;
            LABEL_123:
                LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44674]) = 0;
            LABEL_124:
                value_18 = 0;
                goto LABEL_125;
            }
            pointer_6 = (int *)wide_83;
            *(uint64 *)&wide_83 = wide_83 + 4;
            value_26 = *((uint64 *)&wide_83 + 1) - 4LL;
            *((uint64 *)&wide_83 + 1) -= 4LL;
            if (pointer_6)
                value_27 = *pointer_6;
            else
                value_27 = 0;
            LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44673]) = value_27;
            if (value_26 <= 3) {
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44673]) = 0;
            LABEL_205:
                wide_84 = 0xFFFFFFFF;
                goto LABEL_123;
            }
            *(uint64 *)&wide_83 = pointer_6 + 2;
            *((uint64 *)&wide_83 + 1) = value_17 - 8;
            HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44673]) = pointer_6[1];
            if ((uint64)(value_17 - 8) <= 3)
                goto LABEL_205;
            *((uint64 *)&wide_83 + 1) = value_17 - 12;
            LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44674]) = pointer_6[2];
            if ((uint64)(value_17 - 12) <= 3) {
                wide_84 = 0xFFFFFFFF;
                goto LABEL_124;
            }
            *(uint64 *)&wide_83 = pointer_6 + 4;
            *((uint64 *)&wide_83 + 1) = value_17 - 16;
            value_18 = pointer_6[3];
        LABEL_125:
            HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44674]) = value_18;
            goto LABEL_220;
        case 7:
            if (value_7 == 1) {
                LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            } else {
                *(uint64 *)&wide_83 = pointer_2 + 3;
                *((uint64 *)&wide_83 + 1) = value_7 - 2;
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
                if (value_7 != 2) {
                    *(uint64 *)&wide_83 = (char *)pointer_2 + 7;
                    *((uint64 *)&wide_83 + 1) = value_7 - 3;
                    BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 6);
                    if ((uint16)value_7 <= 4u)
                        goto LABEL_173;
                    *(uint64 *)&wide_83 = (char *)pointer_2 + 9;
                    *((uint64 *)&wide_83 + 1) = value_7 - 5;
                    WORD1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *(int16 *)((char *)pointer_2 + 7);
                    goto LABEL_220;
                }
                BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            }
        LABEL_173:
            wide_84 = 0xFFFFFFFF;
            WORD1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            goto LABEL_220;
        case 8:
            if ((uint16)value_7 <= 4u) {
                LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_106:
                wide_84 = 0xFFFFFFFF;
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_83 = (char *)pointer_2 + 9;
            *((uint64 *)&wide_83 + 1) = value_7 - 5;
            LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *(uint32 *)((char *)pointer_2 + 5);
            if ((uint16)value_7 <= 8u)
                goto LABEL_106;
            *(uint64 *)&wide_83 = (char *)pointer_2 + 13;
            *((uint64 *)&wide_83 + 1) = value_7 - 9;
            HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *(uint32 *)((char *)pointer_2 + 9);
            goto LABEL_220;
        case 9:
            if ((uint16)value_7 > 2u) {
                *(uint64 *)&wide_83 = (char *)pointer_2 + 7;
                *((uint64 *)&wide_83 + 1) = value_7 - 3;
                LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *(int16 *)((char *)pointer_2 + 5);
            } else {
                wide_84 = 0xFFFFFFFF;
                LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            }
            goto LABEL_220;
        case 10:
            if (value_7 == 1) {
                wide_84 = 0xFFFFFFFF;
                value_14 = 0;
            } else {
                *(uint64 *)&wide_83 = pointer_2 + 3;
                *((uint64 *)&wide_83 + 1) = value_7 - 2;
                value_14 = *((uint8 *)pointer_2 + 5);
            }
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = value_14;
            text_3 = (char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 4;
            text_4 = (char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 1;
            goto LABEL_129;
        case 11:
            if (value_7 == 1) {
            LABEL_55:
                wide_84 = 0xFFFFFFFF;
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            } else {
                *(uint64 *)&wide_83 = pointer_2 + 3;
                *((uint64 *)&wide_83 + 1) = value_7 - 2;
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5) != 0;
            }
            goto LABEL_220;
        case 13:
            if ((uint16)value_7 > 2u) {
                *(uint64 *)&wide_83 = (char *)pointer_2 + 7;
                *((uint64 *)&wide_83 + 1) = value_7 - 3;
                value_13 = *(int16 *)((char *)pointer_2 + 5);
            } else {
                wide_84 = 0xFFFFFFFF;
                value_13 = 0;
            }
            LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = value_13;
            text_3 = (char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 4;
            text_4 = (char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 2;
        LABEL_129:
            decode_packet_value_list(&wide_83, text_3, text_4);
            goto LABEL_220;
        case 14:
            if ((uint16)value_7 <= 2u)
                goto LABEL_101;
            *(uint64 *)&wide_83 = (char *)pointer_2 + 7;
            *((uint64 *)&wide_83 + 1) = value_7 - 3;
            LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *(int16 *)((char *)pointer_2 + 5);
            if (value_7 != 3)
                goto LABEL_52;
            goto LABEL_171;
        case 15:
            if ((uint16)value_7 <= 4u) {
                clock_sample_table[102 * (uint64)pointer_1 + 44669] = 0;
            LABEL_163:
                wide_84 = 0xFFFFFFFF;
                LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_83 = (char *)pointer_2 + 9;
            *((uint64 *)&wide_83 + 1) = value_7 - 5;
            LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *(uint32 *)((char *)pointer_2 + 5);
            if ((uint16)value_7 <= 8u) {
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                goto LABEL_163;
            }
            *((uint64 *)&wide_83 + 1) = value_7 - 9;
            HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *(uint32 *)((char *)pointer_2 + 9);
            if ((uint16)value_7 <= 0xCu)
                goto LABEL_163;
            *(uint64 *)&wide_83 = (char *)pointer_2 + 17;
            *((uint64 *)&wide_83 + 1) = value_7 - 13;
            LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = *(uint32 *)((char *)pointer_2 + 13);
            goto LABEL_220;
        case 16:
            if (value_7 == 1) {
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_131:
                wide_84 = 0xFFFFFFFF;
                WORD1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                BYTE4(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                *(uint16 *)((char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 5) = 0;
                *(uint16 *)((char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 7) = 0;
                goto LABEL_219;
            }
            *(uint64 *)&wide_83 = pointer_2 + 3;
            *((uint64 *)&wide_83 + 1) = value_7 - 2;
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            if ((uint16)value_7 <= 3u)
                goto LABEL_131;
            *(uint64 *)&wide_83 = pointer_2 + 4;
            *((uint64 *)&wide_83 + 1) = value_7 - 4;
            WORD1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = pointer_2[3];
            if (value_7 == 4) {
                WORD2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_211:
                HIGH16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_212:
                wide_84 = 0xFFFFFFFF;
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
                goto LABEL_219;
            }
            *((uint64 *)&wide_83 + 1) = value_7 - 5;
            BYTE4(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 8);
            if (value_7 == 5) {
                *(uint16 *)((char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 5) = 0;
            LABEL_217:
                *(uint16 *)((char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 7) = 0;
                goto LABEL_218;
            }
            *((uint64 *)&wide_83 + 1) = value_7 - 6;
            BYTE5(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 9);
            if (value_7 == 6)
                goto LABEL_211;
            *((uint64 *)&wide_83 + 1) = value_7 - 7;
            BYTE6(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 10);
            if (value_7 == 7)
                goto LABEL_217;
            *((uint64 *)&wide_83 + 1) = value_7 - 8;
            HIGH8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 11);
            if (value_7 == 8)
                goto LABEL_212;
            *((uint64 *)&wide_83 + 1) = value_7 - 9;
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = *((uint8 *)pointer_2 + 12);
            if (value_7 != 9) {
                *(uint64 *)&wide_83 = pointer_2 + 7;
                *((uint64 *)&wide_83 + 1) = value_7 - 10;
                BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = *((uint8 *)pointer_2 + 13);
                goto LABEL_220;
            }
        LABEL_218:
            wide_84 = 0xFFFFFFFF;
        LABEL_219:
            BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
            goto LABEL_220;
        case 17:
            if ((uint16)value_7 <= 2u) {
                LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_91:
                LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
            LABEL_92:
                wide_84 = 0xFFFFFFFF;
                goto LABEL_166;
            }
            *(uint64 *)&wide_83 = (char *)pointer_2 + 7;
            *((uint64 *)&wide_83 + 1) = value_7 - 3;
            LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *(int16 *)((char *)pointer_2 + 5);
            if ((uint16)value_7 < 7u) {
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
            } else {
                *(uint64 *)&wide_83 = (char *)pointer_2 + 11;
                *((uint64 *)&wide_83 + 1) = value_7 - 7;
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *(uint32 *)((char *)pointer_2 + 7);
                if (value_7 == 7)
                    goto LABEL_91;
                *((uint64 *)&wide_83 + 1) = value_7 - 8;
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = *((uint8 *)pointer_2 + 11);
                if (value_7 != 8) {
                    *((uint64 *)&wide_83 + 1) = value_7 - 9;
                    BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = *((uint8 *)pointer_2 + 12);
                    if (value_7 != 9) {
                        *(uint64 *)&wide_83 = pointer_2 + 7;
                        *((uint64 *)&wide_83 + 1) = value_7 - 10;
                        BYTE2(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = *((uint8 *)pointer_2 + 13);
                        goto LABEL_220;
                    }
                    goto LABEL_92;
                }
            }
            wide_84 = 0xFFFFFFFF;
            BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
        LABEL_166:
            BYTE2(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
            goto LABEL_220;
        case 18:
        case 23:
            if (value_7 == 1) {
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            } else {
                *(uint64 *)&wide_83 = pointer_2 + 3;
                *((uint64 *)&wide_83 + 1) = value_7 - 2;
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
                if (value_7 != 2) {
                    *(uint64 *)&wide_83 = (char *)pointer_2 + 7;
                    *((uint64 *)&wide_83 + 1) = value_7 - 3;
                    BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 6);
                    goto LABEL_220;
                }
            }
            wide_84 = 0xFFFFFFFF;
            BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            goto LABEL_220;
        case 19:
            if (value_7 == 1) {
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_137:
                wide_84 = 0xFFFFFFFF;
                WORD1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                BYTE4(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_83 = pointer_2 + 3;
            *((uint64 *)&wide_83 + 1) = value_7 - 2;
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            if ((uint16)value_7 <= 3u)
                goto LABEL_137;
            *(uint64 *)&wide_83 = pointer_2 + 4;
            *((uint64 *)&wide_83 + 1) = value_7 - 4;
            WORD1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = pointer_2[3];
            if (value_7 == 4) {
                BYTE4(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                goto LABEL_196;
            }
            value_19 = value_7 - 5;
            *((uint64 *)&wide_83 + 1) = value_19;
            value_20 = *((uint8 *)pointer_2 + 8);
            value_21 = -56;
            if (value_20 < 0xC8u)
                value_21 = *((uint8 *)pointer_2 + 8);
            BYTE4(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = value_21;
            if (!value_20)
                goto LABEL_220;
            pointer_4 = (int *)((char *)pointer_2 + 9);
            value_22 = 0;
            value_23 = 0;
            while (1) {
                value_25 = value_22 == 0;
                value_22 = -1;
                if (value_25) {
                    if (value_19 > 3) {
                        value_19 -= 4LL;
                        value_22 = 0;
                        *(uint64 *)&wide_83 = pointer_4 + 1;
                        *((uint64 *)&wide_83 + 1) = value_19;
                        value_24 = *pointer_4++;
                        goto LABEL_155;
                    }
                    wide_84 = 0xFFFFFFFF;
                }
                value_24 = 0;
            LABEL_155:
                *(uint32 *)(value_162 + 4 * value_23++) = value_24;
                if (value_21 == value_23)
                    goto LABEL_220;
            }
        case 20:
            if (value_7 == 1) {
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_139:
                wide_84 = 0xFFFFFFFF;
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
            LABEL_182:
                LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44671]) = 0;
            LABEL_183:
                BYTE4(clock_sample_table[102 * (uint64)pointer_1 + 44671]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_83 = pointer_2 + 3;
            *((uint64 *)&wide_83 + 1) = value_7 - 2;
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            if ((uint16)value_7 <= 5u)
                goto LABEL_139;
            *(uint64 *)&wide_83 = pointer_2 + 5;
            *((uint64 *)&wide_83 + 1) = value_7 - 6;
            HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = AT(uint32, pointer_2, 3);
            pointer_5 = &clock_sample_table[102 * (uint64)pointer_1 + 44670];
            if ((uint16)value_7 <= 9u) {
                *(uint32 *)pointer_5 = 0;
            LABEL_180:
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
            LABEL_181:
                wide_84 = 0xFFFFFFFF;
                goto LABEL_182;
            }
            *((uint64 *)&wide_83 + 1) = value_7 - 10;
            *(uint32 *)pointer_5 = AT(uint32, pointer_2, 5);
            if ((uint16)value_7 <= 0xDu)
                goto LABEL_180;
            *((uint64 *)&wide_83 + 1) = value_7 - 14;
            HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = AT(uint32, pointer_2, 7);
            if ((uint16)value_7 <= 0x11u)
                goto LABEL_181;
            *((uint64 *)&wide_83 + 1) = value_7 - 18;
            LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44671]) = AT(uint32, pointer_2, 9);
            if (value_7 == 18) {
                wide_84 = 0xFFFFFFFF;
                goto LABEL_183;
            }
            *(uint64 *)&wide_83 = (char *)pointer_2 + 23;
            *((uint64 *)&wide_83 + 1) = value_7 - 19;
            BYTE4(clock_sample_table[102 * (uint64)pointer_1 + 44671]) = *((uint8 *)pointer_2 + 22);
            goto LABEL_220;
        case 21:
            if (value_7 == 1) {
            LABEL_101:
                LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            } else {
                *(uint64 *)&wide_83 = pointer_2 + 3;
                *((uint64 *)&wide_83 + 1) = value_7 - 2;
                LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
                if (value_7 == 2) {
                    BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                } else {
                    *(uint64 *)&wide_83 = (char *)pointer_2 + 7;
                    *((uint64 *)&wide_83 + 1) = value_7 - 3;
                    BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 6);
                    if (value_7 != 3) {
                    LABEL_52:
                        *(uint64 *)&wide_83 = pointer_2 + 4;
                        *((uint64 *)&wide_83 + 1) = value_7 - 4;
                        BYTE2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 7);
                        goto LABEL_220;
                    }
                }
            }
        LABEL_171:
            wide_84 = 0xFFFFFFFF;
            BYTE2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            goto LABEL_220;
        case 22:
            if (value_7 == 1) {
                LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_184:
                wide_84 = 0xFFFFFFFF;
                BYTE2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_185:
                LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
            LABEL_186:
                HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_83 = pointer_2 + 3;
            *((uint64 *)&wide_83 + 1) = value_7 - 2;
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            if (value_7 == 2) {
                *(uint16 *)((char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 1) = 0;
            LABEL_168:
                *(int64 *)((char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 4) = 0;
            LABEL_169:
                wide_84 = 0xFFFFFFFF;
                goto LABEL_186;
            }
            *(uint64 *)&wide_83 = (char *)pointer_2 + 7;
            *((uint64 *)&wide_83 + 1) = value_7 - 3;
            BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 6);
            if (value_7 == 3)
                goto LABEL_184;
            *(uint64 *)&wide_83 = pointer_2 + 4;
            *((uint64 *)&wide_83 + 1) = value_7 - 4;
            BYTE2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 7);
            if ((uint16)value_7 <= 7u)
                goto LABEL_168;
            *((uint64 *)&wide_83 + 1) = value_7 - 8;
            HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint32 *)pointer_2 + 2);
            if ((uint16)value_7 <= 0xBu) {
                wide_84 = 0xFFFFFFFF;
                goto LABEL_185;
            }
            *((uint64 *)&wide_83 + 1) = value_7 - 12;
            LOW32(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = *((uint32 *)pointer_2 + 3);
            if ((uint16)value_7 <= 0xFu)
                goto LABEL_169;
            *(uint64 *)&wide_83 = pointer_2 + 10;
            *((uint64 *)&wide_83 + 1) = value_7 - 16;
            HIGH32(clock_sample_table[102 * (uint64)pointer_1 + 44670]) = *((uint32 *)pointer_2 + 4);
        LABEL_220:
            value_10 = DWORD2(wide_83);
            if ((uint32)wide_84 == 0 && *((uint64 *)&wide_83 + 1) != 0) {
                LOW32(wide_84) = -7;
            LABEL_267:
                DWORD1(wide_84) = value_10;
                goto LABEL_268;
            }
            if ((uint32)wide_84)
                goto LABEL_269;
            value_162 += 816LL;
            pointer_1 = (int16 *)((char *)pointer_1 + 1);
            realtime_own_slot = (char)pointer_1;
            if (pointer_1 != pointer_35)
                continue;
            current_realtime_room_mode = realtime_room_mode;
        LABEL_23:
            switch (current_realtime_room_mode) {
            case 1:
                decode_packet_string(&wide_92, 24, &realtime_peer_record, &online_protocol_data_4178a91);
                if ((uint32)wide_93)
                    goto LABEL_30;
                value_1 = *((uint64 *)&wide_92 + 1);
                if (*((uint64 *)&wide_92 + 1) < 0x20u)
                    goto LABEL_29;
                value_2 = wide_92;
                value_3 = *((uint64 *)&wide_92 + 1) - 32LL;
                *((uint64 *)&wide_92 + 1) -= 32LL;
                if ((uint64)wide_92) {
                    wide_1 = AT(uint128, wide_92, 16);
                    *(uint128 *)&ymmword_4178A92.m256_f32[6] = *(uint128 *)wide_92;
                    *(uint128 *)&ymmword_4178AB2.m256_f32[2] = wide_1;
                }
                if (value_3 >= 2) {
                    *((uint64 *)&wide_92 + 1) = value_1 - 34;
                    LOW16(ymmword_4178AB2.m256_f32[6]) = AT(uint16, wide_92, 32);
                    if ((uint64)(value_1 - 34) >= 2) {
                        *((uint64 *)&wide_92 + 1) = value_1 - 36;
                        HIGH16(ymmword_4178AB2.m256_f32[6]) = AT(uint16, wide_92, 34);
                        if ((uint64)(value_1 - 36) > 1) {
                            pointer_32 = (uint128 *)(wide_92 + 38);
                            *(uint64 *)&wide_92 = wide_92 + 38;
                            *((uint64 *)&wide_92 + 1) = value_1 - 38;
                            LOW16(ymmword_4178AB2.m256_f32[7]) = AT(uint16, value_2, 36);
                            if ((uint64)(value_1 - 38) <= 0x1F)
                                goto LABEL_244;
                            *((uint64 *)&wide_92 + 1) = value_1 - 70;
                            wide_75 = AT(uint128, value_2, 54);
                            *(uint128 *)((char *)&ymmword_4178AB2.m256_f32[7] + 2) = *pointer_32;
                            *(uint128 *)((char *)&ymmword_4178AD2.m256_f32[3] + 2) = wide_75;
                        } else {
                            LOW32(wide_93) = -1;
                            LOW16(ymmword_4178AB2.m256_f32[7]) = 0;
                        }
                    } else {
                        LOW32(wide_93) = -1;
                        *(float *)((char *)&ymmword_4178AB2.m256_f32[6] + 2) = 0.0;
                    }
                } else {
                LABEL_29:
                    LOW32(wide_93) = -1;
                LABEL_30:
                    ymmword_4178AB2.m256_f32[6] = 0.0;
                    LOW16(ymmword_4178AB2.m256_f32[7]) = 0;
                }
                goto LABEL_385;
            case 2:
                if (!(uint32)wide_93) {
                    if (*((uint64 *)&wide_92 + 1) <= 0xFu)
                        goto LABEL_244;
                    *((uint64 *)&wide_92 + 1) -= 16LL;
                    if ((uint64)wide_92)
                        realtime_peer_record = *(uint128 *)wide_92;
                }
                goto LABEL_385;
            case 3:
                if ((uint32)wide_93)
                    goto LABEL_248;
                value_43 = *((uint64 *)&wide_92 + 1);
                if (!*((uint64 *)&wide_92 + 1)) {
                    LOW32(wide_93) = -1;
                LABEL_248:
                    realtime_peer_record = 0;
                    goto LABEL_249;
                }
                text_7 = (char *)wide_92;
                *(uint64 *)&wide_92 = wide_92 + 1;
                --*((uint64 *)&wide_92 + 1);
                if (text_7)
                    value_44 = *text_7;
                else
                    value_44 = 0;
                realtime_peer_record = value_44;
                if (value_43 == 1) {
                    online_protocol_data_4178a91 = 0;
                    *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2) = 0;
                LABEL_540:
                    LOW32(wide_93) = -1;
                    LOW8(ymmword_4178A92.m256_f32[0]) = 0;
                    goto LABEL_385;
                }
                *(uint64 *)&wide_92 = text_7 + 2;
                *((uint64 *)&wide_92 + 1) = value_43 - 2;
                online_protocol_data_4178a91 = text_7[1];
                if ((uint64)(value_43 - 2) <= 3) {
                    LOW32(wide_93) = -1;
                LABEL_249:
                    *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2) = 0;
                    LOW8(ymmword_4178A92.m256_f32[0]) = 0;
                    goto LABEL_385;
                }
                *(uint64 *)&wide_92 = text_7 + 6;
                *((uint64 *)&wide_92 + 1) = value_43 - 6;
                value_57 = AT(uint32, text_7, 2);
                if ((uint64)(value_43 - 6) <= 3) {
                    *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2) = AT(uint32, text_7, 2);
                    goto LABEL_540;
                }
                *(uint64 *)&wide_92 = text_7 + 10;
                *((uint64 *)&wide_92 + 1) = value_43 - 10;
                *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2) = value_57 | ((uint64)AT(uint32, text_7, 6) << 32);
                if (value_43 == 10)
                    goto LABEL_540;
                *(uint64 *)&wide_92 = text_7 + 11;
                *((uint64 *)&wide_92 + 1) = value_43 - 11;
                LOW8(ymmword_4178A92.m256_f32[0]) = text_7[10];
                if (!LOW8(ymmword_4178A92.m256_f32[0]))
                    goto LABEL_385;
                pointer_23 = &ymmword_4178A92.m256_f32[4];
                value_118 = 0;
                while (1) {
                    if ((uint32)wide_93)
                        goto LABEL_385;
                    if (*((uint64 *)&wide_92 + 1)) {
                        text_17 = (char *)wide_92;
                        *(uint64 *)&wide_92 = wide_92 + 1;
                        --*((uint64 *)&wide_92 + 1);
                        if (text_17) {
                            value_119 = *text_17;
                            goto LABEL_543;
                        }
                    } else {
                        wide_93 = 0xFFFFFFFF;
                    }
                    value_119 = 0;
                LABEL_543:
                    *((uint8 *)pointer_23 - 2) = value_119;
                    decode_packet_string(&wide_92, 24, (char *)pointer_23 - 1, pointer_23);
                    ++value_118;
                    pointer_23 = (float *)((char *)pointer_23 + 27);
                    if (value_118 >= LOW8(ymmword_4178A92.m256_f32[0]))
                        goto LABEL_385;
                }
            case 4:
                if ((uint32)wide_93)
                    goto LABEL_236;
                if (*((uint64 *)&wide_92 + 1)) {
                    pointer_9 = (uint8 *)wide_92;
                    *(uint64 *)&wide_92 = wide_92 + 1;
                    --*((uint64 *)&wide_92 + 1);
                    if (pointer_9) {
                        realtime_peer_record = *pointer_9;
                        if ((uint8)(realtime_peer_record - 6) > 0xFAu)
                            goto LABEL_237;
                    } else {
                        realtime_peer_record = 0;
                    }
                    *(uint64 *)&wide_93 = 4294967290LL;
                    *((uint64 *)&wide_93 + 1) = "refuse reason";
                } else {
                    wide_93 = 0xFFFFFFFF;
                LABEL_236:
                    realtime_peer_record = 0;
                }
            LABEL_237:
                decode_packet_string(&wide_92, 200, &online_protocol_data_4178a91, &online_protocol_data_4178a92);
                goto LABEL_385;
            case 5:
                if ((uint32)wide_93) {
                    value_35 = 0;
                } else {
                    value_47 = *((uint64 *)&wide_92 + 1);
                    if (*((uint64 *)&wide_92 + 1) > 3u) {
                        pointer_15 = (uint32 *)wide_92;
                        value_54 = *((uint64 *)&wide_92 + 1) - 4LL;
                        *(uint64 *)&wide_92 = wide_92 + 4;
                        *((uint64 *)&wide_92 + 1) -= 4LL;
                        if (pointer_15)
                            value_35 = *pointer_15;
                        else
                            value_35 = 0;
                        if (value_54 > 3) {
                            *(uint64 *)&wide_92 = pointer_15 + 2;
                            *((uint64 *)&wide_92 + 1) = value_47 - 8;
                            value_35 |= (uint64)pointer_15[1] << 32;
                        } else {
                            wide_93 = 0xFFFFFFFF;
                        }
                    } else {
                        wide_93 = 0xFFFFFFFF;
                        value_35 = 0;
                    }
                }
                realtime_peer_record = value_35;
                decode_entity_state(&wide_92, (char *)&ymmword_4178A92.m256_f32[1] + 2);
                goto LABEL_385;
            case 6:
                if ((uint32)wide_93)
                    goto LABEL_261;
                value_36 = *((uint64 *)&wide_92 + 1);
                if (*((uint64 *)&wide_92 + 1) < 4u)
                    goto LABEL_293;
                pointer_8 = (uint32 *)wide_92;
                value_37 = *((uint64 *)&wide_92 + 1) - 4LL;
                *(uint64 *)&wide_92 = wide_92 + 4;
                *((uint64 *)&wide_92 + 1) -= 4LL;
                if (pointer_8)
                    value_32 = *pointer_8;
                else
                    value_32 = 0;
                if (value_37 <= 3)
                    goto LABEL_294;
                *(uint64 *)&wide_92 = pointer_8 + 2;
                *((uint64 *)&wide_92 + 1) = value_36 - 8;
                realtime_peer_record = value_32 | ((uint64)pointer_8[1] << 32);
                if (value_36 == 8)
                    goto LABEL_453;
                *(uint64 *)&wide_92 = (char *)pointer_8 + 9;
                *((uint64 *)&wide_92 + 1) = value_36 - 9;
                BYTE2(ymmword_4178A92.m256_f32[1]) = *((uint8 *)pointer_8 + 8);
                if (!BYTE2(ymmword_4178A92.m256_f32[1]))
                    goto LABEL_385;
                text_13 = (char *)&ymmword_4178A92.m256_f32[3] + 2;
                value_80 = 0;
                while (2) {
                    if ((uint32)wide_93)
                        goto LABEL_385;
                    value_82 = *((uint64 *)&wide_92 + 1);
                    pointer_20 = &wide_83;
                    if (value_80 < 0x14)
                        pointer_20 = (int128 *)text_13;
                    if (*((uint64 *)&wide_92 + 1)) {
                        text_14 = (char *)wide_92;
                        *(uint64 *)&wide_92 = wide_92 + 1;
                        --*((uint64 *)&wide_92 + 1);
                        if (text_14)
                            value_83 = *text_14;
                        else
                            value_83 = 0;
                        *(uint8 *)pointer_20 = value_83;
                        if (value_82 > 2) {
                            *(uint64 *)&wide_92 = text_14 + 3;
                            *((uint64 *)&wide_92 + 1) = value_82 - 3;
                            value_81 = AT(uint16, text_14, 1);
                        LABEL_436:
                            pointer_19 = &wide_83;
                            if (value_80 < 0x14)
                                pointer_19 = (int128 *)text_13;
                            *((uint16 *)pointer_19 + 1) = value_81;
                            decode_entity_state(&wide_92, (char *)pointer_19 + 8);
                            ++value_80;
                            text_13 += 160;
                            if (value_80 >= BYTE2(ymmword_4178A92.m256_f32[1]))
                                goto LABEL_385;
                            continue;
                        }
                    } else {
                        *(uint8 *)pointer_20 = 0;
                    }
                    break;
                }
                wide_93 = 0xFFFFFFFF;
                value_81 = 0;
                goto LABEL_436;
            case 7:
                if ((uint32)wide_93) {
                    realtime_peer_record = 0;
                    goto LABEL_385;
                }
                value_45 = *((uint64 *)&wide_92 + 1);
                if (*((uint64 *)&wide_92 + 1) <= 3u) {
                    value_46 = 0;
                LABEL_378:
                    LOW32(wide_93) = -1;
                    realtime_peer_record = value_46;
                    goto LABEL_385;
                }
                pointer_14 = (uint32 *)wide_92;
                value_53 = *((uint64 *)&wide_92 + 1) - 4LL;
                *(uint64 *)&wide_92 = wide_92 + 4;
                *((uint64 *)&wide_92 + 1) -= 4LL;
                if (pointer_14)
                    value_46 = *pointer_14;
                else
                    value_46 = 0;
                if (value_53 <= 3)
                    goto LABEL_378;
                *(uint64 *)&wide_92 = pointer_14 + 2;
                *((uint64 *)&wide_92 + 1) = value_45 - 8;
                realtime_peer_record = ((uint64)pointer_14[1] << 32) | value_46;
                goto LABEL_385;
            case 8:
                goto LABEL_385;
            case 9:
                if ((uint32)wide_93)
                    goto LABEL_263;
                if (*((uint64 *)&wide_92 + 1)) {
                    pointer_11 = (uint8 *)wide_92;
                    *(uint64 *)&wide_92 = wide_92 + 1;
                    --*((uint64 *)&wide_92 + 1);
                    if (pointer_11)
                        realtime_peer_record = *pointer_11;
                    else
                    LABEL_263:
                        realtime_peer_record = 0;
                } else {
                    LOW32(wide_93) = -1;
                    realtime_peer_record = 0;
                }
                goto LABEL_385;
            case 10:
                if ((uint32)wide_93) {
                    value_34 = 0;
                LABEL_372:
                    realtime_peer_record = value_34;
                LABEL_373:
                    *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2) = 0;
                    goto LABEL_385;
                }
                value_42 = *((uint64 *)&wide_92 + 1);
                if (*((uint64 *)&wide_92 + 1) < 4u) {
                    value_34 = 0;
                LABEL_371:
                    LOW32(wide_93) = -1;
                    goto LABEL_372;
                }
                pointer_13 = (uint32 *)wide_92;
                value_52 = *((uint64 *)&wide_92 + 1) - 4LL;
                *(uint64 *)&wide_92 = wide_92 + 4;
                *((uint64 *)&wide_92 + 1) -= 4LL;
                if (pointer_13)
                    value_34 = *pointer_13;
                else
                    value_34 = 0;
                if (value_52 <= 3)
                    goto LABEL_371;
                *(uint64 *)&wide_92 = pointer_13 + 2;
                *((uint64 *)&wide_92 + 1) = value_42 - 8;
                realtime_peer_record = value_34 | ((uint64)pointer_13[1] << 32);
                if ((uint64)(value_42 - 8) <= 3) {
                    LOW32(wide_93) = -1;
                    goto LABEL_373;
                }
                *((uint64 *)&wide_92 + 1) = value_42 - 12;
                value_117 = pointer_13[2];
                if ((uint64)(value_42 - 12) > 3) {
                    *((uint64 *)&wide_92 + 1) = value_42 - 16;
                    *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2) = value_117 | ((uint64)pointer_13[3] << 32);
                } else {
                    LOW32(wide_93) = -1;
                    *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2) = value_117;
                }
                goto LABEL_385;
            case 11:
                if ((uint32)wide_93)
                    goto LABEL_261;
                value_50 = *((uint64 *)&wide_92 + 1);
                if (*((uint64 *)&wide_92 + 1) < 4u)
                    goto LABEL_293;
                pointer_16 = (uint32 *)wide_92;
                value_55 = *((uint64 *)&wide_92 + 1) - 4LL;
                *(uint64 *)&wide_92 = wide_92 + 4;
                *((uint64 *)&wide_92 + 1) -= 4LL;
                if (pointer_16)
                    value_32 = *pointer_16;
                else
                    value_32 = 0;
                if (value_55 <= 3)
                    goto LABEL_294;
                *(uint64 *)&wide_92 = pointer_16 + 2;
                *((uint64 *)&wide_92 + 1) = value_50 - 8;
                realtime_peer_record = value_32 | ((uint64)pointer_16[1] << 32);
                if (value_50 == 8)
                    goto LABEL_453;
                *(uint64 *)&wide_92 = (char *)pointer_16 + 9;
                *((uint64 *)&wide_92 + 1) = value_50 - 9;
                value_84 = *((uint8 *)pointer_16 + 8);
                BYTE2(ymmword_4178A92.m256_f32[1]) = value_84;
                if (value_84 < 0xDu) {
                    value_85 = 0;
                    if (!value_84)
                        goto LABEL_385;
                } else {
                    *(uint64 *)&wide_93 = 4294967290LL;
                    *((uint64 *)&wide_93 + 1) = "ambient count";
                    value_85 = -6;
                }
                pointer_28 = (char *)&ymmword_4178AD2.m256_f32[2] + 2;
                value_133 = 0;
                while (2) {
                    if (value_85)
                        goto LABEL_385;
                    value_134 = *((uint64 *)&wide_92 + 1);
                    *(uint128 *)(pointer_28 - 28) = 0u;
                    *(uint128 *)(pointer_28 - 12) = 0u;
                    *(uint128 *)(pointer_28 - 60) = 0u;
                    *(uint128 *)(pointer_28 - 44) = 0u;
                    if (value_134 < 2 || ((pointer_29 = (int16 *)wide_92, *(uint64 *)&wide_92 = wide_92 + 2,
                                           *((uint64 *)&wide_92 + 1) = value_134 - 2, !pointer_29)
                                              ? (value_135 = 0)
                                              : (value_135 = *pointer_29),
                                          *((uint16 *)pointer_28 - 30) = value_135, value_134 == 2)) {
                        wide_93 = 0xFFFFFFFF;
                        *(pointer_28 - 58) = 0;
                    } else {
                        *(uint64 *)&wide_92 = (char *)pointer_29 + 3;
                        *((uint64 *)&wide_92 + 1) = value_134 - 3;
                        value_136 = *((uint8 *)pointer_29 + 2);
                        *(pointer_28 - 58) = value_136;
                        if (value_136 < 2u) {
                            if (value_134 - 3 > 3) {
                                *(uint64 *)&wide_92 = (char *)pointer_29 + 7;
                                *((uint64 *)&wide_92 + 1) = value_134 - 7;
                                value_137 = *(uint32 *)((char *)pointer_29 + 3);
                            LABEL_635:
                                *((uint32 *)pointer_28 - 14) = value_137;
                                decode_packet_value_group(&wide_92, pointer_28 - 52);
                                value_85 = wide_93;
                                if (!(uint32)wide_93) {
                                    value_138 = *((uint64 *)&wide_92 + 1);
                                    if (*((uint64 *)&wide_92 + 1) > 3u) {
                                        pointer_30 = (int *)wide_92;
                                        *(uint64 *)&wide_92 = wide_92 + 4;
                                        value_140 = *((uint64 *)&wide_92 + 1) - 4LL;
                                        *((uint64 *)&wide_92 + 1) -= 4LL;
                                        if (pointer_30)
                                            value_141 = *pointer_30;
                                        else
                                            value_141 = 0;
                                        *((uint32 *)pointer_28 - 7) = value_141;
                                        if (value_140 > 3) {
                                            *(uint64 *)&wide_92 = pointer_30 + 2;
                                            *((uint64 *)&wide_92 + 1) = value_138 - 8;
                                            *((uint32 *)pointer_28 - 6) = pointer_30[1];
                                            if ((uint64)(value_138 - 8) > 3) {
                                                *(uint64 *)&wide_92 = pointer_30 + 3;
                                                *((uint64 *)&wide_92 + 1) = value_138 - 12;
                                                *((uint32 *)pointer_28 - 5) = pointer_30[2];
                                                if ((uint64)(value_138 - 12) > 3) {
                                                    *(uint64 *)&wide_92 = pointer_30 + 4;
                                                    *((uint64 *)&wide_92 + 1) = value_138 - 16;
                                                    pointer_31 = pointer_28 - 12;
                                                    *((uint32 *)pointer_28 - 4) = pointer_30[3];
                                                    if ((uint64)(value_138 - 16) > 3) {
                                                        *(uint64 *)&wide_92 = pointer_30 + 5;
                                                        *((uint64 *)&wide_92 + 1) = value_138 - 20;
                                                        *pointer_31 = pointer_30[4];
                                                        if ((uint64)(value_138 - 20) > 3) {
                                                            *(uint64 *)&wide_92 = pointer_30 + 6;
                                                            *((uint64 *)&wide_92 + 1) = value_138 - 24;
                                                            *((uint32 *)pointer_28 - 2) = pointer_30[5];
                                                            if ((uint64)(value_138 - 24) > 3) {
                                                                *(uint64 *)&wide_92 = pointer_30 + 7;
                                                                *((uint64 *)&wide_92 + 1) = value_138 - 28;
                                                                *((uint32 *)pointer_28 - 1) = pointer_30[6];
                                                                if (value_138 != 28) {
                                                                    *(uint64 *)&wide_92 = (char *)pointer_30 + 29;
                                                                    *((uint64 *)&wide_92 + 1) = value_138 - 29;
                                                                    value_85 = 0;
                                                                    value_139 = *((uint8 *)pointer_30 + 28);
                                                                LABEL_645:
                                                                    *pointer_28 = value_139;
                                                                    ++value_133;
                                                                    pointer_28 += 64;
                                                                    if (value_133 >= BYTE2(ymmword_4178A92.m256_f32[1]))
                                                                        goto LABEL_385;
                                                                    continue;
                                                                }
                                                                wide_93 = 0xFFFFFFFF;
                                                                value_85 = -1;
                                                            LABEL_644:
                                                                value_139 = 0;
                                                                goto LABEL_645;
                                                            }
                                                            value_85 = -1;
                                                            wide_93 = 0xFFFFFFFF;
                                                        LABEL_643:
                                                            *((uint32 *)pointer_28 - 1) = 0;
                                                            goto LABEL_644;
                                                        }
                                                        *(uint64 *)&wide_93 = 0xFFFFFFFFLL;
                                                    } else {
                                                        *(uint64 *)&wide_93 = 0xFFFFFFFFLL;
                                                        *pointer_31 = 0;
                                                    }
                                                    *((uint64 *)&wide_93 + 1) = 0;
                                                    value_85 = -1;
                                                LABEL_642:
                                                    *((uint32 *)pointer_28 - 2) = 0;
                                                    goto LABEL_643;
                                                }
                                                value_85 = -1;
                                                wide_93 = 0xFFFFFFFF;
                                            LABEL_641:
                                                *((uint32 *)pointer_28 - 4) = 0;
                                                LOW32(clock_sample_table[8 * value_133 + 45492]) = 0;
                                                goto LABEL_642;
                                            }
                                            wide_93 = 0xFFFFFFFF;
                                            value_85 = -1;
                                        LABEL_640:
                                            *((uint32 *)pointer_28 - 5) = 0;
                                            goto LABEL_641;
                                        }
                                        wide_93 = 0xFFFFFFFF;
                                        value_85 = -1;
                                    LABEL_639:
                                        *((uint32 *)pointer_28 - 6) = 0;
                                        goto LABEL_640;
                                    }
                                    value_85 = -1;
                                    wide_93 = 0xFFFFFFFF;
                                }
                                *((uint32 *)pointer_28 - 7) = 0;
                                goto LABEL_639;
                            }
                            wide_93 = 0xFFFFFFFF;
                        } else {
                            *(uint64 *)&wide_93 = 4294967290LL;
                            *((uint64 *)&wide_93 + 1) = "ambient kind";
                        }
                    }
                    break;
                }
                value_137 = 0;
                goto LABEL_635;
            case 12:
                if ((uint32)wide_93)
                    goto LABEL_234;
                value_39 = *((uint64 *)&wide_92 + 1);
                if (*((uint64 *)&wide_92 + 1)) {
                    text_6 = (char *)wide_92;
                    *(uint64 *)&wide_92 = wide_92 + 1;
                    --*((uint64 *)&wide_92 + 1);
                    if (text_6)
                        value_40 = *text_6;
                    else
                        value_40 = 0;
                    realtime_peer_record = value_40;
                    if (value_39 < 5) {
                        value_56 = 0;
                    LABEL_322:
                        *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2) = value_56;
                    LABEL_323:
                        LOW32(wide_93) = -1;
                        HIGH16(ymmword_4178A92.m256_f32[3]) = 0;
                        goto LABEL_385;
                    }
                    *(uint64 *)&wide_92 = text_6 + 5;
                    *((uint64 *)&wide_92 + 1) = value_39 - 5;
                    value_56 = AT(uint32, text_6, 1);
                    if (value_39 - 5 < 4)
                        goto LABEL_322;
                    *(uint64 *)&wide_92 = text_6 + 9;
                    *((uint64 *)&wide_92 + 1) = value_39 - 9;
                    *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2) = value_56 | ((uint64)AT(uint32, text_6, 5) << 32);
                    if (value_39 - 9 <= 1)
                        goto LABEL_323;
                    value_116 = value_39 - 11;
                    *(uint64 *)&wide_92 = text_6 + 11;
                    *((uint64 *)&wide_92 + 1) = value_116;
                    HIGH16(ymmword_4178A92.m256_f32[3]) = AT(uint16, text_6, 9);
                    if (HIGH16(ymmword_4178A92.m256_f32[3]) < 0x3C1uLL) {
                        value_8 = value_116 < HIGH16(ymmword_4178A92.m256_f32[3]);
                        value_152 = value_116 - HIGH16(ymmword_4178A92.m256_f32[3]);
                        if (value_8) {
                        LABEL_244:
                            LOW32(wide_93) = -1;
                        } else {
                            *((uint64 *)&wide_92 + 1) = value_152;
                            memcpy(&ymmword_4178A92.m256_f32[4], text_6 + 11, HIGH16(ymmword_4178A92.m256_f32[3]));
                        }
                    } else {
                        HIGH16(ymmword_4178A92.m256_f32[3]) = 0;
                        LOW32(wide_93) = -6;
                    }
                } else {
                    LOW32(wide_93) = -1;
                LABEL_234:
                    realtime_peer_record = 0;
                    *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2) = 0;
                    HIGH16(ymmword_4178A92.m256_f32[3]) = 0;
                }
                goto LABEL_385;
            case 13:
                if ((uint32)wide_93) {
                    value_33 = 0;
                LABEL_364:
                    realtime_peer_record = value_33;
                    goto LABEL_365;
                }
                value_41 = *((uint64 *)&wide_92 + 1);
                if (*((uint64 *)&wide_92 + 1) < 4u) {
                    value_33 = 0;
                LABEL_363:
                    LOW32(wide_93) = -1;
                    goto LABEL_364;
                }
                pointer_12 = (uint32 *)wide_92;
                value_51 = *((uint64 *)&wide_92 + 1) - 4LL;
                *(uint64 *)&wide_92 = wide_92 + 4;
                *((uint64 *)&wide_92 + 1) -= 4LL;
                if (pointer_12)
                    value_33 = *pointer_12;
                else
                    value_33 = 0;
                if (value_51 <= 3)
                    goto LABEL_363;
                *(uint64 *)&wide_92 = pointer_12 + 2;
                *((uint64 *)&wide_92 + 1) = value_41 - 8;
                realtime_peer_record = value_33 | ((uint64)pointer_12[1] << 32);
                if (value_41 == 8)
                    goto LABEL_453;
                value_64 = value_41 - 9;
                *((uint64 *)&wide_92 + 1) = value_64;
                BYTE2(ymmword_4178A92.m256_f32[1]) = *((uint8 *)pointer_12 + 8);
                value_65 = BYTE2(ymmword_4178A92.m256_f32[1]);
                if (BYTE2(ymmword_4178A92.m256_f32[1]) < 0x41uLL) {
                    value_66 = 0;
                    if (!BYTE2(ymmword_4178A92.m256_f32[1]))
                        goto LABEL_385;
                } else {
                    value_66 = -6;
                    *(uint64 *)&wide_93 = 4294967290LL;
                    *((uint64 *)&wide_93 + 1) = "crowd count";
                }
                text_18 = (char *)pointer_12 + 9;
                text_19 = (char *)&ymmword_4178A92.m256_f32[2] + 2;
                value_129 = 0;
                while (1) {
                    if (value_66)
                        goto LABEL_385;
                    if (!value_64) {
                        wide_93 = 0xFFFFFFFF;
                        *(uint16 *)text_19 = 0;
                        goto LABEL_612;
                    }
                    *(uint64 *)&wide_92 = text_18 + 1;
                    *((uint64 *)&wide_92 + 1) = value_64 - 1;
                    value_130 = text_18 ? *text_18 : 0;
                    *text_19 = value_130;
                    if (value_64 == 1)
                        break;
                    value_131 = value_64 - 2;
                    *(uint64 *)&wide_92 = text_18 + 2;
                    *((uint64 *)&wide_92 + 1) = value_64 - 2;
                    text_19[1] = text_18[1];
                    if ((uint64)(value_64 - 2) <= 1) {
                        text_18 += 2;
                        wide_93 = 0xFFFFFFFF;
                    LABEL_613:
                        *((uint32 *)text_19 + 1) = 0;
                        text_20 = text_18;
                        *((uint32 *)text_19 + 2) = 0;
                        goto LABEL_614;
                    }
                    text_20 = text_18 + 4;
                    value_131 = value_64 - 4;
                    *(uint64 *)&wide_92 = text_18 + 4;
                    *((uint64 *)&wide_92 + 1) = value_64 - 4;
                    vector_28 = vector_1;
                    vector_28.m128_f32[0] = (float)((float)*((uint16 *)text_18 + 1) * 0.000015258789) * 6.2831855;
                    vector_29 = vector_28;
                    vector_29.m128_f32[0] = vector_28.m128_f32[0] + -6.2831855;
                    *((uint32 *)text_19 + 1) = v_blendvps(vector_28, vector_29, v_cmpltss((Vec128)0x40490FDBu, vector_28)).m128_u32[0];
                    if ((uint64)(value_64 - 4) <= 3) {
                        wide_93 = 0xFFFFFFFF;
                        *(uint32 *)((char *)&loc_58D6C + (uint64)clock_sample_table + 20 * value_129 + 8) = 0;
                    LABEL_614:
                        *((uint32 *)text_19 + 3) = 0;
                        goto LABEL_615;
                    }
                    text_20 = text_18 + 8;
                    value_131 = value_64 - 8;
                    *(uint64 *)&wide_92 = text_18 + 8;
                    *((uint64 *)&wide_92 + 1) = value_64 - 8;
                    *((uint32 *)text_19 + 2) = *((uint32 *)text_18 + 1);
                    if ((uint64)(value_64 - 8) <= 3) {
                        wide_93 = 0xFFFFFFFF;
                        goto LABEL_614;
                    }
                    text_20 = text_18 + 12;
                    value_131 = value_64 - 12;
                    *(uint64 *)&wide_92 = text_18 + 12;
                    *((uint64 *)&wide_92 + 1) = value_64 - 12;
                    *((uint32 *)text_19 + 3) = *((uint32 *)text_18 + 2);
                    if ((uint64)(value_64 - 12) >= 4) {
                        text_20 = text_18 + 16;
                        value_66 = 0;
                        *(uint64 *)&wide_92 = text_18 + 16;
                        *((uint64 *)&wide_92 + 1) = value_64 - 16;
                        value_131 = value_64 - 16;
                        value_132 = *((uint32 *)text_18 + 3);
                        goto LABEL_616;
                    }
                    wide_93 = 0xFFFFFFFF;
                LABEL_615:
                    value_132 = 0;
                    value_66 = -1;
                LABEL_616:
                    *((uint32 *)text_19 + 4) = value_132;
                    ++value_129;
                    text_19 += 20;
                    --value_65;
                    text_18 = text_20;
                    value_64 = value_131;
                    if (!value_65)
                        goto LABEL_385;
                }
                wide_93 = 0xFFFFFFFF;
                ++text_18;
                text_19[1] = 0;
            LABEL_612:
                value_131 = 0;
                goto LABEL_613;
            case 14:
                if ((uint32)wide_93)
                    goto LABEL_255;
                if (!*((uint64 *)&wide_92 + 1)) {
                    LOW32(wide_93) = -1;
                    realtime_peer_record = 0;
                    goto LABEL_385;
                }
                pointer_10 = (uint8 *)wide_92;
                value_48 = *((uint64 *)&wide_92 + 1) - 1LL;
                text_8 = (char *)(wide_92 + 1);
                *(uint64 *)&wide_92 = wide_92 + 1;
                --*((uint64 *)&wide_92 + 1);
                if (!pointer_10) {
                LABEL_255:
                    realtime_peer_record = 0;
                    goto LABEL_385;
                }
                realtime_peer_record = *pointer_10;
                current_realtime_peer_record = realtime_peer_record;
                if (realtime_peer_record < 0x11uLL) {
                    value_49 = 0;
                    if (!realtime_peer_record)
                        goto LABEL_385;
                } else {
                    value_49 = -6;
                    *(uint64 *)&wide_93 = 4294967290LL;
                    *((uint64 *)&wide_93 + 1) = "pose count";
                }
                value_58 = 0;
                pointer_17 = (uint64 *)((char *)&ymmword_4178A92.m256_f32[3] + 2);
                while (2) {
                    if (value_49)
                        goto LABEL_385;
                    if (!value_48) {
                        *((uint8 *)pointer_17 - 8) = 0;
                        *pointer_17 = 0;
                        value_59 = 0;
                        wide_93 = 0xFFFFFFFF;
                    LABEL_346:
                        *((uint16 *)pointer_17 - 2) = 0;
                        *((uint16 *)pointer_17 - 3) = value_58;
                        value_49 = -1;
                        LOW16(value_62) = 0;
                        text_10 = text_8;
                        value_48 = value_59;
                        goto LABEL_347;
                    }
                    text_9 = text_8 + 1;
                    value_59 = value_48 - 1;
                    *(uint64 *)&wide_92 = text_8 + 1;
                    *((uint64 *)&wide_92 + 1) = value_48 - 1;
                    if (text_8)
                        value_60 = *text_8;
                    else
                        value_60 = 0;
                    *((uint8 *)pointer_17 - 8) = value_60;
                    if (value_48 >= 5) {
                        text_9 = text_8 + 5;
                        value_59 = value_48 - 5;
                        *(uint64 *)&wide_92 = text_8 + 5;
                        *((uint64 *)&wide_92 + 1) = value_48 - 5;
                        value_61 = AT(uint32, text_8, 1);
                        if (value_48 - 5 > 3) {
                            text_9 = text_8 + 9;
                            value_59 = value_48 - 9;
                            *(uint64 *)&wide_92 = text_8 + 9;
                            *((uint64 *)&wide_92 + 1) = value_48 - 9;
                            *pointer_17 = value_61 | ((uint64)AT(uint32, text_8, 5) << 32);
                            if (value_48 - 9 > 1) {
                                text_10 = text_8 + 11;
                                value_48 -= 11LL;
                                *(uint64 *)&wide_92 = text_8 + 11;
                                *((uint64 *)&wide_92 + 1) = value_48;
                                value_62 = AT(uint16, text_8, 9);
                                *((uint16 *)pointer_17 - 2) = value_62;
                                *((uint16 *)pointer_17 - 3) = value_58;
                                if ((uint32)value_62 < 0x3C1) {
                                    value_49 = 0;
                                    if (value_58 + (uint32)value_62 <= 0x494) {
                                        if (value_48 >= value_62) {
                                            value_162 = value_48 - value_62;
                                            *(uint64 *)&wide_92 = &text_10[value_62];
                                            pointer_35 = (int16 *)&text_10[value_62];
                                            *((uint64 *)&wide_92 + 1) = value_48 - value_62;
                                            memcpy((char *)&clock_sample_table[45517] + value_58, text_10, value_62);
                                            LOW16(value_62) = *((uint16 *)pointer_17 - 2);
                                            text_10 = (char *)pointer_35;
                                            value_48 = value_162;
                                        } else {
                                            value_49 = -1;
                                            wide_93 = 0xFFFFFFFF;
                                        }
                                    }
                                } else {
                                    value_49 = -6;
                                    *(uint64 *)&wide_93 = 4294967290LL;
                                    *((uint64 *)&wide_93 + 1) = "pose size";
                                }
                            LABEL_347:
                                pointer_17 += 2;
                                value_58 += (uint16)value_62;
                                --current_realtime_peer_record;
                                text_8 = text_10;
                                if (!current_realtime_peer_record)
                                    goto LABEL_385;
                                continue;
                            }
                            goto LABEL_345;
                        }
                    } else {
                        value_61 = 0;
                    }
                    break;
                }
                *pointer_17 = value_61;
            LABEL_345:
                wide_93 = 0xFFFFFFFF;
                text_8 = text_9;
                goto LABEL_346;
            case 15:
                if ((uint32)wide_93) {
                LABEL_261:
                    value_32 = 0;
                LABEL_295:
                    realtime_peer_record = value_32;
                    goto LABEL_365;
                }
                value_30 = *((uint64 *)&wide_92 + 1);
                if (*((uint64 *)&wide_92 + 1) < 4u) {
                LABEL_293:
                    value_32 = 0;
                LABEL_294:
                    LOW32(wide_93) = -1;
                    goto LABEL_295;
                }
                pointer_7 = (uint32 *)wide_92;
                value_31 = *((uint64 *)&wide_92 + 1) - 4LL;
                *(uint64 *)&wide_92 = wide_92 + 4;
                *((uint64 *)&wide_92 + 1) -= 4LL;
                if (pointer_7)
                    value_32 = *pointer_7;
                else
                    value_32 = 0;
                if (value_31 <= 3)
                    goto LABEL_294;
                *(uint64 *)&wide_92 = pointer_7 + 2;
                *((uint64 *)&wide_92 + 1) = value_30 - 8;
                realtime_peer_record = value_32 | ((uint64)pointer_7[1] << 32);
                if (value_30 != 8) {
                    value_63 = value_30 - 9;
                    *((uint64 *)&wide_92 + 1) = value_63;
                    BYTE2(ymmword_4178A92.m256_f32[1]) = *((uint8 *)pointer_7 + 8);
                    value_157 = BYTE2(ymmword_4178A92.m256_f32[1]);
                    if (BYTE2(ymmword_4178A92.m256_f32[1]) < 0x20uLL) {
                        value_163 = 0;
                        if (!value_157)
                            goto LABEL_385;
                    } else {
                        value_163 = -6;
                        *(uint64 *)&wide_93 = 4294967290LL;
                        *((uint64 *)&wide_93 + 1) = "street count";
                    }
                    pointer_24 = (int16 *)((char *)pointer_7 + 9);
                    pointer_25 = (uint8 *)&ymmword_4178AD2.m256_f32[2] + 2;
                    value_156 = 0;
                    while (1) {
                        if (value_163)
                            goto LABEL_385;
                        *(uint128 *)(pointer_25 - 28) = 0u;
                        *(uint128 *)(pointer_25 - 12) = 0u;
                        *(uint128 *)(pointer_25 - 60) = 0u;
                        *(uint128 *)(pointer_25 - 44) = 0u;
                        if (value_63 < 2) {
                            value_120 = 0;
                            pointer_35 = pointer_24;
                            wide_93 = 0xFFFFFFFF;
                            pointer_26 = pointer_25;
                            goto LABEL_562;
                        }
                        *(uint64 *)&wide_92 = pointer_24 + 1;
                        pointer_35 = pointer_24 + 1;
                        *((uint64 *)&wide_92 + 1) = value_63 - 2;
                        if (pointer_24)
                            value_121 = *pointer_24;
                        else
                            value_121 = 0;
                        value_122 = value_156;
                        *((uint16 *)pointer_25 - 30) = value_121;
                        pointer_26 = (uint8 *)&clock_sample_table[8 * value_122 + 45493] + 4;
                        if (value_63 == 2) {
                            value_120 = 0;
                            wide_93 = 0xFFFFFFFF;
                            value_63 = 0;
                            goto LABEL_562;
                        }
                        pointer_35 = (int16 *)((char *)pointer_24 + 3);
                        *(uint64 *)&wide_92 = (char *)pointer_24 + 3;
                        *((uint64 *)&wide_92 + 1) = value_63 - 3;
                        value_120 = *((uint8 *)pointer_24 + 2);
                        *pointer_25 = value_120;
                        if (value_63 - 3 <= 3) {
                            wide_93 = 0xFFFFFFFF;
                            value_63 -= 3LL;
                        LABEL_562:
                            *((uint32 *)pointer_25 - 14) = 0;
                            value_161 = 0;
                            value_163 = -1;
                            value_162 = value_63;
                            amount_9 = 0.0;
                            amount_2 = 0.0;
                            *(pointer_25 - 58) = value_120 >> 7;
                            *pointer_26 = value_120 & 0x7F;
                            goto LABEL_563;
                        }
                        *(uint64 *)&wide_92 = (char *)pointer_24 + 7;
                        *((uint64 *)&wide_92 + 1) = value_63 - 7;
                        pointer_35 = (int16 *)((char *)pointer_24 + 7);
                        value_162 = value_63 - 7;
                        *((uint32 *)pointer_25 - 14) = *(uint32 *)((char *)pointer_24 + 3);
                        *(pointer_25 - 58) = value_120 >> 7;
                        *pointer_25 = value_120 & 0x7F;
                        if (value_63 - 7 <= 3) {
                            value_161 = 0;
                            value_163 = -1;
                            amount_9 = 0.0;
                            amount_2 = 0.0;
                            wide_93 = 0xFFFFFFFF;
                        LABEL_563:
                            *(double *)&value_159 = 0.0;
                            *(double *)&value_158 = 0.0;
                        LABEL_564:
                            *(double *)&value_160 = 0.0;
                        LABEL_565:
                            value_123 = 0;
                            value_124 = 0;
                            goto LABEL_566;
                        }
                        *(uint64 *)&wide_92 = (char *)pointer_24 + 11;
                        *((uint64 *)&wide_92 + 1) = value_63 - 11;
                        pointer_35 = (int16 *)((char *)pointer_24 + 11);
                        value_162 = value_63 - 11;
                        *(double *)&value_158 = *(float *)((char *)pointer_24 + 7);
                        if (value_63 - 11 <= 3) {
                            value_161 = 0;
                            value_163 = -1;
                            wide_93 = 0xFFFFFFFF;
                            amount_9 = 0.0;
                            amount_2 = 0.0;
                            *(double *)&value_159 = 0.0;
                            goto LABEL_564;
                        }
                        *(uint64 *)&wide_92 = (char *)pointer_24 + 15;
                        *((uint64 *)&wide_92 + 1) = value_63 - 15;
                        pointer_35 = (int16 *)((char *)pointer_24 + 15);
                        value_162 = value_63 - 15;
                        *(double *)&value_159 = *(float *)((char *)pointer_24 + 11);
                        if (value_63 - 15 <= 3) {
                            value_161 = 0;
                            value_163 = -1;
                            wide_93 = 0xFFFFFFFF;
                            amount_9 = 0.0;
                            amount_2 = 0.0;
                            goto LABEL_564;
                        }
                        *(uint64 *)&wide_92 = (char *)pointer_24 + 19;
                        *((uint64 *)&wide_92 + 1) = value_63 - 19;
                        pointer_35 = (int16 *)((char *)pointer_24 + 19);
                        value_162 = value_63 - 19;
                        *(double *)&value_160 = *(float *)((char *)pointer_24 + 15);
                        if (value_63 - 19 <= 1) {
                            value_161 = 0;
                            value_163 = -1;
                            wide_93 = 0xFFFFFFFF;
                            amount_9 = 0.0;
                            amount_2 = 0.0;
                            goto LABEL_565;
                        }
                        *(uint64 *)&wide_92 = (char *)pointer_24 + 21;
                        *((uint64 *)&wide_92 + 1) = value_63 - 21;
                        pointer_35 = (int16 *)((char *)pointer_24 + 21);
                        value_162 = value_63 - 21;
                        vector_26 = vector_1;
                        vector_26.m128_f32[0] = (float)((float)*(uint16 *)((char *)pointer_24 + 19) * 0.000015258789) * 6.2831855;
                        vector_27 = vector_26;
                        vector_27.m128_f32[0] = vector_26.m128_f32[0] + -6.2831855;
                        amount_2 = v_blendvps(vector_26, vector_27, v_cmpltss((Vec128)0x40490FDBu, vector_26)).m128_f32[0] * 0.5;
                        if (value_63 - 21 <= 2) {
                            value_161 = 0;
                            value_163 = -1;
                            wide_93 = 0xFFFFFFFF;
                            amount_9 = 0.0;
                            goto LABEL_565;
                        }
                        *(uint64 *)&wide_92 = pointer_24 + 12;
                        *((uint64 *)&wide_92 + 1) = value_63 - 24;
                        pointer_35 = pointer_24 + 12;
                        value_162 = value_63 - 24;
                        value_124 = *(uint16 *)((char *)pointer_24 + 21) | (*((uint8 *)pointer_24 + 23) << 16);
                        if (value_63 - 24 <= 2)
                            break;
                        *(uint64 *)&wide_92 = (char *)pointer_24 + 27;
                        *((uint64 *)&wide_92 + 1) = value_63 - 27;
                        pointer_35 = (int16 *)((char *)pointer_24 + 27);
                        value_162 = value_63 - 27;
                        value_123 = (uint16)pointer_24[12] | (*((uint8 *)pointer_24 + 26) << 16);
                        if (value_63 - 27 <= 2) {
                            value_163 = -1;
                            value_161 = 0;
                            goto LABEL_596;
                        }
                        value_163 = 0;
                        *(uint64 *)&wide_92 = pointer_24 + 15;
                        *((uint64 *)&wide_92 + 1) = value_63 - 30;
                        pointer_35 = pointer_24 + 15;
                        value_162 = value_63 - 30;
                        value_128 = *(uint16 *)((char *)pointer_24 + 27) | (*((uint8 *)pointer_24 + 29) << 16);
                        amount_8 = (float)value_128;
                        LOW8(value_128) = 1;
                        value_161 = value_128;
                        amount_9 = amount_8;
                    LABEL_566:
                        sincos(AS(double, &value_154), &value_155, AS(double *, amount_2));
                        vector_25 = (Vec128)value_155;
                        vector_24 = (Vec128)value_154;
                        wide_69 = LOW32(amount_9);
                        vector_24.m128_f32[0] = *(double *)&value_154;
                        vector_25.m128_f32[0] = *(double *)&value_155;
                        *((float *)pointer_25 - 7) = (float)value_123;
                        *((uint32 *)pointer_25 - 6) = wide_69;
                        if ((value_120 & 8) != 0) {
                            LOW32(wide_70) = 0x7FFFFFFF;
                            DWORD1(wide_70) = 0x7FFFFFFF;
                            DWORD2(wide_70) = 0x7FFFFFFF;
                            HIGH32(wide_70) = 0x7FFFFFFF;
                            value_125 =
                                value_124 & 0xFFF | v_blendvps(vector_24, (Vec128)0xDA24260u,
                                                               v_cmpltss((Vec128)(*(uint128 *)&vector_24 & wide_70), (Vec128)0xDA24260u))
                                                            .m128_u32[0] &
                                                        0xFFFFF000;
                            vector_25.m128_i32[0] =
                                (value_124 >> 12) | v_blendvps(vector_25, (Vec128)0xDA24260u,
                                                               v_cmpltss((Vec128)(*(uint128 *)&vector_25 & wide_70), (Vec128)0xDA24260u))
                                                            .m128_u32[0] &
                                                        0xFFFFF000;
                        } else {
                            value_125 = vector_24.m128_i32[0];
                        }
                        wide_71 = value_158;
                        value_25 = (uint8)value_161 == 0;
                        *((uint32 *)pointer_25 - 5) = value_125;
                        *((uint32 *)pointer_25 - 4) = vector_25.m128_i32[0];
                        *(uint64 *)(pointer_25 - 52) = wide_71;
                        if (value_25)
                            goto LABEL_572;
                        if (value_162 <= 1) {
                            value_163 = -1;
                            wide_93 = 0xFFFFFFFF;
                        LABEL_572:
                            wide_72 = value_159;
                            *((uint32 *)pointer_25 - 3) = 0;
                            *(uint64 *)(pointer_25 - 44) = wide_72;
                            goto LABEL_573;
                        }
                        pointer_27 = pointer_35 + 1;
                        value_127 = value_162 - 2;
                        *(uint64 *)&wide_92 = pointer_35 + 1;
                        *((uint64 *)&wide_92 + 1) = value_162 - 2;
                        if (pointer_35)
                            amount_5 = (double)*pointer_35;
                        else
                            amount_5 = 0.0;
                        wide_73 = value_159;
                        amount_6 = amount_5 / 100.0;
                        *((float *)pointer_25 - 3) = amount_6;
                        *(uint64 *)(pointer_25 - 44) = wide_73;
                        if (value_127 > 1) {
                            wide_74 = value_160;
                            pointer_24 = pointer_35 + 2;
                            value_63 = value_162 - 4;
                            *(uint64 *)&wide_92 = pointer_35 + 2;
                            *((uint64 *)&wide_92 + 1) = value_162 - 4;
                            amount_7 = (double)pointer_35[1] / 100.0;
                            *((float *)pointer_25 - 2) = amount_7;
                            *(uint64 *)(pointer_25 - 36) = wide_74;
                            if (value_63 >= 2) {
                                pointer_24 = pointer_35 + 3;
                                *(uint64 *)&wide_92 = pointer_35 + 3;
                                *((uint64 *)&wide_92 + 1) = value_162 - 6;
                                amount_3 = (double)pointer_35[2];
                                value_63 = value_162 - 6;
                            } else {
                                amount_3 = 0.0;
                                value_163 = -1;
                                wide_93 = 0xFFFFFFFF;
                            }
                            goto LABEL_574;
                        }
                        value_163 = -1;
                        pointer_35 = pointer_27;
                        value_162 = value_127;
                        wide_93 = 0xFFFFFFFF;
                    LABEL_573:
                        value_126 = value_160;
                        pointer_24 = pointer_35;
                        value_63 = value_162;
                        *((uint32 *)pointer_25 - 2) = 0;
                        *(uint64 *)(pointer_25 - 36) = value_126;
                        amount_3 = 0.0;
                    LABEL_574:
                        ++value_156;
                        amount_4 = amount_3 / 100.0;
                        *((float *)pointer_25 - 1) = amount_4;
                        pointer_25 += 64;
                        if (!--value_157)
                            goto LABEL_385;
                    }
                    value_161 = 0;
                    value_163 = -1;
                    value_123 = 0;
                LABEL_596:
                    wide_93 = 0xFFFFFFFF;
                    amount_9 = 0.0;
                    goto LABEL_566;
                }
            LABEL_453:
                LOW32(wide_93) = -1;
            LABEL_365:
                BYTE2(ymmword_4178A92.m256_f32[1]) = 0;
            LABEL_385:
                value_38 = wide_93;
                if (!(uint32)wide_93 && *((uint64 *)&wide_92 + 1))
                    goto LABEL_12;
            LABEL_387:
                if (value_38)
                    goto LABEL_12;
                if (realtime_leave_state == 0 && realtime_room_mode == 2) {
                    realtime_last_packet_at = arg_2;
                    online_protocol_block_411fe9d = realtime_peer_record;
                    online_protocol_byte_411fdd3 = 1;
                    long_411feb0 = arg_2;
                    send_realtime_join_packet();
                    return;
                }
                if (realtime_leave_state != 0 || realtime_room_mode != 4) {
                    if (realtime_room_mode == 3) {
                        if (realtime_leave_state != 1) {
                            if (realtime_leave_state)
                                return;
                            value_68 = online_protocol_int_41770f0;
                            value_69 = arg_2;
                            goto LABEL_423;
                        }
                        value_68 = online_protocol_int_41770f0;
                        value_69 = arg_2;
                        if (online_protocol_int_41770f0 != realtime_acknowledged_tick) {
                        LABEL_423:
                            realtime_last_packet_at = value_69;
                            memset(&realtime_acknowledged_tick, 0, 0x534C8u);
                            realtime_acknowledged_tick = value_68;
                            realtime_acknowledge_base = -1;
                            block_4121ea4 = block_aea840;
                            block_4121ec4 = block_aeb420;
                            block_4121ee4 = block_aebe00;
                            block_4121f04 = block_ae8aa0;
                            block_4121f24 = block_ae9980;
                            block_4121f44 = block_ae9100;
                            block_4121f64 = block_aea280;
                            block_4121f84 = block_aeb100;
                            block_4121fa4 = block_aecb80;
                            block_4121fc4 = block_aeb440;
                            block_4121fe4 = block_aeb460;
                            block_4122004 = block_aea860;
                            block_4122024 = block_aec0c0;
                            block_4122044 = block_ae99a0;
                            block_4122064 = block_aec860;
                            block_4122084 = block_ae8dc0;
                            block_41220a4 = block_ab8b70;
                            block_41220b4 = block_ab9590;
                            block_41220c4 = block_ab7080;
                            reliable_queue_free_count = 280;
                            memset(&online_protocol_data_411fed0, 255, 0x800u);
                            realtime_leave_state = 1;
                            is_realtime_room_locked = 0;
                            amount_1 = 0.0;
                            wide_83 = 0u;
                            *(uint64 *)&wide_84 = 0;
                            wide_87 = 0u;
                            wide_85 = 0u;
                            wide_86 = 0u;
                            LOW32(wide_83) = 1;
                            online_protocol_byte_411fdd0 = realtime_peer_record;
                            BYTE4(wide_83) = realtime_peer_record;
                            BYTE5(wide_83) = LOW8(ymmword_4178A92.m256_f32[0]);
                            *((uint64 *)&wide_84 + 1) = (char *)&ymmword_4178A92.m256_f32[3] + 2;
                            if (realtime_receive_reply)
                                amount_1 = realtime_receive_reply(realtime_send_context, &wide_83, 0.0, AS_DOUBLE(0x4000500060007LL));
                            long_411feb8 = arg_2;
                            memset(&keepalive_packet_buffer, 0, 0x3498u);
                            LOW8(ymmword_4173C58.m256_f32[3]) = 7;
                            *(uint64 *)&realtime_join_name = arg_2;
                            build_keepalive_packet();
                            realtime_packet = build_realtime_packet(&realtime_send_buffer, 0x494u, &wide_92);
                            if (realtime_packet < 0) {
                                ++realtime_change_count;
                            } else if (realtime_send_function) {
                                ((long (*)())realtime_send_function)(realtime_send_context, &realtime_send_buffer, (uint32)realtime_packet,
                                                                     amount_1, AS_DOUBLE(0x4000500060007LL), AS_DOUBLE(0xC000D000E000FLL),
                                                                     5.562841676417384e-308);
                            }
                            return;
                        }
                    } else if (realtime_leave_state != 1 || online_protocol_int_41770f0 != realtime_acknowledged_tick) {
                        return;
                    }
                    ++realtime_packets_base_count;
                    value_162 = HIGH16(realtime_receive_gap);
                    LOW32(pointer_35) = realtime_room_number;
                    value_70 = 5LL * BYTE2(realtime_receive_gap);
                    if (*((uint8 *)&clock_sample_table[319] + 20 * BYTE2(realtime_receive_gap) + 2)) {
                        text_11 = (char *)&clock_sample_table[319] + 20 * BYTE2(realtime_receive_gap);
                        if (*(uint16 *)text_11 == (uint16)value_162) {
                            *((uint8 *)&clock_sample_table[319] + 20 * BYTE2(realtime_receive_gap) + 2) = 0;
                            ++online_protocol_long_4173ba8;
                            value_71 = 0;
                            current_reliable_queue_head = reliable_queue_head;
                            if (reliable_queue_head) {
                                LOW32(wide_3) = 1;
                                DWORD1(wide_3) = 1;
                                DWORD2(wide_3) = 1;
                                HIGH32(wide_3) = 1;
                                text_12 = (char *)&clock_sample_table[325] + 4 * value_70 + 4;
                                for (i = 0; i < current_reliable_queue_head; ++i) {
                                    value_73 = (uint8)text_11[3];
                                    if (!text_11[3])
                                        goto LABEL_406;
                                    if ((uint8)value_73 < 4u) {
                                        value_74 = 0;
                                        value_75 = 0;
                                        do {
                                        LABEL_420:
                                            value_78 =
                                                *(uint16 *)&text_11[2 * value_74++ + 4] == *((uint16 *)&clock_sample_table[965] + i + 1);
                                            value_75 |= value_78;
                                        } while (value_73 != value_74);
                                        goto LABEL_421;
                                    }
                                    if ((uint8)value_73 >= 0x20u) {
                                        wide_4 = 0u;
                                        wide_5 = 0u;
                                        value_76 = 0;
                                        wide_6 = 0u;
                                        wide_7 = 0u;
                                        wide_8 = 0u;
                                        wide_9 = 0u;
                                        wide_10 = 0u;
                                        wide_11 = 0u;
                                        value_74 = (uint32)value_73 & 0xFFFFFFE0;
                                        vector_2 = v_pbroadcastw((Vec128) * ((uint16 *)&clock_sample_table[965] + i + 1));
                                        do {
                                            vector_3 = v256_pmovzxwd(v_pcmpeqw(vector_2, *(Vec128 *)&text_12[value_76 - 48]));
                                            *(uint64 *)&wide_12 = vector_3.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_12 + 1) = vector_3.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_13 = vector_3.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_13 + 1) = vector_3.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_3.m256i_i8 = wide_12;
                                            *(uint128 *)&vector_3.m256i_u64[2] = wide_13;
                                            *(uint64 *)&wide_14 = wide_4 | wide_12;
                                            *((uint64 *)&wide_14 + 1) = *((uint64 *)&wide_4 + 1) | vector_3.m256i_i64[1];
                                            *(uint64 *)&wide_15 = wide_5 | wide_13;
                                            *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_5 + 1) | vector_3.m256i_i64[3];
                                            wide_4 = wide_14;
                                            wide_5 = wide_15;
                                            vector_4 = v256_pmovzxwd(v_pcmpeqw(vector_2, *(Vec128 *)&text_12[value_76 - 32]));
                                            *(uint64 *)&wide_16 = vector_4.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_16 + 1) = vector_4.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_17 = vector_4.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_17 + 1) = vector_4.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_4.m256i_i8 = wide_16;
                                            *(uint128 *)&vector_4.m256i_u64[2] = wide_17;
                                            *(uint64 *)&wide_18 = wide_6 | wide_16;
                                            *((uint64 *)&wide_18 + 1) = *((uint64 *)&wide_6 + 1) | vector_4.m256i_i64[1];
                                            *(uint64 *)&wide_19 = wide_7 | wide_17;
                                            *((uint64 *)&wide_19 + 1) = *((uint64 *)&wide_7 + 1) | vector_4.m256i_i64[3];
                                            wide_6 = wide_18;
                                            wide_7 = wide_19;
                                            vector_5 = v256_pmovzxwd(v_pcmpeqw(vector_2, *(Vec128 *)&text_12[value_76 - 16]));
                                            *(uint64 *)&wide_20 = vector_5.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_20 + 1) = vector_5.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_21 = vector_5.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_21 + 1) = vector_5.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_5.m256i_i8 = wide_20;
                                            *(uint128 *)&vector_5.m256i_u64[2] = wide_21;
                                            *(uint64 *)&wide_22 = wide_8 | wide_20;
                                            *((uint64 *)&wide_22 + 1) = *((uint64 *)&wide_8 + 1) | vector_5.m256i_i64[1];
                                            *(uint64 *)&wide_23 = wide_9 | wide_21;
                                            *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_9 + 1) | vector_5.m256i_i64[3];
                                            wide_8 = wide_22;
                                            wide_9 = wide_23;
                                            vector_6 = v_pcmpeqw(vector_2, *(Vec128 *)&text_12[value_76]);
                                            value_76 += 64;
                                            vector_7 = v256_pmovzxwd(vector_6);
                                            *(uint64 *)&wide_24 = vector_7.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_24 + 1) = vector_7.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_25 = vector_7.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_25 + 1) = vector_7.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_7.m256i_i8 = wide_24;
                                            *(uint128 *)&vector_7.m256i_u64[2] = wide_25;
                                            *(uint64 *)&wide_26 = wide_10 | wide_24;
                                            *((uint64 *)&wide_26 + 1) = *((uint64 *)&wide_10 + 1) | vector_7.m256i_i64[1];
                                            *(uint64 *)&wide_27 = wide_11 | wide_25;
                                            *((uint64 *)&wide_27 + 1) = *((uint64 *)&wide_11 + 1) | vector_7.m256i_i64[3];
                                            wide_10 = wide_26;
                                            wide_11 = wide_27;
                                        } while ((uint32)value_73 >> 5 << 6 != value_76);
                                        wide_28 = JOIN128(*((uint64 *)&wide_6 + 1), wide_18) | JOIN128(*((uint64 *)&wide_4 + 1), wide_14);
                                        wide_29 = JOIN128(*((uint64 *)&wide_7 + 1), wide_19) | JOIN128(*((uint64 *)&wide_5 + 1), wide_15);
                                        *(uint64 *)&wide_32 = wide_22 | wide_18 | wide_14;
                                        *((uint64 *)&wide_32 + 1) = *((uint64 *)&wide_8 + 1) | *((uint64 *)&wide_28 + 1);
                                        *(uint64 *)&wide_33 = wide_23 | wide_19 | wide_15;
                                        *((uint64 *)&wide_33 + 1) = *((uint64 *)&wide_9 + 1) | *((uint64 *)&wide_29 + 1);
                                        wide_30 = wide_32;
                                        wide_31 = wide_33;
                                        *(uint64 *)&wide_34 = wide_26 | wide_32;
                                        *((uint64 *)&wide_34 + 1) = *((uint64 *)&wide_10 + 1) | *((uint64 *)&wide_30 + 1);
                                        *(uint64 *)&wide_35 = wide_27 | wide_33;
                                        *((uint64 *)&wide_35 + 1) = *((uint64 *)&wide_11 + 1) | *((uint64 *)&wide_31 + 1);
                                        vector_8 = (Vec128)(wide_34 | wide_35 |
                                                            *(uint128 *)&PUT_DOWN(
                                                                v_shufps((Vec128)(wide_34 | wide_35), (Vec128)(wide_34 | wide_35), 238)));
                                        value_75 = vector_8.m128_i32[0] | v_shufps(vector_8, vector_8, 85).m128_u32[0];
                                        if ((uint32)value_74 == (uint32)value_73)
                                            goto LABEL_421;
                                        if ((value_73 & 0x1C) == 0)
                                            goto LABEL_420;
                                    } else {
                                        value_74 = 0;
                                        value_75 = 0;
                                    }
                                    vector_9 = (Vec128)value_75;
                                    value_77 = value_74;
                                    value_74 = (uint32)value_73 & 0xFFFFFFFC;
                                    vector_10 = v_pbroadcastw((Vec128) * ((uint16 *)&clock_sample_table[965] + i + 1));
                                    do {
                                        vector_11 = (Vec128) * (uint64 *)&text_11[2 * value_77 + 4];
                                        value_77 += 4;
                                        *(uint128 *)&vector_9 |=
                                            *(uint128 *)&PUT_DOWN(v_pmovzxwd(v_pcmpeqw(vector_11, vector_10))) & wide_3;
                                    } while (value_74 != value_77);
                                    vector_12 = (Vec128)(*(uint128 *)&vector_9 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_9, 238)));
                                    value_75 = vector_12.m128i_i32[0] | v_pshufd(vector_12, 85).m128i_u32[0];
                                    if ((uint32)value_74 != (uint32)value_73)
                                        goto LABEL_420;
                                LABEL_421:
                                    if (value_75) {
                                        current_reliable_queue_free_count = (uint16)reliable_queue_free_count;
                                        value_79 = *((uint16 *)&clock_sample_table[959] + i + 1);
                                        ++reliable_queue_free_count;
                                        *((uint16 *)&clock_sample_table[1070] + current_reliable_queue_free_count + 2) = value_79;
                                        continue;
                                    }
                                LABEL_406:
                                    value_72 = value_71++;
                                    *((uint16 *)&clock_sample_table[959] + value_72 + 1) = *((uint16 *)&clock_sample_table[959] + i + 1);
                                    *((uint8 *)&clock_sample_table[971] + value_72 + 2) = *((uint8 *)&clock_sample_table[971] + i + 2);
                                    clock_sample_table[value_72 + 975] = clock_sample_table[i + 975];
                                    *((uint16 *)&clock_sample_table[965] + value_72 + 1) = *((uint16 *)&clock_sample_table[965] + i + 1);
                                    current_reliable_queue_head = reliable_queue_head;
                                }
                            }
                            reliable_queue_head = value_71;
                        }
                    }
                    LOW32(wide_36) = 1;
                    DWORD1(wide_36) = 1;
                    DWORD2(wide_36) = 1;
                    HIGH32(wide_36) = 1;
                    value_86 = 0;
                    value_87 = value_162 - 1;
                    do {
                        value_88 = (int)pointer_35;
                        if (_bittest(&value_88, value_86)) {
                            if (*((uint8 *)&clock_sample_table[319] + 20 * (uint8)(value_162 + ~(uint8)value_86) + 2)) {
                                text_15 = (char *)&clock_sample_table[319] + 20 * (uint8)(value_162 + ~(uint8)value_86);
                                if (*(uint16 *)text_15 == (uint16)value_162 + ~(uint16)value_86) {
                                    *((uint8 *)&clock_sample_table[319] + 20 * (uint8)(value_162 + ~(uint8)value_86) + 2) = 0;
                                    ++online_protocol_long_4173ba8;
                                    value_89 = 0;
                                    current_reliable_queue_head_2 = reliable_queue_head;
                                    if (reliable_queue_head) {
                                        value_90 = 0;
                                        text_16 = (char *)&clock_sample_table[319] + 20 * value_87 + 4;
                                        while (2) {
                                            value_92 = (uint8)text_15[3];
                                            if (!text_15[3])
                                                goto LABEL_463;
                                            if ((uint8)value_92 < 4u) {
                                                value_93 = 0;
                                                value_94 = 0;
                                                goto LABEL_477;
                                            }
                                            if ((uint8)value_92 >= 0x20u) {
                                                wide_37 = 0u;
                                                wide_38 = 0u;
                                                value_95 = 0;
                                                wide_39 = 0u;
                                                wide_40 = 0u;
                                                wide_41 = 0u;
                                                wide_42 = 0u;
                                                wide_43 = 0u;
                                                wide_44 = 0u;
                                                value_93 = (uint32)value_92 & 0xFFFFFFE0;
                                                vector_13 = v_pbroadcastw((Vec128) * ((uint16 *)&clock_sample_table[965] + value_90 + 1));
                                                do {
                                                    vector_14 = v256_pmovzxwd(v_pcmpeqw(vector_13, *(Vec128 *)&text_16[value_95]));
                                                    *(uint64 *)&wide_45 = vector_14.m256i_i64[0] & 0x100000001LL;
                                                    *((uint64 *)&wide_45 + 1) = vector_14.m256i_i64[1] & 0x100000001LL;
                                                    *(uint64 *)&wide_46 = vector_14.m256i_i64[2] & 0x100000001LL;
                                                    *((uint64 *)&wide_46 + 1) = vector_14.m256i_i64[3] & 0x100000001LL;
                                                    *(uint128 *)vector_14.m256i_i8 = wide_45;
                                                    *(uint128 *)&vector_14.m256i_u64[2] = wide_46;
                                                    *(uint64 *)&wide_47 = wide_37 | wide_45;
                                                    *((uint64 *)&wide_47 + 1) = *((uint64 *)&wide_37 + 1) | vector_14.m256i_i64[1];
                                                    *(uint64 *)&wide_48 = wide_38 | wide_46;
                                                    *((uint64 *)&wide_48 + 1) = *((uint64 *)&wide_38 + 1) | vector_14.m256i_i64[3];
                                                    wide_37 = wide_47;
                                                    wide_38 = wide_48;
                                                    vector_15 = v256_pmovzxwd(v_pcmpeqw(vector_13, *(Vec128 *)&text_16[value_95 + 16]));
                                                    *(uint64 *)&wide_49 = vector_15.m256i_i64[0] & 0x100000001LL;
                                                    *((uint64 *)&wide_49 + 1) = vector_15.m256i_i64[1] & 0x100000001LL;
                                                    *(uint64 *)&wide_50 = vector_15.m256i_i64[2] & 0x100000001LL;
                                                    *((uint64 *)&wide_50 + 1) = vector_15.m256i_i64[3] & 0x100000001LL;
                                                    *(uint128 *)vector_15.m256i_i8 = wide_49;
                                                    *(uint128 *)&vector_15.m256i_u64[2] = wide_50;
                                                    *(uint64 *)&wide_51 = wide_39 | wide_49;
                                                    *((uint64 *)&wide_51 + 1) = *((uint64 *)&wide_39 + 1) | vector_15.m256i_i64[1];
                                                    *(uint64 *)&wide_52 = wide_40 | wide_50;
                                                    *((uint64 *)&wide_52 + 1) = *((uint64 *)&wide_40 + 1) | vector_15.m256i_i64[3];
                                                    wide_39 = wide_51;
                                                    wide_40 = wide_52;
                                                    vector_16 = v256_pmovzxwd(v_pcmpeqw(vector_13, *(Vec128 *)&text_16[value_95 + 32]));
                                                    *(uint64 *)&wide_53 = vector_16.m256i_i64[0] & 0x100000001LL;
                                                    *((uint64 *)&wide_53 + 1) = vector_16.m256i_i64[1] & 0x100000001LL;
                                                    *(uint64 *)&wide_54 = vector_16.m256i_i64[2] & 0x100000001LL;
                                                    *((uint64 *)&wide_54 + 1) = vector_16.m256i_i64[3] & 0x100000001LL;
                                                    *(uint128 *)vector_16.m256i_i8 = wide_53;
                                                    *(uint128 *)&vector_16.m256i_u64[2] = wide_54;
                                                    *(uint64 *)&wide_55 = wide_41 | wide_53;
                                                    *((uint64 *)&wide_55 + 1) = *((uint64 *)&wide_41 + 1) | vector_16.m256i_i64[1];
                                                    *(uint64 *)&wide_56 = wide_42 | wide_54;
                                                    *((uint64 *)&wide_56 + 1) = *((uint64 *)&wide_42 + 1) | vector_16.m256i_i64[3];
                                                    wide_41 = wide_55;
                                                    wide_42 = wide_56;
                                                    vector_17 = v_pcmpeqw(vector_13, *(Vec128 *)&text_16[value_95 + 48]);
                                                    value_95 += 64;
                                                    vector_18 = v256_pmovzxwd(vector_17);
                                                    *(uint64 *)&wide_57 = vector_18.m256i_i64[0] & 0x100000001LL;
                                                    *((uint64 *)&wide_57 + 1) = vector_18.m256i_i64[1] & 0x100000001LL;
                                                    *(uint64 *)&wide_58 = vector_18.m256i_i64[2] & 0x100000001LL;
                                                    *((uint64 *)&wide_58 + 1) = vector_18.m256i_i64[3] & 0x100000001LL;
                                                    *(uint128 *)vector_18.m256i_i8 = wide_57;
                                                    *(uint128 *)&vector_18.m256i_u64[2] = wide_58;
                                                    *(uint64 *)&wide_59 = wide_43 | wide_57;
                                                    *((uint64 *)&wide_59 + 1) = *((uint64 *)&wide_43 + 1) | vector_18.m256i_i64[1];
                                                    *(uint64 *)&wide_60 = wide_44 | wide_58;
                                                    *((uint64 *)&wide_60 + 1) = *((uint64 *)&wide_44 + 1) | vector_18.m256i_i64[3];
                                                    wide_43 = wide_59;
                                                    wide_44 = wide_60;
                                                } while ((uint32)value_92 >> 5 << 6 != value_95);
                                                wide_61 = JOIN128(*((uint64 *)&wide_39 + 1), wide_51) |
                                                          JOIN128(*((uint64 *)&wide_37 + 1), wide_47);
                                                wide_62 = JOIN128(*((uint64 *)&wide_40 + 1), wide_52) |
                                                          JOIN128(*((uint64 *)&wide_38 + 1), wide_48);
                                                *(uint64 *)&wide_65 = wide_55 | wide_51 | wide_47;
                                                *((uint64 *)&wide_65 + 1) = *((uint64 *)&wide_41 + 1) | *((uint64 *)&wide_61 + 1);
                                                *(uint64 *)&wide_66 = wide_56 | wide_52 | wide_48;
                                                *((uint64 *)&wide_66 + 1) = *((uint64 *)&wide_42 + 1) | *((uint64 *)&wide_62 + 1);
                                                wide_63 = wide_65;
                                                wide_64 = wide_66;
                                                *(uint64 *)&wide_67 = wide_59 | wide_65;
                                                *((uint64 *)&wide_67 + 1) = *((uint64 *)&wide_43 + 1) | *((uint64 *)&wide_63 + 1);
                                                *(uint64 *)&wide_68 = wide_60 | wide_66;
                                                *((uint64 *)&wide_68 + 1) = *((uint64 *)&wide_44 + 1) | *((uint64 *)&wide_64 + 1);
                                                vector_19 = (Vec128)(wide_67 | wide_68 |
                                                                     *(uint128 *)&PUT_DOWN(v_shufps((Vec128)(wide_67 | wide_68),
                                                                                                    (Vec128)(wide_67 | wide_68), 238)));
                                                value_94 = vector_19.m128_i32[0] | v_shufps(vector_19, vector_19, 85).m128_u32[0];
                                                if ((uint32)value_93 != (uint32)value_92) {
                                                    if ((value_92 & 0x1C) == 0)
                                                        goto LABEL_477;
                                                    goto LABEL_474;
                                                }
                                            } else {
                                                value_93 = 0;
                                                value_94 = 0;
                                            LABEL_474:
                                                vector_20 = (Vec128)value_94;
                                                value_96 = value_93;
                                                value_93 = (uint32)value_92 & 0xFFFFFFFC;
                                                vector_21 = v_pbroadcastw((Vec128) * ((uint16 *)&clock_sample_table[965] + value_90 + 1));
                                                do {
                                                    vector_22 = (Vec128) * (uint64 *)&text_16[2 * value_96];
                                                    value_96 += 4;
                                                    *(uint128 *)&vector_20 |=
                                                        *(uint128 *)&PUT_DOWN(v_pmovzxwd(v_pcmpeqw(vector_22, vector_21))) & wide_36;
                                                } while (value_93 != value_96);
                                                vector_23 =
                                                    (Vec128)(*(uint128 *)&vector_20 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_20, 238)));
                                                value_94 = vector_23.m128i_i32[0] | v_pshufd(vector_23, 85).m128i_u32[0];
                                                if ((uint32)value_93 != (uint32)value_92) {
                                                    do {
                                                    LABEL_477:
                                                        value_97 = *(uint16 *)&text_16[2 * value_93++] ==
                                                                   *((uint16 *)&clock_sample_table[965] + value_90 + 1);
                                                        value_94 |= value_97;
                                                    } while (value_92 != value_93);
                                                }
                                            }
                                            if (value_94) {
                                                current_reliable_queue_free_count_2 = (uint16)reliable_queue_free_count;
                                                value_98 = *((uint16 *)&clock_sample_table[959] + value_90 + 1);
                                                ++reliable_queue_free_count;
                                                *((uint16 *)&clock_sample_table[1070] + current_reliable_queue_free_count_2 + 2) = value_98;
                                                goto LABEL_464;
                                            }
                                        LABEL_463:
                                            value_91 = value_89++;
                                            *((uint16 *)&clock_sample_table[959] + value_91 + 1) =
                                                *((uint16 *)&clock_sample_table[959] + value_90 + 1);
                                            *((uint8 *)&clock_sample_table[971] + value_91 + 2) =
                                                *((uint8 *)&clock_sample_table[971] + value_90 + 2);
                                            clock_sample_table[value_91 + 975] = clock_sample_table[value_90 + 975];
                                            *((uint16 *)&clock_sample_table[965] + value_91 + 1) =
                                                *((uint16 *)&clock_sample_table[965] + value_90 + 1);
                                            current_reliable_queue_head_2 = reliable_queue_head;
                                        LABEL_464:
                                            if (++value_90 >= (uint64)current_reliable_queue_head_2)
                                                break;
                                            continue;
                                        }
                                    }
                                    reliable_queue_head = value_89;
                                }
                            }
                        }
                        ++value_86;
                        --value_87;
                    } while (value_86 != 32);
                    check_reliable_queue_room();
                    current_realtime_acknowledge_base = realtime_acknowledge_base;
                    if (realtime_acknowledge_base < 0) {
                        realtime_acknowledge_base = (uint16)realtime_receive_gap;
                        realtime_acknowledge_bits = 0;
                    } else {
                        value_99 = realtime_receive_gap - realtime_acknowledge_base;
                        if ((int16)(realtime_receive_gap - realtime_acknowledge_base) <= 0) {
                            if ((uint16)realtime_receive_gap == (uint16)realtime_acknowledge_base)
                                goto LABEL_698;
                            if ((uint16)(realtime_acknowledge_base - realtime_receive_gap) >= 0x21u) {
                                ++online_protocol_long_4173ba0;
                                return;
                            }
                            current_realtime_acknowledge_bits = realtime_acknowledge_bits;
                            value_153 = realtime_acknowledge_base - realtime_receive_gap - 1;
                            if (_bittest(&current_realtime_acknowledge_bits, value_153)) {
                            LABEL_698:
                                ++online_protocol_long_4173b98;
                                return;
                            }
                            LOW32(value_162) = 0;
                            realtime_acknowledge_bits |= 1 << value_153;
                            ++HIGH32(realtime_reliable_counters);
                            goto LABEL_491;
                        }
                        value_100 = value_99 + (uint32)realtime_reliable_counters;
                        LOW32(realtime_reliable_counters) = value_100;
                        value_101 = ++HIGH32(realtime_reliable_counters);
                        if (value_100 >= 0x1F4) {
                            value_102 = 0;
                            if (value_100 > value_101)
                                value_102 = 1000 * (value_100 - value_101) / value_100;
                            int_4120724 = value_102;
                            realtime_reliable_counters = 0;
                        }
                        current_realtime_acknowledge_base = 0;
                        if (value_99 <= 0x20u)
                            current_realtime_acknowledge_base =
                                ((uint64)(uint32)realtime_acknowledge_bits << value_99) | (1LL << ((uint8)value_99 - 1));
                        realtime_acknowledge_bits = current_realtime_acknowledge_base;
                        realtime_acknowledge_base = (uint16)realtime_receive_gap;
                    }
                    LOW8(current_realtime_acknowledge_base) = 1;
                    LOW32(value_162) = current_realtime_acknowledge_base;
                LABEL_491:
                    current_realtime_last_sequence = realtime_last_sequence;
                    LOW8(pointer_35) = realtime_own_slot;
                    if (!realtime_own_slot) {
                    LABEL_511:
                        value_110 = 0;
                        value_111 = 0;
                    LABEL_512:
                        value_112 = 128;
                        pointer_22 = &online_protocol_data_4159f90;
                        do {
                            if (*((uint8 *)pointer_22 - 8) && *(pointer_22 - 3) == current_realtime_last_sequence) {
                                ++current_realtime_last_sequence;
                                *((uint8 *)pointer_22 - 8) = 0;
                                *((uint64 *)&wide_83 + ++value_110) = pointer_22;
                                ++value_111;
                                realtime_last_sequence = current_realtime_last_sequence;
                                goto LABEL_512;
                            }
                            pointer_22 += 412;
                            --value_112;
                        } while (value_112);
                        online_protocol_long_4173bb8 += (int)value_110;
                        realtime_last_packet_at = arg_2;
                        if (value_110) {
                            value_113 = value_111;
                            value_114 = 0;
                            do {
                                value_115 = *((uint64 *)&wide_83 + value_114 + 1);
                                wide_92 = 0u;
                                wide_93 = 0u;
                                wide_96 = 0u;
                                wide_94 = 0u;
                                wide_95 = 0u;
                                LOW32(wide_92) = 4;
                                *(uint64 *)&wide_95 = value_115;
                                if (*(uint8 *)value_115 == 27)
                                    is_realtime_room_locked = (AT(uint32, value_115, 8) >> 2) & 1;
                                if (realtime_receive_reply)
                                    realtime_receive_reply(realtime_send_context, &wide_92, 0.0, AS_DOUBLE(0x100000001LL));
                                ++value_114;
                            } while (value_113 != value_114);
                        }
                        *(uint64 *)&wide_2 = 0;
                        wide_91 = 0u;
                        wide_89 = 0u;
                        wide_90 = 0u;
                        wide_88 = 0u;
                        current_realtime_peer_record_4 = 0u;
                        switch (realtime_room_mode) {
                        case 6:
                            current_realtime_peer_record_3 = realtime_peer_record;
                            value_147 = BYTE2(ymmword_4178A92.m256_f32[1]);
                            value_148 = 0;
                            if (BYTE2(ymmword_4178A92.m256_f32[1])) {
                                pointer_34 = (int128 *)((char *)&ymmword_4178A92.m256_f32[3] + 2);
                                value_149 = 0;
                                do {
                                    value_150 = *(uint8 *)pointer_34;
                                    if (clock_sample_table[value_150 + 52] == -1 ||
                                        current_realtime_peer_record_3 > clock_sample_table[value_150 + 52]) {
                                        clock_sample_table[value_150 + 52] = current_realtime_peer_record_3;
                                        if (value_149 != value_148) {
                                            wide_76 = pointer_34[9];
                                            value_151 = 20LL * value_148;
                                            *(uint128 *)&clock_sample_table[value_151 + 45502] = pointer_34[8];
                                            *(uint128 *)&clock_sample_table[value_151 + 45504] = wide_76;
                                            wide_77 = pointer_34[1];
                                            wide_2 = *pointer_34;
                                            wide_79 = pointer_34[3];
                                            wide_78 = pointer_34[2];
                                            wide_81 = pointer_34[5];
                                            wide_80 = pointer_34[4];
                                            wide_82 = pointer_34[7];
                                            *(uint128 *)&clock_sample_table[value_151 + 45498] = pointer_34[6];
                                            *(uint128 *)&clock_sample_table[value_151 + 45500] = wide_82;
                                            *(uint128 *)&clock_sample_table[value_151 + 45494] = wide_80;
                                            *(uint128 *)&clock_sample_table[value_151 + 45496] = wide_81;
                                            *(uint128 *)((char *)0x58D90LL + (uint64)&clock_sample_table[value_151]) = wide_78;
                                            *(uint128 *)((char *)0x58D90LL + (uint64)&clock_sample_table[value_151] + 16) = wide_79;
                                            *(uint128 *)&clock_sample_table[value_151 + 45486] = wide_2;
                                            *(uint128 *)&clock_sample_table[value_151 + 45488] = wide_77;
                                            value_147 = BYTE2(ymmword_4178A92.m256_f32[1]);
                                        }
                                        ++value_148;
                                    }
                                    ++value_149;
                                    pointer_34 += 10;
                                } while (value_149 < value_147);
                            }
                            if ((value_148 != 0) | (uint8)value_162) {
                                LOW32(wide_88) = 3;
                                *(uint64 *)&current_realtime_peer_record_4 = current_realtime_peer_record_3;
                                BYTE5(wide_88) = value_148;
                                *(uint64 *)&wide_89 = (char *)&ymmword_4178A92.m256_f32[3] + 2;
                                goto LABEL_693;
                            }
                            return;
                        case 9:
                            realtime_leave_state = 3;
                            wide_92 = 0u;
                            wide_93 = 0u;
                            wide_96 = 0u;
                            wide_94 = 0u;
                            wide_95 = 0u;
                            LOW32(wide_92) = 6;
                            value_67 = (void (*)(int64, int128 *, double))realtime_receive_reply;
                            if (realtime_receive_reply) {
                                current_realtime_send_context = realtime_send_context;
                                pointer_18 = &wide_92;
                                goto LABEL_393;
                            }
                            return;
                        case 10:
                            record_clock_sample(realtime_peer_record, *(int64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2), arg_2);
                            return;
                        case 11:
                        case 15:
                            if (realtime_peer_record >= (uint64)realtime_server_clock || realtime_server_clock == -1) {
                                realtime_server_clock = realtime_peer_record;
                                LOW32(wide_88) = 5;
                                *(uint64 *)&current_realtime_peer_record_4 = realtime_peer_record;
                                BYTE5(wide_88) = BYTE2(ymmword_4178A92.m256_f32[1]);
                                *((uint64 *)&wide_89 + 1) = (char *)&ymmword_4178A92.m256_f32[3] + 2;
                                goto LABEL_693;
                            }
                            return;
                        case 12:
                            LOW32(wide_88) = 7;
                            BYTE4(wide_88) = realtime_peer_record;
                            *(uint64 *)&current_realtime_peer_record_4 = *(uint64 *)((char *)&ymmword_4178A92.m256_f32[1] + 2);
                            *(uint64 *)&wide_91 = &ymmword_4178A92.m256_f32[4];
                            WORD4(wide_91) = HIGH16(ymmword_4178A92.m256_f32[3]);
                            goto LABEL_693;
                        case 13:
                            LOW32(wide_88) = 8;
                            *(uint64 *)&current_realtime_peer_record_4 = realtime_peer_record;
                            BYTE5(wide_88) = BYTE2(ymmword_4178A92.m256_f32[1]);
                            *((uint64 *)&wide_90 + 1) = (char *)&ymmword_4178A92.m256_f32[2] + 2;
                        LABEL_693:
                            value_67 = (void (*)(int64, int128 *, double))realtime_receive_reply;
                            if (!realtime_receive_reply)
                                return;
                            current_realtime_send_context = realtime_send_context;
                            pointer_18 = &wide_88;
                            break;
                        case 14:
                            current_realtime_peer_record_2 = realtime_peer_record;
                            LOW32(wide_88) = 7;
                            if (realtime_peer_record) {
                                value_142 = (void (*)(int64, int128 *))realtime_receive_reply;
                                pointer_33 = (uint64 *)((char *)&ymmword_4178A92.m256_f32[3] + 2);
                                value_143 = 0;
                                do {
                                    value_144 = *((uint16 *)pointer_33 - 2);
                                    value_145 = *pointer_33;
                                    BYTE4(wide_88) = *((uint8 *)pointer_33 - 8);
                                    value_146 = *((uint16 *)pointer_33 - 3);
                                    *(uint64 *)&current_realtime_peer_record_4 = value_145;
                                    *(uint64 *)&wide_91 = (char *)&clock_sample_table[45517] + value_146;
                                    WORD4(wide_91) = value_144;
                                    if (value_142) {
                                        value_142(realtime_send_context, &wide_88);
                                        value_142 = (void (*)(int64, int128 *))realtime_receive_reply;
                                        current_realtime_peer_record_2 = realtime_peer_record;
                                    } else {
                                        value_142 = 0;
                                    }
                                    ++value_143;
                                    pointer_33 += 2;
                                } while (value_143 < current_realtime_peer_record_2);
                            }
                            return;
                        default:
                            return;
                        }
                        goto LABEL_393;
                    }
                    value_103 = 0;
                    while (1) {
                        value_104 = *((uint16 *)&clock_sample_table[44665] + value_103 + 3);
                        if ((uint16)(value_104 - current_realtime_last_sequence) > 0x3FFu)
                            goto LABEL_509;
                        value_105 = 0;
                        LOW32(value_106) = -1;
                        pointer_21 = &online_protocol_data_4159f8a;
                        value_107 = -1;
                        value_108 = 0;
                        do {
                            if (*((uint8 *)pointer_21 - 2)) {
                                if (*pointer_21 == value_104)
                                    value_108 = 1;
                                if ((int)value_106 < 0 ||
                                    (int16)(*pointer_21 - WORD1(clock_sample_table[103 * (uint32)value_106 + 29771])) > 0)
                                    LOW32(value_106) = value_105;
                            } else if (value_107 < 0) {
                                value_107 = value_105;
                            }
                            ++value_105;
                            pointer_21 += 412;
                        } while (value_105 != 128);
                        if (value_108)
                            goto LABEL_509;
                        if (value_107 < 0) {
                            value_106 = (int)value_106;
                            ++online_protocol_long_4173bc0;
                            if ((int16)(WORD1(clock_sample_table[103 * (int)value_106 + 29771]) - current_realtime_last_sequence) <=
                                (int16)(value_104 - current_realtime_last_sequence))
                                goto LABEL_509;
                        } else {
                            value_106 = (uint32)value_107;
                        }
                        value_109 = 103 * value_106;
                        LOW8(clock_sample_table[value_109 + 29771]) = 1;
                        WORD1(clock_sample_table[value_109 + 29771]) = value_104;
                        memcpy(&clock_sample_table[103 * value_106 + 29772], &clock_sample_table[102 * value_103 + 44668], 0x330u);
                        current_realtime_last_sequence = realtime_last_sequence;
                        LOW8(pointer_35) = realtime_own_slot;
                    LABEL_509:
                        if (value_103 + 1 < (uint8)pointer_35) {
                            value_8 = value_103++ < 7;
                            if (value_8)
                                continue;
                        }
                        goto LABEL_511;
                    }
                }
                realtime_leave_state = 2;
                online_protocol_byte_411fdd1 = realtime_peer_record;
                online_protocol_block_411fdd4 = online_protocol_data_4178a92;
                online_protocol_block_411fdf4 = online_protocol_data_4178ab2;
                online_protocol_block_411fe14 = online_protocol_data_4178ad2;
                online_protocol_block_411fe34 = online_protocol_block_4178af2;
                online_protocol_block_411fe54 = online_protocol_block_4178b12;
                *(uint128 *)ymmword_411FE74.m256_f32 = *(uint128 *)ymmword_4178B32.m256_f32;
                *(uint128 *)((char *)&ymmword_411FE74.m256_f32[2] + 1) = *(uint128 *)((char *)&ymmword_4178B32.m256_f32[2] + 1);
                *(uint128 *)((char *)&ymmword_411FE74.m256_f32[6] + 1) = *(uint128 *)((char *)&ymmword_4178B32.m256_f32[6] + 1);
                *(uint64 *)&wide_2 = 0;
                *(uint64 *)&wide_83 = 2;
                wide_84 = 0u;
                wide_87 = 0u;
                wide_85 = 0u;
                wide_86 = 0u;
                WORD3(wide_83) = realtime_peer_record;
                value_67 = (void (*)(int64, int128 *, double))realtime_receive_reply;
                *((uint64 *)&wide_83 + 1) = &online_protocol_block_411fdd4;
                if (realtime_receive_reply) {
                    current_realtime_send_context = realtime_send_context;
                    pointer_18 = &wide_83;
                LABEL_393:
                    value_67(current_realtime_send_context, pointer_18, *(double *)&wide_2);
                }
                return;
            default:
                if (!(uint32)wide_93)
                    LOW32(wide_93) = -4;
                goto LABEL_385;
            }
        case 24:
            if (value_7 == 1) {
                LOW16(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_187:
                wide_84 = 0xFFFFFFFF;
                BYTE2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                WORD2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_83 = pointer_2 + 3;
            *((uint64 *)&wide_83 + 1) = value_7 - 2;
            LOW8(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            if (value_7 == 2) {
                *(uint16 *)((char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 1) = 0;
            LABEL_175:
                WORD2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_196:
                wide_84 = 0xFFFFFFFF;
                goto LABEL_220;
            }
            *(uint64 *)&wide_83 = (char *)pointer_2 + 7;
            *((uint64 *)&wide_83 + 1) = value_7 - 3;
            BYTE1(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 6);
            if (value_7 == 3)
                goto LABEL_187;
            *(uint64 *)&wide_83 = pointer_2 + 4;
            *((uint64 *)&wide_83 + 1) = value_7 - 4;
            BYTE2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 7);
            if ((uint16)value_7 <= 5u)
                goto LABEL_175;
            value_28 = value_7 - 6;
            *((uint64 *)&wide_83 + 1) = value_28;
            value_29 = (uint16)pointer_2[4];
            WORD2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = value_29;
            if (value_29 >= 0x1E1) {
                WORD2(clock_sample_table[102 * (uint64)pointer_1 + 44669]) = 0;
                *(uint64 *)&wide_84 = 4294967290LL;
                *((uint64 *)&wide_84 + 1) = "blob size";
            LABEL_269:
                wide_93 = wide_84;
                value_38 = wide_84;
                goto LABEL_387;
            }
            if ((uint32)value_28 < (uint32)value_29)
                goto LABEL_265;
            text_5 = (char *)(pointer_2 + 5);
            *(uint64 *)&wide_83 = &text_5[value_29];
            *((uint64 *)&wide_83 + 1) = value_28 - value_29;
            memcpy((char *)&clock_sample_table[102 * (uint64)pointer_1 + 44669] + 6, text_5, value_29);
            goto LABEL_220;
        default:
            LOW32(wide_84) = -5;
            goto LABEL_267;
        }
    }
}

// Reads a length prefixed UTF-8 string from a packet.
void decode_packet_string(uint8 **pointer_1, uint64 arg_1, uint8 *pointer_2, void *pointer_3) {
    uint8 value_1, value_5;
    bool value_2;
    uint64 value_3, value_6;
    int value_4;
    uint32 value_7, value_8, value_9;
    int64 value_10, value_11, value_12;
    uint8 *pointer_4;
    uint8 *pointer_5;
    uint8 *pointer_6;
    uint8 *pointer_7;
    char *text;
    uint8 *pointer_8;
    uint8 *pointer_9;

    if (!*((uint32 *)pointer_1 + 4)) {
        pointer_4 = pointer_1[1];
        if (!pointer_4) {
            pointer_1[2] = (uint8 *)0xFFFFFFFFLL;
            pointer_1[3] = 0;
            return;
        }
        pointer_5 = *pointer_1;
        pointer_6 = pointer_4 - 1;
        pointer_7 = *pointer_1 + 1;
        *pointer_1 = pointer_7;
        pointer_1[1] = pointer_6;
        if (pointer_5)
            value_1 = *pointer_5;
        else
            value_1 = 0;
        if (arg_1 >= value_1) {
            value_2 = (uint64)pointer_6 < value_1;
            pointer_8 = &pointer_6[-value_1];
            if (value_2) {
                pointer_1[2] = (uint8 *)0xFFFFFFFFLL;
                pointer_1[3] = 0;
                return;
            }
            *pointer_1 = &pointer_7[value_1];
            pointer_1[1] = pointer_8;
            if (!value_1) {
            LABEL_40:
                memcpy(pointer_3, pointer_7, value_1);
                *((uint8 *)pointer_3 + value_1) = 0;
                *pointer_2 = value_1;
                return;
            }
            pointer_9 = pointer_5 + 3;
            value_3 = 0;
            while (1) {
                while (1) {
                    value_4 = pointer_7[value_3];
                    if ((value_4 & 0x80u) != 0)
                        break;
                    if (++value_3 >= value_1)
                        goto LABEL_40;
                }
                value_5 = value_4 + 62;
                value_6 = 1;
                value_7 = 191;
                value_8 = 128;
                if ((uint8)(value_4 + 62) >= 0x1Eu) {
                    if ((value_4 & 0xF0) == 0xE0) {
                        value_6 = 2;
                        if (value_4 == 224) {
                            value_8 = 160;
                        } else if (value_4 == 237) {
                            value_7 = 159;
                        }
                    } else {
                        if ((uint8)(value_4 + 16) > 4u)
                            break;
                        value_6 = 3;
                        if (value_4 == 240) {
                            value_8 = 144;
                        } else if (value_4 == 244) {
                            value_7 = 143;
                        }
                    }
                }
                if (value_1 + ~value_3 < value_6)
                    break;
                value_9 = pointer_7[value_3 + 1];
                if (value_8 > value_9 || value_7 < value_9)
                    break;
                if (value_5 >= 0x1Eu) {
                    value_10 = 2;
                    if (value_6 >= 3)
                        value_10 = value_6;
                    value_11 = 0;
                    value_12 = value_10 - 1;
                    while ((char)pointer_9[value_3 + value_11] < -64) {
                        if (value_12 == ++value_11)
                            goto LABEL_25;
                    }
                    break;
                }
            LABEL_25:
                value_3 += value_6 + 1;
                if (value_3 >= value_1)
                    goto LABEL_40;
            }
            text = "utf-8";
        } else {
            text = "string too long";
        }
        pointer_1[2] = (uint8 *)4294967290LL;
        pointer_1[3] = (uint8 *)text;
    }
}

// Reads a group of 32 and 64 bit values from a packet.
uint64 decode_packet_value_group(uint32 **pointer_1, uint64 *pointer_2) {
    uint64 value_1, value_2, value_3, result, value_4;
    uint32 *pointer_3;
    uint32 *pointer_4;
    uint32 *pointer_5;
    uint32 *pointer_6;
    uint32 *pointer_7;

    if (*((uint32 *)pointer_1 + 4)) {
        value_1 = 0;
    LABEL_8:
        *pointer_2 = value_1;
    LABEL_9:
        value_3 = 0;
    LABEL_10:
        pointer_2[1] = value_3;
    LABEL_11:
        result = 0;
        pointer_2[2] = 0;
        return result;
    }
    pointer_3 = pointer_1[1];
    if ((uint64)pointer_3 < 4) {
        value_1 = 0;
    LABEL_7:
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_8;
    }
    pointer_4 = *pointer_1;
    value_2 = (uint64)(pointer_3 - 1);
    ++*pointer_1;
    pointer_1[1] = pointer_3 - 1;
    if (pointer_4) {
        value_1 = *pointer_4;
        if (value_2 <= 3)
            goto LABEL_7;
    } else {
        value_1 = 0;
        if (value_2 <= 3)
            goto LABEL_7;
    }
    *pointer_1 = pointer_4 + 2;
    pointer_1[1] = pointer_3 - 2;
    *pointer_2 = value_1 | ((uint64)pointer_4[1] << 32);
    if ((uint64)(pointer_3 - 2) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_9;
    }
    pointer_5 = *pointer_1;
    value_4 = (uint64)(pointer_3 - 3);
    ++*pointer_1;
    pointer_1[1] = pointer_3 - 3;
    if (pointer_5) {
        value_3 = *pointer_5;
        if (value_4 <= 3) {
        LABEL_17:
            pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
            pointer_1[3] = 0;
            goto LABEL_10;
        }
    } else {
        value_3 = 0;
        if (value_4 <= 3)
            goto LABEL_17;
    }
    *pointer_1 = pointer_5 + 2;
    pointer_1[1] = pointer_3 - 4;
    pointer_2[1] = value_3 | ((uint64)pointer_5[1] << 32);
    pointer_6 = pointer_1[1];
    if ((uint64)pointer_6 < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_11;
    }
    pointer_7 = (*pointer_1)++;
    pointer_1[1] = pointer_6 - 1;
    if (pointer_7)
        result = *pointer_7;
    else
        result = 0;
    if ((uint64)(pointer_6 - 1) >= 4) {
        *pointer_1 = pointer_7 + 2;
        pointer_1[1] = pointer_6 - 2;
        result |= (uint64)pointer_7[1] << 32;
    } else {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
    }
    pointer_2[2] = result;
    return result;
}

// Reads a counted list of typed values from a packet.
void decode_packet_value_list(void *pointer_1, int64 arg_1, int64 arg_2) {
    int64 value_1;
    char value_2, value_3;
    uint64 value_4, value_6, value_8;
    int value_5, value_7;
    char *text_1;
    int *pointer_2;
    int *pointer_3;

    if (*((uint32 *)pointer_1 + 4))
        goto LABEL_2;
    value_1 = *((uint64 *)pointer_1 + 1);
    if (!value_1) {
        *((uint64 *)pointer_1 + 2) = 0xFFFFFFFFLL;
        *((uint64 *)pointer_1 + 3) = 0;
        goto LABEL_2;
    }
    text_1 = (char *)(*(uint64 *)pointer_1)++;
    *((uint64 *)pointer_1 + 1) = value_1 - 1;
    if (!text_1) {
    LABEL_2:
        *(uint8 *)arg_2 = 0;
        return;
    }
    value_2 = *text_1;
    value_3 = 64;
    if ((uint8)value_2 < 0x40u)
        value_3 = value_2;
    *(uint8 *)arg_2 = value_3;
    if (value_2) {
        value_4 = 0;
        do {
            value_5 = 0;
            if (!*((uint32 *)pointer_1 + 4)) {
                value_6 = *((uint64 *)pointer_1 + 1);
                if (value_6 > 3) {
                    pointer_2 = *(int **)pointer_1;
                    *(uint64 *)pointer_1 += 4LL;
                    *((uint64 *)pointer_1 + 1) = value_6 - 4;
                    value_5 = 0;
                    if (pointer_2)
                        value_5 = *pointer_2;
                } else {
                    *((uint64 *)pointer_1 + 2) = 0xFFFFFFFFLL;
                    *((uint64 *)pointer_1 + 3) = 0;
                    value_5 = 0;
                }
            }
            *(uint32 *)(arg_1 + 8 * value_4) = value_5;
            value_7 = 0;
            if (!*((uint32 *)pointer_1 + 4)) {
                value_8 = *((uint64 *)pointer_1 + 1);
                if (value_8 <= 3) {
                    *((uint64 *)pointer_1 + 2) = 0xFFFFFFFFLL;
                    *((uint64 *)pointer_1 + 3) = 0;
                } else {
                    pointer_3 = *(int **)pointer_1;
                    *(uint64 *)pointer_1 += 4LL;
                    *((uint64 *)pointer_1 + 1) = value_8 - 4;
                    if (pointer_3)
                        value_7 = *pointer_3;
                }
            }
            *(uint32 *)(arg_1 + 8 * value_4++ + 4) = value_7;
        } while (value_4 < *(uint8 *)arg_2);
    }
}

extern _UNKNOWN loc_2C;
extern _UNKNOWN loc_2D;

// Unpacks one entity's state from a packet.
int64 decode_entity_state(uint32 **pointer_1, int16 *pointer_2) {
    Vec128 vector_1, vector_2;
    double amount_1;
    int16 value_1, value_7, value_11, value_12;
    uint16 value_2, value_8;
    char value_3, value_4, value_5, value_19;
    uint32 value_6, value_10, value_13, value_14, value_16, value_17, value_18, value_20, value_21, value_22, value_23, value_24, value_25;
    float amount_2;
    uint64 value_9;
    int64 result;
    uint8 value_15;
    uint32 *pointer_3;
    int16 *pointer_4;
    uint32 *pointer_5;
    uint32 **pointer_6;
    uint32 *pointer_7;
    uint32 *pointer_8;
    uint32 *pointer_9;
    uint32 *pointer_10;
    int16 *pointer_11;
    uint32 *pointer_12;
    uint32 *pointer_13;
    uint32 *pointer_14;
    int16 *pointer_15;
    uint32 *pointer_16;
    uint32 *pointer_17;
    int16 *pointer_18;
    uint32 *pointer_19;
    uint32 *pointer_20;
    uint32 *pointer_21;
    uint32 *pointer_22;
    uint32 *pointer_23;
    int16 *pointer_24;
    uint32 *pointer_25;
    uint32 *pointer_26;
    int16 *pointer_27;
    uint32 *pointer_28;
    uint32 *pointer_29;
    int16 *pointer_30;
    uint32 *pointer_31;
    uint32 *pointer_32;
    int16 *pointer_33;
    uint32 *pointer_34;
    uint32 *pointer_35;
    uint32 *pointer_36;
    uint32 *pointer_37;
    int16 *pointer_38;
    uint32 *pointer_39;
    int16 *pointer_40;

    amount_1 = 0.0;
    AT(uint128, pointer_2, 60) = 0u;
    AT(uint128, pointer_2, 68) = 0u;
    *((uint128 *)pointer_2 + 6) = 0u;
    *((uint128 *)pointer_2 + 7) = 0u;
    *((uint128 *)pointer_2 + 4) = 0u;
    *((uint128 *)pointer_2 + 5) = 0u;
    *((uint128 *)pointer_2 + 2) = 0u;
    *((uint128 *)pointer_2 + 3) = 0u;
    *(uint128 *)pointer_2 = 0u;
    *((uint128 *)pointer_2 + 1) = 0u;
    if (!*((uint32 *)pointer_1 + 4)) {
        pointer_3 = pointer_1[1];
        if ((uint64)pointer_3 > 1) {
            pointer_4 = (int16 *)*pointer_1;
            *pointer_1 = (uint32 *)((char *)*pointer_1 + 2);
            pointer_1[1] = (uint32 *)((char *)pointer_3 - 2);
            if (pointer_4) {
                value_1 = *pointer_4;
                goto LABEL_7;
            }
        } else {
            pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
            pointer_1[3] = 0;
        }
    }
    value_1 = 0;
LABEL_7:
    *pointer_2 = value_1;
    ((uint64 (*)())decode_packet_value_group)(pointer_1, pointer_2 + 12, 0.0);
    if (*((uint32 *)pointer_1 + 4)) {
    LABEL_10:
        *((uint32 *)pointer_2 + 12) = 0;
        pointer_6 = pointer_1 + 1;
        *((uint32 *)pointer_2 + 13) = 0;
    LABEL_11:
        *((uint32 *)pointer_2 + 14) = 0;
    LABEL_12:
        *((uint32 *)pointer_2 + 15) = 0;
    LABEL_13:
        *((uint8 *)pointer_2 + 2) = 0;
    LABEL_14:
        *((uint32 *)pointer_2 + 3) = 0;
        *((uint8 *)pointer_2 + 3) = 0;
    LABEL_15:
        *((uint8 *)pointer_2 + 4) = 0;
    LABEL_16:
        *((uint32 *)pointer_2 + 4) = 0;
        value_2 = *pointer_2;
        if ((*pointer_2 & 1) == 0)
            goto LABEL_59;
        *((uint8 *)pointer_2 + 7) = 1;
        goto LABEL_18;
    }
    pointer_5 = pointer_1[1];
    if ((uint64)pointer_5 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_10;
    }
    pointer_9 = (*pointer_1)++;
    pointer_1[1] = pointer_5 - 1;
    if (pointer_9)
        *(uint64 *)&amount_1 = *pointer_9;
    else
        amount_1 = 0.0;
    *((uint32 *)pointer_2 + 12) = LOW32(amount_1);
    pointer_11 = pointer_2 + 26;
    pointer_6 = pointer_1 + 1;
    pointer_12 = pointer_1[1];
    if ((uint64)pointer_12 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        *(uint32 *)pointer_11 = 0;
        goto LABEL_11;
    }
    pointer_13 = (*pointer_1)++;
    pointer_1[1] = pointer_12 - 1;
    if (pointer_13)
        *(uint64 *)&amount_1 = *pointer_13;
    else
        amount_1 = 0.0;
    *(uint32 *)pointer_11 = LOW32(amount_1);
    if ((uint64)(pointer_12 - 1) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_11;
    }
    pointer_20 = (*pointer_1)++;
    pointer_1[1] = pointer_12 - 2;
    if (pointer_20)
        *(uint64 *)&amount_1 = *pointer_20;
    else
        amount_1 = 0.0;
    *((uint32 *)pointer_2 + 14) = LOW32(amount_1);
    if ((uint64)(pointer_12 - 2) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_12;
    }
    pointer_22 = (*pointer_1)++;
    pointer_1[1] = pointer_12 - 3;
    if (pointer_22)
        *(uint64 *)&amount_1 = *pointer_22;
    else
        amount_1 = 0.0;
    *((uint32 *)pointer_2 + 15) = LOW32(amount_1);
    if (pointer_12 == (uint32 *)((char *)&loc_B + 1)) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_13;
    }
    pointer_24 = (int16 *)*pointer_1;
    *pointer_1 = (uint32 *)((char *)*pointer_1 + 1);
    pointer_1[1] = (uint32 *)((char *)pointer_12 - 13);
    if (pointer_24) {
        value_15 = *(uint8 *)pointer_24;
        *((uint8 *)pointer_2 + 2) = *(uint8 *)pointer_24;
        if (value_15 > 6u) {
            pointer_1[2] = (uint32 *)4294967290LL;
            pointer_1[3] = (uint32 *)"move";
            *((uint32 *)pointer_2 + 3) = 0;
            *(int16 *)((char *)pointer_2 + 3) = 0;
            goto LABEL_16;
        }
    } else {
        *((uint8 *)pointer_2 + 2) = 0;
    }
    pointer_25 = *pointer_6;
    if ((uint64)*pointer_6 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_14;
    }
    pointer_26 = (*pointer_1)++;
    pointer_1[1] = pointer_25 - 1;
    if (pointer_26)
        value_16 = *pointer_26;
    else
        value_16 = 0;
    *((uint32 *)pointer_2 + 3) = value_16;
    if (pointer_25 == (uint32 *)((char *)0x1LL + 3)) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        *(int16 *)((char *)pointer_2 + 3) = 0;
        goto LABEL_16;
    }
    *pointer_1 = (uint32 *)((char *)pointer_26 + 5);
    pointer_1[1] = (uint32 *)((char *)pointer_25 - 5);
    *((uint8 *)pointer_2 + 3) = *((uint8 *)pointer_26 + 4);
    if (pointer_25 == (uint32 *)0x1LL + 1) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_15;
    }
    pointer_30 = (int16 *)*pointer_1;
    *pointer_1 = (uint32 *)((char *)*pointer_1 + 1);
    pointer_1[1] = (uint32 *)((char *)pointer_25 - 6);
    if (pointer_30)
        value_19 = *(uint8 *)pointer_30;
    else
        value_19 = 0;
    *((uint8 *)pointer_2 + 4) = value_19;
    if ((uint64)pointer_25 - 6 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_16;
    }
    *pointer_1 = (uint32 *)((char *)pointer_30 + 5);
    pointer_1[1] = (uint32 *)((char *)pointer_25 - 10);
    *((uint32 *)pointer_2 + 4) = *(uint32 *)((char *)pointer_30 + 1);
    value_2 = *pointer_2;
    if ((*pointer_2 & 1) == 0)
        goto LABEL_59;
    *((uint8 *)pointer_2 + 7) = 1;
    pointer_32 = *pointer_6;
    if ((uint64)*pointer_6 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
    LABEL_18:
        *((uint32 *)pointer_2 + 5) = 0;
    LABEL_19:
        *((uint8 *)pointer_2 + 5) = 0;
        goto LABEL_20;
    }
    pointer_36 = (*pointer_1)++;
    pointer_1[1] = pointer_32 - 1;
    if (pointer_36)
        value_23 = *pointer_36;
    else
        value_23 = 0;
    *((uint32 *)pointer_2 + 5) = value_23;
    if (pointer_32 == (uint32 *)((char *)0x1LL + 3)) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_19;
    }
    *pointer_1 = (uint32 *)((char *)pointer_36 + 5);
    pointer_1[1] = (uint32 *)((char *)pointer_32 - 5);
    *((uint8 *)pointer_2 + 5) = *((uint8 *)pointer_36 + 4);
    if (pointer_32 == (uint32 *)0x1LL + 1) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_20;
    }
    pointer_38 = (int16 *)*pointer_1;
    *pointer_1 = (uint32 *)((char *)*pointer_1 + 1);
    pointer_1[1] = (uint32 *)((char *)pointer_32 - 6);
    if (!pointer_38) {
    LABEL_20:
        value_3 = 0;
        goto LABEL_21;
    }
    value_3 = *(uint8 *)pointer_38;
LABEL_21:
    *((uint8 *)pointer_2 + 6) = value_3;
    ((uint64 (*)())decode_packet_value_group)(pointer_1, pointer_2 + 32, amount_1);
    if (*((uint32 *)pointer_1 + 4)) {
    LABEL_24:
        *((uint32 *)pointer_2 + 22) = 0;
    LABEL_25:
        *((uint32 *)pointer_2 + 23) = 0;
    LABEL_26:
        *((uint32 *)pointer_2 + 24) = 0;
    LABEL_27:
        *((uint32 *)pointer_2 + 25) = 0;
        *((uint32 *)pointer_2 + 26) = 0;
    LABEL_28:
        *((uint32 *)pointer_2 + 27) = 0;
    LABEL_29:
        *((uint32 *)pointer_2 + 28) = 0;
        *((uint32 *)pointer_2 + 29) = 0;
    LABEL_30:
        *((uint32 *)pointer_2 + 30) = 0;
    LABEL_31:
        *((uint32 *)pointer_2 + 31) = 0;
    LABEL_32:
        *((uint32 *)pointer_2 + 32) = 0;
    LABEL_33:
        *((uint8 *)pointer_2 + 132) = 0;
    LABEL_34:
        value_4 = 0;
        goto LABEL_35;
    }
    pointer_7 = *pointer_6;
    if ((uint64)*pointer_6 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_24;
    }
    pointer_10 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 1;
    if (pointer_10)
        value_6 = *pointer_10;
    else
        value_6 = 0;
    *((uint32 *)pointer_2 + 22) = value_6;
    if ((uint64)(pointer_7 - 1) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_25;
    }
    pointer_19 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 2;
    if (pointer_19)
        value_10 = *pointer_19;
    else
        value_10 = 0;
    *((uint32 *)pointer_2 + 23) = value_10;
    if ((uint64)(pointer_7 - 2) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_26;
    }
    pointer_21 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 3;
    if (pointer_21)
        value_13 = *pointer_21;
    else
        value_13 = 0;
    *((uint32 *)pointer_2 + 24) = value_13;
    if ((uint64)(pointer_7 - 3) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_27;
    }
    pointer_23 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 4;
    if (pointer_23)
        value_14 = *pointer_23;
    else
        value_14 = 0;
    pointer_27 = pointer_2 + 52;
    *((uint32 *)pointer_2 + 25) = value_14;
    if ((uint64)(pointer_7 - 4) <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        *(uint32 *)pointer_27 = 0;
        goto LABEL_28;
    }
    pointer_28 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 5;
    if (pointer_28)
        value_17 = *pointer_28;
    else
        value_17 = 0;
    *(uint32 *)pointer_27 = value_17;
    if ((uint64)(pointer_7 - 5) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_28;
    }
    pointer_29 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 6;
    if (pointer_29)
        value_18 = *pointer_29;
    else
        value_18 = 0;
    *((uint32 *)pointer_2 + 27) = value_18;
    if ((uint64)(pointer_7 - 6) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_29;
    }
    pointer_31 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 7;
    if (pointer_31)
        value_20 = *pointer_31;
    else
        value_20 = 0;
    pointer_33 = pointer_2 + 58;
    *((uint32 *)pointer_2 + 28) = value_20;
    if ((uint64)(pointer_7 - 7) <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        *(uint32 *)pointer_33 = 0;
        goto LABEL_30;
    }
    pointer_34 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 8;
    if (pointer_34)
        value_21 = *pointer_34;
    else
        value_21 = 0;
    *(uint32 *)pointer_33 = value_21;
    if ((uint64)(pointer_7 - 8) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_30;
    }
    pointer_35 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 9;
    if (pointer_35)
        value_22 = *pointer_35;
    else
        value_22 = 0;
    *((uint32 *)pointer_2 + 30) = value_22;
    if ((uint64)(pointer_7 - 9) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_31;
    }
    pointer_37 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 10;
    if (pointer_37)
        value_24 = *pointer_37;
    else
        value_24 = 0;
    *((uint32 *)pointer_2 + 31) = value_24;
    if ((uint64)(pointer_7 - 10) <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_32;
    }
    pointer_39 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 11;
    if (pointer_39)
        value_25 = *pointer_39;
    else
        value_25 = 0;
    *((uint32 *)pointer_2 + 32) = value_25;
    if (pointer_7 == (uint32 *)&loc_2C) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_33;
    }
    *pointer_1 = (uint32 *)((char *)pointer_39 + 5);
    pointer_1[1] = (uint32 *)((char *)pointer_7 - 45);
    *((uint8 *)pointer_2 + 132) = *((uint8 *)pointer_39 + 4);
    if (pointer_7 == (uint32 *)&loc_2D) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_34;
    }
    pointer_40 = (int16 *)*pointer_1;
    *pointer_1 = (uint32 *)((char *)*pointer_1 + 1);
    value_4 = 1;
    pointer_1[1] = (uint32 *)((char *)pointer_7 - 46);
    if (pointer_40) {
        value_5 = *(uint8 *)pointer_40;
        goto LABEL_36;
    }
LABEL_35:
    value_5 = 0;
LABEL_36:
    *((uint8 *)pointer_2 + 133) = value_5;
    value_2 = *pointer_2;
    if ((*pointer_2 & 0x100) != 0) {
        *((uint8 *)pointer_2 + 8) = 1;
        if (value_4) {
            pointer_8 = *pointer_6;
            if ((uint64)*pointer_6 > 3) {
                pointer_14 = (*pointer_1)++;
                pointer_1[1] = pointer_8 - 1;
                if (pointer_14)
                    AT(uint32, pointer_2, 67) = *pointer_14;
            } else {
                pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
                pointer_1[3] = 0;
            }
        }
    }
    if ((value_2 & 0x1000) != 0) {
        *((uint8 *)pointer_2 + 138) = 1;
        if (!*((uint32 *)pointer_1 + 4)) {
            if ((uint64)*pointer_6 > 1) {
                pointer_15 = (int16 *)*pointer_1;
                pointer_16 = (uint32 *)((char *)*pointer_6 - 2);
                *pointer_1 = (uint32 *)((char *)*pointer_1 + 2);
                pointer_1[1] = pointer_16;
                if (pointer_15) {
                    value_7 = *pointer_15;
                LABEL_58:
                    pointer_2[70] = value_7;
                    goto LABEL_59;
                }
            } else {
                pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
                pointer_1[3] = 0;
            }
        }
        value_7 = 0;
        goto LABEL_58;
    }
LABEL_59:
    if ((value_2 & 0x800) != 0) {
        amount_2 = 0.0;
        if (*((uint32 *)pointer_1 + 4)) {
            value_8 = 0;
        LABEL_81:
            *((uint8 *)pointer_2 + 9) = 1;
            vector_1.m128_f32[0] = (float)((float)value_8 * 0.000015258789) * 6.2831855;
            vector_2 = vector_1;
            vector_2.m128_f32[0] = vector_1.m128_f32[0] + -6.2831855;
            *((uint32 *)pointer_2 + 36) = v_blendvps(vector_1, vector_2, v_cmpltss((Vec128)0x40490FDBu, vector_1)).m128_u32[0];
            *((float *)pointer_2 + 37) = (float)(amount_2 / 32767.0) * 1.5707964;
            goto LABEL_82;
        }
        pointer_17 = *pointer_6;
        if ((uint64)*pointer_6 <= 1) {
            pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
            pointer_1[3] = 0;
            value_8 = 0;
            goto LABEL_81;
        }
        pointer_18 = (int16 *)*pointer_1;
        value_9 = (uint64)pointer_17 - 2;
        *pointer_1 = (uint32 *)((char *)*pointer_1 + 2);
        pointer_1[1] = (uint32 *)((char *)pointer_17 - 2);
        if (pointer_18) {
            value_8 = *pointer_18;
            if (value_9 <= 1) {
            LABEL_66:
                pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
                pointer_1[3] = 0;
                goto LABEL_81;
            }
        } else {
            value_8 = 0;
            if (value_9 <= 1)
                goto LABEL_66;
        }
        *pointer_1 = (uint32 *)(pointer_18 + 2);
        pointer_1[1] = pointer_17 - 1;
        value_11 = pointer_18[1];
        value_12 = -32767;
        if (value_11 >= -32766)
            value_12 = value_11;
        amount_2 = (float)value_12;
        goto LABEL_81;
    }
LABEL_82:
    result = value_2 & 0xE6FF;
    *pointer_2 = result;
    return result;
}

extern Vec256 ymmword_41A4840;
extern Vec256 ymmword_3565FF0;
extern Vec256 ymmword_3566010;
extern Vec256 ymmword_3566030;
extern _UNKNOWN loc_43;
extern Vec256 ymmword_36C1970;
extern Vec256 ymmword_35660F0;

// Handles join, leave, refusal and role messages of the realtime session.
int handle_realtime_server_event(int64 arg_1, int64 arg_2) {
    uint64 value_1, value_2, value_3, value_4, value_24, value_30, value_31, value_34, value_35, value_48, current_realtime_marker_count_2,
        value_54, value_70, value_72;
    uint64 value_81, value_85, value_87, value_93, value_95, value_101, value_103, value_115, value_117, value_122, value_124, value_126,
        value_128, value_141;
    uint64 value_143, value_144, current_realtime_marker_count_6, value_147, value_152;
    char current_realtime_session_state, current_realtime_session_state_2, value_8, value_33, value_39, value_56, value_77, value_78,
        value_80, value_135;
    int64 i, value_5, value_7, value_9, value_11, value_12, value_14, value_16, value_17, value_18, value_19, value_20, value_22, value_25;
    int64 value_28, value_29, value_32, value_36, value_37, value_38, value_40, value_41, value_42, value_44, value_47, value_51, value_52,
        value_53;
    int64 value_57, value_58, value_61, value_62, value_63, value_64, value_69, value_71, value_73, value_74, value_75, value_79, value_82,
        value_83;
    int64 value_84, value_86, value_88, value_91, value_92, value_94, value_100, value_102, value_105, value_109, value_110, value_114,
        value_116, value_118;
    int64 value_121, value_123, value_125, value_127, value_134, value_136, value_137, value_138, value_140, value_142, value_146,
        value_153, value_154;
    uint8 value_6, value_10, value_15, value_21, value_23, current_realtime_marker_count, value_50, current_realtime_marker_count_3,
        value_89, value_90, value_96, value_99, value_104, value_106;
    uint8 value_111, value_113, value_120, current_realtime_local_slot, value_129, value_131, value_132, value_133, value_139,
        current_realtime_marker_count_5, value_145, value_148, value_149, value_151;
    uint8 value_155;
    int value_13, current_realtime_pending_notice_count, value_45, value_46, value_49, value_59, value_60, value_65, value_66, value_76,
        current_realtime_marker_count_4, value_97, value_98, current_realtime_event_stage;
    int value_107, value_112, value_130;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_29;
    uint32 value_26, value_67, value_68, value_108, value_150;
    bool value_27, value_43;
    uint16 value_55;
    int16 value_119;
    uint64 *pointer_1;
    char *current_realtime_player_table;
    char *current_realtime_player_table_2;
    int64 *pointer_2;
    int64 *pointer_3;
    int64 *pointer_4;
    int128 *pointer_5;
    uint64 *pointer_6;
    int64 *pointer_7;
    int64 *pointer_8;
    char *text_1;
    char *text_2;
    int64 *pointer_9;
    int64 *pointer_10;
    int *pointer_11;
    int128 *pointer_12;
    int64 *pointer_13;
    int64 *pointer_14;
    int64 *pointer_15;
    uint128 *pointer_16;
    uint64 *current_realtime_marker_positions;
    uint8 *pointer_17;
    int64 *pointer_18;
    void *pointer_19;
    char *current_realtime_player_table_dirty;
    char *text_3;
    int64 *pointer_20;
    uint8 *current_realtime_marker_positions_2;
    char *j;
    char *text;
    char *text_4;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text_8;
    char *text_9;
    int64 *pointer_21;
    void *pointer_22;
    char *text_10;
    char *text_11;
    char *text_12;
    void *pointer_23;
    char *current_realtime_player_table_3;
    char *current_realtime_player_table_4;
    int64 *pointer_24;
    char *text_13;
    uint64 *current_realtime_marker_positions_3;
    uint8 s[816];
    void *dest[2];
    uint64 src[6];

    value_1 = realtime_last_packet_at / 0x3E8uLL;
    if (realtime_last_packet_at == -1)
        value_1 = 0;
    LOW32(value_2) = *(uint32 *)arg_2 - 1;
    pointer_1 = (uint64 *)arg_2;
    switch (*(uint32 *)arg_2) {
    case 1:
        memset(&s[1], 0, 0x313u);
        current_realtime_player_table = &realtime_player_table;
        memset(&realtime_player_table, 0, 0xA00u);
        HIGH32(clock_sample_table[0]) = 2;
        LOW8(realtime_session_state) = AT(uint8, arg_2, 4);
        current_realtime_session_state = realtime_session_state;
        realtime_session_state = (uint8)realtime_session_state;
        realtime_event_kind = 3;
        value_3 = strlen(byte_417aa20);
        if (!(uint8)realtime_session_state)
            goto LABEL_8;
        i = 0;
        while (*current_realtime_player_table != (uint8)realtime_session_state) {
            ++i;
            current_realtime_player_table += 40;
            if (i == 64) {
            LABEL_8:
                current_realtime_player_table_2 = &realtime_player_table;
                for (i = 0; i != 64; ++i) {
                    if (!*current_realtime_player_table_2) {
                        *((uint64 *)current_realtime_player_table_2 + 4) = 0;
                        *(uint128 *)current_realtime_player_table_2 = 0u;
                        *((uint128 *)current_realtime_player_table_2 + 1) = 0u;
                        *current_realtime_player_table_2 = current_realtime_session_state;
                        *((uint32 *)current_realtime_player_table_2 + 2) = value_1;
                        goto LABEL_140;
                    }
                    current_realtime_player_table_2 += 40;
                }
                if (!AT(uint8, arg_2, 5))
                    goto LABEL_143;
                goto LABEL_12;
            }
        }
    LABEL_140:
        value_66 = 24;
        if (value_3 < 0x18)
            value_66 = value_3;
        sanitize_player_name((int64)&clock_sample_table[5 * i + 46499], byte_417aa20, value_66);
        if (!AT(uint8, arg_2, 5)) {
        LABEL_143:
            value_6 = 0;
            goto LABEL_144;
        }
    LABEL_12:
        current_realtime_session_state_2 = realtime_session_state;
        *(uint64 *)&wide_29 = value_1;
        value_4 = 0;
        value_5 = 0;
        value_6 = 0;
        dest[0] = (void *)arg_2;
        do {
            value_7 = pointer_1[3];
            value_8 = *(uint8 *)(value_7 + 27 * value_4);
            if (value_8 != current_realtime_session_state_2) {
                value_9 = 27 * value_4 + value_7;
                value_10 = AT(uint8, value_9, 1);
                if (value_8) {
                    value_11 = 0;
                    while (LOW8(clock_sample_table[value_11 + 46497]) != value_8) {
                        value_11 += 5;
                        if (value_11 == 320)
                            goto LABEL_20;
                    }
                    value_14 = value_5;
                    pointer_2 = &clock_sample_table[value_11 + 46497];
                } else {
                LABEL_20:
                    value_12 = 0;
                    while (LOW8(clock_sample_table[value_12 + 46497])) {
                        value_12 += 5;
                        if (value_12 == 320)
                            goto LABEL_14;
                    }
                    value_13 = wide_29;
                    value_14 = value_5;
                    pointer_2 = &clock_sample_table[value_12 + 46497];
                    clock_sample_table[value_12 + 46501] = 0;
                    *(uint128 *)pointer_2 = 0u;
                    *(uint128 *)&clock_sample_table[value_12 + 46499] = 0u;
                    *(uint8 *)pointer_2 = value_8;
                    LOW32(clock_sample_table[value_12 + 46498]) = value_13;
                }
                value_15 = value_10;
                value_16 = value_9 + 2;
                if (value_10 >= 0x18u)
                    value_15 = 24;
                sanitize_player_name((int64)(pointer_2 + 2), value_16, value_15);
                current_realtime_session_state_2 = realtime_session_state;
                value_5 = value_14;
                LOW8(value_5) = value_14 + 1;
                if (value_6 <= 0x1Bu) {
                    value_17 = value_6;
                    wide_1 = *((uint128 *)pointer_2 + 1);
                    ++value_6;
                    value_18 = 28 * value_17;
                    s[value_18 + 4] = *(uint8 *)pointer_2;
                    value_19 = pointer_2[4];
                    *(uint128 *)&s[value_18 + 8] = wide_1;
                    *(uint64 *)&s[value_18 + 24] = value_19;
                }
                pointer_1 = dest[0];
            }
        LABEL_14:
            ++value_4;
        } while (value_4 < *((uint8 *)pointer_1 + 5));
        s[1] = value_5;
    LABEL_144:
        realtime_player_table_dirty = 0;
        byte_417c858 = 0;
        byte_417dc78 = 0;
        byte_417f098 = 0;
        byte_41804b8 = 0;
        byte_41818d8 = 0;
        byte_4182cf8 = 0;
        byte_4184118 = 0;
        byte_4185538 = 0;
        byte_4186958 = 0;
        byte_4187d78 = 0;
        byte_4189198 = 0;
        byte_418a5b8 = 0;
        byte_418b9d8 = 0;
        byte_418cdf8 = 0;
        byte_418e218 = 0;
        byte_418f638 = 0;
        byte_4190a58 = 0;
        byte_4191e78 = 0;
        byte_4193298 = 0;
        byte_41946b8 = 0;
        byte_4195ad8 = 0;
        byte_4196ef8 = 0;
        byte_4198318 = 0;
        byte_4199738 = 0;
        byte_419ab58 = 0;
        byte_419bf78 = 0;
        byte_419d398 = 0;
        byte_419e7b8 = 0;
        byte_419fbd8 = 0;
        byte_41a0ff8 = 0;
        byte_41a2418 = 0;
        s[0] = value_6;
        has_realtime_markers |= realtime_marker_count != 0;
        realtime_marker_count = 0;
        drain_shared_ring(&realtime_event_ring_head, 67, 0, 0, 0);
        log_printf("rv: joined as #%u; %d already in", (uint8)realtime_session_state, *((uint8 *)pointer_1 + 5));
        LOW32(value_2) = value_6;
        LOW16(src[0]) = 28 * value_6 + 12;
        BYTE2(src[0]) = 64;
        BYTE3(src[0]) = realtime_session_state;
        HIGH32(src[0]) = 0;
        if (value_6 <= 0x1Cu &&
            (value_67 = (28 * value_6 + 19) & 0x3FF8,
             HIGH32(realtime_event_ring_positions) + realtime_event_ring_head - (int)realtime_event_ring_positions >= value_67)) {
            value_68 = 28 * value_6 + 4;
            value_69 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
            value_70 = (uint32)(realtime_event_ring_head - value_69);
            if ((uint32)value_70 >= 8)
                value_70 = 8;
            memcpy((char *)realtime_event_ring_data + value_69, src, value_70);
            memcpy(realtime_event_ring_data, (char *)src + value_70, (uint32)(8 - value_70));
            value_71 = ((uint32)realtime_event_ring_positions + 8) & (uint32)(realtime_event_ring_head - 1);
            value_72 = (uint32)(realtime_event_ring_head - value_71);
            if ((uint32)value_72 >= value_68)
                value_72 = value_68;
            memcpy((char *)realtime_event_ring_data + value_71, s, value_72);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data, &s[value_72], value_68 - (uint32)value_72);
            LOW32(realtime_event_ring_positions) = value_67 + realtime_event_ring_positions;
            ++LOW32(ymmword_35660F0.m256_f32[0]);
        } else {
            ++realtime_dropped_event_count;
        }
        int_41a487c = 0;
        if ((uint8)realtime_local_slot) {
            LOW8(realtime_local_slot) = 0;
            is_realtime_roster_changed = 1;
            realtime_pending_notice_count = 0;
            LOW32(value_2) = drain_shared_ring(&realtime_event_ring_head, 13, 0, 0, 0);
            if (realtime_player_count) {
                LOW32(value_2) = push_shared_ring_record((char *)&loc_B + 1, (uint8)realtime_local_slot, 0, 0);
                is_realtime_roster_changed = 0;
            }
        }
        return value_2;
    case 2:
        log_printf("rv: refused by the server (%u)", AT(uint8, arg_2, 6));
        LOW32(value_2) = queue_realtime_state_notice(1, AT(uint8, arg_2, 6));
        return value_2;
    case 3:
        ++*((uint64 *)&realtime_event_totals + 1);
        if (!AT(uint8, arg_2, 5))
            return value_2;
        LOW32(wide_5) = 0x7FFFFFFF;
        DWORD1(wide_5) = 0x7FFFFFFF;
        DWORD2(wide_5) = 0x7FFFFFFF;
        HIGH32(wide_5) = 0x7FFFFFFF;
        value_28 = 0;
        while (1) {
            value_29 = pointer_1[4];
            value_30 = pointer_1[2];
            value_31 = 0;
            value_32 = 160 * value_28;
            value_33 = *(uint8 *)(value_29 + 160 * value_28);
            value_34 = 1000LL * *(uint16 *)(value_29 + 160 * value_28 + 2);
            value_27 = value_30 < value_34;
            value_35 = value_30 - value_34;
            if (!value_27)
                value_31 = value_35;
            if (value_33 != (uint8)realtime_session_state) {
                value_36 = value_29 + value_32;
                if (AS_DOUBLE(*(uint64 *)(value_29 + value_32 + 32) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                    AS_DOUBLE(AT(uint64, value_36, 40) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                    AS_DOUBLE(AT(uint64, value_36, 48) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                    AS_FLOAT(AT(uint32, value_36, 56) & wide_5) <= 100.0 && AS_FLOAT(AT(uint32, value_36, 68) & wide_5) <= 2000.0 &&
                    AS_FLOAT(AT(uint32, value_36, 64) & wide_5) <= 2000.0 && AS_FLOAT(AT(uint32, value_36, 60) & wide_5) <= 2000.0 &&
                    (!AT(uint8, value_36, 15) ||
                     AS_DOUBLE(AT(uint64, value_36, 72) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                         AS_DOUBLE(AT(uint64, value_36, 80) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                         AS_DOUBLE(AT(uint64, value_36, 88) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                         AS_FLOAT(AT(uint32, value_36, 108) & wide_5) <= 1.1 && AS_FLOAT(AT(uint32, value_36, 104) & wide_5) <= 1.1 &&
                         AS_FLOAT(AT(uint32, value_36, 100) & wide_5) <= 1.1 && AS_FLOAT(AT(uint32, value_36, 96) & wide_5) <= 1.1 &&
                         AS_FLOAT(AT(uint32, value_36, 120) & wide_5) <= 2000.0 && AS_FLOAT(AT(uint32, value_36, 116) & wide_5) <= 2000.0 &&
                         AS_FLOAT(AT(uint32, value_36, 112) & wide_5) <= 2000.0 && AS_FLOAT(AT(uint32, value_36, 132) & wide_5) <= 2000.0 &&
                         AS_FLOAT(AT(uint32, value_36, 128) & wide_5) <= 2000.0 && AS_FLOAT(AT(uint32, value_36, 124) & wide_5) <= 2000.0 &&
                         AS_FLOAT(AT(uint32, value_36, 136) & wide_5) <= 10.0)) {
                    if (!realtime_marker_count)
                        goto LABEL_85;
                    value_37 = 0;
                    while (LOW8(clock_sample_table[value_37 + 67427]) != value_33) {
                        value_37 += 3;
                        if (3LL * (uint8)realtime_marker_count == value_37)
                            goto LABEL_85;
                    }
                    if ((int)(value_31 / 0x3E8 - HIGH32(clock_sample_table[value_37 + 67429])) > 0) {
                    LABEL_85:
                        pointer_6 = 0;
                        value_38 = 0;
                        dest[0] = 0;
                        while (1) {
                            pointer_7 = &clock_sample_table[644 * value_38 + 46817];
                            value_39 = *(uint8 *)pointer_7;
                            if (*(uint8 *)pointer_7 == value_33)
                                break;
                            pointer_8 = (int64 *)dest[0];
                            if (dest[0])
                                pointer_7 = (int64 *)dest[0];
                            if (!value_39)
                                pointer_8 = pointer_7;
                            ++value_38;
                            pointer_6 += 644;
                            dest[0] = pointer_8;
                            if (value_38 == 32) {
                                text_1 = (char *)dest[0];
                                if (!dest[0])
                                    goto LABEL_53;
                                text_2 = (char *)dest[0] + 24;
                                wide_27 = wide_5;
                                *(uint8 *)dest[0] = value_33;
                                *(uint64 *)&wide_29 = text_1 + 24;
                                memset(text_2, 0, 0x1408u);
                                pointer_9 = (int64 *)dest[0];
                                value_40 = 0;
                                *((uint64 *)dest[0] + 1) = 100000;
                                pointer_9[2] = 250000;
                                value_41 = pointer_1[4] + value_32 + 8;
                                LOW32(value_32) = 0;
                                goto LABEL_106;
                            }
                        }
                        value_42 = LOW32(clock_sample_table[644 * value_38 + 46820]);
                        value_41 = value_29 + value_32 + 8;
                        *(uint64 *)&wide_29 = &clock_sample_table[644 * value_38 + 46820];
                        value_40 = value_42;
                        value_43 = (int)value_42 <= 0;
                        pointer_10 = pointer_7;
                        if (value_43) {
                            wide_27 = wide_5;
                            LOW32(value_32) = 0;
                        LABEL_105:
                            pointer_9 = pointer_7;
                        LABEL_106:
                            *(uint64 *)&wide_28 = value_41;
                            value_154 = value_40;
                            value_46 = value_40 - value_32;
                            dest[0] = (void *)(uint32)value_32;
                            pointer_13 = &pointer_9[(uint32)value_32 + 4];
                            pointer_14 = &pointer_9[(uint32)value_32 + 5];
                            pointer_15 = pointer_9;
                            value_152 = value_46;
                            memmove(pointer_14, pointer_13, 8LL * value_46);
                            value_153 = 152 * (int64)dest[0];
                            memmove(&pointer_15[19 * (int64)dest[0] + 55], &pointer_15[19 * (int64)dest[0] + 36], 152 * value_152);
                            pointer_16 = (uint128 *)wide_28;
                            value_47 = 19 * (int64)dest[0];
                            value_45 = value_154;
                            pointer_15[(int64)dest[0] + 4] = value_31;
                            wide_14 = pointer_16[1];
                            wide_16 = pointer_16[3];
                            wide_15 = pointer_16[2];
                            wide_18 = pointer_16[5];
                            wide_17 = pointer_16[4];
                            wide_20 = pointer_16[7];
                            wide_19 = pointer_16[6];
                            *(uint128 *)&pointer_15[value_47 + 36] = *pointer_16;
                            *(uint128 *)&pointer_15[value_47 + 38] = wide_14;
                            *(uint128 *)&pointer_15[value_47 + 48] = wide_19;
                            *(uint128 *)&pointer_15[value_47 + 50] = wide_20;
                            *(uint128 *)&pointer_15[value_47 + 44] = wide_17;
                            *(uint128 *)&pointer_15[value_47 + 46] = wide_18;
                            *(uint128 *)&pointer_15[value_47 + 40] = wide_15;
                            *(uint128 *)&pointer_15[value_47 + 42] = wide_16;
                            wide_21 = *(uint128 *)((char *)pointer_16 + 136);
                            *(uint128 *)&pointer_15[value_47 + 51] = *(uint128 *)((char *)pointer_16 + 120);
                            *(uint128 *)&pointer_15[value_47 + 53] = wide_21;
                            goto LABEL_107;
                        }
                        value_32 = 0;
                        dest[0] = pointer_7 + 4;
                        while (*pointer_6 < value_31) {
                            ++value_32;
                            ++pointer_6;
                            if (value_40 == value_32) {
                                LOW32(value_32) = value_40;
                                goto LABEL_101;
                            }
                        }
                        if (*pointer_6 == value_31)
                            goto LABEL_108;
                    LABEL_101:
                        if ((uint32)value_40 != 32) {
                            wide_27 = wide_5;
                            goto LABEL_105;
                        }
                        if (!(uint32)value_32)
                            goto LABEL_108;
                        wide_27 = wide_5;
                        *((uint32 *)pointer_7 + 6) = 31;
                        pointer_11 = (int *)pointer_7;
                        *(uint64 *)&wide_28 = value_41;
                        memmove(dest[0], pointer_7 + 5, 0xF8u);
                        memmove(pointer_11 + 72, pointer_11 + 110, 0x1268u);
                        value_153 = (int)value_32 - 1LL;
                        value_154 = (int)value_153;
                        memmove((char *)dest[0] + 8 * (int)value_153 + 8, (char *)dest[0] + 8 * (int)value_153, 8LL * (32 - (int)value_32));
                        value_44 = 19 * value_154;
                        memmove(&pointer_11[38 * value_154 + 110], &pointer_11[38 * value_154 + 72], 152 * (pointer_11[6] - value_153));
                        pointer_12 = (int128 *)wide_28;
                        pointer_10[(int)value_153 + 4] = value_31;
                        wide_6 = *(int128 *)((char *)pointer_12 + 136);
                        *(uint128 *)&pointer_10[value_44 + 51] = *(int128 *)((char *)pointer_12 + 120);
                        *(uint128 *)&pointer_10[value_44 + 53] = wide_6;
                        wide_8 = pointer_12[1];
                        wide_7 = *pointer_12;
                        wide_10 = pointer_12[3];
                        wide_9 = pointer_12[2];
                        wide_12 = pointer_12[5];
                        wide_11 = pointer_12[4];
                        wide_13 = pointer_12[7];
                        *(uint128 *)&pointer_10[value_44 + 48] = pointer_12[6];
                        *(uint128 *)&pointer_10[value_44 + 50] = wide_13;
                        *(uint128 *)&pointer_10[value_44 + 44] = wide_11;
                        *(uint128 *)&pointer_10[value_44 + 46] = wide_12;
                        *(uint128 *)&pointer_10[value_44 + 40] = wide_9;
                        *(uint128 *)&pointer_10[value_44 + 42] = wide_10;
                        *(uint128 *)&pointer_10[value_44 + 36] = wide_7;
                        *(uint128 *)&pointer_10[value_44 + 38] = wide_8;
                        value_45 = *((uint32 *)pointer_10 + 6);
                        value_33 = *(uint8 *)pointer_10;
                    LABEL_107:
                        wide_5 = wide_27;
                        *(uint32 *)wide_29 = value_45 + 1;
                    LABEL_108:
                        current_realtime_marker_count = realtime_marker_count;
                        if (realtime_marker_count) {
                            current_realtime_marker_positions = &realtime_marker_positions;
                            value_48 = 0;
                            do {
                                if (*(uint8 *)current_realtime_marker_positions == value_33) {
                                    current_realtime_marker_count_2 = --current_realtime_marker_count;
                                    realtime_marker_count = current_realtime_marker_count;
                                    current_realtime_marker_positions[2] = clock_sample_table[3 * current_realtime_marker_count + 67429];
                                    *(uint128 *)current_realtime_marker_positions =
                                        *(uint128 *)&clock_sample_table[3 * current_realtime_marker_count + 67427];
                                    has_realtime_markers = 1;
                                } else {
                                    current_realtime_marker_count_2 = current_realtime_marker_count;
                                }
                                ++value_48;
                                current_realtime_marker_positions += 3;
                            } while (value_48 < current_realtime_marker_count_2);
                        }
                    }
                }
            }
        LABEL_53:
            value_2 = *((uint8 *)pointer_1 + 5);
            if (++value_28 >= value_2)
                return value_2;
        }
    case 4:
        pointer_17 = *(uint8 **)(arg_2 + 48);
        value_155 = 0;
        value_49 = *pointer_17;
        LOW32(value_2) = value_49 - 1;
        switch (*pointer_17) {
        case 1u:
            log_printf("rv: #%u joined", pointer_17[8]);
            LOW32(value_2) = pointer_17[8];
            if ((uint8)value_2 == (uint8)realtime_session_state)
                return value_2;
            value_50 = pointer_17[9];
            value_51 = (int64)(pointer_17 + 10);
            if (!(uint8)value_2)
                goto LABEL_120;
            value_52 = 64;
            pointer_18 = (int64 *)&online_protocol_data_417aa48;
            do {
                if (*((uint8 *)pointer_18 - 16) == (uint8)value_2) {
                    LOW8(value_2) = value_50;
                    goto LABEL_385;
                }
                pointer_18 += 5;
                --value_52;
            } while (value_52);
        LABEL_120:
            value_53 = 0;
            while (LOW8(clock_sample_table[value_53 + 46497])) {
                value_53 += 5;
                if (value_53 == 320)
                    return value_2;
            }
            clock_sample_table[value_53 + 46501] = 0;
            value_27 = value_50 < 0x18u;
            *(uint128 *)&clock_sample_table[value_53 + 46497] = 0u;
            *(uint128 *)&clock_sample_table[value_53 + 46499] = 0u;
            LOW8(clock_sample_table[value_53 + 46497]) = value_2;
            value_148 = value_50;
            value_149 = 24;
            LOW32(clock_sample_table[value_53 + 46498]) = value_1;
            if (value_27)
                value_149 = value_148;
            sanitize_player_name((int64)&clock_sample_table[value_53 + 46499], value_51, value_149);
            wide_26 = *(uint128 *)&clock_sample_table[value_53 + 46499];
            value_150 = LOW8(clock_sample_table[value_53 + 46497]);
            *(uint64 *)&s[16] = clock_sample_table[value_53 + 46501];
            *(uint128 *)s = wide_26;
            LOW32(value_2) = push_shared_ring_record(0x1LL, value_150, s, 24);
            return value_2;
        case 2u:
            value_104 = pointer_17[8];
            pointer_21 = 0;
            value_105 = 0;
            value_155 = value_104;
            while (LOW8(clock_sample_table[value_105 + 46817]) != value_104) {
                value_105 += 644;
                if (value_105 == 20608)
                    goto LABEL_333;
            }
            pointer_21 = &clock_sample_table[value_105 + 46817];
        LABEL_333:
            pointer_24 = 0;
            if (value_104) {
                value_138 = 0;
                while (LOW8(clock_sample_table[value_138 + 46497]) != value_104) {
                    value_138 += 5;
                    if (value_138 == 320)
                        goto LABEL_361;
                }
                pointer_24 = &clock_sample_table[value_138 + 46497];
            }
        LABEL_361:
            if (pointer_21)
                *(uint8 *)pointer_21 = 0;
            current_realtime_marker_count_5 = realtime_marker_count;
            if (realtime_marker_count) {
                current_realtime_marker_positions_3 = &realtime_marker_positions;
                value_144 = 0;
                do {
                    if (*(uint8 *)current_realtime_marker_positions_3 == value_104) {
                        current_realtime_marker_count_6 = --current_realtime_marker_count_5;
                        realtime_marker_count = current_realtime_marker_count_5;
                        current_realtime_marker_positions_3[2] = clock_sample_table[3 * current_realtime_marker_count_5 + 67429];
                        *(uint128 *)current_realtime_marker_positions_3 =
                            *(uint128 *)&clock_sample_table[3 * current_realtime_marker_count_5 + 67427];
                        has_realtime_markers = 1;
                    } else {
                        current_realtime_marker_count_6 = current_realtime_marker_count_5;
                    }
                    ++value_144;
                    current_realtime_marker_positions_3 += 3;
                } while (value_144 < current_realtime_marker_count_6);
            }
            drain_shared_ring(&realtime_event_ring_head, 21, match_record_type, &value_155, 0);
            drain_shared_ring(&realtime_event_ring_head, 10, match_record_type, &value_155, 0);
            log_printf("rv: #%u left", value_155);
            value_145 = value_155;
            if (pointer_24 && value_155 != (uint8)realtime_session_state) {
                pointer_24[4] = 0;
                *(uint128 *)pointer_24 = 0u;
                *((uint128 *)pointer_24 + 1) = 0u;
            }
            strcpy(s, "\b");
            s[2] = 2;
            s[3] = value_145;
            LOW32(value_2) = realtime_event_ring_positions;
            *(uint32 *)&s[4] = 0;
            if ((uint32)(HIGH32(realtime_event_ring_positions) + realtime_event_ring_head - realtime_event_ring_positions) <= 7)
                goto LABEL_373;
            value_146 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
            value_147 = (uint32)(realtime_event_ring_head - value_146);
            if ((uint32)value_147 >= 8)
                value_147 = 8;
            memcpy((char *)realtime_event_ring_data + value_146, s, value_147);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data, &s[value_147], (uint32)(8 - value_147));
            LOW32(realtime_event_ring_positions) = realtime_event_ring_positions + 8;
            ++LOW32(ymmword_3565FF0.m256_f32[2]);
            return value_2;
        case 3u:
            value_97 = pointer_17[8];
            value_98 = pointer_17[9];
            current_realtime_event_stage = realtime_event_stage;
            if (realtime_event_stage == 8) {
                memmove(&online_protocol_data_41b2472, &online_protocol_data_41b253b, 0x57Fu);
                current_realtime_event_stage = 7;
            }
            text_8 = (char *)(pointer_17 + 10);
            realtime_event_stage = current_realtime_event_stage + 1;
            text_9 = (char *)&clock_sample_table[74984] + 201 * current_realtime_event_stage + 2;
            if (value_97)
                LOW32(value_2) = snprintf(text_9, 0xC9u, "#%u: %.*s", value_97, value_98, text_8);
            else
                LOW32(value_2) = snprintf(text_9, 0xC9u, "%.*s", value_98, text_8);
            return value_2;
        case 6u:
            if (AS_DOUBLE(*((uint64 *)pointer_17 + 2) & 0x7FFFFFFFFFFFFFFFLL) > 100000.0)
                return value_2;
            if (AS_DOUBLE(*((uint64 *)pointer_17 + 3) & 0x7FFFFFFFFFFFFFFFLL) > 100000.0)
                return value_2;
            if (AS_DOUBLE(*((uint64 *)pointer_17 + 4) & 0x7FFFFFFFFFFFFFFFLL) > 100000.0)
                return value_2;
            if (AS_FLOAT(*((uint32 *)pointer_17 + 12) & 0x7FFFFFFF) > 100.0)
                return value_2;
            if (AS_FLOAT(*((uint32 *)pointer_17 + 11) & 0x7FFFFFFF) > 100.0)
                return value_2;
            value_2 = (uint64)(pointer_17 + 40);
            if (AS_FLOAT(*((uint32 *)pointer_17 + 10) & 0x7FFFFFFF) > 100.0)
                return value_2;
            pointer_23 = 0x1LL + 5;
            *(uint64 *)&s[16] = *((uint64 *)pointer_17 + 4);
            *(uint128 *)s = *((uint128 *)pointer_17 + 1);
            *(uint64 *)&s[24] = *(uint64 *)value_2;
            value_118 = 40;
            *(uint64 *)&s[32] = *((uint64 *)pointer_17 + 6);
        LABEL_315:
            LOW32(value_2) = push_shared_ring_record(pointer_23, pointer_17[8], s, value_118);
            return value_2;
        case 7u:
            LOW16(src[0]) = pointer_17[9];
            value_119 = *((uint16 *)pointer_17 + 5);
            ++*(uint64 *)&ymmword_41A4840.m256_f32[4];
            WORD1(src[0]) = value_119;
            *(uint64 *)&ymmword_41A4840.m256_f32[6] += *((uint16 *)pointer_17 + 5);
            LOW32(value_2) = log_printf("rv: hit by #%u for %u", pointer_17[8], *((uint16 *)pointer_17 + 5));
            if (LOW32(ymmword_3565FF0.m256_f32[7]) >= 0x40)
                goto LABEL_373;
            value_120 = pointer_17[8];
            *(uint16 *)s = 12;
            s[2] = 7;
            s[3] = value_120;
            LOW32(value_2) = realtime_event_ring_positions;
            *(uint32 *)&s[4] = 0;
            if ((uint32)(HIGH32(realtime_event_ring_positions) + realtime_event_ring_head - realtime_event_ring_positions) <= 0xF)
                goto LABEL_373;
            value_121 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
            value_122 = (uint32)(realtime_event_ring_head - value_121);
            if ((uint32)value_122 >= 8)
                value_122 = 8;
            memcpy((char *)realtime_event_ring_data + value_121, s, value_122);
            memcpy(realtime_event_ring_data, &s[value_122], (uint32)(8 - value_122));
            value_123 = ((uint32)realtime_event_ring_positions + 8) & (uint32)(realtime_event_ring_head - 1);
            value_124 = (uint32)(realtime_event_ring_head - value_123);
            if ((uint32)value_124 >= 4)
                value_124 = 4;
            memcpy((char *)realtime_event_ring_data + value_123, src, value_124);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data, (char *)src + value_124, (uint32)(4 - value_124));
            LOW32(realtime_event_ring_positions) = realtime_event_ring_positions + 16;
            ++LOW32(ymmword_3565FF0.m256_f32[7]);
            return value_2;
        case 9u:
            ++realtime_notification_count;
            *(uint32 *)s = *((uint16 *)pointer_17 + 4) % 0x5A0u;
            realtime_session_seconds = *(uint16 *)s;
            *(uint32 *)&s[4] = realtime_notification_count;
            LOW32(value_2) = push_shared_ring_record((char *)&loc_7 + 2, 0, s, 8);
            return value_2;
        case 0xAu:
            memset(s, 0, 0x204u);
            value_106 = 64;
            if (pointer_17[9] < 0x40u)
                value_106 = pointer_17[9];
            value_107 = value_106;
            s[0] = value_106;
            memcpy(&s[4], pointer_17 + 12, 8 * (uint32)value_106);
            value_108 = pointer_17[8];
            value_109 = (uint32)(8 * value_107 + 4);
            pointer_22 = &loc_7 + 3;
            goto LABEL_313;
        case 0xCu:
            if ((uint8)realtime_local_slot != pointer_17[8]) {
                LOW8(realtime_local_slot) = pointer_17[8];
                is_realtime_roster_changed = 1;
                realtime_pending_notice_count = 0;
                drain_shared_ring(&realtime_event_ring_head, 13, 0, 0, 0);
                if (realtime_player_count) {
                    push_shared_ring_record((char *)&loc_B + 1, (uint8)realtime_local_slot, 0, 0);
                    is_realtime_roster_changed = 0;
                }
            }
            value_110 = pointer_17[8];
            text_10 = "host is";
            text_11 = "no host";
            text_12 = "rv: ambient %s #%u";
            if ((uint8)value_110 == (uint8)realtime_session_state)
                text_10 = "host is us,";
            if (pointer_17[8])
                text_11 = text_10;
            goto LABEL_345;
        case 0xDu:
            if (!realtime_player_count)
                return value_2;
            current_realtime_local_slot = realtime_local_slot;
            if (!(uint8)realtime_local_slot || (uint8)realtime_local_slot == (uint8)realtime_session_state)
                return value_2;
            memset(s, 0, 0x204u);
            value_129 = 64;
            *(uint16 *)s = *((uint16 *)pointer_17 + 4);
            if (pointer_17[10] < 0x40u)
                value_129 = pointer_17[10];
            value_130 = value_129;
            s[2] = value_129;
            memcpy(&s[4], pointer_17 + 12, 8 * (uint32)value_129);
            ++online_protocol_long_41b2440;
            value_109 = (uint32)(8 * value_130 + 4);
            value_108 = current_realtime_local_slot;
            pointer_22 = &loc_B + 2;
        LABEL_313:
            LOW32(value_2) = push_shared_ring_record(pointer_22, value_108, s, value_109);
            return value_2;
        case 0xEu:
            if (!realtime_player_count)
                return value_2;
            LOW32(value_2) = (uint8)realtime_local_slot;
            if (!(uint8)realtime_local_slot || (uint8)realtime_local_slot != (uint8)realtime_session_state)
                return value_2;
            LOW16(src[0]) = *((uint16 *)pointer_17 + 4);
            LOW32(value_2) = pointer_17[10];
            WORD1(src[0]) = pointer_17[10];
            if (LOW32(ymmword_3566010.m256_f32[6]) >= 0x40)
                goto LABEL_373;
            LOW32(value_2) = realtime_event_ring_positions;
            *(uint64 *)s = 917516;
            if ((uint32)(HIGH32(realtime_event_ring_positions) + realtime_event_ring_head - realtime_event_ring_positions) <= 0xF)
                goto LABEL_373;
            value_125 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
            value_126 = (uint32)(realtime_event_ring_head - value_125);
            if ((uint32)value_126 >= 8)
                value_126 = 8;
            memcpy((char *)realtime_event_ring_data + value_125, s, value_126);
            memcpy(realtime_event_ring_data, &s[value_126], (uint32)(8 - value_126));
            value_127 = ((uint32)realtime_event_ring_positions + 8) & (uint32)(realtime_event_ring_head - 1);
            value_128 = (uint32)(realtime_event_ring_head - value_127);
            if ((uint32)value_128 >= 4)
                value_128 = 4;
            memcpy((char *)realtime_event_ring_data + value_127, src, value_128);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data, (char *)src + value_128, (uint32)(4 - value_128));
            LOW32(realtime_event_ring_positions) = realtime_event_ring_positions + 16;
            ++LOW32(ymmword_3566010.m256_f32[6]);
            return value_2;
        case 0xFu:
            value_2 = *((uint64 *)pointer_17 + 1);
            *(uint64 *)s = value_2;
            *(uint32 *)&s[8] = *((uint32 *)pointer_17 + 4);
            if (AS_FLOAT(*(uint32 *)&s[8] & 0x7FFFFFFF) <= 1.0)
                LOW32(value_2) = push_shared_ring_record((char *)&loc_B + 4, 0, s, 12);
            return value_2;
        case 0x10u:
            LOW16(src[0]) = *((uint16 *)pointer_17 + 5);
            *(uint32 *)((char *)src + 2) = *((uint32 *)pointer_17 + 3);
            BYTE6(src[0]) = pointer_17[16];
            LOW32(value_2) = pointer_17[17];
            HIGH8(src[0]) = pointer_17[17];
            if (LOW32(ymmword_3566030.m256_f32[0]) >= 0x100)
                goto LABEL_373;
            value_99 = pointer_17[8];
            *(uint16 *)s = 16;
            s[2] = 16;
            s[3] = value_99;
            LOW32(value_2) = realtime_event_ring_positions;
            *(uint32 *)&s[4] = 0;
            if ((uint32)(HIGH32(realtime_event_ring_positions) + realtime_event_ring_head - realtime_event_ring_positions) <= 0xF)
                goto LABEL_373;
            value_100 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
            value_101 = (uint32)(realtime_event_ring_head - value_100);
            if ((uint32)value_101 >= 8)
                value_101 = 8;
            memcpy((char *)realtime_event_ring_data + value_100, s, value_101);
            memcpy(realtime_event_ring_data, &s[value_101], (uint32)(8 - value_101));
            value_102 = ((uint32)realtime_event_ring_positions + 8) & (uint32)(realtime_event_ring_head - 1);
            value_103 = (uint32)(realtime_event_ring_head - value_102);
            if ((uint32)value_103 >= 8)
                value_103 = 8;
            memcpy((char *)realtime_event_ring_data + value_102, src, value_103);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data, (char *)src + value_103, (uint32)(8 - value_103));
            LOW32(realtime_event_ring_positions) = realtime_event_ring_positions + 16;
            ++LOW32(ymmword_3566030.m256_f32[0]);
            return value_2;
        case 0x11u:
            if (!realtime_player_count)
                return value_2;
            LOW32(value_2) = (uint8)realtime_local_slot;
            if (!(uint8)realtime_local_slot || (uint8)realtime_local_slot == (uint8)realtime_session_state)
                return value_2;
            *(uint32 *)&s[8] = 0;
            *(uint16 *)s = *((uint16 *)pointer_17 + 4);
            *(uint16 *)&s[2] = *((uint16 *)pointer_17 + 8);
            *(uint32 *)&s[4] = *((uint32 *)pointer_17 + 3);
            s[8] = pointer_17[18];
            if (LOW32(ymmword_3566030.m256_f32[1]) >= 0x100)
                goto LABEL_373;
            LOW16(src[0]) = 20;
            BYTE2(src[0]) = 17;
            BYTE3(src[0]) = realtime_local_slot;
            LOW32(value_2) = realtime_event_ring_positions;
            HIGH32(src[0]) = 0;
            if ((uint32)(HIGH32(realtime_event_ring_positions) + realtime_event_ring_head - realtime_event_ring_positions) <= 0x17)
                goto LABEL_373;
            value_92 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
            value_93 = (uint32)(realtime_event_ring_head - value_92);
            if ((uint32)value_93 >= 8)
                value_93 = 8;
            memcpy((char *)realtime_event_ring_data + value_92, src, value_93);
            memcpy(realtime_event_ring_data, (char *)src + value_93, (uint32)(8 - value_93));
            value_94 = ((uint32)realtime_event_ring_positions + 8) & (uint32)(realtime_event_ring_head - 1);
            value_95 = (uint32)(realtime_event_ring_head - value_94);
            if ((uint32)value_95 >= 0xC)
                value_95 = 12;
            memcpy((char *)realtime_event_ring_data + value_94, s, value_95);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data, &s[value_95], (uint32)(12 - value_95));
            LOW32(realtime_event_ring_positions) = realtime_event_ring_positions + 24;
            ++LOW32(ymmword_3566030.m256_f32[1]);
            return value_2;
        case 0x12u:
            LOW32(value_2) = pointer_17[9];
            LOW32(src[0]) = value_2;
            value_90 = pointer_17[8];
            if (!value_90)
                goto LABEL_351;
            value_91 = 0;
            while (LOW8(clock_sample_table[value_91 + 46497]) != value_90) {
                value_91 += 5;
                if (value_91 == 320)
                    goto LABEL_351;
            }
            BYTE4(clock_sample_table[value_91 + 46497]) = value_2;
            *(uint32 *)((char *)0x5AD14LL + (uint64)&clock_sample_table[value_91]) = value_1;
        LABEL_351:
            if (LOW32(ymmword_3566030.m256_f32[2]) >= 0x40 ||
                (value_139 = pointer_17[8], *(uint16 *)s = 12, s[2] = 18, s[3] = value_139, LOW32(value_2) = realtime_event_ring_positions,
                 *(uint32 *)&s[4] = 0,
                 (uint32)(HIGH32(realtime_event_ring_positions) + realtime_event_ring_head - realtime_event_ring_positions) <= 0xF)) {
            LABEL_373:
                ++realtime_dropped_event_count;
            } else {
                value_140 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
                value_141 = (uint32)(realtime_event_ring_head - value_140);
                if ((uint32)value_141 >= 8)
                    value_141 = 8;
                memcpy((char *)realtime_event_ring_data + value_140, s, value_141);
                memcpy(realtime_event_ring_data, &s[value_141], (uint32)(8 - value_141));
                value_142 = ((uint32)realtime_event_ring_positions + 8) & (uint32)(realtime_event_ring_head - 1);
                value_143 = (uint32)(realtime_event_ring_head - value_142);
                if ((uint32)value_143 >= 4)
                    value_143 = 4;
                memcpy((char *)realtime_event_ring_data + value_142, src, value_143);
                LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data, (char *)src + value_143, (uint32)(4 - value_143));
                LOW32(realtime_event_ring_positions) = realtime_event_ring_positions + 16;
                ++LOW32(ymmword_3566030.m256_f32[2]);
            }
            return value_2;
        case 0x13u:
            memset(&s[4], 0, 0x320u);
            value_111 = -56;
            *(uint16 *)s = *((uint16 *)pointer_17 + 5);
            if ((uint8) * ((uint32 *)pointer_17 + 3) < 0xC8u)
                value_111 = *((uint32 *)pointer_17 + 3);
            value_112 = value_111;
            *(uint16 *)&s[2] = value_111;
            memcpy(&s[4], pointer_17 + 16, 4 * (uint32)value_111);
            LOW32(value_2) = push_shared_ring_record((char *)0x10LL + 3, pointer_17[8], s, (uint32)(4 * value_112 + 4));
            return value_2;
        case 0x14u:
            if (AS_FLOAT(*((uint32 *)pointer_17 + 6) & 0x7FFFFFFF) > 100000.0)
                return value_2;
            if (AS_FLOAT(*((uint32 *)pointer_17 + 5) & 0x7FFFFFFF) > 100000.0)
                return value_2;
            value_2 = (uint64)(pointer_17 + 16);
            if (AS_FLOAT(*((uint32 *)pointer_17 + 4) & 0x7FFFFFFF) > 100000.0)
                return value_2;
            *(uint32 *)&s[16] = 0;
            *(uint32 *)s = *((uint32 *)pointer_17 + 3);
            *(uint64 *)&s[4] = *(uint64 *)value_2;
            *(uint32 *)&s[12] = *((uint32 *)pointer_17 + 6);
            LOW32(value_2) = pointer_17[28];
            s[16] = pointer_17[28];
            if (LOW32(ymmword_3566030.m256_f32[4]) >= 0x800)
                goto LABEL_373;
            value_113 = pointer_17[8];
            LOW16(src[0]) = 28;
            BYTE2(src[0]) = 20;
            BYTE3(src[0]) = value_113;
            LOW32(value_2) = realtime_event_ring_positions;
            HIGH32(src[0]) = 0;
            if ((uint32)(HIGH32(realtime_event_ring_positions) + realtime_event_ring_head - realtime_event_ring_positions) <= 0x1F)
                goto LABEL_373;
            value_114 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
            value_115 = (uint32)(realtime_event_ring_head - value_114);
            if ((uint32)value_115 >= 8)
                value_115 = 8;
            memcpy((char *)realtime_event_ring_data + value_114, src, value_115);
            memcpy(realtime_event_ring_data, (char *)src + value_115, (uint32)(8 - value_115));
            value_116 = ((uint32)realtime_event_ring_positions + 8) & (uint32)(realtime_event_ring_head - 1);
            value_117 = (uint32)(realtime_event_ring_head - value_116);
            if ((uint32)value_117 >= 0x14)
                value_117 = 20;
            memcpy((char *)realtime_event_ring_data + value_116, s, value_117);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data, &s[value_117], (uint32)(20 - value_117));
            LOW32(realtime_event_ring_positions) = realtime_event_ring_positions + 32;
            ++LOW32(ymmword_3566030.m256_f32[4]);
            return value_2;
        case 0x15u:
            value_131 = pointer_17[9];
            s[0] = value_131;
            value_132 = pointer_17[10];
            s[1] = value_132;
            *(uint16 *)&s[2] = 0;
            value_133 = pointer_17[8];
            if (value_133) {
                value_134 = 0;
                while (LOW8(clock_sample_table[value_134 + 46497]) != value_133) {
                    value_134 += 5;
                    if (value_134 == 320)
                        goto LABEL_378;
                }
                BYTE1(clock_sample_table[value_134 + 46497]) = value_131;
                *((uint8 *)0x5AD0ALL + (uint64)&clock_sample_table[value_134]) = value_132;
                BYTE3(clock_sample_table[value_134 + 46497]) = 1;
                value_133 = pointer_17[8];
            } else {
                value_133 = 0;
            }
        LABEL_378:
            LOW32(value_2) = push_shared_ring_record((char *)0x10LL + 5, value_133, s, 4);
            return value_2;
        case 0x16u:
            pointer_23 = 0x10LL + 6;
            value_118 = 16;
            *(uint64 *)s = AT(uint64, pointer_17, 12);
            *(uint32 *)&s[8] = *((uint32 *)pointer_17 + 5);
            s[12] = pointer_17[9];
            s[13] = pointer_17[10] != 0;
            *(uint16 *)&s[14] = 0;
            goto LABEL_315;
        case 0x17u:
            LOW32(value_2) = pointer_17[8];
            if (!(uint8)value_2)
                return value_2;
            value_88 = 64;
            for (j = (char *)&online_protocol_data_417aa48; *(j - 16) != (uint8)value_2; j += 40) {
                if (!--value_88)
                    return value_2;
            }
            if ((uint8)value_2 != (uint8)realtime_session_state) {
                memset(&s[3], 0, 65);
                s[0] = 2;
                s[1] = value_2;
                s[2] = pointer_17[9];
                snprintf(&s[4], 0x40u, "%s left", j);
                LOW32(value_2) = push_shared_ring_record(&loc_43, *((uint8 *)j - 16), s, 68);
            }
            return value_2;
        case 0x18u:
            value_96 = pointer_17[8];
            if (!value_96)
                return value_2;
            value_2 = 0;
            while (*((uint8 *)&clock_sample_table[46497] + value_2) != value_96) {
                value_2 += 40LL;
                if (value_2 == 2560)
                    return value_2;
            }
            if (value_96 != (uint8)realtime_session_state) {
                *(uint16 *)s = AT(uint16, pointer_17, 9);
                *(uint16 *)&s[2] = *((uint16 *)pointer_17 + 6);
                memcpy(&s[4], pointer_17 + 14, *(uint16 *)&s[2]);
                LOW32(value_2) = push_shared_ring_record((*(uint8 **)0x18LL), value_96, s, (uint32) * (uint16 *)&s[2] + 4);
                ++long_41a4828;
            }
            return value_2;
        case 0x1Au:
            value_135 = pointer_17[8];
            if (value_135 == (uint8)realtime_session_state)
                return value_2;
            LOW32(value_2) = pointer_17[9];
            if (!value_135)
                goto LABEL_326;
            current_realtime_player_table_3 = &realtime_player_table;
            value_136 = 0;
            break;
        case 0x1Bu:
            value_89 = pointer_17[8];
            text = "our body";
            text_4 = "nothing";
            text_5 = " and ";
            if ((value_89 & 1) == 0)
                text = &byte_a816a4;
            if ((pointer_17[8] & 3) != 0)
                text_4 = &byte_a816a4;
            text_6 = "the street";
            if ((pointer_17[8] & 3) != 3)
                text_5 = text_4;
            text_7 = "; the street is shared to 400 m";
            if ((value_89 & 2) == 0)
                text_6 = &byte_a816a4;
            if ((value_89 & 4) == 0)
                text_7 = "; the street is shared to 150 m";
            if (HIGH8(realtime_event_kind))
                text_7 = &byte_a816a4;
            log_printf("rv: the others need %s%s%s of us%s", text, text_5, text_6, text_7);
            LOW32(value_2) = pointer_17[8];
            LOW8(realtime_event_kind) = pointer_17[8];
            long_41b0410 = -1;
            *(uint64 *)&block_41a3e60 = -1;
            if (!HIGH8(realtime_event_kind)) {
                memset(s, 0, sizeof(s));
                s[0] = 25;
                s[8] = 32;
                LOW32(value_2) = queue_reliable_event(s);
                HIGH8(realtime_event_kind) = (uint32)value_2 == 0;
            }
            return value_2;
        default:
            LOW32(value_2) = log_printf("rv: event %u", value_49);
            return value_2;
        }
        while (*current_realtime_player_table_3 != value_135) {
            ++value_136;
            current_realtime_player_table_3 += 40;
            if (value_136 == 64) {
            LABEL_326:
                current_realtime_player_table_4 = &realtime_player_table;
                value_136 = 0;
                while (*current_realtime_player_table_4) {
                    ++value_136;
                    current_realtime_player_table_4 += 40;
                    if (value_136 == 64)
                        return value_2;
                }
                *((uint64 *)current_realtime_player_table_4 + 4) = 0;
                *(uint128 *)current_realtime_player_table_4 = 0u;
                *((uint128 *)current_realtime_player_table_4 + 1) = 0u;
                *current_realtime_player_table_4 = value_135;
                *((uint32 *)current_realtime_player_table_4 + 2) = value_1;
                break;
            }
        }
        value_51 = (int64)(pointer_17 + 10);
        pointer_18 = &clock_sample_table[5 * value_136 + 46499];
    LABEL_385:
        value_151 = 24;
        if ((uint8)value_2 < 0x18u)
            value_151 = value_2;
        LOW32(value_2) = sanitize_player_name(pointer_18, value_51, value_151);
        return value_2;
    case 5:
        if (realtime_player_count) {
            LOW32(value_2) = (uint8)realtime_local_slot;
            if ((uint8)realtime_local_slot) {
                if ((uint8)realtime_local_slot != (uint8)realtime_session_state) {
                    current_realtime_pending_notice_count = realtime_pending_notice_count;
                    if (realtime_pending_notice_count >= 24) {
                        memmove(&data_41a4888, &online_protocol_data_41a5058, 0xB3B0u);
                        --current_realtime_pending_notice_count;
                    }
                    realtime_pending_notice_count = current_realtime_pending_notice_count + 1;
                    value_20 = 250LL * current_realtime_pending_notice_count;
                    clock_sample_table[value_20 + 67947] = AT(uint64, arg_2, 16);
                    LOW16(clock_sample_table[value_20 + 67948]) = 0;
                    value_21 = AT(uint8, arg_2, 5);
                    if (value_21) {
                        pointer_3 = &clock_sample_table[value_20 + 67947];
                        value_22 = 56;
                        value_23 = 0;
                        value_24 = 0;
                        pointer_4 = &clock_sample_table[value_20 + 67949];
                        do {
                            value_25 = pointer_1[5];
                            if (AS_DOUBLE(*(uint64 *)(value_25 + value_22 - 48) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                                AS_DOUBLE(*(uint64 *)(value_25 + value_22 - 40) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                                AS_DOUBLE(*(uint64 *)(value_25 + value_22 - 32) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 20) & 0x7FFFFFFF) <= 16777216.0 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 24) & 0x7FFFFFFF) <= 16777216.0 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 12) & 0x7FFFFFFF) <= 1.1 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 16) & 0x7FFFFFFF) <= 1.1 &&
                                AS_FLOAT(AT(uint32, value_25, value_22) & 0x7FFFFFFF) <= 2000.0 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 4) & 0x7FFFFFFF) <= 2000.0 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 8) & 0x7FFFFFFF) <= 2000.0) {
                                pointer_5 = (int128 *)(value_25 + value_22 - 56);
                                value_26 = value_23++;
                                *((uint8 *)pointer_3 + 8) = value_23;
                                value_26 <<= 6;
                                wide_3 = pointer_5[1];
                                wide_2 = *pointer_5;
                                wide_4 = pointer_5[3];
                                *(uint128 *)((char *)pointer_4 + value_26 + 32) = pointer_5[2];
                                *(uint128 *)((char *)pointer_4 + value_26 + 48) = wide_4;
                                *(uint128 *)((char *)pointer_4 + value_26) = wide_2;
                                *(uint128 *)((char *)pointer_4 + value_26 + 16) = wide_3;
                                value_21 = *((uint8 *)pointer_1 + 5);
                            }
                            if (value_24 + 1 >= value_21)
                                break;
                            value_22 += 64;
                            value_27 = value_24++ < 0x1E;
                        } while (value_27);
                        value_2 = value_23;
                    } else {
                        value_2 = 0;
                    }
                    long_41b2430 += value_2;
                }
            }
        }
        return value_2;
    case 6:
        log_printf("rv: server closed the session or went silent", arg_2, (uint64)realtime_last_packet_at >> 3);
        LOW32(value_2) = queue_realtime_state_notice(0, 0);
        return value_2;
    case 7:
        value_55 = AT(uint16, arg_2, 72);
        value_56 = AT(uint8, arg_2, 4);
        value_2 = AT(uint64, arg_2, 16);
        pointer_19 = *(void **)(arg_2 + 64);
        current_realtime_player_table_dirty = &realtime_player_table_dirty;
        value_57 = 0;
        while (*current_realtime_player_table_dirty != value_56) {
            ++value_57;
            current_realtime_player_table_dirty += 5152;
            if (value_57 == 32) {
                LOW32(value_57) = 32;
                break;
            }
        }
        if (!value_56)
            return value_2;
        value_58 = *(uint64 *)ymmword_36C1970.m256_f32;
        if (value_56 == (char)realtime_session_state || (uint32)value_57 == 32 || (uint16)(value_55 - 1) >= 0x3C0u ||
            *(uint64 *)ymmword_36C1970.m256_f32 == 0)
            return value_2;
        value_59 = *((uint32 *)&clock_sample_table[67788] + (uint32)value_57 + 1);
        value_60 = value_59 + 1;
        value_61 = value_59 & 7;
        *((uint32 *)&clock_sample_table[67788] + (uint32)value_57 + 1) = value_60;
        value_62 = 4LL * (uint32)value_57;
        realtime_event_sequence_word = *(uint32 *)((char *)0x846E4LL + (uint64)&clock_sample_table[value_62] + 4 * (uint32)value_61);
        realtime_event_length = value_55;
        online_protocol_byte_4417066 = value_56;
        online_protocol_byte_4417067 = 0;
        online_protocol_long_4417068 = value_2;
        memcpy(&online_protocol_data_4417070, pointer_19, value_55);
        value_63 = 976LL * (uint32)(value_61 + 8 * value_57);
        value_64 = value_63 + value_58 + 166864;
        dest[0] = (void *)(value_63 + 166864);
        *(uint32 *)s = realtime_event_sequence_word | 1;
        value_65 = (realtime_event_sequence_word | 1) + 1;
        LOW32(src[0]) = value_65;
        if (!(uint32)is_realtime_box_write_allowed(value_64, 4u))
            goto LABEL_343;
        if (is_direct_memory_access_enabled)
            LOW32(value_2) = copy_game_memory_direct(value_64, s, 4u, 1);
        else
            LOW32(value_2) = write_game_memory((void *)pid, value_64, s, 4);
        if (!(uint32)value_2) {
            value_86 = value_63 + 166868;
            value_87 = value_86 + *(uint64 *)ymmword_36C1970.m256_f32;
            *(uint64 *)&wide_29 = (uint16)realtime_event_length + 12LL;
            if ((uint32)is_realtime_box_write_allowed(value_86 + *(uint64 *)ymmword_36C1970.m256_f32, wide_29)) {
                if (is_direct_memory_access_enabled)
                    LOW32(value_2) = copy_game_memory_direct(value_87, &realtime_event_length, wide_29, 1);
                else
                    LOW32(value_2) = write_game_memory((void *)pid, value_87, &realtime_event_length, wide_29);
                if (!(uint32)value_2) {
                    realtime_event_sequence_word = value_65;
                    text_13 = (char *)dest[0] + *(uint64 *)ymmword_36C1970.m256_f32;
                    if ((uint32)is_realtime_box_write_allowed((uint64)dest[0] + *(uint64 *)ymmword_36C1970.m256_f32, 4u)) {
                        if (is_direct_memory_access_enabled)
                            LOW32(value_2) = copy_game_memory_direct(text_13, src, 4u, 1);
                        else
                            LOW32(value_2) = write_game_memory((void *)pid, (uint32)text_13, src, 4);
                        if (!(uint32)value_2) {
                            value_2 = (uint64)0x846E4LL + (uint64)&clock_sample_table[value_62];
                            *(uint32 *)(value_2 + 4 * value_61) = realtime_event_sequence_word;
                            ++*((uint64 *)&online_client_block_41a4818 + 1);
                        }
                    } else {
                    LABEL_343:
                        LOW32(value_2) = HIGH32(realtime_box_sequence);
                        text_10 = (char *)(uint32)++HIGH32(realtime_box_sequence);
                        if (!(uint32)value_2) {
                            text_11 = (char *)dest[0];
                            text_12 = "rv: write refused 0x%lx +%u";
                            value_110 = 4;
                        LABEL_345:
                            LOW32(value_2) = log_printf(text_12, text_11, value_110, text_10);
                        }
                    }
                }
            } else {
                LOW32(value_2) = HIGH32(realtime_box_sequence);
                value_137 = (uint32)++HIGH32(realtime_box_sequence);
                if (!(uint32)value_2)
                    LOW32(value_2) = log_printf("rv: write refused 0x%lx +%u", value_86, wide_29, value_137);
            }
        }
        return value_2;
    case 8:
        if (!AT(uint8, arg_2, 5))
            return value_2;
        LOW32(wide_22) = 0x7FFFFFFF;
        DWORD1(wide_22) = 0x7FFFFFFF;
        DWORD2(wide_22) = 0x7FFFFFFF;
        HIGH32(wide_22) = 0x7FFFFFFF;
        value_54 = 0;
        break;
    default:
        return value_2;
    }
    do {
        value_75 = AT(uint64, arg_2, 56);
        wide_23 = *(uint32 *)(value_75 + 20 * value_54 + 16);
        if (AS_FLOAT(wide_23 & wide_22) <= 100000.0) {
            text_3 = (char *)(value_75 + 20 * value_54);
            wide_24 = *((uint32 *)text_3 + 3);
            if (AS_FLOAT(wide_24 & wide_22) <= 100000.0) {
                wide_25 = *((uint32 *)text_3 + 2);
                if (AS_FLOAT(wide_25 & wide_22) <= 100000.0) {
                    value_76 = *((uint32 *)text_3 + 1);
                    value_77 = text_3[1];
                    value_78 = *text_3;
                    value_79 = 0;
                    value_80 = value_77 & 3;
                    value_81 = AT(uint64, arg_2, 16) / 0x3E8uLL;
                    do {
                        if (LOW8(clock_sample_table[value_79 + 46817]) == value_78) {
                            pointer_20 = &clock_sample_table[value_79 + 46817];
                            if (!value_78)
                                goto LABEL_159;
                            goto LABEL_169;
                        }
                        value_79 += 644;
                    } while (value_79 != 20608);
                    pointer_20 = 0;
                    if (!value_78)
                        goto LABEL_159;
                LABEL_169:
                    value_82 = 0;
                    while (LOW8(clock_sample_table[value_82 + 46497]) != value_78) {
                        value_82 += 5;
                        if (value_82 == 320)
                            goto LABEL_159;
                    }
                    if (value_78 != (uint8)realtime_session_state &&
                        (!pointer_20 || !*((uint32 *)pointer_20 + 6) ||
                         (int)(value_81 - pointer_20[*((int *)pointer_20 + 6) + 3] / 0x3E8uLL) >= 0)) {
                        current_realtime_marker_count_3 = realtime_marker_count;
                        if (!realtime_marker_count)
                            goto LABEL_183;
                        value_83 = 0;
                        while (LOW8(clock_sample_table[value_83 + 67427]) != value_78) {
                            value_83 += 3;
                            if (3LL * (uint8)realtime_marker_count == value_83)
                                goto LABEL_183;
                        }
                        if ((int)value_81 - HIGH32(clock_sample_table[value_83 + 67429]) > 0) {
                        LABEL_183:
                            if (pointer_20) {
                                *(uint8 *)pointer_20 = 0;
                                strcpy(s, "\b");
                                s[2] = 68;
                                s[3] = value_78;
                                *(uint32 *)&s[4] = 0;
                                if ((uint32)(HIGH32(realtime_event_ring_positions) + realtime_event_ring_head -
                                             realtime_event_ring_positions) > 7) {
                                    value_84 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
                                    value_85 = (uint32)(realtime_event_ring_head - value_84);
                                    if ((uint32)value_85 >= 8)
                                        value_85 = 8;
                                    value_152 = value_85;
                                    *(uint128 *)dest = wide_22;
                                    wide_29 = wide_23;
                                    wide_27 = wide_24;
                                    wide_28 = wide_25;
                                    LOW8(value_154) = value_80;
                                    LOW32(value_153) = value_76;
                                    memcpy((char *)realtime_event_ring_data + value_84, s, value_85);
                                    memcpy(realtime_event_ring_data, &s[value_152], (uint32)(8 - value_152));
                                    value_76 = value_153;
                                    LOW32(wide_25) = wide_28;
                                    LOW32(wide_24) = wide_27;
                                    LOW32(wide_23) = wide_29;
                                    wide_22 = *(uint128 *)dest;
                                    LOW32(realtime_event_ring_positions) = realtime_event_ring_positions + 8;
                                    value_80 = value_154;
                                    ++LOW32(ymmword_35660F0.m256_f32[4]);
                                    current_realtime_marker_count_3 = realtime_marker_count;
                                } else {
                                    ++realtime_dropped_event_count;
                                }
                            }
                            current_realtime_marker_count_4 = current_realtime_marker_count_3;
                            if (!current_realtime_marker_count_3) {
                                LOW32(value_73) = 0;
                            LABEL_158:
                                value_74 = 3LL * (uint32)value_73;
                                LOW8(clock_sample_table[value_74 + 67427]) = value_78;
                                *((uint8 *)0x83B19LL + (uint64)&clock_sample_table[value_74]) = value_80;
                                WORD1(clock_sample_table[value_74 + 67427]) = 0;
                                HIGH32(clock_sample_table[value_74 + 67427]) = value_76;
                                LOW32(clock_sample_table[value_74 + 67428]) = wide_25;
                                HIGH32(clock_sample_table[value_74 + 67428]) = wide_24;
                                LOW32(clock_sample_table[value_74 + 67429]) = wide_23;
                                HIGH32(clock_sample_table[value_74 + 67429]) = value_81;
                                realtime_marker_count =
                                    ((uint32)value_73 == current_realtime_marker_count_4) + current_realtime_marker_count_4;
                                has_realtime_markers = 1;
                                goto LABEL_159;
                            }
                            current_realtime_marker_positions_2 = &realtime_marker_positions;
                            value_73 = 0;
                            while (*current_realtime_marker_positions_2 != value_78) {
                                ++value_73;
                                current_realtime_marker_positions_2 += 24;
                                if (current_realtime_marker_count_4 == value_73) {
                                    LOW32(value_73) = current_realtime_marker_count_4;
                                    break;
                                }
                            }
                            if ((uint32)value_73 <= 0x3F)
                                goto LABEL_158;
                        }
                    }
                }
            }
        }
    LABEL_159:
        value_2 = AT(uint8, arg_2, 5);
        ++value_54;
    } while (value_54 < value_2);
    return value_2;
}

// ============================================================================
//  Checking Received Data
// ============================================================================

// Copies a received name keeping only valid characters.
int64 sanitize_player_name(int64 arg_1, int64 arg_2, int arg_3) {
    int value_1, value_3, value_11, value_12;
    int64 value_2, result, value_13;
    char value_4;
    uint32 value_5, value_6, value_9;
    uint64 value_7, value_10;
    bool value_8;

    AT(uint64, arg_1, 16) = 0;
    *(uint128 *)arg_1 = 0u;
    if (arg_3 <= 0)
        return 0;
    value_1 = 0;
    value_2 = 0x400000014000011LL;
    value_3 = 0;
    while (1) {
        value_4 = *(uint8 *)(arg_2 + (uint32)value_3);
        if (!value_4)
            break;
        value_5 = 0;
        if (value_3 + 1 < arg_3)
            value_5 = *(uint8 *)(arg_2 + (uint32)value_3 + 1LL);
        if (value_4 < 0) {
            value_9 = 2;
            if ((uint8)(value_4 + 62) < 0x1Eu || (value_9 = 3, (value_4 & 0xF0) == 0xE0) ||
                (value_6 = 0, value_9 = 4, value_8 = 0, value_2 = 0x400000014000011LL, (uint8)(value_4 + 16) <= 4u)) {
                if ((int)(value_9 + value_3) <= arg_3) {
                    value_10 = 2;
                    do {
                        value_8 = *(uint8 *)(arg_2 + value_3 + value_10 - 1) < 0xC0;
                        if (*(char *)(arg_2 + value_3 + value_10 - 1) >= -64)
                            break;
                    } while (value_10++ < value_9);
                } else {
                    value_8 = 0;
                }
                value_6 = value_9;
            }
            if (value_4 == -32 && value_5 < 0xA0 || value_4 == -19 && value_5 > 0x9F || value_4 == -16 && value_5 < 0x90) {
            LABEL_31:
                value_6 = 1;
            LABEL_32:
                value_11 = value_1;
                goto LABEL_33;
            }
        } else {
            value_6 = 1;
            if ((uint8)(value_4 - 32) > 0x5Eu)
                goto LABEL_32;
            value_7 = (uint32)(uint8)value_4 - 34;
            if ((uint32)value_7 <= 0x3A) {
                if (_bittest64(&value_2, value_7))
                    goto LABEL_32;
            }
            if (value_4 == 126)
                goto LABEL_32;
            value_6 = 1;
            value_8 = value_4 != 32 || value_1 != 0;
        }
        if (value_4 == -12 && value_5 >= 0x90 || !value_8)
            goto LABEL_31;
        value_11 = value_6 + value_1;
        if ((int)(value_6 + value_1) > 23)
            goto LABEL_32;
        value_12 = arg_3;
        memcpy((void *)(arg_1 + value_1), (void *)(arg_2 + (uint32)value_3), value_6);
        value_2 = 0x400000014000011LL;
        arg_3 = value_12;
    LABEL_33:
        value_3 += value_6;
        value_1 = value_11;
        if (value_3 >= arg_3)
            goto LABEL_37;
    }
    value_11 = value_1;
LABEL_37:
    result = 0;
    if (value_11) {
        value_13 = value_11;
        while (*(uint8 *)(arg_1 + value_13 - 1) == 32) {
            *(uint8 *)(arg_1 + value_13-- - 1) = 0;
            if (!value_13)
                return result;
        }
        return (uint32)value_13;
    }
    return result;
}

// Copies received text into a fixed field, dropping bad characters.
int64 sanitize_chat_name(uint128 *pointer_1, int64 arg_1, int arg_2) {
    int value_1, value_2, value_4, value_14;
    uint32 value_3, value_7, value_8, value_10, value_13;
    char value_5;
    int64 value_6, value_12;
    bool value_9;
    uint64 value_11;
    char *text_1;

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
    if (arg_2 <= 0)
        return 0;
    value_1 = 0;
    value_2 = 0;
    value_3 = 0;
    value_14 = arg_2;
    while (1) {
        value_5 = AT(uint8, arg_1, value_2);
        if (!value_5)
            break;
        if ((int)value_3 > 99)
            goto LABEL_34;
        value_6 = value_2 + 1LL;
        value_7 = 0;
        if (value_2 + 1 < arg_2)
            value_7 = AT(uint8, arg_1, value_6);
        text_1 = (char *)(arg_1 + value_2);
        if (value_5 < 0) {
            value_10 = 2;
            if ((uint8)(value_5 + 62) < 0x1Eu || (value_10 = 3, (value_5 & 0xF0) == 0xE0) ||
                (value_8 = 0, value_10 = 4, value_9 = 0, (uint8)(value_5 + 16) <= 4u)) {
                if ((int)(value_10 + value_2) > arg_2) {
                    value_9 = 0;
                    value_8 = value_10;
                    goto LABEL_19;
                }
                value_11 = 2;
                do {
                    value_9 = text_1[value_11 - 1] < -64;
                    if (text_1[value_11 - 1] >= -64)
                        break;
                } while (value_11++ < value_10);
                arg_2 = value_14;
                value_8 = value_10;
                if (value_5 == -32) {
                LABEL_25:
                    if (value_7 < 0xA0)
                        goto LABEL_3;
                }
            } else {
            LABEL_19:
                if (value_5 == -32)
                    goto LABEL_25;
            }
            if (value_5 == -19 && value_7 > 0x9F || value_5 == -16 && value_7 < 0x90 || value_5 == -12 && value_7 > 0x8F)
                goto LABEL_3;
            goto LABEL_11;
        }
        value_8 = 1;
        value_9 = (uint8)(value_5 - 32) < 0x5Eu && (value_5 & 0x7D) != 60 && (value_5 != 32 || value_1 != 0);
    LABEL_11:
        value_4 = value_8 + value_1;
        if ((int)(value_8 + value_1) >= 160 && value_9) {
        LABEL_34:
            value_4 = value_1;
            if (!value_1)
                return value_3;
            goto LABEL_38;
        }
        if (value_9) {
            memcpy((char *)pointer_1 + value_1, text_1, value_8);
            arg_2 = value_14;
            ++value_3;
            LOW32(value_6) = value_8 + value_2;
            goto LABEL_4;
        }
    LABEL_3:
        value_4 = value_1;
    LABEL_4:
        value_1 = value_4;
        value_2 = value_6;
        if ((int)value_6 >= arg_2)
            goto LABEL_37;
    }
    value_4 = value_1;
LABEL_37:
    if (!value_4)
        return value_3;
LABEL_38:
    value_12 = value_4;
    value_13 = value_3 - value_4;
    while (*((uint8 *)pointer_1 + value_12 - 1) == 32) {
        --value_3;
        *((uint8 *)pointer_1 + --value_12) = 0;
        if (!value_12)
            return value_13;
    }
    return value_3;
}

// Checks that a record's length fits its type.
int64 is_menu_record_size_valid(uint16 *pointer_1, int arg_1) {
    int64 result;
    bool value_1;
    int value_2, value_5;
    uint16 value_3;
    uint32 value_4, value_6;

    LOW8(result) = 0;
    switch (*((uint8 *)pointer_1 + 2)) {
    case 1:
        value_1 = arg_1 == 1;
        value_2 = 24;
        goto LABEL_12;
    case 2:
    case 0xC:
    case 0x44:
        value_2 = 0;
        value_1 = arg_1 == 1;
        goto LABEL_12;
    case 6:
        LOW32(result) = 40;
        goto LABEL_14;
    case 7:
    case 0xA:
    case 0xD:
    case 0xE:
    case 0x13:
    case 0x18:
        LOW32(result) = 4;
        goto LABEL_14;
    case 8:
    case 9:
        value_1 = arg_1 == 1;
        value_2 = 8;
        goto LABEL_12;
    case 0xF:
        value_1 = arg_1 == 1;
        value_2 = 12;
        goto LABEL_12;
    case 0x10:
        LOW32(result) = 8;
        goto LABEL_14;
    case 0x11:
        LOW32(result) = 12;
        goto LABEL_14;
    case 0x12:
    case 0x15:
    case 0x40:
    case 0x41:
    case 0x42:
        value_1 = arg_1 == 1;
        value_2 = 4;
        goto LABEL_12;
    case 0x14:
        LOW32(result) = 20;
        goto LABEL_14;
    case 0x16:
        LOW32(result) = 16;
        goto LABEL_14;
    case 0x43:
        value_1 = arg_1 == 1;
        value_2 = 68;
    LABEL_12:
        LOW32(result) = 0xFFFF;
        if (value_1)
            LOW32(result) = value_2;
    LABEL_14:
        value_3 = *pointer_1;
        if ((uint32)result == 0xFFFF || (uint16)(*pointer_1 - 817) < 0xFCD7u)
            return 0;
        switch (*((uint8 *)pointer_1 + 2)) {
        case 0xA:
            value_4 = *((uint8 *)pointer_1 + 8);
            goto LABEL_24;
        case 0xB:
        case 0xC:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
            return (uint32)result + 8 == value_3;
        case 0xD:
            value_4 = *((uint8 *)pointer_1 + 10);
        LABEL_24:
            value_6 = 64;
            value_5 = 8;
            goto LABEL_25;
        case 0x13:
            value_4 = pointer_1[5];
            value_6 = 200;
            value_5 = 4;
            goto LABEL_25;
        case 0x18:
            value_4 = pointer_1[5];
            value_6 = 480;
            value_5 = 1;
            goto LABEL_25;
        default:
            if (*((uint8 *)pointer_1 + 2) != 64)
                return (uint32)result + 8 == value_3;
            value_4 = *((uint8 *)pointer_1 + 8);
            value_5 = 28;
            value_6 = 28;
        LABEL_25:
            LOW8(result) = (int)result + 8 <= (uint32)value_3 && value_4 <= value_6 && value_4 * value_5 + (uint32)result + 8 == value_3;
            break;
        }
        return (uint8)result;
    default:
        return (uint8)result;
    }
}

// ============================================================================
//  Built Again For Game 1.003.001
// ============================================================================

// Copies a received name keeping only valid characters.
int64 sanitize_player_name_c1a70(int64 arg_1, int64 arg_2, int arg_3) {
    int value_1, value_3, value_11, value_12;
    int64 value_2, result, value_13;
    char value_4;
    uint32 value_5, value_6, value_9;
    uint64 value_7, value_10;
    bool value_8;

    AT(uint64, arg_1, 16) = 0;
    *(uint128 *)arg_1 = 0u;
    if (arg_3 <= 0)
        return 0;
    value_1 = 0;
    value_2 = 0x400000014000011LL;
    value_3 = 0;
    while (1) {
        value_4 = *(uint8 *)(arg_2 + (uint32)value_3);
        if (!value_4)
            break;
        value_5 = 0;
        if (value_3 + 1 < arg_3)
            value_5 = *(uint8 *)(arg_2 + (uint32)value_3 + 1LL);
        if (value_4 < 0) {
            value_9 = 2;
            if ((uint8)(value_4 + 62) < 0x1Eu || (value_9 = 3, (value_4 & 0xF0) == 0xE0) ||
                (value_6 = 0, value_9 = 4, value_8 = 0, value_2 = 0x400000014000011LL, (uint8)(value_4 + 16) <= 4u)) {
                if ((int)(value_9 + value_3) <= arg_3) {
                    value_10 = 2;
                    do {
                        value_8 = *(uint8 *)(arg_2 + value_3 + value_10 - 1) < 0xC0;
                        if (*(char *)(arg_2 + value_3 + value_10 - 1) >= -64)
                            break;
                    } while (value_10++ < value_9);
                } else {
                    value_8 = 0;
                }
                value_6 = value_9;
            }
            if (value_4 == -32 && value_5 < 0xA0 || value_4 == -19 && value_5 > 0x9F || value_4 == -16 && value_5 < 0x90) {
            LABEL_31:
                value_6 = 1;
            LABEL_32:
                value_11 = value_1;
                goto LABEL_33;
            }
        } else {
            value_6 = 1;
            if ((uint8)(value_4 - 32) > 0x5Eu)
                goto LABEL_32;
            value_7 = (uint32)(uint8)value_4 - 34;
            if ((uint32)value_7 <= 0x3A) {
                if (_bittest64(&value_2, value_7))
                    goto LABEL_32;
            }
            if (value_4 == 126)
                goto LABEL_32;
            value_6 = 1;
            value_8 = value_4 != 32 || value_1 != 0;
        }
        if (value_4 == -12 && value_5 >= 0x90 || !value_8)
            goto LABEL_31;
        value_11 = value_6 + value_1;
        if ((int)(value_6 + value_1) > 23)
            goto LABEL_32;
        value_12 = arg_3;
        memcpy((void *)(arg_1 + value_1), (void *)(arg_2 + (uint32)value_3), value_6);
        value_2 = 0x400000014000011LL;
        arg_3 = value_12;
    LABEL_33:
        value_3 += value_6;
        value_1 = value_11;
        if (value_3 >= arg_3)
            goto LABEL_37;
    }
    value_11 = value_1;
LABEL_37:
    result = 0;
    if (value_11) {
        value_13 = value_11;
        while (*(uint8 *)(arg_1 + value_13 - 1) == 32) {
            *(uint8 *)(arg_1 + value_13-- - 1) = 0;
            if (!value_13)
                return result;
        }
        return (uint32)value_13;
    }
    return result;
}

extern Vec256 ymmword_4497840;
extern Vec256 ymmword_4497820;

// Reads the member list after a rejoin and matches the players.
char handle_rejoin_member_list_c21a0(int arg_1) {
    int value_1, value_2;
    uint32 value_3;
    int64 value_4, value_5, value_6, value_7, value_8;
    int128 wide_1, wide_2;
    char result;
    uint64 value_9;
    int64 *pointer_1;

    value_1 = arg_1 - 8;
    value_2 = arg_1 + 23;
    if (value_1 >= 0)
        value_2 = value_1;
    if (value_2 >> 5 != BYTE4(online_packet_header_v1003))
        return finish_session_rejoin_c2420(-13, 3);
    value_3 = (uint32)session_member_capacity_v1003 >> 5;
    if ((uint32)session_member_capacity_v1003 >> 5 >= BYTE4(online_packet_header_v1003))
        value_3 = BYTE4(online_packet_header_v1003);
    memcpy(&value_6, (char *)&online_packet_header_v1003 + 8, 32 * value_3);
    if (value_3) {
        value_4 = value_3;
        pointer_1 = &value_7;
        do {
            sanitize_player_name_c1a70(&wide_2, pointer_1, 24);
            wide_1 = wide_2;
            *(uint128 *)pointer_1 = wide_1;
            pointer_1 += 4;
            --value_4;
        } while (value_4);
    }
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0((void *)0x9200000020LL, (uint32)&value_8, 16, 0)) {
        LABEL_11:
            menu_arena_size_v1003 = 0;
            return finish_session_rejoin_c2420(-13, 3);
        }
    } else if ((uint32)read_game_memory_81670((void *)game_process_pid_v1003, 0x20u, &value_8, 16)) {
        goto LABEL_11;
    }
    menu_arena_start_address_v1003 = value_8;
    value_5 = 0;
    if (value_9 < 0x1000001)
        value_5 = value_9;
    menu_arena_size_v1003 = value_5;
    if (value_9 >= 0x1000001 || value_3 && (uint32)write_online_box_9ce80(6, session_member_list_address_v1003, &value_6, 32 * value_3))
        return finish_session_rejoin_c2420(-13, 3);
    LOW16(ymmword_4497840.m256_f32[1]) = value_3;
    HIGH16(ymmword_4497840.m256_f32[1]) = WORD1(online_packet_header_v1003);
    ++LOW32(ymmword_4497840.m256_f32[2]);
    result = session_phase_v1003;
    if (rejoin_deadline_at_v1003 != 0 && (uint8)session_phase_v1003 != 0) {
        session_phase_v1003 = 0;
        result = log_printf_7eef0("vi2gether: back in the session");
        BYTE2(ymmword_4497820.m256_f32[1]) &= ~0x20u;
        rejoin_deadline_at_v1003 = 0;
    } else if (LOW32(ymmword_4497820.m256_f32[4]) == 1) {
        result = session_phase_v1003 - 5;
        ymmword_4497820.m256_f32[4] = 0.0;
        if ((uint8)(session_phase_v1003 - 5) <= 0xFDu)
            session_descriptor_v1003 = 0u;
        session_phase_v1003 = 0;
    }
    return result;
}

// Applies the server's player list and session rules.
char handle_roster_packet_c2660(int arg_1, int64 arg_2) {
    int64 current_roster_packet_session_v1003, value_1, current_roster_update_stamp_v1003, value_2, current_roster_member_total_v1003_2,
        value_4, value_6, value_7, value_8, value_9, value_12, value_13, value_14, value_16;
    int64 value_19, value_20, current_roster_packet_session_v1003_2;
    uint16 current_roster_packet_sequence_v1003, value_3, current_roster_packet_sequence_v1003_2, current_roster_packet_sequence_v1003_3;
    char current_roster_packet_counts_v1003, value_18, current_roster_packet_counts_v1003_2;
    uint8 current_roster_member_total_v1003;
    int16 value_5;
    uint32 value_10;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_27, wide_28, wide_29, wide_30;
    int128 wide_31, wide_32, wide_33;
    uint64 value_11;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_10, vector_11, vector_12, vector_13, vector_14;
    Vec256 vector_6, vector_7, vector_8, vector_9;
    uint128 wide_25, wide_26;
    bool value_15;
    BOOL value_17;
    int current_session_member_count_v1003;
    int *pointer_1;
    uint16 *pointer_2;
    uint16 *pointer_3;

    current_roster_packet_session_v1003 = roster_packet_session_v1003;
    LOW32(value_1) = (arg_1 - 20) / 26;
    if ((uint32)value_1 == roster_packet_session_v1003) {
        if (HIGH32(online_session_status_v1003)) {
            LOW8(value_1) = online_session_status_v1003;
            if ((uint32)online_session_status_v1003 != 3) {
                if ((uint32)online_session_status_v1003) {
                    LOW8(value_1) = online_packet_header_v1003;
                    if (online_packet_header_v1003 == own_session_member_id_v1003) {
                        current_roster_packet_counts_v1003_2 = roster_packet_counts_v1003;
                        LOW8(value_1) = roster_packet_first_index_v1003 >= (uint8)roster_packet_counts_v1003;
                        if (roster_packet_first_index_v1003 < (uint8)roster_packet_counts_v1003 &&
                            (uint8)roster_packet_counts_v1003 < 0x41u && HIGH8(roster_packet_counts_v1003) < 0x41u) {
                            current_roster_packet_sequence_v1003 = roster_packet_sequence_v1003;
                            if (!has_roster_sequence_v1003 || (LOW8(value_1) = roster_packet_sequence_v1003 - last_roster_sequence_v1003,
                                                               (int16)(roster_packet_sequence_v1003 - last_roster_sequence_v1003) > 0)) {
                                LOW8(value_1) = ((int *)&session_member_table_v1003)[0];
                                current_roster_packet_sequence_v1003_3 = roster_packet_sequence_v1003;
                                current_roster_packet_session_v1003_2 = roster_packet_session_v1003;
                                if (((int *)&session_member_table_v1003)[0] ==
                                    JOIN32(roster_packet_counts_v1003, roster_packet_sequence_v1003)) {
                                    current_roster_update_stamp_v1003 = roster_update_stamp_v1003;
                                    if (_bittest64(&current_roster_update_stamp_v1003, roster_packet_first_index_v1003))
                                        return value_1;
                                } else {
                                    LOW8(value_1) =
                                        (int16)(roster_packet_sequence_v1003 - LOW16(((int *)&session_member_table_v1003)[0])) < 0;
                                    if (((uint8)value_1 & (BYTE2(((int *)&session_member_table_v1003)[0]) != 0)) != 0)
                                        return value_1;
                                    current_roster_update_stamp_v1003 = 0;
                                    memset(session_member_table_v1003, 0, 0x810u);
                                    current_roster_packet_sequence_v1003 = roster_packet_sequence_v1003;
                                    current_roster_packet_session_v1003 = roster_packet_session_v1003;
                                    LOW8(value_1) = roster_packet_counts_v1003;
                                    LOW16(((int *)&session_member_table_v1003)[0]) = roster_packet_sequence_v1003;
                                    HIGH16(((int *)&session_member_table_v1003)[0]) = roster_packet_counts_v1003;
                                    if (_bittest64(&current_roster_update_stamp_v1003, roster_packet_first_index_v1003))
                                        return value_1;
                                }
                                current_roster_packet_counts_v1003 = roster_packet_counts_v1003;
                                value_1 = 1LL << roster_packet_first_index_v1003;
                                if (current_roster_packet_session_v1003) {
                                    value_20 = 1LL << roster_packet_first_index_v1003;
                                    current_roster_member_total_v1003 = roster_member_total_v1003;
                                    value_2 = 0;
                                    current_session_member_count_v1003 = session_member_count_v1003;
                                    value_19 = 32LL * (uint32)session_member_count_v1003;
                                    do {
                                        LOW32(current_roster_member_total_v1003_2) = 0;
                                        value_3 = (uint8)online_receive_buffer_v1003[26 * value_2 + 28];
                                        if (current_roster_member_total_v1003) {
                                            pointer_1 = &((int *)&session_member_table_v1003)[8 * current_roster_member_total_v1003 - 4];
                                            current_roster_member_total_v1003_2 = current_roster_member_total_v1003;
                                            while (*(uint16 *)pointer_1 >= value_3) {
                                                pointer_1 -= 8;
                                                if (!--current_roster_member_total_v1003_2) {
                                                    LOW32(current_roster_member_total_v1003_2) = 0;
                                                    break;
                                                }
                                            }
                                        }
                                        if ((uint8)value_3 && current_roster_member_total_v1003 != 64 &&
                                            (current_roster_member_total_v1003 <= (int)current_roster_member_total_v1003_2 ||
                                             LOW16(((
                                                 int *)&session_member_table_v1003)[8 * (uint32)current_roster_member_total_v1003_2 + 4]) !=
                                                 value_3)) {
                                            value_4 = 8LL * (uint32)current_roster_member_total_v1003_2;
                                            memmove(&((int *)&session_member_table_v1003)[value_4 + 12],
                                                    &((int *)&session_member_table_v1003)[value_4 + 4],
                                                    32LL * (current_roster_member_total_v1003 - (int)current_roster_member_total_v1003_2));
                                            LOW8(roster_member_total_v1003) = current_roster_member_total_v1003 + 1;
                                            *(uint64 *)&((int *)&session_member_table_v1003)[value_4 + 4] = 0;
                                            LOW16(((int *)&session_member_table_v1003)[value_4 + 4]) = value_3;
                                            sanitize_player_name_c1a70((int64) & ((int *)&session_member_table_v1003)[value_4 + 6],
                                                                       (int64)&online_receive_buffer_v1003[26 * value_2 + 30], 24);
                                            value_5 = -1;
                                            if (current_session_member_count_v1003 <= 0) {
                                                current_roster_packet_sequence_v1003 = current_roster_packet_sequence_v1003_3;
                                                current_roster_packet_session_v1003 = current_roster_packet_session_v1003_2;
                                            } else {
                                                current_roster_packet_sequence_v1003 = current_roster_packet_sequence_v1003_3;
                                                current_roster_packet_session_v1003 = current_roster_packet_session_v1003_2;
                                                value_6 = 0;
                                                while (*(uint16 *)((char *)&session_member_slots_v1003 + value_6) != value_3) {
                                                    value_6 += 32;
                                                    if (value_19 == value_6)
                                                        goto LABEL_17;
                                                }
                                                value_5 = *(uint16 *)((char *)&session_member_slots_v1003 + value_6 + 2);
                                            }
                                        LABEL_17:
                                            current_roster_member_total_v1003 = roster_member_total_v1003;
                                            HIGH16(((int *)&session_member_table_v1003)[value_4 + 4]) = value_5;
                                        }
                                        ++value_2;
                                    } while (value_2 != current_roster_packet_session_v1003);
                                    current_roster_update_stamp_v1003 = roster_update_stamp_v1003;
                                    current_roster_packet_counts_v1003 = current_roster_packet_counts_v1003_2;
                                    value_1 = value_20;
                                }
                                value_7 = value_1 | current_roster_update_stamp_v1003;
                                LOW8(value_1) = -1;
                                roster_update_stamp_v1003 = value_7;
                                value_8 = ~(-1LL << current_roster_packet_counts_v1003);
                                if (current_roster_packet_counts_v1003_2 == 64)
                                    value_8 = -1;
                                if (value_7 == value_8) {
                                    if (!(uint8)roster_member_total_v1003)
                                        goto LABEL_58;
                                    if ((uint8)roster_member_total_v1003 < 4u) {
                                        value_9 = 0;
                                        value_10 = 0;
                                        goto LABEL_50;
                                    }
                                    if ((uint8)roster_member_total_v1003 >= 0x20u) {
                                        wide_1 = 0u;
                                        wide_2 = 0u;
                                        value_11 = 0;
                                        wide_3 = 0u;
                                        wide_4 = 0u;
                                        wide_5 = 0u;
                                        wide_6 = 0u;
                                        wide_7 = 0u;
                                        wide_8 = 0u;
                                        value_9 = (uint8)roster_member_total_v1003 & 0xE0;
                                        vector_1 = v_pbroadcastw((Vec128)own_roster_id_v1003);
                                        do {
                                            vector_2 = v_pinsrw(
                                                v_pinsrw(
                                                    v_pinsrw(
                                                        v_pinsrw(
                                                            v_pinsrw(
                                                                v_pinsrw(
                                                                    v_pinsrw((Vec128)(uint32)((
                                                                                 int *)&session_member_table_v1003)[value_11 / 4 + 4],
                                                                             (Vec128)LOW16(
                                                                                 ((int *)&session_member_table_v1003)[value_11 / 4 + 12]),
                                                                             1),
                                                                    (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 20]),
                                                                    2),
                                                                (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 28]), 3),
                                                            (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 36]), 4),
                                                        (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 44]), 5),
                                                    (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 52]), 6),
                                                (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 60]), 7);
                                            vector_3 = v_pinsrw(
                                                v_pinsrw(
                                                    v_pinsrw(
                                                        v_pinsrw(
                                                            v_pinsrw(
                                                                v_pinsrw(
                                                                    v_pinsrw((Vec128)(uint32)((
                                                                                 int *)&session_member_table_v1003)[value_11 / 4 + 68],
                                                                             (Vec128)LOW16(
                                                                                 ((int *)&session_member_table_v1003)[value_11 / 4 + 76]),
                                                                             1),
                                                                    (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 84]),
                                                                    2),
                                                                (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 92]), 3),
                                                            (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 100]), 4),
                                                        (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 108]), 5),
                                                    (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 116]), 6),
                                                (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 124]), 7);
                                            vector_4 = v_pinsrw(
                                                v_pinsrw(
                                                    v_pinsrw(
                                                        v_pinsrw(
                                                            v_pinsrw(
                                                                v_pinsrw(
                                                                    v_pinsrw((Vec128)(uint32)((
                                                                                 int *)&session_member_table_v1003)[value_11 / 4 + 132],
                                                                             (Vec128)LOW16(
                                                                                 ((int *)&session_member_table_v1003)[value_11 / 4 + 140]),
                                                                             1),
                                                                    (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 148]),
                                                                    2),
                                                                (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 156]), 3),
                                                            (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 164]), 4),
                                                        (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 172]), 5),
                                                    (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 180]), 6),
                                                (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 188]), 7);
                                            vector_5 = v_pinsrw(
                                                v_pinsrw(
                                                    v_pinsrw(
                                                        v_pinsrw(
                                                            v_pinsrw(
                                                                v_pinsrw(
                                                                    v_pinsrw((Vec128)(uint32)((
                                                                                 int *)&session_member_table_v1003)[value_11 / 4 + 196],
                                                                             (Vec128)LOW16(
                                                                                 ((int *)&session_member_table_v1003)[value_11 / 4 + 204]),
                                                                             1),
                                                                    (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 212]),
                                                                    2),
                                                                (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 220]), 3),
                                                            (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 228]), 4),
                                                        (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 236]), 5),
                                                    (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 244]), 6),
                                                (Vec128)LOW16(((int *)&session_member_table_v1003)[value_11 / 4 + 252]), 7);
                                            value_11 += 1024LL;
                                            vector_6 = v256_pmovzxwd(v_pcmpeqw(vector_2, vector_1));
                                            *(uint64 *)&wide_9 = vector_6.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_9 + 1) = vector_6.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_10 = vector_6.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_10 + 1) = vector_6.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_6.m256i_i8 = wide_9;
                                            *(uint128 *)&vector_6.m256i_u64[2] = wide_10;
                                            *(uint64 *)&wide_11 = wide_1 | wide_9;
                                            *((uint64 *)&wide_11 + 1) = *((uint64 *)&wide_1 + 1) | vector_6.m256i_i64[1];
                                            *(uint64 *)&wide_12 = wide_2 | wide_10;
                                            *((uint64 *)&wide_12 + 1) = *((uint64 *)&wide_2 + 1) | vector_6.m256i_i64[3];
                                            wide_1 = wide_11;
                                            wide_2 = wide_12;
                                            vector_7 = v256_pmovzxwd(v_pcmpeqw(vector_3, vector_1));
                                            *(uint64 *)&wide_13 = vector_7.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_13 + 1) = vector_7.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_14 = vector_7.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_14 + 1) = vector_7.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_7.m256i_i8 = wide_13;
                                            *(uint128 *)&vector_7.m256i_u64[2] = wide_14;
                                            *(uint64 *)&wide_15 = wide_3 | wide_13;
                                            *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_3 + 1) | vector_7.m256i_i64[1];
                                            *(uint64 *)&wide_16 = wide_4 | wide_14;
                                            *((uint64 *)&wide_16 + 1) = *((uint64 *)&wide_4 + 1) | vector_7.m256i_i64[3];
                                            wide_3 = wide_15;
                                            wide_4 = wide_16;
                                            vector_8 = v256_pmovzxwd(v_pcmpeqw(vector_4, vector_1));
                                            *(uint64 *)&wide_17 = vector_8.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_17 + 1) = vector_8.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_18 = vector_8.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_18 + 1) = vector_8.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_8.m256i_i8 = wide_17;
                                            *(uint128 *)&vector_8.m256i_u64[2] = wide_18;
                                            *(uint64 *)&wide_19 = wide_5 | wide_17;
                                            *((uint64 *)&wide_19 + 1) = *((uint64 *)&wide_5 + 1) | vector_8.m256i_i64[1];
                                            *(uint64 *)&wide_20 = wide_6 | wide_18;
                                            *((uint64 *)&wide_20 + 1) = *((uint64 *)&wide_6 + 1) | vector_8.m256i_i64[3];
                                            wide_5 = wide_19;
                                            wide_6 = wide_20;
                                            vector_9 = v256_pmovzxwd(v_pcmpeqw(vector_5, vector_1));
                                            *(uint64 *)&wide_21 = vector_9.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_21 + 1) = vector_9.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_22 = vector_9.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_22 + 1) = vector_9.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_9.m256i_i8 = wide_21;
                                            *(uint128 *)&vector_9.m256i_u64[2] = wide_22;
                                            *(uint64 *)&wide_23 = wide_7 | wide_21;
                                            *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_7 + 1) | vector_9.m256i_i64[1];
                                            *(uint64 *)&wide_24 = wide_8 | wide_22;
                                            *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_8 + 1) | vector_9.m256i_i64[3];
                                            wide_7 = wide_23;
                                            wide_8 = wide_24;
                                        } while ((uint8)roster_member_total_v1003 >> 5 << 10 != value_11);
                                        wide_25 = JOIN128(*((uint64 *)&wide_3 + 1), wide_15) | JOIN128(*((uint64 *)&wide_1 + 1), wide_11);
                                        wide_26 = JOIN128(*((uint64 *)&wide_4 + 1), wide_16) | JOIN128(*((uint64 *)&wide_2 + 1), wide_12);
                                        *(uint64 *)&wide_29 = wide_19 | wide_15 | wide_11;
                                        *((uint64 *)&wide_29 + 1) = *((uint64 *)&wide_5 + 1) | *((uint64 *)&wide_25 + 1);
                                        *(uint64 *)&wide_30 = wide_20 | wide_16 | wide_12;
                                        *((uint64 *)&wide_30 + 1) = *((uint64 *)&wide_6 + 1) | *((uint64 *)&wide_26 + 1);
                                        wide_27 = wide_29;
                                        wide_28 = wide_30;
                                        *(uint64 *)&wide_31 = wide_23 | wide_29;
                                        *((uint64 *)&wide_31 + 1) = *((uint64 *)&wide_7 + 1) | *((uint64 *)&wide_27 + 1);
                                        *(uint64 *)&wide_32 = wide_24 | wide_30;
                                        *((uint64 *)&wide_32 + 1) = *((uint64 *)&wide_8 + 1) | *((uint64 *)&wide_28 + 1);
                                        vector_10 =
                                            (Vec128)(wide_31 | wide_32 | *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(wide_31 | wide_32), 238)));
                                        value_10 = vector_10.m128i_i32[0] | v_pshufd(vector_10, 85).m128i_u32[0];
                                        if ((uint32)value_9 == (uint8)roster_member_total_v1003)
                                            goto LABEL_52;
                                        if ((roster_member_total_v1003 & 0x1C) == 0) {
                                        LABEL_50:
                                            pointer_3 =
                                                (uint16 *)((char *)&((int *)&session_member_table_v1003)[4] + (uint32)(32 * value_9));
                                            value_16 = (uint8)roster_member_total_v1003 - value_9;
                                            do {
                                                value_17 = *pointer_3 == own_roster_id_v1003;
                                                pointer_3 += 16;
                                                value_10 |= value_17;
                                                --value_16;
                                            } while (value_16);
                                            goto LABEL_52;
                                        }
                                    } else {
                                        value_9 = 0;
                                        value_10 = 0;
                                    }
                                    LOW32(wide_33) = 1;
                                    DWORD1(wide_33) = 1;
                                    DWORD2(wide_33) = 1;
                                    HIGH32(wide_33) = 1;
                                    value_12 = value_9;
                                    vector_11 = (Vec128)value_10;
                                    value_9 = (uint8)roster_member_total_v1003 & 0xFC;
                                    value_13 = (uint32)(32 * value_12);
                                    value_14 = value_12 - value_9;
                                    vector_12 = v_pbroadcastw((Vec128)own_roster_id_v1003);
                                    pointer_2 = (uint16 *)((char *)&((int *)&session_member_table_v1003)[28] + value_13);
                                    do {
                                        vector_13 = v_pinsrw(
                                            v_pinsrw(v_pinsrw((Vec128) * ((uint32 *)pointer_2 - 24), (Vec128) * (pointer_2 - 32), 1),
                                                     (Vec128) * (pointer_2 - 16), 2),
                                            (Vec128)*pointer_2, 3);
                                        pointer_2 += 64;
                                        value_15 = value_14 == -4;
                                        value_14 += 4;
                                        *(uint128 *)&vector_11 |=
                                            *(uint128 *)&PUT_DOWN(v_pmovzxwd(v_pcmpeqw(vector_13, vector_12))) & wide_33;
                                    } while (!value_15);
                                    vector_14 = (Vec128)(*(uint128 *)&vector_11 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_11, 238)));
                                    value_10 = vector_14.m128i_i32[0] | v_pshufd(vector_14, 85).m128i_u32[0];
                                    if ((uint32)value_9 != (uint8)roster_member_total_v1003)
                                        goto LABEL_50;
                                LABEL_52:
                                    if (value_10) {
                                        current_roster_packet_sequence_v1003_2 = current_roster_packet_sequence_v1003;
                                        memcpy(&session_member_slots_v1003, &online_protocol_data_50cbeb8, 0x800u);
                                        value_18 = data_4ef5c84;
                                        last_roster_sequence_v1003 = current_roster_packet_sequence_v1003_2;
                                        session_member_count_v1003 = (uint8)roster_member_total_v1003;
                                        data_4497c26 = data_4ef5c7e;
                                        has_roster_sequence_v1003 = 1;
                                        if (data_4ef5c84 >= 0x41u)
                                            value_18 = 0;
                                        LOW8(session_player_counts_v1003) = online_protocol_data_4ef5c83 & 1;
                                        BYTE1(session_player_counts_v1003) = value_18;
                                        HIGH8(session_player_counts_v1003) = online_protocol_data_4ef5c89;
                                        LOW8(session_voice_state_v1003) = online_protocol_data_4ef5c8a;
                                        HIGH8(session_voice_state_v1003) = online_protocol_data_4ef5c85 & 0x3F;
                                        online_next_keepalive_at_v1003 = arg_2;
                                        LOW8(value_1) =
                                            log_printf_7eef0("vi2gether: roster v%u: %d/%u players, host m%u epoch %u, %s %u, rules %u");
                                        if ((uint32)online_session_status_v1003 == 1) {
                                            LOW32(online_session_status_v1003) = 2;
                                            LOW8(value_1) = finish_session_rejoin_c2420(0, 0);
                                        }
                                        return value_1;
                                    }
                                LABEL_58:
                                    LOW8(value_1) = leave_online_session_c1010("not in the roster any more", 11, arg_2);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return value_1;
}

extern Vec256 ymmword_4F4EFD2;
extern Vec256 ymmword_4F4EFF2;
extern Vec256 ymmword_4F4A178;
extern Vec256 ymmword_4EF6394;
extern Vec256 ymmword_4F4F052;
extern Vec256 ymmword_4F4EFB2;

// Parses an incoming realtime sync packet with poses, events and entities.
void handle_realtime_packet_c2dd0(uint32 arg_1, int64 arg_2) {
    double amount_1, amount_2, amount_3, amount_4, amount_5, amount_7, amount_10, amount_11;
    Vec128 vector_1, vector_2, vector_9, vector_20, vector_25, vector_26, vector_27, vector_28, vector_29, vector_30;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_31, wide_32, wide_33, wide_34, wide_35, wide_36, wide_37, wide_38, wide_39, wide_40, wide_41, wide_42, wide_43, wide_44;
    int128 wide_45, wide_46, wide_47, wide_48, wide_49, wide_50, wide_51, wide_52, wide_53, wide_54, wide_55, wide_56, wide_57, wide_58;
    int128 wide_59, wide_60, wide_61, wide_64, wide_65, wide_66, wide_67, wide_68, wide_69, wide_70, wide_71, wide_72, wide_73, wide_74;
    int128 wide_75, wide_76, wide_77, wide_78, wide_79, wide_80, wide_81, wide_82, wide_83, wide_84, current_realtime_peer_record_v1003_4,
        wide_85, wide_86, wide_87;
    int128 wide_88, wide_89, wide_90, wide_91, wide_92;
    char current_realtime_room_mode_v1003, value_11, value_12, value_14, value_15, value_40, value_44, value_60, value_83, value_119,
        value_129, value_138;
    int64 value_1, value_2, value_4, value_16, value_17, value_23, value_30, value_32, value_33, value_34, value_35, value_36, value_41,
        value_42;
    int64 value_43, value_45, value_46, value_47, current_realtime_peer_record_v1003, value_50, value_56, value_57, value_64, value_65,
        current_realtime_send_context_v1003, value_69, value_70, value_72;
    int64 value_73, value_74, value_76, value_77, reliable_queue_free_count_v1003_2, value_90, value_91, value_92, value_93, value_95,
        value_96, reliable_queue_free_count_v1003_3, value_105, value_106;
    int64 value_109, value_110, value_112, value_113, value_114, value_115, value_117, value_122, value_128, value_130, value_137,
        value_144, value_145, value_149;
    int64 value_150, value_155, value_156;
    uint64 value_3, value_5, value_7, value_9, value_19, value_26, value_28, value_29, value_31, value_37, value_39, value_48, value_51,
        value_52;
    uint64 value_53, value_54, value_55, value_59, value_61, value_62, value_63, i, value_80, value_82, value_103, value_116, value_118,
        value_126;
    uint64 value_132, value_133, value_139, value_142, current_realtime_peer_record_v1003_3, value_148, value_151, value_153, value_154,
        value_157, value_160;
    int16 value_6, value_13, value_79, value_81, value_98, current_realtime_last_sequence_v1003, value_104, value_121, value_134, value_143;
    bool value_8, value_25;
    int value_10, value_18, value_22, value_24, value_27, value_38, value_49, value_66, value_68, value_71, realtime_packet, value_85,
        value_88, value_89;
    int realtime_acknowledge_base_v1003_2, value_107, value_108, value_123, value_127, value_131, value_136, value_140, value_147,
        realtime_acknowledge_bits_v1003_2, value_158, value_161;
    uint8 value_20, value_21, current_reliable_queue_head_v1003, value_84, value_87, current_reliable_queue_head_v1003_2, value_120,
        value_135, current_realtime_peer_record_v1003_2, value_146, value_152;
    uint32 value_58, value_86, value_100, value_101, value_102, value_111, value_124, value_159;
    uint32 value_75, value_94, value_125;
    Vec128 vector_3, vector_7, vector_10, vector_11, vector_12, vector_13, vector_14, vector_18, vector_21, vector_22, vector_23, vector_24;
    Vec256 vector_4, vector_5, vector_6, vector_8, vector_15, vector_16, vector_17, vector_19;
    uint128 wide_29, wide_30, wide_62, wide_63;
    BOOL value_78, value_97;
    uint16 value_99;
    float amount_6, amount_8, amount_9;
    int16 *pointer_1;
    int16 *pointer_2;
    int64 *pointer_3;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    int *pointer_4;
    int64 *pointer_5;
    int *pointer_6;
    char *text_5;
    uint32 *pointer_7;
    uint32 *pointer_8;
    char *text_6;
    uint8 *pointer_9;
    char *text_7;
    uint8 *pointer_10;
    char *text_8;
    uint8 *pointer_11;
    uint32 *pointer_12;
    uint32 *pointer_13;
    uint32 *pointer_14;
    uint32 *pointer_15;
    uint32 *pointer_16;
    uint64 *pointer_17;
    char *text_9;
    char *text_10;
    void (*value_67)(int64, int128 *, double);
    int128 *pointer_18;
    char *text_11;
    char *text_12;
    char *text_13;
    int128 *pointer_19;
    int128 *pointer_20;
    char *text_14;
    char *text_15;
    char *text_16;
    uint16 *pointer_21;
    uint16 *pointer_22;
    float *pointer_23;
    char *text_17;
    int16 *pointer_24;
    uint8 *pointer_25;
    uint8 *pointer_26;
    int16 *pointer_27;
    char *text_18;
    char *text_19;
    char *text_20;
    uint8 *pointer_28;
    int16 *pointer_29;
    int *pointer_30;
    uint32 *pointer_31;
    uint128 *pointer_32;
    void (*value_141)(int64, int128 *);
    uint64 *pointer_33;
    int128 *pointer_34;
    int16 *pointer_35;

    // Never set in the original either: leftovers of the registers.
    memset_zero(vector_2);
    if (!arg_1 || !LOW32(clock_sample_table_v1003[0]))
        return;
    memset(&online_protocol_int_4f4d610, 0, 0x3498u);
    wide_89 = 0u;
    if (arg_1 > 0x494) {
    LABEL_12:
        ++*(uint64 *)realtime_stats_v1003;
        return;
    }
    if (arg_1 < 4)
        goto LABEL_5;
    if ((uint32)online_packet_header_v1003 != 810964562)
        goto LABEL_12;
    if (arg_1 < 6)
        goto LABEL_5;
    if (WORD2(online_packet_header_v1003))
        goto LABEL_12;
    if (arg_1 == 6) {
    LABEL_5:
        realtime_room_mode_v1003 = 0;
    LABEL_6:
        online_protocol_int_4f4d610 = 0;
        LOW16(realtime_receive_gap_v1003) = 0;
        goto LABEL_7;
    }
    current_realtime_room_mode_v1003 = BYTE6(online_packet_header_v1003);
    realtime_room_mode_v1003 = BYTE6(online_packet_header_v1003);
    if (arg_1 == 7) {
        online_protocol_int_4f4d610 = 0;
    LABEL_17:
        realtime_receive_gap_v1003 = 0;
        goto LABEL_8;
    }
    if (arg_1 < 0xC)
        goto LABEL_6;
    online_protocol_int_4f4d610 = DWORD2(online_packet_header_v1003);
    if (arg_1 < 0xE)
        goto LABEL_17;
    LOW16(realtime_receive_gap_v1003) = WORD6(online_packet_header_v1003);
    if (arg_1 < 0x10) {
    LABEL_7:
        HIGH16(realtime_receive_gap_v1003) = 0;
    LABEL_8:
        realtime_room_number_v1003 = 0;
        goto LABEL_12;
    }
    HIGH16(realtime_receive_gap_v1003) = HIGH16(online_packet_header_v1003);
    if (arg_1 <= 0x13)
        goto LABEL_8;
    *(uint64 *)&wide_88 = (char *)&server_packet_body_v1003 + 4;
    *((uint64 *)&wide_88 + 1) = arg_1 - 20LL;
    realtime_room_number_v1003 = server_packet_body_v1003;
    if ((BYTE7(online_packet_header_v1003) & 1) == 0)
        goto LABEL_23;
    if (arg_1 == 20)
        goto LABEL_12;
    *(uint64 *)&wide_88 = (char *)&server_packet_body_v1003 + 5;
    *((uint64 *)&wide_88 + 1) = arg_1 - 21LL;
    pointer_35 = (int16 *)BYTE4(server_packet_body_v1003);
    if ((uint8)(BYTE4(server_packet_body_v1003) - 9) < 0xF8u)
        goto LABEL_12;
    pointer_1 = 0;
    value_160 = (uint64)&online_protocol_data_4f4d640;
    while (2) {
        if ((uint32)wide_89 || (value_4 = *((uint64 *)&wide_88 + 1), *((uint64 *)&wide_88 + 1) < 2u)) {
            *((uint16 *)&clock_sample_table_v1003[44665] + (uint64)pointer_1 + 3) = 0;
            goto LABEL_12;
        }
        pointer_2 = (int16 *)wide_88;
        *(uint64 *)&wide_88 = wide_88 + 2;
        value_5 = *((uint64 *)&wide_88 + 1) - 2LL;
        *((uint64 *)&wide_88 + 1) -= 2LL;
        if (pointer_2)
            value_6 = *pointer_2;
        else
            value_6 = 0;
        *((uint16 *)&clock_sample_table_v1003[44665] + (uint64)pointer_1 + 3) = value_6;
        if (value_5 < 2)
            goto LABEL_12;
        *(uint64 *)&wide_88 = pointer_2 + 2;
        *((uint64 *)&wide_88 + 1) = value_4 - 4;
        value_7 = (uint16)pointer_2[1];
        value_8 = value_4 - 4 < value_7;
        value_9 = value_4 - 4 - value_7;
        if (value_8)
            goto LABEL_12;
        *(uint64 *)&wide_88 = (char *)pointer_2 + value_7 + 4;
        *((uint64 *)&wide_88 + 1) = value_9;
        pointer_3 = &clock_sample_table_v1003[102 * (uint64)pointer_1 + 44668];
        wide_80 = 0u;
        memset(pointer_3, 0, 0x330u);
        if (!value_7) {
            *(uint8 *)pointer_3 = 0;
        LABEL_265:
            *(uint64 *)&wide_80 = 0xFFFFFFFFLL;
        LABEL_268:
            *((uint64 *)&wide_80 + 1) = 0;
            goto LABEL_269;
        }
        *(uint64 *)&wide_79 = (char *)pointer_2 + 5;
        *((uint64 *)&wide_79 + 1) = value_7 - 1;
        value_10 = *((uint8 *)pointer_2 + 4);
        *(uint8 *)pointer_3 = value_10;
        switch (value_10) {
        case 1:
        case 26:
            if (value_7 == 1) {
                wide_80 = 0xFFFFFFFF;
                value_11 = 0;
            } else {
                *(uint64 *)&wide_79 = pointer_2 + 3;
                *((uint64 *)&wide_79 + 1) = value_7 - 2;
                value_11 = *((uint8 *)pointer_2 + 5);
            }
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = value_11;
            text_1 = (char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 1;
            text_2 = (char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 2;
            value_16 = 24;
            goto LABEL_135;
        case 2:
        case 4:
        case 12:
        case 25:
        case 27:
            if (value_7 == 1)
                goto LABEL_55;
            *(uint64 *)&wide_79 = pointer_2 + 3;
            *((uint64 *)&wide_79 + 1) = value_7 - 2;
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            goto LABEL_220;
        case 3:
            if (value_7 == 1) {
                wide_80 = 0xFFFFFFFF;
                value_15 = 0;
            } else {
                *(uint64 *)&wide_79 = pointer_2 + 3;
                *((uint64 *)&wide_79 + 1) = value_7 - 2;
                value_15 = *((uint8 *)pointer_2 + 5);
            }
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = value_15;
            text_1 = (char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 1;
            text_2 = (char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 2;
            value_16 = 200;
        LABEL_135:
            decode_packet_string_cc550(&wide_79, value_16, text_1, text_2);
            goto LABEL_220;
        case 5:
            goto LABEL_220;
        case 6:
            if (value_7 == 1) {
                wide_80 = 0xFFFFFFFF;
                value_12 = 0;
            } else {
                *(uint64 *)&wide_79 = pointer_2 + 3;
                *((uint64 *)&wide_79 + 1) = value_7 - 2;
                value_12 = *((uint8 *)pointer_2 + 5);
            }
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = value_12;
            decode_packet_value_group_cc750(&wide_79, &clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]);
            if ((uint32)wide_80)
                goto LABEL_122;
            value_17 = *((uint64 *)&wide_79 + 1);
            if (*((uint64 *)&wide_79 + 1) <= 3u) {
                wide_80 = 0xFFFFFFFF;
            LABEL_122:
                LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44673]) = 0;
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44673]) = 0;
            LABEL_123:
                LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44674]) = 0;
            LABEL_124:
                value_18 = 0;
                goto LABEL_125;
            }
            pointer_6 = (int *)wide_79;
            *(uint64 *)&wide_79 = wide_79 + 4;
            value_26 = *((uint64 *)&wide_79 + 1) - 4LL;
            *((uint64 *)&wide_79 + 1) -= 4LL;
            if (pointer_6)
                value_27 = *pointer_6;
            else
                value_27 = 0;
            LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44673]) = value_27;
            if (value_26 <= 3) {
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44673]) = 0;
            LABEL_205:
                wide_80 = 0xFFFFFFFF;
                goto LABEL_123;
            }
            *(uint64 *)&wide_79 = pointer_6 + 2;
            *((uint64 *)&wide_79 + 1) = value_17 - 8;
            HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44673]) = pointer_6[1];
            if ((uint64)(value_17 - 8) <= 3)
                goto LABEL_205;
            *((uint64 *)&wide_79 + 1) = value_17 - 12;
            LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44674]) = pointer_6[2];
            if ((uint64)(value_17 - 12) <= 3) {
                wide_80 = 0xFFFFFFFF;
                goto LABEL_124;
            }
            *(uint64 *)&wide_79 = pointer_6 + 4;
            *((uint64 *)&wide_79 + 1) = value_17 - 16;
            value_18 = pointer_6[3];
        LABEL_125:
            HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44674]) = value_18;
            goto LABEL_220;
        case 7:
            if (value_7 == 1) {
                LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            } else {
                *(uint64 *)&wide_79 = pointer_2 + 3;
                *((uint64 *)&wide_79 + 1) = value_7 - 2;
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
                if (value_7 != 2) {
                    *(uint64 *)&wide_79 = (char *)pointer_2 + 7;
                    *((uint64 *)&wide_79 + 1) = value_7 - 3;
                    BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 6);
                    if ((uint16)value_7 <= 4u)
                        goto LABEL_173;
                    *(uint64 *)&wide_79 = (char *)pointer_2 + 9;
                    *((uint64 *)&wide_79 + 1) = value_7 - 5;
                    WORD1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *(int16 *)((char *)pointer_2 + 7);
                    goto LABEL_220;
                }
                BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            }
        LABEL_173:
            wide_80 = 0xFFFFFFFF;
            WORD1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            goto LABEL_220;
        case 8:
            if ((uint16)value_7 <= 4u) {
                LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_106:
                wide_80 = 0xFFFFFFFF;
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_79 = (char *)pointer_2 + 9;
            *((uint64 *)&wide_79 + 1) = value_7 - 5;
            LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *(uint32 *)((char *)pointer_2 + 5);
            if ((uint16)value_7 <= 8u)
                goto LABEL_106;
            *(uint64 *)&wide_79 = (char *)pointer_2 + 13;
            *((uint64 *)&wide_79 + 1) = value_7 - 9;
            HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *(uint32 *)((char *)pointer_2 + 9);
            goto LABEL_220;
        case 9:
            if ((uint16)value_7 > 2u) {
                *(uint64 *)&wide_79 = (char *)pointer_2 + 7;
                *((uint64 *)&wide_79 + 1) = value_7 - 3;
                LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *(int16 *)((char *)pointer_2 + 5);
            } else {
                wide_80 = 0xFFFFFFFF;
                LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            }
            goto LABEL_220;
        case 10:
            if (value_7 == 1) {
                wide_80 = 0xFFFFFFFF;
                value_14 = 0;
            } else {
                *(uint64 *)&wide_79 = pointer_2 + 3;
                *((uint64 *)&wide_79 + 1) = value_7 - 2;
                value_14 = *((uint8 *)pointer_2 + 5);
            }
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = value_14;
            text_3 = (char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 4;
            text_4 = (char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 1;
            goto LABEL_129;
        case 11:
            if (value_7 == 1) {
            LABEL_55:
                wide_80 = 0xFFFFFFFF;
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            } else {
                *(uint64 *)&wide_79 = pointer_2 + 3;
                *((uint64 *)&wide_79 + 1) = value_7 - 2;
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5) != 0;
            }
            goto LABEL_220;
        case 13:
            if ((uint16)value_7 > 2u) {
                *(uint64 *)&wide_79 = (char *)pointer_2 + 7;
                *((uint64 *)&wide_79 + 1) = value_7 - 3;
                value_13 = *(int16 *)((char *)pointer_2 + 5);
            } else {
                wide_80 = 0xFFFFFFFF;
                value_13 = 0;
            }
            LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = value_13;
            text_3 = (char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 4;
            text_4 = (char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 2;
        LABEL_129:
            decode_packet_value_list_cc8c0(&wide_79, text_3, text_4);
            goto LABEL_220;
        case 14:
            if ((uint16)value_7 <= 2u)
                goto LABEL_101;
            *(uint64 *)&wide_79 = (char *)pointer_2 + 7;
            *((uint64 *)&wide_79 + 1) = value_7 - 3;
            LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *(int16 *)((char *)pointer_2 + 5);
            if (value_7 != 3)
                goto LABEL_52;
            goto LABEL_171;
        case 15:
            if ((uint16)value_7 <= 4u) {
                clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] = 0;
            LABEL_163:
                wide_80 = 0xFFFFFFFF;
                LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_79 = (char *)pointer_2 + 9;
            *((uint64 *)&wide_79 + 1) = value_7 - 5;
            LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *(uint32 *)((char *)pointer_2 + 5);
            if ((uint16)value_7 <= 8u) {
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                goto LABEL_163;
            }
            *((uint64 *)&wide_79 + 1) = value_7 - 9;
            HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *(uint32 *)((char *)pointer_2 + 9);
            if ((uint16)value_7 <= 0xCu)
                goto LABEL_163;
            *(uint64 *)&wide_79 = (char *)pointer_2 + 17;
            *((uint64 *)&wide_79 + 1) = value_7 - 13;
            LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = *(uint32 *)((char *)pointer_2 + 13);
            goto LABEL_220;
        case 16:
            if (value_7 == 1) {
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_131:
                wide_80 = 0xFFFFFFFF;
                WORD1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                BYTE4(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                *(uint16 *)((char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 5) = 0;
                *(uint16 *)((char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 7) = 0;
                goto LABEL_219;
            }
            *(uint64 *)&wide_79 = pointer_2 + 3;
            *((uint64 *)&wide_79 + 1) = value_7 - 2;
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            if ((uint16)value_7 <= 3u)
                goto LABEL_131;
            *(uint64 *)&wide_79 = pointer_2 + 4;
            *((uint64 *)&wide_79 + 1) = value_7 - 4;
            WORD1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = pointer_2[3];
            if (value_7 == 4) {
                WORD2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_211:
                HIGH16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_212:
                wide_80 = 0xFFFFFFFF;
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
                goto LABEL_219;
            }
            *((uint64 *)&wide_79 + 1) = value_7 - 5;
            BYTE4(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 8);
            if (value_7 == 5) {
                *(uint16 *)((char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 5) = 0;
            LABEL_217:
                *(uint16 *)((char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 7) = 0;
                goto LABEL_218;
            }
            *((uint64 *)&wide_79 + 1) = value_7 - 6;
            BYTE5(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 9);
            if (value_7 == 6)
                goto LABEL_211;
            *((uint64 *)&wide_79 + 1) = value_7 - 7;
            BYTE6(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 10);
            if (value_7 == 7)
                goto LABEL_217;
            *((uint64 *)&wide_79 + 1) = value_7 - 8;
            HIGH8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 11);
            if (value_7 == 8)
                goto LABEL_212;
            *((uint64 *)&wide_79 + 1) = value_7 - 9;
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = *((uint8 *)pointer_2 + 12);
            if (value_7 != 9) {
                *(uint64 *)&wide_79 = pointer_2 + 7;
                *((uint64 *)&wide_79 + 1) = value_7 - 10;
                BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = *((uint8 *)pointer_2 + 13);
                goto LABEL_220;
            }
        LABEL_218:
            wide_80 = 0xFFFFFFFF;
        LABEL_219:
            BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
            goto LABEL_220;
        case 17:
            if ((uint16)value_7 <= 2u) {
                LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_91:
                LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
            LABEL_92:
                wide_80 = 0xFFFFFFFF;
                goto LABEL_166;
            }
            *(uint64 *)&wide_79 = (char *)pointer_2 + 7;
            *((uint64 *)&wide_79 + 1) = value_7 - 3;
            LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *(int16 *)((char *)pointer_2 + 5);
            if ((uint16)value_7 < 7u) {
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
            } else {
                *(uint64 *)&wide_79 = (char *)pointer_2 + 11;
                *((uint64 *)&wide_79 + 1) = value_7 - 7;
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *(uint32 *)((char *)pointer_2 + 7);
                if (value_7 == 7)
                    goto LABEL_91;
                *((uint64 *)&wide_79 + 1) = value_7 - 8;
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = *((uint8 *)pointer_2 + 11);
                if (value_7 != 8) {
                    *((uint64 *)&wide_79 + 1) = value_7 - 9;
                    BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = *((uint8 *)pointer_2 + 12);
                    if (value_7 != 9) {
                        *(uint64 *)&wide_79 = pointer_2 + 7;
                        *((uint64 *)&wide_79 + 1) = value_7 - 10;
                        BYTE2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = *((uint8 *)pointer_2 + 13);
                        goto LABEL_220;
                    }
                    goto LABEL_92;
                }
            }
            wide_80 = 0xFFFFFFFF;
            BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
        LABEL_166:
            BYTE2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
            goto LABEL_220;
        case 18:
        case 23:
            if (value_7 == 1) {
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            } else {
                *(uint64 *)&wide_79 = pointer_2 + 3;
                *((uint64 *)&wide_79 + 1) = value_7 - 2;
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
                if (value_7 != 2) {
                    *(uint64 *)&wide_79 = (char *)pointer_2 + 7;
                    *((uint64 *)&wide_79 + 1) = value_7 - 3;
                    BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 6);
                    goto LABEL_220;
                }
            }
            wide_80 = 0xFFFFFFFF;
            BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            goto LABEL_220;
        case 19:
            if (value_7 == 1) {
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_137:
                wide_80 = 0xFFFFFFFF;
                WORD1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                BYTE4(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_79 = pointer_2 + 3;
            *((uint64 *)&wide_79 + 1) = value_7 - 2;
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            if ((uint16)value_7 <= 3u)
                goto LABEL_137;
            *(uint64 *)&wide_79 = pointer_2 + 4;
            *((uint64 *)&wide_79 + 1) = value_7 - 4;
            WORD1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = pointer_2[3];
            if (value_7 == 4) {
                BYTE4(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                goto LABEL_196;
            }
            value_19 = value_7 - 5;
            *((uint64 *)&wide_79 + 1) = value_19;
            value_20 = *((uint8 *)pointer_2 + 8);
            value_21 = -56;
            if (value_20 < 0xC8u)
                value_21 = *((uint8 *)pointer_2 + 8);
            BYTE4(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = value_21;
            if (!value_20)
                goto LABEL_220;
            pointer_4 = (int *)((char *)pointer_2 + 9);
            value_22 = 0;
            value_23 = 0;
            while (1) {
                value_25 = value_22 == 0;
                value_22 = -1;
                if (value_25) {
                    if (value_19 > 3) {
                        value_19 -= 4LL;
                        value_22 = 0;
                        *(uint64 *)&wide_79 = pointer_4 + 1;
                        *((uint64 *)&wide_79 + 1) = value_19;
                        value_24 = *pointer_4++;
                        goto LABEL_155;
                    }
                    wide_80 = 0xFFFFFFFF;
                }
                value_24 = 0;
            LABEL_155:
                *(uint32 *)(value_160 + 4 * value_23++) = value_24;
                if (value_21 == value_23)
                    goto LABEL_220;
            }
        case 20:
            if (value_7 == 1) {
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_139:
                wide_80 = 0xFFFFFFFF;
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
            LABEL_182:
                LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44671]) = 0;
            LABEL_183:
                BYTE4(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44671]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_79 = pointer_2 + 3;
            *((uint64 *)&wide_79 + 1) = value_7 - 2;
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            if ((uint16)value_7 <= 5u)
                goto LABEL_139;
            *(uint64 *)&wide_79 = pointer_2 + 5;
            *((uint64 *)&wide_79 + 1) = value_7 - 6;
            HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = AT(uint32, pointer_2, 3);
            pointer_5 = &clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670];
            if ((uint16)value_7 <= 9u) {
                *(uint32 *)pointer_5 = 0;
            LABEL_180:
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
            LABEL_181:
                wide_80 = 0xFFFFFFFF;
                goto LABEL_182;
            }
            *((uint64 *)&wide_79 + 1) = value_7 - 10;
            *(uint32 *)pointer_5 = AT(uint32, pointer_2, 5);
            if ((uint16)value_7 <= 0xDu)
                goto LABEL_180;
            *((uint64 *)&wide_79 + 1) = value_7 - 14;
            HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = AT(uint32, pointer_2, 7);
            if ((uint16)value_7 <= 0x11u)
                goto LABEL_181;
            *((uint64 *)&wide_79 + 1) = value_7 - 18;
            LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44671]) = AT(uint32, pointer_2, 9);
            if (value_7 == 18) {
                wide_80 = 0xFFFFFFFF;
                goto LABEL_183;
            }
            *(uint64 *)&wide_79 = (char *)pointer_2 + 23;
            *((uint64 *)&wide_79 + 1) = value_7 - 19;
            BYTE4(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44671]) = *((uint8 *)pointer_2 + 22);
            goto LABEL_220;
        case 21:
            if (value_7 == 1) {
            LABEL_101:
                LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            } else {
                *(uint64 *)&wide_79 = pointer_2 + 3;
                *((uint64 *)&wide_79 + 1) = value_7 - 2;
                LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
                if (value_7 == 2) {
                    BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                } else {
                    *(uint64 *)&wide_79 = (char *)pointer_2 + 7;
                    *((uint64 *)&wide_79 + 1) = value_7 - 3;
                    BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 6);
                    if (value_7 != 3) {
                    LABEL_52:
                        *(uint64 *)&wide_79 = pointer_2 + 4;
                        *((uint64 *)&wide_79 + 1) = value_7 - 4;
                        BYTE2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 7);
                        goto LABEL_220;
                    }
                }
            }
        LABEL_171:
            wide_80 = 0xFFFFFFFF;
            BYTE2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            goto LABEL_220;
        case 22:
            if (value_7 == 1) {
                LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_184:
                wide_80 = 0xFFFFFFFF;
                BYTE2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_185:
                LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
            LABEL_186:
                HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_79 = pointer_2 + 3;
            *((uint64 *)&wide_79 + 1) = value_7 - 2;
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            if (value_7 == 2) {
                *(uint16 *)((char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 1) = 0;
            LABEL_168:
                *(int64 *)((char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 4) = 0;
            LABEL_169:
                wide_80 = 0xFFFFFFFF;
                goto LABEL_186;
            }
            *(uint64 *)&wide_79 = (char *)pointer_2 + 7;
            *((uint64 *)&wide_79 + 1) = value_7 - 3;
            BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 6);
            if (value_7 == 3)
                goto LABEL_184;
            *(uint64 *)&wide_79 = pointer_2 + 4;
            *((uint64 *)&wide_79 + 1) = value_7 - 4;
            BYTE2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 7);
            if ((uint16)value_7 <= 7u)
                goto LABEL_168;
            *((uint64 *)&wide_79 + 1) = value_7 - 8;
            HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint32 *)pointer_2 + 2);
            if ((uint16)value_7 <= 0xBu) {
                wide_80 = 0xFFFFFFFF;
                goto LABEL_185;
            }
            *((uint64 *)&wide_79 + 1) = value_7 - 12;
            LOW32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = *((uint32 *)pointer_2 + 3);
            if ((uint16)value_7 <= 0xFu)
                goto LABEL_169;
            *(uint64 *)&wide_79 = pointer_2 + 10;
            *((uint64 *)&wide_79 + 1) = value_7 - 16;
            HIGH32(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44670]) = *((uint32 *)pointer_2 + 4);
        LABEL_220:
            value_10 = DWORD2(wide_79);
            if ((uint32)wide_80 == 0 && *((uint64 *)&wide_79 + 1) != 0) {
                LOW32(wide_80) = -7;
            LABEL_267:
                DWORD1(wide_80) = value_10;
                goto LABEL_268;
            }
            if ((uint32)wide_80)
                goto LABEL_269;
            value_160 += 816LL;
            pointer_1 = (int16 *)((char *)pointer_1 + 1);
            realtime_own_slot_v1003 = (char)pointer_1;
            if (pointer_1 != pointer_35)
                continue;
            current_realtime_room_mode_v1003 = realtime_room_mode_v1003;
        LABEL_23:
            switch (current_realtime_room_mode_v1003) {
            case 1:
                decode_packet_string_cc550(&wide_88, 24, &realtime_peer_record_v1003, &online_protocol_data_4f4efb1);
                if ((uint32)wide_89)
                    goto LABEL_30;
                value_1 = *((uint64 *)&wide_88 + 1);
                if (*((uint64 *)&wide_88 + 1) < 0x20u)
                    goto LABEL_29;
                value_2 = wide_88;
                value_3 = *((uint64 *)&wide_88 + 1) - 32LL;
                *((uint64 *)&wide_88 + 1) -= 32LL;
                if ((uint64)wide_88) {
                    wide_2 = AT(uint128, wide_88, 16);
                    *(uint128 *)&ymmword_4F4EFB2.m256_f32[6] = *(uint128 *)wide_88;
                    *(uint128 *)&ymmword_4F4EFD2.m256_f32[2] = wide_2;
                }
                if (value_3 >= 2) {
                    *((uint64 *)&wide_88 + 1) = value_1 - 34;
                    LOW16(ymmword_4F4EFD2.m256_f32[6]) = AT(uint16, wide_88, 32);
                    if ((uint64)(value_1 - 34) >= 2) {
                        *((uint64 *)&wide_88 + 1) = value_1 - 36;
                        HIGH16(ymmword_4F4EFD2.m256_f32[6]) = AT(uint16, wide_88, 34);
                        if ((uint64)(value_1 - 36) > 1) {
                            pointer_32 = (uint128 *)(wide_88 + 38);
                            *(uint64 *)&wide_88 = wide_88 + 38;
                            *((uint64 *)&wide_88 + 1) = value_1 - 38;
                            LOW16(ymmword_4F4EFD2.m256_f32[7]) = AT(uint16, value_2, 36);
                            if ((uint64)(value_1 - 38) <= 0x1F)
                                goto LABEL_244;
                            *((uint64 *)&wide_88 + 1) = value_1 - 70;
                            wide_71 = AT(uint128, value_2, 54);
                            *(uint128 *)((char *)&ymmword_4F4EFD2.m256_f32[7] + 2) = *pointer_32;
                            *(uint128 *)((char *)&ymmword_4F4EFF2.m256_f32[3] + 2) = wide_71;
                        } else {
                            LOW32(wide_89) = -1;
                            LOW16(ymmword_4F4EFD2.m256_f32[7]) = 0;
                        }
                    } else {
                        LOW32(wide_89) = -1;
                        *(float *)((char *)&ymmword_4F4EFD2.m256_f32[6] + 2) = 0.0;
                    }
                } else {
                LABEL_29:
                    LOW32(wide_89) = -1;
                LABEL_30:
                    ymmword_4F4EFD2.m256_f32[6] = 0.0;
                    LOW16(ymmword_4F4EFD2.m256_f32[7]) = 0;
                }
                goto LABEL_385;
            case 2:
                if (!(uint32)wide_89) {
                    if (*((uint64 *)&wide_88 + 1) <= 0xFu)
                        goto LABEL_244;
                    *((uint64 *)&wide_88 + 1) -= 16LL;
                    if ((uint64)wide_88)
                        realtime_peer_record_v1003 = *(uint128 *)wide_88;
                }
                goto LABEL_385;
            case 3:
                if ((uint32)wide_89)
                    goto LABEL_248;
                value_43 = *((uint64 *)&wide_88 + 1);
                if (!*((uint64 *)&wide_88 + 1)) {
                    LOW32(wide_89) = -1;
                LABEL_248:
                    realtime_peer_record_v1003 = 0;
                    goto LABEL_249;
                }
                text_7 = (char *)wide_88;
                *(uint64 *)&wide_88 = wide_88 + 1;
                --*((uint64 *)&wide_88 + 1);
                if (text_7)
                    value_44 = *text_7;
                else
                    value_44 = 0;
                realtime_peer_record_v1003 = value_44;
                if (value_43 == 1) {
                    online_protocol_data_4f4efb1 = 0;
                    *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2) = 0;
                LABEL_540:
                    LOW32(wide_89) = -1;
                    LOW8(ymmword_4F4EFB2.m256_f32[0]) = 0;
                    goto LABEL_385;
                }
                *(uint64 *)&wide_88 = text_7 + 2;
                *((uint64 *)&wide_88 + 1) = value_43 - 2;
                online_protocol_data_4f4efb1 = text_7[1];
                if ((uint64)(value_43 - 2) <= 3) {
                    LOW32(wide_89) = -1;
                LABEL_249:
                    *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2) = 0;
                    LOW8(ymmword_4F4EFB2.m256_f32[0]) = 0;
                    goto LABEL_385;
                }
                *(uint64 *)&wide_88 = text_7 + 6;
                *((uint64 *)&wide_88 + 1) = value_43 - 6;
                value_57 = AT(uint32, text_7, 2);
                if ((uint64)(value_43 - 6) <= 3) {
                    *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2) = AT(uint32, text_7, 2);
                    goto LABEL_540;
                }
                *(uint64 *)&wide_88 = text_7 + 10;
                *((uint64 *)&wide_88 + 1) = value_43 - 10;
                *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2) = value_57 | ((uint64)AT(uint32, text_7, 6) << 32);
                if (value_43 == 10)
                    goto LABEL_540;
                *(uint64 *)&wide_88 = text_7 + 11;
                *((uint64 *)&wide_88 + 1) = value_43 - 11;
                LOW8(ymmword_4F4EFB2.m256_f32[0]) = text_7[10];
                if (!LOW8(ymmword_4F4EFB2.m256_f32[0]))
                    goto LABEL_385;
                pointer_23 = &ymmword_4F4EFB2.m256_f32[4];
                value_118 = 0;
                while (1) {
                    if ((uint32)wide_89)
                        goto LABEL_385;
                    if (*((uint64 *)&wide_88 + 1)) {
                        text_17 = (char *)wide_88;
                        *(uint64 *)&wide_88 = wide_88 + 1;
                        --*((uint64 *)&wide_88 + 1);
                        if (text_17) {
                            value_119 = *text_17;
                            goto LABEL_543;
                        }
                    } else {
                        wide_89 = 0xFFFFFFFF;
                    }
                    value_119 = 0;
                LABEL_543:
                    *((uint8 *)pointer_23 - 2) = value_119;
                    decode_packet_string_cc550(&wide_88, 24, (char *)pointer_23 - 1, pointer_23);
                    ++value_118;
                    pointer_23 = (float *)((char *)pointer_23 + 27);
                    if (value_118 >= LOW8(ymmword_4F4EFB2.m256_f32[0]))
                        goto LABEL_385;
                }
            case 4:
                if ((uint32)wide_89)
                    goto LABEL_236;
                if (*((uint64 *)&wide_88 + 1)) {
                    pointer_9 = (uint8 *)wide_88;
                    *(uint64 *)&wide_88 = wide_88 + 1;
                    --*((uint64 *)&wide_88 + 1);
                    if (pointer_9) {
                        realtime_peer_record_v1003 = *pointer_9;
                        if ((uint8)(realtime_peer_record_v1003 - 6) > 0xFAu)
                            goto LABEL_237;
                    } else {
                        realtime_peer_record_v1003 = 0;
                    }
                    *(uint64 *)&wide_89 = 4294967290LL;
                    *((uint64 *)&wide_89 + 1) = "refuse reason";
                } else {
                    wide_89 = 0xFFFFFFFF;
                LABEL_236:
                    realtime_peer_record_v1003 = 0;
                }
            LABEL_237:
                decode_packet_string_cc550(&wide_88, 200, &online_protocol_data_4f4efb1, &online_protocol_data_4f4efb2);
                goto LABEL_385;
            case 5:
                if ((uint32)wide_89) {
                    value_35 = 0;
                } else {
                    value_47 = *((uint64 *)&wide_88 + 1);
                    if (*((uint64 *)&wide_88 + 1) > 3u) {
                        pointer_15 = (uint32 *)wide_88;
                        value_54 = *((uint64 *)&wide_88 + 1) - 4LL;
                        *(uint64 *)&wide_88 = wide_88 + 4;
                        *((uint64 *)&wide_88 + 1) -= 4LL;
                        if (pointer_15)
                            value_35 = *pointer_15;
                        else
                            value_35 = 0;
                        if (value_54 > 3) {
                            *(uint64 *)&wide_88 = pointer_15 + 2;
                            *((uint64 *)&wide_88 + 1) = value_47 - 8;
                            value_35 |= (uint64)pointer_15[1] << 32;
                        } else {
                            wide_89 = 0xFFFFFFFF;
                        }
                    } else {
                        wide_89 = 0xFFFFFFFF;
                        value_35 = 0;
                    }
                }
                realtime_peer_record_v1003 = value_35;
                decode_entity_state_cc9e0(&wide_88, (char *)&ymmword_4F4EFB2.m256_f32[1] + 2);
                goto LABEL_385;
            case 6:
                if ((uint32)wide_89)
                    goto LABEL_261;
                value_36 = *((uint64 *)&wide_88 + 1);
                if (*((uint64 *)&wide_88 + 1) < 4u)
                    goto LABEL_293;
                pointer_8 = (uint32 *)wide_88;
                value_37 = *((uint64 *)&wide_88 + 1) - 4LL;
                *(uint64 *)&wide_88 = wide_88 + 4;
                *((uint64 *)&wide_88 + 1) -= 4LL;
                if (pointer_8)
                    value_32 = *pointer_8;
                else
                    value_32 = 0;
                if (value_37 <= 3)
                    goto LABEL_294;
                *(uint64 *)&wide_88 = pointer_8 + 2;
                *((uint64 *)&wide_88 + 1) = value_36 - 8;
                realtime_peer_record_v1003 = value_32 | ((uint64)pointer_8[1] << 32);
                if (value_36 == 8)
                    goto LABEL_453;
                *(uint64 *)&wide_88 = (char *)pointer_8 + 9;
                *((uint64 *)&wide_88 + 1) = value_36 - 9;
                BYTE2(ymmword_4F4EFB2.m256_f32[1]) = *((uint8 *)pointer_8 + 8);
                if (!BYTE2(ymmword_4F4EFB2.m256_f32[1]))
                    goto LABEL_385;
                text_13 = (char *)&ymmword_4F4EFB2.m256_f32[3] + 2;
                value_80 = 0;
                while (2) {
                    if ((uint32)wide_89)
                        goto LABEL_385;
                    value_82 = *((uint64 *)&wide_88 + 1);
                    pointer_20 = &wide_79;
                    if (value_80 < 0x14)
                        pointer_20 = (int128 *)text_13;
                    if (*((uint64 *)&wide_88 + 1)) {
                        text_14 = (char *)wide_88;
                        *(uint64 *)&wide_88 = wide_88 + 1;
                        --*((uint64 *)&wide_88 + 1);
                        if (text_14)
                            value_83 = *text_14;
                        else
                            value_83 = 0;
                        *(uint8 *)pointer_20 = value_83;
                        if (value_82 > 2) {
                            *(uint64 *)&wide_88 = text_14 + 3;
                            *((uint64 *)&wide_88 + 1) = value_82 - 3;
                            value_81 = AT(uint16, text_14, 1);
                        LABEL_436:
                            pointer_19 = &wide_79;
                            if (value_80 < 0x14)
                                pointer_19 = (int128 *)text_13;
                            *((uint16 *)pointer_19 + 1) = value_81;
                            decode_entity_state_cc9e0(&wide_88, (char *)pointer_19 + 8);
                            ++value_80;
                            text_13 += 160;
                            if (value_80 >= BYTE2(ymmword_4F4EFB2.m256_f32[1]))
                                goto LABEL_385;
                            continue;
                        }
                    } else {
                        *(uint8 *)pointer_20 = 0;
                    }
                    break;
                }
                wide_89 = 0xFFFFFFFF;
                value_81 = 0;
                goto LABEL_436;
            case 7:
                if ((uint32)wide_89) {
                    realtime_peer_record_v1003 = 0;
                    goto LABEL_385;
                }
                value_45 = *((uint64 *)&wide_88 + 1);
                if (*((uint64 *)&wide_88 + 1) <= 3u) {
                    value_46 = 0;
                LABEL_378:
                    LOW32(wide_89) = -1;
                    realtime_peer_record_v1003 = value_46;
                    goto LABEL_385;
                }
                pointer_14 = (uint32 *)wide_88;
                value_53 = *((uint64 *)&wide_88 + 1) - 4LL;
                *(uint64 *)&wide_88 = wide_88 + 4;
                *((uint64 *)&wide_88 + 1) -= 4LL;
                if (pointer_14)
                    value_46 = *pointer_14;
                else
                    value_46 = 0;
                if (value_53 <= 3)
                    goto LABEL_378;
                *(uint64 *)&wide_88 = pointer_14 + 2;
                *((uint64 *)&wide_88 + 1) = value_45 - 8;
                realtime_peer_record_v1003 = ((uint64)pointer_14[1] << 32) | value_46;
                goto LABEL_385;
            case 8:
                goto LABEL_385;
            case 9:
                if ((uint32)wide_89)
                    goto LABEL_263;
                if (*((uint64 *)&wide_88 + 1)) {
                    pointer_11 = (uint8 *)wide_88;
                    *(uint64 *)&wide_88 = wide_88 + 1;
                    --*((uint64 *)&wide_88 + 1);
                    if (pointer_11)
                        realtime_peer_record_v1003 = *pointer_11;
                    else
                    LABEL_263:
                        realtime_peer_record_v1003 = 0;
                } else {
                    LOW32(wide_89) = -1;
                    realtime_peer_record_v1003 = 0;
                }
                goto LABEL_385;
            case 10:
                if ((uint32)wide_89) {
                    value_34 = 0;
                LABEL_372:
                    realtime_peer_record_v1003 = value_34;
                LABEL_373:
                    *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2) = 0;
                    goto LABEL_385;
                }
                value_42 = *((uint64 *)&wide_88 + 1);
                if (*((uint64 *)&wide_88 + 1) < 4u) {
                    value_34 = 0;
                LABEL_371:
                    LOW32(wide_89) = -1;
                    goto LABEL_372;
                }
                pointer_13 = (uint32 *)wide_88;
                value_52 = *((uint64 *)&wide_88 + 1) - 4LL;
                *(uint64 *)&wide_88 = wide_88 + 4;
                *((uint64 *)&wide_88 + 1) -= 4LL;
                if (pointer_13)
                    value_34 = *pointer_13;
                else
                    value_34 = 0;
                if (value_52 <= 3)
                    goto LABEL_371;
                *(uint64 *)&wide_88 = pointer_13 + 2;
                *((uint64 *)&wide_88 + 1) = value_42 - 8;
                realtime_peer_record_v1003 = value_34 | ((uint64)pointer_13[1] << 32);
                if ((uint64)(value_42 - 8) <= 3) {
                    LOW32(wide_89) = -1;
                    goto LABEL_373;
                }
                *((uint64 *)&wide_88 + 1) = value_42 - 12;
                value_117 = pointer_13[2];
                if ((uint64)(value_42 - 12) > 3) {
                    *((uint64 *)&wide_88 + 1) = value_42 - 16;
                    *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2) = value_117 | ((uint64)pointer_13[3] << 32);
                } else {
                    LOW32(wide_89) = -1;
                    *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2) = value_117;
                }
                goto LABEL_385;
            case 11:
                if ((uint32)wide_89)
                    goto LABEL_261;
                value_50 = *((uint64 *)&wide_88 + 1);
                if (*((uint64 *)&wide_88 + 1) < 4u)
                    goto LABEL_293;
                pointer_16 = (uint32 *)wide_88;
                value_55 = *((uint64 *)&wide_88 + 1) - 4LL;
                *(uint64 *)&wide_88 = wide_88 + 4;
                *((uint64 *)&wide_88 + 1) -= 4LL;
                if (pointer_16)
                    value_32 = *pointer_16;
                else
                    value_32 = 0;
                if (value_55 <= 3)
                    goto LABEL_294;
                *(uint64 *)&wide_88 = pointer_16 + 2;
                *((uint64 *)&wide_88 + 1) = value_50 - 8;
                realtime_peer_record_v1003 = value_32 | ((uint64)pointer_16[1] << 32);
                if (value_50 == 8)
                    goto LABEL_453;
                *(uint64 *)&wide_88 = (char *)pointer_16 + 9;
                *((uint64 *)&wide_88 + 1) = value_50 - 9;
                value_84 = *((uint8 *)pointer_16 + 8);
                BYTE2(ymmword_4F4EFB2.m256_f32[1]) = value_84;
                if (value_84 < 0xDu) {
                    value_85 = 0;
                    if (!value_84)
                        goto LABEL_385;
                } else {
                    *(uint64 *)&wide_89 = 4294967290LL;
                    *((uint64 *)&wide_89 + 1) = "ambient count";
                    value_85 = -6;
                }
                pointer_28 = (char *)&ymmword_4F4EFF2.m256_f32[2] + 2;
                value_132 = 0;
                while (2) {
                    if (value_85)
                        goto LABEL_385;
                    value_133 = *((uint64 *)&wide_88 + 1);
                    *(uint128 *)(pointer_28 - 28) = 0u;
                    *(uint128 *)(pointer_28 - 12) = 0u;
                    *(uint128 *)(pointer_28 - 60) = 0u;
                    *(uint128 *)(pointer_28 - 44) = 0u;
                    if (value_133 < 2 || ((pointer_29 = (int16 *)wide_88, *(uint64 *)&wide_88 = wide_88 + 2,
                                           *((uint64 *)&wide_88 + 1) = value_133 - 2, !pointer_29)
                                              ? (value_134 = 0)
                                              : (value_134 = *pointer_29),
                                          *((uint16 *)pointer_28 - 30) = value_134, value_133 == 2)) {
                        wide_89 = 0xFFFFFFFF;
                        *(pointer_28 - 58) = 0;
                    } else {
                        *(uint64 *)&wide_88 = (char *)pointer_29 + 3;
                        *((uint64 *)&wide_88 + 1) = value_133 - 3;
                        value_135 = *((uint8 *)pointer_29 + 2);
                        *(pointer_28 - 58) = value_135;
                        if (value_135 < 2u) {
                            if (value_133 - 3 > 3) {
                                *(uint64 *)&wide_88 = (char *)pointer_29 + 7;
                                *((uint64 *)&wide_88 + 1) = value_133 - 7;
                                value_136 = *(uint32 *)((char *)pointer_29 + 3);
                            LABEL_635:
                                *((uint32 *)pointer_28 - 14) = value_136;
                                decode_packet_value_group_cc750(&wide_88, pointer_28 - 52);
                                value_85 = wide_89;
                                if (!(uint32)wide_89) {
                                    value_137 = *((uint64 *)&wide_88 + 1);
                                    if (*((uint64 *)&wide_88 + 1) > 3u) {
                                        pointer_30 = (int *)wide_88;
                                        *(uint64 *)&wide_88 = wide_88 + 4;
                                        value_139 = *((uint64 *)&wide_88 + 1) - 4LL;
                                        *((uint64 *)&wide_88 + 1) -= 4LL;
                                        if (pointer_30)
                                            value_140 = *pointer_30;
                                        else
                                            value_140 = 0;
                                        *((uint32 *)pointer_28 - 7) = value_140;
                                        if (value_139 > 3) {
                                            *(uint64 *)&wide_88 = pointer_30 + 2;
                                            *((uint64 *)&wide_88 + 1) = value_137 - 8;
                                            *((uint32 *)pointer_28 - 6) = pointer_30[1];
                                            if ((uint64)(value_137 - 8) > 3) {
                                                *(uint64 *)&wide_88 = pointer_30 + 3;
                                                *((uint64 *)&wide_88 + 1) = value_137 - 12;
                                                *((uint32 *)pointer_28 - 5) = pointer_30[2];
                                                if ((uint64)(value_137 - 12) > 3) {
                                                    *(uint64 *)&wide_88 = pointer_30 + 4;
                                                    *((uint64 *)&wide_88 + 1) = value_137 - 16;
                                                    pointer_31 = pointer_28 - 12;
                                                    *((uint32 *)pointer_28 - 4) = pointer_30[3];
                                                    if ((uint64)(value_137 - 16) > 3) {
                                                        *(uint64 *)&wide_88 = pointer_30 + 5;
                                                        *((uint64 *)&wide_88 + 1) = value_137 - 20;
                                                        *pointer_31 = pointer_30[4];
                                                        if ((uint64)(value_137 - 20) > 3) {
                                                            *(uint64 *)&wide_88 = pointer_30 + 6;
                                                            *((uint64 *)&wide_88 + 1) = value_137 - 24;
                                                            *((uint32 *)pointer_28 - 2) = pointer_30[5];
                                                            if ((uint64)(value_137 - 24) > 3) {
                                                                *(uint64 *)&wide_88 = pointer_30 + 7;
                                                                *((uint64 *)&wide_88 + 1) = value_137 - 28;
                                                                *((uint32 *)pointer_28 - 1) = pointer_30[6];
                                                                if (value_137 != 28) {
                                                                    *(uint64 *)&wide_88 = (char *)pointer_30 + 29;
                                                                    *((uint64 *)&wide_88 + 1) = value_137 - 29;
                                                                    value_85 = 0;
                                                                    value_138 = *((uint8 *)pointer_30 + 28);
                                                                LABEL_645:
                                                                    *pointer_28 = value_138;
                                                                    ++value_132;
                                                                    pointer_28 += 64;
                                                                    if (value_132 >= BYTE2(ymmword_4F4EFB2.m256_f32[1]))
                                                                        goto LABEL_385;
                                                                    continue;
                                                                }
                                                                wide_89 = 0xFFFFFFFF;
                                                                value_85 = -1;
                                                            LABEL_644:
                                                                value_138 = 0;
                                                                goto LABEL_645;
                                                            }
                                                            value_85 = -1;
                                                            wide_89 = 0xFFFFFFFF;
                                                        LABEL_643:
                                                            *((uint32 *)pointer_28 - 1) = 0;
                                                            goto LABEL_644;
                                                        }
                                                        *(uint64 *)&wide_89 = 0xFFFFFFFFLL;
                                                    } else {
                                                        *(uint64 *)&wide_89 = 0xFFFFFFFFLL;
                                                        *pointer_31 = 0;
                                                    }
                                                    *((uint64 *)&wide_89 + 1) = 0;
                                                    value_85 = -1;
                                                LABEL_642:
                                                    *((uint32 *)pointer_28 - 2) = 0;
                                                    goto LABEL_643;
                                                }
                                                value_85 = -1;
                                                wide_89 = 0xFFFFFFFF;
                                            LABEL_641:
                                                *((uint32 *)pointer_28 - 4) = 0;
                                                LOW32(clock_sample_table_v1003[8 * value_132 + 45492]) = 0;
                                                goto LABEL_642;
                                            }
                                            wide_89 = 0xFFFFFFFF;
                                            value_85 = -1;
                                        LABEL_640:
                                            *((uint32 *)pointer_28 - 5) = 0;
                                            goto LABEL_641;
                                        }
                                        wide_89 = 0xFFFFFFFF;
                                        value_85 = -1;
                                    LABEL_639:
                                        *((uint32 *)pointer_28 - 6) = 0;
                                        goto LABEL_640;
                                    }
                                    value_85 = -1;
                                    wide_89 = 0xFFFFFFFF;
                                }
                                *((uint32 *)pointer_28 - 7) = 0;
                                goto LABEL_639;
                            }
                            wide_89 = 0xFFFFFFFF;
                        } else {
                            *(uint64 *)&wide_89 = 4294967290LL;
                            *((uint64 *)&wide_89 + 1) = "ambient kind";
                        }
                    }
                    break;
                }
                value_136 = 0;
                goto LABEL_635;
            case 12:
                if ((uint32)wide_89)
                    goto LABEL_234;
                value_39 = *((uint64 *)&wide_88 + 1);
                if (*((uint64 *)&wide_88 + 1)) {
                    text_6 = (char *)wide_88;
                    *(uint64 *)&wide_88 = wide_88 + 1;
                    --*((uint64 *)&wide_88 + 1);
                    if (text_6)
                        value_40 = *text_6;
                    else
                        value_40 = 0;
                    realtime_peer_record_v1003 = value_40;
                    if (value_39 < 5) {
                        value_56 = 0;
                    LABEL_322:
                        *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2) = value_56;
                    LABEL_323:
                        LOW32(wide_89) = -1;
                        HIGH16(ymmword_4F4EFB2.m256_f32[3]) = 0;
                        goto LABEL_385;
                    }
                    *(uint64 *)&wide_88 = text_6 + 5;
                    *((uint64 *)&wide_88 + 1) = value_39 - 5;
                    value_56 = AT(uint32, text_6, 1);
                    if (value_39 - 5 < 4)
                        goto LABEL_322;
                    *(uint64 *)&wide_88 = text_6 + 9;
                    *((uint64 *)&wide_88 + 1) = value_39 - 9;
                    *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2) = value_56 | ((uint64)AT(uint32, text_6, 5) << 32);
                    if (value_39 - 9 <= 1)
                        goto LABEL_323;
                    value_116 = value_39 - 11;
                    *(uint64 *)&wide_88 = text_6 + 11;
                    *((uint64 *)&wide_88 + 1) = value_116;
                    HIGH16(ymmword_4F4EFB2.m256_f32[3]) = AT(uint16, text_6, 9);
                    if (HIGH16(ymmword_4F4EFB2.m256_f32[3]) < 0x3C1uLL) {
                        value_8 = value_116 < HIGH16(ymmword_4F4EFB2.m256_f32[3]);
                        value_151 = value_116 - HIGH16(ymmword_4F4EFB2.m256_f32[3]);
                        if (value_8) {
                        LABEL_244:
                            LOW32(wide_89) = -1;
                        } else {
                            *((uint64 *)&wide_88 + 1) = value_151;
                            memcpy(&ymmword_4F4EFB2.m256_f32[4], text_6 + 11, HIGH16(ymmword_4F4EFB2.m256_f32[3]));
                        }
                    } else {
                        HIGH16(ymmword_4F4EFB2.m256_f32[3]) = 0;
                        LOW32(wide_89) = -6;
                    }
                } else {
                    LOW32(wide_89) = -1;
                LABEL_234:
                    realtime_peer_record_v1003 = 0;
                    *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2) = 0;
                    HIGH16(ymmword_4F4EFB2.m256_f32[3]) = 0;
                }
                goto LABEL_385;
            case 13:
                if ((uint32)wide_89) {
                    value_33 = 0;
                LABEL_364:
                    realtime_peer_record_v1003 = value_33;
                    goto LABEL_365;
                }
                value_41 = *((uint64 *)&wide_88 + 1);
                if (*((uint64 *)&wide_88 + 1) < 4u) {
                    value_33 = 0;
                LABEL_363:
                    LOW32(wide_89) = -1;
                    goto LABEL_364;
                }
                pointer_12 = (uint32 *)wide_88;
                value_51 = *((uint64 *)&wide_88 + 1) - 4LL;
                *(uint64 *)&wide_88 = wide_88 + 4;
                *((uint64 *)&wide_88 + 1) -= 4LL;
                if (pointer_12)
                    value_33 = *pointer_12;
                else
                    value_33 = 0;
                if (value_51 <= 3)
                    goto LABEL_363;
                *(uint64 *)&wide_88 = pointer_12 + 2;
                *((uint64 *)&wide_88 + 1) = value_41 - 8;
                realtime_peer_record_v1003 = value_33 | ((uint64)pointer_12[1] << 32);
                if (value_41 == 8)
                    goto LABEL_453;
                value_64 = value_41 - 9;
                *((uint64 *)&wide_88 + 1) = value_64;
                BYTE2(ymmword_4F4EFB2.m256_f32[1]) = *((uint8 *)pointer_12 + 8);
                value_65 = BYTE2(ymmword_4F4EFB2.m256_f32[1]);
                if (BYTE2(ymmword_4F4EFB2.m256_f32[1]) < 0x41uLL) {
                    value_66 = 0;
                    if (!BYTE2(ymmword_4F4EFB2.m256_f32[1]))
                        goto LABEL_385;
                } else {
                    value_66 = -6;
                    *(uint64 *)&wide_89 = 4294967290LL;
                    *((uint64 *)&wide_89 + 1) = "crowd count";
                }
                text_18 = (char *)pointer_12 + 9;
                text_19 = (char *)&ymmword_4F4EFB2.m256_f32[2] + 2;
                value_128 = 0;
                while (1) {
                    if (value_66)
                        goto LABEL_385;
                    if (!value_64) {
                        wide_89 = 0xFFFFFFFF;
                        *(uint16 *)text_19 = 0;
                        goto LABEL_612;
                    }
                    *(uint64 *)&wide_88 = text_18 + 1;
                    *((uint64 *)&wide_88 + 1) = value_64 - 1;
                    value_129 = text_18 ? *text_18 : 0;
                    *text_19 = value_129;
                    if (value_64 == 1)
                        break;
                    value_130 = value_64 - 2;
                    *(uint64 *)&wide_88 = text_18 + 2;
                    *((uint64 *)&wide_88 + 1) = value_64 - 2;
                    text_19[1] = text_18[1];
                    if ((uint64)(value_64 - 2) <= 1) {
                        text_18 += 2;
                        wide_89 = 0xFFFFFFFF;
                    LABEL_613:
                        *((uint32 *)text_19 + 1) = 0;
                        text_20 = text_18;
                        *((uint32 *)text_19 + 2) = 0;
                        goto LABEL_614;
                    }
                    text_20 = text_18 + 4;
                    value_130 = value_64 - 4;
                    *(uint64 *)&wide_88 = text_18 + 4;
                    *((uint64 *)&wide_88 + 1) = value_64 - 4;
                    vector_29 = vector_2;
                    vector_29.m128_f32[0] = (float)((float)*((uint16 *)text_18 + 1) * 0.000015258789) * 6.2831855;
                    vector_30 = vector_29;
                    vector_30.m128_f32[0] = vector_29.m128_f32[0] + -6.2831855;
                    *((uint32 *)text_19 + 1) = v_blendvps(vector_29, vector_30, v_cmpltss((Vec128)0x40490FDBu, vector_29)).m128_u32[0];
                    if ((uint64)(value_64 - 4) <= 3) {
                        wide_89 = 0xFFFFFFFF;
                        *(uint32 *)((char *)0x58D6CLL + (uint64)clock_sample_table_v1003 + 20 * value_128 + 8) = 0;
                    LABEL_614:
                        *((uint32 *)text_19 + 3) = 0;
                        goto LABEL_615;
                    }
                    text_20 = text_18 + 8;
                    value_130 = value_64 - 8;
                    *(uint64 *)&wide_88 = text_18 + 8;
                    *((uint64 *)&wide_88 + 1) = value_64 - 8;
                    *((uint32 *)text_19 + 2) = *((uint32 *)text_18 + 1);
                    if ((uint64)(value_64 - 8) <= 3) {
                        wide_89 = 0xFFFFFFFF;
                        goto LABEL_614;
                    }
                    text_20 = text_18 + 12;
                    value_130 = value_64 - 12;
                    *(uint64 *)&wide_88 = text_18 + 12;
                    *((uint64 *)&wide_88 + 1) = value_64 - 12;
                    *((uint32 *)text_19 + 3) = *((uint32 *)text_18 + 2);
                    if ((uint64)(value_64 - 12) >= 4) {
                        text_20 = text_18 + 16;
                        value_66 = 0;
                        *(uint64 *)&wide_88 = text_18 + 16;
                        *((uint64 *)&wide_88 + 1) = value_64 - 16;
                        value_130 = value_64 - 16;
                        value_131 = *((uint32 *)text_18 + 3);
                        goto LABEL_616;
                    }
                    wide_89 = 0xFFFFFFFF;
                LABEL_615:
                    value_131 = 0;
                    value_66 = -1;
                LABEL_616:
                    *((uint32 *)text_19 + 4) = value_131;
                    ++value_128;
                    text_19 += 20;
                    --value_65;
                    text_18 = text_20;
                    value_64 = value_130;
                    if (!value_65)
                        goto LABEL_385;
                }
                wide_89 = 0xFFFFFFFF;
                ++text_18;
                text_19[1] = 0;
            LABEL_612:
                value_130 = 0;
                goto LABEL_613;
            case 14:
                if ((uint32)wide_89)
                    goto LABEL_255;
                if (!*((uint64 *)&wide_88 + 1)) {
                    LOW32(wide_89) = -1;
                    realtime_peer_record_v1003 = 0;
                    goto LABEL_385;
                }
                pointer_10 = (uint8 *)wide_88;
                value_48 = *((uint64 *)&wide_88 + 1) - 1LL;
                text_8 = (char *)(wide_88 + 1);
                *(uint64 *)&wide_88 = wide_88 + 1;
                --*((uint64 *)&wide_88 + 1);
                if (!pointer_10) {
                LABEL_255:
                    realtime_peer_record_v1003 = 0;
                    goto LABEL_385;
                }
                realtime_peer_record_v1003 = *pointer_10;
                current_realtime_peer_record_v1003 = realtime_peer_record_v1003;
                if (realtime_peer_record_v1003 < 0x11uLL) {
                    value_49 = 0;
                    if (!realtime_peer_record_v1003)
                        goto LABEL_385;
                } else {
                    value_49 = -6;
                    *(uint64 *)&wide_89 = 4294967290LL;
                    *((uint64 *)&wide_89 + 1) = "pose count";
                }
                value_58 = 0;
                pointer_17 = (uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[3] + 2);
                while (2) {
                    if (value_49)
                        goto LABEL_385;
                    if (!value_48) {
                        *((uint8 *)pointer_17 - 8) = 0;
                        *pointer_17 = 0;
                        value_59 = 0;
                        wide_89 = 0xFFFFFFFF;
                    LABEL_346:
                        *((uint16 *)pointer_17 - 2) = 0;
                        *((uint16 *)pointer_17 - 3) = value_58;
                        value_49 = -1;
                        LOW16(value_62) = 0;
                        text_10 = text_8;
                        value_48 = value_59;
                        goto LABEL_347;
                    }
                    text_9 = text_8 + 1;
                    value_59 = value_48 - 1;
                    *(uint64 *)&wide_88 = text_8 + 1;
                    *((uint64 *)&wide_88 + 1) = value_48 - 1;
                    if (text_8)
                        value_60 = *text_8;
                    else
                        value_60 = 0;
                    *((uint8 *)pointer_17 - 8) = value_60;
                    if (value_48 >= 5) {
                        text_9 = text_8 + 5;
                        value_59 = value_48 - 5;
                        *(uint64 *)&wide_88 = text_8 + 5;
                        *((uint64 *)&wide_88 + 1) = value_48 - 5;
                        value_61 = AT(uint32, text_8, 1);
                        if (value_48 - 5 > 3) {
                            text_9 = text_8 + 9;
                            value_59 = value_48 - 9;
                            *(uint64 *)&wide_88 = text_8 + 9;
                            *((uint64 *)&wide_88 + 1) = value_48 - 9;
                            *pointer_17 = value_61 | ((uint64)AT(uint32, text_8, 5) << 32);
                            if (value_48 - 9 > 1) {
                                text_10 = text_8 + 11;
                                value_48 -= 11LL;
                                *(uint64 *)&wide_88 = text_8 + 11;
                                *((uint64 *)&wide_88 + 1) = value_48;
                                value_62 = AT(uint16, text_8, 9);
                                *((uint16 *)pointer_17 - 2) = value_62;
                                *((uint16 *)pointer_17 - 3) = value_58;
                                if ((uint32)value_62 < 0x3C1) {
                                    value_49 = 0;
                                    if (value_58 + (uint32)value_62 <= 0x494) {
                                        if (value_48 >= value_62) {
                                            value_160 = value_48 - value_62;
                                            *(uint64 *)&wide_88 = &text_10[value_62];
                                            pointer_35 = (int16 *)&text_10[value_62];
                                            *((uint64 *)&wide_88 + 1) = value_48 - value_62;
                                            memcpy((char *)&clock_sample_table_v1003[45517] + value_58, text_10, value_62);
                                            LOW16(value_62) = *((uint16 *)pointer_17 - 2);
                                            text_10 = (char *)pointer_35;
                                            value_48 = value_160;
                                        } else {
                                            value_49 = -1;
                                            wide_89 = 0xFFFFFFFF;
                                        }
                                    }
                                } else {
                                    value_49 = -6;
                                    *(uint64 *)&wide_89 = 4294967290LL;
                                    *((uint64 *)&wide_89 + 1) = "pose size";
                                }
                            LABEL_347:
                                pointer_17 += 2;
                                value_58 += (uint16)value_62;
                                --current_realtime_peer_record_v1003;
                                text_8 = text_10;
                                if (!current_realtime_peer_record_v1003)
                                    goto LABEL_385;
                                continue;
                            }
                            goto LABEL_345;
                        }
                    } else {
                        value_61 = 0;
                    }
                    break;
                }
                *pointer_17 = value_61;
            LABEL_345:
                wide_89 = 0xFFFFFFFF;
                text_8 = text_9;
                goto LABEL_346;
            case 15:
                if ((uint32)wide_89) {
                LABEL_261:
                    value_32 = 0;
                LABEL_295:
                    realtime_peer_record_v1003 = value_32;
                    goto LABEL_365;
                }
                value_30 = *((uint64 *)&wide_88 + 1);
                if (*((uint64 *)&wide_88 + 1) < 4u) {
                LABEL_293:
                    value_32 = 0;
                LABEL_294:
                    LOW32(wide_89) = -1;
                    goto LABEL_295;
                }
                pointer_7 = (uint32 *)wide_88;
                value_31 = *((uint64 *)&wide_88 + 1) - 4LL;
                *(uint64 *)&wide_88 = wide_88 + 4;
                *((uint64 *)&wide_88 + 1) -= 4LL;
                if (pointer_7)
                    value_32 = *pointer_7;
                else
                    value_32 = 0;
                if (value_31 <= 3)
                    goto LABEL_294;
                *(uint64 *)&wide_88 = pointer_7 + 2;
                *((uint64 *)&wide_88 + 1) = value_30 - 8;
                realtime_peer_record_v1003 = value_32 | ((uint64)pointer_7[1] << 32);
                if (value_30 != 8) {
                    value_63 = value_30 - 9;
                    *((uint64 *)&wide_88 + 1) = value_63;
                    BYTE2(ymmword_4F4EFB2.m256_f32[1]) = *((uint8 *)pointer_7 + 8);
                    value_156 = BYTE2(ymmword_4F4EFB2.m256_f32[1]);
                    if (BYTE2(ymmword_4F4EFB2.m256_f32[1]) < 0x20uLL) {
                        value_161 = 0;
                        if (!value_156)
                            goto LABEL_385;
                    } else {
                        value_161 = -6;
                        *(uint64 *)&wide_89 = 4294967290LL;
                        *((uint64 *)&wide_89 + 1) = "street count";
                    }
                    pointer_24 = (int16 *)((char *)pointer_7 + 9);
                    pointer_25 = (uint8 *)&ymmword_4F4EFF2.m256_f32[2] + 2;
                    value_155 = 0;
                    while (1) {
                        if (value_161)
                            goto LABEL_385;
                        *(uint128 *)(pointer_25 - 28) = 0u;
                        *(uint128 *)(pointer_25 - 12) = 0u;
                        *(uint128 *)(pointer_25 - 60) = 0u;
                        *(uint128 *)(pointer_25 - 44) = 0u;
                        if (value_63 < 2) {
                            value_120 = 0;
                            pointer_35 = pointer_24;
                            wide_89 = 0xFFFFFFFF;
                            pointer_26 = pointer_25;
                            goto LABEL_562;
                        }
                        *(uint64 *)&wide_88 = pointer_24 + 1;
                        pointer_35 = pointer_24 + 1;
                        *((uint64 *)&wide_88 + 1) = value_63 - 2;
                        if (pointer_24)
                            value_121 = *pointer_24;
                        else
                            value_121 = 0;
                        value_122 = value_155;
                        *((uint16 *)pointer_25 - 30) = value_121;
                        pointer_26 = (uint8 *)&clock_sample_table_v1003[8 * value_122 + 45493] + 4;
                        if (value_63 == 2) {
                            value_120 = 0;
                            wide_89 = 0xFFFFFFFF;
                            value_63 = 0;
                            goto LABEL_562;
                        }
                        pointer_35 = (int16 *)((char *)pointer_24 + 3);
                        *(uint64 *)&wide_88 = (char *)pointer_24 + 3;
                        *((uint64 *)&wide_88 + 1) = value_63 - 3;
                        value_120 = *((uint8 *)pointer_24 + 2);
                        *pointer_25 = value_120;
                        if (value_63 - 3 <= 3) {
                            wide_89 = 0xFFFFFFFF;
                            value_63 -= 3LL;
                        LABEL_562:
                            *((uint32 *)pointer_25 - 14) = 0;
                            value_158 = 0;
                            value_161 = -1;
                            value_160 = value_63;
                            value_159 = 0;
                            amount_3 = 0.0;
                            *(pointer_25 - 58) = value_120 >> 7;
                            *pointer_26 = value_120 & 0x7F;
                            goto LABEL_563;
                        }
                        *(uint64 *)&wide_88 = (char *)pointer_24 + 7;
                        *((uint64 *)&wide_88 + 1) = value_63 - 7;
                        pointer_35 = (int16 *)((char *)pointer_24 + 7);
                        value_160 = value_63 - 7;
                        *((uint32 *)pointer_25 - 14) = *(uint32 *)((char *)pointer_24 + 3);
                        *(pointer_25 - 58) = value_120 >> 7;
                        *pointer_25 = value_120 & 0x7F;
                        if (value_63 - 7 <= 3) {
                            value_158 = 0;
                            value_161 = -1;
                            value_159 = 0;
                            amount_3 = 0.0;
                            wide_89 = 0xFFFFFFFF;
                        LABEL_563:
                            amount_1 = 0.0;
                            *(double *)&value_157 = 0.0;
                            amount_10 = 0.0;
                        LABEL_564:
                            amount_11 = 0.0;
                        LABEL_565:
                            value_123 = 0;
                            value_124 = 0;
                            goto LABEL_566;
                        }
                        *(uint64 *)&wide_88 = (char *)pointer_24 + 11;
                        *((uint64 *)&wide_88 + 1) = value_63 - 11;
                        pointer_35 = (int16 *)((char *)pointer_24 + 11);
                        value_160 = value_63 - 11;
                        amount_10 = *(float *)((char *)pointer_24 + 7);
                        if (value_63 - 11 <= 3) {
                            amount_1 = 0.0;
                            value_158 = 0;
                            value_161 = -1;
                            wide_89 = 0xFFFFFFFF;
                            value_159 = 0;
                            amount_3 = 0.0;
                            *(double *)&value_157 = 0.0;
                            goto LABEL_564;
                        }
                        *(uint64 *)&wide_88 = (char *)pointer_24 + 15;
                        *((uint64 *)&wide_88 + 1) = value_63 - 15;
                        pointer_35 = (int16 *)((char *)pointer_24 + 15);
                        value_160 = value_63 - 15;
                        *(double *)&value_157 = *(float *)((char *)pointer_24 + 11);
                        if (value_63 - 15 <= 3) {
                            value_158 = 0;
                            value_161 = -1;
                            amount_1 = 0.0;
                            wide_89 = 0xFFFFFFFF;
                            value_159 = 0;
                            amount_3 = 0.0;
                            goto LABEL_564;
                        }
                        *(uint64 *)&wide_88 = (char *)pointer_24 + 19;
                        *((uint64 *)&wide_88 + 1) = value_63 - 19;
                        pointer_35 = (int16 *)((char *)pointer_24 + 19);
                        value_160 = value_63 - 19;
                        amount_11 = *(float *)((char *)pointer_24 + 15);
                        if (value_63 - 19 <= 1) {
                            value_158 = 0;
                            value_161 = -1;
                            wide_89 = 0xFFFFFFFF;
                            value_159 = 0;
                            amount_3 = 0.0;
                            goto LABEL_565;
                        }
                        *(uint64 *)&wide_88 = (char *)pointer_24 + 21;
                        *((uint64 *)&wide_88 + 1) = value_63 - 21;
                        pointer_35 = (int16 *)((char *)pointer_24 + 21);
                        value_160 = value_63 - 21;
                        vector_27 = vector_2;
                        vector_27.m128_f32[0] = (float)((float)*(uint16 *)((char *)pointer_24 + 19) * 0.000015258789) * 6.2831855;
                        vector_28 = vector_27;
                        vector_28.m128_f32[0] = vector_27.m128_f32[0] + -6.2831855;
                        vector_1 = v_cmpltss((Vec128)0x40490FDBu, vector_27);
                        amount_3 = v_blendvps(vector_27, vector_28, vector_1).m128_f32[0] * 0.5;
                        if (value_63 - 21 <= 2) {
                            amount_1 = 0.0;
                            value_158 = 0;
                            value_161 = -1;
                            wide_89 = 0xFFFFFFFF;
                            value_159 = 0;
                            goto LABEL_565;
                        }
                        *(uint64 *)&wide_88 = pointer_24 + 12;
                        *((uint64 *)&wide_88 + 1) = value_63 - 24;
                        pointer_35 = pointer_24 + 12;
                        value_160 = value_63 - 24;
                        value_124 = *(uint16 *)((char *)pointer_24 + 21) | (*((uint8 *)pointer_24 + 23) << 16);
                        if (value_63 - 24 <= 2)
                            break;
                        *(uint64 *)&wide_88 = (char *)pointer_24 + 27;
                        *((uint64 *)&wide_88 + 1) = value_63 - 27;
                        pointer_35 = (int16 *)((char *)pointer_24 + 27);
                        value_160 = value_63 - 27;
                        value_123 = (uint16)pointer_24[12] | (*((uint8 *)pointer_24 + 26) << 16);
                        if (value_63 - 27 <= 2) {
                            amount_1 = 0.0;
                            value_161 = -1;
                            value_158 = 0;
                            goto LABEL_596;
                        }
                        value_161 = 0;
                        *(uint64 *)&wide_88 = pointer_24 + 15;
                        *((uint64 *)&wide_88 + 1) = value_63 - 30;
                        pointer_35 = pointer_24 + 15;
                        value_160 = value_63 - 30;
                        value_127 = *(uint16 *)((char *)pointer_24 + 27) | (*((uint8 *)pointer_24 + 29) << 16);
                        HIGH32(amount_1) = vector_2.m128_i32[1];
                        *(float *)&amount_1 = (float)value_127;
                        LOW8(value_127) = 1;
                        value_158 = value_127;
                        value_159 = LOW32(amount_1);
                    LABEL_566:
                        ((long (*)())sincos)(&value_153, &value_154, amount_3, amount_1, *(double *)vector_1.m128_u64, *(double *)&wide_1);
                        vector_26 = (Vec128)value_154;
                        vector_25 = (Vec128)value_153;
                        *(uint64 *)&wide_1 = value_159;
                        vector_25.m128_f32[0] = *(double *)&value_153;
                        vector_26.m128_f32[0] = *(double *)&value_154;
                        vector_1.m128_i32[1] = vector_2.m128_i32[1];
                        vector_1.m128_f32[0] = (float)value_123;
                        *((float *)pointer_25 - 7) = (float)value_123;
                        *((uint32 *)pointer_25 - 6) = wide_1;
                        if ((value_120 & 8) != 0) {
                            LOW32(wide_1) = 0x7FFFFFFF;
                            DWORD1(wide_1) = 0x7FFFFFFF;
                            DWORD2(wide_1) = 0x7FFFFFFF;
                            HIGH32(wide_1) = 0x7FFFFFFF;
                            vector_1 = v_cmpltss((Vec128)(*(uint128 *)&vector_25 & wide_1), (Vec128)0xDA24260u);
                            value_125 = value_124 & 0xFFF | v_blendvps(vector_25, (Vec128)0xDA24260u, vector_1).m128_u32[0] & 0xFFFFF000;
                            vector_26.m128_i32[0] =
                                (value_124 >> 12) | v_blendvps(vector_26, (Vec128)0xDA24260u,
                                                               v_cmpltss((Vec128)(*(uint128 *)&vector_26 & wide_1), (Vec128)0xDA24260u))
                                                            .m128_u32[0] &
                                                        0xFFFFF000;
                        } else {
                            value_125 = vector_25.m128_i32[0];
                        }
                        amount_1 = amount_10;
                        value_25 = (uint8)value_158 == 0;
                        *((uint32 *)pointer_25 - 5) = value_125;
                        *((uint32 *)pointer_25 - 4) = vector_26.m128_i32[0];
                        *(double *)(pointer_25 - 52) = amount_1;
                        if (value_25)
                            goto LABEL_572;
                        if (value_160 <= 1) {
                            value_161 = -1;
                            wide_89 = 0xFFFFFFFF;
                        LABEL_572:
                            wide_70 = value_157;
                            *((uint32 *)pointer_25 - 3) = 0;
                            *(uint64 *)(pointer_25 - 44) = wide_70;
                            goto LABEL_573;
                        }
                        pointer_27 = pointer_35 + 1;
                        value_126 = value_160 - 2;
                        *(uint64 *)&wide_88 = pointer_35 + 1;
                        *((uint64 *)&wide_88 + 1) = value_160 - 2;
                        if (pointer_35)
                            amount_7 = (double)*pointer_35;
                        else
                            amount_7 = 0.0;
                        amount_1 = *(double *)&value_157;
                        amount_8 = amount_7 / 100.0;
                        *((float *)pointer_25 - 3) = amount_8;
                        *(double *)(pointer_25 - 44) = amount_1;
                        if (value_126 > 1) {
                            amount_1 = amount_11;
                            pointer_24 = pointer_35 + 2;
                            value_63 = value_160 - 4;
                            *(uint64 *)&wide_88 = pointer_35 + 2;
                            *((uint64 *)&wide_88 + 1) = value_160 - 4;
                            amount_9 = (double)pointer_35[1] / 100.0;
                            *((float *)pointer_25 - 2) = amount_9;
                            *(double *)(pointer_25 - 36) = amount_1;
                            if (value_63 >= 2) {
                                pointer_24 = pointer_35 + 3;
                                *(uint64 *)&wide_88 = pointer_35 + 3;
                                *((uint64 *)&wide_88 + 1) = value_160 - 6;
                                amount_5 = (double)pointer_35[2];
                                value_63 = value_160 - 6;
                            } else {
                                amount_5 = 0.0;
                                value_161 = -1;
                                wide_89 = 0xFFFFFFFF;
                            }
                            goto LABEL_574;
                        }
                        value_161 = -1;
                        pointer_35 = pointer_27;
                        value_160 = value_126;
                        wide_89 = 0xFFFFFFFF;
                    LABEL_573:
                        amount_4 = amount_11;
                        pointer_24 = pointer_35;
                        value_63 = value_160;
                        *((uint32 *)pointer_25 - 2) = 0;
                        *(double *)(pointer_25 - 36) = amount_4;
                        amount_5 = 0.0;
                    LABEL_574:
                        ++value_155;
                        amount_6 = amount_5 / 100.0;
                        *((float *)pointer_25 - 1) = amount_6;
                        pointer_25 += 64;
                        if (!--value_156)
                            goto LABEL_385;
                    }
                    amount_1 = 0.0;
                    value_158 = 0;
                    value_161 = -1;
                    value_123 = 0;
                LABEL_596:
                    wide_89 = 0xFFFFFFFF;
                    value_159 = 0;
                    goto LABEL_566;
                }
            LABEL_453:
                LOW32(wide_89) = -1;
            LABEL_365:
                BYTE2(ymmword_4F4EFB2.m256_f32[1]) = 0;
            LABEL_385:
                value_38 = wide_89;
                if (!(uint32)wide_89 && *((uint64 *)&wide_88 + 1))
                    goto LABEL_12;
            LABEL_387:
                if (value_38)
                    goto LABEL_12;
                if (realtime_leave_state_v1003 == 0 && realtime_room_mode_v1003 == 2) {
                    realtime_last_packet_at_v1003 = arg_2;
                    online_protocol_block_4ef63bd = realtime_peer_record_v1003;
                    online_protocol_byte_4ef62f3 = 1;
                    long_4ef63d0 = arg_2;
                    send_realtime_join_packet_cd3c0();
                    return;
                }
                if (realtime_leave_state_v1003 != 0 || realtime_room_mode_v1003 != 4) {
                    if (realtime_room_mode_v1003 == 3) {
                        if (realtime_leave_state_v1003 != 1) {
                            if (realtime_leave_state_v1003)
                                return;
                            value_68 = online_protocol_int_4f4d610;
                            value_69 = arg_2;
                            goto LABEL_423;
                        }
                        value_68 = online_protocol_int_4f4d610;
                        value_69 = arg_2;
                        if (online_protocol_int_4f4d610 != realtime_acknowledged_tick_v1003) {
                        LABEL_423:
                            realtime_last_packet_at_v1003 = value_69;
                            memset(&realtime_acknowledged_tick_v1003, 0, 0x534C8u);
                            realtime_acknowledged_tick_v1003 = value_68;
                            realtime_acknowledge_base_v1003 = -1;
                            block_4ef83c4 = block_aea840;
                            block_4ef83e4 = block_aeb420;
                            block_4ef8404 = block_aebe00;
                            block_4ef8424 = block_ae8aa0;
                            block_4ef8444 = block_ae9980;
                            block_4ef8464 = block_ae9100;
                            block_4ef8484 = block_aea280;
                            block_4ef84a4 = block_aeb100;
                            block_4ef84c4 = block_aecb80;
                            block_4ef84e4 = block_aeb440;
                            block_4ef8504 = block_aeb460;
                            block_4ef8524 = block_aea860;
                            block_4ef8544 = block_aec0c0;
                            block_4ef8564 = block_ae99a0;
                            block_4ef8584 = block_aec860;
                            block_4ef85a4 = block_ae8dc0;
                            block_4ef85c4 = block_ab8b70;
                            block_4ef85d4 = block_ab9590;
                            block_4ef85e4 = block_ab7080;
                            reliable_queue_free_count_v1003 = 280;
                            memset(&online_protocol_data_4ef63f0, 255, 0x800u);
                            realtime_leave_state_v1003 = 1;
                            is_realtime_room_locked_v1003 = 0;
                            amount_2 = 0.0;
                            wide_79 = 0u;
                            *(uint64 *)&wide_80 = 0;
                            wide_83 = 0u;
                            wide_81 = 0u;
                            wide_82 = 0u;
                            LOW32(wide_79) = 1;
                            online_protocol_byte_4ef62f0 = realtime_peer_record_v1003;
                            BYTE4(wide_79) = realtime_peer_record_v1003;
                            BYTE5(wide_79) = LOW8(ymmword_4F4EFB2.m256_f32[0]);
                            *((uint64 *)&wide_80 + 1) = (char *)&ymmword_4F4EFB2.m256_f32[3] + 2;
                            if (realtime_receive_reply_v1003)
                                amount_2 =
                                    realtime_receive_reply_v1003(realtime_send_context_v1003, &wide_79, 0.0, AS_DOUBLE(0x4000500060007LL));
                            long_4ef63d8 = arg_2;
                            memset(&keepalive_packet_buffer_v1003, 0, 0x3498u);
                            LOW8(ymmword_4F4A178.m256_f32[3]) = 7;
                            *(uint64 *)&realtime_join_name_v1003 = arg_2;
                            build_keepalive_packet_c94f0();
                            realtime_packet = build_realtime_packet_c9790(&realtime_send_buffer_v1003, 0x494u, &wide_88);
                            if (realtime_packet < 0) {
                                ++realtime_change_count_v1003;
                            } else if (realtime_send_function_v1003) {
                                ((long (*)())realtime_send_function_v1003)(realtime_send_context_v1003, &realtime_send_buffer_v1003,
                                                                           (uint32)realtime_packet, amount_2, AS_DOUBLE(0x4000500060007LL),
                                                                           AS_DOUBLE(0xC000D000E000FLL), 5.562841676417384e-308);
                            }
                            return;
                        }
                    } else if (realtime_leave_state_v1003 != 1 || online_protocol_int_4f4d610 != realtime_acknowledged_tick_v1003) {
                        return;
                    }
                    ++realtime_packets_base_count_v1003;
                    value_160 = HIGH16(realtime_receive_gap_v1003);
                    LOW32(pointer_35) = realtime_room_number_v1003;
                    value_70 = 5LL * BYTE2(realtime_receive_gap_v1003);
                    if (*((uint8 *)&clock_sample_table_v1003[319] + 20 * BYTE2(realtime_receive_gap_v1003) + 2)) {
                        text_11 = (char *)&clock_sample_table_v1003[319] + 20 * BYTE2(realtime_receive_gap_v1003);
                        if (*(uint16 *)text_11 == (uint16)value_160) {
                            *((uint8 *)&clock_sample_table_v1003[319] + 20 * BYTE2(realtime_receive_gap_v1003) + 2) = 0;
                            ++online_protocol_long_4f4a0c8;
                            value_71 = 0;
                            current_reliable_queue_head_v1003 = reliable_queue_head_v1003;
                            if (reliable_queue_head_v1003) {
                                LOW32(wide_4) = 1;
                                DWORD1(wide_4) = 1;
                                DWORD2(wide_4) = 1;
                                HIGH32(wide_4) = 1;
                                text_12 = (char *)&clock_sample_table_v1003[325] + 4 * value_70 + 4;
                                for (i = 0; i < current_reliable_queue_head_v1003; ++i) {
                                    value_73 = (uint8)text_11[3];
                                    if (!text_11[3])
                                        goto LABEL_406;
                                    if ((uint8)value_73 < 4u) {
                                        value_74 = 0;
                                        value_75 = 0;
                                        do {
                                        LABEL_420:
                                            value_78 = *(uint16 *)&text_11[2 * value_74++ + 4] ==
                                                       *((uint16 *)&clock_sample_table_v1003[965] + i + 1);
                                            value_75 |= value_78;
                                        } while (value_73 != value_74);
                                        goto LABEL_421;
                                    }
                                    if ((uint8)value_73 >= 0x20u) {
                                        wide_5 = 0u;
                                        wide_6 = 0u;
                                        value_76 = 0;
                                        wide_7 = 0u;
                                        wide_8 = 0u;
                                        wide_9 = 0u;
                                        wide_10 = 0u;
                                        wide_11 = 0u;
                                        wide_12 = 0u;
                                        value_74 = (uint32)value_73 & 0xFFFFFFE0;
                                        vector_3 = v_pbroadcastw((Vec128) * ((uint16 *)&clock_sample_table_v1003[965] + i + 1));
                                        do {
                                            vector_4 = v256_pmovzxwd(v_pcmpeqw(vector_3, *(Vec128 *)&text_12[value_76 - 48]));
                                            *(uint64 *)&wide_13 = vector_4.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_13 + 1) = vector_4.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_14 = vector_4.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_14 + 1) = vector_4.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_4.m256i_i8 = wide_13;
                                            *(uint128 *)&vector_4.m256i_u64[2] = wide_14;
                                            *(uint64 *)&wide_15 = wide_5 | wide_13;
                                            *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_5 + 1) | vector_4.m256i_i64[1];
                                            *(uint64 *)&wide_16 = wide_6 | wide_14;
                                            *((uint64 *)&wide_16 + 1) = *((uint64 *)&wide_6 + 1) | vector_4.m256i_i64[3];
                                            wide_5 = wide_15;
                                            wide_6 = wide_16;
                                            vector_5 = v256_pmovzxwd(v_pcmpeqw(vector_3, *(Vec128 *)&text_12[value_76 - 32]));
                                            *(uint64 *)&wide_17 = vector_5.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_17 + 1) = vector_5.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_18 = vector_5.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_18 + 1) = vector_5.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_5.m256i_i8 = wide_17;
                                            *(uint128 *)&vector_5.m256i_u64[2] = wide_18;
                                            *(uint64 *)&wide_19 = wide_7 | wide_17;
                                            *((uint64 *)&wide_19 + 1) = *((uint64 *)&wide_7 + 1) | vector_5.m256i_i64[1];
                                            *(uint64 *)&wide_20 = wide_8 | wide_18;
                                            *((uint64 *)&wide_20 + 1) = *((uint64 *)&wide_8 + 1) | vector_5.m256i_i64[3];
                                            wide_7 = wide_19;
                                            wide_8 = wide_20;
                                            vector_6 = v256_pmovzxwd(v_pcmpeqw(vector_3, *(Vec128 *)&text_12[value_76 - 16]));
                                            *(uint64 *)&wide_21 = vector_6.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_21 + 1) = vector_6.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_22 = vector_6.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_22 + 1) = vector_6.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_6.m256i_i8 = wide_21;
                                            *(uint128 *)&vector_6.m256i_u64[2] = wide_22;
                                            *(uint64 *)&wide_23 = wide_9 | wide_21;
                                            *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_9 + 1) | vector_6.m256i_i64[1];
                                            *(uint64 *)&wide_24 = wide_10 | wide_22;
                                            *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_10 + 1) | vector_6.m256i_i64[3];
                                            wide_9 = wide_23;
                                            wide_10 = wide_24;
                                            vector_7 = v_pcmpeqw(vector_3, *(Vec128 *)&text_12[value_76]);
                                            value_76 += 64;
                                            vector_8 = v256_pmovzxwd(vector_7);
                                            *(uint64 *)&wide_25 = vector_8.m256i_i64[0] & 0x100000001LL;
                                            *((uint64 *)&wide_25 + 1) = vector_8.m256i_i64[1] & 0x100000001LL;
                                            *(uint64 *)&wide_26 = vector_8.m256i_i64[2] & 0x100000001LL;
                                            *((uint64 *)&wide_26 + 1) = vector_8.m256i_i64[3] & 0x100000001LL;
                                            *(uint128 *)vector_8.m256i_i8 = wide_25;
                                            *(uint128 *)&vector_8.m256i_u64[2] = wide_26;
                                            *(uint64 *)&wide_27 = wide_11 | wide_25;
                                            *((uint64 *)&wide_27 + 1) = *((uint64 *)&wide_11 + 1) | vector_8.m256i_i64[1];
                                            *(uint64 *)&wide_28 = wide_12 | wide_26;
                                            *((uint64 *)&wide_28 + 1) = *((uint64 *)&wide_12 + 1) | vector_8.m256i_i64[3];
                                            wide_11 = wide_27;
                                            wide_12 = wide_28;
                                        } while ((uint32)value_73 >> 5 << 6 != value_76);
                                        wide_29 = JOIN128(*((uint64 *)&wide_7 + 1), wide_19) | JOIN128(*((uint64 *)&wide_5 + 1), wide_15);
                                        wide_30 = JOIN128(*((uint64 *)&wide_8 + 1), wide_20) | JOIN128(*((uint64 *)&wide_6 + 1), wide_16);
                                        *(uint64 *)&wide_33 = wide_23 | wide_19 | wide_15;
                                        *((uint64 *)&wide_33 + 1) = *((uint64 *)&wide_9 + 1) | *((uint64 *)&wide_29 + 1);
                                        *(uint64 *)&wide_34 = wide_24 | wide_20 | wide_16;
                                        *((uint64 *)&wide_34 + 1) = *((uint64 *)&wide_10 + 1) | *((uint64 *)&wide_30 + 1);
                                        wide_31 = wide_33;
                                        wide_32 = wide_34;
                                        *(uint64 *)&wide_35 = wide_27 | wide_33;
                                        *((uint64 *)&wide_35 + 1) = *((uint64 *)&wide_11 + 1) | *((uint64 *)&wide_31 + 1);
                                        *(uint64 *)&wide_36 = wide_28 | wide_34;
                                        *((uint64 *)&wide_36 + 1) = *((uint64 *)&wide_12 + 1) | *((uint64 *)&wide_32 + 1);
                                        vector_9 = (Vec128)(wide_35 | wide_36 |
                                                            *(uint128 *)&PUT_DOWN(
                                                                v_shufps((Vec128)(wide_35 | wide_36), (Vec128)(wide_35 | wide_36), 238)));
                                        value_75 = vector_9.m128_i32[0] | v_shufps(vector_9, vector_9, 85).m128_u32[0];
                                        if ((uint32)value_74 == (uint32)value_73)
                                            goto LABEL_421;
                                        if ((value_73 & 0x1C) == 0)
                                            goto LABEL_420;
                                    } else {
                                        value_74 = 0;
                                        value_75 = 0;
                                    }
                                    vector_10 = (Vec128)value_75;
                                    value_77 = value_74;
                                    value_74 = (uint32)value_73 & 0xFFFFFFFC;
                                    vector_11 = v_pbroadcastw((Vec128) * ((uint16 *)&clock_sample_table_v1003[965] + i + 1));
                                    do {
                                        vector_12 = (Vec128) * (uint64 *)&text_11[2 * value_77 + 4];
                                        value_77 += 4;
                                        *(uint128 *)&vector_10 |=
                                            *(uint128 *)&PUT_DOWN(v_pmovzxwd(v_pcmpeqw(vector_12, vector_11))) & wide_4;
                                    } while (value_74 != value_77);
                                    vector_13 = (Vec128)(*(uint128 *)&vector_10 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_10, 238)));
                                    value_75 = vector_13.m128i_i32[0] | v_pshufd(vector_13, 85).m128i_u32[0];
                                    if ((uint32)value_74 != (uint32)value_73)
                                        goto LABEL_420;
                                LABEL_421:
                                    if (value_75) {
                                        reliable_queue_free_count_v1003_2 = (uint16)reliable_queue_free_count_v1003;
                                        value_79 = *((uint16 *)&clock_sample_table_v1003[959] + i + 1);
                                        ++reliable_queue_free_count_v1003;
                                        *((uint16 *)&clock_sample_table_v1003[1070] + reliable_queue_free_count_v1003_2 + 2) = value_79;
                                        continue;
                                    }
                                LABEL_406:
                                    value_72 = value_71++;
                                    *((uint16 *)&clock_sample_table_v1003[959] + value_72 + 1) =
                                        *((uint16 *)&clock_sample_table_v1003[959] + i + 1);
                                    *((uint8 *)&clock_sample_table_v1003[971] + value_72 + 2) =
                                        *((uint8 *)&clock_sample_table_v1003[971] + i + 2);
                                    clock_sample_table_v1003[value_72 + 975] = clock_sample_table_v1003[i + 975];
                                    *((uint16 *)&clock_sample_table_v1003[965] + value_72 + 1) =
                                        *((uint16 *)&clock_sample_table_v1003[965] + i + 1);
                                    current_reliable_queue_head_v1003 = reliable_queue_head_v1003;
                                }
                            }
                            reliable_queue_head_v1003 = value_71;
                        }
                    }
                    LOW32(wide_37) = 1;
                    DWORD1(wide_37) = 1;
                    DWORD2(wide_37) = 1;
                    HIGH32(wide_37) = 1;
                    value_86 = 0;
                    value_87 = value_160 - 1;
                    do {
                        value_88 = (int)pointer_35;
                        if (_bittest(&value_88, value_86)) {
                            if (*((uint8 *)&clock_sample_table_v1003[319] + 20 * (uint8)(value_160 + ~(uint8)value_86) + 2)) {
                                text_15 = (char *)&clock_sample_table_v1003[319] + 20 * (uint8)(value_160 + ~(uint8)value_86);
                                if (*(uint16 *)text_15 == (uint16)value_160 + ~(uint16)value_86) {
                                    *((uint8 *)&clock_sample_table_v1003[319] + 20 * (uint8)(value_160 + ~(uint8)value_86) + 2) = 0;
                                    ++online_protocol_long_4f4a0c8;
                                    value_89 = 0;
                                    current_reliable_queue_head_v1003_2 = reliable_queue_head_v1003;
                                    if (reliable_queue_head_v1003) {
                                        value_90 = 0;
                                        text_16 = (char *)&clock_sample_table_v1003[319] + 20 * value_87 + 4;
                                        while (2) {
                                            value_92 = (uint8)text_15[3];
                                            if (!text_15[3])
                                                goto LABEL_463;
                                            if ((uint8)value_92 < 4u) {
                                                value_93 = 0;
                                                value_94 = 0;
                                                goto LABEL_477;
                                            }
                                            if ((uint8)value_92 >= 0x20u) {
                                                wide_38 = 0u;
                                                wide_39 = 0u;
                                                value_95 = 0;
                                                wide_40 = 0u;
                                                wide_41 = 0u;
                                                wide_42 = 0u;
                                                wide_43 = 0u;
                                                wide_44 = 0u;
                                                wide_45 = 0u;
                                                value_93 = (uint32)value_92 & 0xFFFFFFE0;
                                                vector_14 =
                                                    v_pbroadcastw((Vec128) * ((uint16 *)&clock_sample_table_v1003[965] + value_90 + 1));
                                                do {
                                                    vector_15 = v256_pmovzxwd(v_pcmpeqw(vector_14, *(Vec128 *)&text_16[value_95]));
                                                    *(uint64 *)&wide_46 = vector_15.m256i_i64[0] & 0x100000001LL;
                                                    *((uint64 *)&wide_46 + 1) = vector_15.m256i_i64[1] & 0x100000001LL;
                                                    *(uint64 *)&wide_47 = vector_15.m256i_i64[2] & 0x100000001LL;
                                                    *((uint64 *)&wide_47 + 1) = vector_15.m256i_i64[3] & 0x100000001LL;
                                                    *(uint128 *)vector_15.m256i_i8 = wide_46;
                                                    *(uint128 *)&vector_15.m256i_u64[2] = wide_47;
                                                    *(uint64 *)&wide_48 = wide_38 | wide_46;
                                                    *((uint64 *)&wide_48 + 1) = *((uint64 *)&wide_38 + 1) | vector_15.m256i_i64[1];
                                                    *(uint64 *)&wide_49 = wide_39 | wide_47;
                                                    *((uint64 *)&wide_49 + 1) = *((uint64 *)&wide_39 + 1) | vector_15.m256i_i64[3];
                                                    wide_38 = wide_48;
                                                    wide_39 = wide_49;
                                                    vector_16 = v256_pmovzxwd(v_pcmpeqw(vector_14, *(Vec128 *)&text_16[value_95 + 16]));
                                                    *(uint64 *)&wide_50 = vector_16.m256i_i64[0] & 0x100000001LL;
                                                    *((uint64 *)&wide_50 + 1) = vector_16.m256i_i64[1] & 0x100000001LL;
                                                    *(uint64 *)&wide_51 = vector_16.m256i_i64[2] & 0x100000001LL;
                                                    *((uint64 *)&wide_51 + 1) = vector_16.m256i_i64[3] & 0x100000001LL;
                                                    *(uint128 *)vector_16.m256i_i8 = wide_50;
                                                    *(uint128 *)&vector_16.m256i_u64[2] = wide_51;
                                                    *(uint64 *)&wide_52 = wide_40 | wide_50;
                                                    *((uint64 *)&wide_52 + 1) = *((uint64 *)&wide_40 + 1) | vector_16.m256i_i64[1];
                                                    *(uint64 *)&wide_53 = wide_41 | wide_51;
                                                    *((uint64 *)&wide_53 + 1) = *((uint64 *)&wide_41 + 1) | vector_16.m256i_i64[3];
                                                    wide_40 = wide_52;
                                                    wide_41 = wide_53;
                                                    vector_17 = v256_pmovzxwd(v_pcmpeqw(vector_14, *(Vec128 *)&text_16[value_95 + 32]));
                                                    *(uint64 *)&wide_54 = vector_17.m256i_i64[0] & 0x100000001LL;
                                                    *((uint64 *)&wide_54 + 1) = vector_17.m256i_i64[1] & 0x100000001LL;
                                                    *(uint64 *)&wide_55 = vector_17.m256i_i64[2] & 0x100000001LL;
                                                    *((uint64 *)&wide_55 + 1) = vector_17.m256i_i64[3] & 0x100000001LL;
                                                    *(uint128 *)vector_17.m256i_i8 = wide_54;
                                                    *(uint128 *)&vector_17.m256i_u64[2] = wide_55;
                                                    *(uint64 *)&wide_56 = wide_42 | wide_54;
                                                    *((uint64 *)&wide_56 + 1) = *((uint64 *)&wide_42 + 1) | vector_17.m256i_i64[1];
                                                    *(uint64 *)&wide_57 = wide_43 | wide_55;
                                                    *((uint64 *)&wide_57 + 1) = *((uint64 *)&wide_43 + 1) | vector_17.m256i_i64[3];
                                                    wide_42 = wide_56;
                                                    wide_43 = wide_57;
                                                    vector_18 = v_pcmpeqw(vector_14, *(Vec128 *)&text_16[value_95 + 48]);
                                                    value_95 += 64;
                                                    vector_19 = v256_pmovzxwd(vector_18);
                                                    *(uint64 *)&wide_58 = vector_19.m256i_i64[0] & 0x100000001LL;
                                                    *((uint64 *)&wide_58 + 1) = vector_19.m256i_i64[1] & 0x100000001LL;
                                                    *(uint64 *)&wide_59 = vector_19.m256i_i64[2] & 0x100000001LL;
                                                    *((uint64 *)&wide_59 + 1) = vector_19.m256i_i64[3] & 0x100000001LL;
                                                    *(uint128 *)vector_19.m256i_i8 = wide_58;
                                                    *(uint128 *)&vector_19.m256i_u64[2] = wide_59;
                                                    *(uint64 *)&wide_60 = wide_44 | wide_58;
                                                    *((uint64 *)&wide_60 + 1) = *((uint64 *)&wide_44 + 1) | vector_19.m256i_i64[1];
                                                    *(uint64 *)&wide_61 = wide_45 | wide_59;
                                                    *((uint64 *)&wide_61 + 1) = *((uint64 *)&wide_45 + 1) | vector_19.m256i_i64[3];
                                                    wide_44 = wide_60;
                                                    wide_45 = wide_61;
                                                } while ((uint32)value_92 >> 5 << 6 != value_95);
                                                wide_62 = JOIN128(*((uint64 *)&wide_40 + 1), wide_52) |
                                                          JOIN128(*((uint64 *)&wide_38 + 1), wide_48);
                                                wide_63 = JOIN128(*((uint64 *)&wide_41 + 1), wide_53) |
                                                          JOIN128(*((uint64 *)&wide_39 + 1), wide_49);
                                                *(uint64 *)&wide_66 = wide_56 | wide_52 | wide_48;
                                                *((uint64 *)&wide_66 + 1) = *((uint64 *)&wide_42 + 1) | *((uint64 *)&wide_62 + 1);
                                                *(uint64 *)&wide_67 = wide_57 | wide_53 | wide_49;
                                                *((uint64 *)&wide_67 + 1) = *((uint64 *)&wide_43 + 1) | *((uint64 *)&wide_63 + 1);
                                                wide_64 = wide_66;
                                                wide_65 = wide_67;
                                                *(uint64 *)&wide_68 = wide_60 | wide_66;
                                                *((uint64 *)&wide_68 + 1) = *((uint64 *)&wide_44 + 1) | *((uint64 *)&wide_64 + 1);
                                                *(uint64 *)&wide_69 = wide_61 | wide_67;
                                                *((uint64 *)&wide_69 + 1) = *((uint64 *)&wide_45 + 1) | *((uint64 *)&wide_65 + 1);
                                                vector_20 = (Vec128)(wide_68 | wide_69 |
                                                                     *(uint128 *)&PUT_DOWN(v_shufps((Vec128)(wide_68 | wide_69),
                                                                                                    (Vec128)(wide_68 | wide_69), 238)));
                                                value_94 = vector_20.m128_i32[0] | v_shufps(vector_20, vector_20, 85).m128_u32[0];
                                                if ((uint32)value_93 != (uint32)value_92) {
                                                    if ((value_92 & 0x1C) == 0)
                                                        goto LABEL_477;
                                                    goto LABEL_474;
                                                }
                                            } else {
                                                value_93 = 0;
                                                value_94 = 0;
                                            LABEL_474:
                                                vector_21 = (Vec128)value_94;
                                                value_96 = value_93;
                                                value_93 = (uint32)value_92 & 0xFFFFFFFC;
                                                vector_22 =
                                                    v_pbroadcastw((Vec128) * ((uint16 *)&clock_sample_table_v1003[965] + value_90 + 1));
                                                do {
                                                    vector_23 = (Vec128) * (uint64 *)&text_16[2 * value_96];
                                                    value_96 += 4;
                                                    *(uint128 *)&vector_21 |=
                                                        *(uint128 *)&PUT_DOWN(v_pmovzxwd(v_pcmpeqw(vector_23, vector_22))) & wide_37;
                                                } while (value_93 != value_96);
                                                vector_24 =
                                                    (Vec128)(*(uint128 *)&vector_21 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_21, 238)));
                                                value_94 = vector_24.m128i_i32[0] | v_pshufd(vector_24, 85).m128i_u32[0];
                                                if ((uint32)value_93 != (uint32)value_92) {
                                                    do {
                                                    LABEL_477:
                                                        value_97 = *(uint16 *)&text_16[2 * value_93++] ==
                                                                   *((uint16 *)&clock_sample_table_v1003[965] + value_90 + 1);
                                                        value_94 |= value_97;
                                                    } while (value_92 != value_93);
                                                }
                                            }
                                            if (value_94) {
                                                reliable_queue_free_count_v1003_3 = (uint16)reliable_queue_free_count_v1003;
                                                value_98 = *((uint16 *)&clock_sample_table_v1003[959] + value_90 + 1);
                                                ++reliable_queue_free_count_v1003;
                                                *((uint16 *)&clock_sample_table_v1003[1070] + reliable_queue_free_count_v1003_3 + 2) =
                                                    value_98;
                                                goto LABEL_464;
                                            }
                                        LABEL_463:
                                            value_91 = value_89++;
                                            *((uint16 *)&clock_sample_table_v1003[959] + value_91 + 1) =
                                                *((uint16 *)&clock_sample_table_v1003[959] + value_90 + 1);
                                            *((uint8 *)&clock_sample_table_v1003[971] + value_91 + 2) =
                                                *((uint8 *)&clock_sample_table_v1003[971] + value_90 + 2);
                                            clock_sample_table_v1003[value_91 + 975] = clock_sample_table_v1003[value_90 + 975];
                                            *((uint16 *)&clock_sample_table_v1003[965] + value_91 + 1) =
                                                *((uint16 *)&clock_sample_table_v1003[965] + value_90 + 1);
                                            current_reliable_queue_head_v1003_2 = reliable_queue_head_v1003;
                                        LABEL_464:
                                            if (++value_90 >= (uint64)current_reliable_queue_head_v1003_2)
                                                break;
                                            continue;
                                        }
                                    }
                                    reliable_queue_head_v1003 = value_89;
                                }
                            }
                        }
                        ++value_86;
                        --value_87;
                    } while (value_86 != 32);
                    check_reliable_queue_room_cd5b0();
                    realtime_acknowledge_base_v1003_2 = realtime_acknowledge_base_v1003;
                    if (realtime_acknowledge_base_v1003 < 0) {
                        realtime_acknowledge_base_v1003 = (uint16)realtime_receive_gap_v1003;
                        realtime_acknowledge_bits_v1003 = 0;
                    } else {
                        value_99 = realtime_receive_gap_v1003 - realtime_acknowledge_base_v1003;
                        if ((int16)(realtime_receive_gap_v1003 - realtime_acknowledge_base_v1003) <= 0) {
                            if ((uint16)realtime_receive_gap_v1003 == (uint16)realtime_acknowledge_base_v1003)
                                goto LABEL_698;
                            if ((uint16)(realtime_acknowledge_base_v1003 - realtime_receive_gap_v1003) >= 0x21u) {
                                ++online_protocol_long_4f4a0c0;
                                return;
                            }
                            realtime_acknowledge_bits_v1003_2 = realtime_acknowledge_bits_v1003;
                            value_152 = realtime_acknowledge_base_v1003 - realtime_receive_gap_v1003 - 1;
                            if (_bittest(&realtime_acknowledge_bits_v1003_2, value_152)) {
                            LABEL_698:
                                ++online_protocol_long_4f4a0b8;
                                return;
                            }
                            LOW32(value_160) = 0;
                            realtime_acknowledge_bits_v1003 |= 1 << value_152;
                            ++HIGH32(realtime_reliable_counters_v1003);
                            goto LABEL_491;
                        }
                        value_100 = value_99 + (uint32)realtime_reliable_counters_v1003;
                        LOW32(realtime_reliable_counters_v1003) = value_100;
                        value_101 = ++HIGH32(realtime_reliable_counters_v1003);
                        if (value_100 >= 0x1F4) {
                            value_102 = 0;
                            if (value_100 > value_101)
                                value_102 = 1000 * (value_100 - value_101) / value_100;
                            int_4ef6c44 = value_102;
                            realtime_reliable_counters_v1003 = 0;
                        }
                        realtime_acknowledge_base_v1003_2 = 0;
                        if (value_99 <= 0x20u)
                            realtime_acknowledge_base_v1003_2 =
                                ((uint64)(uint32)realtime_acknowledge_bits_v1003 << value_99) | (1LL << ((uint8)value_99 - 1));
                        realtime_acknowledge_bits_v1003 = realtime_acknowledge_base_v1003_2;
                        realtime_acknowledge_base_v1003 = (uint16)realtime_receive_gap_v1003;
                    }
                    LOW8(realtime_acknowledge_base_v1003_2) = 1;
                    LOW32(value_160) = realtime_acknowledge_base_v1003_2;
                LABEL_491:
                    current_realtime_last_sequence_v1003 = realtime_last_sequence_v1003;
                    LOW8(pointer_35) = realtime_own_slot_v1003;
                    if (!realtime_own_slot_v1003) {
                    LABEL_511:
                        value_110 = 0;
                        value_111 = 0;
                    LABEL_512:
                        value_112 = 128;
                        pointer_22 = &online_protocol_data_4f304b0;
                        do {
                            if (*((uint8 *)pointer_22 - 8) && *(pointer_22 - 3) == current_realtime_last_sequence_v1003) {
                                ++current_realtime_last_sequence_v1003;
                                *((uint8 *)pointer_22 - 8) = 0;
                                *((uint64 *)&wide_79 + ++value_110) = pointer_22;
                                ++value_111;
                                realtime_last_sequence_v1003 = current_realtime_last_sequence_v1003;
                                goto LABEL_512;
                            }
                            pointer_22 += 412;
                            --value_112;
                        } while (value_112);
                        online_protocol_long_4f4a0d8 += (int)value_110;
                        realtime_last_packet_at_v1003 = arg_2;
                        if (value_110) {
                            value_113 = value_111;
                            value_114 = 0;
                            do {
                                value_115 = *((uint64 *)&wide_79 + value_114 + 1);
                                wide_88 = 0u;
                                wide_89 = 0u;
                                wide_92 = 0u;
                                wide_90 = 0u;
                                wide_91 = 0u;
                                LOW32(wide_88) = 4;
                                *(uint64 *)&wide_91 = value_115;
                                if (*(uint8 *)value_115 == 27)
                                    is_realtime_room_locked_v1003 = (AT(uint32, value_115, 8) >> 2) & 1;
                                if (realtime_receive_reply_v1003)
                                    realtime_receive_reply_v1003(realtime_send_context_v1003, &wide_88, 0.0, AS_DOUBLE(0x100000001LL));
                                ++value_114;
                            } while (value_113 != value_114);
                        }
                        *(uint64 *)&wide_3 = 0;
                        wide_87 = 0u;
                        wide_85 = 0u;
                        wide_86 = 0u;
                        wide_84 = 0u;
                        current_realtime_peer_record_v1003_4 = 0u;
                        switch (realtime_room_mode_v1003) {
                        case 6:
                            current_realtime_peer_record_v1003_3 = realtime_peer_record_v1003;
                            value_146 = BYTE2(ymmword_4F4EFB2.m256_f32[1]);
                            value_147 = 0;
                            if (BYTE2(ymmword_4F4EFB2.m256_f32[1])) {
                                pointer_34 = (int128 *)((char *)&ymmword_4F4EFB2.m256_f32[3] + 2);
                                value_148 = 0;
                                do {
                                    value_149 = *(uint8 *)pointer_34;
                                    if (clock_sample_table_v1003[value_149 + 52] == -1 ||
                                        current_realtime_peer_record_v1003_3 > clock_sample_table_v1003[value_149 + 52]) {
                                        clock_sample_table_v1003[value_149 + 52] = current_realtime_peer_record_v1003_3;
                                        if (value_148 != value_147) {
                                            wide_72 = pointer_34[9];
                                            value_150 = 20LL * value_147;
                                            *(uint128 *)&clock_sample_table_v1003[value_150 + 45502] = pointer_34[8];
                                            *(uint128 *)&clock_sample_table_v1003[value_150 + 45504] = wide_72;
                                            wide_73 = pointer_34[1];
                                            wide_3 = *pointer_34;
                                            wide_75 = pointer_34[3];
                                            wide_74 = pointer_34[2];
                                            wide_77 = pointer_34[5];
                                            wide_76 = pointer_34[4];
                                            wide_78 = pointer_34[7];
                                            *(uint128 *)&clock_sample_table_v1003[value_150 + 45498] = pointer_34[6];
                                            *(uint128 *)&clock_sample_table_v1003[value_150 + 45500] = wide_78;
                                            *(uint128 *)&clock_sample_table_v1003[value_150 + 45494] = wide_76;
                                            *(uint128 *)&clock_sample_table_v1003[value_150 + 45496] = wide_77;
                                            *(uint128 *)((char *)0x58D90LL + (uint64)&clock_sample_table_v1003[value_150]) = wide_74;
                                            *(uint128 *)((char *)0x58D90LL + (uint64)&clock_sample_table_v1003[value_150] + 16) = wide_75;
                                            *(uint128 *)&clock_sample_table_v1003[value_150 + 45486] = wide_3;
                                            *(uint128 *)&clock_sample_table_v1003[value_150 + 45488] = wide_73;
                                            value_146 = BYTE2(ymmword_4F4EFB2.m256_f32[1]);
                                        }
                                        ++value_147;
                                    }
                                    ++value_148;
                                    pointer_34 += 10;
                                } while (value_148 < value_146);
                            }
                            if ((value_147 != 0) | (uint8)value_160) {
                                LOW32(wide_84) = 3;
                                *(uint64 *)&current_realtime_peer_record_v1003_4 = current_realtime_peer_record_v1003_3;
                                BYTE5(wide_84) = value_147;
                                *(uint64 *)&wide_85 = (char *)&ymmword_4F4EFB2.m256_f32[3] + 2;
                                goto LABEL_693;
                            }
                            return;
                        case 9:
                            realtime_leave_state_v1003 = 3;
                            wide_88 = 0u;
                            wide_89 = 0u;
                            wide_92 = 0u;
                            wide_90 = 0u;
                            wide_91 = 0u;
                            LOW32(wide_88) = 6;
                            value_67 = (void (*)(int64, int128 *, double))realtime_receive_reply_v1003;
                            if (realtime_receive_reply_v1003) {
                                current_realtime_send_context_v1003 = realtime_send_context_v1003;
                                pointer_18 = &wide_88;
                                goto LABEL_393;
                            }
                            return;
                        case 10:
                            record_clock_sample_cd530(realtime_peer_record_v1003, *(int64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2),
                                                      arg_2);
                            return;
                        case 11:
                        case 15:
                            if (realtime_peer_record_v1003 >= (uint64)realtime_server_clock_v1003 || realtime_server_clock_v1003 == -1) {
                                realtime_server_clock_v1003 = realtime_peer_record_v1003;
                                LOW32(wide_84) = 5;
                                *(uint64 *)&current_realtime_peer_record_v1003_4 = realtime_peer_record_v1003;
                                BYTE5(wide_84) = BYTE2(ymmword_4F4EFB2.m256_f32[1]);
                                *((uint64 *)&wide_85 + 1) = (char *)&ymmword_4F4EFB2.m256_f32[3] + 2;
                                goto LABEL_693;
                            }
                            return;
                        case 12:
                            LOW32(wide_84) = 7;
                            BYTE4(wide_84) = realtime_peer_record_v1003;
                            *(uint64 *)&current_realtime_peer_record_v1003_4 = *(uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[1] + 2);
                            *(uint64 *)&wide_87 = &ymmword_4F4EFB2.m256_f32[4];
                            WORD4(wide_87) = HIGH16(ymmword_4F4EFB2.m256_f32[3]);
                            goto LABEL_693;
                        case 13:
                            LOW32(wide_84) = 8;
                            *(uint64 *)&current_realtime_peer_record_v1003_4 = realtime_peer_record_v1003;
                            BYTE5(wide_84) = BYTE2(ymmword_4F4EFB2.m256_f32[1]);
                            *((uint64 *)&wide_86 + 1) = (char *)&ymmword_4F4EFB2.m256_f32[2] + 2;
                        LABEL_693:
                            value_67 = (void (*)(int64, int128 *, double))realtime_receive_reply_v1003;
                            if (!realtime_receive_reply_v1003)
                                return;
                            current_realtime_send_context_v1003 = realtime_send_context_v1003;
                            pointer_18 = &wide_84;
                            break;
                        case 14:
                            current_realtime_peer_record_v1003_2 = realtime_peer_record_v1003;
                            LOW32(wide_84) = 7;
                            if (realtime_peer_record_v1003) {
                                value_141 = (void (*)(int64, int128 *))realtime_receive_reply_v1003;
                                pointer_33 = (uint64 *)((char *)&ymmword_4F4EFB2.m256_f32[3] + 2);
                                value_142 = 0;
                                do {
                                    value_143 = *((uint16 *)pointer_33 - 2);
                                    value_144 = *pointer_33;
                                    BYTE4(wide_84) = *((uint8 *)pointer_33 - 8);
                                    value_145 = *((uint16 *)pointer_33 - 3);
                                    *(uint64 *)&current_realtime_peer_record_v1003_4 = value_144;
                                    *(uint64 *)&wide_87 = (char *)&clock_sample_table_v1003[45517] + value_145;
                                    WORD4(wide_87) = value_143;
                                    if (value_141) {
                                        value_141(realtime_send_context_v1003, &wide_84);
                                        value_141 = (void (*)(int64, int128 *))realtime_receive_reply_v1003;
                                        current_realtime_peer_record_v1003_2 = realtime_peer_record_v1003;
                                    } else {
                                        value_141 = 0;
                                    }
                                    ++value_142;
                                    pointer_33 += 2;
                                } while (value_142 < current_realtime_peer_record_v1003_2);
                            }
                            return;
                        default:
                            return;
                        }
                        goto LABEL_393;
                    }
                    value_103 = 0;
                    while (1) {
                        value_104 = *((uint16 *)&clock_sample_table_v1003[44665] + value_103 + 3);
                        if ((uint16)(value_104 - current_realtime_last_sequence_v1003) > 0x3FFu)
                            goto LABEL_509;
                        value_105 = 0;
                        LOW32(value_106) = -1;
                        pointer_21 = &online_protocol_data_4f304aa;
                        value_107 = -1;
                        value_108 = 0;
                        do {
                            if (*((uint8 *)pointer_21 - 2)) {
                                if (*pointer_21 == value_104)
                                    value_108 = 1;
                                if ((int)value_106 < 0 ||
                                    (int16)(*pointer_21 - WORD1(clock_sample_table_v1003[103 * (uint32)value_106 + 29771])) > 0)
                                    LOW32(value_106) = value_105;
                            } else if (value_107 < 0) {
                                value_107 = value_105;
                            }
                            ++value_105;
                            pointer_21 += 412;
                        } while (value_105 != 128);
                        if (value_108)
                            goto LABEL_509;
                        if (value_107 < 0) {
                            value_106 = (int)value_106;
                            ++online_protocol_long_4f4a0e0;
                            if ((int16)(WORD1(clock_sample_table_v1003[103 * (int)value_106 + 29771]) -
                                        current_realtime_last_sequence_v1003) <= (int16)(value_104 - current_realtime_last_sequence_v1003))
                                goto LABEL_509;
                        } else {
                            value_106 = (uint32)value_107;
                        }
                        value_109 = 103 * value_106;
                        LOW8(clock_sample_table_v1003[value_109 + 29771]) = 1;
                        WORD1(clock_sample_table_v1003[value_109 + 29771]) = value_104;
                        memcpy(&clock_sample_table_v1003[103 * value_106 + 29772], &clock_sample_table_v1003[102 * value_103 + 44668],
                               0x330u);
                        current_realtime_last_sequence_v1003 = realtime_last_sequence_v1003;
                        LOW8(pointer_35) = realtime_own_slot_v1003;
                    LABEL_509:
                        if (value_103 + 1 < (uint8)pointer_35) {
                            value_8 = value_103++ < 7;
                            if (value_8)
                                continue;
                        }
                        goto LABEL_511;
                    }
                }
                realtime_leave_state_v1003 = 2;
                online_protocol_byte_4ef62f1 = realtime_peer_record_v1003;
                online_protocol_block_4ef62f4 = online_protocol_data_4f4efb2;
                online_protocol_block_4ef6314 = online_protocol_data_4f4efd2;
                online_protocol_block_4ef6334 = online_protocol_data_4f4eff2;
                online_protocol_block_4ef6354 = online_protocol_block_4f4f012;
                online_protocol_block_4ef6374 = online_protocol_block_4f4f032;
                *(uint128 *)ymmword_4EF6394.m256_f32 = *(uint128 *)ymmword_4F4F052.m256_f32;
                *(uint128 *)((char *)&ymmword_4EF6394.m256_f32[2] + 1) = *(uint128 *)((char *)&ymmword_4F4F052.m256_f32[2] + 1);
                *(uint128 *)((char *)&ymmword_4EF6394.m256_f32[6] + 1) = *(uint128 *)((char *)&ymmword_4F4F052.m256_f32[6] + 1);
                *(uint64 *)&wide_3 = 0;
                *(uint64 *)&wide_79 = 2;
                wide_80 = 0u;
                wide_83 = 0u;
                wide_81 = 0u;
                wide_82 = 0u;
                WORD3(wide_79) = realtime_peer_record_v1003;
                value_67 = (void (*)(int64, int128 *, double))realtime_receive_reply_v1003;
                *((uint64 *)&wide_79 + 1) = &online_protocol_block_4ef62f4;
                if (realtime_receive_reply_v1003) {
                    current_realtime_send_context_v1003 = realtime_send_context_v1003;
                    pointer_18 = &wide_79;
                LABEL_393:
                    value_67(current_realtime_send_context_v1003, pointer_18, *(double *)&wide_3);
                }
                return;
            default:
                if (!(uint32)wide_89)
                    LOW32(wide_89) = -4;
                goto LABEL_385;
            }
        case 24:
            if (value_7 == 1) {
                LOW16(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_187:
                wide_80 = 0xFFFFFFFF;
                BYTE2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                WORD2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                goto LABEL_220;
            }
            *(uint64 *)&wide_79 = pointer_2 + 3;
            *((uint64 *)&wide_79 + 1) = value_7 - 2;
            LOW8(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 5);
            if (value_7 == 2) {
                *(uint16 *)((char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 1) = 0;
            LABEL_175:
                WORD2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
            LABEL_196:
                wide_80 = 0xFFFFFFFF;
                goto LABEL_220;
            }
            *(uint64 *)&wide_79 = (char *)pointer_2 + 7;
            *((uint64 *)&wide_79 + 1) = value_7 - 3;
            BYTE1(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 6);
            if (value_7 == 3)
                goto LABEL_187;
            *(uint64 *)&wide_79 = pointer_2 + 4;
            *((uint64 *)&wide_79 + 1) = value_7 - 4;
            BYTE2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = *((uint8 *)pointer_2 + 7);
            if ((uint16)value_7 <= 5u)
                goto LABEL_175;
            value_28 = value_7 - 6;
            *((uint64 *)&wide_79 + 1) = value_28;
            value_29 = (uint16)pointer_2[4];
            WORD2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = value_29;
            if (value_29 >= 0x1E1) {
                WORD2(clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669]) = 0;
                *(uint64 *)&wide_80 = 4294967290LL;
                *((uint64 *)&wide_80 + 1) = "blob size";
            LABEL_269:
                wide_89 = wide_80;
                value_38 = wide_80;
                goto LABEL_387;
            }
            if ((uint32)value_28 < (uint32)value_29)
                goto LABEL_265;
            text_5 = (char *)(pointer_2 + 5);
            *(uint64 *)&wide_79 = &text_5[value_29];
            *((uint64 *)&wide_79 + 1) = value_28 - value_29;
            memcpy((char *)&clock_sample_table_v1003[102 * (uint64)pointer_1 + 44669] + 6, text_5, value_29);
            goto LABEL_220;
        default:
            LOW32(wide_80) = -5;
            goto LABEL_267;
        }
    }
}

// Takes per player values from a server table into the roster.
void update_player_pings_c6c30(uint32 arg_1) {
    int current_session_member_count_v1003;
    int64 value_1, value_4;
    int16 value_2, value_3;
    char *text_1;

    if ((uint32)online_session_status_v1003 == 2 && (uint32)online_packet_header_v1003 == (uint32)own_session_member_id_v1003 &&
        20 * BYTE4(online_packet_header_v1003) + 8 == arg_1 && arg_1 >= 9) {
        text_1 = (char *)&online_packet_header_v1003 + 8;
        current_session_member_count_v1003 = session_member_count_v1003;
        value_1 = 32LL * (uint32)session_member_count_v1003;
        do {
            if (current_session_member_count_v1003 > 0 && *(uint16 *)text_1 != 0) {
                value_4 = 0;
                while (*(uint16 *)((char *)&session_member_slots_v1003 + value_4) != *(uint16 *)text_1) {
                    value_4 += 32;
                    if (value_1 == value_4)
                        goto LABEL_9;
                }
                value_2 = (uint8)text_1[3];
                value_3 = 4 * value_2;
                if (value_2 == 255)
                    value_3 = -1;
                *(uint16 *)((char *)&session_member_slots_v1003 + value_4 + 2) = value_3;
            }
        LABEL_9:
            text_1 += 20;
        } while (text_1 < &online_receive_buffer_v1003[arg_1 + 8]);
    }
}

extern Vec256 ymmword_4EF5CAC;
extern Vec256 ymmword_4497840;
extern Vec256 ymmword_4497820;
extern Vec256 ymmword_4EF5C8C;

// Handles server chat, notices, errors and login messages.
void handle_server_message_c6d20(int arg_1, int64 arg_2, int64 arg_3) {
    uint32 value_1, value_19, value_20, value_33, current_notice_queue_read_count_v1003_2;
    int64 value_2, value_3, value_4, value_5, value_9, value_10, value_15, i, value_18, j, value_22, value_23, value_31, value_34;
    int64 value_36, value_38, value_46, value_47, value_48, value_49;
    int16 value_6, value_16;
    bool value_7, value_26, value_27, value_41, value_44;
    char value_8, value_11, value_25, value_29, value_40;
    int value_12, value_13, value_14, value_17, value_21, current_realtime_event_stage_v1003, current_notice_queue_read_count_v1003,
        value_32, value_35, value_37, value_42, value_45;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20;
    uint64 value_24, value_28, value_39, value_43;
    uint8 value_30;
    double amount_1;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5;
    char *text;
    char *text_2;
    char *text_3;
    uint64 *current_online_player_data_v1003;
    uint16 *pointer_1;
    uint16 *pointer_2;
    char *text_1;
    char *game_color_name;
    char *text_4;
    char *text_5;
    char *text_6;
    uint8 *pointer_3;
    char *text_7;
    uint128 buffer_1[2];

    if (arg_1 == 41) {
        if ((uint32)online_session_status_v1003 == 2) {
            value_1 = BYTE4(online_packet_header_v1003);
            if ((uint32)online_packet_header_v1003 == LOW32(ymmword_4497820.m256_f32[6]) && BYTE4(online_packet_header_v1003) < 0x21u &&
                20 * BYTE4(online_packet_header_v1003) + 8 == (uint32)arg_2) {
                pthread_mutex_lock(&online_state_lock_v1003);
                if (received_roster_version_v1003 != LOW32(ymmword_4497820.m256_f32[6])) {
                    memset(&online_player_data_v1003, 0, 0x80800u);
                    received_roster_version_v1003 = LOW32(ymmword_4497820.m256_f32[6]);
                    avatar_download_hold_v1003 = 0;
                }
                value_2 = 2500;
                if ((uint64)(arg_3 - last_server_message_at_v1003) < 0x9C4)
                    value_2 = arg_3 - last_server_message_at_v1003;
                value_3 = server_message_stamp_v1003 + value_2;
                server_message_stamp_v1003 = value_3;
                last_server_message_at_v1003 = arg_3;
                value_49 = value_3;
                if (value_1) {
                    value_4 = value_3;
                    value_5 = 0;
                    value_48 = value_1;
                    do {
                        *(uint64 *)((char *)&vector_1.m256_f32[1] + 1) = 0;
                        *(uint64 *)vector_1.m256_f32 = 0;
                        value_15 = 20 * value_5;
                        value_16 = *(uint16 *)&online_receive_buffer_v1003[20 * value_5 + 16];
                        if ((uint8)(online_receive_buffer_v1003[20 * value_5 + 24] - 48) < 0xAu ||
                            (uint8)(online_receive_buffer_v1003[20 * value_5 + 24] - 65) < 0x1Au) {
                            LOW8(vector_1.m256_f32[0]) = online_receive_buffer_v1003[20 * value_5 + 24];
                            if ((uint8)(online_receive_buffer_v1003[value_15 + 25] - 65) < 0x1Au ||
                                (uint8)(online_receive_buffer_v1003[value_15 + 25] - 48) < 0xAu) {
                                BYTE1(vector_1.m256_f32[0]) = online_receive_buffer_v1003[value_15 + 25];
                                if ((uint8)(online_receive_buffer_v1003[value_15 + 26] - 65) < 0x1Au ||
                                    (uint8)(online_receive_buffer_v1003[value_15 + 26] - 48) < 0xAu) {
                                    BYTE2(vector_1.m256_f32[0]) = online_receive_buffer_v1003[value_15 + 26];
                                    if ((uint8)(online_receive_buffer_v1003[value_15 + 27] - 65) < 0x1Au ||
                                        (uint8)(online_receive_buffer_v1003[value_15 + 27] - 48) < 0xAu) {
                                        HIGH8(vector_1.m256_f32[0]) = online_receive_buffer_v1003[value_15 + 27];
                                        if ((uint8)(online_receive_buffer_v1003[value_15 + 28] - 65) < 0x1Au ||
                                            (uint8)(online_receive_buffer_v1003[value_15 + 28] - 48) < 0xAu) {
                                            LOW8(vector_1.m256_f32[1]) = online_receive_buffer_v1003[value_15 + 28];
                                            if ((uint8)(online_receive_buffer_v1003[value_15 + 29] - 65) < 0x1Au ||
                                                (uint8)(online_receive_buffer_v1003[value_15 + 29] - 48) < 0xAu) {
                                                BYTE1(vector_1.m256_f32[1]) = online_receive_buffer_v1003[value_15 + 29];
                                                if ((uint8)(online_receive_buffer_v1003[value_15 + 30] - 65) < 0x1Au ||
                                                    (uint8)(online_receive_buffer_v1003[value_15 + 30] - 48) < 0xAu) {
                                                    BYTE2(vector_1.m256_f32[1]) = online_receive_buffer_v1003[value_15 + 30];
                                                    if ((uint8)(online_receive_buffer_v1003[value_15 + 31] - 65) < 0x1Au ||
                                                        (uint8)(online_receive_buffer_v1003[value_15 + 31] - 48) < 0xAu) {
                                                        HIGH8(vector_1.m256_f32[1]) = online_receive_buffer_v1003[value_15 + 31];
                                                        if ((uint8)(online_receive_buffer_v1003[value_15 + 32] - 65) < 0x1Au ||
                                                            (uint8)(online_receive_buffer_v1003[value_15 + 32] - 48) < 0xAu) {
                                                            LOW8(vector_1.m256_f32[2]) = online_receive_buffer_v1003[value_15 + 32];
                                                            if ((uint8)(online_receive_buffer_v1003[value_15 + 33] - 65) < 0x1Au ||
                                                                (uint8)(online_receive_buffer_v1003[value_15 + 33] - 48) < 0xAu) {
                                                                BYTE1(vector_1.m256_f32[2]) = online_receive_buffer_v1003[value_15 + 33];
                                                                if ((uint8)(online_receive_buffer_v1003[value_15 + 34] - 65) < 0x1Au ||
                                                                    (uint8)(online_receive_buffer_v1003[value_15 + 34] - 48) < 0xAu) {
                                                                    BYTE2(vector_1.m256_f32[2]) =
                                                                        online_receive_buffer_v1003[value_15 + 34];
                                                                    if ((uint8)(online_receive_buffer_v1003[value_15 + 35] - 65) < 0x1Au ||
                                                                        (uint8)(online_receive_buffer_v1003[value_15 + 35] - 48) < 0xAu)
                                                                        HIGH8(vector_1.m256_f32[2]) =
                                                                            online_receive_buffer_v1003[value_15 + 35];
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
                        }
                        value_47 = 20 * value_5;
                        if (strlen((char *)&vector_1) != 12)
                            LOW8(vector_1.m256_f32[0]) = 0;
                        value_17 = -1;
                        current_online_player_data_v1003 = &online_player_data_v1003;
                        for (i = 0; i != 32; ++i) {
                            if (*(uint16 *)current_online_player_data_v1003 == value_16) {
                                if (!value_16)
                                    goto LABEL_42;
                                goto LABEL_77;
                            }
                            if (*(uint16 *)current_online_player_data_v1003) {
                                if (value_17 < 0 && (uint64)(value_4 - current_online_player_data_v1003[6]) >= 0xBB9)
                                    goto LABEL_59;
                            } else if (value_17 < 0 || *((uint16 *)&online_state_lock_v1003 + 8224 * (uint32)value_17 + 48)) {
                            LABEL_59:
                                value_17 = i;
                            }
                            current_online_player_data_v1003 += 2056;
                        }
                        if (!value_16 || value_17 < 0)
                            goto LABEL_42;
                        i = (uint32)value_17;
                        pointer_1 = (uint16 *)((char *)&online_state_lock_v1003 + 16448 * (uint32)value_17 + 96);
                        if (*pointer_1 == value_16)
                            value_18 = *((uint64 *)&online_state_lock_v1003 + 2056 * (uint32)value_17 + 19);
                        else
                            value_18 = 0;
                        memset(pointer_1, 0, 0x4040u);
                        *pointer_1 = value_16;
                        *((uint32 *)pointer_1 + 2) = 0xFFFFFF;
                        *((uint64 *)pointer_1 + 7) = value_18;
                        value_4 = value_49;
                        *((uint64 *)pointer_1 + 6) = value_49;
                    LABEL_77:
                        pointer_2 = (uint16 *)((char *)&online_state_lock_v1003 + 16448 * i + 96);
                        if (*((uint8 *)&online_state_lock_v1003 + 16448 * i + 101) &&
                            strcmp((char *)&online_state_lock_v1003 + 16448 * i + 116, (char *)&vector_1)) {
                            if (*pointer_2 == value_16)
                                value_9 = *((uint64 *)&online_state_lock_v1003 + 2056 * i + 19);
                            else
                                value_9 = 0;
                            memset(pointer_2, 0, 0x4040u);
                            *pointer_2 = value_16;
                            *((uint64 *)&online_state_lock_v1003 + 2056 * i + 19) = value_9;
                            value_4 = value_49;
                        }
                        value_10 = *(uint64 *)vector_1.m256_f32;
                        *(uint64 *)((char *)&online_state_lock_v1003 + 16448 * i + 121) = *(uint64 *)((char *)&vector_1.m256_f32[1] + 1);
                        *(uint64 *)((char *)&online_state_lock_v1003 + 16448 * i + 116) = value_10;
                        value_11 = online_receive_buffer_v1003[value_47 + 18];
                        value_12 = (uint8)online_receive_buffer_v1003[value_47 + 20];
                        *((uint8 *)&online_state_lock_v1003 + 16448 * i + 101) = 1;
                        if ((uint8)value_11 >= 7u)
                            value_11 = 0;
                        value_13 = (uint8)online_receive_buffer_v1003[value_47 + 21];
                        value_14 = (uint8)online_receive_buffer_v1003[value_47 + 22];
                        *((uint8 *)&online_state_lock_v1003 + 16448 * i + 98) = value_11;
                        *((uint32 *)&online_state_lock_v1003 + 4112 * i + 26) = (value_12 << 16) | (value_13 << 8) | value_14;
                        *((uint64 *)&online_state_lock_v1003 + 2056 * i + 18) = value_4;
                    LABEL_42:
                        ++value_5;
                    } while (value_5 != value_48);
                }
                for (j = 0; j != 526336; j += 16448) {
                    if (*(uint16 *)((char *)&online_state_lock_v1003 + j + 96)) {
                        if ((uint64)(value_49 - *(uint64 *)((char *)&online_state_lock_v1003 + j + 144)) >= 0x1B59)
                            memset((char *)&online_state_lock_v1003 + j + 96, 0, 0x4040u);
                    }
                }
                pthread_mutex_unlock(&online_state_lock_v1003);
            }
        }
        return;
    }
    if ((arg_1 & 0xFE) != 0x26) {
        if (arg_1 != 31 || !(uint32)pending_social_request_v1003 || (uint16)online_packet_header_v1003 != social_request_token_v1003) {
            if (account_request_length_v1003 && (uint16)online_packet_header_v1003 == online_protocol_short_4ef4bd8) {
                if (arg_1 == 31) {
                    account_request_length_v1003 = 0;
                    account_request_payload_v1003 = 0;
                    account_request_payload_b_v1003 = 0;
                    account_request_payload_c_v1003 = 0;
                    account_request_payload_d_v1003 = 0u;
                    text = "VI2GETHER error";
                    if (BYTE2(online_packet_header_v1003) == 16)
                        text = "Too many requests";
                    snprintf(online_status_text_v1003, 0x60u, "%s", text);
                    online_status_revision_v1003 = 0;
                    log_printf_7eef0("vi2gether: %s", text);
                    value_8 = 1;
                    if (online_menu_revision_v1003 != -1)
                        value_8 = online_menu_revision_v1003 + 1;
                    online_menu_revision_v1003 = value_8;
                    online_status_revision_v1003 = value_8;
                LABEL_27:
                    if (login_state_v1003 != 4)
                        build_login_qr_code_cd780(0);
                } else if ((arg_1 == 35) != (account_request_type_v1003 != 32)) {
                    account_request_length_v1003 = 0;
                    account_request_payload_v1003 = 0;
                    account_request_payload_b_v1003 = 0;
                    account_request_payload_c_v1003 = 0;
                    account_request_payload_d_v1003 = 0u;
                    if (arg_1 == 35) {
                        if (BYTE2(online_packet_header_v1003) || !BYTE8(online_packet_header_v1003) || online_protocol_data_4ef5c8b ||
                            LOW32(ymmword_4EF5C8C.m256_f32[0]) != 1886680168 || HIGH8(ymmword_4EF5CAC.m256_f32[7])) {
                        LABEL_125:
                            build_login_qr_code_cd780(0);
                            text_5 = "VI2GETHER error";
                            text_6 = "Discord login is not available on this server";
                            if (BYTE2(online_packet_header_v1003) == 18)
                                text_5 = "Server busy, try again";
                            if (BYTE2(online_packet_header_v1003) != 20)
                                text_6 = text_5;
                            set_online_status_text_c0b50(text_6);
                        } else {
                            value_24 = 8;
                            while (1) {
                                value_25 = online_receive_buffer_v1003[value_24 + 8];
                                if (!value_25)
                                    break;
                                value_26 = (uint8)(value_25 - 48) < 0xAu || (uint8)(value_25 - 65) < 0x1Au;
                                if (value_26) {
                                    value_27 = value_24++ < 0x13;
                                    if (value_27)
                                        continue;
                                }
                                if (!value_26)
                                    goto LABEL_125;
                                break;
                            }
                            value_28 = 20;
                            while (1) {
                                value_29 = online_receive_buffer_v1003[value_28 + 8];
                                if (!value_29)
                                    break;
                                value_30 = value_29 - 33;
                                if (value_30 <= 0x5Du) {
                                    value_27 = value_28++ < 0x53;
                                    if (value_27)
                                        continue;
                                }
                                if (value_30 >= 0x5Eu)
                                    goto LABEL_125;
                                break;
                            }
                            ((char *)&online_status_text_v1003)[0] = 0;
                            int_4ef4b90 = server_packet_body_v1003;
                            *(uint64 *)login_link_code_v1003 = *((uint64 *)&online_packet_header_v1003 + 1);
                            login_qr_data_a_v1003 = server_packet_login_data_v1003;
                            amount_1 = *(double *)ymmword_4EF5CAC.m256_f32;
                            value_31 = 300000;
                            if (WORD2(online_packet_header_v1003))
                                value_31 = 1000LL * WORD2(online_packet_header_v1003);
                            login_qr_data_b_v1003 = server_packet_name_data_v1003;
                            login_code_expires_at_v1003 = arg_3 + value_31;
                            account_poll_at_v1003 = arg_3 + 2000;
                            build_login_qr_code_cd780(2);
                            log_printf_7eef0("vi2gether: login code received", amount_1);
                        }
                    } else {
                        switch (BYTE2(online_packet_header_v1003)) {
                        case 1:
                            return;
                        case 2:
                            if (login_state_v1003 == 2)
                                build_login_qr_code_cd780(3);
                            return;
                        case 3:
                            if (!(uint32)sanitize_player_name_c1a70(&vector_1, (int64)&ymmword_4EF5C8C.m256_f32[3], 24))
                                strcpy((char *)&vector_1, "Player");
                            value_39 = 0;
                            online_protocol_long_4ef4b28 = *(uint64 *)&vector_1.m256_f32[4];
                            login_file_record_v1003 = *(uint128 *)vector_1.m256_f32;
                            account_identity_block_v1003 = server_packet_body_v1003;
                            is_logged_in_v1003 = 1;
                            HIGH32(account_request_state_v1003) = 0;
                            published_session_id_v1003 = online_session_id_v1003;
                            break;
                        case 4:
                            text_7 = "The code expired, try again";
                            if (account_request_type_v1003 == 34)
                                text_7 = "Log in with Discord again";
                            goto LABEL_161;
                        case 5:
                            reset_discord_login_c0a10("Discord login failed, try again");
                            return;
                        default:
                            if (account_request_type_v1003 != 34)
                                goto LABEL_27;
                            text_7 = "Log in with Discord again";
                        LABEL_161:
                            reset_discord_login_c0a10(text_7);
                            return;
                        }
                        while (1) {
                            value_40 = online_receive_buffer_v1003[value_39 + 64];
                            if (!value_40)
                                break;
                            value_41 = 1;
                            if ((uint8)(value_40 - 97) >= 0x1Au && (uint8)(value_40 - 48) >= 0xAu)
                                value_41 = value_40 == 95 || value_40 == 46;
                            value_42 = value_39 + 1;
                            if (value_41) {
                                value_27 = value_39++ < 0x1F;
                                if (value_27)
                                    continue;
                            }
                            LOW32(value_39) = 0;
                            if (value_41)
                                LOW32(value_39) = value_42;
                            break;
                        }
                        LOW32(value_43) = 0;
                        snprintf(&account_display_name_v1003, 0x21u, "%.*s", value_39, (char *)&ymmword_4EF5CAC.m256_f32[1]);
                        if (server_packet_avatar_hash_v1003 &&
                            ((uint8)(server_packet_avatar_hash_v1003 - 97) < 6u || (uint8)(server_packet_avatar_hash_v1003 - 48) < 0xAu)) {
                            if (server_packet_hash_next_v1003) {
                                if ((uint8)(server_packet_hash_next_v1003 - 48) < 0xAu ||
                                    (((uint8)(server_packet_hash_next_v1003 - 95) < 8u) &
                                     (0xFDu >> (server_packet_hash_next_v1003 - 95))) == 1) {
                                    value_43 = 2;
                                    pointer_3 = &online_protocol_data_4ef5cda;
                                    while (*pointer_3) {
                                        value_44 = (uint8)(*pointer_3 - 97) < 6u || (uint8)(*pointer_3 - 48) < 0xAu;
                                        value_45 = value_43 + 1;
                                        if (value_44) {
                                            ++pointer_3;
                                            value_27 = value_43++ < 0x21;
                                            if (value_27)
                                                continue;
                                        }
                                        LOW32(value_43) = 0;
                                        if (value_44)
                                            LOW32(value_43) = value_45;
                                        break;
                                    }
                                }
                            } else {
                                LOW32(value_43) = 1;
                            }
                        }
                        value_46 = 0;
                        snprintf(&account_avatar_hash_v1003, 0x24u, "%.*s", value_43, &server_packet_avatar_hash_v1003);
                        *(uint64 *)&account_discord_id_v1003 = *((uint64 *)&online_packet_header_v1003 + 1);
                        if (WORD2(online_packet_header_v1003))
                            value_46 = time(0) + 3600LL * WORD2(online_packet_header_v1003);
                        *((uint64 *)&account_discord_id_v1003 + 1) = value_46;
                        request_account_avatar_cdb80();
                        save_login_file_cdd00(1);
                        build_login_qr_code_cd780(4);
                        ((char *)&online_status_text_v1003)[0] = 0;
                        if (BYTE2(ymmword_4497820.m256_f32[5]) == 19) {
                            BYTE2(ymmword_4497820.m256_f32[5]) = 0;
                            BYTE2(ymmword_4497840.m256_f32[5]) = 0;
                        }
                        log_printf_7eef0("vi2gether: logged in with Discord as '%s'", &vector_1);
                    }
                }
            }
            return;
        }
    LABEL_30:
        if ((uint16)online_packet_header_v1003 == social_request_token_v1003) {
            LOW32(pending_social_request_v1003) = 0;
            if (BYTE2(online_packet_header_v1003) != 0 || arg_1 != 38) {
                text_2 = "Message not sent";
                text_3 = "Too many messages, wait a moment";
                if (BYTE2(online_packet_header_v1003) == 5)
                    text_2 = "Join a session first";
                if (BYTE2(online_packet_header_v1003) != 16)
                    text_3 = text_2;
                show_online_notice_ce190(text_3);
            }
        }
        return;
    }
    if (arg_1 != 39) {
        if (!(uint32)pending_social_request_v1003)
            return;
        goto LABEL_30;
    }
    value_6 = WORD2(online_packet_header_v1003);
    BYTE5(buffer_1[1]) = 0;
    WORD3(buffer_1[1]) = 0;
    strcpy((char *)buffer_1, "VI2GETHER Moderation");
    if (WORD2(online_packet_header_v1003)) {
        value_7 = 0;
        if ((uint32)online_session_status_v1003 != 2)
            return;
    } else {
        value_7 = (HIGH32(online_packet_header_v1003) ^ 0x76726553 | *(uint32 *)((char *)&online_packet_header_v1003 + 15) ^ 0x726576) == 0;
        if ((uint32)online_session_status_v1003 != 2)
            return;
    }
    if ((uint32)online_packet_header_v1003 == LOW32(ymmword_4497820.m256_f32[6]) &&
        (!WORD2(online_packet_header_v1003) || (uint32)sanitize_player_name_c1a70(buffer_1, (int64)&online_packet_header_v1003 + 12, 24)) &&
        (uint32)sanitize_chat_name_cdd90(&vector_1, (int64)&ymmword_4EF5C8C.m256_f32[4], 159)) {
        if (value_7) {
            value_19 = chat_message_count_v1003++;
            value_20 = value_19 % 0xA;
            value_21 = strlen((char *)&vector_1);
            current_realtime_event_stage_v1003 = realtime_event_stage_v1003;
            if (realtime_event_stage_v1003 == 8) {
                memmove(&online_protocol_data_4f88992, &online_protocol_data_4f88a5b, 0x57Fu);
                current_realtime_event_stage_v1003 = 7;
            }
            realtime_event_stage_v1003 = current_realtime_event_stage_v1003 + 1;
            snprintf((char *)&clock_sample_table_v1003[74984] + 201 * current_realtime_event_stage_v1003 + 2, 0xC9u, "%.*s", value_21,
                     (char *)&vector_1);
            wide_1 = *(uint128 *)vector_2.m256_f32;
            wide_2 = *(uint128 *)&vector_2.m256_f32[4];
            wide_4 = *(uint128 *)&vector_1.m256_f32[4];
            wide_3 = *(uint128 *)vector_1.m256_f32;
            wide_6 = *(uint128 *)&vector_3.m256_f32[4];
            wide_5 = *(uint128 *)vector_3.m256_f32;
            wide_8 = *(uint128 *)&vector_4.m256_f32[4];
            wide_7 = *(uint128 *)vector_4.m256_f32;
            value_22 = 185LL * value_20;
            strcpy((char *)&server_member_list_v1003 + value_22 + 212, "Server");
            *(uint128 *)((char *)&server_member_list_v1003 + value_22 + 268) = wide_1;
            *(uint128 *)((char *)&server_member_list_v1003 + value_22 + 284) = wide_2;
            wide_10 = *(uint128 *)&vector_5.m256_f32[4];
            wide_9 = *(uint128 *)vector_5.m256_f32;
            *(uint128 *)((char *)&server_member_list_v1003 + value_22 + 236) = wide_3;
            *(uint128 *)((char *)&server_member_list_v1003 + value_22 + 252) = wide_4;
            *(uint128 *)((char *)&server_member_list_v1003 + value_22 + 300) = wide_5;
            *(uint128 *)((char *)&server_member_list_v1003 + value_22 + 316) = wide_6;
            *(uint128 *)((char *)&server_member_list_v1003 + value_22 + 332) = wide_7;
            *(uint128 *)((char *)&server_member_list_v1003 + value_22 + 348) = wide_8;
            *(uint128 *)((char *)&server_member_list_v1003 + value_22 + 364) = wide_9;
            *(uint128 *)((char *)&server_member_list_v1003 + value_22 + 380) = wide_10;
            *((uint8 *)&server_member_list_v1003 + value_22 + 396) = 0;
            current_notice_queue_read_count_v1003 = notice_queue_read_count_v1003;
            if ((uint32)(notice_queue_read_count_v1003 - notice_queue_write_count_v1003) >= 6)
                ++notice_queue_write_count_v1003;
            value_23 = notice_queue_read_count_v1003 % 6u;
            online_notice_queue_v1003[value_23 + 1536] = 1;
            notice_queue_read_count_v1003 = current_notice_queue_read_count_v1003 + 1;
            snprintf(&online_notice_queue_v1003[(uint32)value_23 << 8], 0x100u, "~COLOR_GREY~Server~s~: %s", (char *)&vector_1);
            log_printf_7eef0("vi2gether: server line received");
        } else {
            wide_12 = *(uint128 *)&vector_2.m256_f32[4];
            wide_11 = *(uint128 *)vector_2.m256_f32;
            wide_14 = *(uint128 *)&vector_3.m256_f32[4];
            wide_13 = *(uint128 *)vector_3.m256_f32;
            wide_16 = *(uint128 *)&vector_4.m256_f32[4];
            wide_15 = *(uint128 *)vector_4.m256_f32;
            wide_18 = *(uint128 *)&vector_5.m256_f32[4];
            wide_17 = *(uint128 *)vector_5.m256_f32;
            value_32 = BYTE9(online_packet_header_v1003);
            value_33 = chat_message_count_v1003++;
            value_34 = *(uint64 *)&buffer_1[1];
            value_35 = BYTE8(online_packet_header_v1003);
            value_36 = 185LL * (value_33 % 0xA);
            value_37 = BYTE10(online_packet_header_v1003);
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 212) = buffer_1[0];
            wide_20 = *(uint128 *)&vector_1.m256_f32[4];
            wide_19 = *(uint128 *)vector_1.m256_f32;
            *(int64 *)((char *)&server_member_list_v1003 + value_36 + 228) = value_34;
            current_notice_queue_read_count_v1003_2 = notice_queue_read_count_v1003;
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 268) = wide_11;
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 284) = wide_12;
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 364) = wide_17;
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 380) = wide_18;
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 332) = wide_15;
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 348) = wide_16;
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 300) = wide_13;
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 316) = wide_14;
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 236) = wide_19;
            *(uint128 *)((char *)&server_member_list_v1003 + value_36 + 252) = wide_20;
            *((uint8 *)&server_member_list_v1003 + value_36 + 396) = value_6 == 0;
            if (current_notice_queue_read_count_v1003_2 - notice_queue_write_count_v1003 >= 6)
                ++notice_queue_write_count_v1003;
            value_38 = current_notice_queue_read_count_v1003_2 % 6;
            online_notice_queue_v1003[value_38 + 1536] = (value_6 == 0) + 1;
            notice_queue_read_count_v1003 = current_notice_queue_read_count_v1003_2 + 1;
            text_1 = &online_notice_queue_v1003[(uint32)value_38 << 8];
            if (value_6) {
                game_color_name = pick_game_color_name_cdfd0(value_37 | (value_35 << 16) | (uint32)(value_32 << 8));
                snprintf(text_1, 0x100u, "~COLOR_%s~%s~s~: %s", game_color_name, (char *)buffer_1, (char *)&vector_1);
                text_4 = &byte_a816a4;
            } else {
                snprintf(text_1, 0x100u, "~COLOR_RED~VI2GETHER Moderation:~s~ %s", (char *)&vector_1);
                text_4 = " (moderation)";
            }
            log_printf_7eef0("vi2gether: chat line received%s", text_4);
        }
    }
}

extern Vec256 ymmword_4F4A178;

// Builds a realtime packet and remembers its sequence number.
int64 build_keepalive_packet_c94f0(void) {
    int64 value_1, value_7, value_13, value_14, current_reliable_queue_extra_v1003, value_15, result, value_18, value_19, value_21,
        current_reliable_queue_extra_v1003_2;
    int16 realtime_acknowledge_base_v1003_2;
    float amount_1;
    int value_2, value_3, value_4, value_5, value_6, value_8, value_12, value_16, value_17, value_20;
    uint64 current_reliable_queue_head_v1003, value_11;
    uint8 value_9;
    bool value_10;
    int128 wide_1;
    uint8 buffer_1[20];
    char buffer_2[41];

    value_1 = (uint16)online_protocol_short_4ef6c2c;
    realtime_acknowledge_base_v1003_2 = -1;
    ++online_protocol_short_4ef6c2c;
    LOW32(ymmword_4F4A178.m256_f32[0]) = realtime_acknowledged_tick_v1003;
    LOW16(ymmword_4F4A178.m256_f32[1]) = value_1;
    if (realtime_acknowledge_base_v1003 >= 0)
        realtime_acknowledge_base_v1003_2 = realtime_acknowledge_base_v1003;
    HIGH16(ymmword_4F4A178.m256_f32[1]) = realtime_acknowledge_base_v1003_2;
    amount_1 = *(float *)&realtime_acknowledge_bits_v1003;
    if (realtime_acknowledge_base_v1003 < 0)
        amount_1 = 0.0;
    ymmword_4F4A178.m256_f32[2] = amount_1;
    BYTE1(ymmword_4F4A178.m256_f32[3]) = 0;
    build_realtime_packet_c9790(buffer_2, 0, &value_16);
    value_2 = BYTE1(ymmword_4F4A178.m256_f32[3]);
    value_18 = value_1;
    value_21 = 0;
    *(uint128 *)&buffer_1[4] = 0u;
    *(uint16 *)buffer_1 = value_1;
    current_reliable_queue_head_v1003 = (uint8)reliable_queue_head_v1003;
    buffer_1[2] = 1;
    value_4 = (1171 - value_17) >> 31;
    value_3 = (1171 - value_17) & ~value_4;
    LOW8(value_4) = 1;
    if (value_17 >= 1173)
        value_3 = 0;
    value_19 = 0;
    current_reliable_queue_extra_v1003_2 = reliable_queue_extra_v1003;
    value_5 = BYTE1(ymmword_4F4A178.m256_f32[3]);
    if (value_16 != -8)
        value_3 = 0;
    do {
        value_20 = value_4;
        if (current_reliable_queue_head_v1003 && (uint8)value_5 <= 7u) {
            value_7 = 0;
            while (1) {
                value_8 = *((uint16 *)&clock_sample_table_v1003[1140] + *((uint16 *)&clock_sample_table_v1003[959] + value_7 + 1) + 2);
                if (!current_reliable_queue_extra_v1003_2)
                    goto LABEL_21;
                value_9 = *((uint8 *)&clock_sample_table_v1003[971] + value_7 + 2);
                if ((uint32)value_19 != (value_9 == 0) && value_3 >= value_8) {
                    value_10 = value_9 < 3u;
                    value_11 = 100000;
                    if (value_10)
                        value_11 = 15000;
                    if (current_reliable_queue_extra_v1003_2 - clock_sample_table_v1003[value_7 + 975] >= value_11) {
                    LABEL_21:
                        value_12 = value_3 - value_8;
                        if (value_3 < value_8)
                            goto LABEL_10;
                        value_13 = value_21;
                        value_14 = (uint8)value_21;
                        LOW8(value_13) = value_21 + 1;
                        *((uint8 *)&clock_sample_table_v1003[971] + value_7 + 2) +=
                            *((uint8 *)&clock_sample_table_v1003[971] + value_7 + 2) < 3u;
                        value_21 = value_13;
                        current_reliable_queue_extra_v1003 = reliable_queue_extra_v1003;
                        clock_sample_table_v1003[value_7 + 975] = reliable_queue_extra_v1003;
                        current_reliable_queue_extra_v1003_2 = current_reliable_queue_extra_v1003;
                        LOW16(current_reliable_queue_extra_v1003) = *((uint16 *)&clock_sample_table_v1003[965] + value_7 + 1);
                        *(uint16 *)&buffer_1[2 * value_14 + 4] = current_reliable_queue_extra_v1003;
                        value_15 = BYTE1(ymmword_4F4A178.m256_f32[3]);
                        value_2 = BYTE1(ymmword_4F4A178.m256_f32[3]) + 1;
                        *((uint16 *)&clock_sample_table_v1003[42982] + BYTE1(ymmword_4F4A178.m256_f32[3]) + 3) =
                            current_reliable_queue_extra_v1003;
                        BYTE1(ymmword_4F4A178.m256_f32[3]) = value_2;
                        memcpy((char *)0x53F48LL + (uint64)&clock_sample_table_v1003[102 * value_15],
                               &clock_sample_table_v1003[102 * *((uint16 *)&clock_sample_table_v1003[959] + value_7 + 1) + 1211], 0x330u);
                        value_3 = value_12;
                    }
                }
                if (++value_7 >= current_reliable_queue_head_v1003)
                    break;
                value_5 = value_2;
                value_6 = value_2;
                if ((uint8)value_2 >= 8u)
                    goto LABEL_11;
            }
            value_6 = value_2;
        } else {
        LABEL_10:
            value_6 = value_5;
        }
    LABEL_11:
        value_19 = 1;
        value_5 = value_6;
        value_4 = 0;
    } while (((current_reliable_queue_extra_v1003_2 != 0) & (uint8)value_20) != 0);
    buffer_1[3] = value_21;
    wide_1 = *(uint128 *)buffer_1;
    result = 5LL * (uint8)value_18;
    *((uint32 *)&clock_sample_table_v1003[321] + result) = *(uint32 *)&buffer_1[16];
    *(uint128 *)((char *)&clock_sample_table_v1003[319] + 4 * result) = wide_1;
    ++online_protocol_long_4f4a0a8;
    return result;
}

extern Vec256 ymmword_4F4A178;

// Serialises players, events and entities into an outgoing realtime packet.
int64 build_realtime_packet_c9790(int64 arg_1, uint64 arg_2, int64 arg_3) {
    int64 result, value_2, value_9, value_13;
    uint64 value_1, value_3, value_4, value_5, current_realtime_join_name_v1003, value_6, value_7, value_8, value_10, value_11, value_12;
    int128 wide_1, wide_2;
    char value_14;
    int value_15; // rcx^4
    uint8 value_16;
    uint64 value_17;
    uint64 value_18;
    uint64 value_19;
    int128 wide_3;
    uint64 value_20;
    Vec128 vector_1;
    int32 value_21;
    Vec128 vector_2;
    Vec128 vector_3;
    int128 wide_4;
    int128 wide_5;
    double amount_1;
    double amount_2;
    double amount_3;
    uint64 value_22;
    uint64 value_23;
    uint64 value_24;
    uint64 value_25;
    uint64 value_26;
    float amount_4;
    uint64 value_27;
    float amount_5;
    uint64 value_28;
    float amount_6;
    Vec128 vector_4;
    int64 value_29;
    Vec128 vector_5;
    Vec128 vector_6;
    uint64 value_30;
    uint64 value_31;
    uint64 value_32;
    int64 value_33;
    uint64 value_34;
    Vec128 vector_7;
    int64 value_35;
    int64 value_36;
    uint64 value_37;
    Vec128 vector_8;
    int64 value_38;
    int64 value_39;
    Vec128 vector_9;
    int value_40;
    Vec128 vector_10;
    uint64 value_41;
    Vec128 vector_11;
    int value_42;
    Vec128 vector_12;
    uint64 value_43;
    Vec128 vector_13;
    int value_44;
    Vec128 vector_14;
    uint16 current_realtime_payload_length_v1003;
    uint64 value_45;
    int value_46; // rdx^4
    uint64 value_47;
    uint64 value_48;
    uint64 value_49;
    uint64 value_50;
    uint64 value_51;
    void *pointer_1;
    char *text_1;
    int value_52; // rcx^4
    uint64 value_53;
    uint64 value_54;
    char current_realtime_join_name_v1003_2;
    uint64 value_55;
    int *current_realtime_payload_length_v1003_2;
    uint64 value_56;
    uint64 value_57;
    uint64 value_58;
    int64 value_59;
    uint64 value_60;
    uint64 value_61;
    uint64 value_62;
    uint64 value_63;
    bool value_64;
    int value_65; // rcx^4
    uint64 value_66;
    uint64 value_67;
    char value_68;
    uint64 value_69;
    char *text_2;
    uint64 value_70;
    uint64 value_71;
    uint64 value_72;
    uint64 value_73;
    int value_74; // rcx^4
    uint64 value_75;
    uint64 value_76;
    char value_77;
    uint64 value_78;
    int *pointer_2;
    uint64 value_79;
    uint64 value_80;
    uint64 value_81;
    uint64 value_82;
    Vec128 vector_15;
    int64 value_83;
    Vec128 vector_16;
    Vec128 vector_17;
    uint64 value_84;
    uint64 value_85;
    uint64 value_86;
    uint64 value_87;
    uint64 value_88;
    uint64 value_89;
    uint64 value_90;
    uint64 value_91;
    uint64 value_92;
    int value_93; // rcx^4
    uint64 value_94;
    uint64 value_95;
    char value_96;
    uint64 value_97;
    char *text_3;
    uint64 value_98;
    uint64 value_99;
    uint64 value_100;
    uint64 value_101;
    uint64 value_102;
    uint64 value_103;
    uint64 value_104;
    int64 current_realtime_join_name_v1003_3;
    uint64 value_105;
    uint64 value_106;
    char value_107;
    int value_108; // rsi^4
    uint8 value_109;
    uint64 value_110;
    uint64 value_111;
    uint64 value_112;
    int value_113;
    uint64 value_114;
    int value_115;
    uint64 value_116;
    uint64 value_117;
    uint64 value_118;
    uint64 value_119;
    int64 value_120;
    uint64 value_121;
    uint64 value_122;
    int64 value_123;
    uint64 value_124;
    uint64 value_125;
    int64 value_126;
    uint64 value_127;
    uint64 value_128;
    uint64 value_129;
    uint64 value_130;
    uint64 value_131;
    uint64 value_132;
    uint64 value_133;
    uint64 value_134;
    uint64 value_135;
    int value_136; // rcx^4
    uint64 value_137;
    int128 wide_6;
    int64 value_138;
    int64 value_139;
    uint64 value_140;
    uint64 value_141;

    *(uint128 *)arg_3 = 0u;
    if (BYTE1(ymmword_4F4A178.m256_f32[3]) >= 9u) {
        *(uint32 *)arg_3 = -6;
        AT(uint64, arg_3, 8) = "too many reliable events";
        return 4294967290LL;
    }
    value_139 = arg_1;
    value_140 = arg_2;
    if (arg_2 < 4 || (*(uint32 *)arg_1 = 810964562, arg_2 <= 5)) {
        value_141 = 6;
    LABEL_6:
        value_141 = 12;
        goto LABEL_7;
    }
    AT(uint16, arg_1, 4) = 0;
    if (arg_2 == 6)
        goto LABEL_6;
    AT(uint8, arg_1, 6) = LOW8(ymmword_4F4A178.m256_f32[3]);
    if (arg_2 < 8)
        goto LABEL_6;
    AT(uint8, arg_1, 7) = BYTE1(ymmword_4F4A178.m256_f32[3]) != 0;
    if (arg_2 <= 0xB)
        goto LABEL_6;
    AT(float, arg_1, 8) = ymmword_4F4A178.m256_f32[0];
    if (arg_2 >= 0xE) {
        AT(uint16, arg_1, 12) = LOW16(ymmword_4F4A178.m256_f32[1]);
        if (arg_2 >= 0x10) {
            AT(uint16, arg_1, 14) = HIGH16(ymmword_4F4A178.m256_f32[1]);
            if (arg_2 >= 0x14)
                AT(float, arg_1, 16) = ymmword_4F4A178.m256_f32[2];
        }
    }
LABEL_7:
    value_1 = arg_2;
    value_141 = 20;
    if (BYTE1(ymmword_4F4A178.m256_f32[3])) {
        value_1 = arg_2;
        if (arg_2 <= 0x14) {
            value_141 = 21;
            goto LABEL_11;
        }
        AT(uint8, arg_1, 20) = BYTE1(ymmword_4F4A178.m256_f32[3]);
        value_141 = 21;
        if (BYTE1(ymmword_4F4A178.m256_f32[3])) {
        LABEL_11:
            value_1 = arg_2;
            value_2 = 0;
            value_3 = 0;
            do {
                value_4 = value_141 + 2;
                if (value_141 + 2 <= value_1) {
                    AT(uint16, value_139, value_141) = *((uint16 *)&clock_sample_table_v1003[42982] + value_3 + 3);
                    value_1 = value_140;
                    value_4 = value_141 + 2;
                }
                value_141 = value_4;
                value_5 = value_4 + 2;
                if (value_4 + 2 <= value_1) {
                    AT(uint16, value_139, value_4) = 0;
                    value_5 = value_141 + 2;
                }
                value_141 = value_5;
                encode_realtime_event_cacd0(&value_139, (char *)0x53F48LL + (uint64)&clock_sample_table_v1003[value_2]);
                value_1 = value_140;
                if (value_4 + 2 <= value_140)
                    AT(uint16, arg_1, value_4) = value_141 - value_4 - 2;
                ++value_3;
                value_2 += 102;
            } while (value_3 < BYTE1(ymmword_4F4A178.m256_f32[3]));
        }
    }
    switch (LOW8(ymmword_4F4A178.m256_f32[3])) {
    case 1:
        current_realtime_join_name_v1003 = 24;
        if ((uint8)realtime_join_name_v1003 < 0x18uLL)
            current_realtime_join_name_v1003 = (uint8)realtime_join_name_v1003;
        if ((uint8)realtime_join_name_v1003 > 0x18uLL) {
            do {
                if (*((char *)&clock_sample_table_v1003[43801] + current_realtime_join_name_v1003 + 1) > -65)
                    break;
                if (!--current_realtime_join_name_v1003)
                    break;
            } while (current_realtime_join_name_v1003 < (uint8)realtime_join_name_v1003);
        }
        value_6 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = current_realtime_join_name_v1003;
            value_1 = value_140;
            value_6 = value_141 + 1;
        }
        value_7 = value_6 + current_realtime_join_name_v1003;
        value_141 = value_6;
        if (value_6 + current_realtime_join_name_v1003 <= value_1) {
            memcpy((void *)(value_139 + value_6), (char *)&realtime_join_name_v1003 + 1, current_realtime_join_name_v1003);
            value_1 = value_140;
            value_7 = value_141 + current_realtime_join_name_v1003;
        }
        value_8 = value_7 + 32;
        if (value_7 + 32 <= value_1) {
            wide_1 = *(int128 *)((char *)&online_client_block_4f4bb38 + 10);
            value_9 = value_139;
            AT(uint128, value_139, value_7) = *(uint128 *)((char *)&realtime_key_material_v1003 + 6);
            *(uint128 *)(value_9 + value_7 + 16) = wide_1;
        }
        value_10 = value_7 + 34;
        value_141 = value_8;
        if (value_10 <= value_1) {
            AT(uint16, value_139, value_8) = HIGH16(online_client_int_4f4bb50);
            value_1 = value_140;
            value_10 = value_141 + 2;
        }
        value_11 = value_10 + 2;
        value_141 = value_10;
        if (value_10 + 2 <= value_1) {
            AT(uint16, value_139, value_10) = realtime_packet_field_v1003;
            value_1 = value_140;
            value_11 = value_141 + 2;
        }
        value_12 = value_11 + 2;
        value_141 = value_11;
        if (value_11 + 2 <= value_1) {
            AT(uint16, value_139, value_11) = WORD1(realtime_packet_field_v1003);
            value_1 = value_140;
            value_12 = value_141 + 2;
        }
        if (value_12 + 32 <= value_1) {
            wide_2 = *(int128 *)((char *)&online_client_block_4f4bb60 + 8);
            value_13 = value_139;
            AT(uint128, value_139, value_12) = *(uint128 *)((char *)&realtime_packet_field_v1003 + 4);
            *(uint128 *)(value_13 + value_12 + 16) = wide_2;
        }
        value_141 = value_12 + 32;
        goto LABEL_236;
    case 2:
        value_51 = value_141 + 16;
        if (value_141 + 16 <= value_1) {
            AT(uint128, value_139, value_141) = realtime_join_name_v1003;
            value_51 = value_141 + 16;
        }
        goto LABEL_235;
    case 3:
        value_91 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = realtime_join_name_v1003;
            value_1 = value_140;
            value_91 = value_141 + 1;
        }
        value_92 = value_91 + 1;
        value_141 = value_91;
        if (value_91 + 1 <= value_1) {
            AT(uint8, value_139, value_91) = BYTE1(realtime_join_name_v1003);
            value_1 = value_140;
            value_92 = value_141 + 1;
        }
        value_93 = HIGH32(realtime_join_name_v1003);
        value_94 = value_92 + 4;
        value_141 = value_92;
        if (value_92 + 4 <= value_1) {
            AT(uint32, value_139, value_92) = DWORD2(realtime_join_name_v1003);
            value_1 = value_140;
            value_94 = value_141 + 4;
        }
        value_95 = value_94 + 4;
        value_141 = value_94;
        if (value_94 + 4 <= value_1) {
            AT(uint32, value_139, value_94) = value_93;
            value_1 = value_140;
            value_95 = value_141 + 4;
        }
        value_96 = BYTE2(realtime_join_name_v1003);
        value_97 = value_95 + 1;
        value_141 = value_95;
        if (value_95 + 1 <= value_1) {
            AT(uint8, value_139, value_95) = BYTE2(realtime_join_name_v1003);
            value_97 = value_141 + 1;
        }
        value_141 = value_97;
        if (value_96) {
            text_3 = (char *)&realtime_payload_length_v1003 + 2;
            value_98 = 0;
            do {
                value_99 = value_97 + 1;
                if (value_97 + 1 <= value_140) {
                    AT(uint8, value_139, value_97) = *((uint8 *)&clock_sample_table_v1003[43803] + 27 * value_98);
                    value_99 = value_141 + 1;
                }
                value_100 = *((uint8 *)&clock_sample_table_v1003[43803] + 27 * value_98 + 1);
                value_141 = value_99;
                value_101 = 24;
                if (value_100 < 0x18)
                    value_101 = value_100;
                if (value_100 > 0x18) {
                    do {
                        if (text_3[value_101] > -65)
                            break;
                        if (!--value_101)
                            break;
                    } while (value_101 < value_100);
                }
                value_102 = value_140;
                value_103 = value_99 + 1;
                if (value_99 + 1 <= value_140) {
                    AT(uint8, value_139, value_99) = value_101;
                    value_102 = value_140;
                    value_103 = value_141 + 1;
                }
                value_97 = value_103 + value_101;
                value_141 = value_103;
                if (value_103 + value_101 <= value_102) {
                    memcpy((void *)(value_139 + value_103), (char *)&clock_sample_table_v1003[43803] + 27 * value_98 + 2, value_101);
                    value_97 = value_141 + value_101;
                }
                ++value_98;
                text_3 += 27;
                value_141 = value_97;
            } while (value_98 < BYTE2(realtime_join_name_v1003));
        }
        goto LABEL_236;
    case 4:
        value_88 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = realtime_join_name_v1003;
            value_88 = value_141 + 1;
        }
        value_141 = value_88;
        value_50 = 200;
        if (BYTE1(realtime_join_name_v1003) < 0xC8uLL)
            value_50 = BYTE1(realtime_join_name_v1003);
        if (BYTE1(realtime_join_name_v1003) > 0xC8uLL) {
            do {
                if (*((char *)&clock_sample_table_v1003[43801] + value_50 + 2) > -65)
                    break;
                if (!--value_50)
                    break;
            } while (value_50 < BYTE1(realtime_join_name_v1003));
        }
        value_89 = value_140;
        value_90 = value_88 + 1;
        if (value_88 + 1 <= value_140) {
            AT(uint8, value_139, value_88) = value_50;
            value_89 = value_140;
            value_90 = value_141 + 1;
        }
        value_51 = value_90 + value_50;
        value_141 = value_90;
        if (value_90 + value_50 > value_89)
            goto LABEL_235;
        pointer_1 = (void *)(value_139 + value_90);
        text_1 = (char *)&realtime_join_name_v1003 + 2;
        goto LABEL_200;
    case 5:
        value_52 = DWORD1(realtime_join_name_v1003);
        value_53 = value_141 + 4;
        if (value_141 + 4 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name_v1003;
            value_1 = value_140;
            value_53 = value_141 + 4;
        }
        value_54 = value_53 + 4;
        value_141 = value_53;
        if (value_53 + 4 <= value_1) {
            AT(uint32, value_139, value_53) = value_52;
            value_54 = value_141 + 4;
        }
        value_141 = value_54;
        encode_entity_state_cb8d0(&value_139, (int64)&realtime_join_name_v1003 + 8);
        goto LABEL_236;
    case 6:
        value_65 = DWORD1(realtime_join_name_v1003);
        value_66 = value_141 + 4;
        if (value_141 + 4 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name_v1003;
            value_1 = value_140;
            value_66 = value_141 + 4;
        }
        value_67 = value_66 + 4;
        value_141 = value_66;
        if (value_66 + 4 <= value_1) {
            AT(uint32, value_139, value_66) = value_65;
            value_1 = value_140;
            value_67 = value_141 + 4;
        }
        value_68 = BYTE8(realtime_join_name_v1003);
        value_69 = value_67 + 1;
        value_141 = value_67;
        if (value_67 + 1 <= value_1) {
            AT(uint8, value_139, value_67) = BYTE8(realtime_join_name_v1003);
            value_69 = value_141 + 1;
        }
        value_141 = value_69;
        if (value_68) {
            text_2 = (char *)&realtime_key_material_v1003 + 4;
            value_70 = 0;
            do {
                value_71 = value_140;
                value_72 = value_141 + 1;
                if (value_141 + 1 <= value_140) {
                    AT(uint8, value_139, value_141) = *(text_2 - 8);
                    value_71 = value_140;
                    value_72 = value_141 + 1;
                }
                value_73 = value_72 + 2;
                value_141 = value_72;
                if (value_72 + 2 <= value_71) {
                    AT(uint16, value_139, value_72) = *((uint16 *)text_2 - 3);
                    value_73 = value_141 + 2;
                }
                value_141 = value_73;
                encode_entity_state_cb8d0(&value_139, text_2);
                if (value_70 + 1 >= BYTE8(realtime_join_name_v1003))
                    break;
                text_2 += 160;
                value_64 = value_70++ < 0x13;
            } while (value_64);
            if (BYTE8(realtime_join_name_v1003) > 0x14u)
                value_141 = 1173;
        }
        goto LABEL_236;
    case 7:
        value_104 = value_141;
        current_realtime_join_name_v1003_3 = realtime_join_name_v1003;
        value_105 = value_141 + 4;
        if (value_141 + 4 <= value_1)
            goto LABEL_229;
        goto LABEL_230;
    case 9:
        value_51 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = realtime_join_name_v1003;
            value_51 = value_141 + 1;
        }
        goto LABEL_235;
    case 0xA:
        value_136 = DWORD1(realtime_join_name_v1003);
        value_137 = value_141 + 4;
        if (value_141 + 4 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name_v1003;
            value_1 = value_140;
            value_137 = value_141 + 4;
        }
        value_104 = value_137 + 4;
        value_141 = value_137;
        if (value_137 + 4 <= value_1) {
            AT(uint32, value_139, value_137) = value_136;
            value_1 = value_140;
            value_104 = value_141 + 4;
        }
        current_realtime_join_name_v1003_3 = *((uint64 *)&realtime_join_name_v1003 + 1);
        value_105 = value_104 + 4;
        value_141 = value_104;
        if (value_104 + 4 <= value_1) {
        LABEL_229:
            AT(uint32, value_139, value_104) = current_realtime_join_name_v1003_3;
            value_1 = value_140;
            value_105 = value_141 + 4;
        }
    LABEL_230:
        value_106 = value_105 + 4;
        value_141 = value_105;
        if (value_105 + 4 <= value_1) {
            AT(uint32, value_139, value_105) = HIGH32(current_realtime_join_name_v1003_3);
            value_106 = value_141 + 4;
        }
        value_141 = value_106;
        goto LABEL_236;
    case 0xB:
        value_107 = BYTE8(realtime_join_name_v1003);
        value_108 = DWORD1(realtime_join_name_v1003);
        value_109 = 12;
        value_110 = value_141 + 4;
        if (BYTE8(realtime_join_name_v1003) < 0xCu)
            value_109 = BYTE8(realtime_join_name_v1003);
        if (value_110 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name_v1003;
            value_1 = value_140;
            value_110 = value_141 + 4;
        }
        value_111 = value_110 + 4;
        value_141 = value_110;
        if (value_110 + 4 <= value_1) {
            AT(uint32, value_139, value_110) = value_108;
            value_1 = value_140;
            value_111 = value_141 + 4;
        }
        value_112 = value_111 + 1;
        value_141 = value_111;
        if (value_111 + 1 <= value_1) {
            AT(uint8, value_139, value_111) = value_109;
            value_112 = value_141 + 1;
        }
        value_141 = value_112;
        if (value_107) {
            value_113 = value_109;
            value_114 = 0;
            value_115 = value_113 << 6;
            do {
                value_116 = value_140;
                value_117 = value_112 + 2;
                if (value_112 + 2 <= value_140) {
                    AT(uint16, value_139, value_112) = clock_sample_table_v1003[value_114 / 8 + 43803];
                    value_116 = value_140;
                    value_117 = value_141 + 2;
                }
                value_118 = value_117 + 1;
                value_141 = value_117;
                if (value_117 + 1 <= value_116) {
                    AT(uint8, value_139, value_117) = BYTE2(clock_sample_table_v1003[value_114 / 8 + 43803]);
                    value_116 = value_140;
                    value_118 = value_141 + 1;
                }
                value_119 = value_118 + 4;
                value_141 = value_118;
                if (value_118 + 4 <= value_116) {
                    AT(uint32, value_139, value_118) = HIGH32(clock_sample_table_v1003[value_114 / 8 + 43803]);
                    value_116 = value_140;
                    value_119 = value_141 + 4;
                }
                value_120 = clock_sample_table_v1003[value_114 / 8 + 43804];
                value_121 = value_119 + 4;
                value_141 = value_119;
                if (value_119 + 4 <= value_116) {
                    AT(uint32, value_139, value_119) = value_120;
                    value_116 = value_140;
                    value_121 = value_141 + 4;
                }
                value_122 = value_121 + 4;
                value_141 = value_121;
                if (value_121 + 4 <= value_116) {
                    AT(uint32, value_139, value_121) = HIGH32(value_120);
                    value_116 = value_140;
                    value_122 = value_141 + 4;
                }
                value_123 = *(uint64 *)((char *)0x558E8LL + (uint64)&clock_sample_table_v1003[value_114 / 8]);
                value_124 = value_122 + 4;
                value_141 = value_122;
                if (value_122 + 4 <= value_116) {
                    AT(uint32, value_139, value_122) = value_123;
                    value_116 = value_140;
                    value_124 = value_141 + 4;
                }
                value_125 = value_124 + 4;
                value_141 = value_124;
                if (value_124 + 4 <= value_116) {
                    AT(uint32, value_139, value_124) = HIGH32(value_123);
                    value_116 = value_140;
                    value_125 = value_141 + 4;
                }
                value_126 = clock_sample_table_v1003[value_114 / 8 + 43806];
                value_127 = value_125 + 4;
                value_141 = value_125;
                if (value_125 + 4 <= value_116) {
                    AT(uint32, value_139, value_125) = value_126;
                    value_116 = value_140;
                    value_127 = value_141 + 4;
                }
                value_128 = value_127 + 4;
                value_141 = value_127;
                if (value_127 + 4 <= value_116) {
                    AT(uint32, value_139, value_127) = HIGH32(value_126);
                    value_116 = value_140;
                    value_128 = value_141 + 4;
                }
                value_129 = value_128 + 4;
                value_141 = value_128;
                if (value_128 + 4 <= value_116) {
                    AT(uint32, value_139, value_128) = clock_sample_table_v1003[value_114 / 8 + 43807];
                    value_116 = value_140;
                    value_129 = value_141 + 4;
                }
                value_130 = value_129 + 4;
                value_141 = value_129;
                if (value_129 + 4 <= value_116) {
                    AT(uint32, value_139, value_129) = *(uint32 *)((char *)0x558FCLL + (uint64)&clock_sample_table_v1003[value_114 / 8]);
                    value_116 = value_140;
                    value_130 = value_141 + 4;
                }
                value_131 = value_130 + 4;
                value_141 = value_130;
                if (value_130 + 4 <= value_116) {
                    AT(uint32, value_139, value_130) = clock_sample_table_v1003[value_114 / 8 + 43808];
                    value_116 = value_140;
                    value_131 = value_141 + 4;
                }
                value_132 = value_131 + 4;
                value_141 = value_131;
                if (value_131 + 4 <= value_116) {
                    AT(uint32, value_139, value_131) = *(uint32 *)((char *)0x55904LL + (uint64)&clock_sample_table_v1003[value_114 / 8]);
                    value_116 = value_140;
                    value_132 = value_141 + 4;
                }
                value_133 = value_132 + 4;
                value_141 = value_132;
                if (value_132 + 4 <= value_116) {
                    AT(uint32, value_139, value_132) = *(uint32 *)((char *)0x55908LL + (uint64)&clock_sample_table_v1003[value_114 / 8]);
                    value_116 = value_140;
                    value_133 = value_141 + 4;
                }
                value_134 = value_133 + 4;
                value_141 = value_133;
                if (value_133 + 4 <= value_116) {
                    AT(uint32, value_139, value_133) = *(uint32 *)((char *)0x5590CLL + (uint64)&clock_sample_table_v1003[value_114 / 8]);
                    value_116 = value_140;
                    value_134 = value_141 + 4;
                }
                value_135 = value_134 + 4;
                value_141 = value_134;
                if (value_134 + 4 <= value_116) {
                    AT(uint32, value_139, value_134) = clock_sample_table_v1003[value_114 / 8 + 43810];
                    value_116 = value_140;
                    value_135 = value_141 + 4;
                }
                value_112 = value_135 + 1;
                value_141 = value_135;
                if (value_135 + 1 <= value_116) {
                    AT(uint8, value_139, value_135) = *((uint8 *)0x55914LL + (uint64)&clock_sample_table_v1003[value_114 / 8]);
                    value_112 = value_141 + 1;
                }
                value_114 += 64LL;
                value_141 = value_112;
            } while (value_115 != value_114);
        }
        goto LABEL_236;
    case 0xC:
        current_realtime_payload_length_v1003 = 960;
        if ((uint16)realtime_payload_length_v1003 < 0x3C0u)
            current_realtime_payload_length_v1003 = realtime_payload_length_v1003;
        value_45 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = realtime_join_name_v1003;
            value_1 = value_140;
            value_45 = value_141 + 1;
        }
        value_46 = HIGH32(realtime_join_name_v1003);
        value_47 = value_45 + 4;
        value_141 = value_45;
        if (value_45 + 4 <= value_1) {
            AT(uint32, value_139, value_45) = DWORD2(realtime_join_name_v1003);
            value_1 = value_140;
            value_47 = value_141 + 4;
        }
        value_48 = value_47 + 4;
        value_141 = value_47;
        if (value_47 + 4 <= value_1) {
            AT(uint32, value_139, value_47) = value_46;
            value_1 = value_140;
            value_48 = value_141 + 4;
        }
        value_49 = value_48 + 2;
        value_141 = value_48;
        if (value_48 + 2 <= value_1) {
            AT(uint16, value_139, value_48) = current_realtime_payload_length_v1003;
            value_1 = value_140;
            value_49 = value_141 + 2;
        }
        value_50 = current_realtime_payload_length_v1003;
        value_141 = value_49;
        value_51 = value_49 + current_realtime_payload_length_v1003;
        if (value_51 > value_1)
            goto LABEL_235;
        pointer_1 = (void *)(value_139 + value_49);
        text_1 = (char *)&realtime_payload_length_v1003 + 2;
    LABEL_200:
        memcpy(pointer_1, text_1, value_50);
        value_51 = value_141 + value_50;
    LABEL_235:
        value_141 = value_51;
    LABEL_236:
        result = value_141;
        if (value_141 > arg_2) {
            *(uint32 *)arg_3 = -8;
            AT(uint32, arg_3, 4) = result;
            result = 4294967288LL;
        }
        break;
    case 0xD:
        value_74 = DWORD1(realtime_join_name_v1003);
        value_75 = value_141 + 4;
        if (value_141 + 4 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name_v1003;
            value_1 = value_140;
            value_75 = value_141 + 4;
        }
        value_76 = value_75 + 4;
        value_141 = value_75;
        if (value_75 + 4 <= value_1) {
            AT(uint32, value_139, value_75) = value_74;
            value_1 = value_140;
            value_76 = value_141 + 4;
        }
        value_77 = BYTE8(realtime_join_name_v1003);
        value_78 = value_76 + 1;
        value_141 = value_76;
        if (value_76 + 1 <= value_1) {
            AT(uint8, value_139, value_76) = BYTE8(realtime_join_name_v1003);
            value_78 = value_141 + 1;
        }
        value_141 = value_78;
        if (value_77) {
            pointer_2 = &int_4f4bb34;
            value_79 = 0;
            do {
                value_80 = value_140;
                value_81 = value_78 + 1;
                if (value_78 + 1 <= value_140) {
                    AT(uint8, value_139, value_78) = *((uint8 *)pointer_2 - 16);
                    value_80 = value_140;
                    value_81 = value_141 + 1;
                }
                value_82 = value_81 + 1;
                value_141 = value_81;
                if (value_81 + 1 <= value_80) {
                    AT(uint8, value_139, value_81) = *((uint8 *)pointer_2 - 15);
                    value_82 = value_141 + 1;
                }
                vector_15 = (Vec128)(uint32) * (pointer_2 - 3);
                value_141 = value_82;
                if ((vector_15.m128_i32[0] & 0x7FFFFFFFu) <= 0x7F7FFFFF) {
                    vector_15.m128_f32[0] = fmodf(vector_15.m128_f32[0], 6.2831855);
                    vector_16 = vector_15;
                    vector_16.m128_f32[0] = vector_15.m128_f32[0] + 6.2831855;
                    vector_17 = v_blendvps(vector_15, vector_16, v_cmpltss(vector_15, (Vec128)0));
                    vector_17.m128_f32[0] =
                        (float)((float)(vector_17.m128_f32[0] / 6.2831855) * 65536.0) +
                        AS_FLOAT(AS_UINT32((float)(vector_17.m128_f32[0] / 6.2831855) * 65536.0) & 0x80000000 | 0x3EFFFFFF);
                    value_83 = (int64)v_roundss(vector_17, vector_17, 11).m128_f32[0];
                } else {
                    LOW16(value_83) = 0;
                }
                value_84 = value_140;
                value_85 = value_82 + 2;
                if (value_82 + 2 <= value_140) {
                    AT(uint16, value_139, value_82) = value_83;
                    value_84 = value_140;
                    value_85 = value_141 + 2;
                }
                value_86 = value_85 + 4;
                value_141 = value_85;
                if (value_85 + 4 <= value_84) {
                    AT(uint32, value_139, value_85) = *(pointer_2 - 2);
                    value_84 = value_140;
                    value_86 = value_141 + 4;
                }
                value_87 = value_86 + 4;
                value_141 = value_86;
                if (value_86 + 4 <= value_84) {
                    AT(uint32, value_139, value_86) = *(pointer_2 - 1);
                    value_84 = value_140;
                    value_87 = value_141 + 4;
                }
                value_78 = value_87 + 4;
                value_141 = value_87;
                if (value_87 + 4 <= value_84) {
                    AT(uint32, value_139, value_87) = *pointer_2;
                    value_78 = value_141 + 4;
                }
                value_141 = value_78;
                if (value_79 + 1 >= BYTE8(realtime_join_name_v1003))
                    break;
                pointer_2 += 5;
                value_64 = value_79++ < 0x3F;
            } while (value_64);
        }
        goto LABEL_236;
    case 0xE:
        current_realtime_join_name_v1003_2 = realtime_join_name_v1003;
        value_55 = value_141 + 1;
        if (value_141 + 1 <= value_1) {
            AT(uint8, value_139, value_141) = realtime_join_name_v1003;
            value_55 = value_141 + 1;
        }
        value_141 = value_55;
        if (current_realtime_join_name_v1003_2) {
            current_realtime_payload_length_v1003_2 = &realtime_payload_length_v1003;
            value_56 = 0;
            do {
                value_57 = value_140;
                value_58 = value_55 + 1;
                if (value_55 + 1 <= value_140) {
                    AT(uint8, value_139, value_55) = *((uint8 *)current_realtime_payload_length_v1003_2 - 8);
                    value_57 = value_140;
                    value_58 = value_141 + 1;
                }
                value_59 = *(uint64 *)current_realtime_payload_length_v1003_2;
                value_60 = value_58 + 4;
                value_141 = value_58;
                if (value_58 + 4 <= value_57) {
                    AT(uint32, value_139, value_58) = value_59;
                    value_57 = value_140;
                    value_60 = value_141 + 4;
                }
                value_61 = value_60 + 4;
                value_141 = value_60;
                if (value_60 + 4 <= value_57) {
                    AT(uint32, value_139, value_60) = HIGH32(value_59);
                    value_57 = value_140;
                    value_61 = value_141 + 4;
                }
                value_62 = value_61 + 2;
                value_141 = value_61;
                if (value_61 + 2 <= value_57) {
                    AT(uint16, value_139, value_61) = *((uint16 *)current_realtime_payload_length_v1003_2 - 2);
                    value_57 = value_140;
                    value_62 = value_141 + 2;
                }
                value_63 = *((uint16 *)current_realtime_payload_length_v1003_2 - 2);
                value_141 = value_62;
                value_55 = value_62 + value_63;
                if (value_62 + value_63 <= value_57) {
                    memcpy((void *)(value_139 + value_62),
                           (char *)&clock_sample_table_v1003[43834] + *((uint16 *)current_realtime_payload_length_v1003_2 - 3), value_63);
                    value_55 = value_141 + value_63;
                }
                value_141 = value_55;
                if (value_56 + 1 >= (uint8)realtime_join_name_v1003)
                    break;
                current_realtime_payload_length_v1003_2 += 4;
                value_64 = value_56++ < 0xF;
            } while (value_64);
        }
        goto LABEL_236;
    case 0xF:
        value_14 = BYTE8(realtime_join_name_v1003);
        value_15 = DWORD1(realtime_join_name_v1003);
        value_16 = 31;
        value_17 = value_141 + 4;
        if (BYTE8(realtime_join_name_v1003) < 0x1Fu)
            value_16 = BYTE8(realtime_join_name_v1003);
        if (value_17 <= value_1) {
            AT(uint32, value_139, value_141) = realtime_join_name_v1003;
            value_1 = value_140;
            value_17 = value_141 + 4;
        }
        value_18 = value_17 + 4;
        value_141 = value_17;
        if (value_17 + 4 <= value_1) {
            AT(uint32, value_139, value_17) = value_15;
            value_1 = value_140;
            value_18 = value_141 + 4;
        }
        value_19 = value_18 + 1;
        value_141 = value_18;
        if (value_18 + 1 <= value_1) {
            AT(uint8, value_139, value_18) = value_16;
            value_19 = value_141 + 1;
        }
        value_141 = value_19;
        if (value_14) {
            LOW32(wide_3) = 0x7FFFFFFF;
            DWORD1(wide_3) = 0x7FFFFFFF;
            DWORD2(wide_3) = 0x7FFFFFFF;
            HIGH32(wide_3) = 0x7FFFFFFF;
            value_20 = 0;
            value_138 = value_16 << 6;
            wide_6 = wide_3;
            do {
                vector_1 = (Vec128)(uint64)clock_sample_table_v1003[value_20 / 8 + 43808];
                if ((*((uint8 *)0x55914LL + (uint64)&clock_sample_table_v1003[value_20 / 8]) & 8) != 0) {
                    vector_2.m128_i32[0] = 228737632;
                    vector_2.m128_i32[1] = 228737632;
                    vector_2.m128_i32[2] = 228737632;
                    vector_2.m128_i32[3] = 228737632;
                    value_21 = vector_1.m128_i16[0] & 0xFFF | (vector_1.m128_i32[1] << 12) & 0xFFF000;
                    vector_3 = v_blendvps(vector_1, vector_2, v_cmpltps((Vec128)(*(uint128 *)&vector_1 & wide_6), vector_2));
                    LOW32(wide_4) = -4096;
                    DWORD1(wide_4) = -4096;
                    DWORD2(wide_4) = -4096;
                    HIGH32(wide_4) = -4096;
                    wide_5 = *(uint128 *)&vector_3 & wide_4;
                    LOW32(wide_4) = 2048;
                    DWORD1(wide_4) = 2048;
                    DWORD2(wide_4) = 2048;
                    HIGH32(wide_4) = 2048;
                    vector_1 = (Vec128)(wide_5 | wide_4);
                } else {
                    value_21 = 0;
                }
                amount_1 = *(double *)&clock_sample_table_v1003[value_20 / 8 + 43804];
                amount_2 = *(double *)((char *)0x558E8LL + (uint64)&clock_sample_table_v1003[value_20 / 8]);
                amount_3 = *(double *)&clock_sample_table_v1003[value_20 / 8 + 43806];
                value_22 = value_140;
                value_23 = value_19 + 2;
                if (value_19 + 2 <= value_140) {
                    AT(uint16, value_139, value_19) = clock_sample_table_v1003[value_20 / 8 + 43803];
                    value_22 = value_140;
                    value_23 = value_141 + 2;
                }
                value_24 = value_23 + 1;
                value_141 = value_23;
                if (value_23 + 1 <= value_22) {
                    AT(uint8, value_139, value_23) = (BYTE2(clock_sample_table_v1003[value_20 / 8 + 43803]) << 7) |
                                                     *((uint8 *)0x55914LL + (uint64)&clock_sample_table_v1003[value_20 / 8]) & 0x7F;
                    value_22 = value_140;
                    value_24 = value_141 + 1;
                }
                value_25 = value_24 + 4;
                value_141 = value_24;
                if (value_24 + 4 <= value_22) {
                    AT(uint32, value_139, value_24) = HIGH32(clock_sample_table_v1003[value_20 / 8 + 43803]);
                    value_22 = value_140;
                    value_25 = value_141 + 4;
                }
                value_26 = value_25 + 4;
                value_141 = value_25;
                if (value_25 + 4 <= value_22) {
                    amount_4 = amount_1;
                    AT(float, value_139, value_25) = amount_4;
                    value_22 = value_140;
                    value_26 = value_141 + 4;
                }
                value_27 = value_26 + 4;
                value_141 = value_26;
                if (value_26 + 4 <= value_22) {
                    amount_5 = amount_2;
                    AT(float, value_139, value_26) = amount_5;
                    value_22 = value_140;
                    value_27 = value_141 + 4;
                }
                value_28 = value_27 + 4;
                value_141 = value_27;
                if (value_27 + 4 <= value_22) {
                    amount_6 = amount_3;
                    AT(float, value_139, value_27) = amount_6;
                    value_28 = value_141 + 4;
                }
                vector_4.m128_u64[1] = vector_1.m128_u64[1];
                value_141 = value_28;
                *(double *)vector_4.m128_u64 = atan2(vector_1.m128_f32[0], vector_1.m128_f32[1]);
                *(double *)vector_4.m128_u64 = *(double *)vector_4.m128_u64 + *(double *)vector_4.m128_u64;
                vector_4.m128_f32[0] = *(double *)vector_4.m128_u64;
                if ((vector_4.m128_i32[0] & 0x7FFFFFFFu) <= 0x7F7FFFFF) {
                    vector_4.m128_f32[0] = fmodf(vector_4.m128_f32[0], 6.2831855);
                    vector_5 = vector_4;
                    vector_5.m128_f32[0] = vector_4.m128_f32[0] + 6.2831855;
                    vector_6 = v_blendvps(vector_4, vector_5, v_cmpltss(vector_4, (Vec128)0));
                    vector_6.m128_f32[0] =
                        (float)((float)(vector_6.m128_f32[0] / 6.2831855) * 65536.0) +
                        AS_FLOAT(AS_UINT32((float)(vector_6.m128_f32[0] / 6.2831855) * 65536.0) & 0x80000000 | 0x3EFFFFFF);
                    value_29 = (int64)v_roundss(vector_6, vector_6, 11).m128_f32[0];
                } else {
                    LOW16(value_29) = 0;
                }
                value_30 = value_140;
                value_31 = value_28 + 2;
                if (value_28 + 2 <= value_140) {
                    AT(uint16, value_139, value_28) = value_29;
                    value_30 = value_140;
                    value_31 = value_141 + 2;
                }
                value_32 = value_31 + 3;
                value_141 = value_31;
                if (value_31 + 3 <= value_30) {
                    value_33 = value_139;
                    AT(uint16, value_139, value_31) = value_21;
                    *(uint8 *)(value_33 + value_31 + 2) = BYTE2(value_21);
                    value_30 = value_140;
                    value_32 = value_141 + 3;
                }
                value_34 = value_32 + 3;
                value_141 = value_32;
                if (value_32 + 3 <= value_30) {
                    vector_7 = (Vec128)LOW32(clock_sample_table_v1003[value_20 / 8 + 43807]);
                    value_35 = value_139;
                    value_36 = (int64)vector_7.m128_f32[0];
                    if (v_roundss(vector_7, vector_7, 11).m128_f32[0] != vector_7.m128_f32[0])
                        LOW32(value_36) = 0;
                    if (vector_7.m128_f32[0] >= 16777216.0)
                        LOW32(value_36) = 0;
                    if (vector_7.m128_f32[0] < 0.0)
                        LOW32(value_36) = 0;
                    AT(uint8, value_139, value_32) = value_36;
                    *(uint8 *)(value_35 + value_32 + 1) = BYTE1(value_36);
                    *(uint8 *)(value_35 + value_32 + 2) = BYTE2(value_36);
                    value_30 = value_140;
                    value_34 = value_141 + 3;
                }
                value_37 = value_34 + 3;
                value_141 = value_34;
                if (value_34 + 3 <= value_30) {
                    vector_8 = (Vec128) * (uint32 *)((char *)0x558FCLL + (uint64)&clock_sample_table_v1003[value_20 / 8]);
                    value_38 = value_139;
                    value_39 = (int64)vector_8.m128_f32[0];
                    if (v_roundss(vector_8, vector_8, 11).m128_f32[0] != vector_8.m128_f32[0])
                        LOW32(value_39) = 0;
                    if (vector_8.m128_f32[0] >= 16777216.0)
                        LOW32(value_39) = 0;
                    if (vector_8.m128_f32[0] < 0.0)
                        LOW32(value_39) = 0;
                    AT(uint8, value_139, value_34) = value_39;
                    *(uint8 *)(value_38 + value_34 + 1) = BYTE1(value_39);
                    *(uint8 *)(value_38 + value_34 + 2) = BYTE2(value_39);
                    value_37 = value_141 + 3;
                }
                vector_9 = (Vec128) * (uint32 *)((char *)0x55908LL + (uint64)&clock_sample_table_v1003[value_20 / 8]);
                LOW16(value_40) = 0x7FFF;
                value_141 = value_37;
                vector_9.m128d_f64[0] = 100.0 * *(float *)vector_9.m128d_f64 + 0.5;
                vector_10 = v_roundsd(vector_9, vector_9, 9);
                if (vector_10.m128d_f64[0] < 32767.0) {
                    LOW16(value_40) = -32767;
                    if (vector_10.m128d_f64[0] > -32767.0)
                        value_40 =
                            (int)AS_DOUBLE(*(uint128 *)&PUT_DOWN(v_cmpordsd(vector_10, vector_10)) & *(uint64 *)&vector_10.m128d_f64[0]);
                }
                value_41 = value_37 + 2;
                if (value_37 + 2 <= value_140) {
                    AT(uint16, value_139, value_37) = value_40;
                    value_41 = value_141 + 2;
                }
                vector_11 = (Vec128) * (uint32 *)((char *)0x5590CLL + (uint64)&clock_sample_table_v1003[value_20 / 8]);
                LOW16(value_42) = 0x7FFF;
                value_141 = value_41;
                vector_11.m128d_f64[0] = 100.0 * *(float *)vector_11.m128d_f64 + 0.5;
                vector_12 = v_roundsd(vector_11, vector_11, 9);
                if (vector_12.m128d_f64[0] < 32767.0) {
                    LOW16(value_42) = -32767;
                    if (vector_12.m128d_f64[0] > -32767.0)
                        value_42 =
                            (int)AS_DOUBLE(*(uint128 *)&PUT_DOWN(v_cmpordsd(vector_12, vector_12)) & *(uint64 *)&vector_12.m128d_f64[0]);
                }
                value_43 = value_41 + 2;
                if (value_41 + 2 <= value_140) {
                    AT(uint16, value_139, value_41) = value_42;
                    value_43 = value_141 + 2;
                }
                vector_13 = (Vec128)LOW32(clock_sample_table_v1003[value_20 / 8 + 43810]);
                LOW16(value_44) = 0x7FFF;
                value_141 = value_43;
                vector_13.m128d_f64[0] = 100.0 * *(float *)vector_13.m128d_f64 + 0.5;
                vector_14 = v_roundsd(vector_13, vector_13, 9);
                if (vector_14.m128d_f64[0] < 32767.0) {
                    LOW16(value_44) = -32767;
                    if (vector_14.m128d_f64[0] > -32767.0)
                        value_44 =
                            (int)AS_DOUBLE(*(uint128 *)&PUT_DOWN(v_cmpordsd(vector_14, vector_14)) & *(uint64 *)&vector_14.m128d_f64[0]);
                }
                value_19 = value_43 + 2;
                if (value_43 + 2 <= value_140) {
                    AT(uint16, value_139, value_43) = value_44;
                    value_19 = value_141 + 2;
                }
                value_20 += 64LL;
                value_141 = value_19;
            } while (value_138 != value_20);
        }
        goto LABEL_236;
    default:
        goto LABEL_236;
    }
    return result;
}

// Serialises one event according to its type.
uint64 encode_realtime_event_cacd0(uint64 *pointer_1, uint8 *pointer_2) {
    uint64 value_1, result, value_3, value_5, value_6, value_7, value_8, value_13, value_14, value_15, value_16, value_17, value_18,
        value_19;
    uint64 value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27, value_28, value_29, value_30, value_31, value_32,
        value_33;
    uint64 value_34, value_35, value_36, value_38, value_39, value_40, value_41, value_42, value_43, value_44, value_49, value_50, value_52,
        value_53;
    uint64 value_54, value_55, value_56, value_57, value_58, value_59, value_60, value_61, value_62, value_63, value_64, value_65, value_66,
        value_67;
    uint64 value_68, value_70, value_72, value_73, value_75;
    int value_2, value_69;
    uint8 value_4, value_9, value_10, value_45, value_46, value_71;
    int64 value_11, value_12, value_47, value_48, value_74;
    int16 value_37;
    uint16 value_51;
    char *text_1;

    value_1 = pointer_1[2];
    result = value_1 + 1;
    value_2 = *pointer_2;
    if (value_1 + 1 <= pointer_1[1]) {
        *(uint8 *)(*pointer_1 + value_1) = *pointer_2;
        result = pointer_1[2] + 1;
    }
    pointer_1[2] = result;
    switch (value_2) {
    case 1:
        value_20 = result + 1;
        if (result + 1 <= pointer_1[1]) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_20 = pointer_1[2] + 1;
        }
        pointer_1[2] = value_20;
        value_21 = 24;
        value_38 = pointer_2[9];
        text_1 = (char *)(pointer_2 + 10);
        if (value_38 < 0x18)
            value_21 = value_38;
        if (value_38 > 0x18) {
            do {
                if (text_1[value_21] > -65)
                    break;
                if (!--value_21)
                    break;
            } while (value_21 < value_38);
        }
        goto LABEL_104;
    case 2:
    case 4:
    case 12:
    case 25:
    case 27:
        value_3 = result + 1;
        if (result + 1 > pointer_1[1])
            goto LABEL_176;
        value_4 = pointer_2[8];
        goto LABEL_6;
    case 3:
        value_20 = result + 1;
        if (result + 1 <= pointer_1[1]) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_20 = pointer_1[2] + 1;
        }
        pointer_1[2] = value_20;
        value_21 = 200;
        value_41 = pointer_2[9];
        text_1 = (char *)(pointer_2 + 10);
        if (value_41 < 0xC8)
            value_21 = value_41;
        if (value_41 > 0xC8) {
            do {
                if (text_1[value_21] > -65)
                    break;
                if (!--value_21)
                    break;
            } while (value_21 < value_41);
        }
        goto LABEL_104;
    case 6:
        value_28 = result + 1;
        if (result + 1 <= pointer_1[1]) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_28 = pointer_1[2] + 1;
        }
        pointer_1[2] = value_28;
        encode_vector_fields_cb7f0(pointer_1, pointer_2 + 16);
        value_29 = pointer_1[2];
        value_30 = pointer_1[1];
        result = (uint64)pointer_2;
        value_31 = value_29 + 4;
        if (value_29 + 4 <= value_30) {
            *(uint32 *)(*pointer_1 + value_29) = *((uint32 *)pointer_2 + 10);
            value_30 = pointer_1[1];
            value_31 = pointer_1[2] + 4;
        }
        value_32 = value_31 + 4;
        pointer_1[2] = value_31;
        if (value_31 + 4 <= value_30) {
            *(uint32 *)(*pointer_1 + value_31) = *((uint32 *)pointer_2 + 11);
            value_30 = pointer_1[1];
            value_32 = pointer_1[2] + 4;
        }
        value_27 = value_32 + 4;
        pointer_1[2] = value_32;
        if (value_32 + 4 <= value_30) {
            *(uint32 *)(*pointer_1 + value_32) = *((uint32 *)pointer_2 + 12);
            value_30 = pointer_1[1];
            value_27 = pointer_1[2] + 4;
        }
        value_3 = value_27 + 4;
        pointer_1[2] = value_27;
        if (value_27 + 4 > value_30)
            goto LABEL_176;
        result = *((uint32 *)pointer_2 + 13);
        goto LABEL_67;
    case 7:
        value_39 = pointer_1[1];
        value_40 = result + 1;
        if (result + 1 <= value_39) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_39 = pointer_1[1];
            value_40 = pointer_1[2] + 1;
        }
        result = value_40 + 1;
        pointer_1[2] = value_40;
        if (value_40 + 1 <= value_39) {
            *(uint8 *)(*pointer_1 + value_40) = pointer_2[9];
            value_39 = pointer_1[1];
            result = pointer_1[2] + 1;
        }
        value_3 = result + 2;
        pointer_1[2] = result;
        if (result + 2 > value_39)
            goto LABEL_176;
        value_37 = *((uint16 *)pointer_2 + 5);
        goto LABEL_95;
    case 8:
        value_33 = pointer_1[1];
        value_34 = result + 4;
        if (result + 4 <= value_33) {
            *(uint32 *)(*pointer_1 + result) = *((uint32 *)pointer_2 + 2);
            value_33 = pointer_1[1];
            value_34 = pointer_1[2] + 4;
        }
        value_3 = value_34 + 4;
        pointer_1[2] = value_34;
        if (value_34 + 4 > value_33)
            goto LABEL_176;
        result = *pointer_1;
        value_21 = 4;
        *(uint32 *)(*pointer_1 + value_34) = *((uint32 *)pointer_2 + 3);
        goto LABEL_175;
    case 9:
        value_3 = result + 2;
        if (result + 2 > pointer_1[1])
            goto LABEL_176;
        value_37 = *((uint16 *)pointer_2 + 4);
    LABEL_95:
        value_21 = 2;
        *(uint16 *)(*pointer_1 + result) = value_37;
        goto LABEL_175;
    case 10:
        value_43 = pointer_1[1];
        value_44 = result + 1;
        if (result + 1 <= value_43) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_43 = pointer_1[1];
            value_44 = pointer_1[2] + 1;
        }
        pointer_1[2] = value_44;
        value_45 = 64;
        result = value_44 + 1;
        value_46 = pointer_2[9];
        if (value_46 < 0x40u)
            value_45 = pointer_2[9];
        if (result <= value_43) {
            *(uint8 *)(*pointer_1 + value_44) = value_45;
            result = pointer_1[2] + 1;
        }
        pointer_1[2] = result;
        if (value_46) {
            value_47 = value_45;
            value_48 = 0;
            do {
                value_49 = pointer_1[1];
                value_50 = result + 4;
                if (result + 4 <= value_49) {
                    *(uint32 *)(*pointer_1 + result) = *(uint32 *)&pointer_2[8 * value_48 + 12];
                    value_49 = pointer_1[1];
                    value_50 = pointer_1[2] + 4;
                }
                result = value_50 + 4;
                pointer_1[2] = value_50;
                if (value_50 + 4 <= value_49) {
                    *(uint32 *)(*pointer_1 + value_50) = *(uint32 *)&pointer_2[8 * value_48 + 16];
                    result = pointer_1[2] + 4;
                }
                ++value_48;
                pointer_1[2] = result;
            } while (value_47 != value_48);
        }
        return result;
    case 11:
        value_3 = result + 1;
        if (result + 1 > pointer_1[1])
            goto LABEL_176;
        *(uint8 *)(*pointer_1 + result) = pointer_2[8] != 0;
        goto LABEL_174;
    case 13:
        value_7 = pointer_1[1];
        value_8 = result + 2;
        if (result + 2 <= value_7) {
            *(uint16 *)(*pointer_1 + result) = *((uint16 *)pointer_2 + 4);
            value_7 = pointer_1[1];
            value_8 = pointer_1[2] + 2;
        }
        pointer_1[2] = value_8;
        value_9 = 64;
        result = value_8 + 1;
        value_10 = pointer_2[10];
        if (value_10 < 0x40u)
            value_9 = pointer_2[10];
        if (result <= value_7) {
            *(uint8 *)(*pointer_1 + value_8) = value_9;
            result = pointer_1[2] + 1;
        }
        pointer_1[2] = result;
        if (value_10) {
            value_11 = value_9;
            value_12 = 0;
            do {
                value_13 = pointer_1[1];
                value_14 = result + 4;
                if (result + 4 <= value_13) {
                    *(uint32 *)(*pointer_1 + result) = *(uint32 *)&pointer_2[8 * value_12 + 12];
                    value_13 = pointer_1[1];
                    value_14 = pointer_1[2] + 4;
                }
                result = value_14 + 4;
                pointer_1[2] = value_14;
                if (value_14 + 4 <= value_13) {
                    *(uint32 *)(*pointer_1 + value_14) = *(uint32 *)&pointer_2[8 * value_12 + 16];
                    result = pointer_1[2] + 4;
                }
                ++value_12;
                pointer_1[2] = result;
            } while (value_11 != value_12);
        }
        return result;
    case 14:
        value_56 = pointer_1[1];
        value_6 = result + 2;
        if (result + 2 <= value_56) {
            *(uint16 *)(*pointer_1 + result) = *((uint16 *)pointer_2 + 4);
            value_56 = pointer_1[1];
            value_6 = pointer_1[2] + 2;
        }
        value_3 = value_6 + 1;
        pointer_1[2] = value_6;
        if (value_6 + 1 > value_56)
            goto LABEL_176;
        result = pointer_2[10];
        goto LABEL_140;
    case 15:
        value_57 = pointer_1[1];
        value_58 = result + 4;
        if (result + 4 <= value_57) {
            *(uint32 *)(*pointer_1 + result) = *((uint32 *)pointer_2 + 2);
            value_57 = pointer_1[1];
            value_58 = pointer_1[2] + 4;
        }
        result = value_58 + 4;
        pointer_1[2] = value_58;
        if (value_58 + 4 <= value_57) {
            *(uint32 *)(*pointer_1 + value_58) = *((uint32 *)pointer_2 + 3);
            value_57 = pointer_1[1];
            result = pointer_1[2] + 4;
        }
        value_3 = result + 4;
        pointer_1[2] = result;
        if (result + 4 > value_57)
            goto LABEL_176;
        value_21 = 4;
        *(uint32 *)(*pointer_1 + result) = *((uint32 *)pointer_2 + 4);
        goto LABEL_175;
    case 16:
        value_63 = pointer_1[1];
        value_64 = result + 1;
        if (result + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_63 = pointer_1[1];
            value_64 = pointer_1[2] + 1;
        }
        value_65 = value_64 + 2;
        pointer_1[2] = value_64;
        if (value_64 + 2 <= value_63) {
            *(uint16 *)(*pointer_1 + value_64) = *((uint16 *)pointer_2 + 5);
            value_63 = pointer_1[1];
            value_65 = pointer_1[2] + 2;
        }
        value_66 = value_65 + 1;
        pointer_1[2] = value_65;
        if (value_65 + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + value_65) = pointer_2[12];
            value_63 = pointer_1[1];
            value_66 = pointer_1[2] + 1;
        }
        value_67 = value_66 + 1;
        pointer_1[2] = value_66;
        if (value_66 + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + value_66) = pointer_2[13];
            value_63 = pointer_1[1];
            value_67 = pointer_1[2] + 1;
        }
        value_68 = value_67 + 1;
        pointer_1[2] = value_67;
        if (value_67 + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + value_67) = pointer_2[14];
            value_63 = pointer_1[1];
            value_68 = pointer_1[2] + 1;
        }
        result = value_68 + 1;
        pointer_1[2] = value_68;
        if (value_68 + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + value_68) = pointer_2[15];
            value_63 = pointer_1[1];
            result = pointer_1[2] + 1;
        }
        value_19 = result + 1;
        pointer_1[2] = result;
        if (result + 1 <= value_63) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[16];
            value_63 = pointer_1[1];
            value_19 = pointer_1[2] + 1;
        }
        value_3 = value_19 + 1;
        pointer_1[2] = value_19;
        if (value_19 + 1 > value_63)
            goto LABEL_176;
        result = pointer_2[17];
        goto LABEL_173;
    case 17:
        value_59 = pointer_1[1];
        value_60 = result + 2;
        if (result + 2 <= value_59) {
            *(uint16 *)(*pointer_1 + result) = *((uint16 *)pointer_2 + 4);
            value_59 = pointer_1[1];
            value_60 = pointer_1[2] + 2;
        }
        value_61 = value_60 + 4;
        pointer_1[2] = value_60;
        if (value_60 + 4 <= value_59) {
            *(uint32 *)(*pointer_1 + value_60) = *((uint32 *)pointer_2 + 3);
            value_59 = pointer_1[1];
            value_61 = pointer_1[2] + 4;
        }
        value_62 = value_61 + 1;
        pointer_1[2] = value_61;
        if (value_61 + 1 <= value_59) {
            *(uint8 *)(*pointer_1 + value_61) = pointer_2[16];
            value_59 = pointer_1[1];
            value_62 = pointer_1[2] + 1;
        }
        result = value_62 + 1;
        pointer_1[2] = value_62;
        if (value_62 + 1 <= value_59) {
            *(uint8 *)(*pointer_1 + value_62) = pointer_2[17];
            value_59 = pointer_1[1];
            result = pointer_1[2] + 1;
        }
        value_3 = result + 1;
        pointer_1[2] = result;
        if (result + 1 > value_59)
            goto LABEL_176;
        value_4 = pointer_2[18];
        goto LABEL_6;
    case 18:
    case 23:
        value_5 = pointer_1[1];
        value_6 = result + 1;
        if (result + 1 <= value_5) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_5 = pointer_1[1];
            value_6 = pointer_1[2] + 1;
        }
        value_3 = value_6 + 1;
        pointer_1[2] = value_6;
        if (value_6 + 1 > value_5)
            goto LABEL_176;
        result = pointer_2[9];
    LABEL_140:
        *(uint8 *)(*pointer_1 + value_6) = result;
        goto LABEL_174;
    case 19:
        value_69 = *((uint32 *)pointer_2 + 3);
        value_70 = pointer_1[1];
        value_71 = -56;
        value_72 = result + 1;
        if ((uint8)value_69 < 0xC8u)
            value_71 = *((uint32 *)pointer_2 + 3);
        if (value_72 <= value_70) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_70 = pointer_1[1];
            value_72 = pointer_1[2] + 1;
        }
        value_73 = value_72 + 2;
        pointer_1[2] = value_72;
        if (value_72 + 2 <= value_70) {
            *(uint16 *)(*pointer_1 + value_72) = *((uint16 *)pointer_2 + 5);
            value_70 = pointer_1[1];
            value_73 = pointer_1[2] + 2;
        }
        result = value_73 + 1;
        pointer_1[2] = value_73;
        if (value_73 + 1 <= value_70) {
            *(uint8 *)(*pointer_1 + value_73) = value_71;
            result = pointer_1[2] + 1;
        }
        pointer_1[2] = result;
        if ((uint8)value_69) {
            value_74 = 0;
            do {
                value_75 = result + 4;
                if (result + 4 <= pointer_1[1]) {
                    *(uint32 *)(*pointer_1 + result) = *(uint32 *)&pointer_2[4 * value_74 + 16];
                    value_75 = pointer_1[2] + 4;
                }
                ++value_74;
                result = value_75;
                pointer_1[2] = value_75;
            } while (value_71 != value_74);
        }
        return result;
    case 20:
        value_15 = pointer_1[1];
        value_16 = result + 1;
        if (result + 1 <= value_15) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_15 = pointer_1[1];
            value_16 = pointer_1[2] + 1;
        }
        value_17 = value_16 + 4;
        pointer_1[2] = value_16;
        if (value_16 + 4 <= value_15) {
            *(uint32 *)(*pointer_1 + value_16) = *((uint32 *)pointer_2 + 3);
            value_15 = pointer_1[1];
            value_17 = pointer_1[2] + 4;
        }
        value_18 = value_17 + 4;
        pointer_1[2] = value_17;
        if (value_17 + 4 <= value_15) {
            *(uint32 *)(*pointer_1 + value_17) = *((uint32 *)pointer_2 + 4);
            value_15 = pointer_1[1];
            value_18 = pointer_1[2] + 4;
        }
        result = value_18 + 4;
        pointer_1[2] = value_18;
        if (value_18 + 4 <= value_15) {
            *(uint32 *)(*pointer_1 + value_18) = *((uint32 *)pointer_2 + 5);
            value_15 = pointer_1[1];
            result = pointer_1[2] + 4;
        }
        value_19 = result + 4;
        pointer_1[2] = result;
        if (result + 4 <= value_15) {
            *(uint32 *)(*pointer_1 + result) = *((uint32 *)pointer_2 + 6);
            value_15 = pointer_1[1];
            value_19 = pointer_1[2] + 4;
        }
        value_3 = value_19 + 1;
        pointer_1[2] = value_19;
        if (value_19 + 1 > value_15)
            goto LABEL_176;
        result = pointer_2[28];
    LABEL_173:
        *(uint8 *)(*pointer_1 + value_19) = result;
        goto LABEL_174;
    case 21:
        value_35 = pointer_1[1];
        value_36 = result + 1;
        if (result + 1 <= value_35) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_35 = pointer_1[1];
            value_36 = pointer_1[2] + 1;
        }
        result = value_36 + 1;
        pointer_1[2] = value_36;
        if (value_36 + 1 <= value_35) {
            *(uint8 *)(*pointer_1 + value_36) = pointer_2[9];
            value_35 = pointer_1[1];
            result = pointer_1[2] + 1;
        }
        value_3 = result + 1;
        pointer_1[2] = result;
        if (result + 1 > value_35)
            goto LABEL_176;
        value_4 = pointer_2[10];
    LABEL_6:
        *(uint8 *)(*pointer_1 + result) = value_4;
    LABEL_174:
        value_21 = 1;
        goto LABEL_175;
    case 22:
        value_23 = pointer_1[1];
        value_24 = result + 1;
        if (result + 1 <= value_23) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_23 = pointer_1[1];
            value_24 = pointer_1[2] + 1;
        }
        value_25 = value_24 + 1;
        pointer_1[2] = value_24;
        if (value_24 + 1 <= value_23) {
            *(uint8 *)(*pointer_1 + value_24) = pointer_2[9];
            value_23 = pointer_1[1];
            value_25 = pointer_1[2] + 1;
        }
        value_26 = value_25 + 1;
        pointer_1[2] = value_25;
        if (value_25 + 1 <= value_23) {
            *(uint8 *)(*pointer_1 + value_25) = pointer_2[10];
            value_23 = pointer_1[1];
            value_26 = pointer_1[2] + 1;
        }
        result = value_26 + 4;
        pointer_1[2] = value_26;
        if (value_26 + 4 <= value_23) {
            *(uint32 *)(*pointer_1 + value_26) = *((uint32 *)pointer_2 + 3);
            value_23 = pointer_1[1];
            result = pointer_1[2] + 4;
        }
        value_27 = result + 4;
        pointer_1[2] = result;
        if (result + 4 <= value_23) {
            *(uint32 *)(*pointer_1 + result) = *((uint32 *)pointer_2 + 4);
            value_23 = pointer_1[1];
            value_27 = pointer_1[2] + 4;
        }
        value_3 = value_27 + 4;
        pointer_1[2] = value_27;
        if (value_27 + 4 > value_23)
            goto LABEL_176;
        result = *((uint32 *)pointer_2 + 5);
    LABEL_67:
        value_21 = 4;
        *(uint32 *)(*pointer_1 + value_27) = result;
        goto LABEL_175;
    case 24:
        value_51 = 480;
        value_52 = result + 1;
        if ((uint16) * ((uint32 *)pointer_2 + 3) < 0x1E0u)
            value_51 = *((uint32 *)pointer_2 + 3);
        value_53 = pointer_1[1];
        if (value_52 <= value_53) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_53 = pointer_1[1];
            value_52 = pointer_1[2] + 1;
        }
        value_54 = value_52 + 1;
        pointer_1[2] = value_52;
        if (value_52 + 1 <= value_53) {
            *(uint8 *)(*pointer_1 + value_52) = pointer_2[9];
            value_53 = pointer_1[1];
            value_54 = pointer_1[2] + 1;
        }
        value_55 = value_54 + 1;
        pointer_1[2] = value_54;
        if (value_54 + 1 <= value_53) {
            *(uint8 *)(*pointer_1 + value_54) = pointer_2[10];
            value_53 = pointer_1[1];
            value_55 = pointer_1[2] + 1;
        }
        result = value_55 + 2;
        pointer_1[2] = value_55;
        if (value_55 + 2 <= value_53) {
            *(uint16 *)(*pointer_1 + value_55) = value_51;
            value_53 = pointer_1[1];
            result = pointer_1[2] + 2;
        }
        value_21 = value_51;
        pointer_1[2] = result;
        value_3 = result + value_51;
        if (value_3 > value_53)
            goto LABEL_176;
        text_1 = (char *)(pointer_2 + 14);
        goto LABEL_133;
    case 26:
        value_20 = result + 1;
        if (result + 1 <= pointer_1[1]) {
            *(uint8 *)(*pointer_1 + result) = pointer_2[8];
            value_20 = pointer_1[2] + 1;
        }
        pointer_1[2] = value_20;
        value_21 = 24;
        value_22 = pointer_2[9];
        text_1 = (char *)(pointer_2 + 10);
        if (value_22 < 0x18)
            value_21 = value_22;
        if (value_22 > 0x18) {
            do {
                if (text_1[value_21] > -65)
                    break;
                if (!--value_21)
                    break;
            } while (value_21 < value_22);
        }
    LABEL_104:
        value_42 = pointer_1[1];
        result = value_20 + 1;
        if (value_20 + 1 <= value_42) {
            *(uint8 *)(*pointer_1 + value_20) = value_21;
            value_42 = pointer_1[1];
            result = pointer_1[2] + 1;
        }
        value_3 = result + value_21;
        pointer_1[2] = result;
        if (result + value_21 > value_42)
            goto LABEL_176;
    LABEL_133:
        result = (uint64)memcpy((void *)(*pointer_1 + result), text_1, value_21);
    LABEL_175:
        value_3 = pointer_1[2] + value_21;
    LABEL_176:
        pointer_1[2] = value_3;
        break;
    default:
        return result;
    }
    return result;
}

// Appends a group of 32 bit values to a packet.
uint64 encode_vector_fields_cb7f0(uint64 *pointer_1, int64 *pointer_2) {
    uint64 value_1, result, value_3, value_4, value_5, value_7, value_8, value_10;
    int64 value_2, value_6, value_9;

    value_1 = pointer_1[2];
    value_2 = *pointer_2;
    result = pointer_1[1];
    value_3 = value_1 + 4;
    if (value_1 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_1) = value_2;
        result = pointer_1[1];
        value_3 = pointer_1[2] + 4;
    }
    value_4 = value_3 + 4;
    pointer_1[2] = value_3;
    if (value_3 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_3) = HIGH32(value_2);
        result = pointer_1[1];
        value_4 = pointer_1[2] + 4;
    }
    pointer_1[2] = value_4;
    value_5 = value_4 + 4;
    value_6 = pointer_2[1];
    if (value_4 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_4) = value_6;
        result = pointer_1[1];
        value_5 = pointer_1[2] + 4;
    }
    value_7 = value_5 + 4;
    pointer_1[2] = value_5;
    if (value_5 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_5) = HIGH32(value_6);
        result = pointer_1[1];
        value_7 = pointer_1[2] + 4;
    }
    pointer_1[2] = value_7;
    value_8 = value_7 + 4;
    value_9 = pointer_2[2];
    if (value_7 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_7) = value_9;
        result = pointer_1[1];
        value_8 = pointer_1[2] + 4;
    }
    value_10 = value_8 + 4;
    pointer_1[2] = value_8;
    if (value_8 + 4 <= result) {
        result = *pointer_1;
        *(uint32 *)(*pointer_1 + value_8) = HIGH32(value_9);
        value_10 = pointer_1[2] + 4;
    }
    pointer_1[2] = value_10;
    return result;
}

// Serialises one entity's state in compact form.
uint64 encode_entity_state_cb8d0(uint64 *pointer_1, int64 arg_1) {
    uint32 value_1;
    int64 value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_15, value_16,
        value_17;
    int64 value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27, value_28, value_29, value_30,
        value_31;
    int64 value_33;
    uint64 result, value_13, value_14;
    Vec128 vector_1, vector_2, vector_3, vector_4;
    int value_32;
    float amount_1;

    value_1 = (*(uint32 *)arg_1 & 0xFFFFE6FE) + 2048;
    if (!AT(uint8, arg_1, 9))
        value_1 = *(uint32 *)arg_1 & 0xFFFFE6FE;
    if (AT(uint8, arg_1, 7))
        LOW16(value_1) = ((AT(uint8, arg_1, 8) != 0) << 8) | value_1 | ((AT(uint8, arg_1, 138) != 0) << 12) | 1;
    value_2 = pointer_1[2];
    value_3 = value_2 + 2;
    if ((uint64)(value_2 + 2) <= pointer_1[1]) {
        *(uint16 *)(*pointer_1 + value_2) = value_1;
        value_3 = pointer_1[2] + 2LL;
    }
    pointer_1[2] = value_3;
    encode_vector_fields_cb7f0(pointer_1, arg_1 + 24);
    value_4 = pointer_1[2];
    result = pointer_1[1];
    value_5 = value_4 + 4;
    if (value_4 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_4) = AT(uint32, arg_1, 48);
        result = pointer_1[1];
        value_5 = pointer_1[2] + 4LL;
    }
    value_6 = value_5 + 4;
    pointer_1[2] = value_5;
    if (value_5 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_5) = AT(uint32, arg_1, 52);
        result = pointer_1[1];
        value_6 = pointer_1[2] + 4LL;
    }
    value_7 = value_6 + 4;
    pointer_1[2] = value_6;
    if (value_6 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_6) = AT(uint32, arg_1, 56);
        result = pointer_1[1];
        value_7 = pointer_1[2] + 4LL;
    }
    value_8 = value_7 + 4;
    pointer_1[2] = value_7;
    if (value_7 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_7) = AT(uint32, arg_1, 60);
        result = pointer_1[1];
        value_8 = pointer_1[2] + 4LL;
    }
    value_9 = value_8 + 1;
    pointer_1[2] = value_8;
    if (value_8 + 1 <= result) {
        *(uint8 *)(*pointer_1 + value_8) = AT(uint8, arg_1, 2);
        result = pointer_1[1];
        value_9 = pointer_1[2] + 1LL;
    }
    value_10 = value_9 + 4;
    pointer_1[2] = value_9;
    if (value_9 + 4 <= result) {
        *(uint32 *)(*pointer_1 + value_9) = AT(uint32, arg_1, 12);
        result = pointer_1[1];
        value_10 = pointer_1[2] + 4LL;
    }
    value_11 = value_10 + 1;
    pointer_1[2] = value_10;
    if (value_10 + 1 <= result) {
        *(uint8 *)(*pointer_1 + value_10) = AT(uint8, arg_1, 3);
        result = pointer_1[1];
        value_11 = pointer_1[2] + 1LL;
    }
    value_12 = value_11 + 1;
    pointer_1[2] = value_11;
    if (value_11 + 1 <= result) {
        *(uint8 *)(*pointer_1 + value_11) = AT(uint8, arg_1, 4);
        result = pointer_1[1];
        value_12 = pointer_1[2] + 1LL;
    }
    value_13 = value_12 + 4;
    pointer_1[2] = value_12;
    if (value_12 + 4 <= result) {
        result = AT(uint32, arg_1, 16);
        *(uint32 *)(*pointer_1 + value_12) = result;
        value_13 = pointer_1[2] + 4LL;
    }
    pointer_1[2] = value_13;
    if (AT(uint8, arg_1, 7)) {
        value_14 = pointer_1[1];
        value_15 = value_13 + 4;
        if (value_13 + 4 <= value_14) {
            *(uint32 *)(*pointer_1 + value_13) = AT(uint32, arg_1, 20);
            value_14 = pointer_1[1];
            value_15 = pointer_1[2] + 4LL;
        }
        value_16 = value_15 + 1;
        pointer_1[2] = value_15;
        if (value_15 + 1 <= value_14) {
            *(uint8 *)(*pointer_1 + value_15) = AT(uint8, arg_1, 5);
            value_14 = pointer_1[1];
            value_16 = pointer_1[2] + 1LL;
        }
        value_17 = value_16 + 1;
        pointer_1[2] = value_16;
        if (value_16 + 1 <= value_14) {
            *(uint8 *)(*pointer_1 + value_16) = AT(uint8, arg_1, 6);
            value_17 = pointer_1[2] + 1LL;
        }
        pointer_1[2] = value_17;
        encode_vector_fields_cb7f0(pointer_1, arg_1 + 64);
        value_18 = pointer_1[2];
        result = pointer_1[1];
        value_19 = value_18 + 4;
        if (value_18 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_18) = AT(uint32, arg_1, 88);
            result = pointer_1[1];
            value_19 = pointer_1[2] + 4LL;
        }
        value_20 = value_19 + 4;
        pointer_1[2] = value_19;
        if (value_19 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_19) = AT(uint32, arg_1, 92);
            result = pointer_1[1];
            value_20 = pointer_1[2] + 4LL;
        }
        value_21 = value_20 + 4;
        pointer_1[2] = value_20;
        if (value_20 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_20) = AT(uint32, arg_1, 96);
            result = pointer_1[1];
            value_21 = pointer_1[2] + 4LL;
        }
        value_22 = value_21 + 4;
        pointer_1[2] = value_21;
        if (value_21 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_21) = AT(uint32, arg_1, 100);
            result = pointer_1[1];
            value_22 = pointer_1[2] + 4LL;
        }
        value_23 = value_22 + 4;
        pointer_1[2] = value_22;
        if (value_22 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_22) = AT(uint32, arg_1, 104);
            result = pointer_1[1];
            value_23 = pointer_1[2] + 4LL;
        }
        value_24 = value_23 + 4;
        pointer_1[2] = value_23;
        if (value_23 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_23) = AT(uint32, arg_1, 108);
            result = pointer_1[1];
            value_24 = pointer_1[2] + 4LL;
        }
        value_25 = value_24 + 4;
        pointer_1[2] = value_24;
        if (value_24 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_24) = AT(uint32, arg_1, 112);
            result = pointer_1[1];
            value_25 = pointer_1[2] + 4LL;
        }
        value_26 = value_25 + 4;
        pointer_1[2] = value_25;
        if (value_25 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_25) = AT(uint32, arg_1, 116);
            result = pointer_1[1];
            value_26 = pointer_1[2] + 4LL;
        }
        value_27 = value_26 + 4;
        pointer_1[2] = value_26;
        if (value_26 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_26) = AT(uint32, arg_1, 120);
            result = pointer_1[1];
            value_27 = pointer_1[2] + 4LL;
        }
        value_28 = value_27 + 4;
        pointer_1[2] = value_27;
        if (value_27 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_27) = AT(uint32, arg_1, 124);
            result = pointer_1[1];
            value_28 = pointer_1[2] + 4LL;
        }
        value_29 = value_28 + 4;
        pointer_1[2] = value_28;
        if (value_28 + 4 <= result) {
            *(uint32 *)(*pointer_1 + value_28) = AT(uint32, arg_1, 128);
            result = pointer_1[1];
            value_29 = pointer_1[2] + 4LL;
        }
        value_30 = value_29 + 1;
        pointer_1[2] = value_29;
        if (value_29 + 1 <= result) {
            *(uint8 *)(*pointer_1 + value_29) = AT(uint8, arg_1, 132);
            result = pointer_1[1];
            value_30 = pointer_1[2] + 1LL;
        }
        value_13 = value_30 + 1;
        pointer_1[2] = value_30;
        if (value_30 + 1 <= result) {
            result = AT(uint8, arg_1, 133);
            *(uint8 *)(*pointer_1 + value_30) = result;
            value_13 = pointer_1[2] + 1LL;
        }
        pointer_1[2] = value_13;
        if (AT(uint8, arg_1, 8)) {
            result = value_13 + 4;
            if (value_13 + 4 <= pointer_1[1]) {
                *(uint32 *)(*pointer_1 + value_13) = AT(uint32, arg_1, 134);
                result = pointer_1[2] + 4LL;
            }
            value_13 = result;
            pointer_1[2] = result;
        }
        if (AT(uint8, arg_1, 138)) {
            result = value_13 + 2;
            if (value_13 + 2 <= pointer_1[1]) {
                *(uint16 *)(*pointer_1 + value_13) = AT(uint16, arg_1, 140);
                result = pointer_1[2] + 2LL;
            }
            value_13 = result;
            pointer_1[2] = result;
        }
    }
    if (AT(uint8, arg_1, 9)) {
        vector_1 = (Vec128)AT(uint32, arg_1, 144);
        if ((AT(uint32, arg_1, 144) & 0x7FFFFFFFu) <= 0x7F7FFFFF) {
            vector_1.m128_f32[0] = fmodf(vector_1.m128_f32[0], 6.2831855);
            vector_2 = vector_1;
            vector_2.m128_f32[0] = vector_1.m128_f32[0] + 6.2831855;
            vector_3 = v_blendvps(vector_1, vector_2, v_cmpltss(vector_1, (Vec128)0));
            vector_3.m128_f32[0] = (float)((float)(vector_3.m128_f32[0] / 6.2831855) * 65536.0) +
                                   AS_FLOAT(AS_UINT32((float)(vector_3.m128_f32[0] / 6.2831855) * 65536.0) & 0x80000000 | 0x3EFFFFFF);
            value_31 = (int64)v_roundss(vector_3, vector_3, 11).m128_f32[0];
        } else {
            LOW16(value_31) = 0;
        }
        result = value_13 + 2;
        if (value_13 + 2 <= pointer_1[1]) {
            *(uint16 *)(*pointer_1 + value_13) = value_31;
            result = pointer_1[2] + 2LL;
        }
        pointer_1[2] = result;
        if ((AT(uint32, arg_1, 148) & 0x7FFFFFFFu) <= 0x7F7FFFFF) {
            amount_1 = minf(1.5707964, maxf(-1.5707964, AT(float, arg_1, 148)));
            vector_4 = (Vec128)0x3FC90FDBu;
            vector_4.m128_f32[0] = (float)((float)(amount_1 / 1.5707964) * 32767.0) +
                                   AS_FLOAT(AS_UINT32((float)(amount_1 / 1.5707964) * 32767.0) & 0x80000000 | 0x3EFFFFFF);
            value_32 = (int)v_roundss(vector_4, vector_4, 11).m128_f32[0];
        } else {
            LOW16(value_32) = 0;
        }
        value_33 = result + 2;
        if (result + 2 <= pointer_1[1]) {
            *(uint16 *)(*pointer_1 + result) = value_32;
            value_33 = pointer_1[2] + 2LL;
        }
        pointer_1[2] = value_33;
    }
    return result;
}

// Reads a length prefixed UTF-8 string from a packet.
void decode_packet_string_cc550(uint8 **pointer_1, uint64 arg_1, uint8 *pointer_2, void *pointer_3) {
    uint8 value_1, value_5;
    bool value_2;
    uint64 value_3, value_6;
    int value_4;
    uint32 value_7, value_8, value_9;
    int64 value_10, value_11, value_12;
    uint8 *pointer_4;
    uint8 *pointer_5;
    uint8 *pointer_6;
    uint8 *pointer_7;
    char *text;
    uint8 *pointer_8;
    uint8 *pointer_9;

    if (!*((uint32 *)pointer_1 + 4)) {
        pointer_4 = pointer_1[1];
        if (!pointer_4) {
            pointer_1[2] = (uint8 *)0xFFFFFFFFLL;
            pointer_1[3] = 0;
            return;
        }
        pointer_5 = *pointer_1;
        pointer_6 = pointer_4 - 1;
        pointer_7 = *pointer_1 + 1;
        *pointer_1 = pointer_7;
        pointer_1[1] = pointer_6;
        if (pointer_5)
            value_1 = *pointer_5;
        else
            value_1 = 0;
        if (arg_1 >= value_1) {
            value_2 = (uint64)pointer_6 < value_1;
            pointer_8 = &pointer_6[-value_1];
            if (value_2) {
                pointer_1[2] = (uint8 *)0xFFFFFFFFLL;
                pointer_1[3] = 0;
                return;
            }
            *pointer_1 = &pointer_7[value_1];
            pointer_1[1] = pointer_8;
            if (!value_1) {
            LABEL_40:
                memcpy(pointer_3, pointer_7, value_1);
                *((uint8 *)pointer_3 + value_1) = 0;
                *pointer_2 = value_1;
                return;
            }
            pointer_9 = pointer_5 + 3;
            value_3 = 0;
            while (1) {
                while (1) {
                    value_4 = pointer_7[value_3];
                    if ((value_4 & 0x80u) != 0)
                        break;
                    if (++value_3 >= value_1)
                        goto LABEL_40;
                }
                value_5 = value_4 + 62;
                value_6 = 1;
                value_7 = 191;
                value_8 = 128;
                if ((uint8)(value_4 + 62) >= 0x1Eu) {
                    if ((value_4 & 0xF0) == 0xE0) {
                        value_6 = 2;
                        if (value_4 == 224) {
                            value_8 = 160;
                        } else if (value_4 == 237) {
                            value_7 = 159;
                        }
                    } else {
                        if ((uint8)(value_4 + 16) > 4u)
                            break;
                        value_6 = 3;
                        if (value_4 == 240) {
                            value_8 = 144;
                        } else if (value_4 == 244) {
                            value_7 = 143;
                        }
                    }
                }
                if (value_1 + ~value_3 < value_6)
                    break;
                value_9 = pointer_7[value_3 + 1];
                if (value_8 > value_9 || value_7 < value_9)
                    break;
                if (value_5 >= 0x1Eu) {
                    value_10 = 2;
                    if (value_6 >= 3)
                        value_10 = value_6;
                    value_11 = 0;
                    value_12 = value_10 - 1;
                    while ((char)pointer_9[value_3 + value_11] < -64) {
                        if (value_12 == ++value_11)
                            goto LABEL_25;
                    }
                    break;
                }
            LABEL_25:
                value_3 += value_6 + 1;
                if (value_3 >= value_1)
                    goto LABEL_40;
            }
            text = "utf-8";
        } else {
            text = "string too long";
        }
        pointer_1[2] = (uint8 *)4294967290LL;
        pointer_1[3] = (uint8 *)text;
    }
}

// Reads a group of 32 and 64 bit values from a packet.
uint64 decode_packet_value_group_cc750(uint32 **pointer_1, uint64 *pointer_2) {
    uint64 value_1, value_2, value_3, result, value_4;
    uint32 *pointer_3;
    uint32 *pointer_4;
    uint32 *pointer_5;
    uint32 *pointer_6;
    uint32 *pointer_7;

    if (*((uint32 *)pointer_1 + 4)) {
        value_1 = 0;
    LABEL_8:
        *pointer_2 = value_1;
    LABEL_9:
        value_3 = 0;
    LABEL_10:
        pointer_2[1] = value_3;
    LABEL_11:
        result = 0;
        pointer_2[2] = 0;
        return result;
    }
    pointer_3 = pointer_1[1];
    if ((uint64)pointer_3 < 4) {
        value_1 = 0;
    LABEL_7:
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_8;
    }
    pointer_4 = *pointer_1;
    value_2 = (uint64)(pointer_3 - 1);
    ++*pointer_1;
    pointer_1[1] = pointer_3 - 1;
    if (pointer_4) {
        value_1 = *pointer_4;
        if (value_2 <= 3)
            goto LABEL_7;
    } else {
        value_1 = 0;
        if (value_2 <= 3)
            goto LABEL_7;
    }
    *pointer_1 = pointer_4 + 2;
    pointer_1[1] = pointer_3 - 2;
    *pointer_2 = value_1 | ((uint64)pointer_4[1] << 32);
    if ((uint64)(pointer_3 - 2) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_9;
    }
    pointer_5 = *pointer_1;
    value_4 = (uint64)(pointer_3 - 3);
    ++*pointer_1;
    pointer_1[1] = pointer_3 - 3;
    if (pointer_5) {
        value_3 = *pointer_5;
        if (value_4 <= 3) {
        LABEL_17:
            pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
            pointer_1[3] = 0;
            goto LABEL_10;
        }
    } else {
        value_3 = 0;
        if (value_4 <= 3)
            goto LABEL_17;
    }
    *pointer_1 = pointer_5 + 2;
    pointer_1[1] = pointer_3 - 4;
    pointer_2[1] = value_3 | ((uint64)pointer_5[1] << 32);
    pointer_6 = pointer_1[1];
    if ((uint64)pointer_6 < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_11;
    }
    pointer_7 = (*pointer_1)++;
    pointer_1[1] = pointer_6 - 1;
    if (pointer_7)
        result = *pointer_7;
    else
        result = 0;
    if ((uint64)(pointer_6 - 1) >= 4) {
        *pointer_1 = pointer_7 + 2;
        pointer_1[1] = pointer_6 - 2;
        result |= (uint64)pointer_7[1] << 32;
    } else {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
    }
    pointer_2[2] = result;
    return result;
}

// Reads a counted list of typed values from a packet.
void decode_packet_value_list_cc8c0(void *pointer_1, int64 arg_1, int64 arg_2) {
    int64 value_1;
    char value_2, value_3;
    uint64 value_4, value_6, value_8;
    int value_5, value_7;
    char *text_1;
    int *pointer_2;
    int *pointer_3;

    if (*((uint32 *)pointer_1 + 4))
        goto LABEL_2;
    value_1 = *((uint64 *)pointer_1 + 1);
    if (!value_1) {
        *((uint64 *)pointer_1 + 2) = 0xFFFFFFFFLL;
        *((uint64 *)pointer_1 + 3) = 0;
        goto LABEL_2;
    }
    text_1 = (char *)(*(uint64 *)pointer_1)++;
    *((uint64 *)pointer_1 + 1) = value_1 - 1;
    if (!text_1) {
    LABEL_2:
        *(uint8 *)arg_2 = 0;
        return;
    }
    value_2 = *text_1;
    value_3 = 64;
    if ((uint8)value_2 < 0x40u)
        value_3 = value_2;
    *(uint8 *)arg_2 = value_3;
    if (value_2) {
        value_4 = 0;
        do {
            value_5 = 0;
            if (!*((uint32 *)pointer_1 + 4)) {
                value_6 = *((uint64 *)pointer_1 + 1);
                if (value_6 > 3) {
                    pointer_2 = *(int **)pointer_1;
                    *(uint64 *)pointer_1 += 4LL;
                    *((uint64 *)pointer_1 + 1) = value_6 - 4;
                    value_5 = 0;
                    if (pointer_2)
                        value_5 = *pointer_2;
                } else {
                    *((uint64 *)pointer_1 + 2) = 0xFFFFFFFFLL;
                    *((uint64 *)pointer_1 + 3) = 0;
                    value_5 = 0;
                }
            }
            *(uint32 *)(arg_1 + 8 * value_4) = value_5;
            value_7 = 0;
            if (!*((uint32 *)pointer_1 + 4)) {
                value_8 = *((uint64 *)pointer_1 + 1);
                if (value_8 <= 3) {
                    *((uint64 *)pointer_1 + 2) = 0xFFFFFFFFLL;
                    *((uint64 *)pointer_1 + 3) = 0;
                } else {
                    pointer_3 = *(int **)pointer_1;
                    *(uint64 *)pointer_1 += 4LL;
                    *((uint64 *)pointer_1 + 1) = value_8 - 4;
                    if (pointer_3)
                        value_7 = *pointer_3;
                }
            }
            *(uint32 *)(arg_1 + 8 * value_4++ + 4) = value_7;
        } while (value_4 < *(uint8 *)arg_2);
    }
}

extern _UNKNOWN loc_2C;
extern _UNKNOWN loc_2D;

// Unpacks one entity's state from a packet.
int64 decode_entity_state_cc9e0(uint32 **pointer_1, int16 *pointer_2) {
    Vec128 vector_1, vector_2;
    double amount_1;
    int16 value_1, value_7, value_11, value_12;
    uint16 value_2, value_8;
    char value_3, value_4, value_5, value_19;
    uint32 value_6, value_10, value_13, value_14, value_16, value_17, value_18, value_20, value_21, value_22, value_23, value_24, value_25;
    float amount_2;
    uint64 value_9;
    int64 result;
    uint8 value_15;
    uint32 *pointer_3;
    int16 *pointer_4;
    uint32 *pointer_5;
    uint32 **pointer_6;
    uint32 *pointer_7;
    uint32 *pointer_8;
    uint32 *pointer_9;
    int16 *pointer_10;
    uint32 *pointer_11;
    uint32 *pointer_12;
    int16 *pointer_13;
    uint32 *pointer_14;
    int16 *pointer_15;
    uint32 *pointer_16;
    uint32 *pointer_17;
    int16 *pointer_18;
    uint32 *pointer_19;
    uint32 *pointer_20;
    uint32 *pointer_21;
    uint32 *pointer_22;
    uint32 *pointer_23;
    int16 *pointer_24;
    uint32 *pointer_25;
    uint32 *pointer_26;
    int16 *pointer_27;
    uint32 *pointer_28;
    uint32 *pointer_29;
    int16 *pointer_30;
    uint32 *pointer_31;
    uint32 *pointer_32;
    int16 *pointer_33;
    uint32 *pointer_34;
    uint32 *pointer_35;
    uint32 *pointer_36;
    uint32 *pointer_37;
    int16 *pointer_38;
    uint32 *pointer_39;
    int16 *pointer_40;

    amount_1 = 0.0;
    AT(uint128, pointer_2, 60) = 0u;
    AT(uint128, pointer_2, 68) = 0u;
    *((uint128 *)pointer_2 + 6) = 0u;
    *((uint128 *)pointer_2 + 7) = 0u;
    *((uint128 *)pointer_2 + 4) = 0u;
    *((uint128 *)pointer_2 + 5) = 0u;
    *((uint128 *)pointer_2 + 2) = 0u;
    *((uint128 *)pointer_2 + 3) = 0u;
    *(uint128 *)pointer_2 = 0u;
    *((uint128 *)pointer_2 + 1) = 0u;
    if (!*((uint32 *)pointer_1 + 4)) {
        pointer_3 = pointer_1[1];
        if ((uint64)pointer_3 > 1) {
            pointer_4 = (int16 *)*pointer_1;
            *pointer_1 = (uint32 *)((char *)*pointer_1 + 2);
            pointer_1[1] = (uint32 *)((char *)pointer_3 - 2);
            if (pointer_4) {
                value_1 = *pointer_4;
                goto LABEL_7;
            }
        } else {
            pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
            pointer_1[3] = 0;
        }
    }
    value_1 = 0;
LABEL_7:
    *pointer_2 = value_1;
    ((uint64 (*)())decode_packet_value_group_cc750)(pointer_1, pointer_2 + 12, 0.0);
    if (*((uint32 *)pointer_1 + 4)) {
    LABEL_10:
        *((uint32 *)pointer_2 + 12) = 0;
        pointer_6 = pointer_1 + 1;
        *((uint32 *)pointer_2 + 13) = 0;
    LABEL_11:
        *((uint32 *)pointer_2 + 14) = 0;
    LABEL_12:
        *((uint32 *)pointer_2 + 15) = 0;
    LABEL_13:
        *((uint8 *)pointer_2 + 2) = 0;
    LABEL_14:
        *((uint32 *)pointer_2 + 3) = 0;
        *((uint8 *)pointer_2 + 3) = 0;
    LABEL_15:
        *((uint8 *)pointer_2 + 4) = 0;
    LABEL_16:
        *((uint32 *)pointer_2 + 4) = 0;
        value_2 = *pointer_2;
        if ((*pointer_2 & 1) == 0)
            goto LABEL_59;
        *((uint8 *)pointer_2 + 7) = 1;
        goto LABEL_18;
    }
    pointer_5 = pointer_1[1];
    if ((uint64)pointer_5 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_10;
    }
    pointer_8 = (*pointer_1)++;
    pointer_1[1] = pointer_5 - 1;
    if (pointer_8)
        *(uint64 *)&amount_1 = *pointer_8;
    else
        amount_1 = 0.0;
    *((uint32 *)pointer_2 + 12) = LOW32(amount_1);
    pointer_10 = pointer_2 + 26;
    pointer_6 = pointer_1 + 1;
    pointer_11 = pointer_1[1];
    if ((uint64)pointer_11 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        *(uint32 *)pointer_10 = 0;
        goto LABEL_11;
    }
    pointer_12 = (*pointer_1)++;
    pointer_1[1] = pointer_11 - 1;
    if (pointer_12)
        *(uint64 *)&amount_1 = *pointer_12;
    else
        amount_1 = 0.0;
    *(uint32 *)pointer_10 = LOW32(amount_1);
    if ((uint64)(pointer_11 - 1) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_11;
    }
    pointer_20 = (*pointer_1)++;
    pointer_1[1] = pointer_11 - 2;
    if (pointer_20)
        *(uint64 *)&amount_1 = *pointer_20;
    else
        amount_1 = 0.0;
    *((uint32 *)pointer_2 + 14) = LOW32(amount_1);
    if ((uint64)(pointer_11 - 2) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_12;
    }
    pointer_22 = (*pointer_1)++;
    pointer_1[1] = pointer_11 - 3;
    if (pointer_22)
        *(uint64 *)&amount_1 = *pointer_22;
    else
        amount_1 = 0.0;
    *((uint32 *)pointer_2 + 15) = LOW32(amount_1);
    if (pointer_11 == (uint32 *)((char *)&loc_B + 1)) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_13;
    }
    pointer_24 = (int16 *)*pointer_1;
    *pointer_1 = (uint32 *)((char *)*pointer_1 + 1);
    pointer_1[1] = (uint32 *)((char *)pointer_11 - 13);
    if (pointer_24) {
        value_15 = *(uint8 *)pointer_24;
        *((uint8 *)pointer_2 + 2) = *(uint8 *)pointer_24;
        if (value_15 > 6u) {
            pointer_1[2] = (uint32 *)4294967290LL;
            pointer_1[3] = (uint32 *)"move";
            *((uint32 *)pointer_2 + 3) = 0;
            *(int16 *)((char *)pointer_2 + 3) = 0;
            goto LABEL_16;
        }
    } else {
        *((uint8 *)pointer_2 + 2) = 0;
    }
    pointer_25 = *pointer_6;
    if ((uint64)*pointer_6 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_14;
    }
    pointer_26 = (*pointer_1)++;
    pointer_1[1] = pointer_25 - 1;
    if (pointer_26)
        value_16 = *pointer_26;
    else
        value_16 = 0;
    *((uint32 *)pointer_2 + 3) = value_16;
    if (pointer_25 == (uint32 *)((char *)0x1LL + 3)) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        *(int16 *)((char *)pointer_2 + 3) = 0;
        goto LABEL_16;
    }
    *pointer_1 = (uint32 *)((char *)pointer_26 + 5);
    pointer_1[1] = (uint32 *)((char *)pointer_25 - 5);
    *((uint8 *)pointer_2 + 3) = *((uint8 *)pointer_26 + 4);
    if (pointer_25 == (uint32 *)0x1LL + 1) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_15;
    }
    pointer_30 = (int16 *)*pointer_1;
    *pointer_1 = (uint32 *)((char *)*pointer_1 + 1);
    pointer_1[1] = (uint32 *)((char *)pointer_25 - 6);
    if (pointer_30)
        value_19 = *(uint8 *)pointer_30;
    else
        value_19 = 0;
    *((uint8 *)pointer_2 + 4) = value_19;
    if ((uint64)pointer_25 - 6 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_16;
    }
    *pointer_1 = (uint32 *)((char *)pointer_30 + 5);
    pointer_1[1] = (uint32 *)((char *)pointer_25 - 10);
    *((uint32 *)pointer_2 + 4) = *(uint32 *)((char *)pointer_30 + 1);
    value_2 = *pointer_2;
    if ((*pointer_2 & 1) == 0)
        goto LABEL_59;
    *((uint8 *)pointer_2 + 7) = 1;
    pointer_32 = *pointer_6;
    if ((uint64)*pointer_6 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
    LABEL_18:
        *((uint32 *)pointer_2 + 5) = 0;
    LABEL_19:
        *((uint8 *)pointer_2 + 5) = 0;
        goto LABEL_20;
    }
    pointer_36 = (*pointer_1)++;
    pointer_1[1] = pointer_32 - 1;
    if (pointer_36)
        value_23 = *pointer_36;
    else
        value_23 = 0;
    *((uint32 *)pointer_2 + 5) = value_23;
    if (pointer_32 == (uint32 *)((char *)0x1LL + 3)) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_19;
    }
    *pointer_1 = (uint32 *)((char *)pointer_36 + 5);
    pointer_1[1] = (uint32 *)((char *)pointer_32 - 5);
    *((uint8 *)pointer_2 + 5) = *((uint8 *)pointer_36 + 4);
    if (pointer_32 == (uint32 *)0x1LL + 1) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_20;
    }
    pointer_38 = (int16 *)*pointer_1;
    *pointer_1 = (uint32 *)((char *)*pointer_1 + 1);
    pointer_1[1] = (uint32 *)((char *)pointer_32 - 6);
    if (!pointer_38) {
    LABEL_20:
        value_3 = 0;
        goto LABEL_21;
    }
    value_3 = *(uint8 *)pointer_38;
LABEL_21:
    *((uint8 *)pointer_2 + 6) = value_3;
    ((uint64 (*)())decode_packet_value_group_cc750)(pointer_1, pointer_2 + 32, amount_1);
    if (*((uint32 *)pointer_1 + 4)) {
    LABEL_24:
        *((uint32 *)pointer_2 + 22) = 0;
    LABEL_25:
        *((uint32 *)pointer_2 + 23) = 0;
    LABEL_26:
        *((uint32 *)pointer_2 + 24) = 0;
    LABEL_27:
        *((uint32 *)pointer_2 + 25) = 0;
        *((uint32 *)pointer_2 + 26) = 0;
    LABEL_28:
        *((uint32 *)pointer_2 + 27) = 0;
    LABEL_29:
        *((uint32 *)pointer_2 + 28) = 0;
        *((uint32 *)pointer_2 + 29) = 0;
    LABEL_30:
        *((uint32 *)pointer_2 + 30) = 0;
    LABEL_31:
        *((uint32 *)pointer_2 + 31) = 0;
    LABEL_32:
        *((uint32 *)pointer_2 + 32) = 0;
    LABEL_33:
        *((uint8 *)pointer_2 + 132) = 0;
    LABEL_34:
        value_4 = 0;
        goto LABEL_35;
    }
    pointer_7 = *pointer_6;
    if ((uint64)*pointer_6 <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_24;
    }
    pointer_9 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 1;
    if (pointer_9)
        value_6 = *pointer_9;
    else
        value_6 = 0;
    *((uint32 *)pointer_2 + 22) = value_6;
    if ((uint64)(pointer_7 - 1) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_25;
    }
    pointer_19 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 2;
    if (pointer_19)
        value_10 = *pointer_19;
    else
        value_10 = 0;
    *((uint32 *)pointer_2 + 23) = value_10;
    if ((uint64)(pointer_7 - 2) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_26;
    }
    pointer_21 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 3;
    if (pointer_21)
        value_13 = *pointer_21;
    else
        value_13 = 0;
    *((uint32 *)pointer_2 + 24) = value_13;
    if ((uint64)(pointer_7 - 3) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_27;
    }
    pointer_23 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 4;
    if (pointer_23)
        value_14 = *pointer_23;
    else
        value_14 = 0;
    pointer_27 = pointer_2 + 52;
    *((uint32 *)pointer_2 + 25) = value_14;
    if ((uint64)(pointer_7 - 4) <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        *(uint32 *)pointer_27 = 0;
        goto LABEL_28;
    }
    pointer_28 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 5;
    if (pointer_28)
        value_17 = *pointer_28;
    else
        value_17 = 0;
    *(uint32 *)pointer_27 = value_17;
    if ((uint64)(pointer_7 - 5) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_28;
    }
    pointer_29 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 6;
    if (pointer_29)
        value_18 = *pointer_29;
    else
        value_18 = 0;
    *((uint32 *)pointer_2 + 27) = value_18;
    if ((uint64)(pointer_7 - 6) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_29;
    }
    pointer_31 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 7;
    if (pointer_31)
        value_20 = *pointer_31;
    else
        value_20 = 0;
    pointer_33 = pointer_2 + 58;
    *((uint32 *)pointer_2 + 28) = value_20;
    if ((uint64)(pointer_7 - 7) <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        *(uint32 *)pointer_33 = 0;
        goto LABEL_30;
    }
    pointer_34 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 8;
    if (pointer_34)
        value_21 = *pointer_34;
    else
        value_21 = 0;
    *(uint32 *)pointer_33 = value_21;
    if ((uint64)(pointer_7 - 8) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_30;
    }
    pointer_35 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 9;
    if (pointer_35)
        value_22 = *pointer_35;
    else
        value_22 = 0;
    *((uint32 *)pointer_2 + 30) = value_22;
    if ((uint64)(pointer_7 - 9) < 4) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_31;
    }
    pointer_37 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 10;
    if (pointer_37)
        value_24 = *pointer_37;
    else
        value_24 = 0;
    *((uint32 *)pointer_2 + 31) = value_24;
    if ((uint64)(pointer_7 - 10) <= 3) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_32;
    }
    pointer_39 = (*pointer_1)++;
    pointer_1[1] = pointer_7 - 11;
    if (pointer_39)
        value_25 = *pointer_39;
    else
        value_25 = 0;
    *((uint32 *)pointer_2 + 32) = value_25;
    if (pointer_7 == (uint32 *)&loc_2C) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_33;
    }
    *pointer_1 = (uint32 *)((char *)pointer_39 + 5);
    pointer_1[1] = (uint32 *)((char *)pointer_7 - 45);
    *((uint8 *)pointer_2 + 132) = *((uint8 *)pointer_39 + 4);
    if (pointer_7 == (uint32 *)&loc_2D) {
        pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
        pointer_1[3] = 0;
        goto LABEL_34;
    }
    pointer_40 = (int16 *)*pointer_1;
    *pointer_1 = (uint32 *)((char *)*pointer_1 + 1);
    value_4 = 1;
    pointer_1[1] = (uint32 *)((char *)pointer_7 - 46);
    if (pointer_40) {
        value_5 = *(uint8 *)pointer_40;
        goto LABEL_36;
    }
LABEL_35:
    value_5 = 0;
LABEL_36:
    *((uint8 *)pointer_2 + 133) = value_5;
    value_2 = *pointer_2;
    if ((*pointer_2 & 0x100) != 0) {
        *((uint8 *)pointer_2 + 8) = 1;
        if (value_4) {
            if ((uint64)*pointer_6 > 3) {
                pointer_13 = (int16 *)*pointer_1;
                pointer_14 = *pointer_6 - 1;
                ++*pointer_1;
                pointer_1[1] = pointer_14;
                if (pointer_13)
                    AT(uint32, pointer_2, 67) = *(uint32 *)pointer_13;
            } else {
                pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
                pointer_1[3] = 0;
            }
        }
    }
    if ((value_2 & 0x1000) != 0) {
        *((uint8 *)pointer_2 + 138) = 1;
        if (!*((uint32 *)pointer_1 + 4)) {
            if ((uint64)*pointer_6 > 1) {
                pointer_15 = (int16 *)*pointer_1;
                pointer_16 = (uint32 *)((char *)*pointer_6 - 2);
                *pointer_1 = (uint32 *)((char *)*pointer_1 + 2);
                pointer_1[1] = pointer_16;
                if (pointer_15) {
                    value_7 = *pointer_15;
                LABEL_58:
                    pointer_2[70] = value_7;
                    goto LABEL_59;
                }
            } else {
                pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
                pointer_1[3] = 0;
            }
        }
        value_7 = 0;
        goto LABEL_58;
    }
LABEL_59:
    if ((value_2 & 0x800) != 0) {
        amount_2 = 0.0;
        if (*((uint32 *)pointer_1 + 4)) {
            value_8 = 0;
        LABEL_81:
            *((uint8 *)pointer_2 + 9) = 1;
            vector_1.m128_f32[0] = (float)((float)value_8 * 0.000015258789) * 6.2831855;
            vector_2 = vector_1;
            vector_2.m128_f32[0] = vector_1.m128_f32[0] + -6.2831855;
            *((uint32 *)pointer_2 + 36) = v_blendvps(vector_1, vector_2, v_cmpltss((Vec128)0x40490FDBu, vector_1)).m128_u32[0];
            *((float *)pointer_2 + 37) = (float)(amount_2 / 32767.0) * 1.5707964;
            goto LABEL_82;
        }
        pointer_17 = *pointer_6;
        if ((uint64)*pointer_6 <= 1) {
            pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
            pointer_1[3] = 0;
            value_8 = 0;
            goto LABEL_81;
        }
        pointer_18 = (int16 *)*pointer_1;
        value_9 = (uint64)pointer_17 - 2;
        *pointer_1 = (uint32 *)((char *)*pointer_1 + 2);
        pointer_1[1] = (uint32 *)((char *)pointer_17 - 2);
        if (pointer_18) {
            value_8 = *pointer_18;
            if (value_9 <= 1) {
            LABEL_66:
                pointer_1[2] = (uint32 *)0xFFFFFFFFLL;
                pointer_1[3] = 0;
                goto LABEL_81;
            }
        } else {
            value_8 = 0;
            if (value_9 <= 1)
                goto LABEL_66;
        }
        *pointer_1 = (uint32 *)(pointer_18 + 2);
        pointer_1[1] = pointer_17 - 1;
        value_11 = pointer_18[1];
        value_12 = -32767;
        if (value_11 >= -32766)
            value_12 = value_11;
        amount_2 = (float)value_12;
        goto LABEL_81;
    }
LABEL_82:
    result = value_2 & 0xE6FF;
    *pointer_2 = result;
    return result;
}

extern Vec256 ymmword_4F4A178;
extern Vec256 ymmword_4EF626A;
extern Vec256 ymmword_4EF62AA;
extern Vec256 ymmword_4EF62CA;

// Builds and sends the first realtime packet with the player's name and look.
int64 send_realtime_join_packet_cd3c0(void) {
    uint64 realtime_room_name_length_v1003_2;
    double amount_1;
    int64 result, value_1;
    Vec256 vector_1;
    int value_2;

    memset(&keepalive_packet_buffer_v1003, 0, 0x3498u);
    LOW8(ymmword_4F4A178.m256_f32[3]) = 1;
    realtime_room_name_length_v1003_2 = 24;
    if ((uint8)realtime_room_name_length_v1003 < 0x18uLL)
        realtime_room_name_length_v1003_2 = (uint8)realtime_room_name_length_v1003;
    if ((uint8)realtime_room_name_length_v1003 > 0x18uLL) {
        do {
            if (*((char *)&clock_sample_table_v1003 + realtime_room_name_length_v1003_2 + 26) > -65)
                break;
            if (!--realtime_room_name_length_v1003_2)
                break;
        } while (realtime_room_name_length_v1003_2 < (uint8)realtime_room_name_length_v1003);
    }
    memcpy((char *)&realtime_join_name_v1003 + 1, &block_4ef626a, realtime_room_name_length_v1003_2);
    *((uint8 *)&clock_sample_table_v1003 + realtime_room_name_length_v1003_2 + 350409) = 0;
    LOW8(realtime_join_name_v1003) = realtime_room_name_length_v1003_2;
    if (online_protocol_byte_4ef62f3) {
        value_1 = 0;
        value_2 = 0;
        vector_1 = block_ae98e0;
        update_sha256_836a0(&value_1, (int64)&ymmword_4EF626A.m256_f32[6] + 1, (uint8)byte_4ef6269);
        update_sha256_836a0(&value_1, &online_protocol_block_4ef63bd, 16);
        ((int64 (*)())finish_sha256_839d0)(&value_1, (char *)&realtime_key_material_v1003 + 6, -1.56712498683446e-22);
    }
    online_protocol_data_4f4bb56 = HIGH16(ymmword_4EF62AA.m256_f32[7]);
    *(int *)((char *)&online_client_int_4f4bb50 + 2) = *(uint32 *)((char *)&ymmword_4EF62AA.m256_f32[6] + 2);
    amount_1 = *(double *)ymmword_4EF62CA.m256_f32;
    online_protocol_data_4f4bb58 = block_4ef62ca;
    result = build_realtime_packet_c9790(&realtime_send_buffer_v1003, 0x494u, &value_1);
    if ((int)result < 0) {
        ++realtime_change_count_v1003;
    } else if (realtime_send_function_v1003) {
        return ((long (*)())realtime_send_function_v1003)(realtime_send_context_v1003, &realtime_send_buffer_v1003, (uint32)result,
                                                          amount_1);
    }
    return result;
}

// Copies received text into a fixed field, dropping bad characters.
int64 sanitize_chat_name_cdd90(uint128 *pointer_1, int64 arg_1, int arg_2) {
    int value_1, value_2, value_4, value_14;
    uint32 value_3, value_7, value_8, value_10, value_13;
    char value_5;
    int64 value_6, value_12;
    bool value_9;
    uint64 value_11;
    char *text_1;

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
    if (arg_2 <= 0)
        return 0;
    value_1 = 0;
    value_2 = 0;
    value_3 = 0;
    value_14 = arg_2;
    while (1) {
        value_5 = AT(uint8, arg_1, value_2);
        if (!value_5)
            break;
        if ((int)value_3 > 99)
            goto LABEL_34;
        value_6 = value_2 + 1LL;
        value_7 = 0;
        if (value_2 + 1 < arg_2)
            value_7 = AT(uint8, arg_1, value_6);
        text_1 = (char *)(arg_1 + value_2);
        if (value_5 < 0) {
            value_10 = 2;
            if ((uint8)(value_5 + 62) < 0x1Eu || (value_10 = 3, (value_5 & 0xF0) == 0xE0) ||
                (value_8 = 0, value_10 = 4, value_9 = 0, (uint8)(value_5 + 16) <= 4u)) {
                if ((int)(value_10 + value_2) > arg_2) {
                    value_9 = 0;
                    value_8 = value_10;
                    goto LABEL_19;
                }
                value_11 = 2;
                do {
                    value_9 = text_1[value_11 - 1] < -64;
                    if (text_1[value_11 - 1] >= -64)
                        break;
                } while (value_11++ < value_10);
                arg_2 = value_14;
                value_8 = value_10;
                if (value_5 == -32) {
                LABEL_25:
                    if (value_7 < 0xA0)
                        goto LABEL_3;
                }
            } else {
            LABEL_19:
                if (value_5 == -32)
                    goto LABEL_25;
            }
            if (value_5 == -19 && value_7 > 0x9F || value_5 == -16 && value_7 < 0x90 || value_5 == -12 && value_7 > 0x8F)
                goto LABEL_3;
            goto LABEL_11;
        }
        value_8 = 1;
        value_9 = (uint8)(value_5 - 32) < 0x5Eu && (value_5 & 0x7D) != 60 && (value_5 != 32 || value_1 != 0);
    LABEL_11:
        value_4 = value_8 + value_1;
        if ((int)(value_8 + value_1) >= 160 && value_9) {
        LABEL_34:
            value_4 = value_1;
            if (!value_1)
                return value_3;
            goto LABEL_38;
        }
        if (value_9) {
            memcpy((char *)pointer_1 + value_1, text_1, value_8);
            arg_2 = value_14;
            ++value_3;
            LOW32(value_6) = value_8 + value_2;
            goto LABEL_4;
        }
    LABEL_3:
        value_4 = value_1;
    LABEL_4:
        value_1 = value_4;
        value_2 = value_6;
        if ((int)value_6 >= arg_2)
            goto LABEL_37;
    }
    value_4 = value_1;
LABEL_37:
    if (!value_4)
        return value_3;
LABEL_38:
    value_12 = value_4;
    value_13 = value_3 - value_4;
    while (*((uint8 *)pointer_1 + value_12 - 1) == 32) {
        --value_3;
        *((uint8 *)pointer_1 + --value_12) = 0;
        if (!value_12)
            return value_13;
    }
    return value_3;
}

// Picks a transport and sends the first handshake packet.
int64 send_connect_request_ceaa0(int64 arg_1) {
    char value_1;
    int online_connect_server_index_v1003_2, value_2, online_connect_server_index_v1003_3;
    int64 result, value_3;
    bool server_transport;

    value_1 = BYTE1(online_server_index_v1003);
    online_connect_server_index_v1003_2 = (uint8)online_connect_server_index_v1003;
    value_2 = BYTE1(online_server_index_v1003);
    if (_bittest(&value_2, (uint8)online_connect_server_index_v1003)) {
        if ((online_server_index_v1003 & 0x200) != 0)
            goto LABEL_13;
        goto LABEL_3;
    }
    BYTE1(online_server_index_v1003) |= 1 << online_connect_server_index_v1003;
    if (!has_server_value_changed_v1003)
        connect_reply_server_value_v1003 = connect_expected_server_value_v1003;
    if ((uint32)start_server_transport_c1cc0((uint8)online_connect_server_index_v1003)) {
        online_connect_server_index_v1003_3 = 1;
        if (online_connect_server_index_v1003_2 == 1)
            goto LABEL_23;
        goto LABEL_22;
    }
    value_1 = BYTE1(online_server_index_v1003);
    LOW8(value_2) = BYTE1(online_server_index_v1003);
    if ((online_server_index_v1003 & 0x200) == 0) {
    LABEL_3:
        BYTE1(online_server_index_v1003) = value_1 | 2;
        if (!has_server_value_changed_v1003)
            connect_reply_server_value_v1003 = connect_expected_server_value_v1003;
        online_connect_server_index_v1003_3 = 1;
        if ((uint32)start_server_transport_c1cc0(1))
            goto LABEL_23;
        value_1 = BYTE1(online_server_index_v1003);
        LOW8(value_2) = BYTE1(online_server_index_v1003);
    }
LABEL_13:
    if ((value_2 & 4) == 0) {
        BYTE1(online_server_index_v1003) = value_1 | 4;
        if (!has_server_value_changed_v1003)
            connect_reply_server_value_v1003 = connect_expected_server_value_v1003;
        online_connect_server_index_v1003_2 = 2;
        if ((uint32)start_server_transport_c1cc0(2))
            goto LABEL_22;
        value_1 = BYTE1(online_server_index_v1003);
        LOW8(value_2) = BYTE1(online_server_index_v1003);
    }
    result = 0;
    if ((value_2 & 8) == 0) {
        BYTE1(online_server_index_v1003) = value_1 | 8;
        if (!has_server_value_changed_v1003)
            connect_reply_server_value_v1003 = connect_expected_server_value_v1003;
        online_connect_server_index_v1003_2 = 3;
        server_transport = (uint32)start_server_transport_c1cc0(3) == 0;
        result = 0;
        if (!server_transport) {
        LABEL_22:
            online_connect_server_index_v1003_3 = online_connect_server_index_v1003_2;
            log_printf_7eef0("vi2gether: trying %s",
                             *(char **)((char *)&pointer_a396d0 + (uint32)(16 * online_connect_server_index_v1003_2)));
        LABEL_23:
            value_3 = *(uint16 *)((char *)&pointer_a396d0 + (uint32)(16 * online_connect_server_index_v1003_3) + 10);
            online_connect_packet_tail_v1003 = 0u;
            online_send_sequence_v1003 = 1u;
            online_connect_sent_at_v1003 = arg_1;
            online_next_connect_at_v1003 = arg_1 + value_3;
            sendto(online_server_socket_v1003, &online_connect_packet_v1003, 0x60u, 0, &online_server_address_v1003, 0x10u);
            return 1;
        }
    }
    return result;
}

// Encrypts a message and sends it to the server.
char send_encrypted_packet_cec90(void *pointer_1, int arg_1, int64 arg_2) {
    int current_online_server_socket_v1003, value_2, value_4;
    char result;
    int64 value_1;
    uint32 value_3;
    int16 current_online_session_id_v1003;
    uint8 buf[2];
    uint8 dest[1200];
    uint32 buffer_1[14];

    current_online_server_socket_v1003 = online_server_socket_v1003;
    result = (int)arg_2 >= 1177;
    if (is_online_connected_v1003 == 2 && online_server_socket_v1003 >= 0 && (int)arg_2 < 1177 &&
        HIGH32(online_session_id_v1003) < 0xFFFFFF00) {
        value_1 = (int)arg_2;
        buf[0] = (uint8)pointer_1;
        value_2 = HIGH32(online_session_id_v1003) + 1;
        value_3 = arg_2;
        buf[1] = 3;
        HIGH32(online_session_id_v1003) = value_2;
        current_online_session_id_v1003 = online_session_id_v1003;
        value_4 = value_2;
        memcpy(dest, *(void **)&arg_1, (int)arg_2);
        buffer_1[0] = 0;
        buffer_1[2] = 0;
        buffer_1[1] = value_2;
        chacha20_xor_a0a80(dest, value_3, &online_send_key_v1003, buffer_1);
        poly1305_aead_tag_a0cf0(&dest[value_1], &online_send_key_v1003, buffer_1, buf, 8, dest, value_3);
        return sendto(current_online_server_socket_v1003, buf, (int)(value_3 + 24), 0, &online_server_address_v1003, 0x10u);
    }
    return result;
}

// Checks that a record's length fits its type.
int64 is_menu_record_size_valid_d02e0(uint16 *pointer_1, int arg_1) {
    int64 result;
    bool value_1;
    int value_2, value_5;
    uint16 value_3;
    uint32 value_4, value_6;

    LOW8(result) = 0;
    switch (*((uint8 *)pointer_1 + 2)) {
    case 1:
        value_1 = arg_1 == 1;
        value_2 = 24;
        goto LABEL_12;
    case 2:
    case 0xC:
    case 0x44:
        value_2 = 0;
        value_1 = arg_1 == 1;
        goto LABEL_12;
    case 6:
        LOW32(result) = 40;
        goto LABEL_14;
    case 7:
    case 0xA:
    case 0xD:
    case 0xE:
    case 0x13:
    case 0x18:
        LOW32(result) = 4;
        goto LABEL_14;
    case 8:
    case 9:
        value_1 = arg_1 == 1;
        value_2 = 8;
        goto LABEL_12;
    case 0xF:
        value_1 = arg_1 == 1;
        value_2 = 12;
        goto LABEL_12;
    case 0x10:
        LOW32(result) = 8;
        goto LABEL_14;
    case 0x11:
        LOW32(result) = 12;
        goto LABEL_14;
    case 0x12:
    case 0x15:
    case 0x40:
    case 0x41:
    case 0x42:
        value_1 = arg_1 == 1;
        value_2 = 4;
        goto LABEL_12;
    case 0x14:
        LOW32(result) = 20;
        goto LABEL_14;
    case 0x16:
        LOW32(result) = 16;
        goto LABEL_14;
    case 0x43:
        value_1 = arg_1 == 1;
        value_2 = 68;
    LABEL_12:
        LOW32(result) = 0xFFFF;
        if (value_1)
            LOW32(result) = value_2;
    LABEL_14:
        value_3 = *pointer_1;
        if ((uint32)result == 0xFFFF || (uint16)(*pointer_1 - 817) < 0xFCD7u)
            return 0;
        switch (*((uint8 *)pointer_1 + 2)) {
        case 0xA:
            value_4 = *((uint8 *)pointer_1 + 8);
            goto LABEL_24;
        case 0xB:
        case 0xC:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
            return (uint32)result + 8 == value_3;
        case 0xD:
            value_4 = *((uint8 *)pointer_1 + 10);
        LABEL_24:
            value_6 = 64;
            value_5 = 8;
            goto LABEL_25;
        case 0x13:
            value_4 = pointer_1[5];
            value_6 = 200;
            value_5 = 4;
            goto LABEL_25;
        case 0x18:
            value_4 = pointer_1[5];
            value_6 = 480;
            value_5 = 1;
            goto LABEL_25;
        default:
            if (*((uint8 *)pointer_1 + 2) != 64)
                return (uint32)result + 8 == value_3;
            value_4 = *((uint8 *)pointer_1 + 8);
            value_5 = 28;
            value_6 = 28;
        LABEL_25:
            LOW8(result) = (int)result + 8 <= (uint32)value_3 && value_4 <= value_6 && value_4 * value_5 + (uint32)result + 8 == value_3;
            break;
        }
        return (uint8)result;
    default:
        return (uint8)result;
    }
}

extern _UNKNOWN loc_2A;

// Probably: sends a server message of type 42.
int64 send_packet_type_42_d0430(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    LOW8(result) = send_encrypted_packet_cec90(&loc_2A, arg_2, arg_3);
    return result;
}

extern Vec256 ymmword_4F7AD60;
extern Vec256 ymmword_35F93A0;
extern Vec256 ymmword_35F93C0;
extern Vec256 ymmword_35F93E0;
extern _UNKNOWN loc_43;
extern Vec256 ymmword_4497E90;
extern Vec256 ymmword_35F94A0;

// Handles join, leave, refusal and role messages of the realtime session.
int handle_realtime_server_event_d0440(int64 arg_1, int64 arg_2) {
    uint64 value_1, value_2, value_3, value_4, value_24, value_30, value_31, value_34, value_35, value_48,
        current_realtime_marker_count_v1003_2, value_68, value_70, value_79;
    uint64 value_83, value_88, value_90, value_96, value_98, value_109, value_111, value_116, value_118, value_120, value_122, value_134,
        value_136, value_137;
    uint64 current_realtime_marker_count_v1003_6, value_140, value_145;
    char current_realtime_session_state_v1003, current_realtime_session_state_v1003_2, value_8, value_33, value_39, value_55, value_75,
        value_76, value_78, value_129;
    int64 i, value_5, value_7, value_9, value_11, value_12, value_14, value_16, value_17, value_18, value_19, value_20, value_22, value_25;
    int64 value_28, value_29, value_32, value_36, value_37, value_38, value_40, value_41, value_42, value_44, value_47, value_50, value_51,
        value_52;
    int64 value_53, value_56, value_57, value_60, value_61, value_62, value_67, value_69, value_71, value_72, value_73, value_77, value_80,
        value_81;
    int64 value_82, value_84, value_86, value_87, value_89, value_95, value_97, value_100, value_104, value_108, value_110, value_112,
        value_115, value_117;
    int64 value_119, value_121, value_128, value_130, value_131, value_133, value_135, value_139, value_146, value_147;
    uint8 value_6, value_10, value_15, value_21, value_23, current_realtime_marker_count_v1003, value_49,
        current_realtime_marker_count_v1003_3, value_85, value_91, value_94, value_99, value_101, value_105;
    uint8 value_107, value_114, current_realtime_local_slot_v1003, value_123, value_125, value_126, value_127, value_132,
        current_realtime_marker_count_v1003_5, value_138, value_141, value_142, value_144, value_148;
    int value_13, realtime_pending_notice_count_v1003_2, value_45, value_46, value_58, value_59, value_63, value_64, value_74,
        current_realtime_marker_count_v1003_4, value_92, value_93, current_realtime_event_stage_v1003, value_102;
    int value_106, value_124;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_29;
    uint32 value_26, value_65, value_66, value_103, value_143;
    bool value_27, value_43;
    uint16 value_54;
    int16 value_113;
    uint64 *pointer_1;
    char *current_realtime_player_table_v1003;
    char *current_realtime_player_table_v1003_2;
    int64 *pointer_2;
    int64 *pointer_3;
    int64 *pointer_4;
    int128 *pointer_5;
    uint64 *pointer_6;
    int64 *pointer_7;
    int64 *pointer_8;
    char *text_1;
    char *text_2;
    int64 *pointer_9;
    int64 *pointer_10;
    int *pointer_11;
    int128 *pointer_12;
    int64 *pointer_13;
    int64 *pointer_14;
    int64 *pointer_15;
    uint128 *pointer_16;
    uint64 *realtime_marker_positions_v1003_2;
    uint8 *pointer_17;
    int64 *pointer_18;
    void *pointer_19;
    char *realtime_player_table_dirty_v1003_2;
    void *pointer_20;
    char *text_3;
    int64 *pointer_21;
    uint8 *realtime_marker_positions_v1003_3;
    void *pointer_22;
    char *j;
    char *text_4;
    char *text_5;
    int64 *pointer_23;
    void *pointer_24;
    char *text;
    void *pointer_25;
    char *current_realtime_player_table_v1003_3;
    char *current_realtime_player_table_v1003_4;
    int64 *pointer_26;
    char *text_6;
    uint64 *realtime_marker_positions_v1003_4;
    uint8 s[816];
    void *dest[2];
    uint64 src[6];

    value_1 = realtime_last_packet_at_v1003 / 0x3E8uLL;
    if (realtime_last_packet_at_v1003 == -1)
        value_1 = 0;
    LOW32(value_2) = *(uint32 *)arg_2 - 1;
    pointer_1 = (uint64 *)arg_2;
    switch (*(uint32 *)arg_2) {
    case 1:
        memset(&s[1], 0, 0x313u);
        current_realtime_player_table_v1003 = &realtime_player_table_v1003;
        memset(&realtime_player_table_v1003, 0, 0xA00u);
        HIGH32(clock_sample_table_v1003[0]) = 2;
        LOW8(realtime_session_state_v1003) = AT(uint8, arg_2, 4);
        current_realtime_session_state_v1003 = realtime_session_state_v1003;
        realtime_session_state_v1003 = (uint8)realtime_session_state_v1003;
        realtime_event_kind_v1003 = 3;
        value_3 = strlen(byte_4f50f40);
        if (!(uint8)realtime_session_state_v1003)
            goto LABEL_8;
        i = 0;
        while (*current_realtime_player_table_v1003 != (uint8)realtime_session_state_v1003) {
            ++i;
            current_realtime_player_table_v1003 += 40;
            if (i == 64) {
            LABEL_8:
                current_realtime_player_table_v1003_2 = &realtime_player_table_v1003;
                for (i = 0; i != 64; ++i) {
                    if (!*current_realtime_player_table_v1003_2) {
                        *((uint64 *)current_realtime_player_table_v1003_2 + 4) = 0;
                        *(uint128 *)current_realtime_player_table_v1003_2 = 0u;
                        *((uint128 *)current_realtime_player_table_v1003_2 + 1) = 0u;
                        *current_realtime_player_table_v1003_2 = current_realtime_session_state_v1003;
                        *((uint32 *)current_realtime_player_table_v1003_2 + 2) = value_1;
                        goto LABEL_140;
                    }
                    current_realtime_player_table_v1003_2 += 40;
                }
                if (!AT(uint8, arg_2, 5))
                    goto LABEL_143;
                goto LABEL_12;
            }
        }
    LABEL_140:
        value_64 = 24;
        if (value_3 < 0x18)
            value_64 = value_3;
        sanitize_player_name_c1a70((int64)&clock_sample_table_v1003[5 * i + 46499], byte_4f50f40, value_64);
        if (!AT(uint8, arg_2, 5)) {
        LABEL_143:
            value_6 = 0;
            goto LABEL_144;
        }
    LABEL_12:
        current_realtime_session_state_v1003_2 = realtime_session_state_v1003;
        *(uint64 *)&wide_29 = value_1;
        value_4 = 0;
        value_5 = 0;
        value_6 = 0;
        dest[0] = (void *)arg_2;
        do {
            value_7 = pointer_1[3];
            value_8 = *(uint8 *)(value_7 + 27 * value_4);
            if (value_8 != current_realtime_session_state_v1003_2) {
                value_9 = 27 * value_4 + value_7;
                value_10 = AT(uint8, value_9, 1);
                if (value_8) {
                    value_11 = 0;
                    while (LOW8(clock_sample_table_v1003[value_11 + 46497]) != value_8) {
                        value_11 += 5;
                        if (value_11 == 320)
                            goto LABEL_20;
                    }
                    value_14 = value_5;
                    pointer_2 = &clock_sample_table_v1003[value_11 + 46497];
                } else {
                LABEL_20:
                    value_12 = 0;
                    while (LOW8(clock_sample_table_v1003[value_12 + 46497])) {
                        value_12 += 5;
                        if (value_12 == 320)
                            goto LABEL_14;
                    }
                    value_13 = wide_29;
                    value_14 = value_5;
                    pointer_2 = &clock_sample_table_v1003[value_12 + 46497];
                    clock_sample_table_v1003[value_12 + 46501] = 0;
                    *(uint128 *)pointer_2 = 0u;
                    *(uint128 *)&clock_sample_table_v1003[value_12 + 46499] = 0u;
                    *(uint8 *)pointer_2 = value_8;
                    LOW32(clock_sample_table_v1003[value_12 + 46498]) = value_13;
                }
                value_15 = value_10;
                value_16 = value_9 + 2;
                if (value_10 >= 0x18u)
                    value_15 = 24;
                sanitize_player_name_c1a70((int64)(pointer_2 + 2), value_16, value_15);
                current_realtime_session_state_v1003_2 = realtime_session_state_v1003;
                value_5 = value_14;
                LOW8(value_5) = value_14 + 1;
                if (value_6 <= 0x1Bu) {
                    value_17 = value_6;
                    wide_1 = *((uint128 *)pointer_2 + 1);
                    ++value_6;
                    value_18 = 28 * value_17;
                    s[value_18 + 4] = *(uint8 *)pointer_2;
                    value_19 = pointer_2[4];
                    *(uint128 *)&s[value_18 + 8] = wide_1;
                    *(uint64 *)&s[value_18 + 24] = value_19;
                }
                pointer_1 = dest[0];
            }
        LABEL_14:
            ++value_4;
        } while (value_4 < *((uint8 *)pointer_1 + 5));
        s[1] = value_5;
    LABEL_144:
        realtime_player_table_dirty_v1003 = 0;
        byte_4f52d78 = 0;
        byte_4f54198 = 0;
        byte_4f555b8 = 0;
        byte_4f569d8 = 0;
        byte_4f57df8 = 0;
        byte_4f59218 = 0;
        byte_4f5a638 = 0;
        byte_4f5ba58 = 0;
        byte_4f5ce78 = 0;
        byte_4f5e298 = 0;
        byte_4f5f6b8 = 0;
        byte_4f60ad8 = 0;
        byte_4f61ef8 = 0;
        byte_4f63318 = 0;
        byte_4f64738 = 0;
        byte_4f65b58 = 0;
        byte_4f66f78 = 0;
        byte_4f68398 = 0;
        byte_4f697b8 = 0;
        byte_4f6abd8 = 0;
        byte_4f6bff8 = 0;
        byte_4f6d418 = 0;
        byte_4f6e838 = 0;
        byte_4f6fc58 = 0;
        byte_4f71078 = 0;
        byte_4f72498 = 0;
        byte_4f738b8 = 0;
        byte_4f74cd8 = 0;
        byte_4f760f8 = 0;
        byte_4f77518 = 0;
        byte_4f78938 = 0;
        s[0] = value_6;
        has_realtime_markers_v1003 |= realtime_marker_count_v1003 != 0;
        realtime_marker_count_v1003 = 0;
        drain_shared_ring_cbec0(&realtime_event_ring_head_v1003, 67, 0, 0, 0);
        log_printf_7eef0("rv: joined as #%u; %d already in");
        LOW32(value_2) = value_6;
        LOW16(src[0]) = 28 * value_6 + 12;
        BYTE2(src[0]) = 64;
        BYTE3(src[0]) = realtime_session_state_v1003;
        HIGH32(src[0]) = 0;
        if (value_6 <= 0x1Cu &&
            (value_65 = (28 * value_6 + 19) & 0x3FF8,
             HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 - (int)realtime_event_ring_positions_v1003 >=
                 value_65)) {
            value_66 = 28 * value_6 + 4;
            value_67 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
            value_68 = (uint32)(realtime_event_ring_head_v1003 - value_67);
            if ((uint32)value_68 >= 8)
                value_68 = 8;
            memcpy((char *)realtime_event_ring_data_v1003 + value_67, src, value_68);
            memcpy(realtime_event_ring_data_v1003, (char *)src + value_68, (uint32)(8 - value_68));
            value_69 = ((uint32)realtime_event_ring_positions_v1003 + 8) & (uint32)(realtime_event_ring_head_v1003 - 1);
            value_70 = (uint32)(realtime_event_ring_head_v1003 - value_69);
            if ((uint32)value_70 >= value_66)
                value_70 = value_66;
            memcpy((char *)realtime_event_ring_data_v1003 + value_69, s, value_70);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data_v1003, &s[value_70], value_66 - (uint32)value_70);
            LOW32(realtime_event_ring_positions_v1003) = value_65 + realtime_event_ring_positions_v1003;
            ++LOW32(ymmword_35F94A0.m256_f32[0]);
        } else {
            ++realtime_dropped_event_count_v1003;
        }
        int_4f7ad9c = 0;
        if ((uint8)realtime_local_slot_v1003) {
            LOW8(realtime_local_slot_v1003) = 0;
            is_realtime_roster_changed_v1003 = 1;
            realtime_pending_notice_count_v1003 = 0;
            LOW32(value_2) = drain_shared_ring_cbec0(&realtime_event_ring_head_v1003, 13, 0, 0, 0);
            if (realtime_player_count_v1003) {
                LOW32(value_2) = push_shared_ring_record_cc190((char *)&loc_B + 1, (uint8)realtime_local_slot_v1003, 0, 0);
                is_realtime_roster_changed_v1003 = 0;
            }
        }
        return value_2;
    case 2:
        log_printf_7eef0("rv: refused by the server (%u)");
        LOW32(value_2) = queue_realtime_state_notice_c9260(1, AT(uint8, arg_2, 6));
        return value_2;
    case 3:
        ++*((uint64 *)&realtime_event_totals_v1003 + 1);
        if (!AT(uint8, arg_2, 5))
            return value_2;
        LOW32(wide_5) = 0x7FFFFFFF;
        DWORD1(wide_5) = 0x7FFFFFFF;
        DWORD2(wide_5) = 0x7FFFFFFF;
        HIGH32(wide_5) = 0x7FFFFFFF;
        value_28 = 0;
        while (1) {
            value_29 = pointer_1[4];
            value_30 = pointer_1[2];
            value_31 = 0;
            value_32 = 160 * value_28;
            value_33 = *(uint8 *)(value_29 + 160 * value_28);
            value_34 = 1000LL * *(uint16 *)(value_29 + 160 * value_28 + 2);
            value_27 = value_30 < value_34;
            value_35 = value_30 - value_34;
            if (!value_27)
                value_31 = value_35;
            if (value_33 != (uint8)realtime_session_state_v1003) {
                value_36 = value_29 + value_32;
                if (AS_DOUBLE(*(uint64 *)(value_29 + value_32 + 32) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                    AS_DOUBLE(AT(uint64, value_36, 40) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                    AS_DOUBLE(AT(uint64, value_36, 48) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                    AS_FLOAT(AT(uint32, value_36, 56) & wide_5) <= 100.0 && AS_FLOAT(AT(uint32, value_36, 68) & wide_5) <= 2000.0 &&
                    AS_FLOAT(AT(uint32, value_36, 64) & wide_5) <= 2000.0 && AS_FLOAT(AT(uint32, value_36, 60) & wide_5) <= 2000.0 &&
                    (!AT(uint8, value_36, 15) ||
                     AS_DOUBLE(AT(uint64, value_36, 72) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                         AS_DOUBLE(AT(uint64, value_36, 80) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                         AS_DOUBLE(AT(uint64, value_36, 88) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                         AS_FLOAT(AT(uint32, value_36, 108) & wide_5) <= 1.1 && AS_FLOAT(AT(uint32, value_36, 104) & wide_5) <= 1.1 &&
                         AS_FLOAT(AT(uint32, value_36, 100) & wide_5) <= 1.1 && AS_FLOAT(AT(uint32, value_36, 96) & wide_5) <= 1.1 &&
                         AS_FLOAT(AT(uint32, value_36, 120) & wide_5) <= 2000.0 && AS_FLOAT(AT(uint32, value_36, 116) & wide_5) <= 2000.0 &&
                         AS_FLOAT(AT(uint32, value_36, 112) & wide_5) <= 2000.0 && AS_FLOAT(AT(uint32, value_36, 132) & wide_5) <= 2000.0 &&
                         AS_FLOAT(AT(uint32, value_36, 128) & wide_5) <= 2000.0 && AS_FLOAT(AT(uint32, value_36, 124) & wide_5) <= 2000.0 &&
                         AS_FLOAT(AT(uint32, value_36, 136) & wide_5) <= 10.0)) {
                    if (!realtime_marker_count_v1003)
                        goto LABEL_85;
                    value_37 = 0;
                    while (LOW8(clock_sample_table_v1003[value_37 + 67427]) != value_33) {
                        value_37 += 3;
                        if (3LL * (uint8)realtime_marker_count_v1003 == value_37)
                            goto LABEL_85;
                    }
                    if ((int)(value_31 / 0x3E8 - HIGH32(clock_sample_table_v1003[value_37 + 67429])) > 0) {
                    LABEL_85:
                        pointer_6 = 0;
                        value_38 = 0;
                        dest[0] = 0;
                        while (1) {
                            pointer_7 = &clock_sample_table_v1003[644 * value_38 + 46817];
                            value_39 = *(uint8 *)pointer_7;
                            if (*(uint8 *)pointer_7 == value_33)
                                break;
                            pointer_8 = (int64 *)dest[0];
                            if (dest[0])
                                pointer_7 = (int64 *)dest[0];
                            if (!value_39)
                                pointer_8 = pointer_7;
                            ++value_38;
                            pointer_6 += 644;
                            dest[0] = pointer_8;
                            if (value_38 == 32) {
                                text_1 = (char *)dest[0];
                                if (!dest[0])
                                    goto LABEL_53;
                                text_2 = (char *)dest[0] + 24;
                                wide_27 = wide_5;
                                *(uint8 *)dest[0] = value_33;
                                *(uint64 *)&wide_29 = text_1 + 24;
                                memset(text_2, 0, 0x1408u);
                                pointer_9 = (int64 *)dest[0];
                                value_40 = 0;
                                *((uint64 *)dest[0] + 1) = 100000;
                                pointer_9[2] = 250000;
                                value_41 = pointer_1[4] + value_32 + 8;
                                LOW32(value_32) = 0;
                                goto LABEL_106;
                            }
                        }
                        value_42 = LOW32(clock_sample_table_v1003[644 * value_38 + 46820]);
                        value_41 = value_29 + value_32 + 8;
                        *(uint64 *)&wide_29 = &clock_sample_table_v1003[644 * value_38 + 46820];
                        value_40 = value_42;
                        value_43 = (int)value_42 <= 0;
                        pointer_10 = pointer_7;
                        if (value_43) {
                            wide_27 = wide_5;
                            LOW32(value_32) = 0;
                        LABEL_105:
                            pointer_9 = pointer_7;
                        LABEL_106:
                            *(uint64 *)&wide_28 = value_41;
                            value_147 = value_40;
                            value_46 = value_40 - value_32;
                            dest[0] = (void *)(uint32)value_32;
                            pointer_13 = &pointer_9[(uint32)value_32 + 4];
                            pointer_14 = &pointer_9[(uint32)value_32 + 5];
                            pointer_15 = pointer_9;
                            value_145 = value_46;
                            memmove(pointer_14, pointer_13, 8LL * value_46);
                            value_146 = 152 * (int64)dest[0];
                            memmove(&pointer_15[19 * (int64)dest[0] + 55], &pointer_15[19 * (int64)dest[0] + 36], 152 * value_145);
                            pointer_16 = (uint128 *)wide_28;
                            value_47 = 19 * (int64)dest[0];
                            value_45 = value_147;
                            pointer_15[(int64)dest[0] + 4] = value_31;
                            wide_14 = pointer_16[1];
                            wide_16 = pointer_16[3];
                            wide_15 = pointer_16[2];
                            wide_18 = pointer_16[5];
                            wide_17 = pointer_16[4];
                            wide_20 = pointer_16[7];
                            wide_19 = pointer_16[6];
                            *(uint128 *)&pointer_15[value_47 + 36] = *pointer_16;
                            *(uint128 *)&pointer_15[value_47 + 38] = wide_14;
                            *(uint128 *)&pointer_15[value_47 + 48] = wide_19;
                            *(uint128 *)&pointer_15[value_47 + 50] = wide_20;
                            *(uint128 *)&pointer_15[value_47 + 44] = wide_17;
                            *(uint128 *)&pointer_15[value_47 + 46] = wide_18;
                            *(uint128 *)&pointer_15[value_47 + 40] = wide_15;
                            *(uint128 *)&pointer_15[value_47 + 42] = wide_16;
                            wide_21 = *(uint128 *)((char *)pointer_16 + 136);
                            *(uint128 *)&pointer_15[value_47 + 51] = *(uint128 *)((char *)pointer_16 + 120);
                            *(uint128 *)&pointer_15[value_47 + 53] = wide_21;
                            goto LABEL_107;
                        }
                        value_32 = 0;
                        dest[0] = pointer_7 + 4;
                        while (*pointer_6 < value_31) {
                            ++value_32;
                            ++pointer_6;
                            if (value_40 == value_32) {
                                LOW32(value_32) = value_40;
                                goto LABEL_101;
                            }
                        }
                        if (*pointer_6 == value_31)
                            goto LABEL_108;
                    LABEL_101:
                        if ((uint32)value_40 != 32) {
                            wide_27 = wide_5;
                            goto LABEL_105;
                        }
                        if (!(uint32)value_32)
                            goto LABEL_108;
                        wide_27 = wide_5;
                        *((uint32 *)pointer_7 + 6) = 31;
                        pointer_11 = (int *)pointer_7;
                        *(uint64 *)&wide_28 = value_41;
                        memmove(dest[0], pointer_7 + 5, 0xF8u);
                        memmove(pointer_11 + 72, pointer_11 + 110, 0x1268u);
                        value_146 = (int)value_32 - 1LL;
                        value_147 = (int)value_146;
                        memmove((char *)dest[0] + 8 * (int)value_146 + 8, (char *)dest[0] + 8 * (int)value_146, 8LL * (32 - (int)value_32));
                        value_44 = 19 * value_147;
                        memmove(&pointer_11[38 * value_147 + 110], &pointer_11[38 * value_147 + 72], 152 * (pointer_11[6] - value_146));
                        pointer_12 = (int128 *)wide_28;
                        pointer_10[(int)value_146 + 4] = value_31;
                        wide_6 = *(int128 *)((char *)pointer_12 + 136);
                        *(uint128 *)&pointer_10[value_44 + 51] = *(int128 *)((char *)pointer_12 + 120);
                        *(uint128 *)&pointer_10[value_44 + 53] = wide_6;
                        wide_8 = pointer_12[1];
                        wide_7 = *pointer_12;
                        wide_10 = pointer_12[3];
                        wide_9 = pointer_12[2];
                        wide_12 = pointer_12[5];
                        wide_11 = pointer_12[4];
                        wide_13 = pointer_12[7];
                        *(uint128 *)&pointer_10[value_44 + 48] = pointer_12[6];
                        *(uint128 *)&pointer_10[value_44 + 50] = wide_13;
                        *(uint128 *)&pointer_10[value_44 + 44] = wide_11;
                        *(uint128 *)&pointer_10[value_44 + 46] = wide_12;
                        *(uint128 *)&pointer_10[value_44 + 40] = wide_9;
                        *(uint128 *)&pointer_10[value_44 + 42] = wide_10;
                        *(uint128 *)&pointer_10[value_44 + 36] = wide_7;
                        *(uint128 *)&pointer_10[value_44 + 38] = wide_8;
                        value_45 = *((uint32 *)pointer_10 + 6);
                        value_33 = *(uint8 *)pointer_10;
                    LABEL_107:
                        wide_5 = wide_27;
                        *(uint32 *)wide_29 = value_45 + 1;
                    LABEL_108:
                        current_realtime_marker_count_v1003 = realtime_marker_count_v1003;
                        if (realtime_marker_count_v1003) {
                            realtime_marker_positions_v1003_2 = &realtime_marker_positions_v1003;
                            value_48 = 0;
                            do {
                                if (*(uint8 *)realtime_marker_positions_v1003_2 == value_33) {
                                    current_realtime_marker_count_v1003_2 = --current_realtime_marker_count_v1003;
                                    realtime_marker_count_v1003 = current_realtime_marker_count_v1003;
                                    realtime_marker_positions_v1003_2[2] =
                                        clock_sample_table_v1003[3 * current_realtime_marker_count_v1003 + 67429];
                                    *(uint128 *)realtime_marker_positions_v1003_2 =
                                        *(uint128 *)&clock_sample_table_v1003[3 * current_realtime_marker_count_v1003 + 67427];
                                    has_realtime_markers_v1003 = 1;
                                } else {
                                    current_realtime_marker_count_v1003_2 = current_realtime_marker_count_v1003;
                                }
                                ++value_48;
                                realtime_marker_positions_v1003_2 += 3;
                            } while (value_48 < current_realtime_marker_count_v1003_2);
                        }
                    }
                }
            }
        LABEL_53:
            value_2 = *((uint8 *)pointer_1 + 5);
            if (++value_28 >= value_2)
                return value_2;
        }
    case 4:
        pointer_17 = *(uint8 **)(arg_2 + 48);
        value_148 = 0;
        LOW32(value_2) = *pointer_17 - 1;
        switch (*pointer_17) {
        case 1u:
            log_printf_7eef0("rv: #%u joined");
            LOW32(value_2) = pointer_17[8];
            if ((uint8)value_2 == (uint8)realtime_session_state_v1003)
                return value_2;
            value_49 = pointer_17[9];
            value_50 = (int64)(pointer_17 + 10);
            if (!(uint8)value_2)
                goto LABEL_120;
            value_51 = 64;
            pointer_18 = (int64 *)&online_protocol_data_4f50f68;
            do {
                if (*((uint8 *)pointer_18 - 16) == (uint8)value_2) {
                    LOW8(value_2) = value_49;
                    goto LABEL_369;
                }
                pointer_18 += 5;
                --value_51;
            } while (value_51);
        LABEL_120:
            value_52 = 0;
            while (LOW8(clock_sample_table_v1003[value_52 + 46497])) {
                value_52 += 5;
                if (value_52 == 320)
                    return value_2;
            }
            clock_sample_table_v1003[value_52 + 46501] = 0;
            value_27 = value_49 < 0x18u;
            *(uint128 *)&clock_sample_table_v1003[value_52 + 46497] = 0u;
            *(uint128 *)&clock_sample_table_v1003[value_52 + 46499] = 0u;
            LOW8(clock_sample_table_v1003[value_52 + 46497]) = value_2;
            value_141 = value_49;
            value_142 = 24;
            LOW32(clock_sample_table_v1003[value_52 + 46498]) = value_1;
            if (value_27)
                value_142 = value_141;
            sanitize_player_name_c1a70((int64)&clock_sample_table_v1003[value_52 + 46499], value_50, value_142);
            wide_26 = *(uint128 *)&clock_sample_table_v1003[value_52 + 46499];
            value_143 = LOW8(clock_sample_table_v1003[value_52 + 46497]);
            *(uint64 *)&s[16] = clock_sample_table_v1003[value_52 + 46501];
            *(uint128 *)s = wide_26;
            LOW32(value_2) = push_shared_ring_record_cc190(0x1LL, value_143, s, 24);
            return value_2;
        case 2u:
            value_99 = pointer_17[8];
            pointer_23 = 0;
            value_100 = 0;
            value_148 = value_99;
            while (LOW8(clock_sample_table_v1003[value_100 + 46817]) != value_99) {
                value_100 += 644;
                if (value_100 == 20608)
                    goto LABEL_317;
            }
            pointer_23 = &clock_sample_table_v1003[value_100 + 46817];
        LABEL_317:
            pointer_26 = 0;
            if (value_99) {
                value_131 = 0;
                while (LOW8(clock_sample_table_v1003[value_131 + 46497]) != value_99) {
                    value_131 += 5;
                    if (value_131 == 320)
                        goto LABEL_345;
                }
                pointer_26 = &clock_sample_table_v1003[value_131 + 46497];
            }
        LABEL_345:
            if (pointer_23)
                *(uint8 *)pointer_23 = 0;
            current_realtime_marker_count_v1003_5 = realtime_marker_count_v1003;
            if (realtime_marker_count_v1003) {
                realtime_marker_positions_v1003_4 = &realtime_marker_positions_v1003;
                value_137 = 0;
                do {
                    if (*(uint8 *)realtime_marker_positions_v1003_4 == value_99) {
                        current_realtime_marker_count_v1003_6 = --current_realtime_marker_count_v1003_5;
                        realtime_marker_count_v1003 = current_realtime_marker_count_v1003_5;
                        realtime_marker_positions_v1003_4[2] = clock_sample_table_v1003[3 * current_realtime_marker_count_v1003_5 + 67429];
                        *(uint128 *)realtime_marker_positions_v1003_4 =
                            *(uint128 *)&clock_sample_table_v1003[3 * current_realtime_marker_count_v1003_5 + 67427];
                        has_realtime_markers_v1003 = 1;
                    } else {
                        current_realtime_marker_count_v1003_6 = current_realtime_marker_count_v1003_5;
                    }
                    ++value_137;
                    realtime_marker_positions_v1003_4 += 3;
                } while (value_137 < current_realtime_marker_count_v1003_6);
            }
            drain_shared_ring_cbec0(&realtime_event_ring_head_v1003, 21, match_record_type_cc470, &value_148, 0);
            drain_shared_ring_cbec0(&realtime_event_ring_head_v1003, 10, match_record_type_cc470, &value_148, 0);
            log_printf_7eef0("rv: #%u left");
            value_138 = value_148;
            if (pointer_26 && value_148 != (uint8)realtime_session_state_v1003) {
                pointer_26[4] = 0;
                *(uint128 *)pointer_26 = 0u;
                *((uint128 *)pointer_26 + 1) = 0u;
            }
            strcpy(s, "\b");
            s[2] = 2;
            s[3] = value_138;
            LOW32(value_2) = realtime_event_ring_positions_v1003;
            *(uint32 *)&s[4] = 0;
            if ((uint32)(HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 -
                         realtime_event_ring_positions_v1003) <= 7)
                goto LABEL_357;
            value_139 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
            value_140 = (uint32)(realtime_event_ring_head_v1003 - value_139);
            if ((uint32)value_140 >= 8)
                value_140 = 8;
            memcpy((char *)realtime_event_ring_data_v1003 + value_139, s, value_140);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data_v1003, &s[value_140], (uint32)(8 - value_140));
            LOW32(realtime_event_ring_positions_v1003) = realtime_event_ring_positions_v1003 + 8;
            ++LOW32(ymmword_35F93A0.m256_f32[2]);
            return value_2;
        case 3u:
            value_92 = pointer_17[8];
            value_93 = pointer_17[9];
            current_realtime_event_stage_v1003 = realtime_event_stage_v1003;
            if (realtime_event_stage_v1003 == 8) {
                memmove(&online_protocol_data_4f88992, &online_protocol_data_4f88a5b, 0x57Fu);
                current_realtime_event_stage_v1003 = 7;
            }
            text_4 = (char *)(pointer_17 + 10);
            realtime_event_stage_v1003 = current_realtime_event_stage_v1003 + 1;
            text_5 = (char *)&clock_sample_table_v1003[74984] + 201 * current_realtime_event_stage_v1003 + 2;
            if (value_92)
                LOW32(value_2) = snprintf(text_5, 0xC9u, "#%u: %.*s", value_92, value_93, text_4);
            else
                LOW32(value_2) = snprintf(text_5, 0xC9u, "%.*s", value_93, text_4);
            return value_2;
        case 6u:
            if (AS_DOUBLE(*((uint64 *)pointer_17 + 2) & 0x7FFFFFFFFFFFFFFFLL) > 100000.0)
                return value_2;
            if (AS_DOUBLE(*((uint64 *)pointer_17 + 3) & 0x7FFFFFFFFFFFFFFFLL) > 100000.0)
                return value_2;
            if (AS_DOUBLE(*((uint64 *)pointer_17 + 4) & 0x7FFFFFFFFFFFFFFFLL) > 100000.0)
                return value_2;
            if (AS_FLOAT(*((uint32 *)pointer_17 + 12) & 0x7FFFFFFF) > 100.0)
                return value_2;
            if (AS_FLOAT(*((uint32 *)pointer_17 + 11) & 0x7FFFFFFF) > 100.0)
                return value_2;
            value_2 = (uint64)(pointer_17 + 40);
            if (AS_FLOAT(*((uint32 *)pointer_17 + 10) & 0x7FFFFFFF) > 100.0)
                return value_2;
            pointer_25 = 0x1LL + 5;
            *(uint64 *)&s[16] = *((uint64 *)pointer_17 + 4);
            *(uint128 *)s = *((uint128 *)pointer_17 + 1);
            *(uint64 *)&s[24] = *(uint64 *)value_2;
            value_112 = 40;
            *(uint64 *)&s[32] = *((uint64 *)pointer_17 + 6);
        LABEL_299:
            LOW32(value_2) = push_shared_ring_record_cc190(pointer_25, pointer_17[8], s, value_112);
            return value_2;
        case 7u:
            LOW16(src[0]) = pointer_17[9];
            value_113 = *((uint16 *)pointer_17 + 5);
            ++*(uint64 *)&ymmword_4F7AD60.m256_f32[4];
            WORD1(src[0]) = value_113;
            *(uint64 *)&ymmword_4F7AD60.m256_f32[6] += *((uint16 *)pointer_17 + 5);
            LOW32(value_2) = log_printf_7eef0("rv: hit by #%u for %u");
            if (LOW32(ymmword_35F93A0.m256_f32[7]) >= 0x40)
                goto LABEL_357;
            value_114 = pointer_17[8];
            *(uint16 *)s = 12;
            s[2] = 7;
            s[3] = value_114;
            LOW32(value_2) = realtime_event_ring_positions_v1003;
            *(uint32 *)&s[4] = 0;
            if ((uint32)(HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 -
                         realtime_event_ring_positions_v1003) <= 0xF)
                goto LABEL_357;
            value_115 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
            value_116 = (uint32)(realtime_event_ring_head_v1003 - value_115);
            if ((uint32)value_116 >= 8)
                value_116 = 8;
            memcpy((char *)realtime_event_ring_data_v1003 + value_115, s, value_116);
            memcpy(realtime_event_ring_data_v1003, &s[value_116], (uint32)(8 - value_116));
            value_117 = ((uint32)realtime_event_ring_positions_v1003 + 8) & (uint32)(realtime_event_ring_head_v1003 - 1);
            value_118 = (uint32)(realtime_event_ring_head_v1003 - value_117);
            if ((uint32)value_118 >= 4)
                value_118 = 4;
            memcpy((char *)realtime_event_ring_data_v1003 + value_117, src, value_118);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data_v1003, (char *)src + value_118, (uint32)(4 - value_118));
            LOW32(realtime_event_ring_positions_v1003) = realtime_event_ring_positions_v1003 + 16;
            ++LOW32(ymmword_35F93A0.m256_f32[7]);
            return value_2;
        case 9u:
            ++realtime_notification_count_v1003;
            *(uint32 *)s = *((uint16 *)pointer_17 + 4) % 0x5A0u;
            realtime_session_seconds_v1003 = *(uint16 *)s;
            *(uint32 *)&s[4] = realtime_notification_count_v1003;
            LOW32(value_2) = push_shared_ring_record_cc190((char *)&loc_7 + 2, 0, s, 8);
            return value_2;
        case 0xAu:
            memset(s, 0, 0x204u);
            value_101 = 64;
            if (pointer_17[9] < 0x40u)
                value_101 = pointer_17[9];
            value_102 = value_101;
            s[0] = value_101;
            memcpy(&s[4], pointer_17 + 12, 8 * (uint32)value_101);
            value_103 = pointer_17[8];
            value_104 = (uint32)(8 * value_102 + 4);
            pointer_24 = &loc_7 + 3;
            goto LABEL_297;
        case 0xCu:
            if ((uint8)realtime_local_slot_v1003 != pointer_17[8]) {
                LOW8(realtime_local_slot_v1003) = pointer_17[8];
                is_realtime_roster_changed_v1003 = 1;
                realtime_pending_notice_count_v1003 = 0;
                drain_shared_ring_cbec0(&realtime_event_ring_head_v1003, 13, 0, 0, 0);
                if (realtime_player_count_v1003) {
                    push_shared_ring_record_cc190((char *)&loc_B + 1, (uint8)realtime_local_slot_v1003, 0, 0);
                    is_realtime_roster_changed_v1003 = 0;
                }
            }
            text = "rv: ambient %s #%u";
            goto LABEL_329;
        case 0xDu:
            if (!realtime_player_count_v1003)
                return value_2;
            current_realtime_local_slot_v1003 = realtime_local_slot_v1003;
            if (!(uint8)realtime_local_slot_v1003 || (uint8)realtime_local_slot_v1003 == (uint8)realtime_session_state_v1003)
                return value_2;
            memset(s, 0, 0x204u);
            value_123 = 64;
            *(uint16 *)s = *((uint16 *)pointer_17 + 4);
            if (pointer_17[10] < 0x40u)
                value_123 = pointer_17[10];
            value_124 = value_123;
            s[2] = value_123;
            memcpy(&s[4], pointer_17 + 12, 8 * (uint32)value_123);
            ++online_protocol_long_4f88960;
            value_104 = (uint32)(8 * value_124 + 4);
            value_103 = current_realtime_local_slot_v1003;
            pointer_24 = &loc_B + 2;
        LABEL_297:
            LOW32(value_2) = push_shared_ring_record_cc190(pointer_24, value_103, s, value_104);
            return value_2;
        case 0xEu:
            if (!realtime_player_count_v1003)
                return value_2;
            LOW32(value_2) = (uint8)realtime_local_slot_v1003;
            if (!(uint8)realtime_local_slot_v1003 || (uint8)realtime_local_slot_v1003 != (uint8)realtime_session_state_v1003)
                return value_2;
            LOW16(src[0]) = *((uint16 *)pointer_17 + 4);
            LOW32(value_2) = pointer_17[10];
            WORD1(src[0]) = pointer_17[10];
            if (LOW32(ymmword_35F93C0.m256_f32[6]) >= 0x40)
                goto LABEL_357;
            LOW32(value_2) = realtime_event_ring_positions_v1003;
            *(uint64 *)s = 917516;
            if ((uint32)(HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 -
                         realtime_event_ring_positions_v1003) <= 0xF)
                goto LABEL_357;
            value_119 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
            value_120 = (uint32)(realtime_event_ring_head_v1003 - value_119);
            if ((uint32)value_120 >= 8)
                value_120 = 8;
            memcpy((char *)realtime_event_ring_data_v1003 + value_119, s, value_120);
            memcpy(realtime_event_ring_data_v1003, &s[value_120], (uint32)(8 - value_120));
            value_121 = ((uint32)realtime_event_ring_positions_v1003 + 8) & (uint32)(realtime_event_ring_head_v1003 - 1);
            value_122 = (uint32)(realtime_event_ring_head_v1003 - value_121);
            if ((uint32)value_122 >= 4)
                value_122 = 4;
            memcpy((char *)realtime_event_ring_data_v1003 + value_121, src, value_122);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data_v1003, (char *)src + value_122, (uint32)(4 - value_122));
            LOW32(realtime_event_ring_positions_v1003) = realtime_event_ring_positions_v1003 + 16;
            ++LOW32(ymmword_35F93C0.m256_f32[6]);
            return value_2;
        case 0xFu:
            value_2 = *((uint64 *)pointer_17 + 1);
            *(uint64 *)s = value_2;
            *(uint32 *)&s[8] = *((uint32 *)pointer_17 + 4);
            if (AS_FLOAT(*(uint32 *)&s[8] & 0x7FFFFFFF) <= 1.0)
                LOW32(value_2) = push_shared_ring_record_cc190((char *)&loc_B + 4, 0, s, 12);
            return value_2;
        case 0x10u:
            LOW16(src[0]) = *((uint16 *)pointer_17 + 5);
            *(uint32 *)((char *)src + 2) = *((uint32 *)pointer_17 + 3);
            BYTE6(src[0]) = pointer_17[16];
            LOW32(value_2) = pointer_17[17];
            HIGH8(src[0]) = pointer_17[17];
            if (LOW32(ymmword_35F93E0.m256_f32[0]) >= 0x100)
                goto LABEL_357;
            value_94 = pointer_17[8];
            *(uint16 *)s = 16;
            s[2] = 16;
            s[3] = value_94;
            LOW32(value_2) = realtime_event_ring_positions_v1003;
            *(uint32 *)&s[4] = 0;
            if ((uint32)(HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 -
                         realtime_event_ring_positions_v1003) <= 0xF)
                goto LABEL_357;
            value_95 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
            value_96 = (uint32)(realtime_event_ring_head_v1003 - value_95);
            if ((uint32)value_96 >= 8)
                value_96 = 8;
            memcpy((char *)realtime_event_ring_data_v1003 + value_95, s, value_96);
            memcpy(realtime_event_ring_data_v1003, &s[value_96], (uint32)(8 - value_96));
            value_97 = ((uint32)realtime_event_ring_positions_v1003 + 8) & (uint32)(realtime_event_ring_head_v1003 - 1);
            value_98 = (uint32)(realtime_event_ring_head_v1003 - value_97);
            if ((uint32)value_98 >= 8)
                value_98 = 8;
            memcpy((char *)realtime_event_ring_data_v1003 + value_97, src, value_98);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data_v1003, (char *)src + value_98, (uint32)(8 - value_98));
            LOW32(realtime_event_ring_positions_v1003) = realtime_event_ring_positions_v1003 + 16;
            ++LOW32(ymmword_35F93E0.m256_f32[0]);
            return value_2;
        case 0x11u:
            if (!realtime_player_count_v1003)
                return value_2;
            LOW32(value_2) = (uint8)realtime_local_slot_v1003;
            if (!(uint8)realtime_local_slot_v1003 || (uint8)realtime_local_slot_v1003 == (uint8)realtime_session_state_v1003)
                return value_2;
            *(uint32 *)&s[8] = 0;
            *(uint16 *)s = *((uint16 *)pointer_17 + 4);
            *(uint16 *)&s[2] = *((uint16 *)pointer_17 + 8);
            *(uint32 *)&s[4] = *((uint32 *)pointer_17 + 3);
            s[8] = pointer_17[18];
            if (LOW32(ymmword_35F93E0.m256_f32[1]) >= 0x100)
                goto LABEL_357;
            LOW16(src[0]) = 20;
            BYTE2(src[0]) = 17;
            BYTE3(src[0]) = realtime_local_slot_v1003;
            LOW32(value_2) = realtime_event_ring_positions_v1003;
            HIGH32(src[0]) = 0;
            if ((uint32)(HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 -
                         realtime_event_ring_positions_v1003) <= 0x17)
                goto LABEL_357;
            value_87 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
            value_88 = (uint32)(realtime_event_ring_head_v1003 - value_87);
            if ((uint32)value_88 >= 8)
                value_88 = 8;
            memcpy((char *)realtime_event_ring_data_v1003 + value_87, src, value_88);
            memcpy(realtime_event_ring_data_v1003, (char *)src + value_88, (uint32)(8 - value_88));
            value_89 = ((uint32)realtime_event_ring_positions_v1003 + 8) & (uint32)(realtime_event_ring_head_v1003 - 1);
            value_90 = (uint32)(realtime_event_ring_head_v1003 - value_89);
            if ((uint32)value_90 >= 0xC)
                value_90 = 12;
            memcpy((char *)realtime_event_ring_data_v1003 + value_89, s, value_90);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data_v1003, &s[value_90], (uint32)(12 - value_90));
            LOW32(realtime_event_ring_positions_v1003) = realtime_event_ring_positions_v1003 + 24;
            ++LOW32(ymmword_35F93E0.m256_f32[1]);
            return value_2;
        case 0x12u:
            LOW32(value_2) = pointer_17[9];
            LOW32(src[0]) = value_2;
            value_85 = pointer_17[8];
            if (!value_85)
                goto LABEL_335;
            value_86 = 0;
            while (LOW8(clock_sample_table_v1003[value_86 + 46497]) != value_85) {
                value_86 += 5;
                if (value_86 == 320)
                    goto LABEL_335;
            }
            BYTE4(clock_sample_table_v1003[value_86 + 46497]) = value_2;
            *(uint32 *)((char *)0x5AD14LL + (uint64)&clock_sample_table_v1003[value_86]) = value_1;
        LABEL_335:
            if (LOW32(ymmword_35F93E0.m256_f32[2]) >= 0x40 ||
                (value_132 = pointer_17[8], *(uint16 *)s = 12, s[2] = 18, s[3] = value_132,
                 LOW32(value_2) = realtime_event_ring_positions_v1003, *(uint32 *)&s[4] = 0,
                 (uint32)(HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 -
                          realtime_event_ring_positions_v1003) <= 0xF)) {
            LABEL_357:
                ++realtime_dropped_event_count_v1003;
            } else {
                value_133 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
                value_134 = (uint32)(realtime_event_ring_head_v1003 - value_133);
                if ((uint32)value_134 >= 8)
                    value_134 = 8;
                memcpy((char *)realtime_event_ring_data_v1003 + value_133, s, value_134);
                memcpy(realtime_event_ring_data_v1003, &s[value_134], (uint32)(8 - value_134));
                value_135 = ((uint32)realtime_event_ring_positions_v1003 + 8) & (uint32)(realtime_event_ring_head_v1003 - 1);
                value_136 = (uint32)(realtime_event_ring_head_v1003 - value_135);
                if ((uint32)value_136 >= 4)
                    value_136 = 4;
                memcpy((char *)realtime_event_ring_data_v1003 + value_135, src, value_136);
                LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data_v1003, (char *)src + value_136, (uint32)(4 - value_136));
                LOW32(realtime_event_ring_positions_v1003) = realtime_event_ring_positions_v1003 + 16;
                ++LOW32(ymmword_35F93E0.m256_f32[2]);
            }
            return value_2;
        case 0x13u:
            memset(&s[4], 0, 0x320u);
            value_105 = -56;
            *(uint16 *)s = *((uint16 *)pointer_17 + 5);
            if ((uint8) * ((uint32 *)pointer_17 + 3) < 0xC8u)
                value_105 = *((uint32 *)pointer_17 + 3);
            value_106 = value_105;
            *(uint16 *)&s[2] = value_105;
            memcpy(&s[4], pointer_17 + 16, 4 * (uint32)value_105);
            LOW32(value_2) = push_shared_ring_record_cc190((char *)0x10LL + 3, pointer_17[8], s, (uint32)(4 * value_106 + 4));
            return value_2;
        case 0x14u:
            if (AS_FLOAT(*((uint32 *)pointer_17 + 6) & 0x7FFFFFFF) > 100000.0)
                return value_2;
            if (AS_FLOAT(*((uint32 *)pointer_17 + 5) & 0x7FFFFFFF) > 100000.0)
                return value_2;
            value_2 = (uint64)(pointer_17 + 16);
            if (AS_FLOAT(*((uint32 *)pointer_17 + 4) & 0x7FFFFFFF) > 100000.0)
                return value_2;
            *(uint32 *)&s[16] = 0;
            *(uint32 *)s = *((uint32 *)pointer_17 + 3);
            *(uint64 *)&s[4] = *(uint64 *)value_2;
            *(uint32 *)&s[12] = *((uint32 *)pointer_17 + 6);
            LOW32(value_2) = pointer_17[28];
            s[16] = pointer_17[28];
            if (LOW32(ymmword_35F93E0.m256_f32[4]) >= 0x800)
                goto LABEL_357;
            value_107 = pointer_17[8];
            LOW16(src[0]) = 28;
            BYTE2(src[0]) = 20;
            BYTE3(src[0]) = value_107;
            LOW32(value_2) = realtime_event_ring_positions_v1003;
            HIGH32(src[0]) = 0;
            if ((uint32)(HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 -
                         realtime_event_ring_positions_v1003) <= 0x1F)
                goto LABEL_357;
            value_108 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
            value_109 = (uint32)(realtime_event_ring_head_v1003 - value_108);
            if ((uint32)value_109 >= 8)
                value_109 = 8;
            memcpy((char *)realtime_event_ring_data_v1003 + value_108, src, value_109);
            memcpy(realtime_event_ring_data_v1003, (char *)src + value_109, (uint32)(8 - value_109));
            value_110 = ((uint32)realtime_event_ring_positions_v1003 + 8) & (uint32)(realtime_event_ring_head_v1003 - 1);
            value_111 = (uint32)(realtime_event_ring_head_v1003 - value_110);
            if ((uint32)value_111 >= 0x14)
                value_111 = 20;
            memcpy((char *)realtime_event_ring_data_v1003 + value_110, s, value_111);
            LOW32(value_2) = (uint32)memcpy(realtime_event_ring_data_v1003, &s[value_111], (uint32)(20 - value_111));
            LOW32(realtime_event_ring_positions_v1003) = realtime_event_ring_positions_v1003 + 32;
            ++LOW32(ymmword_35F93E0.m256_f32[4]);
            return value_2;
        case 0x15u:
            value_125 = pointer_17[9];
            s[0] = value_125;
            value_126 = pointer_17[10];
            s[1] = value_126;
            *(uint16 *)&s[2] = 0;
            value_127 = pointer_17[8];
            if (value_127) {
                value_128 = 0;
                while (LOW8(clock_sample_table_v1003[value_128 + 46497]) != value_127) {
                    value_128 += 5;
                    if (value_128 == 320)
                        goto LABEL_362;
                }
                BYTE1(clock_sample_table_v1003[value_128 + 46497]) = value_125;
                *((uint8 *)0x5AD0ALL + (uint64)&clock_sample_table_v1003[value_128]) = value_126;
                BYTE3(clock_sample_table_v1003[value_128 + 46497]) = 1;
                value_127 = pointer_17[8];
            } else {
                value_127 = 0;
            }
        LABEL_362:
            LOW32(value_2) = push_shared_ring_record_cc190((char *)0x10LL + 5, value_127, s, 4);
            return value_2;
        case 0x16u:
            pointer_25 = 0x10LL + 6;
            value_112 = 16;
            *(uint64 *)s = AT(uint64, pointer_17, 12);
            *(uint32 *)&s[8] = *((uint32 *)pointer_17 + 5);
            s[12] = pointer_17[9];
            s[13] = pointer_17[10] != 0;
            *(uint16 *)&s[14] = 0;
            goto LABEL_299;
        case 0x17u:
            LOW32(value_2) = pointer_17[8];
            if (!(uint8)value_2)
                return value_2;
            value_84 = 64;
            for (j = (char *)&online_protocol_data_4f50f68; *(j - 16) != (uint8)value_2; j += 40) {
                if (!--value_84)
                    return value_2;
            }
            if ((uint8)value_2 != (uint8)realtime_session_state_v1003) {
                memset(&s[3], 0, 65);
                s[0] = 2;
                s[1] = value_2;
                s[2] = pointer_17[9];
                snprintf(&s[4], 0x40u, "%s left", j);
                LOW32(value_2) = push_shared_ring_record_cc190(&loc_43, *((uint8 *)j - 16), s, 68);
            }
            return value_2;
        case 0x18u:
            value_91 = pointer_17[8];
            if (!value_91)
                return value_2;
            value_2 = 0;
            while (*((uint8 *)&clock_sample_table_v1003[46497] + value_2) != value_91) {
                value_2 += 40LL;
                if (value_2 == 2560)
                    return value_2;
            }
            if (value_91 != (uint8)realtime_session_state_v1003) {
                *(uint16 *)s = AT(uint16, pointer_17, 9);
                *(uint16 *)&s[2] = *((uint16 *)pointer_17 + 6);
                memcpy(&s[4], pointer_17 + 14, *(uint16 *)&s[2]);
                LOW32(value_2) = push_shared_ring_record_cc190(algn_18, value_91, s, (uint32) * (uint16 *)&s[2] + 4);
                ++long_4f7ad48;
            }
            return value_2;
        case 0x1Au:
            value_129 = pointer_17[8];
            if (value_129 == (uint8)realtime_session_state_v1003)
                return value_2;
            LOW32(value_2) = pointer_17[9];
            if (!value_129)
                goto LABEL_310;
            current_realtime_player_table_v1003_3 = &realtime_player_table_v1003;
            value_130 = 0;
            break;
        case 0x1Bu:
            log_printf_7eef0("rv: the others need %s%s%s of us%s");
            LOW32(value_2) = pointer_17[8];
            LOW8(realtime_event_kind_v1003) = pointer_17[8];
            long_4f86930 = -1;
            *(uint64 *)&block_4f7a380 = -1;
            if (!HIGH8(realtime_event_kind_v1003)) {
                memset(s, 0, sizeof(s));
                s[0] = 25;
                s[8] = 32;
                LOW32(value_2) = queue_reliable_event_d2b20(s);
                HIGH8(realtime_event_kind_v1003) = (uint32)value_2 == 0;
            }
            return value_2;
        default:
            LOW32(value_2) = log_printf_7eef0("rv: event %u");
            return value_2;
        }
        while (*current_realtime_player_table_v1003_3 != value_129) {
            ++value_130;
            current_realtime_player_table_v1003_3 += 40;
            if (value_130 == 64) {
            LABEL_310:
                current_realtime_player_table_v1003_4 = &realtime_player_table_v1003;
                value_130 = 0;
                while (*current_realtime_player_table_v1003_4) {
                    ++value_130;
                    current_realtime_player_table_v1003_4 += 40;
                    if (value_130 == 64)
                        return value_2;
                }
                *((uint64 *)current_realtime_player_table_v1003_4 + 4) = 0;
                *(uint128 *)current_realtime_player_table_v1003_4 = 0u;
                *((uint128 *)current_realtime_player_table_v1003_4 + 1) = 0u;
                *current_realtime_player_table_v1003_4 = value_129;
                *((uint32 *)current_realtime_player_table_v1003_4 + 2) = value_1;
                break;
            }
        }
        value_50 = (int64)(pointer_17 + 10);
        pointer_18 = &clock_sample_table_v1003[5 * value_130 + 46499];
    LABEL_369:
        value_144 = 24;
        if ((uint8)value_2 < 0x18u)
            value_144 = value_2;
        LOW32(value_2) = sanitize_player_name_c1a70(pointer_18, value_50, value_144);
        return value_2;
    case 5:
        if (realtime_player_count_v1003) {
            LOW32(value_2) = (uint8)realtime_local_slot_v1003;
            if ((uint8)realtime_local_slot_v1003) {
                if ((uint8)realtime_local_slot_v1003 != (uint8)realtime_session_state_v1003) {
                    realtime_pending_notice_count_v1003_2 = realtime_pending_notice_count_v1003;
                    if (realtime_pending_notice_count_v1003 >= 24) {
                        memmove(&data_4f7ada8, &online_protocol_data_4f7b578, 0xB3B0u);
                        --realtime_pending_notice_count_v1003_2;
                    }
                    realtime_pending_notice_count_v1003 = realtime_pending_notice_count_v1003_2 + 1;
                    value_20 = 250LL * realtime_pending_notice_count_v1003_2;
                    clock_sample_table_v1003[value_20 + 67947] = AT(uint64, arg_2, 16);
                    LOW16(clock_sample_table_v1003[value_20 + 67948]) = 0;
                    value_21 = AT(uint8, arg_2, 5);
                    if (value_21) {
                        pointer_3 = &clock_sample_table_v1003[value_20 + 67947];
                        value_22 = 56;
                        value_23 = 0;
                        value_24 = 0;
                        pointer_4 = &clock_sample_table_v1003[value_20 + 67949];
                        do {
                            value_25 = pointer_1[5];
                            if (AS_DOUBLE(*(uint64 *)(value_25 + value_22 - 48) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                                AS_DOUBLE(*(uint64 *)(value_25 + value_22 - 40) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                                AS_DOUBLE(*(uint64 *)(value_25 + value_22 - 32) & 0x7FFFFFFFFFFFFFFFLL) <= 100000.0 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 20) & 0x7FFFFFFF) <= 16777216.0 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 24) & 0x7FFFFFFF) <= 16777216.0 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 12) & 0x7FFFFFFF) <= 1.1 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 16) & 0x7FFFFFFF) <= 1.1 &&
                                AS_FLOAT(AT(uint32, value_25, value_22) & 0x7FFFFFFF) <= 2000.0 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 4) & 0x7FFFFFFF) <= 2000.0 &&
                                AS_FLOAT(*(uint32 *)(value_25 + value_22 - 8) & 0x7FFFFFFF) <= 2000.0) {
                                pointer_5 = (int128 *)(value_25 + value_22 - 56);
                                value_26 = value_23++;
                                *((uint8 *)pointer_3 + 8) = value_23;
                                value_26 <<= 6;
                                wide_3 = pointer_5[1];
                                wide_2 = *pointer_5;
                                wide_4 = pointer_5[3];
                                *(uint128 *)((char *)pointer_4 + value_26 + 32) = pointer_5[2];
                                *(uint128 *)((char *)pointer_4 + value_26 + 48) = wide_4;
                                *(uint128 *)((char *)pointer_4 + value_26) = wide_2;
                                *(uint128 *)((char *)pointer_4 + value_26 + 16) = wide_3;
                                value_21 = *((uint8 *)pointer_1 + 5);
                            }
                            if (value_24 + 1 >= value_21)
                                break;
                            value_22 += 64;
                            value_27 = value_24++ < 0x1E;
                        } while (value_27);
                        value_2 = value_23;
                    } else {
                        value_2 = 0;
                    }
                    long_4f88950 += value_2;
                }
            }
        }
        return value_2;
    case 6:
        log_printf_7eef0("rv: server closed the session or went silent");
        LOW32(value_2) = queue_realtime_state_notice_c9260(0, 0);
        return value_2;
    case 7:
        value_54 = AT(uint16, arg_2, 72);
        value_55 = AT(uint8, arg_2, 4);
        value_2 = AT(uint64, arg_2, 16);
        pointer_19 = *(void **)(arg_2 + 64);
        realtime_player_table_dirty_v1003_2 = &realtime_player_table_dirty_v1003;
        value_56 = 0;
        while (*realtime_player_table_dirty_v1003_2 != value_55) {
            ++value_56;
            realtime_player_table_dirty_v1003_2 += 5152;
            if (value_56 == 32) {
                LOW32(value_56) = 32;
                break;
            }
        }
        if (!value_55)
            return value_2;
        value_57 = *(uint64 *)ymmword_4497E90.m256_f32;
        if (value_55 == (char)realtime_session_state_v1003 || (uint32)value_56 == 32 || (uint16)(value_54 - 1) >= 0x3C0u ||
            *(uint64 *)ymmword_4497E90.m256_f32 == 0)
            return value_2;
        value_58 = *((uint32 *)&clock_sample_table_v1003[67788] + (uint32)value_56 + 1);
        value_59 = value_58 + 1;
        value_60 = value_58 & 7;
        *((uint32 *)&clock_sample_table_v1003[67788] + (uint32)value_56 + 1) = value_59;
        value_61 = 4LL * (uint32)value_56;
        realtime_event_sequence_word_v1003 =
            *(uint32 *)((char *)0x846E4LL + (uint64)&clock_sample_table_v1003[value_61] + 4 * (uint32)value_60);
        realtime_event_length_v1003 = value_54;
        online_protocol_byte_51ed586 = value_55;
        online_protocol_byte_51ed587 = 0;
        online_protocol_long_51ed588 = value_2;
        memcpy(&online_protocol_data_51ed590, pointer_19, value_54);
        value_62 = 976LL * (uint32)(value_60 + 8 * value_56);
        pointer_20 = (void *)(value_62 + value_57 + 166864);
        dest[0] = (void *)(value_62 + 166864);
        *(uint32 *)s = realtime_event_sequence_word_v1003 | 1;
        value_63 = (realtime_event_sequence_word_v1003 | 1) + 1;
        LOW32(src[0]) = value_63;
        if (!(uint32)is_realtime_box_write_allowed_a1450(pointer_20, 4u))
            goto LABEL_327;
        if (is_direct_memory_access_enabled_v1003)
            LOW32(value_2) = copy_game_memory_direct_944a0(pointer_20, (uint32)s, 4, 1);
        else
            LOW32(value_2) = write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)pointer_20, s, 4);
        if ((uint32)value_2)
            return value_2;
        pointer_22 = (void *)(value_62 + 166868 + *(uint64 *)ymmword_4497E90.m256_f32);
        *(uint64 *)&wide_29 = (uint16)realtime_event_length_v1003 + 12LL;
        if (!(uint32)is_realtime_box_write_allowed_a1450(pointer_22, wide_29)) {
            LOW32(value_2) = HIGH32(realtime_box_sequence_v1003)++;
            if ((uint32)value_2)
                return value_2;
            text = "rv: write refused 0x%lx +%u";
        LABEL_329:
            LOW32(value_2) = log_printf_7eef0(text);
            return value_2;
        }
        if (is_direct_memory_access_enabled_v1003)
            LOW32(value_2) = copy_game_memory_direct_944a0(pointer_22, (uint32)&realtime_event_length_v1003, wide_29, 1);
        else
            LOW32(value_2) =
                write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)pointer_22, &realtime_event_length_v1003, wide_29);
        if ((uint32)value_2)
            return value_2;
        realtime_event_sequence_word_v1003 = value_63;
        text_6 = (char *)dest[0] + *(uint64 *)ymmword_4497E90.m256_f32;
        if (!(uint32)is_realtime_box_write_allowed_a1450((uint64)dest[0] + *(uint64 *)ymmword_4497E90.m256_f32, 4u)) {
        LABEL_327:
            LOW32(value_2) = HIGH32(realtime_box_sequence_v1003)++;
            if ((uint32)value_2)
                return value_2;
            text = "rv: write refused 0x%lx +%u";
            goto LABEL_329;
        }
        if (is_direct_memory_access_enabled_v1003)
            LOW32(value_2) = copy_game_memory_direct_944a0(text_6, (uint32)src, 4, 1);
        else
            LOW32(value_2) = write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)text_6, src, 4);
        if (!(uint32)value_2) {
            value_2 = (uint64)0x846E4LL + (uint64)&clock_sample_table_v1003[value_61];
            *(uint32 *)(value_2 + 4 * value_60) = realtime_event_sequence_word_v1003;
            ++*((uint64 *)&online_client_block_4f7ad38 + 1);
        }
        return value_2;
    case 8:
        if (!AT(uint8, arg_2, 5))
            return value_2;
        LOW32(wide_22) = 0x7FFFFFFF;
        DWORD1(wide_22) = 0x7FFFFFFF;
        DWORD2(wide_22) = 0x7FFFFFFF;
        HIGH32(wide_22) = 0x7FFFFFFF;
        value_53 = 0;
        while (1) {
            value_73 = AT(uint64, arg_2, 56);
            wide_23 = *(uint32 *)(value_73 + 20 * value_53 + 16);
            if (AS_FLOAT(wide_23 & wide_22) <= 100000.0) {
                text_3 = (char *)(value_73 + 20 * value_53);
                wide_24 = *((uint32 *)text_3 + 3);
                if (AS_FLOAT(wide_24 & wide_22) <= 100000.0) {
                    wide_25 = *((uint32 *)text_3 + 2);
                    if (AS_FLOAT(wide_25 & wide_22) <= 100000.0) {
                        value_74 = *((uint32 *)text_3 + 1);
                        value_75 = text_3[1];
                        value_76 = *text_3;
                        value_77 = 0;
                        value_78 = value_75 & 3;
                        value_79 = AT(uint64, arg_2, 16) / 0x3E8uLL;
                        do {
                            if (LOW8(clock_sample_table_v1003[value_77 + 46817]) == value_76) {
                                pointer_21 = &clock_sample_table_v1003[value_77 + 46817];
                                if (!value_76)
                                    goto LABEL_159;
                                goto LABEL_169;
                            }
                            value_77 += 644;
                        } while (value_77 != 20608);
                        pointer_21 = 0;
                        if (!value_76)
                            goto LABEL_159;
                    LABEL_169:
                        value_80 = 0;
                        while (LOW8(clock_sample_table_v1003[value_80 + 46497]) != value_76) {
                            value_80 += 5;
                            if (value_80 == 320)
                                goto LABEL_159;
                        }
                        if (value_76 != (uint8)realtime_session_state_v1003 &&
                            (!pointer_21 || !*((uint32 *)pointer_21 + 6) ||
                             (int)(value_79 - pointer_21[*((int *)pointer_21 + 6) + 3] / 0x3E8uLL) >= 0)) {
                            current_realtime_marker_count_v1003_3 = realtime_marker_count_v1003;
                            if (!realtime_marker_count_v1003)
                                goto LABEL_183;
                            value_81 = 0;
                            while (LOW8(clock_sample_table_v1003[value_81 + 67427]) != value_76) {
                                value_81 += 3;
                                if (3LL * (uint8)realtime_marker_count_v1003 == value_81)
                                    goto LABEL_183;
                            }
                            if ((int)value_79 - HIGH32(clock_sample_table_v1003[value_81 + 67429]) > 0) {
                            LABEL_183:
                                if (pointer_21) {
                                    *(uint8 *)pointer_21 = 0;
                                    strcpy(s, "\b");
                                    s[2] = 68;
                                    s[3] = value_76;
                                    *(uint32 *)&s[4] = 0;
                                    if ((uint32)(HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 -
                                                 realtime_event_ring_positions_v1003) > 7) {
                                        value_82 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
                                        value_83 = (uint32)(realtime_event_ring_head_v1003 - value_82);
                                        if ((uint32)value_83 >= 8)
                                            value_83 = 8;
                                        value_145 = value_83;
                                        *(uint128 *)dest = wide_22;
                                        wide_29 = wide_23;
                                        wide_27 = wide_24;
                                        wide_28 = wide_25;
                                        LOW8(value_147) = value_78;
                                        LOW32(value_146) = value_74;
                                        memcpy((char *)realtime_event_ring_data_v1003 + value_82, s, value_83);
                                        memcpy(realtime_event_ring_data_v1003, &s[value_145], (uint32)(8 - value_145));
                                        value_74 = value_146;
                                        LOW32(wide_25) = wide_28;
                                        LOW32(wide_24) = wide_27;
                                        LOW32(wide_23) = wide_29;
                                        wide_22 = *(uint128 *)dest;
                                        LOW32(realtime_event_ring_positions_v1003) = realtime_event_ring_positions_v1003 + 8;
                                        value_78 = value_147;
                                        ++LOW32(ymmword_35F94A0.m256_f32[4]);
                                        current_realtime_marker_count_v1003_3 = realtime_marker_count_v1003;
                                    } else {
                                        ++realtime_dropped_event_count_v1003;
                                    }
                                }
                                current_realtime_marker_count_v1003_4 = current_realtime_marker_count_v1003_3;
                                if (!current_realtime_marker_count_v1003_3) {
                                    LOW32(value_71) = 0;
                                LABEL_158:
                                    value_72 = 3LL * (uint32)value_71;
                                    LOW8(clock_sample_table_v1003[value_72 + 67427]) = value_76;
                                    *((uint8 *)0x83B19LL + (uint64)&clock_sample_table_v1003[value_72]) = value_78;
                                    WORD1(clock_sample_table_v1003[value_72 + 67427]) = 0;
                                    HIGH32(clock_sample_table_v1003[value_72 + 67427]) = value_74;
                                    LOW32(clock_sample_table_v1003[value_72 + 67428]) = wide_25;
                                    HIGH32(clock_sample_table_v1003[value_72 + 67428]) = wide_24;
                                    LOW32(clock_sample_table_v1003[value_72 + 67429]) = wide_23;
                                    HIGH32(clock_sample_table_v1003[value_72 + 67429]) = value_79;
                                    realtime_marker_count_v1003 =
                                        ((uint32)value_71 == current_realtime_marker_count_v1003_4) + current_realtime_marker_count_v1003_4;
                                    has_realtime_markers_v1003 = 1;
                                    goto LABEL_159;
                                }
                                realtime_marker_positions_v1003_3 = &realtime_marker_positions_v1003;
                                value_71 = 0;
                                while (*realtime_marker_positions_v1003_3 != value_76) {
                                    ++value_71;
                                    realtime_marker_positions_v1003_3 += 24;
                                    if (current_realtime_marker_count_v1003_4 == value_71) {
                                        LOW32(value_71) = current_realtime_marker_count_v1003_4;
                                        break;
                                    }
                                }
                                if ((uint32)value_71 <= 0x3F)
                                    goto LABEL_158;
                            }
                        }
                    }
                }
            }
        LABEL_159:
            value_2 = AT(uint8, arg_2, 5);
            if (++value_53 >= value_2)
                return value_2;
        }
    default:
        return value_2;
    }
}

// Builds a small numbered packet of the given type and sends it.
int64 send_vi2gether_packet(int64 arg_1, int64 arg_2) {
    int16 value_1;
    int128 current_account_identity_block_v1003;
    int64 result;

    value_1 = ++online_protocol_short_4ef4bd6 & 0x3FFF | 0x8000;
    online_protocol_short_4ef4bd8 = value_1;
    if ((uint32)arg_1 == 34)
        current_account_identity_block_v1003 = account_identity_block_v1003;
    else
        current_account_identity_block_v1003 = 0u;
    account_request_payload_v1003 = online_protocol_short_4ef4bd6;
    account_request_payload_b_v1003 = HIGH8(value_1);
    account_request_payload_c_v1003 = 0;
    account_request_payload_d_v1003 = current_account_identity_block_v1003;
    account_request_type_v1003 = arg_1;
    account_request_length_v1003 = (16 * ((uint32)arg_1 == 34)) | 4;
    account_request_tries_v1003 = 5;
    account_request_next_at_v1003 = arg_2 + 500;
    LOW8(result) = send_encrypted_packet_cec90((void *)arg_1, (int)&account_request_payload_v1003, (uint32)account_request_length_v1003);
    return result;
}
