// ============================================================================
//  Integrity
//  Hashes and Ed25519 signature checks, the seal of the carried menu and the
//  AirPlay crypto self test.
//
//  In this file:
//    Menu Seal                                    3
//    SHA 256                                      7
//    SHA 512                                      2
//    Signature Checks                             9
//    Built Again For Game 1.003.001               6
// ============================================================================

#include "functions.h"

// ============================================================================
//  Menu Seal
// ============================================================================

extern Vec256 ymmword_AEBBA0;

// Probably: builds 32 bytes by XORing built in constants into the output.
void decode_hidden_32_bytes(uint128 *pointer_1) {
    int128 wide_1, wide_2, wide_3, wide_4;

    LOW32(wide_1) = -1983935474;
    DWORD1(wide_1) = -427851792;
    DWORD2(wide_1) = 1050388346;
    HIGH32(wide_1) = 1372602727;
    wide_2 = wide_1;
    LOW32(wide_3) = 375006736;
    DWORD1(wide_3) = 1785619114;
    DWORD2(wide_3) = -1658595420;
    HIGH32(wide_3) = 924441178;
    wide_4 = wide_3;
    *pointer_1 = JOIN128(*((uint64 *)&wide_2 + 1), wide_1) ^ *(uint128 *)ymmword_AEBBA0.m256_f32;
    pointer_1[1] = JOIN128(*((uint64 *)&wide_4 + 1), wide_3) ^ *(uint128 *)&ymmword_AEBBA0.m256_f32[4];
}

// Finds the seal section in the carried menu image and copies out its checked record.
int64 read_menu_seal_record(uint32 *pointer_1) {
    int64 result, value_4;
    uint64 value_1, value_2, value_3, value_5, value_6, value_8, value_9;
    bool value_7;
    char *text_1;
    char *text_2;

    result = 2;
    text_1 = (char *)&data_b4d1c0 + unk_B4D1E8;
    value_1 = *(uint64 *)((char *)&data_b4d1c0 + unk_B4D1E8 + 920);
    value_2 = *(uint64 *)((char *)&data_b4d1c0 + unk_B4D1E8 + 928);
    value_3 = (uint8 *)(&data_e1bab8) - (uint8 *)(&data_b4d1c0);
    if ((uint8 *)(&data_e1bab8) - (uint8 *)(&data_b4d1c0) >= value_1 &&
        value_2 <= (uint8 *)(&data_e1bab8) - (uint8 *)(&data_b4d1c0) - value_1) {
        text_2 = (char *)&data_b4d1c0 + value_1;
        value_4 = 0;
        while (1) {
            value_5 = *(uint32 *)((char *)&data_b4d1c0 + unk_B4D1E8 + value_4);
            if (value_2 > value_5 && value_2 - value_5 >= 0xE &&
                !(*(uint64 *)&text_2[value_5] ^ 0x6164696E6F656C2ELL | *(uint64 *)&text_2[value_5 + 6] ^ 0x6C6165735F6164LL))
                break;
            value_4 += 64;
            if (value_4 == 960)
                return result;
        }
        value_6 = *(uint64 *)&text_1[value_4 + 24];
        value_7 = value_3 < value_6;
        value_8 = value_3 - value_6;
        if (*(uint32 *)&text_1[value_4 + 4] == 1) {
            value_9 = *(uint64 *)&text_1[value_4 + 32];
            if (value_9 >= 0x1E8 && !value_7 && value_9 <= value_8) {
                memcpy(pointer_1, (char *)&data_b4d1c0 + value_6, 0x1E8u);
                result = 3;
                if (*pointer_1 == 1279346003 && pointer_1[1] == 1)
                    return 3 * (uint32)(pointer_1[14] >= 9u);
            }
        }
    }
    return result;
}

// Probably: checks the menu image's section count and stored values against the seal.
int64 verify_menu_seal_record(int64 arg_1, int64 arg_2) {
    int64 result, i, value_1, j;
    int128 wide_1, wide_2;
    int value_2, value_4;
    uint8 value_3;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12;
    char *text_1;
    uint8 *pointer_1;

    result = 4;
    if (AT(uint32, arg_1, 56) == 4) {
        memset(&vector_12, 0, sizeof(vector_12));
        memset(&vector_11, 0, sizeof(vector_11));
        memset(&vector_10, 0, sizeof(vector_10));
        memset(&vector_9, 0, sizeof(vector_9));
        memset(&vector_8, 0, sizeof(vector_8));
        memset(&vector_7, 0, sizeof(vector_7));
        memset(&vector_6, 0, sizeof(vector_6));
        memset(&vector_5, 0, sizeof(vector_5));
        memset(&vector_4, 0, sizeof(vector_4));
        memset(&vector_3, 0, sizeof(vector_3));
        memset(&vector_2, 0, sizeof(vector_2));
        memset(&vector_1, 0, sizeof(vector_1));
        text_1 = (char *)&data_b4d1c0 + unk_B4D1E0;
        for (i = 0; i != 48; i += 12) {
            wide_1 = AT(uint128, text_1, 8);
            wide_2 = *((uint128 *)text_1 + 2);
            *(uint64 *)&vector_1.m256_f32[i] = *(uint64 *)text_1;
            value_1 = *((uint64 *)text_1 + 6);
            text_1 += 56;
            *(uint128 *)&vector_1.m256_f32[i + 2] = wide_1;
            *(uint128 *)&vector_1.m256_f32[i + 6] = wide_2;
            *(uint64 *)&vector_2.m256_f32[i + 2] = value_1;
        }
        value_2 = 0;
        for (j = 0; j != 192; ++j) {
            value_3 = *((uint8 *)vector_1.m256_f32 + j) ^ *(uint8 *)(arg_1 + 64 + j);
            value_4 = value_2 | value_3;
            value_2 = value_4;
        }
        result = 5;
        if (!value_4) {
            pointer_1 = (uint8 *)(arg_1 + 448);
            result = 6;
            if (!((uint8)(arg_2 ^ *pointer_1) | (uint8)(BYTE1(arg_2) ^ pointer_1[1]) | (uint8)(BYTE2(arg_2) ^ pointer_1[2]) |
                  (uint8)(BYTE3(arg_2) ^ pointer_1[3]) | (uint8)(BYTE4(arg_2) ^ pointer_1[4]) | (uint8)(BYTE5(arg_2) ^ pointer_1[5]) |
                  (uint8)(BYTE6(arg_2) ^ pointer_1[6]) | (uint8)(HIGH8(arg_2) ^ pointer_1[7])))
                return 0;
        }
    }
    return result;
}

// ============================================================================
//  SHA 256
// ============================================================================

// Hashes a buffer with SHA-256 in one call.
int64 compute_sha256(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 value_1;
    Vec256 vector_1;
    int value_2;

    value_1 = 0;
    value_2 = 0;
    vector_1 = block_ae98e0;
    update_sha256(&value_1, arg_1, arg_2);
    return ((int64 (*)())finish_sha256)(&value_1, arg_3, -1.56712498683446e-22);
}

// Feeds more data into a running SHA-256 hash.
int64 update_sha256(void *pointer_1, int64 arg_1, int64 arg_2) {
    int64 result, value_3, i, value_16;
    uint64 value_1, value_2, value_15, value_17;
    Vec128 vector_1, vector_2, vector_7, vector_8, vector_13, vector_14, vector_15;
    Vec256 vector_3, vector_4, vector_5, vector_6, vector_9, vector_10, vector_11, vector_12;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9;
    int32 value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13;
    int value_14;
    char *text_1;
    uint128 buffer_1[16];
    uint32 buffer_2[2];

    *(uint64 *)pointer_1 += arg_2;
    if (arg_2) {
        LOW32(result) = *((uint32 *)pointer_1 + 26);
        value_1 = arg_2;
        text_1 = (char *)pointer_1 + 40;
        do {
            value_2 = (uint32)(64 - result);
            if (value_1 < value_2)
                value_2 = value_1;
            memcpy(&text_1[(uint32)result], (void *)arg_1, value_2);
            result = (uint32)(value_2 + *((uint32 *)pointer_1 + 26));
            *((uint32 *)pointer_1 + 26) = result;
            if ((uint32)result == 64) {
                vector_1 = *(Vec128 *)((char *)pointer_1 + 40);
                vector_2 = *(Vec128 *)((char *)pointer_1 + 56);
                value_3 = 16;
                value_17 = value_2;
                value_16 = arg_1;
                value_15 = value_1;
                vector_3 = v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xF0B0703u), v_pshufb(vector_2, (Vec128)0xF0B0703u)));
                vector_4 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xD090501u), v_pshufb(vector_2, (Vec128)0xD090501u))), 16);
                vector_5 = v256_pslld(*(Vec256 *)((char *)pointer_1 + 40), 24);
                *(uint64 *)&wide_1 = vector_4.m256i_i64[0] | vector_5.m256i_i64[0];
                *((uint64 *)&wide_1 + 1) = vector_4.m256i_i64[1] | vector_5.m256i_i64[1];
                *(uint64 *)&wide_2 = vector_4.m256i_i64[2] | vector_5.m256i_i64[2];
                *((uint64 *)&wide_2 + 1) = vector_4.m256i_i64[3] | vector_5.m256i_i64[3];
                *(uint128 *)vector_5.m256i_i8 = wide_1;
                *(uint128 *)&vector_5.m256i_u64[2] = wide_2;
                vector_6 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xE0A0602u), v_pshufb(vector_2, (Vec128)0xE0A0602u))), 8);
                *(uint64 *)&wide_3 = vector_6.m256i_i64[0] | vector_3.m256i_i64[0];
                *((uint64 *)&wide_3 + 1) = vector_6.m256i_i64[1] | vector_3.m256i_i64[1];
                *(uint64 *)&wide_4 = vector_6.m256i_i64[2] | vector_3.m256i_i64[2];
                *((uint64 *)&wide_4 + 1) = vector_6.m256i_i64[3] | vector_3.m256i_i64[3];
                *(uint128 *)vector_3.m256i_i8 = wide_3;
                *(uint128 *)&vector_3.m256i_u64[2] = wide_4;
                buffer_1[0] = JOIN128(vector_5.m256i_u64[1], wide_1) | JOIN128(vector_3.m256i_u64[1], wide_3);
                buffer_1[1] = JOIN128(vector_5.m256i_u64[3], wide_2) | JOIN128(vector_3.m256i_u64[3], wide_4);
                vector_7 = *(Vec128 *)((char *)pointer_1 + 72);
                vector_8 = *(Vec128 *)((char *)pointer_1 + 88);
                *(Vec128 *)vector_5.m256i_i8 = vector_7;
                *(Vec128 *)&vector_5.m256i_u64[2] = vector_8;
                vector_9 = v256_pmovzxbd(v_punpckldq(v_pshufb(vector_7, (Vec128)0xF0B0703u), v_pshufb(vector_8, (Vec128)0xF0B0703u)));
                vector_10 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_7, (Vec128)0xD090501u), v_pshufb(vector_8, (Vec128)0xD090501u))), 16);
                vector_11 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_7, (Vec128)0xE0A0602u), v_pshufb(vector_8, (Vec128)0xE0A0602u))), 8);
                *(uint64 *)&wide_5 = vector_11.m256i_i64[0] | vector_9.m256i_i64[0];
                *((uint64 *)&wide_5 + 1) = vector_11.m256i_i64[1] | vector_9.m256i_i64[1];
                *(uint64 *)&wide_6 = vector_11.m256i_i64[2] | vector_9.m256i_i64[2];
                *((uint64 *)&wide_6 + 1) = vector_11.m256i_i64[3] | vector_9.m256i_i64[3];
                *(uint128 *)vector_9.m256i_i8 = wide_5;
                *(uint128 *)&vector_9.m256i_u64[2] = wide_6;
                vector_12 = v256_pslld(vector_5, 24);
                *(uint64 *)&wide_7 = vector_10.m256i_i64[0] | vector_12.m256i_i64[0];
                *((uint64 *)&wide_7 + 1) = vector_10.m256i_i64[1] | vector_12.m256i_i64[1];
                *(uint64 *)&wide_8 = vector_10.m256i_i64[2] | vector_12.m256i_i64[2];
                *((uint64 *)&wide_8 + 1) = vector_10.m256i_i64[3] | vector_12.m256i_i64[3];
                *(uint128 *)vector_12.m256i_i8 = wide_7;
                *(uint128 *)&vector_12.m256i_u64[2] = wide_8;
                *(uint64 *)&wide_9 = wide_7 | wide_5;
                *((uint64 *)&wide_9 + 1) = vector_12.m256i_i64[1] | vector_9.m256i_i64[1];
                buffer_1[2] = wide_9;
                buffer_1[3] = JOIN128(vector_12.m256i_u64[3], wide_8) | JOIN128(vector_9.m256i_u64[3], wide_6);
                do {
                    *((uint32 *)buffer_1 + value_3) =
                        (__ROR4__(buffer_2[value_3 - 82], 17) ^ __ROR4__(buffer_2[value_3 - 82], 19) ^ (buffer_2[value_3 - 82] >> 10)) +
                        buffer_2[value_3 - 87] + buffer_2[value_3 - 96] +
                        (__ROR4__(buffer_2[value_3 - 95], 7) ^ __ROR4__(buffer_2[value_3 - 95], 18) ^ (buffer_2[value_3 - 95] >> 3));
                    ++value_3;
                } while (value_3 != 64);
                vector_13 = *(Vec128 *)((char *)pointer_1 + 24);
                value_4 = *((uint32 *)pointer_1 + 2);
                value_5 = *((uint32 *)pointer_1 + 3);
                value_6 = *((uint32 *)pointer_1 + 4);
                value_7 = *((uint32 *)pointer_1 + 5);
                value_8 = *((uint32 *)pointer_1 + 6);
                value_9 = *((uint32 *)pointer_1 + 7);
                value_10 = *((uint32 *)pointer_1 + 8);
                value_11 = *((uint32 *)pointer_1 + 9);
                for (i = 0; i != 256; i += 4) {
                    value_12 = value_11;
                    value_11 = value_10;
                    value_10 = value_9;
                    value_9 = value_8;
                    value_13 = value_7;
                    value_7 = value_6;
                    value_6 = value_5;
                    value_5 = value_4;
                    value_14 = *(uint32 *)((char *)buffer_1 + i) + *(uint32 *)((char *)&integrity_data_b02950 + i) +
                               (__ROR4__(value_9, 6) ^ __ROR4__(value_9, 11) ^ __ROR4__(value_9, 25)) + value_12 +
                               (value_9 & value_10 | value_11 & ~value_9);
                    value_8 = value_14 + value_13;
                    value_4 = value_14 + (__ROR4__(value_4, 2) ^ __ROR4__(value_4, 13) ^ __ROR4__(value_4, 22)) +
                              (value_4 & (value_6 ^ value_7) ^ value_6 & value_7);
                }
                vector_14.m128i_i32[0] = value_4;
                value_1 = value_15;
                arg_1 = value_16;
                value_2 = value_17;
                vector_14.m128i_i32[1] = value_5;
                vector_14.m128i_i32[2] = value_6;
                vector_14.m128i_i32[3] = value_7;
                *(Vec128 *)((char *)pointer_1 + 8) = v_paddd(vector_14, *(Vec128 *)((char *)pointer_1 + 8));
                vector_15.m128i_i32[0] = value_8;
                result = 0;
                vector_15.m128i_i32[1] = value_9;
                vector_15.m128i_i32[2] = value_10;
                text_1 = (char *)pointer_1 + 40;
                vector_15.m128i_i32[3] = value_11;
                *(Vec128 *)((char *)pointer_1 + 24) = v_paddd(vector_15, vector_13);
                *((uint32 *)pointer_1 + 26) = 0;
            }
            arg_1 += value_2;
            value_1 -= value_2;
        } while (value_1);
    }
    return result;
}

// Pads the SHA-256 state and writes out the 32 byte digest.
int64 finish_sha256(int64 *pointer_1, uint8 *pointer_2) {
    int64 value_1, result;
    uint64 value_2;
    uint8 buffer_1[33];

    value_1 = *pointer_1;
    buffer_1[0] = 0x80;
    update_sha256(pointer_1, buffer_1, 1);
    buffer_1[0] = 0;
    while (*((uint32 *)pointer_1 + 26) != 56)
        update_sha256(pointer_1, buffer_1, 1);
    value_2 = swap_bytes64(8 * value_1);
    update_sha256(pointer_1, &value_2, 8);
    *pointer_2 = *((uint8 *)pointer_1 + 11);
    pointer_2[1] = *((uint8 *)pointer_1 + 10);
    pointer_2[2] = *((uint8 *)pointer_1 + 9);
    pointer_2[3] = *((uint8 *)pointer_1 + 8);
    pointer_2[4] = *((uint8 *)pointer_1 + 15);
    pointer_2[5] = *((uint8 *)pointer_1 + 14);
    pointer_2[6] = *((uint8 *)pointer_1 + 13);
    pointer_2[7] = *((uint8 *)pointer_1 + 12);
    pointer_2[8] = *((uint8 *)pointer_1 + 19);
    pointer_2[9] = *((uint8 *)pointer_1 + 18);
    pointer_2[10] = *((uint8 *)pointer_1 + 17);
    pointer_2[11] = *((uint8 *)pointer_1 + 16);
    pointer_2[12] = *((uint8 *)pointer_1 + 23);
    pointer_2[13] = *((uint8 *)pointer_1 + 22);
    pointer_2[14] = *((uint8 *)pointer_1 + 21);
    pointer_2[15] = *((uint8 *)pointer_1 + 20);
    pointer_2[16] = *((uint8 *)pointer_1 + 27);
    pointer_2[17] = *((uint8 *)pointer_1 + 26);
    pointer_2[18] = *((uint8 *)pointer_1 + 25);
    pointer_2[19] = *((uint8 *)pointer_1 + 24);
    pointer_2[20] = *((uint8 *)pointer_1 + 31);
    pointer_2[21] = *((uint8 *)pointer_1 + 30);
    pointer_2[22] = *((uint8 *)pointer_1 + 29);
    pointer_2[23] = *((uint8 *)pointer_1 + 28);
    pointer_2[24] = *((uint8 *)pointer_1 + 35);
    pointer_2[25] = *((uint8 *)pointer_1 + 34);
    pointer_2[26] = *((uint8 *)pointer_1 + 33);
    pointer_2[27] = *((uint8 *)pointer_1 + 32);
    pointer_2[28] = *((uint8 *)pointer_1 + 39);
    pointer_2[29] = *((uint8 *)pointer_1 + 38);
    pointer_2[30] = *((uint8 *)pointer_1 + 37);
    result = *((uint8 *)pointer_1 + 36);
    pointer_2[31] = result;
    return result;
}

// Probably: hashes a plugin related file and compares it with a given SHA-256.
int64 check_plugin_file_hash(int plugin_config_dir, const char *text, uint128 *pointer_1) {
    uint64 value_1;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9;
    Vec256 vector_10, vector_11, vector_12, vector_13, vector_14, vector_16;
    Vec256 vector_15, vector_17, vector_18;
    BOOL value_2;
    int openat_2, openat_3, fd;
    int128 wide_1, wide_2;
    int64 value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14, value_15,
        value_16;
    int64 value_17, value_18, value_19, value_20, value_21, value_22;
    uint64 buf[19];
    char buffer_1[16];
    uint128 *pointer_2;

    fd = plugin_config_dir;
    pointer_2 = pointer_1;
    value_1 = strlen(text);
    buf[0] = 0;
    LOW32(buf[13]) = 0;
    *(Vec256 *)&buf[1] = block_ae98e0;
    sha256_update(buf, text, value_1);
    ((int64 (*)())sha256_final)(buf, &vector_18, -1.56712498683446e-22);
    value_3 = LOW8(vector_18.m256_f32[4]);
    value_4 = BYTE1(vector_18.m256_f32[4]);
    value_5 = BYTE2(vector_18.m256_f32[4]);
    value_6 = HIGH8(vector_18.m256_f32[4]);
    value_7 = LOW8(vector_18.m256_f32[5]);
    value_8 = BYTE1(vector_18.m256_f32[5]);
    value_9 = BYTE2(vector_18.m256_f32[5]);
    value_10 = HIGH8(vector_18.m256_f32[5]);
    value_11 = LOW8(vector_18.m256_f32[6]);
    value_12 = BYTE1(vector_18.m256_f32[6]);
    value_13 = BYTE2(vector_18.m256_f32[6]);
    vector_1 = v_pinsrb(
        v_pinsrb(
            v_pinsrb(
                v_pinsrb(
                    v_pinsrb(
                        v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[4]) >> 4],
                                                                     (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[4]) >> 4], 1),
                                                            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[4]) >> 4], 2),
                                                   (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[4]) >> 4], 3),
                                          (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[5]) >> 4], 4),
                                 (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[5]) >> 4], 5),
                        (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[5]) >> 4], 6),
                    (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[5]) >> 4], 7),
                (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[6]) >> 4], 8),
            (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[6]) >> 4], 9),
        (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[6]) >> 4], 10);
    value_14 = HIGH8(vector_18.m256_f32[6]);
    vector_2 = v_pinsrb(vector_1, (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[6]) >> 4], 11);
    value_15 = LOW8(vector_18.m256_f32[7]);
    vector_3 = v_pinsrb(vector_2, (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[7]) >> 4], 12);
    value_16 = BYTE1(vector_18.m256_f32[7]);
    vector_4 = v_pinsrb(vector_3, (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[7]) >> 4], 13);
    value_17 = BYTE2(vector_18.m256_f32[7]);
    vector_5 = v_pinsrb(vector_4, (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[7]) >> 4], 14);
    value_18 = HIGH8(vector_18.m256_f32[7]);
    vector_6 = v_pinsrb(vector_5, (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[7]) >> 4], 15);
    value_19 = LOW8(vector_18.m256_f32[0]);
    vector_7 = (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[0]) >> 4];
    value_20 = BYTE1(vector_18.m256_f32[0]);
    vector_8 = v_pinsrb(vector_7, (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[0]) >> 4], 1);
    value_21 = BYTE2(vector_18.m256_f32[0]);
    vector_9 = v_pinsrb(vector_8, (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[0]) >> 4], 2);
    value_22 = HIGH8(vector_18.m256_f32[0]);
    *(Vec128 *)vector_10.m256i_i8 = v_pinsrb(
        v_pinsrb(
            v_pinsrb(
                v_pinsrb(
                    v_pinsrb(
                        v_pinsrb(
                            v_pinsrb(
                                v_pinsrb(
                                    v_pinsrb(
                                        v_pinsrb(
                                            v_pinsrb(
                                                v_pinsrb(v_pinsrb(vector_9,
                                                                  (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[0]) >> 4], 3),
                                                         (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[1]) >> 4], 4),
                                                (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[1]) >> 4], 5),
                                            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[1]) >> 4], 6),
                                        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[1]) >> 4], 7),
                                    (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[2]) >> 4], 8),
                                (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[2]) >> 4], 9),
                            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[2]) >> 4], 10),
                        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[2]) >> 4], 11),
                    (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[3]) >> 4], 12),
                (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[3]) >> 4], 13),
            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[3]) >> 4], 14),
        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[3]) >> 4], 15);
    *(Vec128 *)&vector_10.m256i_u64[2] = vector_6;
    *(Vec128 *)vector_11.m256i_i8 = v_pinsrb(
        v_pinsrb(
            v_pinsrb(
                v_pinsrb(
                    v_pinsrb(
                        v_pinsrb(
                            v_pinsrb(
                                v_pinsrb(
                                    v_pinsrb(
                                        v_pinsrb(
                                            v_pinsrb(
                                                v_pinsrb(
                                                    v_pinsrb(
                                                        v_pinsrb(
                                                            v_pinsrb((Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[0]) & 0xF],
                                                                     (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[0]) & 0xF], 1),
                                                            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[0]) & 0xF], 2),
                                                        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[0]) & 0xF], 3),
                                                    (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[1]) & 0xF], 4),
                                                (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[1]) & 0xF], 5),
                                            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[1]) & 0xF], 6),
                                        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[1]) & 0xF], 7),
                                    (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[2]) & 0xF], 8),
                                (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[2]) & 0xF], 9),
                            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[2]) & 0xF], 10),
                        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[2]) & 0xF], 11),
                    (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[3]) & 0xF], 12),
                (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[3]) & 0xF], 13),
            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[3]) & 0xF], 14),
        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[3]) & 0xF], 15);
    *(Vec128 *)&vector_11.m256i_u64[2] = v_pinsrb(
        v_pinsrb(
            v_pinsrb(
                v_pinsrb(
                    v_pinsrb(
                        v_pinsrb(
                            v_pinsrb(
                                v_pinsrb(
                                    v_pinsrb(
                                        v_pinsrb(
                                            v_pinsrb(
                                                v_pinsrb(
                                                    v_pinsrb(
                                                        v_pinsrb(
                                                            v_pinsrb((Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[4]) & 0xF],
                                                                     (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[4]) & 0xF], 1),
                                                            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[4]) & 0xF], 2),
                                                        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[4]) & 0xF], 3),
                                                    (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[5]) & 0xF], 4),
                                                (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[5]) & 0xF], 5),
                                            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[5]) & 0xF], 6),
                                        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[5]) & 0xF], 7),
                                    (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[6]) & 0xF], 8),
                                (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[6]) & 0xF], 9),
                            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[6]) & 0xF], 10),
                        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[6]) & 0xF], 11),
                    (Vec128)(uint8)a0123456789abcd[LOW8(vector_18.m256_f32[7]) & 0xF], 12),
                (Vec128)(uint8)a0123456789abcd[BYTE1(vector_18.m256_f32[7]) & 0xF], 13),
            (Vec128)(uint8)a0123456789abcd[BYTE2(vector_18.m256_f32[7]) & 0xF], 14),
        (Vec128)(uint8)a0123456789abcd[HIGH8(vector_18.m256_f32[7]) & 0xF], 15);
    vector_12 = v256_punpckhbw(vector_10, vector_11);
    vector_13 = v256_punpcklbw(vector_10, vector_11);
    vector_14 = v256_perm2i128(vector_13, vector_12, 32);
    vector_15 = (Vec256)v256_perm2i128(vector_13, vector_12, 49);
    vector_17 = vector_15;
    *(Vec256 *)&buf[15] = vector_14;
    strcpy(buffer_1, ".allow");
    if (fd < 0) {
        return 0;
    } else {
        value_2 = 0;
        openat_2 = openat((uint32)fd, &buf[15], 260, *(double *)vector_15.m256_f32, *(double *)vector_14.m256i_i64);
        if (openat_2 >= 0) {
            openat_3 = openat_2;
            value_2 = 0;
            if (!fstat(openat_2, buf) && LOW_INT16(buf[1]) <= -28673 && buf[9] == 32 && read(openat_3, &vector_18, 0x20u) == 32) {
                if (pointer_2) {
                    wide_1 = *(uint128 *)vector_18.m256_f32;
                    wide_2 = *(uint128 *)&vector_18.m256_f32[4];
                    *(uint128 *)vector_16.m256i_i8 = JOIN128(*((uint64 *)&wide_1 + 1), *(uint64 *)vector_18.m256_f32) ^ *pointer_2;
                    *(uint128 *)&vector_16.m256i_u64[2] =
                        JOIN128(*((uint64 *)&wide_2 + 1), *(uint64 *)&vector_18.m256_f32[4]) ^ pointer_2[1];
                    value_2 = v256_ptestz(vector_16, vector_16) != 0;
                } else {
                    value_2 = 1;
                }
            }
            close(openat_3);
        }
    }
    return value_2;
}

// Computes the SHA-256 of one buffer.
int64 sha256_hash(int64 text, int64 arg_1, int64 arg_2) {
    int64 value_1;
    Vec256 vector_1;
    int value_2;

    value_1 = 0;
    value_2 = 0;
    vector_1 = block_ae98e0;
    sha256_update(&value_1, text, arg_1);
    return ((int64 (*)())sha256_final)(&value_1, arg_2, -1.56712498683446e-22);
}

// Feeds data into a SHA-256 state.
int64 sha256_update(void *pointer_1, int64 text, int64 arg_1) {
    int64 result, value_3, i, text_2;
    uint64 value_1, value_2, value_15, value_16;
    Vec128 vector_1, vector_2, vector_7, vector_8, vector_13, vector_14, vector_15;
    Vec256 vector_3, vector_4, vector_5, vector_6, vector_9, vector_10, vector_11, vector_12;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9;
    int32 value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13;
    int value_14;
    char *text_1;
    uint128 buffer_1[16];
    uint32 buffer_2[2];

    *(uint64 *)pointer_1 += arg_1;
    if (arg_1) {
        LOW32(result) = *((uint32 *)pointer_1 + 26);
        value_1 = arg_1;
        text_1 = (char *)pointer_1 + 40;
        do {
            value_2 = (uint32)(64 - result);
            if (value_1 < value_2)
                value_2 = value_1;
            memcpy(&text_1[(uint32)result], (void *)text, value_2);
            result = (uint32)(value_2 + *((uint32 *)pointer_1 + 26));
            *((uint32 *)pointer_1 + 26) = result;
            if ((uint32)result == 64) {
                vector_1 = *(Vec128 *)((char *)pointer_1 + 40);
                vector_2 = *(Vec128 *)((char *)pointer_1 + 56);
                value_3 = 16;
                value_16 = value_2;
                text_2 = text;
                value_15 = value_1;
                vector_3 = v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xF0B0703u), v_pshufb(vector_2, (Vec128)0xF0B0703u)));
                vector_4 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xD090501u), v_pshufb(vector_2, (Vec128)0xD090501u))), 16);
                vector_5 = v256_pslld(*(Vec256 *)((char *)pointer_1 + 40), 24);
                *(uint64 *)&wide_1 = vector_4.m256i_i64[0] | vector_5.m256i_i64[0];
                *((uint64 *)&wide_1 + 1) = vector_4.m256i_i64[1] | vector_5.m256i_i64[1];
                *(uint64 *)&wide_2 = vector_4.m256i_i64[2] | vector_5.m256i_i64[2];
                *((uint64 *)&wide_2 + 1) = vector_4.m256i_i64[3] | vector_5.m256i_i64[3];
                *(uint128 *)vector_5.m256i_i8 = wide_1;
                *(uint128 *)&vector_5.m256i_u64[2] = wide_2;
                vector_6 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xE0A0602u), v_pshufb(vector_2, (Vec128)0xE0A0602u))), 8);
                *(uint64 *)&wide_3 = vector_6.m256i_i64[0] | vector_3.m256i_i64[0];
                *((uint64 *)&wide_3 + 1) = vector_6.m256i_i64[1] | vector_3.m256i_i64[1];
                *(uint64 *)&wide_4 = vector_6.m256i_i64[2] | vector_3.m256i_i64[2];
                *((uint64 *)&wide_4 + 1) = vector_6.m256i_i64[3] | vector_3.m256i_i64[3];
                *(uint128 *)vector_3.m256i_i8 = wide_3;
                *(uint128 *)&vector_3.m256i_u64[2] = wide_4;
                buffer_1[0] = JOIN128(vector_5.m256i_u64[1], wide_1) | JOIN128(vector_3.m256i_u64[1], wide_3);
                buffer_1[1] = JOIN128(vector_5.m256i_u64[3], wide_2) | JOIN128(vector_3.m256i_u64[3], wide_4);
                vector_7 = *(Vec128 *)((char *)pointer_1 + 72);
                vector_8 = *(Vec128 *)((char *)pointer_1 + 88);
                *(Vec128 *)vector_5.m256i_i8 = vector_7;
                *(Vec128 *)&vector_5.m256i_u64[2] = vector_8;
                vector_9 = v256_pmovzxbd(v_punpckldq(v_pshufb(vector_7, (Vec128)0xF0B0703u), v_pshufb(vector_8, (Vec128)0xF0B0703u)));
                vector_10 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_7, (Vec128)0xD090501u), v_pshufb(vector_8, (Vec128)0xD090501u))), 16);
                vector_11 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_7, (Vec128)0xE0A0602u), v_pshufb(vector_8, (Vec128)0xE0A0602u))), 8);
                *(uint64 *)&wide_5 = vector_11.m256i_i64[0] | vector_9.m256i_i64[0];
                *((uint64 *)&wide_5 + 1) = vector_11.m256i_i64[1] | vector_9.m256i_i64[1];
                *(uint64 *)&wide_6 = vector_11.m256i_i64[2] | vector_9.m256i_i64[2];
                *((uint64 *)&wide_6 + 1) = vector_11.m256i_i64[3] | vector_9.m256i_i64[3];
                *(uint128 *)vector_9.m256i_i8 = wide_5;
                *(uint128 *)&vector_9.m256i_u64[2] = wide_6;
                vector_12 = v256_pslld(vector_5, 24);
                *(uint64 *)&wide_7 = vector_10.m256i_i64[0] | vector_12.m256i_i64[0];
                *((uint64 *)&wide_7 + 1) = vector_10.m256i_i64[1] | vector_12.m256i_i64[1];
                *(uint64 *)&wide_8 = vector_10.m256i_i64[2] | vector_12.m256i_i64[2];
                *((uint64 *)&wide_8 + 1) = vector_10.m256i_i64[3] | vector_12.m256i_i64[3];
                *(uint128 *)vector_12.m256i_i8 = wide_7;
                *(uint128 *)&vector_12.m256i_u64[2] = wide_8;
                *(uint64 *)&wide_9 = wide_7 | wide_5;
                *((uint64 *)&wide_9 + 1) = vector_12.m256i_i64[1] | vector_9.m256i_i64[1];
                buffer_1[2] = wide_9;
                buffer_1[3] = JOIN128(vector_12.m256i_u64[3], wide_8) | JOIN128(vector_9.m256i_u64[3], wide_6);
                do {
                    *((uint32 *)buffer_1 + value_3) =
                        (__ROR4__(buffer_2[value_3 - 82], 17) ^ __ROR4__(buffer_2[value_3 - 82], 19) ^ (buffer_2[value_3 - 82] >> 10)) +
                        buffer_2[value_3 - 87] + buffer_2[value_3 - 96] +
                        (__ROR4__(buffer_2[value_3 - 95], 7) ^ __ROR4__(buffer_2[value_3 - 95], 18) ^ (buffer_2[value_3 - 95] >> 3));
                    ++value_3;
                } while (value_3 != 64);
                vector_13 = *(Vec128 *)((char *)pointer_1 + 24);
                value_4 = *((uint32 *)pointer_1 + 2);
                value_5 = *((uint32 *)pointer_1 + 3);
                value_6 = *((uint32 *)pointer_1 + 4);
                value_7 = *((uint32 *)pointer_1 + 5);
                value_8 = *((uint32 *)pointer_1 + 6);
                value_9 = *((uint32 *)pointer_1 + 7);
                value_10 = *((uint32 *)pointer_1 + 8);
                value_11 = *((uint32 *)pointer_1 + 9);
                for (i = 0; i != 256; i += 4) {
                    value_12 = value_11;
                    value_11 = value_10;
                    value_10 = value_9;
                    value_9 = value_8;
                    value_13 = value_7;
                    value_7 = value_6;
                    value_6 = value_5;
                    value_5 = value_4;
                    value_14 = *(uint32 *)((char *)buffer_1 + i) + *(uint32 *)((char *)&integrity_data_b4cf50 + i) +
                               (__ROR4__(value_9, 6) ^ __ROR4__(value_9, 11) ^ __ROR4__(value_9, 25)) + value_12 +
                               (value_9 & value_10 | value_11 & ~value_9);
                    value_8 = value_14 + value_13;
                    value_4 = value_14 + (__ROR4__(value_4, 2) ^ __ROR4__(value_4, 13) ^ __ROR4__(value_4, 22)) +
                              (value_4 & (value_6 ^ value_7) ^ value_6 & value_7);
                }
                vector_14.m128i_i32[0] = value_4;
                value_1 = value_15;
                text = text_2;
                value_2 = value_16;
                vector_14.m128i_i32[1] = value_5;
                vector_14.m128i_i32[2] = value_6;
                vector_14.m128i_i32[3] = value_7;
                *(Vec128 *)((char *)pointer_1 + 8) = v_paddd(vector_14, *(Vec128 *)((char *)pointer_1 + 8));
                vector_15.m128i_i32[0] = value_8;
                result = 0;
                vector_15.m128i_i32[1] = value_9;
                vector_15.m128i_i32[2] = value_10;
                text_1 = (char *)pointer_1 + 40;
                vector_15.m128i_i32[3] = value_11;
                *(Vec128 *)((char *)pointer_1 + 24) = v_paddd(vector_15, vector_13);
                *((uint32 *)pointer_1 + 26) = 0;
            }
            text += value_2;
            value_1 -= value_2;
        } while (value_1);
    }
    return result;
}

// Pads the SHA-256 state and writes the 32 byte digest.
int64 sha256_final(int64 *pointer_1, uint8 *pointer_2) {
    int64 value_1, result;
    uint64 value_2;
    uint8 buffer_1[33];

    value_1 = *pointer_1;
    buffer_1[0] = 0x80;
    sha256_update(pointer_1, buffer_1, 1);
    buffer_1[0] = 0;
    while (*((uint32 *)pointer_1 + 26) != 56)
        sha256_update(pointer_1, buffer_1, 1);
    value_2 = swap_bytes64(8 * value_1);
    sha256_update(pointer_1, &value_2, 8);
    *pointer_2 = *((uint8 *)pointer_1 + 11);
    pointer_2[1] = *((uint8 *)pointer_1 + 10);
    pointer_2[2] = *((uint8 *)pointer_1 + 9);
    pointer_2[3] = *((uint8 *)pointer_1 + 8);
    pointer_2[4] = *((uint8 *)pointer_1 + 15);
    pointer_2[5] = *((uint8 *)pointer_1 + 14);
    pointer_2[6] = *((uint8 *)pointer_1 + 13);
    pointer_2[7] = *((uint8 *)pointer_1 + 12);
    pointer_2[8] = *((uint8 *)pointer_1 + 19);
    pointer_2[9] = *((uint8 *)pointer_1 + 18);
    pointer_2[10] = *((uint8 *)pointer_1 + 17);
    pointer_2[11] = *((uint8 *)pointer_1 + 16);
    pointer_2[12] = *((uint8 *)pointer_1 + 23);
    pointer_2[13] = *((uint8 *)pointer_1 + 22);
    pointer_2[14] = *((uint8 *)pointer_1 + 21);
    pointer_2[15] = *((uint8 *)pointer_1 + 20);
    pointer_2[16] = *((uint8 *)pointer_1 + 27);
    pointer_2[17] = *((uint8 *)pointer_1 + 26);
    pointer_2[18] = *((uint8 *)pointer_1 + 25);
    pointer_2[19] = *((uint8 *)pointer_1 + 24);
    pointer_2[20] = *((uint8 *)pointer_1 + 31);
    pointer_2[21] = *((uint8 *)pointer_1 + 30);
    pointer_2[22] = *((uint8 *)pointer_1 + 29);
    pointer_2[23] = *((uint8 *)pointer_1 + 28);
    pointer_2[24] = *((uint8 *)pointer_1 + 35);
    pointer_2[25] = *((uint8 *)pointer_1 + 34);
    pointer_2[26] = *((uint8 *)pointer_1 + 33);
    pointer_2[27] = *((uint8 *)pointer_1 + 32);
    pointer_2[28] = *((uint8 *)pointer_1 + 39);
    pointer_2[29] = *((uint8 *)pointer_1 + 38);
    pointer_2[30] = *((uint8 *)pointer_1 + 37);
    result = *((uint8 *)pointer_1 + 36);
    pointer_2[31] = result;
    return result;
}

// ============================================================================
//  SHA 512
// ============================================================================

// Processes 128 byte blocks into a SHA-512 state.
int64 sha512_transform(int64 arg_1, int64 arg_2, uint64 arg_3) {
    uint64 value_1, value_2, value_3, value_5, value_6, value_7, value_8, value_9, value_10, value_12, value_13, value_16, value_17,
        value_18;
    uint64 value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27, value_28, value_29, value_30, value_31,
        value_32;
    uint64 value_33, value_35, value_36, value_37, value_38, value_39, value_40, value_41, value_43, value_44, value_45, value_46, value_47,
        value_48;
    uint64 value_50, value_51, value_54;
    int64 i, value_4, value_11, value_14, value_15, j, value_34, value_42, value_49, value_52, value_53;
    uint64 buffer_1[23];

    value_1 = arg_3;
    for (i = 0; i != 8; ++i) {
        value_2 = swap_bytes64(*(uint64 *)(arg_1 + 8 * i));
        *(&value_41 + i) = value_2;
        *(&value_33 + i) = value_2;
    }
    if (arg_3 <= 0x7F) {
        value_26 = value_33;
        value_11 = value_34;
        value_27 = value_35;
    } else {
        value_49 = arg_1;
        value_3 = value_41;
        value_4 = value_42;
        value_5 = value_43;
        value_6 = value_44;
        value_7 = value_45;
        value_8 = value_46;
        value_9 = value_47;
        value_10 = value_48;
        value_11 = value_34;
        value_12 = value_39;
        value_31 = value_33;
        value_32 = value_35;
        value_28 = value_36;
        value_13 = value_40;
        value_29 = value_37;
        value_30 = value_38;
        do {
            value_51 = value_13;
            value_14 = 0;
            value_50 = value_12;
            value_53 = value_11;
            value_54 = value_1;
            do {
                buffer_1[value_14] = swap_bytes64(*(uint64 *)(arg_2 + 8 * value_14));
                ++value_14;
            } while (value_14 != 16);
            value_15 = 0;
            value_52 = arg_2;
            do {
                value_17 = value_5;
                value_18 = value_8;
                value_19 = value_7;
                value_20 = value_4;
                value_21 = value_3;
                value_22 = value_9;
                value_23 = buffer_1[value_15 & 0xF] + integrity_data_347fa70[value_15] +
                           (__ROR8__(value_7, 14) ^ __ROR8__(value_7, 18) ^ __ROR8__(value_7, 41)) + value_10 + (value_19 & value_8) +
                           (value_9 & ~value_19);
                if ((value_15 & 0xF) == 0xF) {
                    for (j = 14; j != 30; ++j) {
                        value_24 = buffer_1[((uint8)j - 13) & 0xF];
                        value_25 = buffer_1[j & 0xF];
                        *(&value_41 + j) += (__ROR8__(value_24, 1) ^ __ROR8__(value_24, 8) ^ (value_24 >> 7)) +
                                            (__ROR8__(value_25, 19) ^ __ROR8__(value_25, 61) ^ (value_25 >> 6)) +
                                            buffer_1[((uint8)j - 5) & 0xF];
                    }
                }
                ++value_15;
                value_10 = value_9;
                value_9 = value_18;
                value_8 = value_7;
                value_16 = value_6;
                value_6 = value_17;
                value_7 = value_23 + value_16;
                value_4 = value_21;
                value_3 = value_23 + (__ROR8__(value_21, 28) ^ __ROR8__(value_21, 34) ^ __ROR8__(value_21, 39)) +
                          (value_21 & (value_20 ^ value_17) ^ value_20 & value_17);
                value_5 = value_20;
            } while (value_15 != 80);
            value_5 = value_20 + value_32;
            value_8 = value_19 + value_30;
            value_29 += value_7;
            value_7 = value_29;
            value_30 += value_19;
            value_32 += value_20;
            value_31 += value_3;
            value_12 = value_18 + value_50;
            value_11 = value_21 + value_53;
            value_1 = value_54 - 128;
            value_9 = value_12;
            value_28 += value_17;
            value_6 = value_28;
            value_4 = value_11;
            value_3 = value_31;
            value_13 = value_22 + value_51;
            value_10 = value_22 + value_51;
            arg_2 = value_52 + 128;
        } while (value_54 - 128 > 0x7F);
        value_26 = value_31;
        value_27 = value_32;
        value_41 = value_31;
        value_42 = value_11;
        value_43 = value_32;
        value_44 = value_28;
        value_45 = value_29;
        value_33 = value_31;
        value_34 = value_11;
        value_35 = value_32;
        value_36 = value_28;
        value_37 = value_29;
        arg_1 = value_49;
        value_46 = value_30;
        value_47 = value_12;
        value_38 = value_30;
        value_39 = value_12;
        value_48 = value_13;
        value_40 = value_13;
    }
    AT(uint32, arg_1, 4) = swap_bytes32(value_26);
    AT(uint8, arg_1, 3) = BYTE4(value_26);
    AT(uint8, arg_1, 2) = BYTE5(value_26);
    AT(uint8, arg_1, 1) = BYTE6(value_26);
    *(uint8 *)arg_1 = HIGH8(value_26);
    AT(uint8, arg_1, 15) = value_11;
    AT(uint8, arg_1, 14) = BYTE1(value_11);
    AT(uint8, arg_1, 13) = BYTE2(value_11);
    AT(uint8, arg_1, 12) = BYTE3(value_11);
    AT(uint8, arg_1, 11) = BYTE4(value_11);
    AT(uint8, arg_1, 10) = BYTE5(value_11);
    AT(uint8, arg_1, 9) = BYTE6(value_11);
    AT(uint8, arg_1, 8) = HIGH8(value_11);
    AT(uint8, arg_1, 23) = value_27;
    AT(uint8, arg_1, 22) = BYTE1(value_27);
    AT(uint8, arg_1, 21) = BYTE2(value_27);
    AT(uint8, arg_1, 20) = BYTE3(value_27);
    AT(uint8, arg_1, 19) = BYTE4(value_27);
    AT(uint8, arg_1, 18) = BYTE5(value_27);
    AT(uint8, arg_1, 17) = BYTE6(value_27);
    AT(uint8, arg_1, 16) = HIGH8(value_27);
    AT(uint64, arg_1, 24) = swap_bytes64(value_36);
    AT(uint64, arg_1, 32) = swap_bytes64(value_37);
    AT(uint64, arg_1, 40) = swap_bytes64(value_38);
    AT(uint64, arg_1, 48) = swap_bytes64(value_39);
    AT(uint64, arg_1, 56) = swap_bytes64(value_40);
    return (uint32)value_1;
}

// Computes the SHA-512 of a buffer.
int64 sha512_hash(uint128 *pointer_1, int64 arg_1, uint64 arg_2) {
    uint64 value_1;
    int128 wide_1, wide_2, wide_3;
    int64 result;
    Vec256 dest, vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9;

    vector_8 = integrity_block_347fcf0;
    vector_9 = integrity_block_347fd10;
    sha512_transform(&vector_8, 2.494423249073726e-266, -4.589818698210075e84);
    value_1 = arg_2 & 0x7F;
    memset(&dest, 0, sizeof(dest));
    memset(&vector_1, 0, sizeof(vector_1));
    memset(&vector_2, 0, sizeof(vector_2));
    memset(&vector_3, 0, sizeof(vector_3));
    memset(&vector_4, 0, sizeof(vector_4));
    memset(&vector_5, 0, sizeof(vector_5));
    memset(&vector_6, 0, sizeof(vector_6));
    memset(&vector_7, 0, sizeof(vector_7));
    if ((arg_2 & 0x7F) != 0)
        memcpy(&dest, (void *)(arg_2 + arg_1 - value_1), arg_2 & 0x7F);
    *((uint8 *)dest.m256_f32 + value_1) = 0x80;
    HIGH8(vector_3.m256_f32[32 * (value_1 >= 0x70) + 5]) = arg_2 >> 61;
    HIGH8(vector_3.m256_f32[32 * (value_1 >= 0x70) + 7]) = 8 * arg_2;
    BYTE2(vector_3.m256_f32[32 * (value_1 >= 0x70) + 7]) = (uint32)arg_2 >> 5;
    BYTE1(vector_3.m256_f32[32 * (value_1 >= 0x70) + 7]) = (uint32)arg_2 >> 13;
    LOW8(vector_3.m256_f32[32 * (value_1 >= 0x70) + 7]) = (uint32)arg_2 >> 21;
    HIGH8(vector_3.m256_f32[32 * (value_1 >= 0x70) + 6]) = arg_2 >> 29;
    BYTE2(vector_3.m256_f32[32 * (value_1 >= 0x70) + 6]) = arg_2 >> 37;
    BYTE1(vector_3.m256_f32[32 * (value_1 >= 0x70) + 6]) = arg_2 >> 45;
    LOW8(vector_3.m256_f32[32 * (value_1 >= 0x70) + 6]) = arg_2 >> 53;
    sha512_transform(&vector_8, 0.0, -4.589818698210075e84);
    wide_1 = *(uint128 *)&vector_8.m256_f32[4];
    wide_3 = *(uint128 *)&vector_9.m256_f32[4];
    wide_2 = *(uint128 *)vector_9.m256_f32;
    result = 0;
    *pointer_1 = *(uint128 *)vector_8.m256_f32;
    pointer_1[1] = wide_1;
    pointer_1[2] = wide_2;
    pointer_1[3] = wide_3;
    return result;
}

// ============================================================================
//  Signature Checks
// ============================================================================

// Multiplies two 16 limb field numbers modulo 2^255-19.
int64 ed25519_field_multiply(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 value_1, value_2, value_3, value_4, value_5, value_6, i, value_7, value_8, result;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11;
    Vec256 vector_12, vector_13, vector_14, vector_15, vector_16, vector_17;
    uint8 buffer_1[56];

    value_1 = 0;
    memset(buffer_1, 0, sizeof(buffer_1));
    memset(&vector_17, 0, sizeof(vector_17));
    memset(&vector_16, 0, sizeof(vector_16));
    memset(&vector_15, 0, sizeof(vector_15));
    memset(&vector_14, 0, sizeof(vector_14));
    memset(&vector_13, 0, sizeof(vector_13));
    memset(&vector_12, 0, sizeof(vector_12));
    vector_1 = *(Vec256 *)arg_3;
    vector_2 = AT(Vec256, arg_3, 32);
    vector_3 = AT(Vec256, arg_3, 64);
    vector_4 = AT(Vec256, arg_3, 96);
    vector_5 = v256_psrlq(*(Vec256 *)arg_3, 32);
    vector_6 = v256_psrlq(vector_2, 32);
    vector_7 = v256_psrlq(vector_3, 32);
    vector_8 = v256_psrlq(vector_4, 32);
    do {
        vector_9.m256i_i64[0] = *(uint64 *)(arg_2 + 8 * value_1);
        vector_9.m256i_i64[1] = vector_9.m256i_i64[0];
        vector_9.m256i_i64[2] = vector_9.m256i_i64[0];
        vector_9.m256i_i64[3] = vector_9.m256i_i64[0];
        vector_10 = v256_psrlq(vector_9, 32);
        *(Vec256 *)((char *)&vector_12 + 8 * value_1) =
            v256_paddq(v256_paddq(v256_pmuludq(vector_9, vector_1),
                                  v256_psllq(v256_paddq(v256_pmuludq(vector_10, vector_1), v256_pmuludq(vector_9, vector_5)), 32)),
                       *(Vec256 *)((char *)&vector_12 + 8 * value_1));
        *(Vec256 *)((char *)&vector_13 + 8 * value_1) =
            v256_paddq(v256_paddq(v256_pmuludq(vector_9, vector_2),
                                  v256_psllq(v256_paddq(v256_pmuludq(vector_10, vector_2), v256_pmuludq(vector_9, vector_6)), 32)),
                       *(Vec256 *)((char *)&vector_13 + 8 * value_1));
        *(Vec256 *)((char *)&vector_14 + 8 * value_1) =
            v256_paddq(v256_paddq(v256_pmuludq(vector_9, vector_3),
                                  v256_psllq(v256_paddq(v256_pmuludq(vector_10, vector_3), v256_pmuludq(vector_9, vector_7)), 32)),
                       *(Vec256 *)((char *)&vector_14 + 8 * value_1));
        *(Vec256 *)((char *)&vector_15 + 8 * value_1) =
            v256_paddq(v256_paddq(v256_pmuludq(vector_9, vector_4),
                                  v256_psllq(v256_paddq(v256_pmuludq(vector_10, vector_4), v256_pmuludq(vector_9, vector_8)), 32)),
                       *(Vec256 *)((char *)&vector_15 + 8 * value_1));
        ++value_1;
    } while (value_1 != 16);
    vector_11.m256i_i64[0] = 38;
    vector_11.m256i_i64[1] = 38;
    vector_11.m256i_i64[2] = 38;
    vector_11.m256i_i64[3] = 38;
    vector_12 = (Vec256)v256_paddq(
        v256_paddq(v256_pmuludq((Vec256)vector_16, vector_11), v256_psllq(v256_pmuludq(v256_psrlq((Vec256)vector_16, 32), vector_11), 32)),
        (Vec256)vector_12);
    vector_13 = (Vec256)v256_paddq(
        v256_paddq(v256_pmuludq((Vec256)vector_17, vector_11), v256_psllq(v256_pmuludq(v256_psrlq((Vec256)vector_17, 32), vector_11), 32)),
        (Vec256)vector_13);
    vector_14 = (Vec256)v256_paddq(v256_paddq(v256_pmuludq(*(Vec256 *)buffer_1, vector_11),
                                              v256_psllq(v256_pmuludq(v256_psrlq(*(Vec256 *)buffer_1, 32), vector_11), 32)),
                                   (Vec256)vector_14);
    *(Vec128 *)vector_15.m256_f32 =
        v_paddq(v_paddq(v_pmuludq(*(Vec128 *)&buffer_1[32], *(Vec128 *)vector_11.m256i_i8),
                        v_psllq(v_pmuludq(v_psrlq(*(Vec128 *)&buffer_1[32], 32), *(Vec128 *)vector_11.m256i_i8), 32)),
                *(Vec128 *)vector_15.m256_f32);
    *(uint64 *)&vector_15.m256_f32[4] += 38LL * *(uint64 *)&buffer_1[48];
    value_2 = 1;
    *(uint128 *)&vector_11.m256i_u64[2] = *(uint128 *)&vector_12.m256_f32[4];
    *(uint128 *)arg_1 = *(uint128 *)vector_12.m256_f32;
    AT(uint128, arg_1, 16) = *(uint128 *)&vector_11.m256i_u64[2];
    *(uint128 *)&vector_11.m256i_u64[2] = *(uint128 *)&vector_13.m256_f32[4];
    value_3 = *(uint64 *)arg_1;
    AT(uint128, arg_1, 32) = *(uint128 *)vector_13.m256_f32;
    AT(uint128, arg_1, 48) = *(uint128 *)&vector_11.m256i_u64[2];
    *(uint128 *)&vector_11.m256i_u64[2] = *(uint128 *)&vector_14.m256_f32[4];
    AT(uint128, arg_1, 64) = *(uint128 *)vector_14.m256_f32;
    AT(uint128, arg_1, 80) = *(uint128 *)&vector_11.m256i_u64[2];
    AT(Vec256, arg_1, 96) = vector_15;
    do {
        value_4 = ((value_3 + 0x10000) >> 16) + *(uint64 *)(arg_1 + 8 * value_2) - 1;
        *(uint64 *)(arg_1 + 8 * value_2) = value_4;
        *(uint64 *)(arg_1 + 8 * value_2++ - 8) = (uint16)value_3;
        value_3 = value_4;
    } while (value_2 != 16);
    value_5 = AT(uint64, arg_1, 120);
    value_6 = ((value_5 + 0x10000) >> 16) + 36 * (((value_5 + 0x10000) >> 16) - 1) - 1 + *(uint64 *)arg_1 + ((value_5 + 0x10000) >> 16) - 1;
    *(uint64 *)arg_1 = value_6;
    AT(uint64, arg_1, 120) = (uint16)value_5;
    for (i = 1; i != 16; ++i) {
        value_7 = ((value_6 + 0x10000) >> 16) + *(uint64 *)(arg_1 + 8 * i) - 1;
        *(uint64 *)(arg_1 + 8 * i) = value_7;
        *(uint64 *)(arg_1 + 8 * i - 8) = (uint16)value_6;
        value_6 = value_7;
    }
    result = AT(uint64, arg_1, 120);
    value_8 = result + 0x10000;
    result = (uint16)result;
    *(uint64 *)arg_1 += (value_8 >> 16) + 36 * ((value_8 >> 16) - 1) - 1 + (value_8 >> 16) - 1;
    AT(uint64, arg_1, 120) = (uint16)result;
    return result;
}

// Reduces a field number fully and writes it as 32 bytes. Careful: this C does not know where the original gets
// rax from; the ELF uses the exact code.
void ed25519_field_pack(Vec256 *pointer_1, uint128 *pointer_2) {
    int64 value_1, value_2, value_3, value_4, i, value_5, value_6, j, value_7, value_8, value_9, value_10, value_11;
    int64 value_12, value_13, value_14, value_15, value_16, value_17, value_18, value_19, value_20, value_21, value_22, value_23, value_24,
        value_25;
    int64 value_26, value_27, value_28, value_29, value_30, value_31, value_32, value_33, value_34, value_35;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_29, wide_30, wide_31, wide_32, wide_33, wide_34, wide_35, wide_36, wide_37, wide_38, wide_39;
    Vec128 vector_1, vector_3, vector_4, vector_5, vector_6, vector_8, vector_9, vector_10, vector_16, vector_17, vector_23, vector_24,
        vector_25, vector_26;
    Vec128 vector_28, vector_29, vector_30, vector_31, vector_33, vector_34;
    Vec256 vector_2, vector_7, vector_11, vector_12, vector_13, vector_14, vector_15, vector_18, vector_19, vector_20, vector_21, vector_22,
        vector_27, vector_32;
    Vec256 vector_35, vector_36, vector_37, vector_38, vector_39, vector_40, vector_41, vector_42, vector_43, vector_44, vector_45;
    Vec256 vector_46, vector_47, vector_48, vector_49;

    wide_1 = pointer_2[1];
    wide_3 = pointer_2[3];
    wide_2 = pointer_2[2];
    wide_5 = pointer_2[5];
    wide_4 = pointer_2[4];
    wide_7 = pointer_2[7];
    wide_6 = pointer_2[6];
    value_1 = 1;
    *(uint128 *)vector_46.m256_f32 = *pointer_2;
    *(uint128 *)&vector_46.m256_f32[4] = wide_1;
    *(uint128 *)vector_49.m256_f32 = wide_6;
    *(uint128 *)&vector_49.m256_f32[4] = wide_7;
    *(uint128 *)vector_48.m256_f32 = wide_4;
    *(uint128 *)&vector_48.m256_f32[4] = wide_5;
    *(uint128 *)vector_47.m256_f32 = wide_2;
    *(uint128 *)&vector_47.m256_f32[4] = wide_3;
    value_2 = *(uint64 *)vector_46.m256_f32;
    do {
        value_3 = ((value_2 + 0x10000) >> 16) + *(uint64 *)&vector_46.m256_f32[2 * value_1] - 1;
        *(uint64 *)&vector_46.m256_f32[2 * value_1] = value_3;
        *(&value_34 + value_1++) = (uint16)value_2;
        value_2 = value_3;
    } while (value_1 != 16);
    value_4 = ((*(uint64 *)&vector_49.m256_f32[6] + 0x10000LL) >> 16) + 36 * (((*(uint64 *)&vector_49.m256_f32[6] + 0x10000LL) >> 16) - 1) -
              1 + *(uint64 *)vector_46.m256_f32 + ((*(uint64 *)&vector_49.m256_f32[6] + 0x10000LL) >> 16) - 1;
    *(uint64 *)vector_46.m256_f32 = value_4;
    *(uint64 *)&vector_49.m256_f32[6] = LOW16(vector_49.m256_f32[6]);
    for (i = 1; i != 16; ++i) {
        value_5 = ((value_4 + 0x10000) >> 16) + *(uint64 *)&vector_46.m256_f32[2 * i] - 1;
        *(uint64 *)&vector_46.m256_f32[2 * i] = value_5;
        *(&value_34 + i) = (uint16)value_4;
        value_4 = value_5;
    }
    value_6 = ((*(uint64 *)&vector_49.m256_f32[6] + 0x10000LL) >> 16) + 36 * (((*(uint64 *)&vector_49.m256_f32[6] + 0x10000LL) >> 16) - 1) -
              1 + *(uint64 *)vector_46.m256_f32 + ((*(uint64 *)&vector_49.m256_f32[6] + 0x10000LL) >> 16) - 1;
    *(uint64 *)vector_46.m256_f32 = value_6;
    *(uint64 *)&vector_49.m256_f32[6] = LOW16(vector_49.m256_f32[6]);
    for (j = 1; j != 16; ++j) {
        value_7 = ((value_6 + 0x10000) >> 16) + *(uint64 *)&vector_46.m256_f32[2 * j] - 1;
        *(uint64 *)&vector_46.m256_f32[2 * j] = value_7;
        *(&value_34 + j) = (uint16)value_6;
        value_6 = value_7;
    }
    *(uint64 *)vector_46.m256_f32 += ((*(uint64 *)&vector_49.m256_f32[6] + 0x10000LL) >> 16) - 1 +
                                     ((*(uint64 *)&vector_49.m256_f32[6] + 0x10000LL) >> 16) +
                                     36 * (((*(uint64 *)&vector_49.m256_f32[6] + 0x10000LL) >> 16) - 1) - 1;
    *(uint64 *)&vector_49.m256_f32[6] = LOW16(vector_49.m256_f32[6]);
    value_8 = *(uint64 *)&vector_46.m256_f32[2] + ((*(uint64 *)vector_46.m256_f32 - 65517LL) << 47 >> 63) - 0xFFFF;
    vector_1 = (Vec128)(uint64)value_8;
    value_9 = *(uint64 *)&vector_46.m256_f32[4] + (value_8 << 47 >> 63) - 0xFFFF;
    *(Vec128 *)vector_2.m256i_i8 = v_punpcklqdq((Vec128)(uint64)(*(uint64 *)vector_46.m256_f32 - 65517LL), vector_1);
    vector_3 = (Vec128)(uint64)value_9;
    value_10 = *(uint64 *)&vector_46.m256_f32[6] + (value_9 << 47 >> 63) - 0xFFFF;
    vector_4 = (Vec128)(uint64)value_10;
    value_11 = *(uint64 *)vector_47.m256_f32 + (value_10 << 47 >> 63) - 0xFFFF;
    vector_5 = (Vec128)(uint64)value_11;
    *(Vec128 *)&vector_2.m256i_u64[2] = v_punpcklqdq(vector_3, vector_4);
    value_12 = *(uint64 *)&vector_47.m256_f32[2] + (value_11 << 47 >> 63) - 0xFFFF;
    vector_6 = (Vec128)(uint64)value_12;
    value_13 = *(uint64 *)&vector_47.m256_f32[4] + (value_12 << 47 >> 63) - 0xFFFF;
    *(Vec128 *)vector_7.m256i_i8 = v_punpcklqdq(vector_5, vector_6);
    vector_8 = (Vec128)(uint64)value_13;
    value_14 = *(uint64 *)&vector_47.m256_f32[6] + (value_13 << 47 >> 63) - 0xFFFF;
    vector_9 = (Vec128)(uint64)value_14;
    value_15 = *(uint64 *)vector_48.m256_f32 + (value_14 << 47 >> 63) - 0xFFFF;
    vector_10 = (Vec128)(uint64)value_15;
    *(Vec128 *)&vector_7.m256i_u64[2] = v_punpcklqdq(vector_8, vector_9);
    value_16 = *(uint64 *)&vector_48.m256_f32[2] + (value_15 << 47 >> 63) - 0xFFFF;
    value_17 = *(uint64 *)&vector_48.m256_f32[4] + (value_16 << 47 >> 63) - 0xFFFF;
    value_18 = *(uint64 *)&vector_48.m256_f32[6] + (value_17 << 47 >> 63) - 0xFFFF;
    value_19 = *(uint64 *)vector_49.m256_f32 + (value_18 << 47 >> 63) - 0xFFFF;
    *(Vec128 *)vector_11.m256i_i8 = v_punpcklqdq(vector_10, (Vec128)(uint64)value_16);
    *(Vec128 *)&vector_11.m256i_u64[2] = v_punpcklqdq((Vec128)(uint64)value_17, (Vec128)(uint64)value_18);
    *(uint128 *)vector_12.m256i_i8 = 0u;
    vector_12.m256i_i64[2] = 0;
    vector_12.m256i_i64[3] = 0;
    value_20 = *(uint64 *)&vector_49.m256_f32[2] + (value_19 << 47 >> 63) - 0xFFFF;
    vector_13 = v256_pblendw(vector_2, vector_12, 238);
    vector_14 = v256_pblendw(vector_7, vector_12, 238);
    vector_15 = v256_pblendw(vector_11, vector_12, 238);
    vector_16 = v_pblendw(v_punpcklqdq((Vec128)(uint64)value_19, (Vec128)(uint64)value_20), (Vec128)0, 238);
    vector_17 = v_punpcklqdq((Vec128)(uint16)(LOW16(vector_49.m256_f32[4]) + (value_20 << 47 >> 63) + 1),
                             (Vec128)((uint64)LOW16(vector_49.m256_f32[6]) +
                                      ((*(uint64 *)&vector_49.m256_f32[4] + (value_20 << 47 >> 63) - 0xFFFF) << 47 >> 63) - 0x7FFF));
    vector_18.m256i_i64[0] =
        (((LOW16(vector_49.m256_f32[6]) +
           ((LOW32(vector_49.m256_f32[4]) +
             ((LOW32(vector_49.m256_f32[2]) +
               ((LOW32(vector_49.m256_f32[0]) +
                 ((LOW32(vector_48.m256_f32[6]) +
                   ((LOW32(vector_48.m256_f32[4]) + ((int)((uint32)value_16 << 15) >> 31) - 0xFFFF) << 15 >> 31) - 0xFFFF)
                      << 15 >>
                  31) -
                 0xFFFF)
                    << 15 >>
                31) -
               0xFFFF)
                  << 15 >>
              31) -
             0xFFFF)
                << 15 >>
            31) -
           0x7FFF) &
          0x10000) != 0) -
        1;
    vector_18.m256i_i64[1] = vector_18.m256i_i64[0];
    vector_18.m256i_i64[2] = vector_18.m256i_i64[0];
    vector_18.m256i_i64[3] = vector_18.m256i_i64[0];
    vector_19 = v256_pandn(vector_18, (Vec256)vector_46);
    vector_20 = v256_pandn(vector_18, (Vec256)vector_47);
    *(uint64 *)&wide_8 = vector_18.m256i_i64[0] & vector_13.m256i_i64[0];
    *((uint64 *)&wide_8 + 1) = vector_18.m256i_i64[0] & vector_13.m256i_i64[1];
    *(uint64 *)&wide_9 = vector_18.m256i_i64[0] & vector_13.m256i_i64[2];
    *((uint64 *)&wide_9 + 1) = vector_18.m256i_i64[0] & vector_13.m256i_i64[3];
    *(uint128 *)vector_13.m256i_i8 = wide_8;
    *(uint128 *)&vector_13.m256i_u64[2] = wide_9;
    *(uint64 *)&wide_10 = wide_8 | vector_19.m256i_i64[0];
    *((uint64 *)&wide_10 + 1) = vector_13.m256i_i64[1] | vector_19.m256i_i64[1];
    *(uint64 *)&wide_11 = wide_9 | vector_19.m256i_i64[2];
    *((uint64 *)&wide_11 + 1) = vector_13.m256i_i64[3] | vector_19.m256i_i64[3];
    *(uint128 *)vector_13.m256i_i8 = wide_10;
    *(uint128 *)&vector_13.m256i_u64[2] = wide_11;
    *(uint64 *)&wide_12 = vector_18.m256i_i64[0] & vector_14.m256i_i64[0];
    *((uint64 *)&wide_12 + 1) = vector_18.m256i_i64[0] & vector_14.m256i_i64[1];
    *(uint64 *)&wide_13 = vector_18.m256i_i64[0] & vector_14.m256i_i64[2];
    *((uint64 *)&wide_13 + 1) = vector_18.m256i_i64[0] & vector_14.m256i_i64[3];
    *(uint128 *)vector_19.m256i_i8 = wide_12;
    *(uint128 *)&vector_19.m256i_u64[2] = wide_13;
    *(uint64 *)&wide_14 = vector_18.m256i_i64[0] & vector_14.m256i_i64[0] | vector_20.m256i_i64[0];
    *((uint64 *)&wide_14 + 1) = vector_19.m256i_i64[1] | vector_20.m256i_i64[1];
    *(uint64 *)&wide_15 = vector_18.m256i_i64[0] & vector_14.m256i_i64[2] | vector_20.m256i_i64[2];
    *((uint64 *)&wide_15 + 1) = vector_19.m256i_i64[3] | vector_20.m256i_i64[3];
    *(uint128 *)vector_19.m256i_i8 = wide_14;
    *(uint128 *)&vector_19.m256i_u64[2] = wide_15;
    *(uint64 *)&wide_16 = vector_15.m256i_i64[0] & vector_18.m256i_i64[0];
    *((uint64 *)&wide_16 + 1) = vector_15.m256i_i64[1] & vector_18.m256i_i64[0];
    *(uint64 *)&wide_17 = vector_15.m256i_i64[2] & vector_18.m256i_i64[0];
    *((uint64 *)&wide_17 + 1) = vector_15.m256i_i64[3] & vector_18.m256i_i64[0];
    *(uint128 *)vector_20.m256i_i8 = wide_16;
    *(uint128 *)&vector_20.m256i_u64[2] = wide_17;
    vector_21 = v256_pandn(vector_18, (Vec256)vector_48);
    vector_22 = v256_pandn(vector_18, (Vec256)vector_49);
    *(uint64 *)&wide_18 = vector_15.m256i_i64[0] & vector_18.m256i_i64[0] | vector_21.m256i_i64[0];
    *((uint64 *)&wide_18 + 1) = vector_20.m256i_i64[1] | vector_21.m256i_i64[1];
    *(uint64 *)&wide_19 = vector_15.m256i_i64[2] & vector_18.m256i_i64[0] | vector_21.m256i_i64[2];
    *((uint64 *)&wide_19 + 1) = vector_20.m256i_i64[3] | vector_21.m256i_i64[3];
    *(uint128 *)vector_20.m256i_i8 = wide_18;
    *(uint128 *)&vector_20.m256i_u64[2] = wide_19;
    *(uint64 *)&wide_20 = vector_16.m128i_i64[0] & vector_18.m256i_i64[0];
    *((uint64 *)&wide_20 + 1) = vector_16.m128i_i64[1] & vector_18.m256i_i64[0];
    *(uint64 *)&wide_21 = vector_17.m128i_i64[0] & vector_18.m256i_i64[0];
    *((uint64 *)&wide_21 + 1) = vector_17.m128i_i64[1] & vector_18.m256i_i64[0];
    *(uint128 *)vector_21.m256i_i8 = wide_20;
    *(uint128 *)&vector_21.m256i_u64[2] = wide_21;
    *(uint64 *)&wide_22 = vector_16.m128i_i64[0] & vector_18.m256i_i64[0] | vector_22.m256i_i64[0];
    *((uint64 *)&wide_22 + 1) = vector_21.m256i_i64[1] | vector_22.m256i_i64[1];
    *(uint64 *)&wide_23 = vector_17.m128i_i64[0] & vector_18.m256i_i64[0] | vector_22.m256i_i64[2];
    *((uint64 *)&wide_23 + 1) = vector_21.m256i_i64[3] | vector_22.m256i_i64[3];
    *(uint128 *)vector_21.m256i_i8 = wide_22;
    *(uint128 *)&vector_21.m256i_u64[2] = wide_23;
    value_21 = *((uint64 *)&wide_10 + 1) + (((int64)wide_10 - 65517) << 47 >> 63) - 0xFFFF;
    value_22 = wide_11 + (value_21 << 47 >> 63) - 0xFFFF;
    value_23 = *((uint64 *)&wide_11 + 1) + (value_22 << 47 >> 63) - 0xFFFF;
    value_24 = wide_14 + (value_23 << 47 >> 63) - 0xFFFF;
    value_25 = *((uint64 *)&wide_14 + 1) + (value_24 << 47 >> 63) - 0xFFFF;
    vector_23 = (Vec128)(uint64)value_25;
    value_26 = wide_15 + (value_25 << 47 >> 63) - 0xFFFF;
    *(Vec128 *)vector_22.m256i_i8 = v_punpcklqdq((Vec128)(uint64)value_24, vector_23);
    vector_24 = (Vec128)(uint64)value_26;
    value_27 = *((uint64 *)&wide_15 + 1) + (value_26 << 47 >> 63) - 0xFFFF;
    vector_25 = (Vec128)(uint64)value_27;
    value_28 = wide_18 + (value_27 << 47 >> 63) - 0xFFFF;
    vector_26 = (Vec128)(uint64)value_28;
    *(Vec128 *)&vector_22.m256i_u64[2] = v_punpcklqdq(vector_24, vector_25);
    vector_27 = v256_pblendw(vector_22, vector_12, 238);
    value_29 = *((uint64 *)&wide_18 + 1) + (value_28 << 47 >> 63) - 0xFFFF;
    vector_28 = (Vec128)(uint64)value_29;
    value_30 = wide_19 + (value_29 << 47 >> 63) - 0xFFFF;
    *(Vec128 *)vector_15.m256i_i8 = v_punpcklqdq(vector_26, vector_28);
    vector_29 = (Vec128)(uint64)value_30;
    value_31 = *((uint64 *)&wide_19 + 1) + (value_30 << 47 >> 63) - 0xFFFF;
    vector_30 = (Vec128)(uint64)value_31;
    value_32 = wide_22 + (value_31 << 47 >> 63) - 0xFFFF;
    vector_31 = (Vec128)(uint64)value_32;
    *(Vec128 *)&vector_15.m256i_u64[2] = v_punpcklqdq(vector_29, vector_30);
    vector_32 = v256_pblendw(vector_15, vector_12, 238);
    value_33 = *((uint64 *)&wide_22 + 1) + (value_32 << 47 >> 63) - 0xFFFF;
    vector_33 = v_pblendw(v_punpcklqdq(vector_31, (Vec128)(uint64)value_33), (Vec128)0, 238);
    vector_34 = v_punpcklqdq(
        (Vec128)(uint16)(wide_23 + (value_33 << 47 >> 63) + 1),
        (Vec128)(uint64)(*((uint64 *)&wide_23 + 1) + (((int64)wide_23 + (value_33 << 47 >> 63) - 0xFFFF) << 47 >> 63) - 0x7FFF));
    vector_35.m256i_i64[0] =
        (((DWORD2(wide_23) + (((int)wide_23 + ((int)((uint32)value_33 << 15) >> 31) - 0xFFFF) << 15 >> 31) - 0x7FFF) & 0x10000) != 0) - 1;
    vector_35.m256i_i64[1] = vector_35.m256i_i64[0];
    vector_35.m256i_i64[2] = vector_35.m256i_i64[0];
    vector_35.m256i_i64[3] = vector_35.m256i_i64[0];
    *(Vec128 *)vector_36.m256i_i8 = v_punpcklqdq((Vec128)(uint64)(wide_10 - 65517), (Vec128)(uint64)value_21);
    *(Vec128 *)&vector_36.m256i_u64[2] = v_punpcklqdq((Vec128)(uint64)value_22, (Vec128)(uint64)value_23);
    vector_37 = v256_pandn(vector_35, vector_13);
    vector_38 = v256_pandn(vector_35, vector_19);
    *(uint64 *)&wide_24 = vector_35.m256i_i64[0] & vector_27.m256i_i64[0];
    *((uint64 *)&wide_24 + 1) = vector_35.m256i_i64[0] & vector_27.m256i_i64[1];
    *(uint64 *)&wide_25 = vector_35.m256i_i64[0] & vector_27.m256i_i64[2];
    *((uint64 *)&wide_25 + 1) = vector_35.m256i_i64[0] & vector_27.m256i_i64[3];
    *(uint128 *)vector_27.m256i_i8 = wide_24;
    *(uint128 *)&vector_27.m256i_u64[2] = wide_25;
    *(uint64 *)&wide_26 = wide_24 | vector_38.m256i_i64[0];
    *((uint64 *)&wide_26 + 1) = vector_27.m256i_i64[1] | vector_38.m256i_i64[1];
    *(uint64 *)&wide_27 = wide_25 | vector_38.m256i_i64[2];
    *((uint64 *)&wide_27 + 1) = vector_27.m256i_i64[3] | vector_38.m256i_i64[3];
    vector_39 = v256_pblendw(vector_36, vector_12, 238);
    *(uint64 *)&wide_28 = vector_35.m256i_i64[0] & vector_39.m256i_i64[0];
    *((uint64 *)&wide_28 + 1) = vector_35.m256i_i64[0] & vector_39.m256i_i64[1];
    *(uint64 *)&wide_29 = vector_35.m256i_i64[0] & vector_39.m256i_i64[2];
    *((uint64 *)&wide_29 + 1) = vector_35.m256i_i64[0] & vector_39.m256i_i64[3];
    *(uint128 *)vector_39.m256i_i8 = wide_28;
    *(uint128 *)&vector_39.m256i_u64[2] = wide_29;
    *(uint64 *)&wide_30 = wide_28 | vector_37.m256i_i64[0];
    *((uint64 *)&wide_30 + 1) = vector_39.m256i_i64[1] | vector_37.m256i_i64[1];
    *(uint64 *)&wide_31 = wide_29 | vector_37.m256i_i64[2];
    *((uint64 *)&wide_31 + 1) = vector_39.m256i_i64[3] | vector_37.m256i_i64[3];
    vector_40 = v256_pandn(vector_35, vector_20);
    *(uint64 *)&wide_32 = vector_32.m256i_i64[0] & vector_35.m256i_i64[0];
    *((uint64 *)&wide_32 + 1) = vector_32.m256i_i64[1] & vector_35.m256i_i64[0];
    *(uint64 *)&wide_33 = vector_32.m256i_i64[2] & vector_35.m256i_i64[0];
    *((uint64 *)&wide_33 + 1) = vector_32.m256i_i64[3] & vector_35.m256i_i64[0];
    *(uint128 *)vector_38.m256i_i8 = wide_32;
    *(uint128 *)&vector_38.m256i_u64[2] = wide_33;
    *(uint64 *)&wide_34 = vector_35.m256i_i64[0] & vector_33.m128i_i64[0];
    *((uint64 *)&wide_34 + 1) = vector_35.m256i_i64[0] & vector_33.m128i_i64[1];
    *(uint64 *)&wide_35 = vector_35.m256i_i64[0] & vector_34.m128i_i64[0];
    *((uint64 *)&wide_35 + 1) = vector_35.m256i_i64[0] & vector_34.m128i_i64[1];
    *(uint128 *)vector_20.m256i_i8 = wide_34;
    *(uint128 *)&vector_20.m256i_u64[2] = wide_35;
    *(uint64 *)&wide_36 = vector_32.m256i_i64[0] & vector_35.m256i_i64[0] | vector_40.m256i_i64[0];
    *((uint64 *)&wide_36 + 1) = vector_38.m256i_i64[1] | vector_40.m256i_i64[1];
    *(uint64 *)&wide_37 = vector_32.m256i_i64[2] & vector_35.m256i_i64[0] | vector_40.m256i_i64[2];
    *((uint64 *)&wide_37 + 1) = vector_38.m256i_i64[3] | vector_40.m256i_i64[3];
    vector_41 = v256_pandn(vector_35, vector_21);
    *(uint64 *)&wide_38 = vector_35.m256i_i64[0] & vector_33.m128i_i64[0] | vector_41.m256i_i64[0];
    *((uint64 *)&wide_38 + 1) = vector_20.m256i_i64[1] | vector_41.m256i_i64[1];
    *(uint64 *)&wide_39 = vector_35.m256i_i64[0] & vector_34.m128i_i64[0] | vector_41.m256i_i64[2];
    *((uint64 *)&wide_39 + 1) = vector_20.m256i_i64[3] | vector_41.m256i_i64[3];
    *(uint128 *)vector_42.m256i_i8 = wide_38;
    *(uint128 *)&vector_42.m256i_u64[2] = wide_39;
    *(uint128 *)vector_43.m256i_i8 = wide_36;
    *(uint128 *)&vector_43.m256i_u64[2] = wide_37;
    *(uint128 *)vector_44.m256i_i8 = wide_26;
    *(uint128 *)&vector_44.m256i_u64[2] = wide_27;
    *(uint128 *)vector_45.m256i_i8 = wide_30;
    *(uint128 *)&vector_45.m256i_u64[2] = wide_31;
    *pointer_1 = v256_permq(
        v256_packusdw(v256_permq(v256_packusdw(v256_pblendw(vector_12, vector_45, 17), v256_pblendw(vector_12, vector_44, 17)), 216),
                      v256_permq(v256_packusdw(v256_pblendw(vector_12, vector_43, 17), v256_pblendw(vector_12, vector_42, 17)), 216)),
        216);
}

// Inverts the Z coordinate and encodes a curve point in 32 bytes.
char ed25519_pack_point(void *pointer_1, int64 arg_1) {
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8;
    int value_1;
    char result;
    Vec256 vector_1, vector_2, vector_3, vector_4;
    uint8 buffer_1[128];
    uint8 buffer_2[128];
    uint8 buffer_3[80];

    wide_2 = AT(uint128, arg_1, 272);
    wide_1 = AT(uint128, arg_1, 256);
    wide_4 = AT(uint128, arg_1, 304);
    wide_3 = AT(uint128, arg_1, 288);
    wide_6 = AT(uint128, arg_1, 336);
    wide_5 = AT(uint128, arg_1, 320);
    wide_8 = AT(uint128, arg_1, 368);
    wide_7 = AT(uint128, arg_1, 352);
    value_1 = 253;
    *(uint128 *)vector_1.m256_f32 = wide_1;
    *(uint128 *)&vector_1.m256_f32[4] = wide_2;
    *(uint128 *)vector_2.m256_f32 = wide_3;
    *(uint128 *)&vector_2.m256_f32[4] = wide_4;
    *(uint128 *)vector_3.m256_f32 = wide_5;
    *(uint128 *)&vector_3.m256_f32[4] = wide_6;
    *(uint128 *)vector_4.m256_f32 = wide_7;
    *(uint128 *)&vector_4.m256_f32[4] = wide_8;
    do {
        ed25519_field_multiply(&vector_1, &vector_1, &vector_1);
        if (value_1 != 2 && value_1 != 4)
            ed25519_field_multiply(&vector_1, &vector_1, arg_1 + 256);
    } while (value_1-- != 0);
    ed25519_field_multiply(buffer_1, arg_1, &vector_1);
    ed25519_field_multiply(buffer_2, arg_1 + 128, &vector_1);
    ((void (*)())ed25519_field_pack)(pointer_1, buffer_2, *(double *)&wide_1, *(double *)&wide_3, *(double *)&wide_5, *(double *)&wide_7);
    ((void (*)())ed25519_field_pack)(buffer_3, buffer_1, *(double *)&wide_1, *(double *)&wide_3, *(double *)&wide_5, *(double *)&wide_7);
    result = buffer_3[0] << 7;
    *((uint8 *)pointer_1 + 31) ^= buffer_3[0] << 7;
    return result;
}

// Reduces a long number modulo the curve order into 32 bytes.
int64 ed25519_reduce_scalar(void *pointer_1, int64 arg_1) {
    int64 value_1, value_3, value_4, value_5, value_6, value_7, i, value_8, value_9, result, value_10, value_11, value_12;
    uint64 value_2;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8;

    value_1 = arg_1 + 248;
    value_2 = 63;
    value_3 = 51;
    do {
        value_4 = 0;
        value_5 = 0;
        do {
            value_6 = value_5 - 16LL * *(uint64 *)((char *)&integrity_data_347fe30 + value_4) * *(uint64 *)(arg_1 + 8 * value_2) +
                      AT(uint64, value_1, value_4);
            value_5 = (value_6 + 128) >> 8;
            AT(uint64, value_1, value_4) = value_6 - ((value_6 + 128) & 0xFFFFFFFFFFFFFF00LL);
            value_4 += 8;
        } while (value_4 != 160);
        *(uint64 *)(arg_1 + 8 * value_3) += value_5;
        *(uint64 *)(arg_1 + 8 * value_2) = 0;
        --value_3;
        value_1 -= 8;
    } while (value_2-- > 0x20);
    value_7 = 0;
    for (i = 0; i != 256; i += 8) {
        value_8 = AT(uint64, arg_1, i) + value_7 - *(uint64 *)((char *)&integrity_data_347fe30 + i) * (AT(int64, arg_1, 248) >> 4);
        value_9 = (uint8)value_8;
        value_7 = value_8 >> 8;
        AT(uint64, arg_1, i) = value_9;
    }
    vector_1.m256i_i64[0] = 0xFFFFFFFFLL;
    vector_1.m256i_i64[1] = 0xFFFFFFFFLL;
    vector_1.m256i_i64[2] = 0xFFFFFFFFLL;
    vector_1.m256i_i64[3] = 0xFFFFFFFFLL;
    vector_2.m256i_i64[0] = value_7;
    vector_2.m256i_i64[1] = value_7;
    vector_2.m256i_i64[2] = value_7;
    vector_2.m256i_i64[3] = value_7;
    vector_3 = v256_pmuludq(vector_2, vector_1);
    vector_4 = v256_psrlq(vector_2, 32);
    vector_5 = v256_paddq(v256_paddq(v256_pmuludq(vector_2, (Vec256)integrity_block_aed160),
                                     v256_psllq(v256_paddq(vector_3, v256_pmuludq(vector_4, (Vec256)integrity_block_aed160)), 32)),
                          *(Vec256 *)arg_1);
    vector_6 = v256_paddq(v256_paddq(v256_pmuludq(vector_2, (Vec256)integrity_block_ae8220),
                                     v256_psllq(v256_paddq(vector_3, v256_pmuludq(vector_4, (Vec256)integrity_block_ae8220)), 32)),
                          AT(Vec256, arg_1, 32));
    vector_7 = v256_paddq(v256_paddq(v256_pmuludq(vector_2, (Vec256)integrity_block_aea000),
                                     v256_psllq(v256_paddq(vector_3, v256_pmuludq(vector_4, (Vec256)integrity_block_aea000)), 32)),
                          AT(Vec256, arg_1, 64));
    vector_8 = v256_paddq(v256_paddq(v256_pmuludq(vector_2, (Vec256)integrity_block_ae8ac0),
                                     v256_psllq(v256_paddq(vector_3, v256_pmuludq(vector_4, (Vec256)integrity_block_ae8ac0)), 32)),
                          AT(Vec256, arg_1, 96));
    *(Vec256 *)arg_1 = vector_5;
    AT(Vec256, arg_1, 32) = vector_6;
    AT(Vec256, arg_1, 64) = vector_7;
    AT(Vec256, arg_1, 96) = vector_8;
    AT(Vec256, arg_1, 224) = v256_paddq(v256_paddq(v256_pmuludq(vector_2, (Vec256)integrity_block_ae84a0),
                                                   v256_psllq(v256_paddq(v256_pmuludq(vector_2, (Vec256)integrity_block_aea500),
                                                                         v256_pmuludq(vector_4, (Vec256)integrity_block_ae84a0)),
                                                              32)),
                                        AT(Vec256, arg_1, 224));
    if (arg_1 >= (uint64)pointer_1 + 32 || (uint64)pointer_1 >= arg_1 + 264) {
        value_11 = *(uint64 *)arg_1;
        value_12 = 0;
        result = *(uint64 *)arg_1;
        do {
            result = *(uint64 *)(arg_1 + 8 * value_12 + 8) + (result >> 8);
            *(uint64 *)(arg_1 + 8 * value_12 + 8) = result;
            *((uint8 *)pointer_1 + value_12++) = value_11;
            LOW8(value_11) = result;
        } while (value_12 != 32);
    } else {
        for (result = 0; result != 32; ++result) {
            value_10 = *(uint64 *)(arg_1 + 8 * result);
            *(uint64 *)(arg_1 + 8 * result + 8) += value_10 >> 8;
            *((uint8 *)pointer_1 + result) = value_10;
        }
    }
    return result;
}

// Verifies an Ed25519 signed message with a public key and returns the message.
int64 ed25519_open_signed_message(uint8 *s, uint64 *pointer_1, uint64 *pointer_2, uint64 arg_1, int64 arg_2) {
    int64 result, value_7, value_11, value_12, value_13, value_15, value_16, value_17, value_18, value_20;
    uint128 wide_1, wide_9;
    int value_1;
    double amount_1, amount_2, amount_3, amount_4, amount_5, amount_6, amount_7;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_12;
    Vec256 vector_7, vector_8, vector_9, vector_10, vector_11, vector_13, vector_14, vector_15, vector_16, vector_17, vector_18, vector_19,
        vector_20, vector_21;
    Vec256 vector_22, vector_23, vector_24, vector_25, vector_26, vector_27, vector_28;
    uint64 value_2, value_3, value_4, value_5, value_6, value_8, value_9, value_10, value_14, value_19;
    int128 wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_10, wide_11, wide_12, wide_13, wide_14, wide_15, wide_16;
    int128 wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23;
    uint8 *pointer_3;
    uint64 *pointer_4;
    uint8 buffer_1[128];
    uint8 buffer_2[128];
    uint8 buffer_3[128];
    uint64 buffer_4[16];
    uint64 buffer_5[16];
    Vec256 buffer_6[4];
    uint8 buffer_7[128];
    Vec256 buffer_8[4];
    uint8 buffer_9[76];
    uint64 *pointer_5;

    result = 0xFFFFFFFFLL;
    *pointer_1 = -1;
    if (arg_1 >= 0x40) {
        value_11 = 1;
        pointer_5 = pointer_1;
        value_19 = arg_1;
        value_18 = arg_2;
        wide_21 = 0u;
        value_12 = 0;
        wide_17 = 0u;
        wide_18 = 0u;
        wide_19 = 0u;
        wide_20 = 0u;
        wide_22 = 0u;
        wide_23 = 0u;
        buffer_6[0] = v256_pmovzxwq(*(Vec128 *)arg_2);
        buffer_6[1] = v256_pmovzxwq(AT(Vec128, arg_2, 8));
        buffer_6[2] = v256_pmovzxwq(AT(Vec128, arg_2, 16));
        wide_1 = AT(uint64, arg_2, 24) & (uint128)integrity_block_ab5f60;
        LOW16(value_20) = AT(uint16, arg_2, 30);
        buffer_6[3] = v256_pmovzxwq((Vec128)wide_1);
        ed25519_field_multiply(buffer_5, buffer_6, buffer_6);
        ed25519_field_multiply(buffer_4, buffer_5, &integrity_data_347ff30);
        --buffer_5[0];
        ++buffer_4[0];
        ed25519_field_multiply(buffer_1, buffer_4, buffer_4);
        ed25519_field_multiply(buffer_2, buffer_1, buffer_1);
        ed25519_field_multiply(buffer_3, buffer_2, buffer_1);
        ed25519_field_multiply(&vector_13, buffer_3, buffer_5);
        ed25519_field_multiply(&vector_13, &vector_13, buffer_4);
        value_1 = 251;
        vector_24 = vector_16;
        vector_23 = vector_15;
        vector_22 = vector_14;
        vector_21 = vector_13;
        do {
            ed25519_field_multiply(&vector_21, &vector_21, &vector_21);
            if (value_1 != 2)
                ed25519_field_multiply(&vector_21, &vector_21, &vector_13);
            --value_1;
        } while (value_1);
        amount_1 = *(double *)vector_21.m256i_i64;
        amount_2 = *(double *)vector_22.m256i_i64;
        amount_3 = *(double *)vector_23.m256i_i64;
        amount_4 = *(double *)vector_24.m256i_i64;
        vector_16 = vector_24;
        vector_15 = vector_23;
        vector_14 = vector_22;
        vector_13 = vector_21;
        ed25519_field_multiply(&vector_13, &vector_13, buffer_5);
        ed25519_field_multiply(&vector_13, &vector_13, buffer_4);
        ed25519_field_multiply(&vector_13, &vector_13, buffer_4);
        ed25519_field_multiply(&vector_17, &vector_13, buffer_4);
        ed25519_field_multiply(buffer_9, &vector_17, &vector_17);
        ed25519_field_multiply(buffer_9, buffer_9, buffer_4);
        ((void (*)())ed25519_field_pack)(&vector_21, buffer_9, amount_1, amount_2, amount_3, amount_4);
        ((void (*)())ed25519_field_pack)(&value_14, buffer_5, amount_1, amount_2, amount_3, amount_4);
        vector_1 = (Vec128)(vector_21.m256i_i64[3] ^ value_17 | vector_21.m256i_i64[2] ^ value_16 | vector_21.m256i_i64[1] ^ value_15 |
                            vector_21.m256i_i64[0] ^ value_14);
        vector_2 = (Vec128)(*(uint128 *)&vector_1 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_1, 85)));
        vector_3 = (Vec128)(*(uint128 *)&vector_2 | *(uint128 *)&PUT_DOWN(v_psrld(vector_2, 16)));
        *(uint64 *)&amount_5 = v_psrlw(vector_3, 8).m128i_u64[0];
        *(uint64 *)&amount_6 = vector_3.m128i_i64[0] | *(uint64 *)&amount_5;
        if ((((uint8)(vector_3.m128i_i8[0] | LOW8(amount_5)) - 1) & 0x100) == 0)
            ed25519_field_multiply(&vector_17, &vector_17, &integrity_data_347ffb0);
        ed25519_field_multiply(buffer_9, &vector_17, &vector_17);
        ed25519_field_multiply(buffer_9, buffer_9, buffer_4);
        ((void (*)())ed25519_field_pack)(&vector_21, buffer_9, amount_6, amount_5, amount_3, amount_4);
        ((void (*)())ed25519_field_pack)(&value_14, buffer_5, amount_6, amount_5, amount_3, amount_4);
        vector_4 = (Vec128)(vector_21.m256i_i64[3] ^ value_17 | vector_21.m256i_i64[2] ^ value_16 | vector_21.m256i_i64[1] ^ value_15 |
                            vector_21.m256i_i64[0] ^ value_14);
        vector_5 = (Vec128)(*(uint128 *)&vector_4 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_4, 85)));
        vector_6 = (Vec128)(*(uint128 *)&vector_5 | *(uint128 *)&PUT_DOWN(v_psrld(vector_5, 16)));
        *(uint64 *)&amount_7 = v_psrlw(vector_6, 8).m128i_u64[0];
        if ((((uint8)(vector_6.m128i_i8[0] | LOW8(amount_7)) - 1) & 0x100) == 0)
            return 0xFFFFFFFFLL;
        ((void (*)())ed25519_field_pack)(&vector_21, &vector_17, AS_DOUBLE(vector_6.m128i_i64[0] | *(uint64 *)&amount_7), amount_7,
                                         amount_3, amount_4);
        if ((vector_21.m256i_i8[0] & 1) == (uint16)value_20 >> 15) {
            *(uint128 *)vector_7.m256i_i8 = 0u;
            vector_7.m256i_i64[2] = 0;
            vector_7.m256i_i64[3] = 0;
            vector_17 = v256_psubq(vector_7, vector_17);
            vector_18 = v256_psubq(vector_7, vector_18);
            vector_19 = v256_psubq(vector_7, vector_19);
            vector_20 = v256_psubq(vector_7, vector_20);
        }
        ed25519_field_multiply(&value_13, &vector_17, buffer_6);
        value_20 = s - (uint8 *)pointer_2;
        if ((uint64)(s - (uint8 *)pointer_2) < 0x80) {
            value_2 = value_19;
            pointer_3 = (uint8 *)value_18;
            value_3 = 0;
            goto LABEL_22;
        }
        value_2 = value_19;
        pointer_3 = (uint8 *)value_18;
        if (value_19 >= 0x80) {
            value_4 = 0;
            value_3 = value_19 & 0xFFFFFFFFFFFFFF80LL;
            do {
                wide_2 = *(uint128 *)&pointer_2[value_4 / 8 + 2];
                wide_4 = *(uint128 *)&pointer_2[value_4 / 8 + 6];
                wide_3 = *(uint128 *)&pointer_2[value_4 / 8 + 4];
                wide_6 = *(uint128 *)&pointer_2[value_4 / 8 + 10];
                wide_5 = *(uint128 *)&pointer_2[value_4 / 8 + 8];
                wide_8 = *(uint128 *)&pointer_2[value_4 / 8 + 14];
                wide_7 = *(uint128 *)&pointer_2[value_4 / 8 + 12];
                *(uint128 *)&s[value_4] = *(uint128 *)&pointer_2[value_4 / 8];
                *(uint128 *)&s[value_4 + 16] = wide_2;
                *(uint128 *)&s[value_4 + 32] = wide_3;
                *(uint128 *)&s[value_4 + 48] = wide_4;
                *(uint128 *)&s[value_4 + 64] = wide_5;
                *(uint128 *)&s[value_4 + 80] = wide_6;
                *(uint128 *)&s[value_4 + 96] = wide_7;
                *(uint128 *)&s[value_4 + 112] = wide_8;
                value_4 += 128LL;
            } while (value_3 != value_4);
            if (value_2 == value_3)
                goto LABEL_24;
            if ((value_2 & 0x78) == 0) {
                do {
                LABEL_22:
                    s[value_3] = *((uint8 *)pointer_2 + value_3);
                    ++value_3;
                LABEL_23:;
                } while (value_2 != value_3);
            LABEL_24:
                s[32] = *pointer_3;
                s[33] = pointer_3[1];
                s[34] = pointer_3[2];
                s[35] = pointer_3[3];
                s[36] = pointer_3[4];
                s[37] = pointer_3[5];
                s[38] = pointer_3[6];
                s[39] = pointer_3[7];
                s[40] = pointer_3[8];
                s[41] = pointer_3[9];
                s[42] = pointer_3[10];
                s[43] = pointer_3[11];
                s[44] = pointer_3[12];
                s[45] = pointer_3[13];
                s[46] = pointer_3[14];
                s[47] = pointer_3[15];
                s[48] = pointer_3[16];
                s[49] = pointer_3[17];
                s[50] = pointer_3[18];
                s[51] = pointer_3[19];
                s[52] = pointer_3[20];
                s[53] = pointer_3[21];
                s[54] = pointer_3[22];
                s[55] = pointer_3[23];
                s[56] = pointer_3[24];
                s[57] = pointer_3[25];
                s[58] = pointer_3[26];
                s[59] = pointer_3[27];
                s[60] = pointer_3[28];
                s[61] = pointer_3[29];
                s[62] = pointer_3[30];
                s[63] = pointer_3[31];
                sha512_hash(buffer_9, s, value_2);
                vector_21 = v256_pmovzxbq(*(Vec128 *)buffer_9);
                vector_22 = v256_pmovzxbq(*(Vec128 *)&buffer_9[4]);
                vector_23 = v256_pmovzxbq(*(Vec128 *)&buffer_9[8]);
                vector_24 = v256_pmovzxbq(*(Vec128 *)&buffer_9[12]);
                vector_8 = v256_pmovzxbq(*(Vec128 *)&buffer_9[44]);
                vector_25 = v256_pmovzxbq(*(Vec128 *)&buffer_9[16]);
                vector_26 = v256_pmovzxbq(*(Vec128 *)&buffer_9[20]);
                vector_27 = v256_pmovzxbq(*(Vec128 *)&buffer_9[24]);
                vector_28 = v256_pmovzxbq(*(Vec128 *)&buffer_9[28]);
                *(Vec256 *)buffer_7 = v256_pmovzxbq(*(Vec128 *)&buffer_9[32]);
                *(Vec256 *)&buffer_7[32] = v256_pmovzxbq(*(Vec128 *)&buffer_9[36]);
                *(Vec256 *)&buffer_7[64] = v256_pmovzxbq(*(Vec128 *)&buffer_9[40]);
                vector_9 = v256_pmovzxbq(*(Vec128 *)&buffer_9[52]);
                vector_10 = v256_pmovzxbq(*(Vec128 *)&buffer_9[56]);
                *(Vec256 *)&buffer_7[96] = vector_8;
                buffer_8[0] = v256_pmovzxbq(*(Vec128 *)&buffer_9[48]);
                vector_11.m256i_i64[2] = 0;
                vector_11.m256i_i64[3] = 0;
                buffer_8[1] = vector_9;
                buffer_8[2] = vector_10;
                buffer_8[3] = v256_pmovzxbq(*(Vec128 *)&buffer_9[60]);
                *(uint128 *)buffer_9 = 0u;
                *(uint128 *)&buffer_9[16] = *(uint128 *)&vector_11.m256i_u64[2];
                *(uint128 *)&buffer_9[32] = 0u;
                *(uint128 *)&buffer_9[48] = *(uint128 *)&vector_11.m256i_u64[2];
                ed25519_reduce_scalar(buffer_9, &vector_21);
                ed25519_scalar_multiply(&vector_13, &vector_17, buffer_9);
                vector_21 = (Vec256)integrity_block_aeb840;
                vector_22 = (Vec256)integrity_block_aea520;
                vector_23 = (Vec256)integrity_block_aeb4a0;
                vector_24 = (Vec256)integrity_block_aec880;
                vector_25 = (Vec256)integrity_block_ae9c60;
                vector_11.m256i_i64[0] = 26214;
                vector_11.m256i_i64[1] = 26214;
                vector_11.m256i_i64[2] = 26214;
                vector_11.m256i_i64[3] = 26214;
                vector_26 = vector_11;
                vector_27 = vector_11;
                vector_28 = vector_11;
                vector_11.m256i_i64[2] = 0;
                vector_11.m256i_i64[3] = 0;
                *(uint64 *)buffer_7 = 1;
                *(uint128 *)&buffer_7[72] = 0u;
                *(uint128 *)&buffer_7[88] = *(uint128 *)&vector_11.m256i_u64[2];
                *(uint128 *)&buffer_7[8] = 0u;
                *(uint128 *)&buffer_7[24] = *(uint128 *)&vector_11.m256i_u64[2];
                *(uint128 *)&buffer_7[40] = 0u;
                *(uint128 *)&buffer_7[56] = *(uint128 *)&vector_11.m256i_u64[2];
                *(uint128 *)&buffer_7[96] = 0u;
                *(uint128 *)&buffer_7[112] = *(uint128 *)&vector_11.m256i_u64[2];
                ed25519_field_multiply(buffer_8, &integrity_data_347fd30, &integrity_data_347fdb0);
                ed25519_scalar_multiply(&vector_17, &vector_21, (int64)(pointer_2 + 4));
                ((int64 (*)())ed25519_point_add)(&vector_13, &vector_17, 0.0, *(double *)vector_9.m256i_i64, *(double *)vector_10.m256i_i64,
                                                 *(double *)vector_8.m256i_i64);
                ed25519_pack_point(&vector_21, &vector_13);
                value_6 = value_19 - 64;
                value_7 = pointer_2[3] ^ vector_21.m256i_i64[3] | pointer_2[2] ^ vector_21.m256i_i64[2] |
                          pointer_2[1] ^ vector_21.m256i_i64[1] | *pointer_2 ^ vector_21.m256i_i64[0];
                wide_9 = (uint64)value_7 | *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(uint64)value_7, 85));
                vector_12 = (Vec128)(wide_9 | *(uint128 *)&PUT_DOWN(v_psrld((Vec128)wide_9, 16)));
                if ((((uint8)(vector_12.m128i_i8[0] | v_psrlw(vector_12, 8).m128i_u8[0]) - 1) & 0x100) == 0) {
                    if (value_19 != 64)
                        memset(s, 0, value_6);
                    return 0xFFFFFFFFLL;
                }
                pointer_4 = pointer_5;
                if (value_19 == 64)
                    goto LABEL_43;
                if (value_6 < 8 || (uint64)(value_20 - 64) < 0x80) {
                    value_8 = 0;
                    goto LABEL_41;
                }
                if (value_6 >= 0x80) {
                    value_9 = 0;
                    value_8 = value_6 & 0xFFFFFFFFFFFFFF80LL;
                    do {
                        wide_10 = *(uint128 *)&pointer_2[value_9 / 8 + 10];
                        wide_12 = *(uint128 *)&pointer_2[value_9 / 8 + 14];
                        wide_11 = *(uint128 *)&pointer_2[value_9 / 8 + 12];
                        wide_14 = *(uint128 *)&pointer_2[value_9 / 8 + 18];
                        wide_13 = *(uint128 *)&pointer_2[value_9 / 8 + 16];
                        wide_16 = *(uint128 *)&pointer_2[value_9 / 8 + 22];
                        wide_15 = *(uint128 *)&pointer_2[value_9 / 8 + 20];
                        *(uint128 *)&s[value_9] = *(uint128 *)&pointer_2[value_9 / 8 + 8];
                        *(uint128 *)&s[value_9 + 16] = wide_10;
                        *(uint128 *)&s[value_9 + 32] = wide_11;
                        *(uint128 *)&s[value_9 + 48] = wide_12;
                        *(uint128 *)&s[value_9 + 64] = wide_13;
                        *(uint128 *)&s[value_9 + 80] = wide_14;
                        *(uint128 *)&s[value_9 + 96] = wide_15;
                        *(uint128 *)&s[value_9 + 112] = wide_16;
                        value_9 += 128LL;
                    } while (value_8 != value_9);
                    if (value_6 == value_8) {
                    LABEL_43:
                        *pointer_4 = value_6;
                        return 0;
                    }
                    if ((value_6 & 0x78) == 0) {
                        do {
                        LABEL_41:
                            s[value_8] = *((uint8 *)pointer_2 + value_8 + 64);
                            ++value_8;
                        LABEL_42:;
                        } while (value_6 != value_8);
                        goto LABEL_43;
                    }
                } else {
                    value_8 = 0;
                }
                value_10 = value_8;
                value_8 = value_6 & 0xFFFFFFFFFFFFFFF8LL;
                do {
                    *(uint64 *)&s[value_10] = *(uint64 *)((char *)pointer_2 + value_10 + 64);
                    value_10 += 8LL;
                } while (value_8 != value_10);
                goto LABEL_42;
            }
        } else {
            value_3 = 0;
        }
        value_5 = value_3;
        value_3 = value_2 & 0xFFFFFFFFFFFFFFF8LL;
        do {
            *(uint64 *)&s[value_5] = *(uint64 *)((char *)pointer_2 + value_5);
            value_5 += 8LL;
        } while (value_3 != value_5);
        goto LABEL_23;
    }
    return result;
}

// Multiplies a curve point by a 256 bit scalar. Careful: this C does not know where the original gets xmm4_8,
// xmm5_8 from; the ELF uses the exact code.
int64 ed25519_scalar_multiply(uint64 arg_1, uint64 arg_2, int64 arg_3) {
    uint128 wide_1, wide_3, wide_20, wide_21, wide_22, wide_40, wide_41, wide_46, wide_58, wide_59, wide_60, wide_78, wide_79, wide_96;
    uint128 wide_97, wide_98, wide_116, wide_117, wide_134, wide_135, wide_136, wide_154, wide_155, wide_172, wide_173, wide_174, wide_192,
        wide_193;
    uint128 wide_198, wide_210, wide_211, wide_212, wide_230, wide_231, wide_248, wide_249, wide_250, wide_268, wide_269, wide_286,
        wide_287, wide_288;
    uint128 wide_306, wide_307;
    double amount_1, amount_2, amount_3, amount_4, amount_5, amount_6;
    int128 wide_2, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14, wide_15, wide_16;
    int128 wide_17, wide_18, wide_19, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28, wide_29, wide_30, wide_31, wide_32, wide_33;
    int128 wide_34, wide_35, wide_36, wide_37, wide_38, wide_39, wide_42, wide_43, wide_44, wide_45, wide_47, wide_48, wide_49, wide_50;
    int128 wide_51, wide_52, wide_53, wide_54, wide_55, wide_56, wide_57, wide_61, wide_62, wide_63, wide_64, wide_65, wide_66, wide_67;
    int128 wide_68, wide_69, wide_70, wide_71, wide_72, wide_73, wide_74, wide_75, wide_76, wide_77, wide_80, wide_81, wide_82, wide_83;
    int128 wide_84, wide_85, wide_86, wide_87, wide_88, wide_89, wide_90, wide_91, wide_92, wide_93, wide_94, wide_95, wide_99, wide_100;
    int128 wide_101, wide_102, wide_103, wide_104, wide_105, wide_106, wide_107, wide_108, wide_109, wide_110, wide_111, wide_112, wide_113,
        wide_114;
    int128 wide_115, wide_118, wide_119, wide_120, wide_121, wide_122, wide_123, wide_124, wide_125, wide_126, wide_127, wide_128, wide_129,
        wide_130;
    int128 wide_131, wide_132, wide_133, wide_137, wide_138, wide_139, wide_140, wide_141, wide_142, wide_143, wide_144, wide_145, wide_146,
        wide_147;
    int128 wide_148, wide_149, wide_150, wide_151, wide_152, wide_153, wide_156, wide_157, wide_158, wide_159, wide_160, wide_161, wide_162,
        wide_163;
    int128 wide_164, wide_165, wide_166, wide_167, wide_168, wide_169, wide_170, wide_171, wide_175, wide_176, wide_177, wide_178, wide_179,
        wide_180;
    int128 wide_181, wide_182, wide_183, wide_184, wide_185, wide_186, wide_187, wide_188, wide_189, wide_190, wide_191, wide_194, wide_195,
        wide_196;
    int128 wide_197, wide_199, wide_200, wide_201, wide_202, wide_203, wide_204, wide_205, wide_206, wide_207, wide_208, wide_209, wide_213,
        wide_214;
    int128 wide_215, wide_216, wide_217, wide_218, wide_219, wide_220, wide_221, wide_222, wide_223, wide_224, wide_225, wide_226, wide_227,
        wide_228;
    int128 wide_229, wide_232, wide_233, wide_234, wide_235, wide_236, wide_237, wide_238, wide_239, wide_240, wide_241, wide_242, wide_243,
        wide_244;
    int128 wide_245, wide_246, wide_247, wide_251, wide_252, wide_253, wide_254, wide_255, wide_256, wide_257, wide_258, wide_259, wide_260,
        wide_261;
    int128 wide_262, wide_263, wide_264, wide_265, wide_266, wide_267, wide_270, wide_271, wide_272, wide_273, wide_274, wide_275, wide_276,
        wide_277;
    int128 wide_278, wide_279, wide_280, wide_281, wide_282, wide_283, wide_284, wide_285, wide_289, wide_290, wide_291, wide_292, wide_293,
        wide_294;
    int128 wide_295, wide_296, wide_297, wide_298, wide_299, wide_300, wide_301, wide_302, wide_303, wide_304, wide_305;
    uint64 value_1, value_2, value_3, value_4, value_5, value_6;
    bool value_7, value_8, value_28, value_29, value_30, value_31;
    uint32 value_9, value_27;
    int value_10;
    int64 i, value_11, value_12, j, value_13, value_14, k, value_15, value_16, m, value_17, value_18, result, value_19;
    int64 value_20, value_21, value_22, value_23, value_24, value_25, value_26;

    // Never set in the original either: leftovers of the registers.
    amount_4 = 0;
    amount_5 = 0;
    value_1 = arg_1 + 128;
    *(uint64 *)&wide_3 = 0;
    value_2 = arg_2 + 128;
    value_3 = arg_2 + 256;
    AT(uint128, arg_1, 96) = 0u;
    AT(uint128, arg_1, 112) = 0u;
    AT(uint128, arg_1, 64) = 0u;
    AT(uint128, arg_1, 80) = 0u;
    AT(uint128, arg_1, 32) = 0u;
    AT(uint128, arg_1, 48) = 0u;
    *(uint128 *)arg_1 = 0u;
    AT(uint128, arg_1, 16) = 0u;
    AT(uint64, arg_1, 128) = 1;
    value_4 = arg_1 + 256;
    value_5 = arg_2 + 384;
    value_6 = arg_1 + 384;
    AT(uint128, arg_1, 200) = 0u;
    AT(uint128, arg_1, 216) = 0u;
    AT(uint128, arg_1, 136) = 0u;
    AT(uint128, arg_1, 152) = 0u;
    AT(uint128, arg_1, 168) = 0u;
    AT(uint128, arg_1, 184) = 0u;
    AT(uint128, arg_1, 224) = 0u;
    AT(uint128, arg_1, 240) = 0u;
    AT(uint64, arg_1, 256) = 1;
    AT(uint128, arg_1, 456) = 0u;
    AT(uint128, arg_1, 472) = 0u;
    AT(uint128, arg_1, 264) = 0u;
    AT(uint128, arg_1, 280) = 0u;
    AT(uint128, arg_1, 296) = 0u;
    AT(uint128, arg_1, 312) = 0u;
    AT(uint128, arg_1, 328) = 0u;
    AT(uint128, arg_1, 344) = 0u;
    AT(uint128, arg_1, 360) = 0u;
    AT(uint128, arg_1, 376) = 0u;
    AT(uint128, arg_1, 392) = 0u;
    AT(uint128, arg_1, 408) = 0u;
    AT(uint128, arg_1, 424) = 0u;
    AT(uint128, arg_1, 440) = 0u;
    AT(uint128, arg_1, 480) = 0u;
    AT(uint128, arg_1, 496) = 0u;
    value_7 = arg_1 < arg_2 + 128 && arg_2 < value_1;
    value_28 = value_7;
    value_8 = value_1 < arg_2 + 256 && arg_2 + 128 < value_4;
    value_31 = value_8;
    value_9 = 255;
    value_29 = value_4 < arg_2 + 384 && arg_2 + 256 < arg_1 + 384;
    value_30 = arg_1 + 384 < arg_2 + 512 && arg_2 + 384 < arg_1 + 512;
    do {
        value_27 = value_9;
        value_10 = *(uint8 *)(arg_3 + (value_9 >> 3));
        *(uint64 *)&amount_3 = -(int64)_bittest(&value_10, value_9 & 7);
        if (value_7) {
            for (i = 0; i != 16; ++i) {
                value_11 = *(uint64 *)(arg_1 + 8 * i);
                value_12 = *(uint64 *)&amount_3 & (value_11 ^ *(uint64 *)(arg_2 + 8 * i));
                *(uint64 *)(arg_1 + 8 * i) = value_12 ^ value_11;
                *(uint64 *)(arg_2 + 8 * i) ^= value_12;
            }
            if (!value_8) {
            LABEL_15:
                wide_80 = AT(uint128, arg_1, 128);
                wide_81 = AT(uint128, arg_1, 144);
                wide_82 = AT(uint128, arg_1, 160);
                wide_83 = AT(uint128, arg_1, 176);
                wide_84 = wide_80 ^ AT(uint128, arg_2, 128);
                wide_85 = wide_81 ^ AT(uint128, arg_2, 144);
                wide_86 = wide_82 ^ AT(uint128, arg_2, 160);
                wide_87 = wide_83 ^ AT(uint128, arg_2, 176);
                *(uint64 *)&wide_90 = wide_84 & *(uint64 *)&amount_3;
                *((uint64 *)&wide_90 + 1) = *((uint64 *)&wide_84 + 1) & *(uint64 *)&amount_3;
                *(uint64 *)&wide_91 = wide_85 & *(uint64 *)&amount_3;
                *((uint64 *)&wide_91 + 1) = *((uint64 *)&wide_85 + 1) & *(uint64 *)&amount_3;
                wide_88 = wide_90;
                wide_89 = wide_91;
                *(uint64 *)&wide_94 = wide_86 & *(uint64 *)&amount_3;
                *((uint64 *)&wide_94 + 1) = *((uint64 *)&wide_86 + 1) & *(uint64 *)&amount_3;
                *(uint64 *)&wide_95 = wide_87 & *(uint64 *)&amount_3;
                *((uint64 *)&wide_95 + 1) = *((uint64 *)&wide_87 + 1) & *(uint64 *)&amount_3;
                wide_92 = wide_94;
                wide_93 = wide_95;
                AT(uint128, arg_1, 128) = JOIN128(*((uint64 *)&wide_88 + 1), wide_90) ^ wide_80;
                AT(uint128, arg_1, 144) = JOIN128(*((uint64 *)&wide_89 + 1), wide_91) ^ wide_81;
                AT(uint128, arg_1, 160) = JOIN128(*((uint64 *)&wide_92 + 1), wide_94) ^ wide_82;
                AT(uint128, arg_1, 176) = JOIN128(*((uint64 *)&wide_93 + 1), wide_95) ^ wide_83;
                wide_96 = JOIN128(*((uint64 *)&wide_89 + 1), wide_91) ^ AT(uint128, arg_2, 144);
                wide_97 = JOIN128(*((uint64 *)&wide_92 + 1), wide_94) ^ AT(uint128, arg_2, 160);
                wide_98 = JOIN128(*((uint64 *)&wide_93 + 1), wide_95) ^ AT(uint128, arg_2, 176);
                AT(uint128, arg_2, 128) ^= JOIN128(*((uint64 *)&wide_88 + 1), wide_90);
                AT(uint128, arg_2, 144) = wide_96;
                AT(uint128, arg_2, 160) = wide_97;
                AT(uint128, arg_2, 176) = wide_98;
                wide_99 = AT(uint128, arg_1, 192);
                wide_100 = AT(uint128, arg_1, 208);
                wide_101 = AT(uint128, arg_1, 224);
                wide_102 = AT(uint128, arg_1, 240);
                wide_103 = wide_99 ^ AT(uint128, arg_2, 192);
                wide_104 = wide_100 ^ AT(uint128, arg_2, 208);
                wide_105 = wide_101 ^ AT(uint128, arg_2, 224);
                wide_106 = wide_102 ^ AT(uint128, arg_2, 240);
                wide_2 = wide_105;
                *(uint64 *)&wide_109 = wide_103 & *(uint64 *)&amount_3;
                *((uint64 *)&wide_109 + 1) = *((uint64 *)&wide_103 + 1) & *(uint64 *)&amount_3;
                *(uint64 *)&wide_110 = wide_104 & *(uint64 *)&amount_3;
                *((uint64 *)&wide_110 + 1) = *((uint64 *)&wide_104 + 1) & *(uint64 *)&amount_3;
                wide_107 = wide_109;
                wide_108 = wide_110;
                amount_2 = *(double *)&wide_109;
                *(uint64 *)&wide_113 = wide_105 & *(uint64 *)&amount_3;
                *((uint64 *)&wide_113 + 1) = *((uint64 *)&wide_105 + 1) & *(uint64 *)&amount_3;
                *(uint64 *)&wide_114 = wide_106 & *(uint64 *)&amount_3;
                *((uint64 *)&wide_114 + 1) = *((uint64 *)&wide_106 + 1) & *(uint64 *)&amount_3;
                wide_111 = wide_113;
                wide_112 = wide_114;
                *(uint64 *)&wide_115 = wide_109 ^ wide_99;
                *((uint64 *)&wide_115 + 1) = *((uint64 *)&wide_107 + 1) ^ *((uint64 *)&wide_99 + 1);
                *(uint64 *)&amount_1 = wide_105 & *(uint64 *)&amount_3 ^ wide_101;
                AT(uint128, arg_1, 192) = wide_115;
                AT(uint128, arg_1, 208) = JOIN128(*((uint64 *)&wide_108 + 1), wide_110) ^ wide_100;
                AT(uint128, arg_1, 224) = JOIN128(*((uint64 *)&wide_111 + 1), (uint64)wide_105 & *(uint64 *)&amount_3) ^ wide_101;
                AT(uint128, arg_1, 240) = JOIN128(*((uint64 *)&wide_112 + 1), (uint64)wide_106 & *(uint64 *)&amount_3) ^ wide_102;
                wide_116 = JOIN128(*((uint64 *)&wide_108 + 1), wide_110) ^ AT(uint128, arg_2, 208);
                wide_1 = JOIN128(*((uint64 *)&wide_107 + 1), wide_109) ^ AT(uint128, arg_2, 192);
                wide_117 = JOIN128(*((uint64 *)&wide_112 + 1), (uint64)wide_106 & *(uint64 *)&amount_3) ^ AT(uint128, arg_2, 240);
                wide_3 = JOIN128(*((uint64 *)&wide_111 + 1), (uint64)wide_105 & *(uint64 *)&amount_3) ^ AT(uint128, arg_2, 224);
                AT(uint128, arg_2, 192) = wide_1;
                AT(uint128, arg_2, 208) = wide_116;
                AT(uint128, arg_2, 224) = wide_3;
                AT(uint128, arg_2, 240) = wide_117;
                if (value_29)
                    goto LABEL_11;
                goto LABEL_16;
            }
        } else {
            wide_42 = *(uint128 *)arg_1;
            wide_43 = AT(uint128, arg_1, 16);
            wide_44 = AT(uint128, arg_1, 32);
            wide_45 = AT(uint128, arg_1, 48);
            wide_46 = JOIN128(*((uint64 *)&wide_42 + 1), *(uint64 *)arg_1) ^ *(uint128 *)arg_2;
            wide_47 = wide_43 ^ AT(uint128, arg_2, 16);
            wide_48 = wide_44 ^ AT(uint128, arg_2, 32);
            wide_49 = wide_45 ^ AT(uint128, arg_2, 48);
            *(uint64 *)&wide_52 = wide_46 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_52 + 1) = *((uint64 *)&wide_46 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_53 = wide_47 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_53 + 1) = *((uint64 *)&wide_47 + 1) & *(uint64 *)&amount_3;
            wide_50 = wide_52;
            wide_51 = wide_53;
            *(uint64 *)&wide_56 = wide_48 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_56 + 1) = *((uint64 *)&wide_48 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_57 = wide_49 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_57 + 1) = *((uint64 *)&wide_49 + 1) & *(uint64 *)&amount_3;
            wide_54 = wide_56;
            wide_55 = wide_57;
            *(uint128 *)arg_1 = JOIN128(*((uint64 *)&wide_50 + 1), wide_52) ^ JOIN128(*((uint64 *)&wide_42 + 1), *(uint64 *)arg_1);
            AT(uint128, arg_1, 16) = JOIN128(*((uint64 *)&wide_51 + 1), wide_53) ^ wide_43;
            AT(uint128, arg_1, 32) = JOIN128(*((uint64 *)&wide_54 + 1), wide_56) ^ wide_44;
            AT(uint128, arg_1, 48) = JOIN128(*((uint64 *)&wide_55 + 1), wide_57) ^ wide_45;
            wide_58 = JOIN128(*((uint64 *)&wide_51 + 1), wide_53) ^ AT(uint128, arg_2, 16);
            wide_59 = JOIN128(*((uint64 *)&wide_54 + 1), wide_56) ^ AT(uint128, arg_2, 32);
            wide_60 = JOIN128(*((uint64 *)&wide_55 + 1), wide_57) ^ AT(uint128, arg_2, 48);
            *(uint128 *)arg_2 ^= JOIN128(*((uint64 *)&wide_50 + 1), wide_52);
            AT(uint128, arg_2, 16) = wide_58;
            AT(uint128, arg_2, 32) = wide_59;
            AT(uint128, arg_2, 48) = wide_60;
            wide_61 = AT(uint128, arg_1, 64);
            wide_62 = AT(uint128, arg_1, 80);
            wide_63 = AT(uint128, arg_1, 96);
            wide_64 = AT(uint128, arg_1, 112);
            wide_65 = wide_61 ^ AT(uint128, arg_2, 64);
            wide_66 = wide_62 ^ AT(uint128, arg_2, 80);
            wide_67 = wide_63 ^ AT(uint128, arg_2, 96);
            wide_68 = wide_64 ^ AT(uint128, arg_2, 112);
            wide_2 = wide_67;
            *(uint64 *)&wide_71 = wide_65 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_71 + 1) = *((uint64 *)&wide_65 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_72 = wide_66 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_72 + 1) = *((uint64 *)&wide_66 + 1) & *(uint64 *)&amount_3;
            wide_69 = wide_71;
            wide_70 = wide_72;
            amount_2 = *(double *)&wide_71;
            *(uint64 *)&wide_75 = wide_67 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_75 + 1) = *((uint64 *)&wide_67 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_76 = wide_68 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_76 + 1) = *((uint64 *)&wide_68 + 1) & *(uint64 *)&amount_3;
            wide_73 = wide_75;
            wide_74 = wide_76;
            *(uint64 *)&wide_77 = wide_71 ^ wide_61;
            *((uint64 *)&wide_77 + 1) = *((uint64 *)&wide_69 + 1) ^ *((uint64 *)&wide_61 + 1);
            *(uint64 *)&amount_1 = wide_67 & *(uint64 *)&amount_3 ^ wide_63;
            AT(uint128, arg_1, 64) = wide_77;
            AT(uint128, arg_1, 80) = JOIN128(*((uint64 *)&wide_70 + 1), wide_72) ^ wide_62;
            AT(uint128, arg_1, 96) = JOIN128(*((uint64 *)&wide_73 + 1), (uint64)wide_67 & *(uint64 *)&amount_3) ^ wide_63;
            AT(uint128, arg_1, 112) = JOIN128(*((uint64 *)&wide_74 + 1), (uint64)wide_68 & *(uint64 *)&amount_3) ^ wide_64;
            wide_78 = JOIN128(*((uint64 *)&wide_70 + 1), wide_72) ^ AT(uint128, arg_2, 80);
            wide_1 = JOIN128(*((uint64 *)&wide_69 + 1), wide_71) ^ AT(uint128, arg_2, 64);
            wide_79 = JOIN128(*((uint64 *)&wide_74 + 1), (uint64)wide_68 & *(uint64 *)&amount_3) ^ AT(uint128, arg_2, 112);
            wide_3 = JOIN128(*((uint64 *)&wide_73 + 1), (uint64)wide_67 & *(uint64 *)&amount_3) ^ AT(uint128, arg_2, 96);
            AT(uint128, arg_2, 64) = wide_1;
            AT(uint128, arg_2, 80) = wide_78;
            AT(uint128, arg_2, 96) = wide_3;
            AT(uint128, arg_2, 112) = wide_79;
            if (!value_8)
                goto LABEL_15;
        }
        for (j = 0; j != 16; ++j) {
            value_13 = *(uint64 *)(value_1 + 8 * j);
            value_14 = *(uint64 *)&amount_3 & (value_13 ^ *(uint64 *)(value_2 + 8 * j));
            *(uint64 *)(value_1 + 8 * j) = value_14 ^ value_13;
            *(uint64 *)(value_2 + 8 * j) ^= value_14;
        }
        if (value_29) {
        LABEL_11:
            for (k = 0; k != 16; ++k) {
                value_15 = *(uint64 *)(value_4 + 8 * k);
                value_16 = *(uint64 *)&amount_3 & (value_15 ^ *(uint64 *)(value_3 + 8 * k));
                *(uint64 *)(value_4 + 8 * k) = value_16 ^ value_15;
                *(uint64 *)(value_3 + 8 * k) ^= value_16;
            }
            goto LABEL_17;
        }
    LABEL_16:
        wide_118 = AT(uint128, arg_1, 256);
        wide_119 = AT(uint128, arg_1, 272);
        wide_120 = AT(uint128, arg_1, 288);
        wide_121 = AT(uint128, arg_1, 304);
        wide_122 = wide_118 ^ AT(uint128, arg_2, 256);
        wide_123 = wide_119 ^ AT(uint128, arg_2, 272);
        wide_124 = wide_120 ^ AT(uint128, arg_2, 288);
        wide_125 = wide_121 ^ AT(uint128, arg_2, 304);
        *(uint64 *)&wide_128 = wide_122 & *(uint64 *)&amount_3;
        *((uint64 *)&wide_128 + 1) = *((uint64 *)&wide_122 + 1) & *(uint64 *)&amount_3;
        *(uint64 *)&wide_129 = wide_123 & *(uint64 *)&amount_3;
        *((uint64 *)&wide_129 + 1) = *((uint64 *)&wide_123 + 1) & *(uint64 *)&amount_3;
        wide_126 = wide_128;
        wide_127 = wide_129;
        *(uint64 *)&wide_132 = wide_124 & *(uint64 *)&amount_3;
        *((uint64 *)&wide_132 + 1) = *((uint64 *)&wide_124 + 1) & *(uint64 *)&amount_3;
        *(uint64 *)&wide_133 = wide_125 & *(uint64 *)&amount_3;
        *((uint64 *)&wide_133 + 1) = *((uint64 *)&wide_125 + 1) & *(uint64 *)&amount_3;
        wide_130 = wide_132;
        wide_131 = wide_133;
        AT(uint128, arg_1, 256) = JOIN128(*((uint64 *)&wide_126 + 1), wide_128) ^ wide_118;
        AT(uint128, arg_1, 272) = JOIN128(*((uint64 *)&wide_127 + 1), wide_129) ^ wide_119;
        AT(uint128, arg_1, 288) = JOIN128(*((uint64 *)&wide_130 + 1), wide_132) ^ wide_120;
        AT(uint128, arg_1, 304) = JOIN128(*((uint64 *)&wide_131 + 1), wide_133) ^ wide_121;
        wide_134 = JOIN128(*((uint64 *)&wide_127 + 1), wide_129) ^ AT(uint128, arg_2, 272);
        wide_135 = JOIN128(*((uint64 *)&wide_130 + 1), wide_132) ^ AT(uint128, arg_2, 288);
        wide_136 = JOIN128(*((uint64 *)&wide_131 + 1), wide_133) ^ AT(uint128, arg_2, 304);
        AT(uint128, arg_2, 256) ^= JOIN128(*((uint64 *)&wide_126 + 1), wide_128);
        AT(uint128, arg_2, 272) = wide_134;
        AT(uint128, arg_2, 288) = wide_135;
        AT(uint128, arg_2, 304) = wide_136;
        wide_137 = AT(uint128, arg_1, 320);
        wide_138 = AT(uint128, arg_1, 336);
        wide_139 = AT(uint128, arg_1, 352);
        wide_140 = AT(uint128, arg_1, 368);
        wide_141 = wide_137 ^ AT(uint128, arg_2, 320);
        wide_142 = wide_138 ^ AT(uint128, arg_2, 336);
        wide_143 = wide_139 ^ AT(uint128, arg_2, 352);
        wide_144 = wide_140 ^ AT(uint128, arg_2, 368);
        wide_2 = wide_143;
        *(uint64 *)&wide_147 = wide_141 & *(uint64 *)&amount_3;
        *((uint64 *)&wide_147 + 1) = *((uint64 *)&wide_141 + 1) & *(uint64 *)&amount_3;
        *(uint64 *)&wide_148 = wide_142 & *(uint64 *)&amount_3;
        *((uint64 *)&wide_148 + 1) = *((uint64 *)&wide_142 + 1) & *(uint64 *)&amount_3;
        wide_145 = wide_147;
        wide_146 = wide_148;
        amount_2 = *(double *)&wide_147;
        *(uint64 *)&wide_151 = wide_143 & *(uint64 *)&amount_3;
        *((uint64 *)&wide_151 + 1) = *((uint64 *)&wide_143 + 1) & *(uint64 *)&amount_3;
        *(uint64 *)&wide_152 = wide_144 & *(uint64 *)&amount_3;
        *((uint64 *)&wide_152 + 1) = *((uint64 *)&wide_144 + 1) & *(uint64 *)&amount_3;
        wide_149 = wide_151;
        wide_150 = wide_152;
        *(uint64 *)&wide_153 = wide_147 ^ wide_137;
        *((uint64 *)&wide_153 + 1) = *((uint64 *)&wide_145 + 1) ^ *((uint64 *)&wide_137 + 1);
        *(uint64 *)&amount_1 = wide_143 & *(uint64 *)&amount_3 ^ wide_139;
        AT(uint128, arg_1, 320) = wide_153;
        AT(uint128, arg_1, 336) = JOIN128(*((uint64 *)&wide_146 + 1), wide_148) ^ wide_138;
        AT(uint128, arg_1, 352) = JOIN128(*((uint64 *)&wide_149 + 1), (uint64)wide_143 & *(uint64 *)&amount_3) ^ wide_139;
        AT(uint128, arg_1, 368) = JOIN128(*((uint64 *)&wide_150 + 1), (uint64)wide_144 & *(uint64 *)&amount_3) ^ wide_140;
        wide_154 = JOIN128(*((uint64 *)&wide_146 + 1), wide_148) ^ AT(uint128, arg_2, 336);
        wide_1 = JOIN128(*((uint64 *)&wide_145 + 1), wide_147) ^ AT(uint128, arg_2, 320);
        wide_155 = JOIN128(*((uint64 *)&wide_150 + 1), (uint64)wide_144 & *(uint64 *)&amount_3) ^ AT(uint128, arg_2, 368);
        wide_3 = JOIN128(*((uint64 *)&wide_149 + 1), (uint64)wide_143 & *(uint64 *)&amount_3) ^ AT(uint128, arg_2, 352);
        AT(uint128, arg_2, 320) = wide_1;
        AT(uint128, arg_2, 336) = wide_154;
        AT(uint128, arg_2, 352) = wide_3;
        AT(uint128, arg_2, 368) = wide_155;
    LABEL_17:
        if (value_30) {
            for (m = 0; m != 16; ++m) {
                value_17 = *(uint64 *)(value_6 + 8 * m);
                value_18 = *(uint64 *)&amount_3 & (value_17 ^ *(uint64 *)(value_5 + 8 * m));
                *(uint64 *)(value_6 + 8 * m) = value_18 ^ value_17;
                *(uint64 *)(value_5 + 8 * m) ^= value_18;
            }
        } else {
            wide_156 = AT(uint128, arg_1, 384);
            wide_157 = AT(uint128, arg_1, 400);
            wide_158 = AT(uint128, arg_1, 416);
            wide_159 = AT(uint128, arg_1, 432);
            wide_160 = wide_156 ^ AT(uint128, arg_2, 384);
            wide_161 = wide_157 ^ AT(uint128, arg_2, 400);
            wide_162 = wide_158 ^ AT(uint128, arg_2, 416);
            wide_163 = wide_159 ^ AT(uint128, arg_2, 432);
            *(uint64 *)&wide_166 = wide_160 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_166 + 1) = *((uint64 *)&wide_160 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_167 = wide_161 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_167 + 1) = *((uint64 *)&wide_161 + 1) & *(uint64 *)&amount_3;
            wide_164 = wide_166;
            wide_165 = wide_167;
            *(uint64 *)&wide_170 = wide_162 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_170 + 1) = *((uint64 *)&wide_162 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_171 = wide_163 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_171 + 1) = *((uint64 *)&wide_163 + 1) & *(uint64 *)&amount_3;
            wide_168 = wide_170;
            wide_169 = wide_171;
            AT(uint128, arg_1, 384) = JOIN128(*((uint64 *)&wide_164 + 1), wide_166) ^ wide_156;
            AT(uint128, arg_1, 400) = JOIN128(*((uint64 *)&wide_165 + 1), wide_167) ^ wide_157;
            AT(uint128, arg_1, 416) = JOIN128(*((uint64 *)&wide_168 + 1), wide_170) ^ wide_158;
            AT(uint128, arg_1, 432) = JOIN128(*((uint64 *)&wide_169 + 1), wide_171) ^ wide_159;
            wide_172 = JOIN128(*((uint64 *)&wide_165 + 1), wide_167) ^ AT(uint128, arg_2, 400);
            wide_173 = JOIN128(*((uint64 *)&wide_168 + 1), wide_170) ^ AT(uint128, arg_2, 416);
            wide_174 = JOIN128(*((uint64 *)&wide_169 + 1), wide_171) ^ AT(uint128, arg_2, 432);
            AT(uint128, arg_2, 384) ^= JOIN128(*((uint64 *)&wide_164 + 1), wide_166);
            AT(uint128, arg_2, 400) = wide_172;
            AT(uint128, arg_2, 416) = wide_173;
            AT(uint128, arg_2, 432) = wide_174;
            wide_175 = AT(uint128, arg_1, 448);
            wide_176 = AT(uint128, arg_1, 464);
            wide_177 = AT(uint128, arg_1, 480);
            wide_178 = AT(uint128, arg_1, 496);
            wide_179 = wide_175 ^ AT(uint128, arg_2, 448);
            wide_180 = wide_176 ^ AT(uint128, arg_2, 464);
            wide_181 = wide_177 ^ AT(uint128, arg_2, 480);
            wide_182 = wide_178 ^ AT(uint128, arg_2, 496);
            wide_2 = wide_181;
            *(uint64 *)&wide_185 = wide_179 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_185 + 1) = *((uint64 *)&wide_179 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_186 = wide_180 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_186 + 1) = *((uint64 *)&wide_180 + 1) & *(uint64 *)&amount_3;
            wide_183 = wide_185;
            wide_184 = wide_186;
            amount_2 = *(double *)&wide_185;
            *(uint64 *)&wide_189 = wide_181 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_189 + 1) = *((uint64 *)&wide_181 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_190 = wide_182 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_190 + 1) = *((uint64 *)&wide_182 + 1) & *(uint64 *)&amount_3;
            wide_187 = wide_189;
            wide_188 = wide_190;
            *(uint64 *)&wide_191 = wide_185 ^ wide_175;
            *((uint64 *)&wide_191 + 1) = *((uint64 *)&wide_183 + 1) ^ *((uint64 *)&wide_175 + 1);
            *(uint64 *)&amount_1 = wide_181 & *(uint64 *)&amount_3 ^ wide_177;
            AT(uint128, arg_1, 448) = wide_191;
            AT(uint128, arg_1, 464) = JOIN128(*((uint64 *)&wide_184 + 1), wide_186) ^ wide_176;
            AT(uint128, arg_1, 480) = JOIN128(*((uint64 *)&wide_187 + 1), (uint64)wide_181 & *(uint64 *)&amount_3) ^ wide_177;
            AT(uint128, arg_1, 496) = JOIN128(*((uint64 *)&wide_188 + 1), (uint64)wide_182 & *(uint64 *)&amount_3) ^ wide_178;
            wide_192 = JOIN128(*((uint64 *)&wide_184 + 1), wide_186) ^ AT(uint128, arg_2, 464);
            wide_1 = JOIN128(*((uint64 *)&wide_183 + 1), wide_185) ^ AT(uint128, arg_2, 448);
            wide_193 = JOIN128(*((uint64 *)&wide_188 + 1), (uint64)wide_182 & *(uint64 *)&amount_3) ^ AT(uint128, arg_2, 496);
            wide_3 = JOIN128(*((uint64 *)&wide_187 + 1), (uint64)wide_181 & *(uint64 *)&amount_3) ^ AT(uint128, arg_2, 480);
            AT(uint128, arg_2, 448) = wide_1;
            AT(uint128, arg_2, 464) = wide_192;
            AT(uint128, arg_2, 480) = wide_3;
            AT(uint128, arg_2, 496) = wide_193;
        }
        ((int64 (*)())ed25519_point_add)(arg_2, arg_1, *(double *)&wide_3, *(double *)&wide_1, amount_1, amount_2, *(double *)&wide_2,
                                         amount_3);
        result =
            ((int64 (*)())ed25519_point_add)(arg_1, arg_1, *(double *)&wide_3, *(double *)&wide_1, amount_1, amount_2, amount_4, amount_5);
        value_7 = value_28;
        if (value_28) {
            amount_6 = amount_3;
            value_8 = value_31;
            result = 0;
            value_1 = arg_1 + 128;
            value_2 = arg_2 + 128;
            do {
                value_19 = *(uint64 *)(arg_1 + 8 * result);
                value_20 = *(uint64 *)&amount_3 & (value_19 ^ *(uint64 *)(arg_2 + 8 * result));
                *(uint64 *)(arg_1 + 8 * result) = value_20 ^ value_19;
                *(uint64 *)(arg_2 + 8 * result++) ^= value_20;
            } while (result != 16);
        } else {
            amount_6 = amount_3;
            wide_194 = *(uint128 *)arg_1;
            wide_195 = AT(uint128, arg_1, 16);
            wide_196 = AT(uint128, arg_1, 32);
            wide_197 = AT(uint128, arg_1, 48);
            value_8 = value_31;
            value_1 = arg_1 + 128;
            value_2 = arg_2 + 128;
            wide_198 = JOIN128(*((uint64 *)&wide_194 + 1), *(uint64 *)arg_1) ^ *(uint128 *)arg_2;
            wide_199 = wide_195 ^ AT(uint128, arg_2, 16);
            wide_200 = wide_196 ^ AT(uint128, arg_2, 32);
            wide_201 = wide_197 ^ AT(uint128, arg_2, 48);
            *(uint64 *)&wide_204 = wide_198 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_204 + 1) = *((uint64 *)&wide_198 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_205 = wide_199 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_205 + 1) = *((uint64 *)&wide_199 + 1) & *(uint64 *)&amount_3;
            wide_202 = wide_204;
            wide_203 = wide_205;
            *(uint64 *)&wide_208 = wide_200 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_208 + 1) = *((uint64 *)&wide_200 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_209 = wide_201 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_209 + 1) = *((uint64 *)&wide_201 + 1) & *(uint64 *)&amount_3;
            wide_206 = wide_208;
            wide_207 = wide_209;
            *(uint128 *)arg_1 = JOIN128(*((uint64 *)&wide_202 + 1), wide_204) ^ JOIN128(*((uint64 *)&wide_194 + 1), *(uint64 *)arg_1);
            AT(uint128, arg_1, 16) = JOIN128(*((uint64 *)&wide_203 + 1), wide_205) ^ wide_195;
            AT(uint128, arg_1, 32) = JOIN128(*((uint64 *)&wide_206 + 1), wide_208) ^ wide_196;
            AT(uint128, arg_1, 48) = JOIN128(*((uint64 *)&wide_207 + 1), wide_209) ^ wide_197;
            wide_210 = JOIN128(*((uint64 *)&wide_203 + 1), wide_205) ^ AT(uint128, arg_2, 16);
            wide_211 = JOIN128(*((uint64 *)&wide_206 + 1), wide_208) ^ AT(uint128, arg_2, 32);
            wide_212 = JOIN128(*((uint64 *)&wide_207 + 1), wide_209) ^ AT(uint128, arg_2, 48);
            *(uint128 *)arg_2 ^= JOIN128(*((uint64 *)&wide_202 + 1), wide_204);
            AT(uint128, arg_2, 16) = wide_210;
            AT(uint128, arg_2, 32) = wide_211;
            AT(uint128, arg_2, 48) = wide_212;
            wide_213 = AT(uint128, arg_1, 64);
            wide_214 = AT(uint128, arg_1, 80);
            wide_215 = AT(uint128, arg_1, 96);
            wide_216 = AT(uint128, arg_1, 112);
            wide_217 = wide_213 ^ AT(uint128, arg_2, 64);
            wide_218 = wide_214 ^ AT(uint128, arg_2, 80);
            wide_219 = wide_215 ^ AT(uint128, arg_2, 96);
            wide_220 = wide_216 ^ AT(uint128, arg_2, 112);
            wide_2 = wide_219;
            *(uint64 *)&wide_223 = wide_217 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_223 + 1) = *((uint64 *)&wide_217 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_224 = wide_218 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_224 + 1) = *((uint64 *)&wide_218 + 1) & *(uint64 *)&amount_3;
            wide_221 = wide_223;
            wide_222 = wide_224;
            amount_2 = *(double *)&wide_223;
            *(uint64 *)&wide_227 = wide_219 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_227 + 1) = *((uint64 *)&wide_219 + 1) & *(uint64 *)&amount_3;
            *(uint64 *)&wide_228 = wide_220 & *(uint64 *)&amount_3;
            *((uint64 *)&wide_228 + 1) = *((uint64 *)&wide_220 + 1) & *(uint64 *)&amount_3;
            wide_225 = wide_227;
            wide_226 = wide_228;
            *(uint64 *)&wide_229 = wide_223 ^ wide_213;
            *((uint64 *)&wide_229 + 1) = *((uint64 *)&wide_221 + 1) ^ *((uint64 *)&wide_213 + 1);
            *(uint64 *)&amount_1 = wide_219 & *(uint64 *)&amount_3 ^ wide_215;
            AT(uint128, arg_1, 64) = wide_229;
            AT(uint128, arg_1, 80) = JOIN128(*((uint64 *)&wide_222 + 1), wide_224) ^ wide_214;
            AT(uint128, arg_1, 96) = JOIN128(*((uint64 *)&wide_225 + 1), (uint64)wide_219 & *(uint64 *)&amount_3) ^ wide_215;
            AT(uint128, arg_1, 112) = JOIN128(*((uint64 *)&wide_226 + 1), (uint64)wide_220 & *(uint64 *)&amount_3) ^ wide_216;
            wide_230 = JOIN128(*((uint64 *)&wide_222 + 1), wide_224) ^ AT(uint128, arg_2, 80);
            wide_1 = JOIN128(*((uint64 *)&wide_221 + 1), wide_223) ^ AT(uint128, arg_2, 64);
            wide_231 = JOIN128(*((uint64 *)&wide_226 + 1), (uint64)wide_220 & *(uint64 *)&amount_3) ^ AT(uint128, arg_2, 112);
            wide_3 = JOIN128(*((uint64 *)&wide_225 + 1), (uint64)wide_219 & *(uint64 *)&amount_3) ^ AT(uint128, arg_2, 96);
            AT(uint128, arg_2, 64) = wide_1;
            AT(uint128, arg_2, 80) = wide_230;
            AT(uint128, arg_2, 96) = wide_3;
            AT(uint128, arg_2, 112) = wide_231;
        }
        value_4 = arg_1 + 256;
        value_6 = arg_1 + 384;
        if (value_8) {
            for (result = 0; result != 16; ++result) {
                value_21 = *(uint64 *)(value_1 + 8 * result);
                value_22 = *(uint64 *)&amount_3 & (value_21 ^ *(uint64 *)(value_2 + 8 * result));
                *(uint64 *)(value_1 + 8 * result) = value_22 ^ value_21;
                *(uint64 *)(value_2 + 8 * result) ^= value_22;
            }
            if (!value_29) {
            LABEL_36:
                wide_270 = AT(uint128, arg_1, 256);
                wide_271 = AT(uint128, arg_1, 272);
                wide_272 = AT(uint128, arg_1, 288);
                wide_273 = AT(uint128, arg_1, 304);
                wide_274 = wide_270 ^ AT(uint128, arg_2, 256);
                wide_275 = wide_271 ^ AT(uint128, arg_2, 272);
                wide_276 = wide_272 ^ AT(uint128, arg_2, 288);
                wide_277 = wide_273 ^ AT(uint128, arg_2, 304);
                *(uint64 *)&wide_280 = wide_274 & *(uint64 *)&amount_6;
                *((uint64 *)&wide_280 + 1) = *((uint64 *)&wide_274 + 1) & *(uint64 *)&amount_6;
                *(uint64 *)&wide_281 = wide_275 & *(uint64 *)&amount_6;
                *((uint64 *)&wide_281 + 1) = *((uint64 *)&wide_275 + 1) & *(uint64 *)&amount_6;
                wide_278 = wide_280;
                wide_279 = wide_281;
                *(uint64 *)&wide_284 = wide_276 & *(uint64 *)&amount_6;
                *((uint64 *)&wide_284 + 1) = *((uint64 *)&wide_276 + 1) & *(uint64 *)&amount_6;
                *(uint64 *)&wide_285 = wide_277 & *(uint64 *)&amount_6;
                *((uint64 *)&wide_285 + 1) = *((uint64 *)&wide_277 + 1) & *(uint64 *)&amount_6;
                wide_282 = wide_284;
                wide_283 = wide_285;
                AT(uint128, arg_1, 256) = JOIN128(*((uint64 *)&wide_278 + 1), wide_280) ^ wide_270;
                AT(uint128, arg_1, 272) = JOIN128(*((uint64 *)&wide_279 + 1), wide_281) ^ wide_271;
                AT(uint128, arg_1, 288) = JOIN128(*((uint64 *)&wide_282 + 1), wide_284) ^ wide_272;
                AT(uint128, arg_1, 304) = JOIN128(*((uint64 *)&wide_283 + 1), wide_285) ^ wide_273;
                wide_286 = JOIN128(*((uint64 *)&wide_279 + 1), wide_281) ^ AT(uint128, arg_2, 272);
                wide_287 = JOIN128(*((uint64 *)&wide_282 + 1), wide_284) ^ AT(uint128, arg_2, 288);
                wide_288 = JOIN128(*((uint64 *)&wide_283 + 1), wide_285) ^ AT(uint128, arg_2, 304);
                AT(uint128, arg_2, 256) ^= JOIN128(*((uint64 *)&wide_278 + 1), wide_280);
                AT(uint128, arg_2, 272) = wide_286;
                AT(uint128, arg_2, 288) = wide_287;
                AT(uint128, arg_2, 304) = wide_288;
                wide_289 = AT(uint128, arg_1, 320);
                wide_290 = AT(uint128, arg_1, 336);
                wide_291 = AT(uint128, arg_1, 352);
                wide_292 = AT(uint128, arg_1, 368);
                wide_293 = wide_289 ^ AT(uint128, arg_2, 320);
                wide_294 = wide_290 ^ AT(uint128, arg_2, 336);
                wide_295 = wide_291 ^ AT(uint128, arg_2, 352);
                wide_296 = wide_292 ^ AT(uint128, arg_2, 368);
                wide_2 = wide_295;
                *(uint64 *)&wide_299 = wide_293 & *(uint64 *)&amount_6;
                *((uint64 *)&wide_299 + 1) = *((uint64 *)&wide_293 + 1) & *(uint64 *)&amount_6;
                *(uint64 *)&wide_300 = wide_294 & *(uint64 *)&amount_6;
                *((uint64 *)&wide_300 + 1) = *((uint64 *)&wide_294 + 1) & *(uint64 *)&amount_6;
                wide_297 = wide_299;
                wide_298 = wide_300;
                amount_2 = *(double *)&wide_299;
                *(uint64 *)&wide_303 = wide_295 & *(uint64 *)&amount_6;
                *((uint64 *)&wide_303 + 1) = *((uint64 *)&wide_295 + 1) & *(uint64 *)&amount_6;
                *(uint64 *)&wide_304 = wide_296 & *(uint64 *)&amount_6;
                *((uint64 *)&wide_304 + 1) = *((uint64 *)&wide_296 + 1) & *(uint64 *)&amount_6;
                wide_301 = wide_303;
                wide_302 = wide_304;
                *(uint64 *)&wide_305 = wide_299 ^ wide_289;
                *((uint64 *)&wide_305 + 1) = *((uint64 *)&wide_297 + 1) ^ *((uint64 *)&wide_289 + 1);
                *(uint64 *)&amount_1 = wide_295 & *(uint64 *)&amount_6 ^ wide_291;
                AT(uint128, arg_1, 320) = wide_305;
                AT(uint128, arg_1, 336) = JOIN128(*((uint64 *)&wide_298 + 1), wide_300) ^ wide_290;
                AT(uint128, arg_1, 352) = JOIN128(*((uint64 *)&wide_301 + 1), (uint64)wide_295 & *(uint64 *)&amount_6) ^ wide_291;
                AT(uint128, arg_1, 368) = JOIN128(*((uint64 *)&wide_302 + 1), (uint64)wide_296 & *(uint64 *)&amount_6) ^ wide_292;
                wide_306 = JOIN128(*((uint64 *)&wide_298 + 1), wide_300) ^ AT(uint128, arg_2, 336);
                wide_1 = JOIN128(*((uint64 *)&wide_297 + 1), wide_299) ^ AT(uint128, arg_2, 320);
                wide_307 = JOIN128(*((uint64 *)&wide_302 + 1), (uint64)wide_296 & *(uint64 *)&amount_6) ^ AT(uint128, arg_2, 368);
                wide_3 = JOIN128(*((uint64 *)&wide_301 + 1), (uint64)wide_295 & *(uint64 *)&amount_6) ^ AT(uint128, arg_2, 352);
                AT(uint128, arg_2, 320) = wide_1;
                AT(uint128, arg_2, 336) = wide_306;
                AT(uint128, arg_2, 352) = wide_3;
                AT(uint128, arg_2, 368) = wide_307;
                if (!value_30)
                    goto LABEL_2;
                goto LABEL_37;
            }
        } else {
            wide_232 = AT(uint128, arg_1, 128);
            wide_233 = AT(uint128, arg_1, 144);
            wide_234 = AT(uint128, arg_1, 160);
            wide_235 = AT(uint128, arg_1, 176);
            wide_236 = wide_232 ^ AT(uint128, arg_2, 128);
            wide_237 = wide_233 ^ AT(uint128, arg_2, 144);
            wide_238 = wide_234 ^ AT(uint128, arg_2, 160);
            wide_239 = wide_235 ^ AT(uint128, arg_2, 176);
            *(uint64 *)&wide_242 = wide_236 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_242 + 1) = *((uint64 *)&wide_236 + 1) & *(uint64 *)&amount_6;
            *(uint64 *)&wide_243 = wide_237 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_243 + 1) = *((uint64 *)&wide_237 + 1) & *(uint64 *)&amount_6;
            wide_240 = wide_242;
            wide_241 = wide_243;
            *(uint64 *)&wide_246 = wide_238 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_246 + 1) = *((uint64 *)&wide_238 + 1) & *(uint64 *)&amount_6;
            *(uint64 *)&wide_247 = wide_239 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_247 + 1) = *((uint64 *)&wide_239 + 1) & *(uint64 *)&amount_6;
            wide_244 = wide_246;
            wide_245 = wide_247;
            AT(uint128, arg_1, 128) = JOIN128(*((uint64 *)&wide_240 + 1), wide_242) ^ wide_232;
            AT(uint128, arg_1, 144) = JOIN128(*((uint64 *)&wide_241 + 1), wide_243) ^ wide_233;
            AT(uint128, arg_1, 160) = JOIN128(*((uint64 *)&wide_244 + 1), wide_246) ^ wide_234;
            AT(uint128, arg_1, 176) = JOIN128(*((uint64 *)&wide_245 + 1), wide_247) ^ wide_235;
            wide_248 = JOIN128(*((uint64 *)&wide_241 + 1), wide_243) ^ AT(uint128, arg_2, 144);
            wide_249 = JOIN128(*((uint64 *)&wide_244 + 1), wide_246) ^ AT(uint128, arg_2, 160);
            wide_250 = JOIN128(*((uint64 *)&wide_245 + 1), wide_247) ^ AT(uint128, arg_2, 176);
            AT(uint128, arg_2, 128) ^= JOIN128(*((uint64 *)&wide_240 + 1), wide_242);
            AT(uint128, arg_2, 144) = wide_248;
            AT(uint128, arg_2, 160) = wide_249;
            AT(uint128, arg_2, 176) = wide_250;
            wide_251 = AT(uint128, arg_1, 192);
            wide_252 = AT(uint128, arg_1, 208);
            wide_253 = AT(uint128, arg_1, 224);
            wide_254 = AT(uint128, arg_1, 240);
            wide_255 = wide_251 ^ AT(uint128, arg_2, 192);
            wide_256 = wide_252 ^ AT(uint128, arg_2, 208);
            wide_257 = wide_253 ^ AT(uint128, arg_2, 224);
            wide_258 = wide_254 ^ AT(uint128, arg_2, 240);
            wide_2 = wide_257;
            *(uint64 *)&wide_261 = wide_255 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_261 + 1) = *((uint64 *)&wide_255 + 1) & *(uint64 *)&amount_6;
            *(uint64 *)&wide_262 = wide_256 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_262 + 1) = *((uint64 *)&wide_256 + 1) & *(uint64 *)&amount_6;
            wide_259 = wide_261;
            wide_260 = wide_262;
            amount_2 = *(double *)&wide_261;
            *(uint64 *)&wide_265 = wide_257 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_265 + 1) = *((uint64 *)&wide_257 + 1) & *(uint64 *)&amount_6;
            *(uint64 *)&wide_266 = wide_258 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_266 + 1) = *((uint64 *)&wide_258 + 1) & *(uint64 *)&amount_6;
            wide_263 = wide_265;
            wide_264 = wide_266;
            *(uint64 *)&wide_267 = wide_261 ^ wide_251;
            *((uint64 *)&wide_267 + 1) = *((uint64 *)&wide_259 + 1) ^ *((uint64 *)&wide_251 + 1);
            *(uint64 *)&amount_1 = wide_257 & *(uint64 *)&amount_6 ^ wide_253;
            AT(uint128, arg_1, 192) = wide_267;
            AT(uint128, arg_1, 208) = JOIN128(*((uint64 *)&wide_260 + 1), wide_262) ^ wide_252;
            AT(uint128, arg_1, 224) = JOIN128(*((uint64 *)&wide_263 + 1), (uint64)wide_257 & *(uint64 *)&amount_6) ^ wide_253;
            AT(uint128, arg_1, 240) = JOIN128(*((uint64 *)&wide_264 + 1), (uint64)wide_258 & *(uint64 *)&amount_6) ^ wide_254;
            wide_268 = JOIN128(*((uint64 *)&wide_260 + 1), wide_262) ^ AT(uint128, arg_2, 208);
            wide_1 = JOIN128(*((uint64 *)&wide_259 + 1), wide_261) ^ AT(uint128, arg_2, 192);
            wide_269 = JOIN128(*((uint64 *)&wide_264 + 1), (uint64)wide_258 & *(uint64 *)&amount_6) ^ AT(uint128, arg_2, 240);
            wide_3 = JOIN128(*((uint64 *)&wide_263 + 1), (uint64)wide_257 & *(uint64 *)&amount_6) ^ AT(uint128, arg_2, 224);
            AT(uint128, arg_2, 192) = wide_1;
            AT(uint128, arg_2, 208) = wide_268;
            AT(uint128, arg_2, 224) = wide_3;
            AT(uint128, arg_2, 240) = wide_269;
            if (!value_29)
                goto LABEL_36;
        }
        for (result = 0; result != 16; ++result) {
            value_23 = *(uint64 *)(value_4 + 8 * result);
            value_24 = *(uint64 *)&amount_3 & (value_23 ^ *(uint64 *)(value_3 + 8 * result));
            *(uint64 *)(value_4 + 8 * result) = value_24 ^ value_23;
            *(uint64 *)(value_3 + 8 * result) ^= value_24;
        }
        if (!value_30) {
        LABEL_2:
            wide_4 = AT(uint128, arg_1, 384);
            wide_5 = AT(uint128, arg_1, 400);
            wide_6 = AT(uint128, arg_1, 416);
            wide_7 = AT(uint128, arg_1, 432);
            wide_8 = wide_4 ^ AT(uint128, arg_2, 384);
            wide_9 = wide_5 ^ AT(uint128, arg_2, 400);
            wide_10 = wide_6 ^ AT(uint128, arg_2, 416);
            wide_11 = wide_7 ^ AT(uint128, arg_2, 432);
            *(uint64 *)&wide_14 = wide_8 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_14 + 1) = *((uint64 *)&wide_8 + 1) & *(uint64 *)&amount_6;
            *(uint64 *)&wide_15 = wide_9 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_9 + 1) & *(uint64 *)&amount_6;
            wide_12 = wide_14;
            wide_13 = wide_15;
            *(uint64 *)&wide_18 = wide_10 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_18 + 1) = *((uint64 *)&wide_10 + 1) & *(uint64 *)&amount_6;
            *(uint64 *)&wide_19 = wide_11 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_19 + 1) = *((uint64 *)&wide_11 + 1) & *(uint64 *)&amount_6;
            wide_16 = wide_18;
            wide_17 = wide_19;
            AT(uint128, arg_1, 384) = JOIN128(*((uint64 *)&wide_12 + 1), wide_14) ^ wide_4;
            AT(uint128, arg_1, 400) = JOIN128(*((uint64 *)&wide_13 + 1), wide_15) ^ wide_5;
            AT(uint128, arg_1, 416) = JOIN128(*((uint64 *)&wide_16 + 1), wide_18) ^ wide_6;
            AT(uint128, arg_1, 432) = JOIN128(*((uint64 *)&wide_17 + 1), wide_19) ^ wide_7;
            wide_20 = JOIN128(*((uint64 *)&wide_13 + 1), wide_15) ^ AT(uint128, arg_2, 400);
            wide_21 = JOIN128(*((uint64 *)&wide_16 + 1), wide_18) ^ AT(uint128, arg_2, 416);
            wide_22 = JOIN128(*((uint64 *)&wide_17 + 1), wide_19) ^ AT(uint128, arg_2, 432);
            AT(uint128, arg_2, 384) ^= JOIN128(*((uint64 *)&wide_12 + 1), wide_14);
            AT(uint128, arg_2, 400) = wide_20;
            AT(uint128, arg_2, 416) = wide_21;
            AT(uint128, arg_2, 432) = wide_22;
            wide_23 = AT(uint128, arg_1, 448);
            wide_24 = AT(uint128, arg_1, 464);
            wide_25 = AT(uint128, arg_1, 480);
            wide_26 = AT(uint128, arg_1, 496);
            wide_27 = wide_23 ^ AT(uint128, arg_2, 448);
            wide_28 = wide_24 ^ AT(uint128, arg_2, 464);
            wide_29 = wide_25 ^ AT(uint128, arg_2, 480);
            wide_30 = wide_26 ^ AT(uint128, arg_2, 496);
            wide_2 = wide_29;
            *(uint64 *)&wide_33 = wide_27 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_33 + 1) = *((uint64 *)&wide_27 + 1) & *(uint64 *)&amount_6;
            *(uint64 *)&wide_34 = wide_28 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_34 + 1) = *((uint64 *)&wide_28 + 1) & *(uint64 *)&amount_6;
            wide_31 = wide_33;
            wide_32 = wide_34;
            amount_2 = *(double *)&wide_33;
            *(uint64 *)&wide_37 = wide_29 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_37 + 1) = *((uint64 *)&wide_29 + 1) & *(uint64 *)&amount_6;
            *(uint64 *)&wide_38 = wide_30 & *(uint64 *)&amount_6;
            *((uint64 *)&wide_38 + 1) = *((uint64 *)&wide_30 + 1) & *(uint64 *)&amount_6;
            wide_35 = wide_37;
            wide_36 = wide_38;
            *(uint64 *)&wide_39 = wide_33 ^ wide_23;
            *((uint64 *)&wide_39 + 1) = *((uint64 *)&wide_31 + 1) ^ *((uint64 *)&wide_23 + 1);
            *(uint64 *)&amount_1 = wide_29 & *(uint64 *)&amount_6 ^ wide_25;
            AT(uint128, arg_1, 448) = wide_39;
            AT(uint128, arg_1, 464) = JOIN128(*((uint64 *)&wide_32 + 1), wide_34) ^ wide_24;
            AT(uint128, arg_1, 480) = JOIN128(*((uint64 *)&wide_35 + 1), (uint64)wide_29 & *(uint64 *)&amount_6) ^ wide_25;
            AT(uint128, arg_1, 496) = JOIN128(*((uint64 *)&wide_36 + 1), (uint64)wide_30 & *(uint64 *)&amount_6) ^ wide_26;
            wide_40 = JOIN128(*((uint64 *)&wide_32 + 1), wide_34) ^ AT(uint128, arg_2, 464);
            wide_1 = JOIN128(*((uint64 *)&wide_31 + 1), wide_33) ^ AT(uint128, arg_2, 448);
            wide_41 = JOIN128(*((uint64 *)&wide_36 + 1), (uint64)wide_30 & *(uint64 *)&amount_6) ^ AT(uint128, arg_2, 496);
            wide_3 = JOIN128(*((uint64 *)&wide_35 + 1), (uint64)wide_29 & *(uint64 *)&amount_6) ^ AT(uint128, arg_2, 480);
            AT(uint128, arg_2, 448) = wide_1;
            AT(uint128, arg_2, 464) = wide_40;
            AT(uint128, arg_2, 480) = wide_3;
            AT(uint128, arg_2, 496) = wide_41;
            goto LABEL_3;
        }
    LABEL_37:
        for (result = 0; result != 16; ++result) {
            value_25 = *(uint64 *)(value_6 + 8 * result);
            value_26 = *(uint64 *)&amount_3 & (value_25 ^ *(uint64 *)(value_5 + 8 * result));
            *(uint64 *)(value_6 + 8 * result) = value_26 ^ value_25;
            *(uint64 *)(value_5 + 8 * result) ^= value_26;
        }
    LABEL_3:
        value_9 = value_27 - 1;
    } while (value_27);
    return result;
}

// Adds two curve points.
int64 ed25519_point_add(int64 *pointer_1, int64 *pointer_2) {
    int64 value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14;
    int64 value_15, value_16, value_17, value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27,
        value_28;
    int64 value_29, value_30, value_31, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40, value_41,
        value_42;
    int64 value_43, value_44, value_45, value_46, value_47, value_48, value_49, value_50, value_51, value_52, value_53, value_54, value_55,
        value_56;
    int64 value_57, value_58, value_59, value_60, value_61, value_62, value_63, value_64, value_65, value_66, value_67, value_68, value_69,
        value_70;
    int64 value_72, value_73, value_74, value_75, value_76, value_77, value_78, value_79, value_80, value_81, value_82, value_83, value_84,
        value_85;
    int64 value_86, value_87, value_88, value_89, value_90, value_91, value_92, value_93, value_94, value_95, value_96, value_97, value_98,
        value_99;
    int64 value_100, value_101, value_102, value_103, value_104, value_105, value_106, value_107, value_108, value_109, value_110,
        value_111, value_112, value_113;
    int64 value_114, value_115, value_116, value_117, value_118, value_119, value_120, value_121, value_122, value_123, value_124,
        value_125, value_126, value_127;
    int64 value_128, value_129, value_130, value_131, value_132, value_133, value_134, value_135, value_136, value_137;
    Vec256 vector_1, vector_2, vector_3, vector_4;
    Vec256 vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12, vector_13, vector_14, vector_15, vector_16,
        vector_17, vector_18;
    Vec256 vector_19, vector_20;
    int64 value_71;
    int64 *pointer_3;
    uint64 buffer_1[16];
    uint64 buffer_2[16];
    int64 *pointer_4;
    char *text_1;
    int64 *pointer_5;
    int64 *pointer_6;

    pointer_3 = (int64 *)*pointer_1;
    pointer_5 = (int64 *)pointer_1[16];
    pointer_6 = pointer_3;
    value_71 = (char *)pointer_5 - (char *)pointer_3;
    value_1 = pointer_1[1];
    value_118 = pointer_1[17];
    value_119 = value_1;
    value_72 = value_118 - value_1;
    value_2 = pointer_1[2];
    value_120 = pointer_1[18];
    value_121 = value_2;
    value_73 = value_120 - value_2;
    value_3 = pointer_1[3];
    value_122 = pointer_1[19];
    value_123 = value_3;
    value_74 = value_122 - value_3;
    value_4 = pointer_1[4];
    value_124 = pointer_1[20];
    value_125 = value_4;
    value_75 = value_124 - value_4;
    value_5 = pointer_1[5];
    value_126 = pointer_1[21];
    value_127 = value_5;
    value_76 = value_126 - value_5;
    value_6 = pointer_1[6];
    value_128 = pointer_1[22];
    value_129 = value_6;
    value_77 = value_128 - value_6;
    value_7 = pointer_1[7];
    value_130 = pointer_1[23];
    value_131 = value_7;
    value_78 = value_130 - value_7;
    value_8 = pointer_1[8];
    value_132 = pointer_1[24];
    value_133 = value_8;
    value_79 = value_132 - value_8;
    value_9 = pointer_1[9];
    value_134 = pointer_1[25];
    value_135 = value_9;
    value_80 = value_134 - value_9;
    value_10 = pointer_1[10];
    value_136 = pointer_1[26];
    value_137 = value_10;
    value_81 = value_136 - value_10;
    value_11 = pointer_1[11];
    value_32 = pointer_1[27];
    value_33 = value_11;
    value_82 = value_32 - value_11;
    value_12 = pointer_1[12];
    value_34 = pointer_1[28];
    value_35 = value_12;
    value_83 = value_34 - value_12;
    value_13 = pointer_1[13];
    value_36 = pointer_1[29];
    value_37 = value_13;
    value_84 = value_36 - value_13;
    value_14 = pointer_1[14];
    value_38 = pointer_1[30];
    value_39 = value_14;
    value_85 = value_38 - value_14;
    value_15 = pointer_1[15];
    value_40 = pointer_1[31];
    value_41 = value_15;
    value_86 = value_40 - value_15;
    value_16 = *pointer_2;
    value_42 = pointer_2[16];
    value_43 = value_16;
    value_102 = value_42 - value_16;
    value_17 = pointer_2[1];
    value_44 = pointer_2[17];
    value_45 = value_17;
    value_103 = value_44 - value_17;
    value_18 = pointer_2[2];
    value_46 = pointer_2[18];
    value_47 = value_18;
    value_104 = value_46 - value_18;
    value_19 = pointer_2[3];
    value_48 = pointer_2[19];
    value_49 = value_19;
    value_105 = value_48 - value_19;
    value_20 = pointer_2[4];
    value_50 = pointer_2[20];
    value_51 = value_20;
    value_106 = value_50 - value_20;
    value_21 = pointer_2[5];
    value_52 = pointer_2[21];
    value_53 = value_21;
    value_107 = value_52 - value_21;
    value_22 = pointer_2[6];
    value_54 = pointer_2[22];
    value_55 = value_22;
    value_108 = value_54 - value_22;
    value_23 = pointer_2[7];
    value_56 = pointer_2[23];
    value_57 = value_23;
    value_109 = value_56 - value_23;
    value_24 = pointer_2[8];
    value_58 = pointer_2[24];
    value_59 = value_24;
    value_110 = value_58 - value_24;
    value_25 = pointer_2[9];
    value_60 = pointer_2[25];
    value_61 = value_25;
    value_111 = value_60 - value_25;
    value_26 = pointer_2[10];
    value_62 = pointer_2[26];
    value_63 = value_26;
    value_112 = value_62 - value_26;
    value_27 = pointer_2[11];
    value_64 = pointer_2[27];
    value_65 = value_27;
    value_113 = value_64 - value_27;
    value_28 = pointer_2[12];
    value_66 = pointer_2[28];
    value_67 = value_28;
    value_114 = value_66 - value_28;
    pointer_4 = pointer_1 + 16;
    value_29 = pointer_2[13];
    value_68 = pointer_2[29];
    value_115 = value_68 - value_29;
    value_30 = pointer_2[14];
    value_69 = pointer_2[30];
    value_116 = value_69 - value_30;
    value_31 = pointer_2[15];
    value_70 = pointer_2[31];
    value_117 = value_70 - value_31;
    ed25519_field_multiply(&value_71, &value_71, &value_102);
    text_1 = (char *)pointer_5 + (uint64)pointer_6;
    value_87 = value_118 + value_119;
    value_88 = value_120 + value_121;
    value_89 = value_122 + value_123;
    value_90 = value_124 + value_125;
    value_91 = value_126 + value_127;
    value_92 = value_128 + value_129;
    value_93 = value_130 + value_131;
    value_94 = value_132 + value_133;
    value_95 = value_134 + value_135;
    value_96 = value_136 + value_137;
    value_97 = value_32 + value_33;
    value_98 = value_34 + value_35;
    value_99 = value_36 + value_37;
    value_100 = value_38 + value_39;
    value_101 = value_40 + value_41;
    value_102 = value_42 + value_43;
    value_103 = value_44 + value_45;
    value_104 = value_46 + value_47;
    value_105 = value_48 + value_49;
    value_106 = value_50 + value_51;
    value_107 = value_52 + value_53;
    value_108 = value_54 + value_55;
    value_109 = value_56 + value_57;
    value_110 = value_58 + value_59;
    value_111 = value_60 + value_61;
    value_112 = value_62 + value_63;
    value_113 = value_64 + value_65;
    value_114 = value_66 + value_67;
    value_115 = value_68 + value_29;
    value_116 = value_69 + value_30;
    value_117 = value_70 + value_31;
    ed25519_field_multiply(&text_1, &text_1, &value_102);
    pointer_5 = pointer_1 + 48;
    ed25519_field_multiply(&vector_5, (int64)(pointer_1 + 48), (int64)(pointer_2 + 48));
    ed25519_field_multiply(&vector_5, &vector_5, &integrity_data_3480030);
    pointer_6 = pointer_1 + 32;
    ed25519_field_multiply(&vector_9, (int64)(pointer_1 + 32), (int64)(pointer_2 + 32));
    value_118 = value_87;
    value_119 = (int64)text_1;
    value_121 = value_71;
    value_120 = value_72;
    buffer_1[0] = &text_1[-value_71];
    buffer_1[1] = value_87 - value_72;
    value_122 = value_88;
    vector_1 = v256_paddq((Vec256)vector_9, (Vec256)vector_9);
    vector_2 = v256_paddq((Vec256)vector_10, (Vec256)vector_10);
    value_124 = value_89;
    value_123 = value_73;
    vector_13 = (Vec256)v256_psubq(vector_1, (Vec256)vector_5);
    vector_17 = (Vec256)v256_paddq((Vec256)vector_5, vector_1);
    buffer_1[2] = value_88 - value_73;
    vector_14 = (Vec256)v256_psubq(vector_2, (Vec256)vector_6);
    vector_18 = (Vec256)v256_paddq((Vec256)vector_6, vector_2);
    value_125 = value_74;
    buffer_1[3] = value_89 - value_74;
    value_126 = value_90;
    value_136 = value_75;
    value_127 = value_91;
    buffer_1[4] = value_90 - value_75;
    vector_3 = v256_paddq((Vec256)vector_11, (Vec256)vector_11);
    buffer_1[5] = value_91 - value_76;
    vector_15 = (Vec256)v256_psubq(vector_3, (Vec256)vector_7);
    vector_19 = (Vec256)v256_paddq((Vec256)vector_7, vector_3);
    value_128 = value_92;
    buffer_1[6] = value_92 - value_77;
    value_129 = value_93;
    buffer_1[7] = value_93 - value_78;
    value_130 = value_94;
    buffer_1[8] = value_94 - value_79;
    value_131 = value_95;
    vector_4 = v256_paddq((Vec256)vector_12, (Vec256)vector_12);
    buffer_1[9] = value_95 - value_80;
    vector_16 = (Vec256)v256_psubq(vector_4, (Vec256)vector_8);
    vector_20 = (Vec256)v256_paddq((Vec256)vector_8, vector_4);
    value_132 = value_96;
    buffer_1[10] = value_96 - value_81;
    value_133 = value_97;
    buffer_1[11] = value_97 - value_82;
    value_134 = value_98;
    buffer_1[12] = value_98 - value_83;
    value_135 = value_99;
    buffer_1[13] = value_99 - value_84;
    value_137 = value_100;
    buffer_1[14] = value_100 - value_85;
    buffer_1[15] = value_101 - value_86;
    buffer_2[0] = &text_1[value_71];
    buffer_2[1] = value_87 + value_72;
    buffer_2[2] = value_88 + value_73;
    buffer_2[3] = value_89 + value_74;
    buffer_2[4] = value_90 + value_75;
    buffer_2[5] = value_91 + value_76;
    buffer_2[6] = value_92 + value_77;
    buffer_2[7] = value_93 + value_78;
    buffer_2[8] = value_94 + value_79;
    buffer_2[9] = value_95 + value_80;
    buffer_2[10] = value_96 + value_81;
    buffer_2[11] = value_97 + value_82;
    buffer_2[12] = value_98 + value_83;
    buffer_2[13] = value_99 + value_84;
    buffer_2[14] = value_100 + value_85;
    buffer_2[15] = value_101 + value_86;
    ed25519_field_multiply(pointer_1, buffer_1, &vector_13);
    ed25519_field_multiply(pointer_4, buffer_2, &vector_17);
    ed25519_field_multiply(pointer_6, &vector_17, &vector_13);
    return ed25519_field_multiply(pointer_5, buffer_1, buffer_2);
}

// Checks an Ed25519 signature and that the signed message is 32 bytes.
int64 verify_signed_digest(uint128 *pointer_1, uint128 *pointer_2) {
    int128 wide_1, wide_2, wide_3, wide_4;
    int open_signed_message;
    Vec256 vector_1, vector_2, vector_3;
    int64 value_1;
    uint8 s[320];

    wide_1 = pointer_1[1];
    wide_3 = pointer_1[3];
    wide_2 = pointer_1[2];
    *(uint128 *)vector_1.m256_f32 = *pointer_1;
    *(uint128 *)&vector_1.m256_f32[4] = wide_1;
    *(uint128 *)vector_2.m256_f32 = wide_2;
    *(uint128 *)&vector_2.m256_f32[4] = wide_3;
    wide_4 = pointer_2[1];
    *(uint128 *)vector_3.m256_f32 = *pointer_2;
    *(uint128 *)&vector_3.m256_f32[4] = wide_4;
    open_signed_message = ((int64 (*)())ed25519_open_signed_message)(s);
    return (open_signed_message == 0) & (uint8)(value_1 == 32);
}

extern _UNKNOWN __SET_PAIR__;
extern _UNKNOWN arg_1;

// Self tests SHA-1, base64, AES and RSA against known values. Careful: this C does not know where the original
// gets kr30_4, krC8_4 from; the ELF uses the exact code.
int64 test_airplay_crypto(void) {
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_23;
    uint64 value_1, value_3, value_4, value_5, value_13, value_15, value_16, value_17, value_31;
    uint32 value_2, value_14, value_25;
    int64 value_6, value_18, value_27, result, value_29, value_36, i;
    int value_7, value_8, value_9, value_10, value_11, value_12, value_19, value_20, value_21, value_22, value_23, value_24, value_28,
        value_30;
    int value_32, value_33, value_34, value_35, value_37, value_38, value_39, value_40, value_42, value_43, value_44, airport_rsa_key,
        base64_decode_2, rsa_oaep_decrypt_2;
    int value_49;
    char value_26, value_45, value_47;
    Vec256 vector_9, vector_10, vector_11, vector_12, vector_13, vector_14, vector_15, vector_16;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11;
    bool value_41, rsa_oaep_decrypt_3;
    Vec256 vector_17, vector_18, vector_19, vector_20, vector_21, vector_22;
    int32 value_46;
    uint32 value_48;
    Vec128 *pointer_1;
    Vec128 *pointer_2;
    void *pointer_3;
    void *pointer_4;
    Vec256 *pointer_5;
    uint8 buffer_1[256];
    uint8 buffer_2[176];
    Vec256 s1[12];
    uint8 buffer_3[34];
    uint8 buffer_4[61];

    // Never set in the original either: leftovers of the registers.
    value_2 = 0;
    value_14 = 0;
    value_46 = -1009589776;
    wide_9 = block_3480480;
    memset(&s1[3], 0, sizeof(Vec256));
    *(uint128 *)&s1[1].m256_f32[1] = 0u;
    *(uint128 *)&s1[1].m256_f32[5] = 0u;
    *(uint128 *)&s1[2].m256_f32[1] = 0u;
    *(uint128 *)&s1[2].m256_f32[5] = 0u;
    *(uint128 *)&s1[0].m256_f32[1] = 0u;
    *(uint128 *)&s1[0].m256_f32[5] = 0u;
    LOW32(s1[0].m256_f32[0]) = -2140970399;
    HIGH8(s1[1].m256_f32[7]) = 24;
    s1[1].m256_f32[6] = 0.0;
    *(float *)((char *)&s1[1].m256_f32[6] + 3) = 0.0;
    sha1_transform(&wide_9, s1);
    vector_1.m128i_i32[0] = wide_9;
    vector_1.m128i_i32[1] = wide_9;
    ((long (*)())__SET_PAIR__)(vector_2.m128i_u32[0], vector_1.m128i_u32[2], wide_9);
    value_1 = wide_9;
    vector_2.m128i_i32[1] = HIGH32(value_1);
    vector_1.m128i_i32[3] = value_1;
    ((long (*)())__SET_PAIR__)(value_2, vector_2.m128i_u32[2], *(uint64 *)((char *)&wide_9 + 4));
    value_3 = *(uint64 *)((char *)&wide_9 + 4);
    vector_3.m128i_i32[0] = HIGH32(value_3);
    vector_2.m128i_i32[3] = value_3;
    vector_3.m128i_i32[1] = DWORD2(wide_9);
    ((long (*)())__SET_PAIR__)(vector_4.m128i_u32[0], vector_3.m128i_u32[2], *((uint64 *)&wide_9 + 1));
    value_4 = *((uint64 *)&wide_9 + 1);
    vector_4.m128i_i32[1] = HIGH32(value_4);
    vector_3.m128i_i32[3] = value_4;
    vector_4.m128i_i32[2] = HIGH32(wide_9);
    vector_4.m128i_i32[3] = HIGH32(wide_9);
    pointer_1 = &vector_23;
    value_5 = 0;
    value_6 = 0x14145545554LL;
    vector_23 =
        v_pblendd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xC090603u), v_pshufb(vector_2, (Vec128)0xC090603u)),
                  v_punpckldq(v_pshufb(vector_3, (Vec128)0xC0906030C090603uLL), v_pshufb(vector_4, (Vec128)0xC0906030C090603uLL)), 12);
    vector_1.m128i_i32[0] = value_46;
    vector_1.m128i_i32[1] = value_46;
    vector_1.m128i_i32[2] = value_46;
    vector_1.m128i_i32[3] = value_46;
    value_48 = v_pshufb(vector_1, (Vec128)0xC090603u).m128i_u32[0];
    do {
        value_7 = aA9993e36470681[value_5];
        value_8 = value_7 + 268435408;
        value_9 = (value_7 | 0x20) + 268435369;
        if (_bittest64(&value_6, value_5))
            value_9 = value_8;
        value_10 = aA9993e36470681[value_5 + 1];
        value_11 = 16 * value_9;
        value_12 = (value_10 | 0x20) - 87;
        if (value_10 < 58)
            value_12 = value_10 - 48;
        if ((value_11 | value_12) != pointer_1->m128i_u8[0])
            return 1;
        value_5 += 2LL;
        pointer_1 = (Vec128 *)((char *)pointer_1 + 1);
    } while (value_5 != 40);
    value_46 = -1009589776;
    wide_9 = block_3480480;
    *(uint128 *)&s1[1].m256_f32[6] = 0u;
    *(uint128 *)&s1[2].m256_f32[2] = 0u;
    *(uint128 *)&s1[2].m256_f32[6] = 0u;
    *(uint128 *)&s1[3].m256_f32[2] = 0u;
    copy_memory(s1, "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq", 56);
    LOW8(s1[1].m256_f32[6]) = 0x80;
    *(uint64 *)&s1[3].m256_f32[6] = 0xC001000000000000LL;
    sha1_transform(&wide_9, s1);
    sha1_transform(&wide_9, &s1[2]);
    vector_5.m128i_i32[0] = wide_9;
    vector_5.m128i_i32[1] = wide_9;
    ((long (*)())__SET_PAIR__)(vector_6.m128i_u32[0], vector_5.m128i_u32[2], wide_9);
    value_13 = wide_9;
    vector_6.m128i_i32[1] = HIGH32(value_13);
    vector_5.m128i_i32[3] = value_13;
    ((long (*)())__SET_PAIR__)(value_14, vector_6.m128i_u32[2], *(uint64 *)((char *)&wide_9 + 4));
    value_15 = *(uint64 *)((char *)&wide_9 + 4);
    vector_7.m128i_i32[0] = HIGH32(value_15);
    vector_6.m128i_i32[3] = value_15;
    vector_7.m128i_i32[1] = DWORD2(wide_9);
    ((long (*)())__SET_PAIR__)(vector_8.m128i_u32[0], vector_7.m128i_u32[2], *((uint64 *)&wide_9 + 1));
    value_16 = *((uint64 *)&wide_9 + 1);
    vector_8.m128i_i32[1] = HIGH32(value_16);
    vector_7.m128i_i32[3] = value_16;
    vector_8.m128i_i32[2] = HIGH32(wide_9);
    vector_8.m128i_i32[3] = HIGH32(wide_9);
    pointer_2 = &vector_23;
    value_17 = 0;
    value_18 = 0x11414104555LL;
    vector_23 =
        v_pblendd(v_punpckldq(v_pshufb(vector_5, (Vec128)0xC090603u), v_pshufb(vector_6, (Vec128)0xC090603u)),
                  v_punpckldq(v_pshufb(vector_7, (Vec128)0xC0906030C090603uLL), v_pshufb(vector_8, (Vec128)0xC0906030C090603uLL)), 12);
    vector_5.m128i_i32[0] = value_46;
    vector_5.m128i_i32[1] = value_46;
    vector_5.m128i_i32[2] = value_46;
    vector_5.m128i_i32[3] = value_46;
    value_48 = v_pshufb(vector_5, (Vec128)0xC090603u).m128i_u32[0];
    do {
        value_19 = a84983e441c3bd2[value_17];
        value_20 = value_19 + 268435408;
        value_21 = (value_19 | 0x20) + 268435369;
        if (_bittest64(&value_18, value_17))
            value_21 = value_20;
        value_22 = a84983e441c3bd2[value_17 + 1];
        value_23 = 16 * value_21;
        value_24 = (value_22 | 0x20) - 87;
        if (value_22 < 58)
            value_24 = value_22 - 48;
        if ((value_23 | value_24) != pointer_2->m128i_u8[0])
            return 2;
        value_17 += 2LL;
        pointer_2 = (Vec128 *)((char *)pointer_2 + 1);
    } while (value_17 != 40);
    value_25 = 0;
    value_26 = 97;
    value_27 = 1;
    value_28 = 0;
    value_49 = 0;
    do {
        pointer_3 = memchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/", value_26, 0x41u);
        if ((uint8)value_26 > 0x3Du || (value_29 = 0x2000000100002600LL, !_bittest64(&value_29, (uint8)value_26))) {
            value_30 = value_49;
            pointer_4 = pointer_3;
            result = 3;
            if (!pointer_4)
                return result;
            value_25 =
                (value_25 << 6) | ((uint32)pointer_4 - AS(uint32, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"));
            if (value_28 < 2) {
                value_28 += 6;
            } else {
                if (value_49 > 299)
                    return result;
                value_28 -= 2;
                ++value_49;
                *((uint8 *)&wide_9 + value_30) = value_25 >> value_28;
            }
        }
        value_26 = aAgvsbg8[value_27++];
    } while (value_27 != 8);
    result = 3;
    if (value_49 == 5 && !((uint32)wide_9 ^ 0x6C6C6568 | BYTE4(wide_9) ^ 0x6F)) {
        *(uint64 *)s1[0].m256_f32 = 0x38476273564761LL;
        wide_11 = 0u;
        wide_10 = integrity_block_ab9380;
        *(uint128 *)vector_22.m256_f32 = integrity_block_ab5930;
        ((char (*)())aes_set_decrypt_key)(buffer_2, &wide_10, (uint32)wide_9 ^ 0x6C6C6568 | BYTE4(wide_9) ^ 0x6F, 0);
        pointer_5 = &vector_22;
        ((vec_f4 (*)())aes_cbc_decrypt)(buffer_2, &wide_11, &vector_22, 16);
        value_31 = -32;
        do {
            value_32 = (&arg_1)[value_31 + 32];
            value_33 = value_32 + 268435408;
            value_34 = (value_32 | 0x20) + 268435369;
            if (value_31 < 0xFFFFFFFFFFFFFFF4LL)
                value_34 = value_33;
            value_35 = (&arg_1)[value_31 + 33];
            value_36 = (uint32)(16 * value_34);
            value_37 = (value_35 | 0x20) - 87;
            if (value_35 < 58)
                value_37 = value_35 - 48;
            if (((uint32)value_36 | value_37) != LOW8(pointer_5->m256_f32[0]))
                return 4;
            pointer_5 = (Vec256 *)((char *)pointer_5 + 1);
            value_31 += 2LL;
        } while (value_31);
        wide_10 = integrity_block_ab88d0;
        wide_11 = integrity_block_ab9380;
        vector_9 = v256_permq(v256_pblendd(v256_pshufb((Vec256)integrity_block_34804c0, (Vec256)integrity_block_ae9140),
                                           v256_pshufb((Vec256)integrity_block_34804e0, (Vec256)integrity_block_ae9140), 204),
                              216);
        vector_10 = v256_permq(v256_pblendd(v256_pshufb((Vec256)integrity_block_34804c0, (Vec256)integrity_block_ae9360),
                                            v256_pshufb((Vec256)integrity_block_34804e0, (Vec256)integrity_block_ae9360), 204),
                               216);
        vector_11 = v256_paddb(vector_10, (Vec256)integrity_block_aeb4c0);
        vector_12 = v256_pcmpgtb(vector_9, (Vec256)integrity_block_aea560);
        *(uint64 *)&wide_1 = vector_12.m256i_i64[0] & 0x909090909090909LL;
        *((uint64 *)&wide_1 + 1) = vector_12.m256i_i64[1] & 0x909090909090909LL;
        *(uint64 *)&wide_2 = vector_12.m256i_i64[2] & 0x909090909090909LL;
        *((uint64 *)&wide_2 + 1) = vector_12.m256i_i64[3] & 0x909090909090909LL;
        *(uint128 *)vector_12.m256i_i8 = wide_1;
        *(uint128 *)&vector_12.m256i_u64[2] = wide_2;
        vector_13 = v256_pcmpgtb(vector_10, (Vec256)integrity_block_aea560);
        *(uint64 *)&wide_3 = vector_10.m256i_i64[0] | 0x2020202020202020LL;
        *((uint64 *)&wide_3 + 1) = vector_10.m256i_i64[1] | 0x2020202020202020LL;
        *(uint64 *)&wide_4 = vector_10.m256i_i64[2] | 0x2020202020202020LL;
        *((uint64 *)&wide_4 + 1) = vector_10.m256i_i64[3] | 0x2020202020202020LL;
        *(uint128 *)vector_10.m256i_i8 = wide_3;
        *(uint128 *)&vector_10.m256i_u64[2] = wide_4;
        vector_14 = v256_psllw(v256_paddb(vector_9, vector_12), 4);
        *(uint64 *)&wide_5 = vector_14.m256i_i64[0] & 0xF0F0F0F0F0F0F0F0LL;
        *((uint64 *)&wide_5 + 1) = vector_14.m256i_i64[1] & 0xF0F0F0F0F0F0F0F0LL;
        *(uint64 *)&wide_6 = vector_14.m256i_i64[2] & 0xF0F0F0F0F0F0F0F0LL;
        *((uint64 *)&wide_6 + 1) = vector_14.m256i_i64[3] & 0xF0F0F0F0F0F0F0F0LL;
        *(uint128 *)vector_14.m256i_i8 = wide_5;
        *(uint128 *)&vector_14.m256i_u64[2] = wide_6;
        vector_15 = v256_pblendvb(vector_11, v256_paddb(vector_10, (Vec256)integrity_block_aea020), vector_13);
        *(uint64 *)&wide_7 = vector_15.m256i_i64[0] | wide_5;
        *((uint64 *)&wide_7 + 1) = vector_15.m256i_i64[1] | vector_14.m256i_i64[1];
        *(uint64 *)&wide_8 = vector_15.m256i_i64[2] | wide_6;
        *((uint64 *)&wide_8 + 1) = vector_15.m256i_i64[3] | vector_14.m256i_i64[3];
        *(uint128 *)vector_16.m256i_i8 = wide_7;
        *(uint128 *)&vector_16.m256i_u64[2] = wide_8;
        *(uint128 *)vector_22.m256_f32 = wide_7;
        *(uint128 *)&vector_22.m256_f32[4] = wide_8;
        ((char (*)())aes_set_decrypt_key)(buffer_2, &wide_10, value_36, "00112233445566778899aabbccddeeff");
        ((vec_f4 (*)())aes_cbc_decrypt)(buffer_2, &wide_11, &vector_22, 32);
        for (i = 0; i != 32; ++i) {
            value_38 = a6bc1bee22e409f[2 * i];
            value_39 = value_38 + 268435408;
            value_40 = (value_38 | 0x20) + 268435369;
            value_41 = value_38 < 58;
            value_42 = a6bc1bee22e409f[2 * i + 1];
            if (value_41)
                value_40 = value_39;
            value_43 = 16 * value_40;
            value_44 = (value_42 | 0x20) - 87;
            if (value_42 < 58)
                value_44 = value_42 - 48;
            if ((value_43 | value_44) != *((uint8 *)vector_22.m256_f32 + i))
                return 5;
        }
        airport_rsa_key = load_airport_rsa_key();
        result = 6;
        if (!airport_rsa_key) {
            if (is_airport_key_loaded) {
                *(uint16 *)buffer_3 = 256;
                *(Vec256 *)buffer_4 = v256_pcmpeqd(vector_16, vector_16);
                *(Vec256 *)&buffer_3[2] = *(Vec256 *)buffer_4;
                vector_17 = *(Vec256 *)buffer_4;
                vector_18 = *(Vec256 *)buffer_4;
                vector_19 = *(Vec256 *)buffer_4;
                vector_20 = *(Vec256 *)buffer_4;
                *(Vec256 *)&buffer_4[29] = *(Vec256 *)buffer_4;
                value_45 = 0;
                vector_21 = integrity_block_aebbe0;
                rsa_private_operation(buffer_3, buffer_1);
            }
            base64_encode(buffer_1, 256, s1);
            result = 7;
            if (!strcmp((char *)s1, "2pHEtjoilAawOz5A6fWONZ2LYGADaaM5tNUWUCmpTCWVSPvgd4wLRblaT1L/GEw9oMXRZLE32J9tyldon7Naw5lYQscClJIP/"
                                    "jhGdUGusysfsXNSEj83gWaCdB8S7Bgx3kCNvjqPd6kEtPvYtF"
                                    "eBlFTWkdLwSeFv1jr+Q5/"
                                    "rEcQpdK4HbXKm6TxGhkgJxY6yjLZE2bw4mKOTvQLdjWn4yOI5GXgARrZ+k2wn+Bi6rEU9KWoLmej5MHR4Po1K6QFaNOSqrNBJF/"
                                    "3Je/fS1udnpNEoPz1WsJISUeLS"
                                    "fEqAPdLlVr3KGmeWc8jxsCKTr3/XXbSCG0z9Rn9hC3sEQiOuPQ")) {
                base64_decode_2 =
                    base64_decode("SbvgnnbjpU9NmWIpbsOOF7+psDDUZTEH9GGFsen9rbXwL97A0veJFlUPByh99IKVBy8/"
                                  "J7mixE1xIorx4ljBkynkTqNPVhtJQpBCyDg3aAT1IYJ2idmtw5KUWXoriA/L25/L3IiKw16phpa4"
                                  "V7gIdE2DZbdMtNR+lL7PJ7hqzuECCJBpH0fxEEaK/yp41qIEBOV+IcNx2EDuKK8v8b3sARU1jzDycVKGqK1ozJJ6IKmQ5q1wlF4iF0H/"
                                  "3oUUvQW8id/PePPUI14HTqOn2cNfaGBljAQ90/Z6"
                                  "VQDmCwcQLDcpEgqZR4/QD5caMZFGqquClmigzKppT3oM8mveQWSZrA==",
                                  (int64)&wide_9, 300);
                result = 8;
                if (base64_decode_2 == 256) {
                    rsa_oaep_decrypt_2 = rsa_oaep_decrypt(&wide_9, (int)buffer_3, 32);
                    result = 9;
                    if (rsa_oaep_decrypt_2 == 16) {
                        if (v_ptestz((Vec128)(*(uint128 *)buffer_3 ^ integrity_block_ab9190),
                                     (Vec128)(*(uint128 *)buffer_3 ^ integrity_block_ab9190))) {
                            value_47 ^= 1u;
                            rsa_oaep_decrypt_3 = (int)rsa_oaep_decrypt(&wide_9, (int)buffer_3, 32) < 0;
                            result = 10;
                            if (rsa_oaep_decrypt_3)
                                return 0;
                        }
                    }
                }
            }
        }
    }
    return result;
}

// ============================================================================
//  Built Again For Game 1.003.001
// ============================================================================

// Hashes a buffer with SHA-256 in one call.
int64 compute_sha256_81970(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 value_1;
    Vec256 vector_1;
    int value_2;

    value_1 = 0;
    value_2 = 0;
    vector_1 = block_ae98e0;
    update_sha256_836a0(&value_1, arg_1, arg_2);
    return ((int64 (*)())finish_sha256_839d0)(&value_1, arg_3, -1.56712498683446e-22);
}

extern Vec256 ymmword_AEBBA0;

// Probably: builds 32 bytes by XORing built in constants into the output.
void decode_hidden_32_bytes_819d0(uint128 *pointer_1) {
    int128 wide_1, wide_2, wide_3, wide_4;

    LOW32(wide_1) = -1983935474;
    DWORD1(wide_1) = -427851792;
    DWORD2(wide_1) = 1050388346;
    HIGH32(wide_1) = 1372602727;
    wide_2 = wide_1;
    LOW32(wide_3) = 375006736;
    DWORD1(wide_3) = 1785619114;
    DWORD2(wide_3) = -1658595420;
    HIGH32(wide_3) = 924441178;
    wide_4 = wide_3;
    *pointer_1 = JOIN128(*((uint64 *)&wide_2 + 1), wide_1) ^ *(uint128 *)ymmword_AEBBA0.m256_f32;
    pointer_1[1] = JOIN128(*((uint64 *)&wide_4 + 1), wide_3) ^ *(uint128 *)&ymmword_AEBBA0.m256_f32[4];
}

// Finds the seal section in the carried menu image and copies out its checked record.
int64 read_menu_seal_record_81a40(uint32 *pointer_1) {
    int64 result, value_4;
    uint64 value_1, value_2, value_3, value_5, value_6, value_8, value_9;
    bool value_7;
    char *text_1;
    char *text_2;

    result = 2;
    text_1 = (char *)&data_e1bac0 + unk_E1BAE8;
    value_1 = *(uint64 *)((char *)&data_e1bac0 + unk_E1BAE8 + 920);
    value_2 = *(uint64 *)((char *)&data_e1bac0 + unk_E1BAE8 + 928);
    value_3 = (uint8 *)(&data_10ea3c8) - (uint8 *)(&data_e1bac0);
    if ((uint8 *)(&data_10ea3c8) - (uint8 *)(&data_e1bac0) >= value_1 &&
        value_2 <= (uint8 *)(&data_10ea3c8) - (uint8 *)(&data_e1bac0) - value_1) {
        text_2 = (char *)&data_e1bac0 + value_1;
        value_4 = 0;
        while (1) {
            value_5 = *(uint32 *)((char *)&data_e1bac0 + unk_E1BAE8 + value_4);
            if (value_2 > value_5 && value_2 - value_5 >= 0xE &&
                !(*(uint64 *)&text_2[value_5] ^ 0x6164696E6F656C2ELL | *(uint64 *)&text_2[value_5 + 6] ^ 0x6C6165735F6164LL))
                break;
            value_4 += 64;
            if (value_4 == 960)
                return result;
        }
        value_6 = *(uint64 *)&text_1[value_4 + 24];
        value_7 = value_3 < value_6;
        value_8 = value_3 - value_6;
        if (*(uint32 *)&text_1[value_4 + 4] == 1) {
            value_9 = *(uint64 *)&text_1[value_4 + 32];
            if (value_9 >= 0x1E8 && !value_7 && value_9 <= value_8) {
                memcpy(pointer_1, (char *)&data_e1bac0 + value_6, 0x1E8u);
                result = 3;
                if (*pointer_1 == 1279346003 && pointer_1[1] == 1)
                    return 3 * (uint32)(pointer_1[14] >= 9u);
            }
        }
    }
    return result;
}

// Probably: checks the menu image's section count and stored values against the seal.
int64 verify_menu_seal_record_81b80(int64 arg_1, int64 arg_2) {
    int64 result, i, value_1, j;
    int128 wide_1, wide_2;
    int value_2, value_4;
    uint8 value_3;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12;
    char *text_1;
    uint8 *pointer_1;

    result = 4;
    if (AT(uint32, arg_1, 56) == 4) {
        memset(&vector_12, 0, sizeof(vector_12));
        memset(&vector_11, 0, sizeof(vector_11));
        memset(&vector_10, 0, sizeof(vector_10));
        memset(&vector_9, 0, sizeof(vector_9));
        memset(&vector_8, 0, sizeof(vector_8));
        memset(&vector_7, 0, sizeof(vector_7));
        memset(&vector_6, 0, sizeof(vector_6));
        memset(&vector_5, 0, sizeof(vector_5));
        memset(&vector_4, 0, sizeof(vector_4));
        memset(&vector_3, 0, sizeof(vector_3));
        memset(&vector_2, 0, sizeof(vector_2));
        memset(&vector_1, 0, sizeof(vector_1));
        text_1 = (char *)&data_e1bac0 + unk_E1BAE0;
        for (i = 0; i != 48; i += 12) {
            wide_1 = AT(uint128, text_1, 8);
            wide_2 = *((uint128 *)text_1 + 2);
            *(uint64 *)&vector_1.m256_f32[i] = *(uint64 *)text_1;
            value_1 = *((uint64 *)text_1 + 6);
            text_1 += 56;
            *(uint128 *)&vector_1.m256_f32[i + 2] = wide_1;
            *(uint128 *)&vector_1.m256_f32[i + 6] = wide_2;
            *(uint64 *)&vector_2.m256_f32[i + 2] = value_1;
        }
        value_2 = 0;
        for (j = 0; j != 192; ++j) {
            value_3 = *((uint8 *)vector_1.m256_f32 + j) ^ *(uint8 *)(arg_1 + 64 + j);
            value_4 = value_2 | value_3;
            value_2 = value_4;
        }
        result = 5;
        if (!value_4) {
            pointer_1 = (uint8 *)(arg_1 + 448);
            result = 6;
            if (!((uint8)(arg_2 ^ *pointer_1) | (uint8)(BYTE1(arg_2) ^ pointer_1[1]) | (uint8)(BYTE2(arg_2) ^ pointer_1[2]) |
                  (uint8)(BYTE3(arg_2) ^ pointer_1[3]) | (uint8)(BYTE4(arg_2) ^ pointer_1[4]) | (uint8)(BYTE5(arg_2) ^ pointer_1[5]) |
                  (uint8)(BYTE6(arg_2) ^ pointer_1[6]) | (uint8)(HIGH8(arg_2) ^ pointer_1[7])))
                return 0;
        }
    }
    return result;
}

// Feeds more data into a running SHA-256 hash.
int64 update_sha256_836a0(void *pointer_1, int64 arg_1, int64 arg_2) {
    int64 result, value_3, i, value_16;
    uint64 value_1, value_2, value_15, value_17;
    Vec128 vector_1, vector_2, vector_7, vector_8, vector_13, vector_14, vector_15;
    Vec256 vector_3, vector_4, vector_5, vector_6, vector_9, vector_10, vector_11, vector_12;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9;
    int32 value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13;
    int value_14;
    char *text_1;
    uint128 buffer_1[16];
    uint32 buffer_2[2];

    *(uint64 *)pointer_1 += arg_2;
    if (arg_2) {
        LOW32(result) = *((uint32 *)pointer_1 + 26);
        value_1 = arg_2;
        text_1 = (char *)pointer_1 + 40;
        do {
            value_2 = (uint32)(64 - result);
            if (value_1 < value_2)
                value_2 = value_1;
            memcpy(&text_1[(uint32)result], (void *)arg_1, value_2);
            result = (uint32)(value_2 + *((uint32 *)pointer_1 + 26));
            *((uint32 *)pointer_1 + 26) = result;
            if ((uint32)result == 64) {
                vector_1 = *(Vec128 *)((char *)pointer_1 + 40);
                vector_2 = *(Vec128 *)((char *)pointer_1 + 56);
                value_3 = 16;
                value_17 = value_2;
                value_16 = arg_1;
                value_15 = value_1;
                vector_3 = v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xF0B0703u), v_pshufb(vector_2, (Vec128)0xF0B0703u)));
                vector_4 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xD090501u), v_pshufb(vector_2, (Vec128)0xD090501u))), 16);
                vector_5 = v256_pslld(*(Vec256 *)((char *)pointer_1 + 40), 24);
                *(uint64 *)&wide_1 = vector_4.m256i_i64[0] | vector_5.m256i_i64[0];
                *((uint64 *)&wide_1 + 1) = vector_4.m256i_i64[1] | vector_5.m256i_i64[1];
                *(uint64 *)&wide_2 = vector_4.m256i_i64[2] | vector_5.m256i_i64[2];
                *((uint64 *)&wide_2 + 1) = vector_4.m256i_i64[3] | vector_5.m256i_i64[3];
                *(uint128 *)vector_5.m256i_i8 = wide_1;
                *(uint128 *)&vector_5.m256i_u64[2] = wide_2;
                vector_6 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xE0A0602u), v_pshufb(vector_2, (Vec128)0xE0A0602u))), 8);
                *(uint64 *)&wide_3 = vector_6.m256i_i64[0] | vector_3.m256i_i64[0];
                *((uint64 *)&wide_3 + 1) = vector_6.m256i_i64[1] | vector_3.m256i_i64[1];
                *(uint64 *)&wide_4 = vector_6.m256i_i64[2] | vector_3.m256i_i64[2];
                *((uint64 *)&wide_4 + 1) = vector_6.m256i_i64[3] | vector_3.m256i_i64[3];
                *(uint128 *)vector_3.m256i_i8 = wide_3;
                *(uint128 *)&vector_3.m256i_u64[2] = wide_4;
                buffer_1[0] = JOIN128(vector_5.m256i_u64[1], wide_1) | JOIN128(vector_3.m256i_u64[1], wide_3);
                buffer_1[1] = JOIN128(vector_5.m256i_u64[3], wide_2) | JOIN128(vector_3.m256i_u64[3], wide_4);
                vector_7 = *(Vec128 *)((char *)pointer_1 + 72);
                vector_8 = *(Vec128 *)((char *)pointer_1 + 88);
                *(Vec128 *)vector_5.m256i_i8 = vector_7;
                *(Vec128 *)&vector_5.m256i_u64[2] = vector_8;
                vector_9 = v256_pmovzxbd(v_punpckldq(v_pshufb(vector_7, (Vec128)0xF0B0703u), v_pshufb(vector_8, (Vec128)0xF0B0703u)));
                vector_10 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_7, (Vec128)0xD090501u), v_pshufb(vector_8, (Vec128)0xD090501u))), 16);
                vector_11 = v256_pslld(
                    v256_pmovzxbd(v_punpckldq(v_pshufb(vector_7, (Vec128)0xE0A0602u), v_pshufb(vector_8, (Vec128)0xE0A0602u))), 8);
                *(uint64 *)&wide_5 = vector_11.m256i_i64[0] | vector_9.m256i_i64[0];
                *((uint64 *)&wide_5 + 1) = vector_11.m256i_i64[1] | vector_9.m256i_i64[1];
                *(uint64 *)&wide_6 = vector_11.m256i_i64[2] | vector_9.m256i_i64[2];
                *((uint64 *)&wide_6 + 1) = vector_11.m256i_i64[3] | vector_9.m256i_i64[3];
                *(uint128 *)vector_9.m256i_i8 = wide_5;
                *(uint128 *)&vector_9.m256i_u64[2] = wide_6;
                vector_12 = v256_pslld(vector_5, 24);
                *(uint64 *)&wide_7 = vector_10.m256i_i64[0] | vector_12.m256i_i64[0];
                *((uint64 *)&wide_7 + 1) = vector_10.m256i_i64[1] | vector_12.m256i_i64[1];
                *(uint64 *)&wide_8 = vector_10.m256i_i64[2] | vector_12.m256i_i64[2];
                *((uint64 *)&wide_8 + 1) = vector_10.m256i_i64[3] | vector_12.m256i_i64[3];
                *(uint128 *)vector_12.m256i_i8 = wide_7;
                *(uint128 *)&vector_12.m256i_u64[2] = wide_8;
                *(uint64 *)&wide_9 = wide_7 | wide_5;
                *((uint64 *)&wide_9 + 1) = vector_12.m256i_i64[1] | vector_9.m256i_i64[1];
                buffer_1[2] = wide_9;
                buffer_1[3] = JOIN128(vector_12.m256i_u64[3], wide_8) | JOIN128(vector_9.m256i_u64[3], wide_6);
                do {
                    *((uint32 *)buffer_1 + value_3) =
                        (__ROR4__(buffer_2[value_3 - 82], 17) ^ __ROR4__(buffer_2[value_3 - 82], 19) ^ (buffer_2[value_3 - 82] >> 10)) +
                        buffer_2[value_3 - 87] + buffer_2[value_3 - 96] +
                        (__ROR4__(buffer_2[value_3 - 95], 7) ^ __ROR4__(buffer_2[value_3 - 95], 18) ^ (buffer_2[value_3 - 95] >> 3));
                    ++value_3;
                } while (value_3 != 64);
                vector_13 = *(Vec128 *)((char *)pointer_1 + 24);
                value_4 = *((uint32 *)pointer_1 + 2);
                value_5 = *((uint32 *)pointer_1 + 3);
                value_6 = *((uint32 *)pointer_1 + 4);
                value_7 = *((uint32 *)pointer_1 + 5);
                value_8 = *((uint32 *)pointer_1 + 6);
                value_9 = *((uint32 *)pointer_1 + 7);
                value_10 = *((uint32 *)pointer_1 + 8);
                value_11 = *((uint32 *)pointer_1 + 9);
                for (i = 0; i != 256; i += 4) {
                    value_12 = value_11;
                    value_11 = value_10;
                    value_10 = value_9;
                    value_9 = value_8;
                    value_13 = value_7;
                    value_7 = value_6;
                    value_6 = value_5;
                    value_5 = value_4;
                    value_14 = *(uint32 *)((char *)buffer_1 + i) + *(uint32 *)((char *)&integrity_data_b48620 + i) +
                               (__ROR4__(value_9, 6) ^ __ROR4__(value_9, 11) ^ __ROR4__(value_9, 25)) + value_12 +
                               (value_9 & value_10 | value_11 & ~value_9);
                    value_8 = value_14 + value_13;
                    value_4 = value_14 + (__ROR4__(value_4, 2) ^ __ROR4__(value_4, 13) ^ __ROR4__(value_4, 22)) +
                              (value_4 & (value_6 ^ value_7) ^ value_6 & value_7);
                }
                vector_14.m128i_i32[0] = value_4;
                value_1 = value_15;
                arg_1 = value_16;
                value_2 = value_17;
                vector_14.m128i_i32[1] = value_5;
                vector_14.m128i_i32[2] = value_6;
                vector_14.m128i_i32[3] = value_7;
                *(Vec128 *)((char *)pointer_1 + 8) = v_paddd(vector_14, *(Vec128 *)((char *)pointer_1 + 8));
                vector_15.m128i_i32[0] = value_8;
                result = 0;
                vector_15.m128i_i32[1] = value_9;
                vector_15.m128i_i32[2] = value_10;
                text_1 = (char *)pointer_1 + 40;
                vector_15.m128i_i32[3] = value_11;
                *(Vec128 *)((char *)pointer_1 + 24) = v_paddd(vector_15, vector_13);
                *((uint32 *)pointer_1 + 26) = 0;
            }
            arg_1 += value_2;
            value_1 -= value_2;
        } while (value_1);
    }
    return result;
}

// Pads the SHA-256 state and writes out the 32 byte digest.
int64 finish_sha256_839d0(int64 *pointer_1, uint8 *pointer_2) {
    int64 value_1, result;
    uint64 value_2;
    uint8 buffer_1[33];

    value_1 = *pointer_1;
    buffer_1[0] = 0x80;
    update_sha256_836a0(pointer_1, buffer_1, 1);
    buffer_1[0] = 0;
    while (*((uint32 *)pointer_1 + 26) != 56)
        update_sha256_836a0(pointer_1, buffer_1, 1);
    value_2 = swap_bytes64(8 * value_1);
    update_sha256_836a0(pointer_1, &value_2, 8);
    *pointer_2 = *((uint8 *)pointer_1 + 11);
    pointer_2[1] = *((uint8 *)pointer_1 + 10);
    pointer_2[2] = *((uint8 *)pointer_1 + 9);
    pointer_2[3] = *((uint8 *)pointer_1 + 8);
    pointer_2[4] = *((uint8 *)pointer_1 + 15);
    pointer_2[5] = *((uint8 *)pointer_1 + 14);
    pointer_2[6] = *((uint8 *)pointer_1 + 13);
    pointer_2[7] = *((uint8 *)pointer_1 + 12);
    pointer_2[8] = *((uint8 *)pointer_1 + 19);
    pointer_2[9] = *((uint8 *)pointer_1 + 18);
    pointer_2[10] = *((uint8 *)pointer_1 + 17);
    pointer_2[11] = *((uint8 *)pointer_1 + 16);
    pointer_2[12] = *((uint8 *)pointer_1 + 23);
    pointer_2[13] = *((uint8 *)pointer_1 + 22);
    pointer_2[14] = *((uint8 *)pointer_1 + 21);
    pointer_2[15] = *((uint8 *)pointer_1 + 20);
    pointer_2[16] = *((uint8 *)pointer_1 + 27);
    pointer_2[17] = *((uint8 *)pointer_1 + 26);
    pointer_2[18] = *((uint8 *)pointer_1 + 25);
    pointer_2[19] = *((uint8 *)pointer_1 + 24);
    pointer_2[20] = *((uint8 *)pointer_1 + 31);
    pointer_2[21] = *((uint8 *)pointer_1 + 30);
    pointer_2[22] = *((uint8 *)pointer_1 + 29);
    pointer_2[23] = *((uint8 *)pointer_1 + 28);
    pointer_2[24] = *((uint8 *)pointer_1 + 35);
    pointer_2[25] = *((uint8 *)pointer_1 + 34);
    pointer_2[26] = *((uint8 *)pointer_1 + 33);
    pointer_2[27] = *((uint8 *)pointer_1 + 32);
    pointer_2[28] = *((uint8 *)pointer_1 + 39);
    pointer_2[29] = *((uint8 *)pointer_1 + 38);
    pointer_2[30] = *((uint8 *)pointer_1 + 37);
    result = *((uint8 *)pointer_1 + 36);
    pointer_2[31] = result;
    return result;
}
