// ============================================================================
//  Online Crypto
//  Encryption of the online traffic (X25519, ChaCha20-Poly1305), SHA-1 and
//  the BearSSL library for TLS.
//
//  In this file:
//    Session Encryption                           14
//    TLS Client                                   13
//    TLS Engine                                   32
//    Record Ciphers                               32
//    Keys And Random                              23
//    Hash Functions                               36
//    RSA And Big Numbers                          18
//    Elliptic Curves                              43
//    AES DES ChaCha                               49
//    Built Again For Game 1.003.001               12
// ============================================================================

#include "functions.h"

// ============================================================================
//  Session Encryption
// ============================================================================

// Converts a hex string into bytes.
void decode_hex_bytes(void *pointer_1, int64 text) {
    char value_1, value_3, value_4, value_5, value_7;
    int64 value_2;
    bool value_6;

    value_1 = *(uint8 *)text;
    if (*(uint8 *)text) {
        value_2 = 0;
        do {
            value_3 = *(uint8 *)(text + 2 * value_2 + 1);
            if (!value_3)
                break;
            value_4 = value_1 + 9 * (value_1 >= 58);
            value_5 = value_3 - 48;
            value_6 = value_3 < 58;
            value_7 = (value_3 | 0x20) - 87;
            if (value_6)
                value_7 = value_5;
            *((uint8 *)pointer_1 + value_2) = value_7 | (16 * value_4);
            value_1 = *(uint8 *)(text + 2 * value_2++ + 2);
        } while (value_1);
    }
}

// Compares a byte buffer with the value of a hex string.
int64 matches_hex_bytes(const void *pointer_1, char *text) {
    char value_1, value_2, value_3, value_4, value_6;
    int64 i;
    bool value_5;
    uint8 s2[128];

    value_1 = *text;
    for (i = 0; value_1; value_1 = text[2 * i++ + 2]) {
        value_2 = text[2 * i + 1];
        if (!value_2)
            break;
        value_3 = value_1 + 9 * (value_1 >= 58);
        value_4 = value_2 - 48;
        value_5 = value_2 < 58;
        value_6 = (value_2 | 0x20) - 87;
        if (value_5)
            value_6 = value_4;
        s2[i] = value_6 | (16 * value_3);
    }
    return memcmp(pointer_1, s2, (int)i) == 0;
}

// Computes an X25519 shared secret or public key.
int64 x25519_scalar_multiply(int64 *pointer_1, uint128 *pointer_2, int64 text) {
    int64 value_1, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14, value_15, value_17,
        value_18;
    int64 multiply, value_44, value_52, value_54, value_55, value_56, value_57, value_58, value_59, value_60, value_61, value_62, value_63,
        value_64;
    int64 value_65, value_66, value_70, value_71;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14, wide_17;
    int128 wide_18, wide_20, wide_21, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28, wide_29, wide_30, wide_31, wide_32, wide_33;
    int128 wide_36, wide_37, wide_38, wide_39, wide_42, wide_43, wide_44, wide_45, wide_46, wide_48, wide_49, wide_50, wide_51, wide_52;
    int128 wide_53, wide_54;
    uint64 value_2, value_3, value_19, value_20, value_22, value_24, value_26, value_28, value_30, value_32, value_34, value_35, value_37,
        value_39;
    uint64 value_41, value_43, value_45, value_46, value_48, value_49, value_51, value_67;
    uint32 value_4;
    uint128 wide_8, wide_15, wide_16, wide_19, wide_22, wide_34, wide_35, wide_40, wide_41, wide_47;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec256 vector_15, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23, vector_24, vector_25,
        vector_26;
    double amount_1, amount_2;
    int value_16;
    int64 value_21, value_23, value_25, value_27, value_29, value_31, value_33, value_36, value_38, value_40, value_42, value_47, value_53,
        value_68;
    int64 value_69;
    char value_50;
    int64 *pointer_3;
    uint64 buffer_1[6];
    int64 *pointer_4;

    value_54 = 0;
    value_55 = 0;
    value_57 = 0;
    pointer_4 = pointer_1;
    value_1 = 0;
    *(uint128 *)&vector_6.m256_f32[4] = 0u;
    *(uint128 *)&vector_9.m256_f32[4] = 0u;
    *(uint128 *)vector_6.m256_f32 = 1u;
    memset(&vector_7, 0, sizeof(vector_7));
    *(uint128 *)vector_9.m256_f32 = 1u;
    wide_1 = pointer_2[1];
    *(uint128 *)vector_11.m256_f32 = *pointer_2;
    *(uint128 *)&vector_11.m256_f32[4] = wide_1;
    LOW8(vector_11.m256_f32[0]) &= 0xF8u;
    HIGH8(vector_11.m256_f32[7]) = HIGH8(vector_11.m256_f32[7]) & 0x3F | 0x40;
    value_2 = *(uint64 *)text;
    value_3 = AT(uint64, text, 8);
    wide_2 = AT(uint128, text, 16);
    value_68 = _bzhi_u64(value_2, 51);
    *(uint64 *)&wide_3 = _bzhi_u64((value_2 >> 51) | (value_3 << 13), 51);
    *((uint64 *)&wide_3 + 1) = _bzhi_u64((value_3 >> 38) | ((uint64)wide_2 << 26), 51);
    wide_54 = wide_3;
    value_56 = (*((uint64 *)&wide_2 + 1) >> 12) & 0x7FFFFFFFFFFFFLL;
    value_4 = 254;
    value_69 = _bzhi_u64(wide_2 >> 25, 51);
    value_70 = value_56;
    *(uint128 *)&vector_8.m256_f32[2] = wide_3;
    *(uint64 *)vector_8.m256_f32 = value_68;
    *(uint64 *)&vector_8.m256_f32[6] = value_69;
    do {
        LOW32(value_67) = value_4;
        wide_4 = *(uint128 *)vector_8.m256_f32;
        wide_5 = *(uint128 *)&vector_8.m256_f32[4];
        value_5 = value_1;
        wide_6 = *(uint128 *)vector_6.m256_f32;
        wide_7 = *(uint128 *)&vector_6.m256_f32[4];
        value_1 = (*((uint8 *)vector_11.m256_f32 + (value_4 >> 3)) >> (value_4 & 7)) & 1;
        vector_21 = vector_8;
        *(uint64 *)&wide_10 = *(uint64 *)&vector_8.m256_f32[4] ^ *(uint64 *)&vector_6.m256_f32[4];
        *((uint64 *)&wide_10 + 1) = *((uint64 *)&wide_5 + 1) ^ *((uint64 *)&wide_7 + 1);
        wide_8 = JOIN128(*((uint64 *)&wide_4 + 1), *(uint64 *)vector_8.m256_f32) ^
                 JOIN128(*((uint64 *)&wide_6 + 1), *(uint64 *)vector_6.m256_f32);
        wide_9 = wide_10;
        value_6 = -(value_1 ^ value_5);
        value_7 = value_6 & (value_54 ^ value_56);
        value_8 = value_7 ^ value_54;
        value_9 = value_56 ^ value_7;
        value_10 = value_6 & (value_55 ^ value_57);
        value_11 = value_10 ^ value_55;
        value_12 = value_57 ^ value_10;
        *(uint64 *)&wide_13 = wide_8 & value_6;
        *((uint64 *)&wide_13 + 1) = *((uint64 *)&wide_8 + 1) & value_6;
        *(uint64 *)&wide_14 = (*(uint64 *)&vector_8.m256_f32[4] ^ *(uint64 *)&vector_6.m256_f32[4]) & value_6;
        *((uint64 *)&wide_14 + 1) = *((uint64 *)&wide_9 + 1) & value_6;
        wide_11 = wide_13;
        wide_12 = wide_14;
        buffer_1[4] = value_11 + value_8;
        wide_16 = JOIN128(*((uint64 *)&wide_12 + 1), wide_14) ^ JOIN128(*((uint64 *)&wide_7 + 1), *(uint64 *)&vector_6.m256_f32[4]);
        wide_15 = JOIN128(*((uint64 *)&wide_11 + 1), wide_13) ^ JOIN128(*((uint64 *)&wide_6 + 1), *(uint64 *)vector_6.m256_f32);
        *(uint128 *)vector_20.m256_f32 = wide_13;
        *(uint128 *)&vector_20.m256_f32[4] = wide_14;
        wide_17 = *(uint128 *)vector_9.m256_f32;
        wide_18 = *(uint128 *)&vector_9.m256_f32[4];
        *(uint128 *)vector_22.m256_f32 = wide_15;
        *(uint128 *)&vector_22.m256_f32[4] = wide_16;
        *(uint128 *)vector_6.m256_f32 = wide_15;
        *(uint128 *)&vector_6.m256_f32[4] = wide_16;
        wide_19 = wide_16;
        wide_20 = *(uint128 *)vector_7.m256_f32;
        wide_21 = *(uint128 *)&vector_7.m256_f32[4];
        vector_23 = vector_9;
        *(uint64 *)&wide_24 = *(uint64 *)&vector_9.m256_f32[4] ^ *(uint64 *)&vector_7.m256_f32[4];
        *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_18 + 1) ^ *((uint64 *)&wide_21 + 1);
        wide_22 = JOIN128(*((uint64 *)&wide_17 + 1), *(uint64 *)vector_9.m256_f32) ^
                  JOIN128(*((uint64 *)&wide_20 + 1), *(uint64 *)vector_7.m256_f32);
        wide_23 = wide_24;
        *(uint64 *)&wide_27 = wide_22 & value_6;
        *((uint64 *)&wide_27 + 1) = *((uint64 *)&wide_22 + 1) & value_6;
        *(uint64 *)&wide_28 = (*(uint64 *)&vector_9.m256_f32[4] ^ *(uint64 *)&vector_7.m256_f32[4]) & value_6;
        *((uint64 *)&wide_28 + 1) = *((uint64 *)&wide_23 + 1) & value_6;
        wide_25 = wide_27;
        wide_26 = wide_28;
        *(uint64 *)&wide_29 = wide_27 ^ *(uint64 *)vector_7.m256_f32;
        *((uint64 *)&wide_29 + 1) = *((uint64 *)&wide_25 + 1) ^ *((uint64 *)&wide_20 + 1);
        *(uint128 *)vector_26.m256_f32 = wide_27;
        *(uint128 *)&vector_26.m256_f32[4] = wide_28;
        *(uint128 *)vector_25.m256_f32 = wide_29;
        *(uint128 *)vector_7.m256_f32 = wide_29;
        *(uint128 *)&vector_7.m256_f32[4] =
            JOIN128(*((uint64 *)&wide_26 + 1), wide_28) ^ JOIN128(*((uint64 *)&wide_21 + 1), *(uint64 *)&vector_7.m256_f32[4]);
        *(uint128 *)&vector_25.m256_f32[4] = *(uint128 *)&vector_7.m256_f32[4];
        buffer_1[0] = wide_15 + wide_29;
        buffer_1[1] = *((uint64 *)&wide_15 + 1) + (*((uint64 *)&wide_25 + 1) ^ *((uint64 *)&wide_20 + 1));
        buffer_1[2] = wide_19 + *(uint64 *)&vector_7.m256_f32[4];
        buffer_1[3] = *((uint64 *)&wide_19 + 1) + *(uint64 *)&vector_7.m256_f32[6];
        ((int64 (*)())fe25519_multiply)(&vector_13, buffer_1, *(double *)&vector_7.m256_f32[4], *(double *)&wide_27);
        vector_19 = (Vec256)v256_paddq(v256_psubq((Vec256)vector_22, (Vec256)vector_25), (Vec256)online_crypto_block_aec840);
        value_66 = value_8 + 0x1FFFFFFFFFFFFCLL - value_11;
        ((int64 (*)())fe25519_multiply)(&vector_12, &vector_19, *(double *)vector_19.m256_f32, 4.450147717014365e-308);
        vector_1 = vector_26;
        value_13 = value_60;
        *(uint128 *)vector_1.m256_f32 =
            JOIN128(*(uint64 *)&vector_1.m256_f32[2], *(uint64 *)vector_26.m256_f32) ^ *(uint128 *)vector_23.m256_f32;
        *(uint128 *)&vector_1.m256_f32[4] =
            JOIN128(*(uint64 *)&vector_1.m256_f32[6], *(uint64 *)&vector_26.m256_f32[4]) ^ *(uint128 *)&vector_23.m256_f32[4];
        vector_22 = vector_13;
        vector_9 = vector_1;
        vector_18 = (Vec256)v256_paddq(v256_psubq((Vec256)vector_13, (Vec256)vector_12), (Vec256)online_crypto_block_aec840);
        vector_2 = vector_20;
        value_65 = value_60 + 0x1FFFFFFFFFFFFCLL - value_59;
        *(uint128 *)vector_2.m256_f32 =
            JOIN128(*(uint64 *)&vector_2.m256_f32[2], *(uint64 *)vector_20.m256_f32) ^ *(uint128 *)vector_21.m256_f32;
        *(uint128 *)&vector_2.m256_f32[4] =
            JOIN128(*(uint64 *)&vector_2.m256_f32[6], *(uint64 *)&vector_20.m256_f32[4]) ^ *(uint128 *)&vector_21.m256_f32[4];
        vector_3 = (Vec256)v256_paddq((Vec256)vector_1, (Vec256)vector_2);
        vector_8 = vector_2;
        vector_4 = (Vec256)v256_paddq(v256_psubq((Vec256)vector_2, (Vec256)vector_1), (Vec256)online_crypto_block_aec840);
        vector_17 = vector_3;
        value_64 = value_12 + value_9;
        vector_16 = vector_4;
        value_63 = value_9 + 0x1FFFFFFFFFFFFCLL - value_12;
        ((int64 (*)())fe25519_multiply)(&vector_15, &vector_16, *(double *)vector_4.m256_f32, *(double *)vector_1.m256_f32);
        ((int64 (*)())fe25519_multiply)(&vector_14, &vector_17, *(double *)vector_4.m256_f32, *(double *)vector_1.m256_f32);
        amount_1 = *(double *)vector_15.m256_f32;
        value_14 = value_62;
        value_15 = value_61;
        value_58 = value_61 + value_62;
        vector_21 = vector_14;
        vector_20 = vector_15;
        vector_10 = (Vec256)v256_paddq((Vec256)vector_14, (Vec256)vector_15);
        ((int64 (*)())fe25519_multiply)(&vector_8, &vector_10, *(double *)vector_10.m256_f32, *(double *)vector_15.m256_f32);
        vector_5 = (Vec256)v256_paddq(v256_psubq((Vec256)vector_20, (Vec256)vector_21), (Vec256)online_crypto_block_aec840);
        vector_10 = vector_5;
        value_58 = value_14 + 0x1FFFFFFFFFFFFCLL - value_15;
        ((int64 (*)())fe25519_multiply)(&vector_10, &vector_10, *(double *)vector_5.m256_f32, amount_1);
        ((int64 (*)())fe25519_multiply)(&vector_9, &value_68, *(double *)vector_5.m256_f32, amount_1);
        ((int64 (*)())fe25519_multiply)(&vector_6, &vector_13, *(double *)vector_5.m256_f32, amount_1);
        ((int64 (*)())fe25519_multiply)(&vector_10, &online_crypto_data_b02af0, *(double *)vector_5.m256_f32, amount_1);
        vector_10 = (Vec256)v256_paddq((Vec256)vector_22, (Vec256)vector_10);
        value_58 += value_13;
        ((int64 (*)())fe25519_multiply)(&vector_7, &vector_18, *(double *)vector_10.m256_f32, amount_1);
        value_4 = value_67 - 1;
    } while ((uint32)value_67);
    wide_30 = *(uint128 *)vector_6.m256_f32;
    wide_31 = *(uint128 *)&vector_6.m256_f32[4];
    wide_32 = *(uint128 *)vector_8.m256_f32;
    wide_33 = *(uint128 *)&vector_8.m256_f32[4];
    value_16 = 253;
    wide_34 =
        JOIN128(*((uint64 *)&wide_32 + 1), *(uint64 *)vector_8.m256_f32) ^ JOIN128(*((uint64 *)&wide_30 + 1), *(uint64 *)vector_6.m256_f32);
    wide_35 = JOIN128(*((uint64 *)&wide_33 + 1), *(uint64 *)&vector_8.m256_f32[4]) ^
              JOIN128(*((uint64 *)&wide_31 + 1), *(uint64 *)&vector_6.m256_f32[4]);
    *(uint64 *)&wide_38 = (*(uint64 *)vector_8.m256_f32 ^ *(uint64 *)vector_6.m256_f32) & -value_1;
    *((uint64 *)&wide_38 + 1) = *((uint64 *)&wide_34 + 1) & -value_1;
    *(uint64 *)&wide_39 = (*(uint64 *)&vector_8.m256_f32[4] ^ *(uint64 *)&vector_6.m256_f32[4]) & -value_1;
    *((uint64 *)&wide_39 + 1) = *((uint64 *)&wide_35 + 1) & -value_1;
    wide_36 = wide_38;
    wide_37 = wide_39;
    *(uint128 *)vector_6.m256_f32 =
        JOIN128(*((uint64 *)&wide_36 + 1), wide_38) ^ JOIN128(*((uint64 *)&wide_30 + 1), *(uint64 *)vector_6.m256_f32);
    *(uint128 *)&vector_6.m256_f32[4] =
        JOIN128(*((uint64 *)&wide_37 + 1), wide_39) ^ JOIN128(*((uint64 *)&wide_31 + 1), *(uint64 *)&vector_6.m256_f32[4]);
    wide_40 = JOIN128(*((uint64 *)&wide_36 + 1), wide_38) ^ JOIN128(*((uint64 *)&wide_32 + 1), *(uint64 *)vector_8.m256_f32);
    wide_41 = JOIN128(*((uint64 *)&wide_37 + 1), wide_39) ^ JOIN128(*((uint64 *)&wide_33 + 1), *(uint64 *)&vector_8.m256_f32[4]);
    wide_42 = *(uint128 *)vector_9.m256_f32;
    wide_43 = *(uint128 *)&vector_9.m256_f32[4];
    amount_2 = *(double *)vector_9.m256_f32;
    *(uint128 *)vector_8.m256_f32 = wide_40;
    *(uint128 *)&vector_8.m256_f32[4] = wide_41;
    wide_44 = *(uint128 *)vector_7.m256_f32;
    wide_45 = *(uint128 *)&vector_7.m256_f32[4];
    value_17 = -value_1 & (value_54 ^ value_56);
    *(uint64 *)&wide_48 = *(uint64 *)vector_9.m256_f32 ^ *(uint64 *)vector_7.m256_f32;
    *((uint64 *)&wide_48 + 1) = *((uint64 *)&wide_42 + 1) ^ *((uint64 *)&wide_44 + 1);
    wide_46 = wide_48;
    wide_47 = JOIN128(*((uint64 *)&wide_43 + 1), *(uint64 *)&vector_9.m256_f32[4]) ^
              JOIN128(*((uint64 *)&wide_45 + 1), *(uint64 *)&vector_7.m256_f32[4]);
    *(uint64 *)&wide_51 = (*(uint64 *)vector_9.m256_f32 ^ *(uint64 *)vector_7.m256_f32) & -value_1;
    *((uint64 *)&wide_51 + 1) = *((uint64 *)&wide_46 + 1) & -value_1;
    *(uint64 *)&wide_52 = (*(uint64 *)&vector_9.m256_f32[4] ^ *(uint64 *)&vector_7.m256_f32[4]) & -value_1;
    *((uint64 *)&wide_52 + 1) = *((uint64 *)&wide_47 + 1) & -value_1;
    wide_49 = wide_51;
    wide_50 = wide_52;
    value_54 ^= value_17;
    value_56 ^= value_17;
    *(uint64 *)&wide_53 = wide_51 ^ *(uint64 *)vector_7.m256_f32;
    *((uint64 *)&wide_53 + 1) = *((uint64 *)&wide_49 + 1) ^ *((uint64 *)&wide_44 + 1);
    *(uint128 *)vector_7.m256_f32 = wide_53;
    *(uint128 *)&vector_7.m256_f32[4] =
        JOIN128(*((uint64 *)&wide_50 + 1), wide_52) ^ JOIN128(*((uint64 *)&wide_45 + 1), *(uint64 *)&vector_7.m256_f32[4]);
    *(uint128 *)vector_9.m256_f32 =
        JOIN128(*((uint64 *)&wide_49 + 1), wide_51) ^ JOIN128(*((uint64 *)&wide_42 + 1), *(uint64 *)vector_9.m256_f32);
    *(uint128 *)&vector_9.m256_f32[4] =
        JOIN128(*((uint64 *)&wide_50 + 1), wide_52) ^ JOIN128(*((uint64 *)&wide_43 + 1), *(uint64 *)&vector_9.m256_f32[4]);
    value_18 = -value_1 & (value_55 ^ value_57);
    value_55 ^= value_18;
    value_57 ^= value_18;
    value_71 = value_55;
    *(uint128 *)vector_24.m256_f32 = wide_53;
    *(uint128 *)&vector_24.m256_f32[4] = *(uint128 *)&vector_7.m256_f32[4];
    do {
        ((int64 (*)())fe25519_multiply)(&vector_24, &vector_24, *(double *)&wide_53, amount_2);
        if (value_16 != 2 && value_16 != 4)
            ((int64 (*)())fe25519_multiply)(&vector_24, &vector_24, *(double *)&wide_53, amount_2);
    } while (value_16-- != 0);
    value_55 = value_71;
    vector_7 = vector_24;
    multiply = ((int64 (*)())fe25519_multiply)(&vector_6, &vector_6, *(double *)vector_24.m256_f32, amount_2);
    LOW8(multiply) = 51;
    value_19 = *(uint64 *)&vector_6.m256_f32[2] + (*(uint64 *)vector_6.m256_f32 >> 51);
    value_20 = *(uint64 *)&vector_6.m256_f32[4] + (value_19 >> 51);
    value_21 = _bzhi_u64(value_20, multiply);
    value_22 = *(uint64 *)&vector_6.m256_f32[6] + (value_20 >> 51);
    value_23 = _bzhi_u64(value_22, multiply);
    value_24 = value_54 + (value_22 >> 51);
    value_25 = _bzhi_u64(value_24, multiply);
    value_26 = _bzhi_u64(*(int64 *)vector_6.m256_f32, multiply) + 19 * (value_24 >> 51);
    value_27 = _bzhi_u64(value_26, multiply);
    value_28 = _bzhi_u64(value_19, multiply) + (value_26 >> 51);
    value_29 = _bzhi_u64(value_28, multiply);
    value_30 = value_21 + (value_28 >> 51);
    value_31 = _bzhi_u64(value_30, multiply);
    value_32 = value_23 + (value_30 >> 51);
    value_33 = _bzhi_u64(value_32, multiply);
    value_34 = value_25 + (value_32 >> 51);
    value_35 = value_27 + 19 * (value_34 >> 51);
    value_36 = _bzhi_u64(value_35, multiply);
    value_37 = value_29 + (value_35 >> 51);
    value_38 = _bzhi_u64(value_37, multiply);
    value_39 = value_31 + (value_37 >> 51);
    value_40 = _bzhi_u64(value_39, multiply);
    value_41 = value_33 + (value_39 >> 51);
    value_42 = _bzhi_u64(value_41, multiply);
    value_43 = _bzhi_u64(value_34, multiply) + (value_41 >> 51);
    *(uint64 *)vector_21.m256_f32 =
        19 * (value_43 >> 51) + value_36 +
        19 * ((_bzhi_u64(value_43, multiply) +
               ((value_42 + ((value_40 + ((value_38 + ((19 * (value_43 >> 51) + value_36 + 19) >> 51)) >> 51)) >> 51)) >> 51)) >>
              51);
    HIGH8(vector_20.m256_f32[0]) = HIGH8(vector_21.m256_f32[0]);
    BYTE1(vector_23.m256_f32[1]) = BYTE1(vector_21.m256_f32[1]);
    value_44 = *(uint64 *)vector_21.m256_f32 >> 16;
    value_45 = value_38 + (*(uint64 *)vector_21.m256_f32 >> 51);
    value_46 = value_40 + (value_45 >> 51);
    value_47 = (value_45 << 51) | _bzhi_u64(*(int64 *)vector_21.m256_f32, multiply);
    value_48 = value_46 << 38;
    value_49 = value_42 + (value_46 >> 51);
    value_50 = LOW8(vector_21.m256_f32[1]);
    value_67 = value_49 >> 39;
    *(uint64 *)vector_22.m256_f32 = value_43 + (value_49 >> 51);
    LOW32(multiply) = LOW32(vector_22.m256_f32[0]) << 12;
    value_51 = (*(uint64 *)vector_22.m256_f32 << 12) & 0x7FFFFFFFFFFFF000LL;
    LOW8(multiply) = 38;
    value_52 = value_51 | (value_49 >> 39) & 0xFFF;
    value_53 = _bzhi_u64(value_45 >> 13, multiply);
    pointer_3 = pointer_4;
    LOW32(value_51) = (value_46 >> 26) | HIGH8(value_51) | LOW32(vector_21.m256_f32[0]) | (value_45 >> 13);
    *pointer_4 = value_47;
    pointer_3[1] = (value_46 << 38) | value_53;
    pointer_3[2] = (value_49 << 25) | (value_46 >> 26) & 0x1FFFFFF;
    pointer_3[3] = value_52;
    return (uint32) -
           (((uint8)(BYTE6(value_47) | value_44 | BYTE1(vector_21.m256_f32[0]) | HIGH8(vector_20.m256_f32[0]) | value_50 |
                     BYTE1(vector_23.m256_f32[1]) | (value_45 << 51 >> 56) | (value_45 >> 21) | (value_45 >> 29) | (value_45 >> 37) |
                     ((value_48 | value_53) >> 32) | BYTE5(value_48) | BYTE6(value_48) | HIGH8(value_48) | (value_46 >> 34) |
                     (value_46 >> 42) | ((((uint32)value_49 << 25) | (value_46 >> 26) & 0x1FFFFFF) >> 24) | (value_49 >> 7) |
                     ((uint16)(value_49 >> 7) >> 8) | (value_49 << 25 >> 48) | (value_49 << 25 >> 56) | BYTE1(value_52) |
                     (*(uint64 *)vector_22.m256_f32 >> 4) | (*(uint64 *)vector_22.m256_f32 >> 12) | (*(uint64 *)vector_22.m256_f32 >> 20) |
                     (*(uint64 *)vector_22.m256_f32 >> 28) | (*(uint64 *)vector_22.m256_f32 >> 36) | value_51) |
             (uint8)value_67) == 0);
}

// Encrypts a packet body with a counter nonce and appends the authentication tag.
int64 seal_packet_with_counter(int64 arg_1, int64 arg_2, uint32 arg_3) {
    int64 value_1, value_2;
    int value_3;

    value_3 = 0;
    value_2 = 0;
    value_1 = (int)arg_3;
    HIGH32(value_2) = AT(uint32, arg_2, 4);
    chacha20_xor(arg_2 + 8, arg_3, arg_1, &value_2);
    poly1305_aead_tag(arg_2 + value_1 + 8, arg_1, &value_2, arg_2, 8, arg_2 + 8, value_1);
    return (uint32)(value_1 + 24);
}

// Checks and decrypts a received packet, returning its plain length.
int64 open_packet_with_counter(int arg_1, int64 arg_2, uint32 arg_3) {
    int64 result, value_1;
    int value_2;

    result = 0xFFFFFFFFLL;
    if (arg_3 >= 0x18) {
        value_2 = 0;
        value_1 = 0;
        HIGH32(value_1) = AT(uint32, arg_2, 4);
        return (uint32)chacha20_poly1305_decrypt(*(void **)&arg_1, &value_1, arg_2, 8, arg_2 + 8, arg_3 - 24) != 0 ? -1 : arg_3 - 24;
    }
    return result;
}

// Produces one ChaCha20 key stream block from key, counter and nonce.
int64 chacha20_block(int64 arg_1, uint8 *pointer_1, int arg_2, uint8 *text) {
    int16 value_1, value_67, value_68, value_71, value_73, value_74;
    int value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14, value_15;
    int value_16, value_17, value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27, value_28,
        value_29;
    int value_30, value_31, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40, value_41, value_42,
        value_43;
    int value_44, value_45, value_46, value_47, value_48, value_49, value_50, value_51, value_52, value_53, value_54, value_55, value_56,
        value_57;
    int value_58, value_59, value_60, value_61, value_62, value_63, value_64, value_65, value_66, value_69, value_70, value_72, value_123,
        value_124;
    int value_125, value_126, value_127, value_128, value_129, value_130, value_131;
    int64 result, value_132;
    char value_75, value_76;
    uint8 value_77, value_78, value_79, value_80, value_81, value_82, value_83, value_84, value_85, value_86, value_87, value_88, value_89,
        value_90;
    uint8 value_91, value_92, value_93, value_94, value_95, value_96, value_97, value_98, value_99, value_100, value_101, value_102,
        value_103, value_104;
    uint8 value_105, value_106, value_107, value_108, value_109, value_110, value_111, value_112, value_113, value_114, value_115,
        value_116, value_117, value_118;
    uint8 value_119, value_120, value_121, value_122;
    uint32 buffer_1[3];

    copy_memory(buffer_1, "key-3daxexpa", sizeof(buffer_1));
    value_132 = arg_1;
    value_78 = *pointer_1;
    value_122 = pointer_1[1];
    value_99 = pointer_1[2];
    value_121 = pointer_1[3];
    value_87 = pointer_1[4];
    value_120 = pointer_1[5];
    value_98 = pointer_1[6];
    value_119 = pointer_1[7];
    value_81 = pointer_1[8];
    value_118 = pointer_1[9];
    value_97 = pointer_1[10];
    value_117 = pointer_1[11];
    value_86 = pointer_1[12];
    value_116 = pointer_1[13];
    value_96 = pointer_1[14];
    value_115 = pointer_1[15];
    value_114 = pointer_1[17];
    value_95 = pointer_1[18];
    value_113 = pointer_1[19];
    value_77 = pointer_1[16];
    value_85 = pointer_1[20];
    value_112 = pointer_1[21];
    value_94 = pointer_1[22];
    value_111 = pointer_1[23];
    value_109 = pointer_1[27];
    value_80 = pointer_1[24];
    value_110 = pointer_1[25];
    value_93 = pointer_1[26];
    value_1 = arg_2;
    value_84 = pointer_1[28];
    value_108 = pointer_1[29];
    value_92 = pointer_1[30];
    value_107 = pointer_1[31];
    value_106 = HIGH8(arg_2);
    value_91 = BYTE2(arg_2);
    value_90 = text[2];
    value_83 = *text;
    value_105 = text[1];
    value_104 = text[3];
    value_102 = text[7];
    value_79 = text[4];
    value_103 = text[5];
    value_89 = text[6];
    value_88 = text[10];
    value_101 = text[9];
    value_100 = text[11];
    value_82 = text[8];
    value_128 = value_77 | (value_113 << 24) | (value_95 << 16) | (value_114 << 8);
    value_2 = (uint8)arg_2 | (HIGH8(arg_2) << 24) | (BYTE2(arg_2) << 16) | (BYTE1(arg_2) << 8);
    value_3 = value_87 | (value_119 << 24) | (value_98 << 16) | (value_120 << 8);
    value_4 = value_79 | (value_102 << 24) | (value_89 << 16) | (value_103 << 8);
    value_125 = 857760878;
    value_5 = *text | (value_104 << 24) | (value_90 << 16) | (value_105 << 8);
    value_6 = value_85 | (value_111 << 24) | (value_94 << 16) | (value_112 << 8);
    value_7 = value_81 | (value_117 << 24) | (value_97 << 16) | (value_118 << 8);
    value_129 = 2036477234;
    value_131 = value_80 | (value_109 << 24) | (value_93 << 16) | (value_110 << 8);
    value_8 = value_86 | (value_115 << 24) | (value_96 << 16) | (value_116 << 8);
    value_9 = 1797285236;
    value_130 = value_82 | (value_100 << 24) | (value_88 << 16) | (value_101 << 8);
    value_10 = value_2;
    value_11 = 10;
    value_124 = value_84 | (value_107 << 24) | (value_92 << 16) | (value_108 << 8);
    value_12 = value_78 | (value_121 << 24) | (value_99 << 16) | (value_122 << 8);
    do {
        value_123 = value_11;
        value_13 = value_8 + value_9;
        value_14 = value_12 + buffer_1[2];
        value_15 = __ROR4__((value_12 + buffer_1[2]) ^ value_10, 16);
        value_16 = __ROR4__((value_15 + value_128) ^ value_12, 20);
        value_17 = value_3;
        value_18 = value_3 + value_125;
        value_19 = value_16 + value_14;
        value_20 = value_6;
        value_21 = value_7;
        value_22 = __ROR4__(value_18 ^ value_5, 16);
        value_23 = value_22 + value_20;
        value_24 = __ROR4__(value_23 ^ value_17, 20);
        value_25 = value_7 + value_129;
        value_26 = __ROR4__(value_19 ^ value_15, 24);
        value_27 = value_24 + value_18;
        value_28 = value_26 + value_15 + value_128;
        value_29 = __ROR4__(value_27 ^ value_22, 24);
        value_30 = __ROR4__(value_25 ^ value_4, 16);
        value_31 = value_29 + value_23;
        value_127 = __ROR4__(value_28 ^ value_16, 25);
        value_32 = __ROR4__(value_31 ^ value_24, 25);
        value_33 = value_32 + value_19;
        value_34 = __ROR4__((value_30 + value_131) ^ value_21, 20);
        value_35 = value_34 + value_25;
        value_36 = __ROR4__(value_35 ^ value_30, 24);
        value_37 = value_36 + value_30 + value_131;
        value_126 = value_36;
        value_38 = __ROR4__(value_37 ^ value_34, 25);
        value_39 = value_38 + value_27;
        value_40 = __ROR4__(value_13 ^ value_130, 16);
        value_41 = value_13;
        value_42 = value_40 + value_124;
        value_43 = __ROR4__((value_40 + value_124) ^ value_8, 20);
        value_44 = value_43 + value_41;
        value_45 = __ROR4__(value_44 ^ value_40, 24);
        value_46 = value_45 + value_42;
        value_47 = __ROR4__(value_33 ^ value_45, 16);
        value_48 = value_47 + value_37;
        value_49 = __ROR4__(value_46 ^ value_43, 25);
        value_50 = value_49 + value_35;
        value_51 = __ROR4__(value_48 ^ value_32, 20);
        value_52 = __ROR4__(value_39 ^ value_26, 16);
        value_53 = value_52 + value_46;
        value_54 = __ROR4__(value_50 ^ value_29, 16);
        buffer_1[2] = value_51 + value_33;
        value_55 = value_54 + value_28;
        value_130 = __ROR4__((value_51 + value_33) ^ value_47, 24);
        value_131 = value_130 + value_48;
        value_56 = (value_130 + value_48) ^ value_51;
        value_57 = __ROR4__(value_53 ^ value_38, 20);
        value_125 = value_57 + value_39;
        value_10 = __ROR4__((value_57 + value_39) ^ value_52, 24);
        value_58 = __ROR4__(value_55 ^ value_49, 20);
        value_124 = value_10 + value_53;
        value_59 = (value_10 + value_53) ^ value_57;
        value_129 = value_58 + value_50;
        value_60 = value_127 + value_44;
        value_5 = __ROR4__((value_58 + value_50) ^ value_54, 24);
        value_7 = __ROR4__(value_59, 25);
        value_128 = value_5 + value_55;
        value_8 = __ROR4__((value_5 + value_55) ^ value_58, 25);
        value_61 = __ROR4__((value_127 + value_44) ^ value_126, 16);
        value_62 = value_61 + value_31;
        value_63 = __ROR4__(value_62 ^ value_127, 20);
        value_9 = value_63 + value_60;
        value_64 = __ROR4__(value_9 ^ value_61, 24);
        value_65 = value_64 + value_62;
        value_4 = value_64;
        value_66 = value_65 ^ value_63;
        value_6 = value_65;
        value_3 = __ROR4__(value_56, 25);
        value_12 = __ROR4__(value_66, 25);
        value_11 = value_123 - 1;
    } while (value_123 != 1);
    value_67 = ((HIGH8(buffer_1[1]) << 8) | 0x65) + (LOW8(buffer_1[2]) | (BYTE1(buffer_1[2]) << 8));
    buffer_1[2] = ((BYTE2(buffer_1[1]) << 24) | 0x700000 | (HIGH8(buffer_1[1]) << 8) | 0x65) +
                  (LOW8(buffer_1[2]) | (HIGH8(buffer_1[2]) << 24) | (BYTE2(buffer_1[2]) << 16) | (BYTE1(buffer_1[2]) << 8));
    value_68 = ((BYTE1(buffer_1[1]) << 8) | 0x6E) + ((uint8)value_125 | (BYTE1(value_125) << 8));
    value_125 = ((LOW8(buffer_1[1]) << 24) | 0x200000 | (BYTE1(buffer_1[1]) << 8) | 0x6E) +
                ((uint8)value_125 | (HIGH8(value_125) << 24) | (BYTE2(value_125) << 16) | (BYTE1(value_125) << 8));
    value_69 = ((LOW8(buffer_1[0]) << 24) | 0x200000 | (BYTE1(buffer_1[0]) << 8) | 0x74) +
               ((uint8)value_9 | (HIGH8(value_9) << 24) | (BYTE2(value_9) << 16) | (BYTE1(value_9) << 8));
    value_70 = (value_81 | (value_117 << 24) | (value_97 << 16) | (value_118 << 8)) +
               ((uint8)value_7 | (HIGH8(value_7) << 24) | (BYTE2(value_7) << 16) | (BYTE1(value_7) << 8));
    value_71 = (value_85 | (value_112 << 8)) + ((uint8)value_6 | (BYTE1(value_6) << 8));
    value_76 = (uint32)((value_85 | (value_111 << 24) | (value_94 << 16) | (value_112 << 8)) +
                        ((uint8)value_6 | (HIGH8(value_6) << 24) | (BYTE2(value_6) << 16) | (BYTE1(value_6) << 8))) >>
               24;
    value_75 = (uint32)((value_85 | (value_111 << 24) | (value_94 << 16) | (value_112 << 8)) +
                        ((uint8)value_6 | (HIGH8(value_6) << 24) | (BYTE2(value_6) << 16) | (BYTE1(value_6) << 8))) >>
               16;
    value_72 = (value_84 | (value_107 << 24) | (value_92 << 16) | (value_108 << 8)) +
               ((uint8)value_124 | (HIGH8(value_124) << 24) | (BYTE2(value_124) << 16) | (BYTE1(value_124) << 8));
    value_73 = (value_84 | (value_108 << 8)) + ((uint8)value_124 | (BYTE1(value_124) << 8));
    value_74 = (value_82 | (value_101 << 8)) + ((uint8)value_130 | (BYTE1(value_130) << 8));
    *(uint16 *)value_132 = value_67;
    AT(uint16, value_132, 2) = HIGH16(buffer_1[2]);
    AT(uint16, value_132, 4) = value_68;
    AT(uint16, value_132, 6) = HIGH16(value_125);
    AT(uint8, value_132, 8) = value_129 + 50;
    AT(uint8, value_132, 9) = (uint16)(((HIGH8(buffer_1[0]) << 8) | 0x32) + ((uint8)value_129 | (BYTE1(value_129) << 8))) >> 8;
    AT(uint8, value_132, 10) =
        (uint32)(((BYTE2(buffer_1[0]) << 24) | 0x620000 | (HIGH8(buffer_1[0]) << 8) | 0x32) +
                 ((uint8)value_129 | (HIGH8(value_129) << 24) | (BYTE2(value_129) << 16) | (BYTE1(value_129) << 8))) >>
        16;
    AT(uint8, value_132, 11) =
        (uint32)(((BYTE2(buffer_1[0]) << 24) | 0x620000 | (HIGH8(buffer_1[0]) << 8) | 0x32) +
                 ((uint8)value_129 | (HIGH8(value_129) << 24) | (BYTE2(value_129) << 16) | (BYTE1(value_129) << 8))) >>
        24;
    AT(uint16, value_132, 12) = value_69;
    AT(uint8, value_132, 14) = BYTE2(value_69);
    AT(uint8, value_132, 15) = HIGH8(value_69);
    AT(uint8, value_132, 16) = value_78 + value_12;
    AT(uint8, value_132, 17) = (uint16)((value_78 | (value_122 << 8)) + ((uint8)value_12 | (BYTE1(value_12) << 8))) >> 8;
    AT(uint8, value_132, 18) = (uint32)((value_78 | (value_121 << 24) | (value_99 << 16) | (value_122 << 8)) +
                                        ((uint8)value_12 | (HIGH8(value_12) << 24) | (BYTE2(value_12) << 16) | (BYTE1(value_12) << 8))) >>
                               16;
    AT(uint8, value_132, 19) = (uint32)((value_78 | (value_121 << 24) | (value_99 << 16) | (value_122 << 8)) +
                                        ((uint8)value_12 | (HIGH8(value_12) << 24) | (BYTE2(value_12) << 16) | (BYTE1(value_12) << 8))) >>
                               24;
    AT(uint8, value_132, 20) = value_87 + value_3;
    AT(uint8, value_132, 21) = (uint16)((value_87 | (value_120 << 8)) + ((uint8)value_3 | (BYTE1(value_3) << 8))) >> 8;
    AT(uint8, value_132, 22) = (uint32)((value_87 | (value_119 << 24) | (value_98 << 16) | (value_120 << 8)) +
                                        ((uint8)value_3 | (HIGH8(value_3) << 24) | (BYTE2(value_3) << 16) | (BYTE1(value_3) << 8))) >>
                               16;
    AT(uint8, value_132, 23) = (uint32)((value_87 | (value_119 << 24) | (value_98 << 16) | (value_120 << 8)) +
                                        ((uint8)value_3 | (HIGH8(value_3) << 24) | (BYTE2(value_3) << 16) | (BYTE1(value_3) << 8))) >>
                               24;
    AT(uint16, value_132, 24) = value_70;
    AT(uint8, value_132, 26) = BYTE2(value_70);
    AT(uint8, value_132, 27) = HIGH8(value_70);
    AT(uint8, value_132, 28) = value_86 + value_8;
    AT(uint8, value_132, 29) = (uint16)((value_86 | (value_116 << 8)) + ((uint8)value_8 | (BYTE1(value_8) << 8))) >> 8;
    AT(uint8, value_132, 30) = (uint32)((value_86 | (value_115 << 24) | (value_96 << 16) | (value_116 << 8)) +
                                        ((uint8)value_8 | (HIGH8(value_8) << 24) | (BYTE2(value_8) << 16) | (BYTE1(value_8) << 8))) >>
                               16;
    AT(uint8, value_132, 31) = (uint32)((value_86 | (value_115 << 24) | (value_96 << 16) | (value_116 << 8)) +
                                        ((uint8)value_8 | (HIGH8(value_8) << 24) | (BYTE2(value_8) << 16) | (BYTE1(value_8) << 8))) >>
                               24;
    AT(uint8, value_132, 32) = value_77 + value_128;
    AT(uint8, value_132, 33) = (uint16)((value_77 | (value_114 << 8)) + ((uint8)value_128 | (BYTE1(value_128) << 8))) >> 8;
    AT(uint8, value_132, 34) =
        (uint32)((value_77 | (value_113 << 24) | (value_95 << 16) | (value_114 << 8)) +
                 ((uint8)value_128 | (HIGH8(value_128) << 24) | (BYTE2(value_128) << 16) | (BYTE1(value_128) << 8))) >>
        16;
    AT(uint8, value_132, 35) =
        (uint32)((value_77 | (value_113 << 24) | (value_95 << 16) | (value_114 << 8)) +
                 ((uint8)value_128 | (HIGH8(value_128) << 24) | (BYTE2(value_128) << 16) | (BYTE1(value_128) << 8))) >>
        24;
    AT(uint16, value_132, 36) = value_71;
    AT(uint8, value_132, 38) = value_75;
    AT(uint8, value_132, 39) = value_76;
    AT(uint8, value_132, 40) = value_80 + value_131;
    AT(uint8, value_132, 41) = (uint16)((value_80 | (value_110 << 8)) + ((uint8)value_131 | (BYTE1(value_131) << 8))) >> 8;
    AT(uint8, value_132, 42) =
        (uint32)((value_80 | (value_109 << 24) | (value_93 << 16) | (value_110 << 8)) +
                 ((uint8)value_131 | (HIGH8(value_131) << 24) | (BYTE2(value_131) << 16) | (BYTE1(value_131) << 8))) >>
        16;
    AT(uint8, value_132, 43) =
        (uint32)((value_80 | (value_109 << 24) | (value_93 << 16) | (value_110 << 8)) +
                 ((uint8)value_131 | (HIGH8(value_131) << 24) | (BYTE2(value_131) << 16) | (BYTE1(value_131) << 8))) >>
        24;
    AT(uint16, value_132, 44) = value_73;
    AT(uint8, value_132, 46) = BYTE2(value_72);
    AT(uint8, value_132, 47) = HIGH8(value_72);
    AT(uint8, value_132, 48) = value_1 + value_10;
    AT(uint8, value_132, 49) = (uint16)(((uint8)value_1 | (HIGH8(value_1) << 8)) + ((uint8)value_10 | (BYTE1(value_10) << 8))) >> 8;
    AT(uint8, value_132, 50) = (uint32)(((uint8)value_1 | (value_106 << 24) | (value_91 << 16) | (HIGH8(value_1) << 8)) +
                                        ((uint8)value_10 | (HIGH8(value_10) << 24) | (BYTE2(value_10) << 16) | (BYTE1(value_10) << 8))) >>
                               16;
    AT(uint8, value_132, 51) = (uint32)(((uint8)value_1 | (value_106 << 24) | (value_91 << 16) | (HIGH8(value_1) << 8)) +
                                        ((uint8)value_10 | (HIGH8(value_10) << 24) | (BYTE2(value_10) << 16) | (BYTE1(value_10) << 8))) >>
                               24;
    AT(uint8, value_132, 52) = value_83 + value_5;
    AT(uint8, value_132, 53) = (uint16)((value_83 | (value_105 << 8)) + ((uint8)value_5 | (BYTE1(value_5) << 8))) >> 8;
    AT(uint8, value_132, 54) = (uint32)((value_83 | (value_104 << 24) | (value_90 << 16) | (value_105 << 8)) +
                                        ((uint8)value_5 | (HIGH8(value_5) << 24) | (BYTE2(value_5) << 16) | (BYTE1(value_5) << 8))) >>
                               16;
    AT(uint8, value_132, 55) = (uint32)((value_83 | (value_104 << 24) | (value_90 << 16) | (value_105 << 8)) +
                                        ((uint8)value_5 | (HIGH8(value_5) << 24) | (BYTE2(value_5) << 16) | (BYTE1(value_5) << 8))) >>
                               24;
    AT(uint8, value_132, 56) = value_79 + value_4;
    AT(uint8, value_132, 57) = (uint16)((value_79 | (value_103 << 8)) + ((uint8)value_4 | (BYTE1(value_4) << 8))) >> 8;
    AT(uint8, value_132, 58) = (uint32)((value_79 | (value_102 << 24) | (value_89 << 16) | (value_103 << 8)) +
                                        ((uint8)value_4 | (HIGH8(value_4) << 24) | (BYTE2(value_4) << 16) | (BYTE1(value_4) << 8))) >>
                               16;
    AT(uint8, value_132, 59) = (uint32)((value_79 | (value_102 << 24) | (value_89 << 16) | (value_103 << 8)) +
                                        ((uint8)value_4 | (HIGH8(value_4) << 24) | (BYTE2(value_4) << 16) | (BYTE1(value_4) << 8))) >>
                               24;
    result = (uint8)(value_82 + value_130);
    AT(uint16, value_132, 60) = value_74;
    AT(uint8, value_132, 62) =
        (uint32)((value_82 | (value_100 << 24) | (value_88 << 16) | (value_101 << 8)) +
                 ((uint8)value_130 | (HIGH8(value_130) << 24) | (BYTE2(value_130) << 16) | (BYTE1(value_130) << 8))) >>
        16;
    AT(uint8, value_132, 63) =
        (uint32)((value_82 | (value_100 << 24) | (value_88 << 16) | (value_101 << 8)) +
                 ((uint8)value_130 | (HIGH8(value_130) << 24) | (BYTE2(value_130) << 16) | (BYTE1(value_130) << 8))) >>
        24;
    return result;
}

// Encrypts data and computes its authentication tag.
int64 chacha20_poly1305_encrypt(int64 arg_1, int64 arg_2, int64 arg_3, uint32 arg_4, int64 arg_5, uint32 arg_6) {
    int64 value_1;

    chacha20_xor(arg_5, arg_6, arg_1, arg_2);
    return poly1305_aead_tag(value_1, arg_1, arg_2, arg_3, arg_4, arg_5, arg_6);
}

// Verifies the tag and then decrypts the data.
int64 chacha20_poly1305_decrypt(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    uint32 value_1;
    int64 result;
    uint128 buffer_1[4];
    uint128 *pointer_2;

    value_1 = arg_5;
    poly1305_aead_tag(buffer_1, pointer_1, arg_1, arg_2, (uint32)arg_3, arg_4, arg_5);
    result = 0xFFFFFFFFLL;
    if (v_ptestz((Vec128)(*pointer_2 ^ buffer_1[0]), (Vec128)(*pointer_2 ^ buffer_1[0]))) {
        chacha20_xor(arg_4, value_1, pointer_1, arg_1);
        return 0;
    }
    return result;
}

// Multiplies two Curve25519 field elements.
int64 fe25519_multiply(uint64 *pointer_1, uint64 *pointer_2, uint64 *pointer_3) {
    uint64 value_1, value_3;
    int value_2;
    uint128 wide_1;
    int128 wide_2, wide_3;
    int64 result;

    value_1 = pointer_2[3];
    value_3 = pointer_3[2];
    value_2 = (*(uint64 *)0x10LL) * value_3 + value_1 * *(uint32 *)((char *)&loc_7 + 1);
    wide_1 =
        (uint64)((*(uint64 *)0x10LL) * *(uint64 *)((char *)&loc_7 + 1)) + value_1 * (uint128)*pointer_3 + 0 * (uint128)(19 * pointer_3[4]) +
        ((JOIN128((0 * (uint128)0LL) >> 64,
                  *pointer_2 * value_3 + *(uint64 *)((char *)&loc_7 + 1) * *(uint64 *)((char *)&loc_7 + 1) + value_1 * 19 * pointer_3[4]) +
          ((*pointer_2 * *(uint64 *)((char *)&loc_7 + 1) + *(uint64 *)((char *)&loc_7 + 1) * *pointer_3 +
            value_1 * (uint128)(19 * pointer_3[3]) + 0 * (uint128)(19 * value_3) + 0) >>
           51)) >>
         51);
    LOW8(value_2) = 51;
    wide_2 = JOIN128(((*(uint64 *)0x10LL) * value_3 + value_1 * (uint128) * (uint64 *)((char *)&loc_7 + 1) + 0 * (uint128)0LL) >> 64,
                     (*(uint64 *)0x10LL) * value_3 + value_1 * *(uint64 *)((char *)&loc_7 + 1)) +
             (wide_1 >> 51);
    wide_3 = JOIN128(19LL * (*((uint64 *)&wide_2 + 1) >> 51), _bzhi_u64(0, value_2)) + (uint64)(wide_2 >> 51) * (uint128)0x13uLL;
    result = _bzhi_u64(
        *pointer_2 * *(uint64 *)((char *)&loc_7 + 1) + *(uint64 *)((char *)&loc_7 + 1) * *pointer_3 + value_1 * 19 * pointer_3[3], value_2);
    *pointer_1 = _bzhi_u64(wide_3, value_2);
    pointer_1[1] = result + (wide_3 >> 51);
    pointer_1[2] = _bzhi_u64(0, value_2);
    pointer_1[3] = _bzhi_u64(wide_1, value_2);
    pointer_1[4] = _bzhi_u64(wide_2, value_2);
    return result;
}

// Encrypts or decrypts a buffer with the ChaCha20 key stream.
void chacha20_xor(int64 arg_1, uint32 arg_2, int64 arg_3, int64 text) {
    int64 value_1, value_2, value_3, value_7, value_9, value_12, value_13, value_15, value_17, value_18, value_19, value_20;
    uint64 value_4, value_6, value_8, value_10, value_11, value_14;
    bool value_5;
    int128 wide_1, wide_2;
    uint128 wide_3;
    int value_16;
    uint32 value_21;
    Vec256 vector_1;

    if ((int)arg_2 > 0) {
        value_1 = 1;
        value_2 = 0;
        value_3 = 0;
        value_4 = 0;
        value_21 = ((arg_2 - 1) >> 6) + 1;
        do {
            value_6 = arg_2;
            value_18 = value_2;
            value_20 = value_3;
            value_19 = value_1;
            if (value_4 > arg_2)
                value_6 = value_4;
            value_7 = value_6 + value_3;
            if (value_6 + value_3 >= 0x3F)
                value_7 = 63;
            value_8 = value_6 - (value_2 << 6);
            chacha20_block(&vector_1, arg_3, value_1, text);
            if (value_8 >= 0x20) {
                if (value_8 >= 0x3F)
                    value_8 = 63;
                value_11 = value_8 + 1;
                value_12 = value_11 & 0x1F;
                if ((value_11 & 0x1F) == 0)
                    value_12 = 32;
                value_13 = value_7 - value_12;
                value_10 = value_11 - value_12;
                value_14 = 0;
                value_15 = value_13 + 1;
                do {
                    wide_1 = AT(uint128, arg_1, value_14);
                    wide_2 = *(uint128 *)(arg_1 + value_14 + 16);
                    wide_3 = JOIN128(*((uint64 *)&wide_2 + 1), *(uint64 *)(arg_1 + value_14 + 16)) ^
                             *(uint128 *)&vector_1.m256_f32[value_14 / 4 + 4];
                    AT(uint128, arg_1, value_14) =
                        JOIN128(*((uint64 *)&wide_1 + 1), AT(uint64, arg_1, value_14)) ^ *(uint128 *)&vector_1.m256_f32[value_14 / 4];
                    *(uint128 *)(arg_1 + value_14 + 16) = wide_3;
                    value_14 += 32LL;
                } while (value_15 != value_14);
                value_9 = value_18;
            } else {
                value_9 = value_18;
                value_10 = 0;
            }
            value_16 = value_19;
            value_17 = value_20;
            do {
                if (value_4 + value_10 >= arg_2)
                    break;
                AT(uint8, arg_1, value_10) ^= *((uint8 *)vector_1.m256_f32 + value_10);
                ++value_10;
            } while (value_10 != 64);
            value_4 += 64LL;
            value_2 = value_9 + 1;
            arg_1 += 64;
            value_3 = value_17 - 64;
            value_5 = value_16 == value_21;
            value_1 = (uint32)(value_16 + 1);
        } while (!value_5);
    }
}

// Computes the Poly1305 tag over the header and ciphertext.
int64 poly1305_aead_tag(uint64 *pointer_1, int64 arg_1, int64 text, const void *pointer_2, uint32 arg_2, char *text_1, uint32 arg_3) {
    uint32 value_1, value_5, value_7, value_9, value_11, value_13, value_15, value_17, value_19, value_21, value_23, value_63;
    uint64 value_2, value_27, value_28, value_29, value_30;
    int value_3;
    bool value_4;
    int value_6, value_8, value_10, value_12, value_14, value_16, value_18, value_20, value_22, value_24, value_25, value_64, value_65,
        value_66;
    int value_67, value_68;
    int64 value_26, result;
    uint128 wide_1;
    int128 s, wide_2, wide_3, wide_4, wide_5;
    char value_31, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40, value_41, value_42, value_43,
        value_44;
    char value_45, value_46, value_47, value_48, value_49, value_50, value_51, value_52, value_53, value_54, value_55, value_56, value_57,
        value_58;
    char value_59, value_60, value_61, value_62;
    uint64 *pointer_3;
    uint64 buffer_1[3];
    uint64 *pointer_4;

    value_1 = arg_3;
    pointer_4 = pointer_1;
    value_2 = arg_2;
    buffer_1[0] = arg_2;
    buffer_1[1] = (int)arg_3;
    chacha20_block(&wide_2, arg_1, 0, text);
    value_63 = wide_2 & 0x3FFFFFF;
    value_64 = ((int64)wide_2 >> 26) & 0x3FFFF03;
    value_65 = (*(int64 *)((char *)&wide_2 + 4) >> 20) & 0x3FFC0FF;
    value_66 = (*((int64 *)&wide_2 + 1) >> 14) & 0x3F03FFF;
    value_67 = (HIGH32(wide_2) >> 8) & 0xFFFFF;
    wide_4 = 0u;
    value_68 = 0;
    wide_5 = wide_3;
    memset((char *)&s + value_2, 0, 16 - value_2);
    memcpy(&s, pointer_2, value_2);
    poly1305_block(&value_63, &s);
    if ((int)arg_3 < 16LL) {
        value_3 = arg_3;
        if (!arg_3)
            goto LABEL_5;
        goto LABEL_4;
    }
    do {
        poly1305_block(&value_63, text_1);
        value_3 = value_1 - 16;
        text_1 += 16;
        value_4 = value_1 <= 0x1F;
        value_1 -= 16;
    } while (!value_4);
    if (value_3) {
    LABEL_4:
        s = 0u;
        memcpy(&s, text_1, value_3);
        poly1305_block(&value_63, &s);
    }
LABEL_5:
    poly1305_block(&value_63, buffer_1);
    value_5 = DWORD1(wide_4) + ((uint32)wide_4 >> 26);
    value_6 = value_5 & 0x3FFFFFF;
    value_7 = DWORD2(wide_4) + (value_5 >> 26);
    value_8 = value_7 & 0x3FFFFFF;
    value_9 = HIGH32(wide_4) + (value_7 >> 26);
    value_10 = value_9 & 0x3FFFFFF;
    value_11 = value_68 + (value_9 >> 26);
    value_12 = value_11 & 0x3FFFFFF;
    value_13 = (wide_4 & 0x3FFFFFF) + 5 * (value_11 >> 26);
    value_14 = value_13 & 0x3FFFFFF;
    value_15 = value_6 + (value_13 >> 26);
    value_16 = value_15 & 0x3FFFFFF;
    value_17 = value_8 + (value_15 >> 26);
    value_18 = value_17 & 0x3FFFFFF;
    value_19 = value_10 + (value_17 >> 26);
    value_20 = value_19 & 0x3FFFFFF;
    value_21 = value_12 + (value_19 >> 26);
    value_22 = 5 * (value_21 >> 26) + value_14;
    value_23 = (value_21 & 0x3FFFFFF) + ((value_20 + ((value_18 + ((value_16 + ((uint32)(value_22 + 5) >> 26)) >> 26)) >> 26)) >> 26);
    value_24 = -(value_23 >> 26) & 0x3FFFFFF;
    value_25 = value_24 & (value_22 + 5);
    value_26 = ((value_23 >> 26) - 1) & value_18 | value_24 & (value_18 + ((value_16 + ((uint32)(value_22 + 5) >> 26)) >> 26));
    value_27 = (uint64)(((value_23 >> 26) - 1) & value_16 | value_24 & (value_16 + ((uint32)(value_22 + 5) >> 26))) << 26;
    value_28 = (uint64)(((value_23 >> 26) - 1) & value_20 |
                        (value_20 + ((value_18 + ((value_16 + ((uint32)(value_22 + 5) >> 26)) >> 26)) >> 26)) & value_24)
               << 14;
    value_29 = (uint32)value_26 >> 12;
    value_30 = value_26 << 52;
    pointer_3 = pointer_4;
    wide_1 = JOIN128(value_29, value_30) + value_27 + wide_5 + (((value_23 >> 26) - 1) & value_22 | value_25);
    result = wide_1;
    *pointer_4 = wide_1;
    pointer_3[1] = *((uint64 *)&wide_1 + 1) + value_28 + ((uint64)(value_21 & ((value_23 >> 26) - 1) | value_23 & -(value_23 >> 26)) << 40);
    value_63 = 0;
    value_64 = 0;
    value_65 = 0;
    value_66 = 0;
    value_67 = 0;
    wide_4 = 0u;
    value_68 = 0;
    wide_5 = 0u;
    wide_2 = 0u;
    wide_3 = 0u;
    value_31 = 0;
    value_32 = 0;
    value_33 = 0;
    value_34 = 0;
    value_35 = 0;
    value_36 = 0;
    value_37 = 0;
    value_38 = 0;
    value_39 = 0;
    value_40 = 0;
    value_41 = 0;
    value_42 = 0;
    value_43 = 0;
    value_44 = 0;
    value_45 = 0;
    value_46 = 0;
    value_47 = 0;
    value_48 = 0;
    value_49 = 0;
    value_50 = 0;
    value_51 = 0;
    value_52 = 0;
    value_53 = 0;
    value_54 = 0;
    value_55 = 0;
    value_56 = 0;
    value_57 = 0;
    value_58 = 0;
    value_59 = 0;
    value_60 = 0;
    value_61 = 0;
    value_62 = 0;
    return result;
}

// Adds one 16 byte block into the Poly1305 state.
uint32 *poly1305_block(uint32 *pointer_1, int64 arg_1) {
    int64 value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_11, value_12, value_13, value_14, value_22;
    int64 value_23, value_24, value_25;
    uint64 value_10, value_15, value_17, value_18, value_19, value_21;
    int value_16;
    uint32 value_20;
    int128 wide_1;
    uint32 *result;

    value_1 = pointer_1[2];
    value_23 = pointer_1[3];
    value_24 = *pointer_1;
    value_22 = 5 * pointer_1[3];
    value_2 = pointer_1[1];
    value_3 = pointer_1[7] + ((AT(int64, arg_1, 4) >> 20) & 0x3FFFFFF);
    value_25 = pointer_1[4];
    value_4 = (uint32)(5 * value_25);
    value_5 = pointer_1[5] + (*(uint32 *)arg_1 & 0x3FFFFFF);
    value_6 = pointer_1[6] + ((*(int64 *)arg_1 >> 26) & 0x3FFFFFF);
    value_7 = (uint32)(5 * value_1);
    value_8 = pointer_1[8] + ((AT(int64, arg_1, 8) >> 14) & 0x3FFFFFF);
    value_9 = pointer_1[9] + (AT(uint32, arg_1, 12) >> 8) + 0x1000000;
    value_10 = value_4 * value_6 + value_22 * value_3 + value_5 * value_24 + value_7 * value_8 + value_9 * (uint32)(5 * value_2);
    value_11 = value_2 * value_5 + value_4 * value_3 + value_6 * value_24 + value_22 * value_8 + value_9 * value_7;
    value_12 = value_1 * value_5 + value_2 * value_6 + value_3 * value_24 + value_4 * value_8 + value_9 * value_22;
    value_13 = value_23 * value_5 + value_1 * value_6 + value_2 * value_3 + value_8 * value_24 + value_9 * value_4;
    value_14 = value_25 * value_5 + value_23 * value_6 + value_1 * value_3 + value_2 * value_8 + value_24 * value_9;
    value_15 = value_11 + (value_10 >> 26);
    value_16 = value_15 & 0x3FFFFFF;
    value_17 = value_12 + (value_15 >> 26);
    value_18 = value_13 + (value_17 >> 26);
    value_19 = value_14 + (value_18 >> 26);
    value_20 = value_19 & 0x3FFFFFF;
    value_21 = (value_10 & 0x3FFFFFF) + 5 * (value_19 >> 26);
    LOW32(wide_1) = value_21;
    DWORD1(wide_1) = value_16 + (value_21 >> 26);
    DWORD2(wide_1) = value_17;
    result = pointer_1;
    HIGH32(wide_1) = value_18;
    AT(uint128, pointer_1, 5) = wide_1 & online_crypto_block_ab6100;
    pointer_1[9] = value_20;
    return result;
}

extern _UNKNOWN __SET_PAIR__;

// Computes the SHA-1 of a buffer. Careful: this C does not know where the original gets kr30_4 from; the ELF
// uses the exact code.
int64 sha1_hash(void *pointer_1, int64 arg_1, int64 arg_2) {
    int64 value_1, value_2, result;
    bool value_3;
    uint64 value_4, value_5, value_7, value_8;
    Vec128 vector_1, vector_2, vector_3, vector_4;
    uint32 value_6;
    Vec256 dest, vector_5, vector_6, vector_7;
    int128 wide_1;
    int32 value_9;

    // Never set in the original either: leftovers of the registers.
    value_6 = 0;
    value_9 = -1009589776;
    wide_1 = block_3480480;
    if ((uint64)arg_1 >= 0x40) {
        value_2 = 0;
        do {
            sha1_transform(&wide_1, (char *)pointer_1 + value_2);
            value_1 = value_2 + 64;
            value_3 = value_2 + 128 <= (uint64)arg_1;
            value_2 += 64;
        } while (value_3);
    } else {
        value_1 = 0;
    }
    value_4 = arg_1 - value_1;
    memset(&vector_7, 0, sizeof(vector_7));
    memset(&vector_6, 0, sizeof(vector_6));
    memset(&vector_5, 0, sizeof(vector_5));
    memset(&dest, 0, sizeof(dest));
    memcpy(&dest, (char *)pointer_1 + value_1, arg_1 - value_1);
    *((uint8 *)dest.m256_f32 + value_4) = 0x80;
    HIGH8(vector_5.m256_f32[16 * (value_4 >= 0x38) + 7]) = 8 * arg_1;
    BYTE2(vector_5.m256_f32[16 * (value_4 >= 0x38) + 7]) = (uint32)arg_1 >> 5;
    BYTE1(vector_5.m256_f32[16 * (value_4 >= 0x38) + 7]) = (uint32)arg_1 >> 13;
    LOW8(vector_5.m256_f32[16 * (value_4 >= 0x38) + 7]) = (uint32)arg_1 >> 21;
    HIGH8(vector_5.m256_f32[16 * (value_4 >= 0x38) + 6]) = (uint64)arg_1 >> 29;
    BYTE2(vector_5.m256_f32[16 * (value_4 >= 0x38) + 6]) = (uint64)arg_1 >> 37;
    BYTE1(vector_5.m256_f32[16 * (value_4 >= 0x38) + 6]) = (uint64)arg_1 >> 45;
    LOW8(vector_5.m256_f32[16 * (value_4 >= 0x38) + 6]) = (uint64)arg_1 >> 53;
    result = sha1_transform(&wide_1, &dest);
    if (value_4 >= 0x38)
        result = sha1_transform(&wide_1, &vector_6);
    vector_1.m128i_i32[0] = wide_1;
    vector_1.m128i_i32[1] = wide_1;
    ((long (*)())__SET_PAIR__)(vector_2.m128i_u32[0], vector_1.m128i_u32[2], wide_1);
    value_5 = wide_1;
    vector_2.m128i_i32[1] = HIGH32(value_5);
    vector_1.m128i_i32[3] = value_5;
    ((long (*)())__SET_PAIR__)(value_6, vector_2.m128i_u32[2], *(uint64 *)((char *)&wide_1 + 4));
    value_7 = *(uint64 *)((char *)&wide_1 + 4);
    vector_3.m128i_i32[0] = HIGH32(value_7);
    vector_2.m128i_i32[3] = value_7;
    vector_3.m128i_i32[1] = DWORD2(wide_1);
    ((long (*)())__SET_PAIR__)(vector_4.m128i_u32[0], vector_3.m128i_u32[2], *((uint64 *)&wide_1 + 1));
    value_8 = *((uint64 *)&wide_1 + 1);
    vector_4.m128i_i32[1] = HIGH32(value_8);
    vector_3.m128i_i32[3] = value_8;
    vector_4.m128i_i32[2] = HIGH32(wide_1);
    vector_4.m128i_i32[3] = HIGH32(wide_1);
    *(Vec128 *)arg_2 =
        v_pblendd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xC090603u), v_pshufb(vector_2, (Vec128)0xC090603u)),
                  v_punpckldq(v_pshufb(vector_3, (Vec128)0xC0906030C090603uLL), v_pshufb(vector_4, (Vec128)0xC0906030C090603uLL)), 12);
    vector_1.m128i_i32[0] = value_9;
    vector_1.m128i_i32[1] = value_9;
    vector_1.m128i_i32[2] = value_9;
    vector_1.m128i_i32[3] = value_9;
    AT(uint32, arg_2, 16) = v_pshufb(vector_1, (Vec128)0xC090603u).m128i_u32[0];
    return result;
}

// Processes one 64 byte SHA-1 block.
int64 sha1_transform(Vec128 *pointer_1, Vec128 *pointer_2) {
    Vec128 vector_1, vector_2, vector_8, vector_9, vector_14;
    int64 result, value_1;
    Vec256 vector_3, vector_4, vector_5, vector_6, vector_7, vector_10, vector_11, vector_12, vector_13;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9;
    int32 value_2, value_3, value_4, value_7, value_10, value_11, value_12;
    int value_5, value_8, value_9;
    uint64 value_6;
    Vec256 vector_15, vector_16;
    uint32 buffer_1[66];

    vector_1 = pointer_2[1];
    vector_2 = *pointer_1;
    result = pointer_1[1].m128i_u32[0];
    value_1 = 0;
    vector_3 = v256_pslld(v256_pmovzxbd(v_punpckldq(v_pshufb(*pointer_2, (Vec128)0xD090501u), v_pshufb(vector_1, (Vec128)0xD090501u))), 16);
    *(Vec128 *)vector_4.m256i_i8 = *pointer_2;
    *(Vec128 *)&vector_4.m256i_u64[2] = vector_1;
    vector_5 = v256_pmovzxbd(v_punpckldq(v_pshufb(*pointer_2, (Vec128)0xF0B0703u), v_pshufb(vector_1, (Vec128)0xF0B0703u)));
    vector_6 = v256_pslld(vector_4, 24);
    *(uint64 *)&wide_1 = vector_3.m256i_i64[0] | vector_6.m256i_i64[0];
    *((uint64 *)&wide_1 + 1) = vector_3.m256i_i64[1] | vector_6.m256i_i64[1];
    *(uint64 *)&wide_2 = vector_3.m256i_i64[2] | vector_6.m256i_i64[2];
    *((uint64 *)&wide_2 + 1) = vector_3.m256i_i64[3] | vector_6.m256i_i64[3];
    *(uint128 *)vector_6.m256i_i8 = wide_1;
    *(uint128 *)&vector_6.m256i_u64[2] = wide_2;
    vector_7 = v256_pslld(v256_pmovzxbd(v_punpckldq(v_pshufb(*pointer_2, (Vec128)0xE0A0602u), v_pshufb(vector_1, (Vec128)0xE0A0602u))), 8);
    *(uint64 *)&wide_3 = vector_7.m256i_i64[0] | vector_5.m256i_i64[0];
    *((uint64 *)&wide_3 + 1) = vector_7.m256i_i64[1] | vector_5.m256i_i64[1];
    *(uint64 *)&wide_4 = vector_7.m256i_i64[2] | vector_5.m256i_i64[2];
    *((uint64 *)&wide_4 + 1) = vector_7.m256i_i64[3] | vector_5.m256i_i64[3];
    *(uint128 *)vector_5.m256i_i8 = wide_3;
    *(uint128 *)&vector_5.m256i_u64[2] = wide_4;
    *(uint128 *)vector_15.m256_f32 = JOIN128(vector_6.m256i_u64[1], wide_1) | JOIN128(vector_5.m256i_u64[1], wide_3);
    *(uint128 *)&vector_15.m256_f32[4] = JOIN128(vector_6.m256i_u64[3], wide_2) | JOIN128(vector_5.m256i_u64[3], wide_4);
    vector_8 = pointer_2[3];
    vector_9 = pointer_2[2];
    *(Vec128 *)vector_6.m256i_i8 = vector_9;
    *(Vec128 *)&vector_6.m256i_u64[2] = vector_8;
    vector_10 = v256_pmovzxbd(v_punpckldq(v_pshufb(vector_9, (Vec128)0xF0B0703u), v_pshufb(vector_8, (Vec128)0xF0B0703u)));
    vector_11 = v256_pslld(v256_pmovzxbd(v_punpckldq(v_pshufb(vector_9, (Vec128)0xD090501u), v_pshufb(vector_8, (Vec128)0xD090501u))), 16);
    vector_12 = v256_pslld(v256_pmovzxbd(v_punpckldq(v_pshufb(vector_9, (Vec128)0xE0A0602u), v_pshufb(vector_8, (Vec128)0xE0A0602u))), 8);
    *(uint64 *)&wide_5 = vector_12.m256i_i64[0] | vector_10.m256i_i64[0];
    *((uint64 *)&wide_5 + 1) = vector_12.m256i_i64[1] | vector_10.m256i_i64[1];
    *(uint64 *)&wide_6 = vector_12.m256i_i64[2] | vector_10.m256i_i64[2];
    *((uint64 *)&wide_6 + 1) = vector_12.m256i_i64[3] | vector_10.m256i_i64[3];
    *(uint128 *)vector_10.m256i_i8 = wide_5;
    *(uint128 *)&vector_10.m256i_u64[2] = wide_6;
    vector_13 = v256_pslld(vector_6, 24);
    *(uint64 *)&wide_7 = vector_11.m256i_i64[0] | vector_13.m256i_i64[0];
    *((uint64 *)&wide_7 + 1) = vector_11.m256i_i64[1] | vector_13.m256i_i64[1];
    *(uint64 *)&wide_8 = vector_11.m256i_i64[2] | vector_13.m256i_i64[2];
    *((uint64 *)&wide_8 + 1) = vector_11.m256i_i64[3] | vector_13.m256i_i64[3];
    *(uint128 *)vector_11.m256i_i8 = wide_7;
    *(uint128 *)&vector_11.m256i_u64[2] = wide_8;
    *(uint64 *)&wide_9 = wide_7 | wide_5;
    *((uint64 *)&wide_9 + 1) = vector_11.m256i_i64[1] | vector_10.m256i_i64[1];
    *(uint128 *)vector_16.m256_f32 = wide_9;
    *(uint128 *)&vector_16.m256_f32[4] = JOIN128(vector_11.m256i_u64[3], wide_8) | JOIN128(vector_10.m256i_u64[3], wide_6);
    do {
        buffer_1[value_1] = __ROR4__(LOW32(vector_15.m256_f32[value_1]) ^ LOW32(vector_15.m256_f32[value_1 + 2]) ^
                                         LOW32(vector_16.m256_f32[value_1 + 5]) ^ LOW32(vector_16.m256_f32[value_1]),
                                     31);
        ++value_1;
    } while (value_1 != 64);
    value_2 = vector_2.m128i_i32[3];
    value_3 = vector_2.m128i_i32[2];
    value_4 = vector_2.m128i_i32[1];
    value_5 = vector_2.m128i_i32[0];
    value_6 = 0;
    value_7 = result;
    do {
        value_10 = value_3;
        value_11 = value_4;
        value_12 = value_2;
        value_4 = value_5;
        if (value_6 <= 0x13) {
            value_8 = (value_10 & value_11) + (value_2 & ~value_11) + 1518500249;
        } else if (value_6 > 0x27) {
            if (value_6 > 0x3B)
                value_8 = (value_11 ^ value_10 ^ value_2) - 899497514;
            else
                value_8 = (value_11 & (value_10 | value_2) | value_10 & value_2) - 1894007588;
        } else {
            value_8 = (value_11 ^ value_10 ^ value_2) + 1859775393;
        }
        value_3 = __ROR4__(value_11, 2);
        value_9 = value_7 + __ROR4__(value_5, 27);
        value_7 = value_12;
        value_5 = LOW32(vector_15.m256_f32[value_6++]) + value_8 + value_9;
        value_2 = value_10;
    } while (value_6 != 80);
    vector_14.m128i_i32[0] = value_5;
    vector_14.m128i_i32[1] = value_4;
    vector_14.m128i_i32[2] = value_3;
    vector_14.m128i_i32[3] = value_10;
    *pointer_1 = v_paddd(vector_14, vector_2);
    pointer_1[1].m128i_i32[0] = result + value_12;
    return result;
}

// ============================================================================
//  TLS Client
// ============================================================================

// Clears the TLS client context.
void *br_ssl_client_zero(void *pointer_1) {
    return memset(pointer_1, 0, 0xE88u);
}

// Starts a new TLS handshake for a server name.
int64 br_ssl_client_reset(void *pointer_1, int arg_1, int64 arg_2) {
    int value_1;
    uint32 value_2;
    uint64 value_3;

    value_1 = arg_2;
    value_2 = 0;
    br_ssl_engine_set_buffers_bidi(pointer_1, 0, 0, 0);
    *((uint16 *)pointer_1 + 52) = *((uint16 *)pointer_1 + 720);
    if (!value_1)
        *((uint8 *)pointer_1 + 1894) = 0;
    if ((uint32)br_ssl_engine_init_rand(pointer_1)) {
        *((uint8 *)pointer_1 + 2083) = 0;
        if (*(uint64 *)&arg_1) {
            value_3 = strlen(*(char **)&arg_1) + 1;
            if (value_3 >= 0x101) {
                br_ssl_engine_fail(pointer_1, 1);
                return value_2;
            }
            memcpy((char *)pointer_1 + 1541, *(void **)&arg_1, value_3);
        } else {
            *((uint8 *)pointer_1 + 1541) = 0;
        }
        br_ssl_engine_hs_reset(pointer_1, br_ssl_hs_client_init_main, br_ssl_hs_client_run);
        return *(uint32 *)pointer_1 == 0;
    }
    return value_2;
}

// Sets up a TLS client with all algorithms and certificate checking.
int64 br_ssl_client_init_full(int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4) {
    int64 value_1;

    br_ssl_client_zero((void *)arg_1);
    AT(uint32, arg_1, 1440) = 50529025;
    sub_1725D0(arg_2, &online_crypto_data_a3aa18, arg_3, arg_4);
    br_ssl_engine_set_suites((void *)arg_1, &online_crypto_data_349c8b0, 45);
    br_ssl_client_set_default_rsapub(arg_1);
    br_ssl_engine_set_default_rsavrfy(arg_1);
    br_ssl_engine_set_default_ecdsa(arg_1);
    value_1 = AT(uint64, arg_1, 3592);
    AT(uint128, arg_2, 3152) = AT(uint128, arg_1, 3600);
    AT(uint64, arg_2, 3168) = value_1;
    AT(uint64, arg_1, 3328) = &online_crypto_data_a3aa50;
    AT(uint64, arg_2, 2592) = &online_crypto_data_a3aa50;
    AT(uint64, arg_1, 3336) = &online_crypto_data_a3aa88;
    AT(uint64, arg_2, 2600) = &online_crypto_data_a3aa88;
    AT(uint64, arg_1, 3344) = &online_crypto_data_a3a9e0;
    AT(uint64, arg_2, 2608) = &online_crypto_data_a3a9e0;
    AT(uint64, arg_1, 3352) = &online_crypto_data_a3aa18;
    AT(uint64, arg_2, 2616) = &online_crypto_data_a3aa18;
    AT(uint64, arg_1, 3360) = &online_crypto_data_a3aac0;
    AT(uint64, arg_2, 2624) = &online_crypto_data_a3aac0;
    AT(uint64, arg_1, 3368) = &online_crypto_data_a3aaf8;
    AT(uint64, arg_2, 2632) = &online_crypto_data_a3aaf8;
    AT(uint64, arg_1, 3376) = arg_2;
    AT(uint64, arg_1, 3432) = br_tls10_prf;
    AT(uint64, arg_1, 3440) = br_tls12_sha256_prf;
    AT(uint64, arg_1, 3448) = br_tls12_sha384_prf;
    br_ssl_engine_set_default_aes_cbc((uint64 *)arg_1);
    br_ssl_engine_set_default_aes_ccm((uint64 *)arg_1);
    br_ssl_engine_set_default_aes_gcm(arg_1);
    br_ssl_engine_set_default_des_cbc((uint64 *)arg_1);
    return br_ssl_engine_set_default_chapol(arg_1);
}

// Sets the RSA signature verify function.
int64 br_ssl_engine_set_default_rsavrfy(int64 arg_1) {
    int64 result;

    result = ((void *(*)())br_rsa_pkcs1_vrfy_get_default)(arg_1);
    AT(uint64, arg_1, 3600) = result;
    return result;
}

// Returns the default RSA verify function.
void *br_rsa_pkcs1_vrfy_get_default() {
    return &br_rsa_i31_pkcs1_vrfy;
}

// Verifies an RSA PKCS#1 signature.
int64 br_rsa_i31_pkcs1_vrfy(const void *pointer_1, uint64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    uint32 value_1;
    int64 value_2, value_3;
    uint8 dest[520];

    value_1 = 0;
    if (arg_1 <= 0x200) {
        value_3 = arg_2;
        value_2 = arg_3;
        memcpy(dest, pointer_1, arg_1);
        if ((uint32)br_rsa_i31_public(dest, arg_1, arg_4))
            return (uint32)br_rsa_pkcs1_sig_unpad(dest, arg_1, value_3, value_2, arg_5);
    }
    return value_1;
}

// Checks the signature padding and extracts the hash.
int64 br_rsa_pkcs1_sig_unpad(int64 arg_1, uint64 arg_2, uint8 *pointer_1, int64 arg_3, void *pointer_2) {
    int64 result, value_1, value_2, value_3, value_14;
    uint64 value_4, value_5, value_7, value_10, value_13;
    char value_6, value_8, value_11;
    bool value_9;
    int16 value_12;
    void *pointer_3;
    void *pointer_4;
    uint8 buffer_1[6];
    void *pointer_5;

    result = 0;
    if (arg_2 >= 0xB && !(*(uint64 *)arg_1 ^ 0xFFFFFFFFFFFF0100LL | AT(uint16, arg_1, 8) ^ 0xFFFFLL)) {
        value_1 = 10;
        value_2 = -arg_3;
        while (AT(uint8, arg_1, value_1) == 0xFF) {
            if (arg_2 == ++value_1) {
                value_1 = arg_2;
                break;
            }
        }
        if (pointer_1) {
            value_3 = *pointer_1;
            value_14 = arg_1;
            value_4 = arg_2;
            pointer_4 = pointer_1;
            pointer_5 = pointer_2;
            value_13 = arg_3;
            value_5 = value_3 + 9;
            memset(buffer_1, 0, value_3 + 9);
            value_6 = value_13;
            value_7 = arg_2 - value_13 - value_1;
            if (value_7 == value_3 + 9) {
                value_8 = value_3 + 2;
            } else {
                if (value_7 != value_3 + 11)
                    return 0;
                value_8 = value_3 + 4;
                value_5 = arg_2 - value_13 - value_1;
                buffer_1[value_7 - 4] = 5;
            }
            buffer_1[1] = 48;
            buffer_1[2] = value_8 + value_6 + 4;
            value_10 = value_3 + 1;
            buffer_1[3] = 48;
            buffer_1[4] = value_8;
            buffer_1[5] = 6;
            value_11 = value_6;
            memcpy(&value_12, pointer_4, value_10);
            pointer_3 = (void *)(value_14 + value_1);
            buffer_1[value_5 - 2] = 4;
            buffer_1[value_5 - 1] = value_11;
            value_9 = memcmp(buffer_1, pointer_3, value_5) == 0;
            result = 0;
            if (!value_9)
                return result;
        } else {
            if (arg_2 - value_1 != arg_3 + 1)
                return result;
            value_9 = AT(uint8, arg_1, value_1) == 0;
            value_4 = arg_2;
            pointer_5 = pointer_2;
            value_13 = arg_3;
            value_14 = arg_1;
            if (!value_9)
                return result;
        }
        memcpy(pointer_5, (void *)(value_2 + value_4 + value_14), value_13);
        return 1;
    }
    return result;
}

// Initialises the handshake state machine.
uint32 *br_ssl_hs_client_init_main(int64 arg_1) {
    uint32 *result;

    result = *(uint32 **)(arg_1 + 8);
    AT(uint64, arg_1, 8) = result + 1;
    *result = 0;
    AT(uint64, arg_1, 16) = &online_crypto_data_349dc05;
    return result;
}

// Runs the TLS client handshake state machine.
// clang-format off
void  br_ssl_hs_client_run(int64 arg_1, int64 p_dest, int64 arg_2, int64 arg_3, uint64 arg_4)
{
  __int64 _RCX;
  __int64 _DX;
  __int64 _R14;
  int64 value_1, value_2, value_3, value_4, value_5, value_6, value_8, value_10, value_11, value_13, value_14, value_19, value_21, value_22;
  int64 value_23, value_24, value_25, value_27, value_28, value_30, value_31, value_33, value_34, value_35, value_37, value_38, value_39, value_41;
  int64 value_42, value_44, value_46, value_47, value_49, value_54, br_multihash_out_2, value_58, value_62, value_63, value_68, value_78, value_83, value_86;
  int64 value_87, value_88, value_91, value_94, value_95, value_96, value_97, value_98, value_99, value_101, br_multihash_out_3, value_105, value_111, value_121;
  int64 value_124, value_125, value_126, value_127, br_multihash_out_4, value_128, value_129, value_132, value_134, value_135, value_136, value_137, value_138, value_139;
  int64 value_140, value_144, value_145, value_147, value_148, br_multihash_out_6, value_150, value_151, value_152, value_154, value_156, value_158, value_159, value_161;
  int64 value_162, value_163, value_166, value_167, value_168, value_169, value_170, value_171, value_172, value_173, value_174;
  int value_7, value_20, value_26, value_29, value_32, value_40, value_43, value_51, value_55, value_56, value_57, value_59, value_64, value_75;
  int value_79, value_80, value_81, value_90, value_92, value_93, value_100, value_103, value_113, value_115, value_116, value_117, value_118, value_119;
  int value_120, value_122, value_123, value_130, value_131, value_133, value_149, value_160;
  uint8 value_9, value_114;
  uint64 value_12, value_36, value_48, value_53, value_60, value_61, value_89, value_102, value_104, value_106, value_108, value_109, value_110, br_multihash_out_5;
  uint64 value_146, value_153, value_155, value_157, value_164, value_165;
  uint32 value_15, value_16, value_17, value_45, value_52, value_65, value_66, value_67, value_69, value_70, value_71, value_72, value_73, value_74;
  uint32 value_76, value_77, value_82, value_84, value_85, value_141, value_142, value_143;
  char value_18;
  BOOL engine_recvrec_finished, value_112;
  bool value_50;
  uint32 value_107;
  Vec256 vector_1, vector_6, vector_11, vector_12, vector_17, vector_19;
  int128 wide_1, wide_2, wide_3, dest, wide_4, wide_5, wide_6;
  double amount_1;
  Vec128 vector_2, vector_3, vector_4, vector_5, vector_7, vector_8, vector_9, vector_10, vector_13, vector_14, vector_15, vector_16, vector_18, vector_20;
  Vec128 vector_21;
  int *pointer_1;
  uint8 *pointer_2;
  void *pointer_3;
  int *pointer_4;
  uint8 *pointer_5;
  uint8 *pointer_6;
  int *pointer_7;
  uint64 *pointer_8;
  uint8 *pointer_9;
  void *pointer_10;
  void *pointer_11;
  uint8 *pointer_12;
  int *pointer_13;
  void *pointer_14;
  uint64 *pointer_15;
  int *current_p_dest;
  uint64 *pointer_16;
  char *text_1;
  int *pointer_17;
  int *pointer_18;
  int *pointer_19;
  void ( *PRF)(void *, int64, int64, int64, char *, int64, int64 *);
  int *pointer_20;
  void *pointer_21;
  int *pointer_22;
  char *text_2;
  char *text;
  void *pointer_23;
  void *pointer_24;
  void *pointer_25;
  uint8 *pointer_26;
  uint32 *pointer_27;
  int *current_p_dest_2;
  int *current_p_dest_3;
  int *current_p_dest_4;
  int64 buffer_1[44];
  uint64 n[8];
  int64 s2[2];
  char buffer_2[64];
  int128 *pointer_28;
  void *pointer_29;
  void *pointer_30;
  void *src;
  uint64 *pointer_31;
  void *s1;
  int *current_p_dest_5;
  uint8 *pointer_32;

  pointer_1 = *(int **)arg_1;
  value_1 = AT(uint64, arg_1, 8);
  pointer_2 = *(uint8 **)(arg_1 + 16);
  value_2 = arg_1;
  pointer_3 = &online_crypto_data_349d920;
  value_172 = arg_1;
  value_163 = arg_1 - 571;
  pointer_31 = (uint64 *)(arg_1 + 848);
  s1 = (void *)(arg_1 + 280);
  value_174 = arg_1 - 2112;
  pointer_28 = (int128 *)(arg_1 + 1216);
  value_164 = arg_1 - 315;
  value_165 = arg_1 - 283;
  pointer_29 = (void *)(arg_1 - 163);
  pointer_30 = (void *)(arg_1 - 824);
  value_3 = arg_1 + 296;
  value_167 = arg_1 + 282;
  value_4 = arg_1 - 212;
  value_168 = arg_1 + 296;
  value_166 = arg_1 - 212;
LABEL_4:
  while ( 2 )
  {
    value_9 = *pointer_2++;
    pointer_4 = pointer_1;
LABEL_5:
    pointer_1 = pointer_4 - 1;
LABEL_6:
    switch ( value_9 )
    {
      case 0u:
        value_77 = *(uint32 *)(value_1 - 4);
        value_1 = value_1 - 4 - 4 * HIGH16(value_77);
        if ( !(uint16)value_77 )
        {
          pointer_2 = 0;
          goto LABEL_241;
        }
        pointer_2 = (uint8 *)&online_crypto_data_349d920 + (uint16)value_77;
        pointer_1 = pointer_4;
        continue;
      case 1u:
        value_69 = *pointer_2++;
        value_4 = value_69;
        value_3 = 2 * (value_69 & 0x40);
        value_32 = (value_69 & 0x7F) - value_3;
        if ( (value_4 & 0x80u) != 0LL )
        {
          do
          {
            value_70 = *pointer_2++;
            value_3 = value_70;
            value_4 = value_70 & 0x7F;
            value_32 = value_4 | (value_32 << 7);
          }
          while ( (value_3 & 0x80u) != 0LL );
        }
        goto LABEL_201;
      case 2u:
        value_71 = 0;
        do
        {
          value_72 = value_71;
          value_73 = *pointer_2++;
          value_3 = value_73;
          value_71 = (value_72 << 7) | value_73 & 0x7F;
        }
        while ( (value_3 & 0x80u) != 0LL );
        value_4 = value_1 - 4LL * value_71;
        value_32 = *(uint32 *)(value_4 - 8);
        goto LABEL_201;
      case 3u:
        value_65 = 0;
        do
        {
          value_66 = value_65;
          value_67 = *pointer_2++;
          p_dest = value_67;
          value_65 = (value_66 << 7) | value_67 & 0x7F;
        }
        while ( (p_dest & 0x80u) != 0LL );
        value_4 = 4LL * value_65;
        value_3 = value_1 - value_4;
        *(uint32 *)(value_1 - value_4 - 8) = *pointer_1;
        continue;
      case 4u:
        value_4 = *pointer_2;
        value_3 = 2 * (*pointer_2 & 0x40u);
        value_81 = (value_4 & 0x7F) - value_3;
        if ( (value_4 & 0x80u) != 0LL )
        {
          do
          {
            value_82 = *++pointer_2;
            value_3 = value_82;
            value_4 = value_82 & 0x7F;
            value_81 = value_4 | (value_81 << 7);
          }
          while ( (value_3 & 0x80u) != 0LL );
        }
        pointer_1 = pointer_4;
        pointer_2 += value_81 + 1;
        continue;
      case 5u:
        value_84 = *pointer_2++;
        value_4 = value_84;
        value_3 = 2 * (value_84 & 0x40);
        value_75 = (value_84 & 0x7F) - value_3;
        if ( (value_4 & 0x80u) != 0LL )
        {
          do
          {
            value_85 = *pointer_2++;
            value_3 = value_85;
            value_4 = value_85 & 0x7F;
            value_75 = value_4 | (value_75 << 7);
          }
          while ( (value_3 & 0x80u) != 0LL );
        }
        if ( !*pointer_1 )
          continue;
        goto LABEL_113;
      case 6u:
        value_74 = *pointer_2++;
        value_4 = value_74;
        value_3 = 2 * (value_74 & 0x40);
        value_75 = (value_74 & 0x7F) - value_3;
        if ( (value_4 & 0x80u) != 0LL )
        {
          do
          {
            value_76 = *pointer_2++;
            value_3 = value_76;
            value_4 = value_76 & 0x7F;
            value_75 = value_4 | (value_75 << 7);
          }
          while ( (value_3 & 0x80u) != 0LL );
        }
        if ( *pointer_1 )
          continue;
LABEL_113:
        pointer_2 += value_75;
        continue;
      case 7u:
        *(pointer_4 - 2) *= *(pointer_4 - 1);
        continue;
      case 8u:
        *(pointer_4 - 2) += *(pointer_4 - 1);
        continue;
      case 9u:
        *(pointer_4 - 2) -= *(pointer_4 - 1);
        continue;
      case 0xAu:
        value_56 = *(pointer_4 - 2) < *(pointer_4 - 1);
        goto LABEL_109;
      case 0xBu:
        value_4 = *((uint8 *)pointer_4 - 4);
        *(pointer_4 - 2) <<= value_4;
        continue;
      case 0xCu:
        value_56 = *(pointer_4 - 2) <= *(pointer_4 - 1);
        goto LABEL_109;
      case 0xDu:
        value_56 = *(pointer_4 - 2) != *(pointer_4 - 1);
        goto LABEL_109;
      case 0xEu:
        value_56 = *(pointer_4 - 2) == *(pointer_4 - 1);
        goto LABEL_109;
      case 0xFu:
        value_56 = *(pointer_4 - 2) > *(pointer_4 - 1);
        goto LABEL_109;
      case 0x10u:
        value_56 = *(pointer_4 - 2) >= *(pointer_4 - 1);
LABEL_109:
        value_4 = (uint32)-value_56;
        *(pointer_4 - 2) = value_4;
        continue;
      case 0x11u:
        value_4 = *((uint8 *)pointer_4 - 4);
        *(pointer_4 - 2) >>= value_4;
        continue;
      case 0x12u:
        value_38 = AT(uint64, value_2, 1520);
        if ( !value_38 )
          continue;
        goto LABEL_128;
      case 0x13u:
        value_33 = AT(uint64, value_2, 1520);
        pointer_1 = pointer_4;
        if ( !value_33 )
          continue;
        goto LABEL_102;
      case 0x14u:
        value_83 = AT(uint64, value_2, 1520);
        pointer_1 = pointer_4;
        if ( !value_83 )
          continue;
        value_8 = value_2;
        (*(void ( **)(int64, int64, int64, int64, uint64, void *))(*(uint64 *)value_83 + 40LL))(
          value_83,
          p_dest,
          value_3,
          value_4,
          arg_4,
          &online_crypto_data_349d920);
        goto LABEL_3;
      case 0x15u:
        value_94 = AT(uint64, value_2, 1520);
        if ( !value_94 )
          continue;
        p_dest = (uint32)*pointer_1;
        pointer_7 = pointer_1;
        value_21 = value_2;
        (*(void ( **)(int64, int64, int64, int64, uint64, void *))(*(uint64 *)value_94 + 16LL))(
          value_94,
          p_dest,
          value_3,
          value_4,
          arg_4,
          &online_crypto_data_349d920);
        goto LABEL_166;
      case 0x16u:
        value_99 = AT(uint64, value_2, 1520);
        pointer_1 = pointer_4;
        if ( !value_99 )
          continue;
        value_8 = value_2;
        (*(void ( **)(int64, int64, int64, int64, uint64, void *))(*(uint64 *)value_99 + 8LL))(value_99, p_dest, value_3, value_4, arg_4, &online_crypto_data_349d920);
        goto LABEL_3;
      case 0x17u:
        *(pointer_4 - 2) &= *(pointer_4 - 1);
        continue;
      case 0x18u:
        value_68 = AT(uint64, value_2, 1280);
        if ( !value_68 )
          goto LABEL_168;
        pointer_16 = *(uint64 **)(value_2 + 1272);
        AT(uint64, value_2, 1288) = *pointer_16;
        value_3 = pointer_16[1];
        value_4 = (int64)(pointer_16 + 2);
        AT(uint64, value_2, 1296) = value_3;
        AT(uint64, value_2, 1272) = value_4;
        AT(uint64, value_2, 1280) = value_68 - 1;
        *pointer_4 = value_3;
        goto LABEL_202;
      case 0x19u:
        pointer_21 = (void *)(value_174 + (uint32)*(pointer_4 - 2));
        value_108 = (uint32)*(pointer_4 - 1);
        p_dest = 0;
        pointer_4 -= 2;
        value_8 = value_2;
        memset(pointer_21, 0, value_108);
        goto LABEL_3;
      case 0x1Au:
        value_32 = -(AT(uint64, value_2, 824) != 0);
        goto LABEL_201;
      case 0x1Bu:
        goto LABEL_241;
      case 0x1Cu:
        pointer_32 = pointer_2;
        value_100 = *(pointer_4 - 1);
        value_101 = value_2;
        pointer_19 = pointer_4;
        LOW32(value_173) = *(pointer_4 - 2);
        PRF = (void ( *)(void *, int64, int64, int64, char *, int64, int64 *))br_ssl_engine_get_PRF(value_174, value_100);
        s2[0] = (int64)&dest;
        if ( *(uint16 *)(value_101 - 216) < 0x303u )
        {
          value_132 = (int64)pointer_31;
          br_multihash_out(pointer_31, 1, &dest);
          br_multihash_out(value_132, 2, buffer_1);
          br_multihash_out_3 = 36;
        }
        else
        {
          br_multihash_out_3 = br_multihash_out(pointer_31, value_100, &dest);
        }
        s2[1] = br_multihash_out_3;
        text = "client finished";
        p_dest = 12;
        pointer_1 = pointer_19 - 2;
        if ( !(uint32)value_173 )
          text = "server finished";
        PRF(s1, 12, value_166, 48, text, 1, s2);
        goto LABEL_173;
      case 0x1Du:
        p_dest = AT(uint64, value_2, 1288);
        pointer_20 = pointer_4;
        value_102 = 512;
        if ( AT(uint64, value_2, 1296) < 0x200u )
          value_102 = AT(uint64, value_2, 1296);
        memcpy(s1, (void *)p_dest, value_102);
        value_2 = value_172;
        pointer_3 = &online_crypto_data_349d920;
        AT(uint64, value_172, 1288) += value_102;
        AT(uint64, value_2, 1296) -= value_102;
        *pointer_20 = value_102;
        pointer_1 = pointer_20 + 1;
        continue;
      case 0x1Eu:
        value_86 = (uint32)*pointer_1;
        value_87 = AT(uint64, value_2, 1304);
        current_p_dest_5 = pointer_4;
        value_173 = (int64)pointer_1;
        value_88 = value_2;
        text_1 = *(char **)(value_87 + 8 * value_86);
        value_89 = strlen(text_1);
        p_dest = (int64)text_1;
        pointer_32 = pointer_2;
        value_90 = value_89;
        memcpy(s1, text_1, value_89);
        value_2 = value_88;
        pointer_1 = current_p_dest_5;
        pointer_3 = &online_crypto_data_349d920;
        *(uint32 *)value_173 = value_90;
        pointer_2 = pointer_32;
        continue;
      case 0x1Fu:
        value_4 = (int64)online_crypto_data_349e6e0;
        value_20 = online_crypto_data_349e6e0[*pointer_1];
        goto LABEL_185;
      case 0x20u:
        AT(uint64, value_2, 816) = 0;
        pointer_1 = pointer_4;
        continue;
      case 0x21u:
        value_57 = AT(uint8, value_2, 1529);
        current_p_dest_5 = pointer_4;
        if ( value_57 )
        {
          pointer_11 = s1;
          br_multihash_out_2 = br_multihash_out(pointer_31, value_57, s1);
        }
        else
        {
          value_147 = (int64)pointer_31;
          pointer_11 = s1;
          br_multihash_out(pointer_31, 1, s1);
          br_multihash_out(value_147, 2, value_168);
          br_multihash_out_2 = 36;
        }
        p_dest = AT(uint8, value_172, 1529);
        value_148 = (*(int64 ( **)(uint64, int64, int64, void *, int64))(**(uint64 **)(value_172 + 1520) + 64LL))(
                 AT(uint64, value_172, 1520),
                 p_dest,
                 br_multihash_out_2,
                 pointer_11,
                 512);
        if ( !value_148 )
        {
          pointer_4 = current_p_dest_5;
          value_43 = 26;
          goto LABEL_240;
        }
        current_p_dest_2 = current_p_dest_5;
        *current_p_dest_5 = value_148;
        pointer_1 = current_p_dest_2 + 1;
        goto LABEL_197;
      case 0x22u:
        value_50 = *(pointer_4 - 2) == 0;
        value_51 = *(pointer_4 - 1);
        value_173 = (int64)pointer_1;
        pointer_32 = pointer_2;
        value_171 = value_1;
        LOW32(value_169) = value_51;
        if ( value_50 )
        {
          value_138 = value_2;
          value_139 = (*(int64 ( **)(uint64, uint64, int64, int64, uint64, void *))(**(uint64 **)(value_2 + 1264) + 48LL))(
                   AT(uint64, value_2, 1264),
                   0,
                   value_3,
                   value_4,
                   arg_4,
                   &online_crypto_data_349d920);
          value_52 = AT(uint32, value_139, 8);
          pointer_10 = *(void **)(value_139 + 16);
          value_53 = AT(uint64, value_139, 24);
          value_2 = value_138;
        }
        else
        {
          value_52 = *(uint8 *)(value_2 - 164);
          value_53 = *(uint8 *)(value_2 - 30);
          pointer_10 = pointer_29;
        }
        pointer_27 = *(uint32 **)(value_2 + 1480);
        pointer_4 -= 2;
        value_140 = *pointer_27;
        if ( !_bittest((int *)&value_140, value_52) )
          goto LABEL_242;
        src = pointer_10;
        value_141 = *(uint8 *)(*((int64 ( **)(uint64, int64 *, void *, int64, uint64, void *))pointer_27 + 2))(
                                     value_52,
                                     &value_170,
                                     pointer_10,
                                     value_140,
                                     arg_4,
                                     pointer_3);
        value_142 = 255;
        do
        {
          value_143 = value_142;
          value_142 >>= 1;
        }
        while ( value_143 >= value_141 );
        br_hmac_drbg_generate(pointer_30, s2, value_170);
        LOW8(s2[0]) &= value_143;
        value_144 = value_172;
        *((uint8 *)&n[7] + value_170 + 7) |= 1u;
        (*(void ( **)(uint64, uint64 *))(AT(uint64, value_144, 1480) + 8LL))(value_52, n);
        if ( n[0] != value_53
          || (current_p_dest_5 = pointer_4,
              memcpy(&dest, src, value_53),
              pointer_4 = current_p_dest_5,
              !(*(uint32 ( **)(int128 *, uint64, int64 *, int64, uint64))(AT(uint64, value_144, 1480) + 32LL))(
                 &dest,
                 value_53,
                 s2,
                 value_170,
                 value_52)) )
        {
LABEL_242:
          value_1 = value_171;
          pointer_2 = pointer_32;
          value_43 = 26;
          goto LABEL_240;
        }
        value_145 = (*(int64 ( **)(uint64, int64 *))(AT(uint64, value_144, 1480) + 24LL))(value_52, &value_162);
        br_ssl_engine_compute_master(value_174, value_169, (int64)&buffer_1[-2] + value_145, value_162);
        (*(void ( **)(int128 *, int64 *, int64, uint64))(AT(uint64, value_144, 1480) + 40LL))(&dest, s2, value_170, value_52);
        value_146 = n[0];
        memcpy(s1, &dest, n[0]);
        p_dest = value_146;
        if ( (value_146 & 0x80000000) != 0LL )
        {
          value_1 = value_171;
          pointer_2 = pointer_32;
          pointer_4 = current_p_dest_5;
          value_43 = -(int)value_146;
          goto LABEL_240;
        }
        value_1 = value_171;
        pointer_2 = pointer_32;
        value_2 = value_172;
        pointer_1 = (int *)value_173;
        pointer_3 = &online_crypto_data_349d920;
        *current_p_dest_5 = p_dest;
        continue;
      case 0x23u:
        value_39 = AT(uint64, value_2, 1264);
        value_40 = *pointer_1;
        current_p_dest_5 = pointer_4;
        value_41 = (*(int64 ( **)(int64, uint64, int64, int64, uint64, void *))(*(uint64 *)value_39 + 48LL))(
                value_39,
                0,
                value_3,
                value_4,
                arg_4,
                &online_crypto_data_349d920);
        value_42 = AT(uint64, value_41, 16);
        value_43 = 60;
        if ( !value_42 )
          goto LABEL_239;
        pointer_8 = (uint64 *)(value_41 + 8);
        _RCX = value_172;
        _R14 = value_42 - 51;
        pointer_9 = (uint8 *)*pointer_8;
        while ( !*pointer_9 )
        {
          ++pointer_9;
          if ( --_R14 == -51 )
            goto LABEL_239;
        }
        if ( (uint64)(_R14 + 51) < 0x3B || (value_43 = 23, (uint64)(_R14 + 51) > 0x200) )
        {
LABEL_239:
          pointer_4 = pointer_1;
          goto LABEL_240;
        }
        _DX = *(uint16 *)(value_172 - 670);
        value_173 = (int64)pointer_1;
        value_133 = value_40;
        pointer_23 = pointer_30;
        pointer_32 = pointer_2;
        value_171 = value_1;
        src = pointer_8;
        value_134 = value_172;
        value_169 = value_172 + _R14 + 283;
        value_135 = value_172 + _R14 + 285;
        pointer_24 = pointer_30;
        __asm { movbe   [rcx+r14+11Bh], dx }
        br_hmac_drbg_generate(pointer_24, value_135, 46);
        br_ssl_engine_compute_master(value_174, value_133, value_169, 48);
        value_136 = value_167;
        AT(uint16, value_134, 280) = 512;
        *(uint8 *)(value_134 + _R14 + 282) = 0;
        br_hmac_drbg_generate(pointer_23, value_136, _R14);
        value_137 = 2;
        do
        {
          pointer_25 = pointer_30;
          if ( !*((uint8 *)s1 + value_137) )
          {
            pointer_26 = (char *)s1 + value_137;
            do
              br_hmac_drbg_generate(pointer_25, pointer_26, 1);
            while ( !*pointer_26 );
          }
          ++value_137;
        }
        while ( _R14 + 2 != value_137 );
        p_dest = _R14 + 51;
        if ( (*(uint32 ( **)(void *, int64, void *))(value_172 + 1600))(s1, _R14 + 51, src) )
        {
          pointer_1 = current_p_dest_5;
          value_1 = value_171;
          pointer_2 = pointer_32;
          *(uint32 *)value_173 = _R14 + 51;
LABEL_197:
          value_2 = value_172;
          pointer_3 = &online_crypto_data_349d920;
          continue;
        }
        pointer_4 = (int *)value_173;
        value_1 = value_171;
        pointer_2 = pointer_32;
        value_43 = 23;
LABEL_240:
        br_ssl_engine_fail(value_174, value_43);
        value_2 = value_172;
LABEL_241:
        *(uint64 *)value_2 = pointer_4;
        AT(uint64, value_2, 8) = value_1;
        AT(uint64, value_2, 16) = pointer_2;
        return;
      case 0x24u:
        value_44 = AT(uint64, value_2, 1264);
        value_45 = *pointer_1;
        value_173 = (int64)pointer_1;
        value_46 = value_2;
        value_47 = (*(int64 ( **)(int64, uint64, int64, int64, uint64, void *))(*(uint64 *)value_44 + 48LL))(
                value_44,
                0,
                value_3,
                value_4,
                arg_4,
                &online_crypto_data_349d920);
        value_48 = AT(uint64, value_47, 24);
        s2[0] = value_48;
        if ( value_48 > 0x85
          || (memcpy(&dest, *(void **)(value_47 + 16), value_48),
              !(*(uint32 ( **)(uint64, int128 *, int64 *))(**(uint64 **)(value_46 + 1520) + 56LL))(AT(uint64, value_46, 1520), &dest, s2)) )
        {
          pointer_4 = (int *)value_173;
          value_43 = 26;
          goto LABEL_240;
        }
        p_dest = value_45;
        br_ssl_engine_compute_master(value_174, value_45, &dest, s2[0]);
        value_2 = value_46;
        pointer_1 = (int *)value_173;
        pointer_3 = &online_crypto_data_349d920;
        continue;
      case 0x25u:
        continue;
      case 0x26u:
        value_32 = *(pointer_4 - 1);
        goto LABEL_201;
      case 0x27u:
        value_14 = AT(uint16, value_2, 1312);
        if ( AT(uint16, value_2, 1312) )
        {
          value_159 = AT(uint64, value_2, 1304);
          current_p_dest_5 = pointer_4;
          pointer_32 = pointer_2;
          value_160 = 6;
          value_161 = 0;
          do
            value_160 += strlen(*(char **)(value_159 + 8 * value_161++)) + 1;
          while ( value_14 != value_161 );
          current_p_dest_4 = current_p_dest_5;
          *current_p_dest_5 = value_160;
          pointer_1 = current_p_dest_4 + 1;
LABEL_173:
          value_2 = value_172;
          goto LABEL_20;
        }
        *pointer_4++ = 0;
        value_9 = *pointer_2++;
        if ( value_9 < 0x58u )
          goto LABEL_5;
        goto LABEL_16;
      case 0x28u:
        value_43 = *pointer_1;
        goto LABEL_239;
      case 0x29u:
        value_8 = value_2;
        br_ssl_engine_flush_record(value_174);
        goto LABEL_3;
      case 0x2Au:
        value_95 = AT(uint64, value_2, 1520);
        if ( value_95 )
        {
          value_96 = (uint32)*pointer_1;
          p_dest = value_174;
          pointer_18 = pointer_1;
          value_97 = value_2;
          (*(void ( **)(int64, int64, int64, int128 *, uint64, void *))(*(uint64 *)value_95 + 48LL))(
            value_95,
            value_174,
            value_96,
            &dest,
            arg_4,
            &online_crypto_data_349d920);
          value_2 = value_97;
          pointer_1 = pointer_18;
          pointer_3 = &online_crypto_data_349d920;
          AT(uint8, value_2, 1528) = dest;
          AT(uint8, value_2, 1529) = BYTE4(dest);
          AT(uint64, value_2, 1272) = *((uint64 *)&dest + 1);
          AT(uint64, value_2, 1280) = buffer_1[0];
        }
        else
        {
          AT(uint8, value_2, 1529) = 0;
          AT(uint64, value_2, 1280) = 0;
        }
        continue;
      case 0x2Bu:
        p_dest = (int64)&dest;
        value_58 = value_2;
        pointer_12 = (uint8 *)(*(int64 ( **)(uint64, int128 *, int64, int64, uint64, void *))(**(uint64 **)(value_2 + 1264) + 48LL))(
                                   AT(uint64, value_2, 1264),
                                   &dest,
                                   value_3,
                                   value_4,
                                   arg_4,
                                   &online_crypto_data_349d920);
        if ( pointer_12 )
          value_59 = dest | *pointer_12;
        else
          value_59 = 0;
        *pointer_4 = value_59;
        value_2 = value_58;
        pointer_3 = &online_crypto_data_349d920;
        pointer_1 = pointer_4 + 1;
        continue;
      case 0x2Cu:
        value_4 = value_174;
        value_20 = *(uint16 *)(value_174 + (uint32)*pointer_1);
        goto LABEL_185;
      case 0x2Du:
        value_4 = value_174;
        value_20 = *(uint32 *)(value_174 + (uint32)*pointer_1);
        goto LABEL_185;
      case 0x2Eu:
        value_4 = value_174;
        value_20 = *(uint8 *)(value_174 + (uint32)*pointer_1);
        goto LABEL_185;
      case 0x2Fu:
        value_32 = -(AT(uint64, value_2, 816) != 0);
        goto LABEL_201;
      case 0x30u:
        value_121 = value_2;
        p_dest = value_174 + (uint32)*(pointer_4 - 2);
        value_122 = memcmp((void *)(value_174 + (uint32)*(pointer_4 - 3)), (void *)p_dest, (uint32)*(pointer_4 - 1));
        value_2 = value_121;
        pointer_1 = pointer_4 - 2;
        pointer_3 = &online_crypto_data_349d920;
        *(pointer_4 - 3) = -(value_122 == 0);
        continue;
      case 0x31u:
        value_34 = (uint32)*(pointer_4 - 3);
        value_35 = (uint32)*(pointer_4 - 2);
        value_36 = (uint32)*(pointer_4 - 1);
        pointer_4 -= 3;
        value_8 = value_2;
        p_dest = value_174 + value_35;
        memcpy((void *)(value_174 + value_34), (void *)p_dest, value_36);
        goto LABEL_3;
      case 0x32u:
        p_dest = value_174 + (uint32)*(pointer_4 - 2);
        value_37 = (uint32)*(pointer_4 - 1);
        pointer_4 -= 2;
        value_8 = value_2;
        br_hmac_drbg_generate(pointer_30, p_dest, value_37);
        goto LABEL_3;
      case 0x33u:
        value_4 = 1;
        if ( !AT(uint64, value_2, 816) )
        {
          value_49 = value_2;
          engine_recvrec_finished = br_ssl_engine_recvrec_finished(value_174);
          value_2 = value_49;
          pointer_3 = &online_crypto_data_349d920;
          value_4 = !engine_recvrec_finished;
        }
        *pointer_4 = value_4;
        goto LABEL_202;
      case 0x34u:
        value_8 = value_2;
        br_multihash_init(pointer_31);
        goto LABEL_3;
      case 0x35u:
        *pointer_1 = -*pointer_1;
        pointer_1 = pointer_4;
        continue;
      case 0x36u:
        *pointer_1 = ~*pointer_1;
        pointer_1 = pointer_4;
        continue;
      case 0x37u:
        *(pointer_4 - 2) |= *(pointer_4 - 1);
        continue;
      case 0x38u:
        value_32 = *(pointer_4 - 2);
        goto LABEL_201;
      case 0x39u:
        pointer_22 = pointer_4;
        value_109 = AT(uint64, value_2, 816);
        pointer_1 = pointer_22;
        if ( !value_109 )
          continue;
        value_110 = (uint32)*(pointer_22 - 1);
        value_111 = (uint32)*(pointer_22 - 2);
        current_p_dest_5 = pointer_22;
        p_dest = AT(uint64, value_2, 792);
        pointer_32 = pointer_2;
        pointer_15 = (uint64 *)value_2;
        if ( value_109 >= value_110 )
          value_109 = value_110;
        memcpy((void *)(value_174 + value_111), (void *)p_dest, value_109);
        if ( *((uint8 *)pointer_15 - 2013) == 22 )
        {
          p_dest = pointer_15[99];
          br_multihash_update(pointer_31, p_dest, value_109);
        }
        current_p_dest = current_p_dest_5;
        *(current_p_dest_5 - 2) = value_109 + value_111;
        *(current_p_dest - 1) = value_110 - value_109;
        pointer_15[99] += value_109;
        pointer_15[102] -= value_109;
        goto LABEL_151;
      case 0x3Au:
        value_22 = AT(uint64, value_2, 816);
        if ( !value_22 )
        {
LABEL_168:
          *pointer_4 = -1;
          goto LABEL_202;
        }
        value_4 = AT(uint64, value_2, 792);
        value_3 = value_4 + 1;
        AT(uint64, value_2, 792) = value_4 + 1;
        LOW8(value_4) = *(uint8 *)value_4;
        LOW8(dest) = value_4;
        if ( *(uint8 *)(value_2 - 2013) == 22 )
        {
          p_dest = (int64)&dest;
          value_23 = value_2;
          br_multihash_update(pointer_31, &dest, 1);
          LOW8(value_4) = dest;
          value_22 = AT(uint64, value_23, 816);
          value_2 = value_23;
          pointer_3 = &online_crypto_data_349d920;
        }
        value_4 = (uint8)value_4;
        *pointer_4 = (uint8)value_4;
        AT(uint64, value_2, 816) = value_22 - 1;
        pointer_1 = pointer_4 + 1;
        continue;
      case 0x3Bu:
        value_27 = AT(uint64, value_2, 1264);
        p_dest = 0;
        current_p_dest_5 = pointer_4;
        value_28 = value_2;
        value_29 = 0;
        value_30 = (*(int64 ( **)(int64, uint64, int64, int64, uint64, void *))(*(uint64 *)value_27 + 48LL))(
                value_27,
                0,
                value_3,
                value_4,
                arg_4,
                &online_crypto_data_349d920);
        if ( *(uint8 *)value_30 == 2 )
          value_29 = AT(uint32, value_30, 8);
        AT(uint32, value_28, 1512) = value_29;
        pointer_1 = current_p_dest_5;
        value_2 = value_28;
        pointer_3 = &online_crypto_data_349d920;
        continue;
      case 0x3Cu:
        value_4 = (uint32)*(pointer_4 - 1);
        value_3 = value_174;
        pointer_1 = pointer_4 - 2;
        AT(uint16, value_174, value_4) = *((uint16 *)pointer_4 - 4);
        continue;
      case 0x3Du:
        value_4 = (uint32)*(pointer_4 - 1);
        value_3 = value_174;
        pointer_1 = pointer_4 - 2;
        AT(uint32, value_174, value_4) = *(pointer_4 - 2);
        continue;
      case 0x3Eu:
        value_4 = *((uint8 *)pointer_4 - 8);
        value_3 = value_174;
        pointer_1 = pointer_4 - 2;
        *(uint8 *)(value_174 + (uint32)*(pointer_4 - 1)) = value_4;
        continue;
      case 0x3Fu:
        text_2 = (char *)(value_174 + (uint32)*pointer_1);
        value_173 = (int64)pointer_1;
        value_129 = value_2;
        value_130 = strlen(text_2);
        value_4 = value_173;
        value_2 = value_129;
        pointer_3 = &online_crypto_data_349d920;
        pointer_1 = pointer_4;
        *(uint32 *)value_173 = value_130;
        continue;
      case 0x40u:
        pointer_17 = *(int **)(value_2 + 1480);
        if ( pointer_17 )
          value_32 = *pointer_17;
        else
          value_32 = 0;
        goto LABEL_201;
      case 0x41u:
        *(uint128 *)vector_1.m256i_i8 = 0u;
        vector_1.m256i_i64[2] = 0;
        vector_1.m256i_i64[3] = 0;
        value_112 = AT(uint64, value_2, 1224) != 0;
        value_113 = 4 * value_112;
        value_114 = mm256_movemask_pd((Vec256)v256_pcmpeqq(vector_1, AT(Vec256, value_2, 1232)));
        value_115 = (value_114 ^ 0xF) & 1;
        value_116 = value_115 + value_112;
        value_3 = (uint32)(value_113 + 8 * value_115);
        value_117 = (uint8)(value_114 ^ 0xF) >> 3;
        value_118 = (uint8)((value_114 ^ 0xF) & 2) >> 1;
        value_119 = (uint8)((value_114 ^ 0xF) & 4) >> 2;
        value_120 = value_118 + value_116;
        p_dest = (uint32)value_3 | (16 * value_118);
        arg_4 = (uint32)(value_120 + value_117 + value_119);
        value_4 = (uint32)p_dest | (32 * value_119) | (value_117 << 6);
        *pointer_4 = value_4;
        pointer_4[1] = arg_4;
        pointer_1 = pointer_4 + 2;
        continue;
      case 0x42u:
        value_32 = -(AT(uint64, value_2, 1496) != 0);
        goto LABEL_201;
      case 0x43u:
        value_32 = -(AT(uint64, value_2, 1488) != 0);
        goto LABEL_201;
      case 0x44u:
        pointer_1 = pointer_4;
        *((uint64 *)pointer_4 - 1) = v_pshufd((Vec128)*((uint64 *)pointer_4 - 1), 225).m128i_u64[0];
        continue;
      case 0x45u:
        value_24 = (uint32)*(pointer_4 - 1);
        value_25 = (uint32)*(pointer_4 - 2);
        p_dest = (uint32)*(pointer_4 - 4);
        value_26 = *(pointer_4 - 3);
        pointer_4 -= 4;
        value_8 = value_2;
        br_ssl_engine_switch_ccm_in(value_174, p_dest, value_26, AT(uint64, value_2, 1368), value_25, value_24);
        goto LABEL_3;
      case 0x46u:
        value_5 = (uint32)*(pointer_4 - 1);
        value_6 = (uint32)*(pointer_4 - 2);
        p_dest = (uint32)*(pointer_4 - 4);
        value_7 = *(pointer_4 - 3);
        pointer_4 -= 4;
        value_8 = value_2;
        br_ssl_engine_switch_ccm_out(value_174, p_dest, value_7, AT(uint64, value_2, 1368), value_6, value_5);
        goto LABEL_3;
      case 0x47u:
        value_54 = (uint32)*(pointer_4 - 1);
        p_dest = (uint32)*(pointer_4 - 3);
        value_55 = *(pointer_4 - 2);
        pointer_4 -= 3;
        value_8 = value_2;
        br_ssl_engine_switch_gcm_in(value_174, p_dest, value_55, AT(uint64, value_2, 1360), value_54);
        goto LABEL_3;
      case 0x48u:
        value_63 = (uint32)*(pointer_4 - 1);
        p_dest = (uint32)*(pointer_4 - 3);
        value_64 = *(pointer_4 - 2);
        pointer_4 -= 3;
        value_8 = value_2;
        br_ssl_engine_switch_gcm_out(value_174, p_dest, value_64, AT(uint64, value_2, 1360), value_63);
        goto LABEL_3;
      case 0x49u:
        value_50 = *(pointer_4 - 2) == 0;
        value_78 = (uint32)*(pointer_4 - 1);
        value_79 = *(pointer_4 - 3);
        p_dest = (uint32)*(pointer_4 - 5);
        value_80 = *(pointer_4 - 4);
        pointer_7 = pointer_4 - 5;
        value_21 = value_2;
        br_ssl_engine_switch_cbc_in(value_174, p_dest, value_80, value_79, *(uint64 *)(value_2 + 32 * (uint32)value_50 + 1352), value_78);
        goto LABEL_166;
      case 0x4Au:
        value_50 = *(pointer_4 - 2) == 0;
        value_91 = (uint32)*(pointer_4 - 1);
        value_92 = *(pointer_4 - 3);
        p_dest = (uint32)*(pointer_4 - 5);
        value_93 = *(pointer_4 - 4);
        pointer_7 = pointer_4 - 5;
        value_21 = value_2;
        br_ssl_engine_switch_cbc_out(value_174, p_dest, value_93, value_92, *(uint64 *)(value_2 + 32 * (uint32)value_50 + 1344), value_91);
        goto LABEL_166;
      case 0x4Bu:
        p_dest = (uint32)*(pointer_4 - 2);
        value_103 = *(pointer_4 - 1);
        pointer_4 -= 2;
        value_8 = value_2;
        br_ssl_engine_switch_chapol_in(value_174, p_dest, value_103);
        goto LABEL_3;
      case 0x4Cu:
        p_dest = (uint32)*(pointer_4 - 2);
        value_131 = *(pointer_4 - 1);
        pointer_4 -= 2;
        value_8 = value_2;
        br_ssl_engine_switch_chapol_out(value_174, p_dest, value_131);
        goto LABEL_3;
      case 0x4Du:
        value_171 = value_1;
        value_10 = AT(uint16, value_2, 1312);
        value_173 = (int64)pointer_1;
        current_p_dest_5 = pointer_4;
        pointer_32 = pointer_2;
        if ( !value_10 )
          goto LABEL_19;
        value_11 = 0;
        value_12 = *(uint32 *)value_173;
        value_13 = AT(uint64, value_172, 1304);
        while ( 1 )
        {
          if ( strlen(*(char **)(value_13 + 8 * value_11)) == value_12 )
          {
            p_dest = *(uint64 *)(value_13 + 8 * value_11);
            if ( !memcmp(s1, (void *)p_dest, value_12) )
              break;
          }
          if ( value_10 == ++value_11 )
          {
LABEL_19:
            pointer_1 = current_p_dest_5;
            value_2 = value_172;
            value_1 = value_171;
            *(uint32 *)value_173 = -1;
LABEL_20:
            pointer_2 = pointer_32;
            pointer_3 = &online_crypto_data_349d920;
            goto LABEL_4;
          }
        }
        pointer_1 = (int *)value_173;
        pointer_5 = pointer_32;
        value_2 = value_172;
        value_1 = value_171;
        pointer_4 = current_p_dest_5;
        pointer_3 = &online_crypto_data_349d920;
        *(uint32 *)value_173 = value_11;
        value_9 = *pointer_5;
        pointer_2 = pointer_5 + 1;
        if ( value_9 < 0x58u )
          goto LABEL_6;
LABEL_16:
        value_15 = 0;
        pointer_6 = (uint8 *)&online_crypto_data_349d920 + online_crypto_data_349e5d0[value_9 - 88];
        do
        {
          value_16 = value_15;
          value_17 = *pointer_6++;
          p_dest = value_17;
          value_15 = (value_16 << 7) | value_17 & 0x7F;
        }
        while ( (p_dest & 0x80u) != 0LL );
        value_3 = value_15;
        pointer_1 = pointer_4;
        value_4 = (uint32)pointer_2 - (uint32)&online_crypto_data_349d920 + (value_15 << 16);
        pointer_2 = pointer_6;
        *(uint32 *)(value_1 + 4 * value_3) = value_4;
        value_1 += 4 * value_3 + 4;
        continue;
      case 0x4Eu:
        value_104 = AT(uint64, value_2, 1280);
        if ( !value_104 )
        {
          *pointer_4 = 0;
          goto LABEL_202;
        }
        value_105 = AT(uint64, value_2, 1272);
        if ( value_104 < 5 )
        {
          value_106 = 0;
          value_107 = 0;
          goto LABEL_226;
        }
        if ( value_104 < 0x11 )
        {
          value_106 = 0;
          value_107 = 0;
LABEL_221:
          value_153 = value_106;
          value_154 = 4;
          vector_16 = (Vec128)value_107;
          if ( (value_104 & 3) != 0 )
            value_154 = AT(uint64, value_2, 1280) & 3LL;
          value_106 = value_104 - value_154;
          value_155 = value_153 + value_154;
          arg_4 = 16 * value_153;
          p_dest = value_155 - value_104;
          value_156 = value_105 + arg_4 + 8;
          do
          {
            *(uint128 *)vector_17.m256i_i8 = block_ab6580;
            vector_17.m256i_i64[2] = 0;
            vector_17.m256i_i64[3] = 0;
            vector_18.m128i_i32[0] = 3;
            vector_18.m128i_i32[1] = 3;
            vector_18.m128i_i32[2] = 3;
            vector_18.m128i_i32[3] = 3;
            vector_19 = AT(Vec256, value_156, 32);
            vector_20 = v_punpckldq(*(Vec128 *)value_156, AT(Vec128, value_156, 16));
            value_156 += 64;
            value_50 = p_dest == -4;
            p_dest += 4;
            vector_16 = v_paddd(v_paddd(vector_16, vector_18), v_pblendd(vector_20, AS(Vec128, v256_permd(vector_17, vector_19)), 12));
          }
          while ( !value_50 );
          vector_21 = v_paddd(vector_16, v_pshufd(vector_16, 238));
          value_107 = v_paddd(vector_21, v_pshufd(vector_21, 85)).m128i_u32[0];
          goto LABEL_226;
        }
        p_dest = 16;
        value_152 = value_105 + 200;
        vector_2 = AS(Vec128, 0u);
        arg_4 = AT(uint64, value_2, 1280);
        vector_3 = AS(Vec128, 0u);
        vector_4 = AS(Vec128, 0u);
        vector_5 = AS(Vec128, 0u);
        if ( (value_104 & 0xF) != 0 )
          p_dest = AT(uint64, value_2, 1280) & 0xFLL;
        value_106 = value_104 - p_dest;
        do
        {
          *(uint128 *)vector_6.m256i_i8 = block_ab6580;
          vector_6.m256i_i64[2] = 0;
          vector_6.m256i_i64[3] = 0;
          arg_4 -= 16LL;
          vector_7 = v_punpckldq(*(Vec128 *)(value_152 - 64), *(Vec128 *)(value_152 - 48));
          vector_8 = v_punpckldq(*(Vec128 *)value_152, AT(Vec128, value_152, 16));
          vector_9 = v_pblendd(v_punpckldq(*(Vec128 *)(value_152 - 192), *(Vec128 *)(value_152 - 176)), AS(Vec128, v256_permd(vector_6, *(Vec256 *)(value_152 - 160))), 12);
          vector_10 = v_pblendd(v_punpckldq(*(Vec128 *)(value_152 - 128), *(Vec128 *)(value_152 - 112)), AS(Vec128, v256_permd(vector_6, *(Vec256 *)(value_152 - 96))), 12);
          vector_11 = *(Vec256 *)(value_152 - 32);
          vector_12 = AT(Vec256, value_152, 32);
          value_152 += 256;
          vector_13.m128i_i32[0] = 3;
          vector_13.m128i_i32[1] = 3;
          vector_13.m128i_i32[2] = 3;
          vector_13.m128i_i32[3] = 3;
          vector_2 = v_paddd(v_paddd(vector_13, vector_2), vector_9);
          vector_3 = v_paddd(v_paddd(vector_13, vector_3), vector_10);
          vector_4 = v_paddd(v_paddd(vector_13, vector_4), v_pblendd(vector_7, AS(Vec128, v256_permd(vector_6, vector_11)), 12));
          vector_5 = v_paddd(v_paddd(vector_13, vector_5), v_pblendd(vector_8, AS(Vec128, v256_permd(vector_6, vector_12)), 12));
        }
        while ( p_dest != arg_4 );
        vector_14 = v_paddd(vector_5, v_paddd(vector_4, v_paddd(vector_3, vector_2)));
        vector_15 = v_paddd(vector_14, v_pshufd(vector_14, 238));
        value_107 = v_paddd(vector_15, v_pshufd(vector_15, 85)).m128i_u32[0];
        if ( (uint32)p_dest >= 5 )
          goto LABEL_221;
LABEL_226:
        value_157 = value_104 - value_106;
        value_4 = value_105 + 16 * value_106 + 8;
        do
        {
          value_3 = *(uint32 *)value_4;
          value_4 += 16;
          --value_157;
          value_107 += value_3 + 3;
        }
        while ( value_157 );
        *pointer_4 = value_107;
LABEL_202:
        pointer_1 = pointer_4 + 1;
        continue;
      case 0x4Fu:
        value_4 = *((uint8 *)pointer_4 - 4);
        *(pointer_4 - 2) = (uint32)*(pointer_4 - 2) >> value_4;
        continue;
      case 0x50u:
        value_123 = *(pointer_4 - 2);
        value_124 = AT(uint64, value_2, 1264);
        value_171 = value_1;
        value_125 = *(pointer_4 - 3);
        pointer_32 = pointer_2;
        current_p_dest_5 = pointer_4;
        value_126 = value_2;
        LOW32(src) = value_123;
        value_173 = (uint32)*(pointer_4 - 1);
        value_127 = (*(int64 ( **)(int64, uint64, int64, int64, uint64, void *))(*(uint64 *)value_124 + 48LL))(
                 value_124,
                 0,
                 value_3,
                 value_4,
                 arg_4,
                 &online_crypto_data_349d920);
        br_multihash_zero(&dest);
        wide_1 = *pointer_28;
        wide_3 = pointer_28[2];
        wide_2 = pointer_28[1];
        wide_5 = wide_2;
        wide_6 = wide_3;
        wide_4 = wide_1;
        br_multihash_init(&dest);
        br_multihash_update(&dest, value_164, 32);
        br_multihash_update(&dest, value_165, 32);
        *(uint64 *)&amount_1 = v_pinsrb(v_pinsrb((Vec128)3u, (Vec128)*(uint8 *)(value_126 - 164), 2), (Vec128)*(uint8 *)(value_126 - 30), 3).m128i_u64[0];
        LOW32(value_170) = LOW32(amount_1);
        br_multihash_update(&dest, &value_170, 4);
        br_multihash_update(&dest, pointer_29, *(uint8 *)(value_126 - 30));
        if ( value_125 )
        {
          p_dest = (uint32)value_125;
          br_multihash_out_4 = br_multihash_out(&dest, value_125, s2);
          if ( !br_multihash_out_4 )
          {
            value_149 = 26;
LABEL_215:
            value_2 = value_172;
            value_1 = value_171;
            pointer_2 = pointer_32;
            pointer_3 = &online_crypto_data_349d920;
            goto LABEL_234;
          }
          value_2 = value_172;
          br_multihash_out_5 = br_multihash_out_4;
          if ( !(uint32)src )
          {
            value_1 = value_171;
            goto LABEL_231;
          }
          value_128 = (int64)*(&online_crypto_pointer_a3ad70 + value_125 - 2);
          value_1 = value_171;
        }
        else
        {
          p_dest = 1;
          value_149 = 26;
          if ( !br_multihash_out(&dest, 1, s2) )
            goto LABEL_215;
          p_dest = 2;
          br_multihash_out_6 = br_multihash_out(&dest, 2, buffer_2);
          value_2 = value_172;
          value_1 = value_171;
          pointer_2 = pointer_32;
          pointer_3 = &online_crypto_data_349d920;
          if ( !br_multihash_out_6 )
            goto LABEL_234;
          if ( !(uint32)src )
          {
            br_multihash_out_5 = 36;
LABEL_231:
            p_dest = (int64)s2;
            value_158 = value_127 + 8;
            value_151 = value_2;
            if ( !(*(uint32 ( **)(uint64, int64 *, uint64, int64, void *, int64, double, double))(value_2 + 1496))(
                    AT(uint64, value_2, 1480),
                    s2,
                    br_multihash_out_5,
                    value_158,
                    s1,
                    value_173,
                    amount_1,
                    *(double *)&wide_2) )
              goto LABEL_211;
            goto LABEL_232;
          }
          br_multihash_out_5 = 36;
          value_128 = 0;
        }
        p_dest = value_173;
        value_150 = value_127 + 8;
        value_151 = value_2;
        if ( !(*(uint32 ( **)(void *, int64, int64, uint64, int64, uint64 *, double, double))(value_2 + 1488))(
                s1,
                value_173,
                value_128,
                br_multihash_out_5,
                value_150,
                n,
                amount_1,
                *(double *)&wide_2)
          || (p_dest = (int64)s2, memcmp(n, s2, br_multihash_out_5)) )
        {
LABEL_211:
          value_149 = 27;
          goto LABEL_233;
        }
LABEL_232:
        value_149 = 0;
LABEL_233:
        pointer_2 = pointer_32;
        pointer_3 = &online_crypto_data_349d920;
        value_2 = value_151;
LABEL_234:
        current_p_dest_3 = current_p_dest_5;
        *(current_p_dest_5 - 3) = value_149;
        pointer_1 = current_p_dest_3 - 2;
        continue;
      case 0x51u:
        pointer_13 = pointer_4;
        value_60 = AT(uint64, value_2, 824);
        pointer_1 = pointer_13;
        if ( !value_60 )
          continue;
        value_61 = (uint32)*(pointer_13 - 1);
        value_62 = (uint32)*(pointer_13 - 2);
        current_p_dest_5 = pointer_13;
        pointer_14 = *(void **)(value_2 + 800);
        pointer_32 = pointer_2;
        pointer_15 = (uint64 *)value_2;
        p_dest = value_174 + value_62;
        if ( value_60 >= value_61 )
          value_60 = value_61;
        memcpy(pointer_14, (void *)p_dest, value_60);
        if ( *((uint8 *)pointer_15 - 2012) == 22 )
        {
          p_dest = pointer_15[100];
          br_multihash_update(pointer_31, p_dest, value_60);
        }
        current_p_dest = current_p_dest_5;
        *(current_p_dest_5 - 2) = value_60 + value_62;
        *(current_p_dest - 1) = value_61 - value_60;
        pointer_15[100] += value_60;
        pointer_15[103] -= value_60;
LABEL_151:
        pointer_1 = current_p_dest;
        value_2 = (int64)pointer_15;
        goto LABEL_20;
      case 0x52u:
        value_18 = *(uint8 *)pointer_1;
        LOW8(dest) = *(uint8 *)pointer_1;
        if ( AT(uint64, value_2, 824) )
        {
          if ( *(uint8 *)(value_2 - 2012) == 22 )
          {
            p_dest = (int64)&dest;
            value_173 = (int64)pointer_1;
            value_19 = value_2;
            br_multihash_update(pointer_31, &dest, 1);
            value_2 = value_19;
            pointer_1 = (int *)value_173;
            value_18 = dest;
            pointer_3 = &online_crypto_data_349d920;
          }
          value_4 = AT(uint64, value_2, 800);
          value_3 = value_4 + 1;
          AT(uint64, value_2, 800) = value_4 + 1;
          *(uint8 *)value_4 = value_18;
          --AT(uint64, value_2, 824);
          value_20 = -1;
        }
        else
        {
          value_20 = 0;
        }
LABEL_185:
        *pointer_1 = value_20;
        pointer_1 = pointer_4;
        continue;
      case 0x53u:
        value_38 = AT(uint64, value_2, 1264);
LABEL_128:
        value_98 = (uint32)*pointer_1;
        p_dest = (int64)s1;
        pointer_7 = pointer_1;
        value_21 = value_2;
        (*(void ( **)(int64, void *, int64, int64, uint64, void *))(*(uint64 *)value_38 + 24LL))(value_38, s1, value_98, value_4, arg_4, &online_crypto_data_349d920);
        goto LABEL_166;
      case 0x54u:
        value_33 = AT(uint64, value_2, 1264);
LABEL_102:
        value_8 = value_2;
        (*(void ( **)(int64, int64, int64, int64, uint64, void *))(*(uint64 *)value_33 + 32LL))(value_33, p_dest, value_3, value_4, arg_4, &online_crypto_data_349d920);
LABEL_3:
        value_2 = value_8;
        pointer_3 = &online_crypto_data_349d920;
        pointer_1 = pointer_4;
        continue;
      case 0x55u:
        value_31 = value_2;
        value_32 = (*(int64 ( **)(uint64, int64, int64, int64, uint64, void *))(**(uint64 **)(value_2 + 1264) + 40LL))(
                AT(uint64, value_2, 1264),
                p_dest,
                value_3,
                value_4,
                arg_4,
                &online_crypto_data_349d920);
        value_2 = value_31;
        pointer_3 = &online_crypto_data_349d920;
LABEL_201:
        *pointer_4 = value_32;
        goto LABEL_202;
      case 0x56u:
        p_dest = (uint32)*pointer_1;
        pointer_7 = pointer_1;
        value_21 = value_2;
        (*(void ( **)(uint64, int64, int64, int64, uint64, void *))(**(uint64 **)(value_2 + 1264) + 16LL))(
          AT(uint64, value_2, 1264),
          p_dest,
          value_3,
          value_4,
          arg_4,
          &online_crypto_data_349d920);
        goto LABEL_166;
      case 0x57u:
        p_dest = 0;
        value_50 = *pointer_1 == 0;
        pointer_7 = pointer_1;
        value_21 = value_2;
        if ( !value_50 )
          p_dest = value_163;
        (*(void ( **)(uint64, int64, int64, int64, uint64, void *))(**(uint64 **)(value_2 + 1264) + 8LL))(
          AT(uint64, value_2, 1264),
          p_dest,
          value_3,
          value_4,
          arg_4,
          &online_crypto_data_349d920);
LABEL_166:
        value_2 = value_21;
        pointer_1 = pointer_7;
        pointer_3 = &online_crypto_data_349d920;
        continue;
      default:
        goto LABEL_16;
    }
  }
}
// clang-format on

// Clears the multi hash context.
void br_multihash_zero(uint128 *pointer_1) {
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
}

// Starts all configured hashes.
int64 br_multihash_init(uint64 *pointer_1) {
    int64 value_1, result, value_2, value_3, value_4, value_5, value_6;
    uint8 buffer_1[232];

    pointer_1[16] = 0;
    value_1 = pointer_1[46];
    if (value_1) {
        (*(void (**)(uint8 *))(value_1 + 16))(buffer_1);
        result = (*(int64(**)(uint8 *, uint64 *))(value_1 + 40))(buffer_1, pointer_1 + 17);
    }
    value_2 = pointer_1[47];
    if (value_2) {
        (*(void (**)(uint8 *))(value_2 + 16))(buffer_1);
        result = (*(int64(**)(uint8 *, uint64 *))(value_2 + 40))(buffer_1, pointer_1 + 19);
    }
    value_3 = pointer_1[48];
    if (value_3) {
        (*(void (**)(uint8 *))(value_3 + 16))(buffer_1);
        result = (*(int64(**)(uint8 *, char *))(value_3 + 40))(buffer_1, (char *)pointer_1 + 172);
    }
    value_4 = pointer_1[49];
    if (value_4) {
        (*(void (**)(uint8 *))(value_4 + 16))(buffer_1);
        result = (*(int64(**)(uint8 *, char *))(value_4 + 40))(buffer_1, (char *)pointer_1 + 204);
    }
    value_5 = pointer_1[50];
    if (value_5) {
        (*(void (**)(uint8 *))(value_5 + 16))(buffer_1);
        result = (*(int64(**)(uint8 *, uint64 *))(value_5 + 40))(buffer_1, pointer_1 + 30);
    }
    value_6 = pointer_1[51];
    if (value_6) {
        (*(void (**)(uint8 *))(value_6 + 16))(buffer_1);
        return (*(int64(**)(uint8 *, uint64 *))(value_6 + 40))(buffer_1, pointer_1 + 38);
    }
    return result;
}

// Feeds data into all hashes.
void br_multihash_update(void *pointer_1, uint64 arg_1, int64 arg_2) {
    uint64 value_1, value_3, value_4, value_5, value_10, value_11, value_12, value_13;
    int64 value_2, value_6, value_9;
    uint32 value_7;
    char value_8;
    char *text_1;
    uint8 buffer_1[208];

    if (arg_2) {
        value_1 = arg_2;
        value_2 = *((uint64 *)pointer_1 + 16) & 0x7FLL;
        do {
            value_13 = value_2;
            value_3 = 128 - value_2;
            if (128 - value_2 >= value_1)
                value_3 = value_1;
            memcpy((char *)pointer_1 + value_2, (void *)arg_1, value_3);
            value_4 = value_13;
            *((uint64 *)pointer_1 + 16) += value_3;
            value_13 = value_3;
            value_2 = value_3 + value_4;
            if (value_2 == 128) {
                value_5 = 0;
                value_12 = arg_1;
                value_11 = value_1;
                do {
                    value_9 = *((uint64 *)pointer_1 + value_5 + 46);
                    value_10 = value_5 + 1;
                    if (value_9) {
                        if (value_10 < 5) {
                            value_6 = 136;
                            value_7 = ((uint32)value_5 >> 1) + 4 * (value_5 + (value_5 & ((uint32)value_5 >> 1)));
                            value_8 = 2;
                        } else {
                            value_7 = value_5 - 4;
                            value_6 = 240;
                            value_8 = 6;
                        }
                        text_1 = (char *)pointer_1 + value_6 + ((uint64)value_7 << value_8);
                        (*(void (**)(uint8 *, char *, int64))(value_9 + 48))(buffer_1, text_1, *((uint64 *)pointer_1 + 16) - 128LL);
                        (*(void (**)(uint8 *, void *, int64))(value_9 + 24))(buffer_1, pointer_1, 128);
                        (*(void (**)(uint8 *, char *))(value_9 + 40))(buffer_1, text_1);
                    }
                    value_5 = value_10;
                } while (value_10 != 6);
                value_1 = value_11;
                arg_1 = value_12;
                value_2 = 0;
            }
            arg_1 += value_13;
            value_1 -= value_13;
        } while (value_1);
    }
}

// Reads the digest of one hash.
int64 br_multihash_out(int64 arg_1, int arg_2, int64 arg_3) {
    int64 value_1, value_3;
    uint32 value_2;
    char value_4;
    uint8 buffer_1[240];

    value_1 = *(uint64 *)(arg_1 + 8LL * arg_2 + 360);
    if (!value_1)
        return 0;
    if (arg_2 < 5) {
        value_2 = ((uint32)(arg_2 - 1) >> 1) + 4 * ((((uint32)(arg_2 - 1) >> 1) & (arg_2 - 1)) + arg_2 - 1);
        value_3 = 136;
        value_4 = 2;
    } else {
        value_2 = arg_2 - 5;
        value_3 = 240;
        value_4 = 6;
    }
    (*(void (**)(uint8 *, uint64, uint64))(value_1 + 48))(buffer_1, ((uint64)value_2 << value_4) + arg_1 + value_3,
                                                          AT(uint64, arg_1, 128) & 0xFFFFFFFFFFFFFF80LL);
    (*(void (**)(uint8 *, int64, int64))(value_1 + 24))(buffer_1, arg_1, AT(uint64, arg_1, 128) & 0x7FLL);
    (*(void (**)(uint8 *, int64))(value_1 + 32))(buffer_1, arg_3);
    return (AT(uint32, value_1, 8) >> 8) & 0x7F;
}

// ============================================================================
//  TLS Engine
// ============================================================================

// Records an engine error.
void br_ssl_engine_fail(int64 arg_1, int arg_2) {
    if (AT(uint8, arg_1, 96)) {
        AT(uint8, arg_1, 96) = 0;
        *(uint32 *)arg_1 = arg_2;
    }
}

// Sets the input and output record buffers.
void br_ssl_engine_set_buffers_bidi(int64 arg_1, int64 arg_2, uint64 arg_3, int arg_4) {
    int64 value_1, value_3, value_4, value_6, value_7, value_11, value_13, value_14, value_15;
    uint64 value_2, value_8, value_9, value_12;
    bool value_5;
    char value_10;

    if (arg_2) {
        if (arg_4) {
            if (arg_3 <= 0x599) {
                AT(uint8, arg_1, 96) = 0;
                *(uint32 *)arg_1 = 1;
                return;
            }
            value_9 = 17306;
            if (arg_3 >= 0x439B)
                value_9 = arg_3;
            value_8 = value_9 - 16709;
            value_7 = arg_2 + value_9 - 16709;
            arg_3 -= value_9 - 16709;
        } else {
            value_7 = 0;
            value_8 = 0;
        }
        AT(uint16, arg_1, 96) = 3;
        *(uint32 *)arg_1 = 0;
        AT(uint32, arg_1, 102) = 0;
        AT(uint16, arg_1, 99) = 0;
        AT(uint64, arg_1, 8) = arg_2;
        AT(uint64, arg_1, 24) = arg_3;
        value_10 = 14;
        if (!value_7) {
            value_8 = arg_3;
            value_7 = arg_2;
        }
        AT(uint64, arg_1, 16) = value_7;
        AT(uint64, arg_1, 32) = value_8;
        if (value_8 >= 0x4055 && arg_3 >= 0x4145 || (value_10 = 12, value_8 >= 0x2055 && arg_3 >= 0x2145) ||
            value_8 >= 0x1055 && arg_3 >= 0x1145 || (value_10 = 11, value_8 >= 0x855 && arg_3 >= 0x945) ||
            (value_10 = 10, value_8 >= 0x455 && arg_3 >= 0x545) || (value_10 = 9, value_8 >= 0x255 && arg_3 >= 0x345)) {
            AT(uint16, arg_1, 40) = 1 << value_10;
            AT(uint8, arg_1, 42) = value_10;
            AT(uint8, arg_1, 43) = 0;
            AT(uint64, arg_1, 696) = &online_crypto_data_a3ab30;
            AT(uint128, arg_1, 48) = 0u;
            AT(uint64, arg_1, 64) = 5;
            value_11 = AT(uint64, arg_1, 32);
            value_12 = AT(uint16, arg_1, 40);
            AT(uint64, arg_1, 72) = 5;
            value_13 = value_11 - 5;
            value_14 = value_12 + 5;
            value_5 = (uint64)(value_11 - 16395) < 0xFFFFFFFFFFFFBFFFLL;
            value_15 = 16389;
            if (!value_5)
                value_15 = value_13;
            if (value_15 - 5 <= value_12)
                value_14 = value_15;
            AT(uint64, arg_1, 80) = value_14;
            AT(uint64, arg_1, 88) = 5;
        } else {
            AT(uint8, arg_1, 96) = 0;
            *(uint32 *)arg_1 = 1;
        }
    } else {
        AT(uint16, arg_1, 96) = 3;
        *(uint32 *)arg_1 = 0;
        AT(uint32, arg_1, 102) = 0;
        AT(uint16, arg_1, 99) = 0;
        if (!AT(uint64, arg_1, 8)) {
            AT(uint8, arg_1, 96) = 0;
            *(uint32 *)arg_1 = 1;
        }
        AT(uint64, arg_1, 696) = &online_crypto_data_a3ab30;
        AT(uint128, arg_1, 48) = 0u;
        AT(uint64, arg_1, 64) = 5;
        value_1 = AT(uint64, arg_1, 32);
        value_2 = AT(uint16, arg_1, 40);
        AT(uint64, arg_1, 72) = 5;
        value_3 = value_1 - 5;
        value_4 = value_2 + 5;
        value_5 = (uint64)(value_1 - 16395) < 0xFFFFFFFFFFFFBFFFLL;
        value_6 = 16389;
        if (!value_5)
            value_6 = value_3;
        if (value_6 - 5 <= value_2)
            value_4 = value_6;
        AT(uint64, arg_1, 80) = value_4;
        AT(uint64, arg_1, 88) = 5;
    }
}

// Seeds the engine's random generator.
int64 br_ssl_engine_init_rand(int64 arg_1) {
    int value_1, value_4;
    int64 value_2, result;
    uint32 (*value_3)(int64);

    value_1 = AT(uint32, arg_1, 1432);
    if (value_1) {
        if (AT(uint32, arg_1, 1436))
            goto LABEL_12;
        goto LABEL_8;
    }
    value_2 = AT(uint64, arg_1, 3352);
    if (!value_2) {
        value_2 = AT(uint64, arg_1, 3360);
        if (!value_2) {
            value_2 = AT(uint64, arg_1, 3336);
            if (!value_2) {
                if (!AT(uint8, arg_1, 96))
                    return 0;
                AT(uint8, arg_1, 96) = 0;
                value_4 = 2;
                goto LABEL_15;
            }
        }
    }
    br_hmac_drbg_init((uint64 *)(arg_1 + 1288), value_2, 0, 0);
    value_1 = 1;
    AT(uint32, arg_1, 1432) = 1;
    if (!AT(uint32, arg_1, 1436)) {
    LABEL_8:
        value_3 = (uint32 (*)(int64))br_prng_seeder_system(0);
        if (value_3) {
            if (value_3(arg_1 + 1288))
                AT(uint32, arg_1, 1432) = 2;
        }
        AT(uint32, arg_1, 1436) = 1;
        value_1 = AT(uint32, arg_1, 1432);
    }
LABEL_12:
    result = 1;
    if (value_1 > 1)
        return result;
    if (AT(uint8, arg_1, 96)) {
        value_4 = 8;
        AT(uint8, arg_1, 96) = 0;
    LABEL_15:
        *(uint32 *)arg_1 = value_4;
    }
    return 0;
}

// Adds entropy to the random generator.
int64 br_ssl_engine_inject_entropy(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result, value_1;

    if (AT(uint32, arg_1, 1432))
        goto LABEL_6;
    result = AT(uint64, arg_1, 3352);
    if (result || (result = AT(uint64, arg_1, 3360)) != 0 || (result = AT(uint64, arg_1, 3336)) != 0) {
        value_1 = arg_3;
        br_hmac_drbg_init((uint64 *)(arg_1 + 1288), result, 0, 0);
        arg_3 = value_1;
        AT(uint32, arg_1, 1432) = 1;
    LABEL_6:
        result = br_hmac_drbg_update(arg_1 + 1288, arg_2, arg_3);
        AT(uint32, arg_1, 1432) = 2;
        return result;
    }
    if (AT(uint8, arg_1, 96)) {
        AT(uint8, arg_1, 96) = 0;
        *(uint32 *)arg_1 = 2;
    }
    return result;
}

// Tells whether no incoming record is partly received.
int64 br_ssl_engine_recvrec_finished(int64 arg_1) {
    int64 result;

    result = 1;
    if ((AT(uint8, arg_1, 96) | 2) == 3) {
        if (AT(uint64, arg_1, 64))
            return AT(uint64, arg_1, 48) < 5u;
    }
    return result;
}

// Limits a plaintext record to 16 KB.
int64 clear_max_plaintext(int64 arg_1, int64 *pointer_1, uint64 *pointer_2) {
    int64 result;

    result = *pointer_1;
    if ((uint64)(*pointer_2 - *pointer_1) >= 0x4001) {
        result += 0x4000;
        *pointer_2 = result;
    }
    return result;
}

// Writes the header of an unencrypted record.
// clang-format off
int64  clear_encrypt(int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5)
{
  __int64 _DX;
  int64 result;

  *(uint8 *)(arg_4 - 5) = arg_2;
  *(uint8 *)(arg_4 - 4) = BYTE1(arg_3);
  *(uint8 *)(arg_4 - 3) = arg_3;
  result = arg_4 - 5;
  _DX = *(uint16 *)arg_5;
  __asm { movbe   [rcx-2], dx }
  *(uint64 *)arg_5 += 5LL;
  return result;
}
// clang-format on

// Sets the list of cipher suites.
void *br_ssl_engine_set_suites(void *pointer_1, int64 arg_1, int64 arg_2) {
    char value_1;
    uint64 value_2;
    void *result;

    value_1 = arg_2;
    value_2 = 2 * arg_2;
    if (value_2 < 0x61) {
        result = memcpy((char *)pointer_1 + 1444, (void *)arg_1, value_2);
        *((uint8 *)pointer_1 + 1540) = value_1;
    } else if (*((uint8 *)pointer_1 + 96)) {
        *((uint8 *)pointer_1 + 96) = 0;
        *(uint32 *)pointer_1 = 1;
    }
    return result;
}

// Passes pending handshake bytes into a record. Careful: this C does not know where the original gets rax from;
// the ELF uses the exact code.
uint64 br_ssl_engine_flush_record(int64 arg_1) {
    int64 value_1, value_4, value_5;
    uint64 value_2, value_3, value_6, result;
    uint64 buffer_1[2];

    value_1 = AT(uint64, arg_1, 2912) - AT(uint64, arg_1, 2920);
    if (value_1) {
        if (AT(uint8, arg_1, 96) == 3 && AT(uint64, arg_1, 8) == AT(uint64, arg_1, 16))
            AT(uint8, arg_1, 96) = 2;
        value_2 = AT(uint64, arg_1, 72) + value_1;
        AT(uint64, arg_1, 72) = value_2;
        value_3 = AT(uint64, arg_1, 80);
        if (value_2 >= value_3) {
            value_3 = value_2 + 1;
            AT(uint64, arg_1, 80) = value_2 + 1;
            value_4 = AT(uint64, arg_1, 88);
            buffer_1[0] = value_2 - value_4;
            if (value_2 != value_4) {
                value_3 = (*(int64(**)(int64, uint64, uint64, int64, uint64 *))(AT(uint64, arg_1, 696) + 16LL))(
                              arg_1 + 696, AT(uint8, arg_1, 100), AT(uint16, arg_1, 104), AT(uint64, arg_1, 16) + value_4, buffer_1) -
                          AT(uint64, arg_1, 16);
                AT(uint64, arg_1, 72) = value_3;
                AT(uint64, arg_1, 80) = value_3;
                value_2 = value_3;
                AT(uint64, arg_1, 88) = value_3 + buffer_1[0];
            }
        }
    } else {
        value_2 = AT(uint64, arg_1, 72);
        value_3 = AT(uint64, arg_1, 80);
    }
    if (value_2 != value_3) {
        value_5 = AT(uint64, arg_1, 88);
        value_3 = value_2;
        if (value_2 != value_5) {
            buffer_1[0] = value_2 - value_5;
            value_3 = (*(int64(**)(int64, uint64, uint64, int64, uint64 *))(AT(uint64, arg_1, 696) + 16LL))(
                          arg_1 + 696, AT(uint8, arg_1, 100), AT(uint16, arg_1, 104), AT(uint64, arg_1, 16) + value_5, buffer_1) -
                      AT(uint64, arg_1, 16);
            AT(uint64, arg_1, 72) = value_3;
            AT(uint64, arg_1, 80) = value_3;
            AT(uint64, arg_1, 88) = value_3 + buffer_1[0];
        }
    }
    if ((AT(uint8, arg_1, 96) & 0xFE) != 2) {
        AT(uint64, arg_1, 2936) = 0;
        goto LABEL_16;
    }
    value_6 = AT(uint64, arg_1, 80) - value_3;
    AT(uint64, arg_1, 2936) = value_6;
    if (!value_6) {
    LABEL_16:
        result = 0;
        goto LABEL_17;
    }
    result = AT(uint64, arg_1, 16) + value_3;
LABEL_17:
    AT(uint64, arg_1, 2912) = result;
    AT(uint64, arg_1, 2920) = result;
    return result;
}

// Returns the buffer for outgoing application data.
int64 br_ssl_engine_sendapp_buf(void *pointer_1, int64 arg_1) {
    int64 value_1;

    if ((*((uint8 *)pointer_1 + 1280) & 1) != 0 && (*((uint8 *)pointer_1 + 96) & 0xFE) == 2) {
        value_1 = *((uint64 *)pointer_1 + 10) - *((uint64 *)pointer_1 + 9);
        *(uint64 *)arg_1 = value_1;
        if (value_1)
            return *((uint64 *)pointer_1 + 9) + *((uint64 *)pointer_1 + 2);
    } else {
        *(uint64 *)arg_1 = 0;
    }
    return 0;
}

// Accepts written application data.
uint64 br_ssl_engine_sendapp_ack(int64 arg_1, int64 arg_2) {
    uint64 result, value_1, value_4;
    int64 value_2, value_3;

    if (AT(uint8, arg_1, 96) == 3) {
        result = AT(uint64, arg_1, 8);
        if (result == AT(uint64, arg_1, 16))
            AT(uint8, arg_1, 96) = 2;
    }
    value_1 = AT(uint64, arg_1, 72) + arg_2;
    AT(uint64, arg_1, 72) = value_1;
    if (value_1 >= AT(uint64, arg_1, 80)) {
        value_4 = result;
        result = value_1 + 1;
        AT(uint64, arg_1, 80) = value_1 + 1;
        value_2 = AT(uint64, arg_1, 88);
        value_4 = value_1 - value_2;
        if (value_1 != value_2) {
            value_3 = (*(int64(**)(int64, uint64, uint64, int64, uint64 *))(AT(uint64, arg_1, 696) + 16LL))(
                          arg_1 + 696, AT(uint8, arg_1, 100), AT(uint16, arg_1, 104), AT(uint64, arg_1, 16) + value_2, &value_4) -
                      AT(uint64, arg_1, 16);
            AT(uint64, arg_1, 72) = value_3;
            AT(uint64, arg_1, 80) = value_3;
            result = value_4 + value_3;
            AT(uint64, arg_1, 88) = result;
        }
    }
    return result;
}

// Returns received application data.
int64 br_ssl_engine_recvapp_buf(void *pointer_1, int64 arg_1) {
    int64 value_1;

    if ((*((uint8 *)pointer_1 + 1280) & 1) != 0 && *((uint8 *)pointer_1 + 99) == 23 && (*((uint8 *)pointer_1 + 96) | 2) == 3) {
        value_1 = *((uint64 *)pointer_1 + 7) - *((uint64 *)pointer_1 + 6);
        *(uint64 *)arg_1 = value_1;
        if (value_1)
            return *((uint64 *)pointer_1 + 6) + *((uint64 *)pointer_1 + 1);
    } else {
        *(uint64 *)arg_1 = 0;
    }
    return 0;
}

// Releases read application data.
int64 br_ssl_engine_recvapp_ack(int64 arg_1, int64 arg_2) {
    int64 value_1, result;

    value_1 = AT(uint64, arg_1, 48) + arg_2;
    AT(uint64, arg_1, 48) = value_1;
    if (value_1 == AT(uint64, arg_1, 56)) {
        if (AT(uint64, arg_1, 64)) {
            AT(uint64, arg_1, 56) = 5;
            AT(uint64, arg_1, 48) = 5;
        } else {
            result = arg_1 + 48;
            AT(uint128, arg_1, 48) = 0u;
            AT(uint64, arg_1, 64) = 5;
            if (AT(uint8, arg_1, 96) == 1)
                AT(uint8, arg_1, 96) = 3;
        }
    }
    return result;
}

// Releases read record payload.
int64 br_ssl_engine_recvpld_ack(int64 arg_1, int64 arg_2) {
    int64 value_1, result;

    value_1 = AT(uint64, arg_1, 48) + arg_2;
    AT(uint64, arg_1, 48) = value_1;
    if (value_1 == AT(uint64, arg_1, 56)) {
        if (AT(uint64, arg_1, 64)) {
            AT(uint64, arg_1, 56) = 5;
            AT(uint64, arg_1, 48) = 5;
        } else {
            result = arg_1 + 48;
            AT(uint128, arg_1, 48) = 0u;
            AT(uint64, arg_1, 64) = 5;
            if (AT(uint8, arg_1, 96) == 1)
                AT(uint8, arg_1, 96) = 3;
        }
    }
    return result;
}

// Returns record bytes waiting to be sent.
int64 br_ssl_engine_sendrec_buf(void *pointer_1, int64 arg_1) {
    uint64 value_1, value_3;
    bool value_2;
    int64 result;

    if ((*((uint8 *)pointer_1 + 96) & 0xFE) != 2 || (value_1 = *((uint64 *)pointer_1 + 11), value_2 = value_1 <= *((uint64 *)pointer_1 + 9),
                                                     value_3 = value_1 - *((uint64 *)pointer_1 + 9), value_2)) {
        result = 0;
        *(uint64 *)arg_1 = 0;
    } else {
        *(uint64 *)arg_1 = value_3;
        return *((uint64 *)pointer_1 + 9) + *((uint64 *)pointer_1 + 2);
    }
    return result;
}

// Marks record bytes as sent.
int64 br_ssl_engine_sendrec_ack(int64 arg_1, int64 arg_2) {
    int64 result, value_1, value_3, value_4, value_5, value_6;
    uint64 value_2;

    result = arg_2 + AT(uint64, arg_1, 72);
    AT(uint64, arg_1, 72) = result;
    AT(uint64, arg_1, 80) = result;
    if (result == AT(uint64, arg_1, 88)) {
        value_5 = 5;
        value_6 = AT(uint64, arg_1, 32) - 5LL;
        (*(void (**)(int64, int64 *, int64 *))(AT(uint64, arg_1, 696) + 8LL))(arg_1 + 696, &value_5, &value_6);
        result = value_6;
        value_1 = value_5;
        value_2 = AT(uint16, arg_1, 40);
        value_3 = value_6;
        value_4 = value_5 + value_2;
        AT(uint64, arg_1, 72) = value_5;
        if (value_3 - value_1 <= value_2)
            value_4 = result;
        AT(uint64, arg_1, 80) = value_4;
        AT(uint64, arg_1, 88) = value_1;
        if (AT(uint8, arg_1, 96) == 2)
            AT(uint8, arg_1, 96) = 3;
        if (arg_2 && (AT(uint8, arg_1, 100) != 23 || (AT(uint8, arg_1, 1280) & 1) == 0))
            return jump_handshake(arg_1, 0);
    }
    return result;
}

// Runs the handshake processor on the available data. Careful: this C does not know where the original gets rax
// from; the ELF uses the exact code.
int64 jump_handshake(int64 arg_1, char arg_2) {
    int64 value_2, value_3, value_4, value_5, value_6, result, value_8, value_10, value_11, value_12, value_13, value_14;
    uint8 value_1;
    char value_7;
    uint64 value_9;
    uint64 buffer_1[6];

    do {
        value_1 = AT(uint8, arg_1, 96);
        if ((value_1 | 2) == 3 && (value_2 = AT(uint64, arg_1, 48), (value_3 = AT(uint64, arg_1, 56) - value_2) != 0)) {
            value_4 = AT(uint64, arg_1, 8);
            AT(uint64, arg_1, 2904) = value_4 + value_2;
            if (value_4 && AT(uint8, arg_1, 99) == 23)
                value_3 = 0;
        } else {
            AT(uint64, arg_1, 2904) = 0;
            value_3 = 0;
        }
        if ((value_1 & 0xFE) == 2 && (value_5 = AT(uint64, arg_1, 72), (value_6 = AT(uint64, arg_1, 80) - value_5) != 0)) {
            value_14 = AT(uint64, arg_1, 16);
            AT(uint64, arg_1, 2912) = value_14 + value_5;
            AT(uint64, arg_1, 2920) = value_14 + value_5;
            if (value_14 && value_5 != AT(uint64, arg_1, 88))
                value_6 = 0;
        } else {
            value_6 = 0;
            AT(uint128, arg_1, 2912) = 0u;
        }
        AT(uint64, arg_1, 2928) = value_3;
        AT(uint64, arg_1, 2936) = value_6;
        AT(uint8, arg_1, 2952) = arg_2;
        result = (*(int64(**)(int64))(arg_1 + 2944))(arg_1 + 2112);
        value_7 = AT(uint8, arg_1, 96);
        if (!value_7)
            break;
        value_8 = AT(uint64, arg_1, 2912) - AT(uint64, arg_1, 2920);
        if (value_8) {
            if (value_7 == 3 && AT(uint64, arg_1, 8) == AT(uint64, arg_1, 16))
                AT(uint8, arg_1, 96) = 2;
            value_9 = AT(uint64, arg_1, 72) + value_8;
            AT(uint64, arg_1, 72) = value_9;
            if (value_9 >= AT(uint64, arg_1, 80)) {
                AT(uint64, arg_1, 80) = value_9 + 1;
                value_10 = AT(uint64, arg_1, 88);
                buffer_1[0] = value_9 - value_10;
                if (value_9 != value_10) {
                    value_11 = (*(int64(**)(int64, uint64, uint64, int64, uint64 *))(AT(uint64, arg_1, 696) + 16LL))(
                                   arg_1 + 696, AT(uint8, arg_1, 100), AT(uint16, arg_1, 104), AT(uint64, arg_1, 16) + value_10, buffer_1) -
                               AT(uint64, arg_1, 16);
                    AT(uint64, arg_1, 72) = value_11;
                    AT(uint64, arg_1, 80) = value_11;
                    AT(uint64, arg_1, 88) = buffer_1[0] + value_11;
                }
            }
        }
        result = AT(uint64, arg_1, 2928);
        value_12 = value_3 - result;
        if (!value_12)
            break;
        value_13 = AT(uint64, arg_1, 48) + value_12;
        AT(uint64, arg_1, 48) = value_13;
        if (value_13 == AT(uint64, arg_1, 56)) {
            if (AT(uint64, arg_1, 64)) {
                AT(uint64, arg_1, 56) = 5;
                AT(uint64, arg_1, 48) = 5;
            } else {
                AT(uint128, arg_1, 48) = 0u;
                AT(uint64, arg_1, 64) = 5;
                if (AT(uint8, arg_1, 96) == 1)
                    AT(uint8, arg_1, 96) = 3;
            }
        }
        arg_2 = 0;
    } while (!result);
    return result;
}

// Returns room for incoming record bytes.
int64 br_ssl_engine_recvrec_buf(void *pointer_1, int64 arg_1) {
    int64 result, value_1;
    uint64 value_2;

    if (!*((uint8 *)pointer_1 + 98) && (*((uint8 *)pointer_1 + 96) | 2) == 3 &&
        (value_1 = *((uint64 *)pointer_1 + 6), value_1 == *((uint64 *)pointer_1 + 7))) {
        value_2 = *((uint64 *)pointer_1 + 3) - value_1;
        if (*((uint64 *)pointer_1 + 8) < value_2)
            value_2 = *((uint64 *)pointer_1 + 8);
        *(uint64 *)arg_1 = value_2;
        return *((uint64 *)pointer_1 + 6) + *((uint64 *)pointer_1 + 1);
    } else {
        result = 0;
        *(uint64 *)arg_1 = 0;
    }
    return result;
}

// Processes received record bytes.
// clang-format off
int16  br_ssl_engine_recvrec_ack(int64 arg_1, int64 arg_2)
{
  __int64 _RAX;
  uint8 value_1;
  uint64 value_2, value_7, value_9;
  int64 value_3, value_4, value_6;
  int value_5;
  uint32 value_8;
  uint64 *pointer_1;

  value_1 = AT(uint8, arg_1, 96);
  if ( value_1 == 3 )
  {
    value_1 = 3;
    if ( AT(uint64, arg_1, 8) == AT(uint64, arg_1, 16) )
    {
      value_1 = 1;
      AT(uint8, arg_1, 96) = 1;
    }
  }
  pointer_1 = (uint64 *)(arg_1 + 48);
  value_2 = arg_2 + AT(uint64, arg_1, 48);
  AT(uint64, arg_1, 48) = value_2;
  AT(uint64, arg_1, 56) = value_2;
  value_3 = AT(uint64, arg_1, 64);
  AT(uint64, arg_1, 64) = value_3 - arg_2;
  if ( value_2 < 5 )
  {
LABEL_5:
    _RAX = (uint8 *)value_2;
    goto LABEL_6;
  }
  if ( value_2 != 5 )
  {
    if ( !AT(uint8, arg_1, 97) )
    {
      *pointer_1 = 5;
      _RAX = (uint8 *)(0x1LL + 4);
      goto LABEL_6;
    }
    if ( value_3 != arg_2 )
      goto LABEL_5;
    value_9 = value_2 - 5;
    value_6 = (*(int64 ( **)(int64, uint64, uint64, int64, uint64 *))(AT(uint64, arg_1, 112) + 16LL))(
            arg_1 + 112,
            AT(uint8, arg_1, 99),
            AT(uint16, arg_1, 102),
            AT(uint64, arg_1, 8) + 5LL,
            &value_9);
    if ( value_6 )
    {
      _RAX = (uint8 *)(value_6 - AT(uint64, arg_1, 8));
      AT(uint64, arg_1, 48) = _RAX;
      value_7 = value_9;
      value_2 = (uint64)&((char *)_RAX)[value_9];
      AT(uint64, arg_1, 56) = &((char *)_RAX)[value_9];
      value_1 = AT(uint8, arg_1, 96);
      if ( value_7 )
        goto LABEL_6;
      *(uint128 *)pointer_1 = 0u;
      AT(uint64, arg_1, 64) = 5;
      goto LABEL_45;
    }
    LOW32(_RAX) = 7;
    if ( !AT(uint8, arg_1, 96) )
      return (int16)_RAX;
    goto LABEL_23;
  }
  _RAX = *(uint8 **)(arg_1 + 8);
  AT(uint8, arg_1, 99) = *(_QWORD *)(_RAX);
  if ( ((char *)_RAX)[1] != 3 )
  {
    LOW32(_RAX) = 3;
    if ( !value_1 )
      return (int16)_RAX;
    goto LABEL_23;
  }
  value_5 = (uint8)(&_RAX)[2] | 0x300;
  if ( AT(uint16, arg_1, 102) && value_5 != AT(uint16, arg_1, 102) )
  {
    LOW32(_RAX) = 4;
    if ( !value_1 )
      return (int16)_RAX;
    goto LABEL_23;
  }
  AT(uint16, arg_1, 102) = value_5;
  __asm { movbe   ax, [rax+3] }
  value_8 = (uint16)_RAX;
  if ( AT(uint8, arg_1, 97) )
  {
    if ( (*(uint32 ( **)(int64, uint64))(AT(uint64, arg_1, 112) + 8LL))(arg_1 + 112, (uint16)_RAX) )
    {
      _RAX = (uint8 *)(AT(uint64, arg_1, 24) - 5LL);
      if ( (uint64)_RAX < value_8 )
      {
        LOW32(_RAX) = 6;
        if ( !AT(uint8, arg_1, 96) )
          return (int16)_RAX;
        goto LABEL_23;
      }
      goto LABEL_40;
    }
    LOW32(_RAX) = 5;
    if ( !AT(uint8, arg_1, 96) )
      return (int16)_RAX;
LABEL_23:
    AT(uint8, arg_1, 96) = 0;
    *(uint32 *)arg_1 = (uint32)_RAX;
    return (int16)_RAX;
  }
  if ( (uint16)_RAX >= 0x4001u )
  {
    LOW32(_RAX) = 5;
    if ( !value_1 )
      return (int16)_RAX;
    goto LABEL_23;
  }
LABEL_40:
  if ( value_8 )
  {
    AT(uint64, arg_1, 56) = 5;
    AT(uint64, arg_1, 48) = 5;
    value_2 = 5;
    AT(uint64, arg_1, 64) = value_8;
    _RAX = (uint8 *)(0x1LL + 4);
    value_1 = AT(uint8, arg_1, 96);
    goto LABEL_6;
  }
  *(uint128 *)pointer_1 = 0u;
  AT(uint64, arg_1, 64) = 5;
  value_1 = AT(uint8, arg_1, 96);
LABEL_45:
  if ( value_1 == 1 )
  {
    AT(uint8, arg_1, 96) = 3;
    return (int16)_RAX;
  }
  _RAX = 0;
  value_2 = 0;
LABEL_6:
  if ( (value_1 | 2) == 3 )
  {
    value_4 = value_2 - (uint64)_RAX;
    if ( value_4 )
    {
      if ( AT(uint64, arg_1, 8) )
      {
        LOW32(_RAX) = AT(uint8, arg_1, 99);
        if ( (uint32)((uint32)_RAX - 20) >= 3 )
        {
          if ( (uint32)_RAX != 23 )
            goto LABEL_34;
          LOW32(_RAX) = AT(uint8, arg_1, 1280);
          if ( (uint32)_RAX == 1 )
            return (int16)_RAX;
          if ( (uint32)_RAX == 2 )
          {
            LOW16(_RAX) = br_ssl_engine_recvpld_ack(arg_1, value_4);
          }
          else
          {
LABEL_34:
            AT(uint8, arg_1, 96) = 0;
            *(uint32 *)arg_1 = 10;
          }
        }
        else
        {
          LOW16(_RAX) = jump_handshake(arg_1, 0);
        }
      }
    }
  }
  return (int16)_RAX;
}
// clang-format on

// Returns which operations the engine can do.
int64 br_ssl_engine_current_state(int64 arg_1) {
    int value_1;
    int64 result;
    uint32 value_2;

    value_1 = AT(uint8, arg_1, 96);
    if (!AT(uint8, arg_1, 96))
        return 1;
    result = 0;
    if ((value_1 & 0xFE) == 2 && AT(uint64, arg_1, 88) > AT(uint64, arg_1, 72))
        result = 2 * (uint32)(AT(uint64, arg_1, 16) != 0);
    if (!AT(uint8, arg_1, 98) && (value_1 | 2) == 3 && AT(uint64, arg_1, 48) == AT(uint64, arg_1, 56) && AT(uint64, arg_1, 8))
        result = (uint32)result | 4;
    if ((AT(uint8, arg_1, 1280) & 1) != 0) {
        if ((value_1 & 0xFE) == 2 && AT(uint64, arg_1, 80) != AT(uint64, arg_1, 72) && AT(uint64, arg_1, 16))
            result = (uint32)result | 8;
        if (AT(uint8, arg_1, 99) == 23 && (value_1 | 2) == 3 && AT(uint64, arg_1, 56) != AT(uint64, arg_1, 48)) {
            value_2 = result + 16;
            if (!AT(uint64, arg_1, 8))
                return (uint32)result;
            return value_2;
        }
    }
    return result;
}

// Closes the current outgoing record.
void br_ssl_engine_flush(int64 arg_1, int arg_2) {
    int64 value_1, value_2, value_3, value_4;

    if (AT(uint8, arg_1, 96)) {
        if ((AT(uint8, arg_1, 1280) & 1) != 0) {
            value_1 = AT(uint64, arg_1, 72);
            if (value_1 != AT(uint64, arg_1, 80)) {
                value_4 = AT(uint64, arg_1, 72);
                value_2 = AT(uint64, arg_1, 88);
                value_4 = value_1 - value_2;
                if (value_1 != value_2 || arg_2 != 0) {
                    value_3 = (*(int64(**)(int64, uint64, uint64, int64, int64 *))(AT(uint64, arg_1, 696) + 16LL))(
                                  arg_1 + 696, AT(uint8, arg_1, 100), AT(uint16, arg_1, 104), AT(uint64, arg_1, 16) + value_2, &value_4) -
                              AT(uint64, arg_1, 16);
                    AT(uint64, arg_1, 72) = value_3;
                    AT(uint64, arg_1, 80) = value_3;
                    AT(uint64, arg_1, 88) = value_4 + value_3;
                }
            }
        }
    }
}

// Resets the engine for a handshake.
int64 br_ssl_engine_hs_reset(int64 arg_1, void (*pointer_1)(int64), int64 arg_2) {
    int64 value_1, value_2, value_4, value_5, value_6;
    uint64 value_3;
    int64 buffer_1[4];

    AT(uint128, arg_1, 48) = 0u;
    AT(uint64, arg_1, 64) = 5;
    if (AT(uint8, arg_1, 96) == 1)
        AT(uint8, arg_1, 96) = 3;
    value_6 = 5;
    buffer_1[0] = AT(uint64, arg_1, 32) - 5LL;
    (*(void (**)(int64, int64 *, int64 *))(AT(uint64, arg_1, 696) + 8LL))(arg_1 + 696, &value_6, buffer_1);
    value_1 = buffer_1[0];
    value_2 = value_6;
    value_3 = AT(uint16, arg_1, 40);
    value_4 = buffer_1[0];
    value_5 = value_6 + value_3;
    AT(uint64, arg_1, 72) = value_6;
    if (value_4 - value_2 <= value_3)
        value_5 = value_1;
    AT(uint64, arg_1, 80) = value_5;
    AT(uint64, arg_1, 88) = value_2;
    if (AT(uint8, arg_1, 96) == 2)
        AT(uint8, arg_1, 96) = 3;
    AT(uint64, arg_1, 2112) = arg_1 + 2136;
    AT(uint64, arg_1, 2120) = arg_1 + 2264;
    pointer_1(arg_1 + 2112);
    AT(uint64, arg_1, 2944) = arg_2;
    AT(uint8, arg_1, 98) = 0;
    AT(uint8, arg_1, 1280) = 0;
    AT(uint8, arg_1, 2953) = 0;
    return jump_handshake(arg_1, 0);
}

// Returns the PRF for the negotiated version and hash.
int64 br_ssl_engine_get_PRF(int64 arg_1, int arg_2) {
    int64 value_1;

    value_1 = 3432;
    if (AT(uint16, arg_1, 1896) >= 0x303u)
        value_1 = 8LL * (arg_2 == 5) + 3440;
    return AT(uint64, arg_1, value_1);
}

// Derives the master secret.
int64 br_ssl_engine_compute_master(int64 arg_1, int arg_2, int64 arg_3, int64 arg_4) {
    int64 value_1, value_3, value_4;
    bool value_2;
    uint64 buffer_1[4];

    value_1 = 3432;
    buffer_1[0] = arg_1 + 1797;
    buffer_1[1] = 32;
    buffer_1[2] = arg_1 + 1829;
    buffer_1[3] = 32;
    value_2 = AT(uint16, arg_1, 1896) < 0x303u;
    value_3 = 8LL * (arg_2 == 5) + 3440;
    value_4 = arg_1 + 1900;
    if (!value_2)
        value_1 = value_3;
    return (*(int64(**)(int64, int64, int64, int64, char *, int64, uint64 *))(arg_1 + value_1))(value_4, 48, arg_3, arg_4, "master secret",
                                                                                                2, buffer_1);
}

// Activates CBC decryption for incoming records.
int64 br_ssl_engine_switch_cbc_in(int64 arg_1, int arg_2, int arg_3, int arg_4, int64 arg_5, int64 arg_6) {
    int64 value_1, value_3, value_4, value_5, value_6, value_7, value_8, value_9, result, value_10;
    uint16 value_2;
    int value_11;
    uint8 *pointer_1;
    uint8 *pointer_2;
    uint8 buffer_1[192];
    uint64 buffer_2[5];

    value_11 = arg_2;
    value_10 = arg_5;
    value_1 = *(uint64 *)(arg_1 + 8LL * arg_4 + 3320);
    value_2 = AT(uint16, arg_1, 1896);
    if (value_2 <= 0x301u)
        value_3 = AT(uint32, arg_5, 8);
    else
        value_3 = 0;
    value_4 = 3432;
    value_5 = (AT(uint32, value_1, 8) >> 8) & 0x7F;
    buffer_2[0] = arg_1 + 1829;
    buffer_2[1] = 32;
    buffer_2[2] = arg_1 + 1797;
    buffer_2[3] = 32;
    if (value_2 >= 0x303u)
        value_4 = 8LL * (arg_3 == 5) + 3440;
    (*(void (**)(uint8 *, int64, int64, int64, char *, int64, uint64 *))(arg_1 + value_4))(buffer_1, 2 * (value_3 + arg_6 + value_5),
                                                                                           arg_1 + 1900, 48, "key expansion", 2, buffer_2);
    value_6 = 0;
    value_7 = value_3;
    value_8 = value_5;
    value_9 = arg_1 + 112;
    if (value_11) {
        value_6 = arg_6;
    } else {
        value_8 = 0;
        value_7 = 0;
    }
    pointer_1 = &buffer_1[2 * value_5 + value_6];
    pointer_2 = &buffer_1[2 * arg_6 + 2 * value_5 + value_7];
    if (!value_3)
        pointer_2 = 0;
    result = (*(int64(**)(int64, int64, uint8 *, int64, int64, uint8 *, int64, int64, uint8 *))(AT(uint64, arg_1, 3528) + 24LL))(
        value_9, value_10, pointer_1, arg_6, value_1, &buffer_1[value_8], value_5, value_5, pointer_2);
    AT(uint8, arg_1, 97) = 1;
    return result;
}

// Activates CBC encryption for outgoing records.
int64 br_ssl_engine_switch_cbc_out(int64 arg_1, int arg_2, int arg_3, int arg_4, int64 arg_5, int64 arg_6) {
    int64 value_1, value_3, value_4, value_5, value_6, value_7, value_8, value_9;
    uint16 value_2;
    int value_10;
    uint8 *pointer_1;
    uint8 *pointer_2;
    uint8 buffer_1[192];
    uint64 buffer_2[5];

    value_10 = arg_2;
    value_9 = arg_5;
    value_1 = *(uint64 *)(arg_1 + 8LL * arg_4 + 3320);
    value_2 = AT(uint16, arg_1, 1896);
    if (value_2 <= 0x301u)
        value_3 = AT(uint32, arg_5, 8);
    else
        value_3 = 0;
    value_4 = 3432;
    value_5 = (AT(uint32, value_1, 8) >> 8) & 0x7F;
    buffer_2[0] = arg_1 + 1829;
    buffer_2[1] = 32;
    buffer_2[2] = arg_1 + 1797;
    buffer_2[3] = 32;
    if (value_2 >= 0x303u)
        value_4 = 8LL * (arg_3 == 5) + 3440;
    (*(void (**)(uint8 *, int64, int64, int64, char *, int64, uint64 *))(arg_1 + value_4))(buffer_1, 2 * (value_3 + arg_6 + value_5),
                                                                                           arg_1 + 1900, 48, "key expansion", 2, buffer_2);
    value_6 = 0;
    value_7 = 0;
    value_8 = 0;
    if (!value_10) {
        value_6 = arg_6;
        value_8 = value_5;
        value_7 = value_3;
    }
    pointer_1 = &buffer_1[2 * value_5 + value_6];
    pointer_2 = &buffer_1[2 * arg_6 + 2 * value_5 + value_7];
    if (!value_3)
        pointer_2 = 0;
    return (*(int64(**)(int64, int64, uint8 *, int64, int64, uint8 *, int64, int64, uint8 *))(AT(uint64, arg_1, 3536) + 24LL))(
        arg_1 + 696, value_9, pointer_1, arg_6, value_1, &buffer_1[value_8], value_5, value_5, pointer_2);
}

// Activates GCM for incoming records.
int64 br_ssl_engine_switch_gcm_in(int64 arg_1, int arg_2, int arg_3, int64 arg_4, int64 arg_5) {
    int64 value_1, value_2, result;
    uint8 buffer_1[80];
    uint64 buffer_2[8];

    value_1 = 3432;
    buffer_2[0] = arg_1 + 1829;
    buffer_2[1] = 32;
    buffer_2[2] = arg_1 + 1797;
    buffer_2[3] = 32;
    if (AT(uint16, arg_1, 1896) >= 0x303u)
        value_1 = 8LL * (arg_3 == 5) + 3440;
    (*(void (**)(uint8 *, int64, int64, int64, char *, int64, uint64 *))(arg_1 + value_1))(buffer_1, 2 * arg_5 + 8, arg_1 + 1900, 48,
                                                                                           "key expansion", 2, buffer_2);
    value_2 = 0;
    if (arg_2)
        value_2 = arg_5;
    result = (*(int64(**)(int64, int64, uint8 *, int64, uint64, uint8 *))(AT(uint64, arg_1, 3544) + 24LL))(
        arg_1 + 112, arg_4, &buffer_1[value_2], arg_5, AT(uint64, arg_1, 3504), &buffer_1[4 * (arg_2 != 0) + 2 * arg_5]);
    AT(uint8, arg_1, 97) = 1;
    return result;
}

// Activates GCM for outgoing records.
int64 br_ssl_engine_switch_gcm_out(int64 arg_1, int arg_2, int arg_3, int64 arg_4, int64 arg_5) {
    int64 value_1, value_2;
    uint8 buffer_1[80];
    uint64 buffer_2[8];

    value_1 = 3432;
    buffer_2[0] = arg_1 + 1829;
    buffer_2[1] = 32;
    buffer_2[2] = arg_1 + 1797;
    buffer_2[3] = 32;
    if (AT(uint16, arg_1, 1896) >= 0x303u)
        value_1 = 8LL * (arg_3 == 5) + 3440;
    (*(void (**)(uint8 *, int64, int64, int64, char *, int64, uint64 *))(arg_1 + value_1))(buffer_1, 2 * arg_5 + 8, arg_1 + 1900, 48,
                                                                                           "key expansion", 2, buffer_2);
    value_2 = 0;
    if (!arg_2)
        value_2 = arg_5;
    return (*(int64(**)(int64, int64, uint8 *, int64, uint64, uint8 *))(AT(uint64, arg_1, 3552) + 24LL))(
        arg_1 + 696, arg_4, &buffer_1[value_2], arg_5, AT(uint64, arg_1, 3504), &buffer_1[4 * (arg_2 == 0) + 2 * arg_5]);
}

// Activates ChaCha20-Poly1305 for incoming records.
int64 br_ssl_engine_switch_chapol_in(int64 arg_1, int arg_2, int arg_3) {
    int64 value_1, result;
    char value_2, value_3;
    char *text_1;
    uint8 buffer_1[64];
    uint64 buffer_2[6];

    value_1 = 3432;
    buffer_2[0] = arg_1 + 1829;
    buffer_2[1] = 32;
    buffer_2[2] = arg_1 + 1797;
    buffer_2[3] = 32;
    if (AT(uint16, arg_1, 1896) >= 0x303u)
        value_1 = 8LL * (arg_3 == 5) + 3440;
    (*(void (**)(uint8 *, int64, int64, int64, char *, int64, uint64 *))(arg_1 + value_1))(buffer_1, 88, arg_1 + 1900, 48, "key expansion",
                                                                                           2, buffer_2);
    text_1 = &value_3;
    if (!arg_2)
        text_1 = &value_2;
    result = (*(int64(**)(int64, uint64, uint64, uint8 *, char *))(AT(uint64, arg_1, 3560) + 24LL))(
        arg_1 + 112, AT(uint64, arg_1, 3512), AT(uint64, arg_1, 3520), &buffer_1[32 * (arg_2 != 0)], text_1);
    AT(uint8, arg_1, 97) = 1;
    return result;
}

// Activates ChaCha20-Poly1305 for outgoing records.
int64 br_ssl_engine_switch_chapol_out(int64 arg_1, int arg_2, int arg_3) {
    int64 value_1;
    char value_2, value_3;
    char *text_1;
    uint8 buffer_1[64];
    uint64 buffer_2[6];

    value_1 = 3432;
    buffer_2[0] = arg_1 + 1829;
    buffer_2[1] = 32;
    buffer_2[2] = arg_1 + 1797;
    buffer_2[3] = 32;
    if (AT(uint16, arg_1, 1896) >= 0x303u)
        value_1 = 8LL * (arg_3 == 5) + 3440;
    (*(void (**)(uint8 *, int64, int64, int64, char *, int64, uint64 *))(arg_1 + value_1))(buffer_1, 88, arg_1 + 1900, 48, "key expansion",
                                                                                           2, buffer_2);
    text_1 = &value_2;
    if (!arg_2)
        text_1 = &value_3;
    return (*(int64(**)(int64, uint64, uint64, uint8 *, char *))(AT(uint64, arg_1, 3568) + 24LL))(
        arg_1 + 696, AT(uint64, arg_1, 3512), AT(uint64, arg_1, 3520), &buffer_1[32 * (arg_2 == 0)], text_1);
}

// Activates CCM for incoming records.
int64 br_ssl_engine_switch_ccm_in(int64 arg_1, int arg_2, int arg_3, int64 arg_4, int64 arg_5, int64 arg_6) {
    int64 value_1, value_2, result;
    uint8 buffer_1[80];
    uint64 buffer_2[10];

    value_1 = 3432;
    buffer_2[0] = arg_1 + 1829;
    buffer_2[1] = 32;
    buffer_2[2] = arg_1 + 1797;
    buffer_2[3] = 32;
    if (AT(uint16, arg_1, 1896) >= 0x303u)
        value_1 = 8LL * (arg_3 == 5) + 3440;
    (*(void (**)(uint8 *, int64, int64, int64, char *, int64, uint64 *))(arg_1 + value_1))(buffer_1, 2 * arg_5 + 8, arg_1 + 1900, 48,
                                                                                           "key expansion", 2, buffer_2);
    value_2 = 0;
    if (arg_2)
        value_2 = arg_5;
    result = (*(int64(**)(int64, int64, uint8 *, int64, uint8 *, int64))(AT(uint64, arg_1, 3576) + 24LL))(
        arg_1 + 112, arg_4, &buffer_1[value_2], arg_5, &buffer_1[4 * (arg_2 != 0) + 2 * arg_5], arg_6);
    AT(uint8, arg_1, 97) = 1;
    return result;
}

// Activates CCM for outgoing records.
int64 br_ssl_engine_switch_ccm_out(int64 arg_1, int arg_2, int arg_3, int64 arg_4, int64 arg_5, int64 arg_6) {
    int64 value_1, value_2;
    uint8 buffer_1[80];
    uint64 buffer_2[10];

    value_1 = 3432;
    buffer_2[0] = arg_1 + 1829;
    buffer_2[1] = 32;
    buffer_2[2] = arg_1 + 1797;
    buffer_2[3] = 32;
    if (AT(uint16, arg_1, 1896) >= 0x303u)
        value_1 = 8LL * (arg_3 == 5) + 3440;
    (*(void (**)(uint8 *, int64, int64, int64, char *, int64, uint64 *))(arg_1 + value_1))(buffer_1, 2 * arg_5 + 8, arg_1 + 1900, 48,
                                                                                           "key expansion", 2, buffer_2);
    value_2 = 0;
    if (!arg_2)
        value_2 = arg_5;
    return (*(int64(**)(int64, int64, uint8 *, int64, uint8 *, int64))(AT(uint64, arg_1, 3584) + 24LL))(
        arg_1 + 696, arg_4, &buffer_1[value_2], arg_5, &buffer_1[4 * (arg_2 == 0) + 2 * arg_5], arg_6);
}

// ============================================================================
//  Record Ciphers
// ============================================================================

// Checks an incoming CBC record length.
int64 cbc_check_length(int64 arg_1, uint64 arg_2) {
    int64 value_1, value_2, value_3, value_4, value_5;

    value_1 = AT(uint64, arg_1, 552);
    value_2 = *(uint32 *)(AT(uint64, arg_1, 16) + 8LL);
    value_3 = -value_2 & (value_1 + value_2);
    value_4 = -value_2 & (value_1 + 16640);
    value_5 = 0;
    if (AT(uint32, arg_1, 576))
        value_5 = *(uint32 *)(AT(uint64, arg_1, 16) + 8LL);
    return (value_5 + value_3 <= arg_2) & (uint8)(arg_2 <= value_4 + value_5);
}

// Decrypts and authenticates a CBC record. Careful: this C does not know where the original gets ymm1, ymm2,
// ymm3, ymm4 from; the ELF uses the exact code.
int64 cbc_decrypt(void *pointer_1, double amount_1, vec_f4 vector_1_in, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4) {
    Vec128 vector_1 = {.f4 = vector_1_in};
    Vec256 vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12, vector_13,
        vector_14, vector_15;
    int64 value_1, value_2, value_3, value_6, value_18, value_21, value_25, i, value_27, value_29, value_30, value_43, value_49, value_50;
    int value_4, value_10, value_12, value_23, value_32, value_34, value_46, value_47;
    uint64 value_5, value_7, value_9, value_14, value_17, value_20, value_28, value_31, value_33, value_36, value_37, value_38, value_39,
        value_40;
    uint64 value_41, value_44, value_45;
    uint32 value_8, value_11, value_16, value_19, value_24, value_35, value_42, value_48;
    uint32 value_13, value_15;
    char value_22, value_26;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_15, wide_16, wide_17;
    uint128 wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    Vec128 vector_16, vector_17, vector_18, vector_19;
    uint64 *pointer_2;
    uint8 src[288];
    uint64 s[8];
    uint64 *pointer_3;
    uint64 *pointer_4;
    uint8 buffer_1[8];
    uint8 buffer_2[56];

    // Never set in the original either: leftovers of the registers.
    memset_zero(vector_2);
    memset_zero(vector_3);
    memset_zero(vector_4);
    memset_zero(vector_5);
    value_1 = *(uint64 *)arg_4;
    value_46 = arg_2;
    value_47 = arg_1;
    pointer_4 = (uint64 *)arg_4;
    value_2 = *((uint64 *)pointer_1 + 2);
    value_3 = AT(uint32, value_2, 8);
    (*(void (**)(char *, char *, int64, uint64, double, double))(value_2 + 24))((char *)pointer_1 + 16, (char *)pointer_1 + 560, arg_3,
                                                                                (uint32)value_1, amount_1, *(double *)vector_1.m128i_i64);
    value_4 = *((uint32 *)pointer_1 + 144);
    pointer_3 = pointer_1;
    if (!value_4)
        value_3 = 0;
    value_5 = (uint32)(value_1 - value_3);
    value_6 = arg_3 + value_3;
    value_7 = *((uint64 *)pointer_1 + 69);
    value_8 = value_5 - 256;
    if (value_7 + 256 >= value_5)
        value_8 = *((uint64 *)pointer_1 + 69);
    value_9 = (uint32)(value_5 - 1);
    value_10 = AT(uint8, value_9, value_6);
    value_11 = value_9 - value_10;
    value_12 = (value_9 - value_8) | (value_10 + ~(value_9 - value_8));
    value_13 = (uint32)value_12 >> 31;
    if (value_12 >= 0)
        value_11 = value_8;
    if ((uint32)value_9 > value_8) {
        value_14 = value_8;
        do {
            value_15 = value_13;
            value_13 = 0;
            if (AT(uint8, value_6, value_14) == (uint8)value_10)
                value_13 = value_15;
            if ((((value_14 - value_11) & ~(value_14 ^ value_11) | value_11 & (value_14 ^ value_11)) & 0x80000000) != 0LL)
                value_13 = value_15;
            ++value_14;
        } while (value_14 < value_9);
    }
    value_44 = value_9;
    value_43 = value_6;
    value_16 = 0;
    value_48 = value_8;
    LOW32(value_50) = value_8 - value_7;
    memset(s, 0, value_7);
    value_17 = value_44;
    value_49 = value_11 - (uint32)value_7;
    value_18 = value_43;
    value_45 = (uint32)value_50;
    if ((uint32)value_50 < (uint32)value_44) {
        value_19 = value_48;
        value_20 = value_45;
        value_16 = 0;
        LOW32(value_21) = 0;
        value_50 = -value_11;
        do {
            value_22 = AT(uint8, value_18, value_20);
            if ((((value_50 + value_19) & ~(value_20 ^ value_49) | value_49 & (value_20 ^ value_49)) & 0x80000000) != 0LL)
                value_22 = 0;
            *((uint8 *)s + (uint32)value_21) |=
                value_22 & (uint8)((int)((value_50 + value_20) & ~(value_20 ^ value_11) | value_11 & (value_20 ^ value_11)) >> 31);
            if (value_11 - (uint32)value_7 == value_20)
                value_16 = value_21;
            value_21 = (uint32)(value_21 + 1);
            if (value_7 == value_21)
                LOW32(value_21) = 0;
            ++value_20;
            ++value_19;
        } while (value_20 < value_17);
    }
    value_23 = 5;
    value_50 = value_11 - (uint32)value_7;
    do {
        value_24 = 1 << value_23;
        if (value_7) {
            value_25 = value_24;
            for (i = 0; i != value_7; ++i) {
                value_26 = *((uint8 *)s + value_25++);
                src[i] = *((uint8 *)s + i) ^ -(char)(value_16 >> value_23) & (*((uint8 *)s + i) ^ value_26);
                if (value_25 == value_7)
                    value_25 = 0;
            }
        }
        memcpy(s, src, value_7);
        value_16 &= ~value_24;
    } while (value_23-- != 0);
    pointer_2 = pointer_3;
    value_27 = pointer_3[1];
    value_28 = (uint64)(pointer_3 + 52);
    value_29 = (uint32)(value_44 - value_7);
    pointer_3[1] = value_27 + 1;
    buffer_1[0] = HIGH8(value_27);
    buffer_1[1] = BYTE6(value_27);
    buffer_1[2] = BYTE5(value_27);
    buffer_1[3] = BYTE4(value_27);
    buffer_1[4] = BYTE3(value_27);
    buffer_1[5] = BYTE2(value_27);
    buffer_1[6] = BYTE1(value_27);
    buffer_1[7] = value_27;
    buffer_2[0] = value_47;
    buffer_2[1] = BYTE1(value_46);
    buffer_2[2] = value_46;
    buffer_2[3] = BYTE1(value_49);
    buffer_2[4] = value_49;
    br_hmac_init(src, value_28, value_7);
    br_hmac_update(src);
    value_30 = value_43;
    br_hmac_outCT(src, value_43, value_50, value_45, value_29, buffer_1);
    value_31 = pointer_2[69];
    if (value_31) {
        value_32 = value_49;
        if (value_31 < 4 || (uint32)value_31 == 0 || (value_31 - 1) >> 32 != 0) {
            value_33 = 0;
            value_34 = 0;
            goto LABEL_35;
        }
        if (value_31 >= 0x20) {
            *(uint128 *)vector_6.m256i_i8 = value_13;
            vector_6.m256i_i64[2] = 0;
            vector_6.m256i_i64[3] = 0;
            vector_7 = v256_pcmpeqd(vector_2, vector_2);
            value_36 = 0;
            vector_8 = v256_pcmpeqd(vector_3, vector_3);
            vector_9 = v256_pcmpeqd(vector_4, vector_4);
            vector_10 = v256_pcmpeqd(vector_5, vector_5);
            value_33 = value_31 & 0x1FFFFFFE0LL;
            vector_11 = v256_pblendd(vector_6, (Vec256)(*(Vec256 *)0xAEC5E0LL), 254);
            do {
                value_37 = s[value_36 / 8] ^ *(uint64 *)&buffer_1[value_36];
                value_38 = s[value_36 / 8 + 1] ^ *(uint64 *)&buffer_2[value_36];
                value_39 = s[value_36 / 8 + 2] ^ *(uint64 *)&buffer_2[value_36 + 8];
                value_40 = s[value_36 / 8 + 3] ^ *(uint64 *)&buffer_2[value_36 + 16];
                value_36 += 32LL;
                vector_12 = v256_psrld(v256_paddd(v256_pmovzxbd((Vec128)value_38), vector_7), 31);
                vector_13 = v256_psrld(v256_paddd(v256_pmovzxbd((Vec128)value_37), vector_7), 31);
                vector_14 = v256_psrld(v256_paddd(v256_pmovzxbd((Vec128)value_39), vector_7), 31);
                vector_15 = v256_psrld(v256_paddd(v256_pmovzxbd((Vec128)value_40), vector_7), 31);
                *(uint64 *)&wide_1 = vector_13.m256i_i64[0] & vector_11.m256i_i64[0];
                *((uint64 *)&wide_1 + 1) = vector_13.m256i_i64[1] & vector_11.m256i_i64[1];
                *(uint64 *)&wide_2 = vector_13.m256i_i64[2] & vector_11.m256i_i64[2];
                *((uint64 *)&wide_2 + 1) = vector_13.m256i_i64[3] & vector_11.m256i_i64[3];
                *(uint128 *)vector_11.m256i_i8 = wide_1;
                *(uint128 *)&vector_11.m256i_u64[2] = wide_2;
                *(uint64 *)&wide_3 = vector_12.m256i_i64[0] & vector_8.m256i_i64[0];
                *((uint64 *)&wide_3 + 1) = vector_12.m256i_i64[1] & vector_8.m256i_i64[1];
                *(uint64 *)&wide_4 = vector_12.m256i_i64[2] & vector_8.m256i_i64[2];
                *((uint64 *)&wide_4 + 1) = vector_12.m256i_i64[3] & vector_8.m256i_i64[3];
                *(uint128 *)vector_8.m256i_i8 = wide_3;
                *(uint128 *)&vector_8.m256i_u64[2] = wide_4;
                *(uint64 *)&wide_5 = vector_14.m256i_i64[0] & vector_9.m256i_i64[0];
                *((uint64 *)&wide_5 + 1) = vector_14.m256i_i64[1] & vector_9.m256i_i64[1];
                *(uint64 *)&wide_6 = vector_14.m256i_i64[2] & vector_9.m256i_i64[2];
                *((uint64 *)&wide_6 + 1) = vector_14.m256i_i64[3] & vector_9.m256i_i64[3];
                *(uint128 *)vector_9.m256i_i8 = wide_5;
                *(uint128 *)&vector_9.m256i_u64[2] = wide_6;
                *(uint64 *)&wide_7 = vector_15.m256i_i64[0] & vector_10.m256i_i64[0];
                *((uint64 *)&wide_7 + 1) = vector_15.m256i_i64[1] & vector_10.m256i_i64[1];
                *(uint64 *)&wide_8 = vector_15.m256i_i64[2] & vector_10.m256i_i64[2];
                *((uint64 *)&wide_8 + 1) = vector_15.m256i_i64[3] & vector_10.m256i_i64[3];
                *(uint128 *)vector_10.m256i_i8 = wide_7;
                *(uint128 *)&vector_10.m256i_u64[2] = wide_8;
            } while (value_33 != value_36);
            wide_11 = JOIN128(vector_8.m256i_u64[1], wide_3) & JOIN128(vector_11.m256i_u64[1], wide_1);
            wide_12 = JOIN128(vector_8.m256i_u64[3], wide_4) & JOIN128(vector_11.m256i_u64[3], wide_2);
            wide_9 = wide_11;
            wide_10 = wide_12;
            wide_13 = JOIN128(vector_9.m256i_u64[1], wide_5) & JOIN128(*((uint64 *)&wide_9 + 1), wide_11);
            wide_14 = JOIN128(vector_9.m256i_u64[3], wide_6) & JOIN128(*((uint64 *)&wide_10 + 1), wide_12);
            *(uint64 *)&wide_15 = wide_7 & wide_5 & wide_11;
            *((uint64 *)&wide_15 + 1) = vector_10.m256i_i64[1] & *((uint64 *)&wide_13 + 1);
            *(uint64 *)&wide_16 = wide_8 & wide_6 & wide_12;
            *((uint64 *)&wide_16 + 1) = vector_10.m256i_i64[3] & *((uint64 *)&wide_14 + 1);
            vector_16 = (Vec128)(wide_15 & wide_16 & *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(wide_15 & wide_16), 238)));
            vector_1 = v_pshufd(vector_16, 85);
            value_13 = vector_16.m128i_i32[0] & vector_1.m128i_i32[0];
            if (value_31 == value_33)
                goto LABEL_39;
            if ((value_31 & 0x1C) == 0) {
                value_34 = value_31 & 0xFFFFFFE0;
            LABEL_35:
                value_35 = value_34 + 1;
                do {
                    value_13 &= ((uint32)(uint8)(*((uint8 *)s + value_33) ^ buffer_1[value_33]) - 1) >> 31;
                    value_33 = value_35++;
                } while (value_31 > value_33);
                goto LABEL_39;
            }
        } else {
            value_33 = 0;
        }
        wide_17 = online_crypto_block_ab8ba0;
        value_41 = value_33;
        vector_17 = v_pcmpeqd(vector_1, vector_1);
        value_33 = value_31 & 0x1FFFFFFFCLL;
        LOW32(wide_17) = value_13;
        do {
            value_42 = *(uint32 *)((char *)s + value_41) ^ *(uint32 *)&buffer_1[value_41];
            value_41 += 4LL;
            vector_18 = (Vec128)(*(uint128 *)&PUT_DOWN(v_psrld(v_paddd(v_pmovzxbd((Vec128)value_42), vector_17), 31)) & wide_17);
            wide_17 = (int128)AS(long, vector_18);
        } while (value_33 != value_41);
        value_34 = value_31 & 0xFFFFFFFC;
        vector_19 = (Vec128)(*(uint128 *)&vector_18 & *(uint128 *)&PUT_DOWN(v_pshufd(vector_18, 238)));
        LOW8(value_13) = vector_19.m128i_i8[0] & v_pshufd(vector_19, 85).m128i_u8[0];
        if (value_31 == value_33)
            goto LABEL_39;
        goto LABEL_35;
    }
    value_32 = value_49;
LABEL_39:
    if (((((value_32 - 16385) & (uint32)~value_32) >> 31) & value_13) == 0)
        return 0;
    *pointer_4 = value_50;
    return value_30;
}

// Sets up CBC decryption of records.
int64 in_cbc_init(int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5, int64 arg_6, int64 arg_7, int64 arg_8, void *src) {
    int64 result;
    uint128 *pointer_1;

    *(uint64 *)arg_1 = &online_crypto_data_a3ad98;
    AT(uint64, arg_1, 8) = 0;
    (*(void (**)(int64, int64, int64))(arg_2 + 16))(arg_1 + 16, arg_3, arg_4);
    br_hmac_key_init(arg_1 + 416, arg_5, arg_6, arg_7);
    pointer_1 = (uint128 *)(arg_1 + 560);
    AT(uint64, arg_1, 552) = arg_8;
    if (src) {
        memcpy(pointer_1, src, AT(uint32, arg_2, 8));
        result = 0;
    } else {
        result = 1;
        *pointer_1 = 0u;
    }
    AT(uint32, arg_1, 576) = result;
    return result;
}

// Computes the room for plaintext in a CBC record.
int64 cbc_max_plaintext(int64 arg_1, uint64 *pointer_1, uint64 *pointer_2) {
    int64 value_1, value_2, result, value_3, value_5;
    uint64 value_4;

    value_1 = *(uint32 *)(AT(uint64, arg_1, 16) + 8LL);
    if (AT(uint32, arg_1, 576)) {
        value_2 = value_1 + *pointer_1;
        result = -value_1;
    } else {
        value_3 = value_1 + AT(uint64, arg_1, 552) + 1;
        result = -value_1;
        value_2 = *pointer_1 + (result & value_3) + 4;
    }
    *pointer_1 = value_2;
    value_4 = (result & (*pointer_2 - value_2)) + ~AT(uint64, arg_1, 552);
    value_5 = 0x4000;
    if (value_4 < 0x4000)
        value_5 = value_4;
    *pointer_2 = value_2 + value_5;
    return result;
}

// Authenticates and encrypts a CBC record.
int64 cbc_encrypt(int64 arg_1, int arg_2, uint32 arg_3, uint8 *pointer_1, uint64 *pointer_2) {
    int64 value_1, value_4, value_6, value_7, value_8, value_9, value_10, value_12, value_14, cbc_encrypt_2, value_16, value_19,
        cbc_encrypt_3;
    bool value_2;
    uint64 value_3, value_5, value_11, value_13, value_15, value_20, value_22;
    int value_17;
    uint32 value_18, value_21;
    char value_23, value_24, value_25, value_26, value_27;
    uint8 *pointer_3;
    uint8 *pointer_4;
    uint8 *pointer_5;
    uint8 *pointer_6;
    uint64 *pointer_7;
    int64 buffer_1[35];
    uint64 *pointer_8;
    uint8 *pointer_9;

    pointer_9 = pointer_1;
    value_1 = AT(uint64, arg_1, 16);
    value_2 = AT(uint32, arg_1, 576) == 0;
    value_3 = *pointer_2;
    value_21 = arg_3;
    pointer_8 = pointer_2;
    value_16 = arg_1 + 16;
    value_4 = AT(uint32, value_1, 8);
    if (value_2) {
        if (value_3 >= 2 && arg_2 == 23) {
            value_6 = AT(uint64, arg_1, 552);
            value_7 = AT(uint32, value_1, 8);
            value_19 = -value_4;
            value_8 = value_4 + value_6 + 1;
            pointer_4 = pointer_9;
            value_9 = value_19 & value_8;
            pointer_5 = &pointer_9[-value_9];
            pointer_9[-value_9 - 4] = *pointer_9;
            buffer_1[0] = 1;
            cbc_encrypt_3 = cbc_encrypt(arg_1, 23, value_21, pointer_5 - 4, (uint64 *)buffer_1);
            pointer_9 = pointer_4 + 1;
            value_20 = value_3 - 1;
            goto LABEL_7;
        }
        value_20 = value_3;
        cbc_encrypt_3 = (int64)(pointer_9 - 5);
        value_19 = -value_4;
    } else {
        value_5 = AT(uint64, arg_1, 8);
        value_20 = value_3;
        value_22 = swap_bytes64(value_5);
        br_hmac_init(buffer_1, arg_1 + 416, value_4);
        br_hmac_update(buffer_1);
        value_19 = -value_4;
        pointer_3 = &pointer_9[-value_4];
        br_hmac_out(buffer_1, &pointer_9[-value_4]);
        cbc_encrypt_3 = (int64)(pointer_3 - 5);
    }
    value_7 = value_4;
LABEL_7:
    value_10 = AT(uint64, arg_1, 8);
    value_11 = value_20;
    value_17 = arg_2;
    AT(uint64, arg_1, 8) = value_10 + 1;
    LOW8(value_22) = HIGH8(value_10);
    BYTE1(value_22) = BYTE6(value_10);
    BYTE2(value_22) = BYTE5(value_10);
    BYTE3(value_22) = BYTE4(value_10);
    BYTE4(value_22) = BYTE3(value_10);
    BYTE5(value_22) = BYTE2(value_10);
    BYTE6(value_22) = BYTE1(value_10);
    HIGH8(value_22) = value_10;
    value_23 = arg_2;
    value_24 = BYTE1(value_21);
    value_25 = value_21;
    value_26 = BYTE1(value_11);
    value_27 = value_11;
    value_18 = value_21 >> 8;
    br_hmac_init(buffer_1, arg_1 + 416, AT(uint64, arg_1, 552));
    br_hmac_update(buffer_1);
    pointer_6 = pointer_9;
    br_hmac_update(buffer_1);
    br_hmac_out(buffer_1, &pointer_6[value_11]);
    value_12 = value_7;
    value_20 = AT(uint64, arg_1, 552) + value_11;
    value_13 = value_7 - (value_20 & (value_7 - 1));
    memset(&pointer_6[value_20], (uint8)(value_13 - 1), value_13);
    value_14 = value_19;
    if (!AT(uint32, arg_1, 576)) {
        value_12 = 0;
        value_14 = 0;
    }
    value_15 = value_13 + value_20 + value_12;
    (*(void (**)(int64, int64, uint8 *, uint64))(AT(uint64, arg_1, 16) + 24LL))(value_16, arg_1 + 560, &pointer_6[value_14], value_15);
    pointer_6[value_14 - 5] = value_17;
    pointer_6[value_14 - 4] = value_18;
    pointer_6[value_14 - 3] = value_21;
    pointer_6[value_14 - 2] = BYTE1(value_15);
    cbc_encrypt_2 = cbc_encrypt_3;
    pointer_7 = pointer_8;
    pointer_6[value_14 - 1] = value_15;
    *pointer_7 = (uint64)&pointer_6[value_14 + value_15 - cbc_encrypt_2];
    return cbc_encrypt_2;
}

// Sets up CBC encryption of records.
int64 out_cbc_init(int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5, int64 arg_6, int64 arg_7, int64 arg_8, void *src) {
    int64 result;
    uint128 *pointer_1;

    *(uint64 *)arg_1 = &online_crypto_data_a3adb8;
    AT(uint64, arg_1, 8) = 0;
    (*(void (**)(int64, int64, int64))(arg_2 + 16))(arg_1 + 16, arg_3, arg_4);
    br_hmac_key_init(arg_1 + 416, arg_5, arg_6, arg_7);
    pointer_1 = (uint128 *)(arg_1 + 560);
    AT(uint64, arg_1, 552) = arg_8;
    if (src) {
        memcpy(pointer_1, src, AT(uint32, arg_2, 8));
        result = 0;
    } else {
        result = 1;
        *pointer_1 = 0u;
    }
    AT(uint32, arg_1, 576) = result;
    return result;
}

// Constant time HMAC over data of secret length.
int64 br_hmac_outCT(uint128 *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, uint64 arg_4, void *pointer_2) {
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12;
    int64 value_1, value_8, value_9, value_15, value_18, value_27, value_28, value_29, value_33, value_34, value_35, value_37, value_39;
    int value_2, value_3, value_4, value_10, value_17, value_19, value_20, value_21, value_40;
    uint64 value_5, value_6, value_7, value_11, value_16, value_22, value_25, value_30, value_36, value_38;
    uint32 value_12, value_13, value_14, value_24, value_31, value_32;
    char value_23, value_26;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, src, vector_7;
    uint128 *pointer_3;
    uint8 buffer_1[64];
    uint128 *pointer_4;
    void *dest;
    char buffer_2[41];

    wide_1 = *pointer_1;
    wide_2 = pointer_1[1];
    wide_4 = pointer_1[3];
    wide_3 = pointer_1[2];
    wide_6 = pointer_1[5];
    wide_5 = pointer_1[4];
    wide_8 = pointer_1[7];
    wide_7 = pointer_1[6];
    value_39 = arg_2;
    value_35 = arg_1;
    pointer_4 = pointer_1;
    dest = pointer_2;
    value_38 = arg_4;
    *(uint128 *)vector_1.m256_f32 = wide_1;
    *(uint128 *)&vector_1.m256_f32[4] = wide_2;
    *(uint128 *)vector_2.m256_f32 = wide_3;
    *(uint128 *)&vector_2.m256_f32[4] = wide_4;
    *(uint128 *)vector_3.m256_f32 = wide_5;
    *(uint128 *)&vector_3.m256_f32[4] = wide_6;
    *(uint128 *)vector_4.m256_f32 = wide_7;
    *(uint128 *)&vector_4.m256_f32[4] = wide_8;
    wide_9 = pointer_1[9];
    value_1 = *(uint64 *)vector_1.m256_f32;
    *(uint128 *)vector_5.m256_f32 = pointer_1[8];
    *(uint128 *)&vector_5.m256_f32[4] = wide_9;
    wide_10 = pointer_1[11];
    *(uint128 *)vector_6.m256_f32 = pointer_1[10];
    *(uint128 *)&vector_6.m256_f32[4] = wide_10;
    wide_11 = pointer_1[12];
    *(uint128 *)&vector_6.m256_f32[4] = pointer_1[11];
    wide_12 = wide_11;
    value_2 = (*(uint32 *)(*(uint64 *)vector_1.m256_f32 + 8LL) >> 29) & 1;
    value_32 = *(uint32 *)(*(uint64 *)vector_1.m256_f32 + 8LL);
    value_3 = value_32 >> 23;
    value_4 = 8 * value_2 + 9;
    LOW8(value_3) = (value_32 >> 23) & 0xF;
    value_30 = (value_32 >> 8) & 0x7F;
    value_5 = (*(int64(**)(Vec256 *, uint8 *, double, double, double, double))(*(uint64 *)vector_1.m256_f32 + 40LL))(
        &vector_1, buffer_1, *(double *)&vector_6.m256_f32[4], *(double *)&wide_3, *(double *)&wide_5, *(double *)&wide_7);
    value_37 = 1LL << value_3;
    value_33 = value_1;
    value_36 = value_5;
    value_6 = (value_5 + arg_3) & -(1LL << value_3);
    value_40 = _bzhi_u32(-1, value_3);
    value_7 = value_6 - value_5;
    if (value_6 <= value_5) {
        value_9 = value_39;
        value_11 = value_38;
        value_10 = value_5;
        value_34 = value_39;
    } else {
        value_8 = value_35;
        (*(void (**)(Vec256 *, int64, uint64))(value_1 + 24))(&vector_1, value_35, value_6 - value_5);
        value_9 = value_39;
        value_10 = value_6;
        value_35 = value_7 + value_8;
        value_11 = value_38 - value_7;
        value_34 = value_39 - value_7;
    }
    memset(&vector_7, 0, sizeof(vector_7));
    memset(&src, 0, sizeof(src));
    value_12 = value_40 & value_10;
    value_13 = value_12 + value_40 + value_4;
    value_14 = (-(int)value_37 & (value_11 + value_13)) - value_12;
    value_38 = value_14;
    if (value_14) {
        value_16 = 0;
        value_36 = 8 * (value_9 + value_36);
        value_17 = -(int)value_37 & (value_34 + value_13);
        LOW32(value_39) = value_17 + ~value_12 - 7;
        value_31 = value_37 - 8;
        value_29 = value_17 + ~value_12;
        value_27 = (uint32)value_34;
        value_18 = value_12;
        value_19 = value_12 - value_17;
        value_20 = value_34;
        value_21 = value_19 + 8;
        value_28 = value_18;
        do {
            value_22 = value_11;
            if (value_11 <= value_16)
                value_23 = 0;
            else
                value_23 = AT(uint8, value_35, value_16);
            value_24 = value_40 & (value_28 + value_16);
            if (value_24 >= value_31) {
                value_26 = 56 - 8 * (value_24 - value_31);
                if ((value_32 & 0x40000000) == 0)
                    value_26 = 8 * (value_24 - value_31);
                value_25 = value_36 >> value_26;
            } else {
                LOW8(value_25) = 0;
            }
            if (value_27 == value_16)
                value_23 = 0x80;
            if ((((value_21 + value_16) & ~(value_16 ^ value_39) | value_39 & (value_16 ^ value_39)) & 0x80000000) != 0LL)
                LOW8(value_25) = 0;
            if (((value_20 & ~(value_34 ^ value_16) | value_16 & (value_34 ^ value_16)) & 0x80000000) == 0LL)
                LOW8(value_25) = value_23;
            buffer_2[0] = value_25;
            (*(void (**)(Vec256 *, char *, int64, double))(value_33 + 24))(&vector_1, buffer_2, 1, 0.0);
            if (value_24 == value_40) {
                (*(void (**)(Vec256 *, uint8 *))(value_33 + 40))(&vector_1, buffer_1);
                br_ccopy(value_29 == value_16, &src, buffer_1, value_30);
            }
            ++value_16;
            --value_20;
            value_11 = value_22;
        } while (value_38 != value_16);
    }
    value_15 = value_33;
    (*(void (**)(Vec256 *, double))(value_33 + 16))(&vector_1, 0.0);
    pointer_3 = pointer_4;
    (*(void (**)(Vec256 *, uint128 *, int64))(value_15 + 48))(&vector_1, pointer_4 + 13, value_37);
    (*(void (**)(Vec256 *, Vec256 *, uint64))(value_15 + 24))(&vector_1, &src, value_30);
    (*(void (**)(Vec256 *, Vec256 *))(value_15 + 32))(&vector_1, &src);
    memcpy(dest, &src, *((uint64 *)pointer_3 + 34));
    return *((uint64 *)pointer_3 + 34);
}

// Checks an incoming CCM record length.
int64 ccm_check_length(int64 arg_1, uint64 arg_2) {
    return (arg_2 >= AT(uint64, arg_1, 280) + 8LL) & (uint8)(arg_2 <= AT(uint64, arg_1, 280) + 16392LL);
}

// Decrypts and verifies a CCM record.
int64 *ccm_decrypt(int64 arg_1, char arg_2, int16 arg_3, int64 *pointer_1, uint64 *pointer_2) {
    uint64 value_1, value_3;
    int64 value_4, value_6;
    int value_5;
    int64 *value_2;
    uint64 buffer_1[11];
    char buffer_2[53];

    value_1 = *pointer_2 - AT(uint64, arg_1, 280);
    value_2 = pointer_1 + 1;
    value_5 = AT(uint32, arg_1, 272);
    value_3 = value_1 - 8;
    value_6 = *pointer_1;
    value_4 = AT(uint64, arg_1, 8);
    AT(uint64, arg_1, 8) = value_4 + 1;
    buffer_2[0] = HIGH8(value_4);
    buffer_2[1] = BYTE6(value_4);
    buffer_2[2] = BYTE5(value_4);
    buffer_2[3] = BYTE4(value_4);
    buffer_2[4] = BYTE3(value_4);
    buffer_2[5] = BYTE2(value_4);
    buffer_2[6] = BYTE1(value_4);
    buffer_2[7] = value_4;
    buffer_2[8] = arg_2;
    buffer_2[9] = HIGH8(arg_3);
    buffer_2[10] = arg_3;
    buffer_2[11] = BYTE1(value_3);
    buffer_2[12] = value_3;
    br_ccm_init(buffer_1, arg_1 + 16);
    br_ccm_reset(buffer_1, &value_5, 12, 13, value_3, AT(uint64, arg_1, 280));
    br_ccm_aad_inject(buffer_1, buffer_2, 0xDu);
    br_ccm_flip(buffer_1);
    br_ccm_run(buffer_1, 0, value_2, value_3);
    if (!(uint32)br_ccm_check_tag(buffer_1, (int64)value_2 + value_3))
        return 0;
    *pointer_2 = value_3;
    return value_2;
}

// Sets up CCM decryption of records.
int64 in_ccm_init(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    int64 result;

    *(uint64 *)pointer_1 = &online_crypto_data_a3add8;
    *((uint64 *)pointer_1 + 1) = 0;
    (*(void (**)(char *, int64, int64))(arg_1 + 16))((char *)pointer_1 + 16, arg_2, arg_3);
    result = *(uint32 *)arg_4;
    *((uint32 *)pointer_1 + 68) = result;
    *((uint64 *)pointer_1 + 35) = arg_5;
    return result;
}

// Computes the room for plaintext in a CCM record.
int64 ccm_max_plaintext(int64 arg_1, int64 *pointer_1, int64 *pointer_2) {
    int64 value_1, value_2, result;

    value_1 = *pointer_1;
    *pointer_1 += 8;
    value_2 = 0x4000;
    if ((uint64)(*pointer_2 - (value_1 + AT(uint64, arg_1, 280)) - 8) < 0x4000)
        value_2 = *pointer_2 - (value_1 + AT(uint64, arg_1, 280)) - 8;
    result = value_2 + value_1 + 8;
    *pointer_2 = result;
    return result;
}

// Encrypts and tags a CCM record.
int64 ccm_encrypt(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4) {
    int value_1, value_11, value_13;
    uint32 value_2, value_4, value_14;
    uint64 value_3, value_5, value_6, value_12;
    int64 value_7, result, value_10;
    int16 value_8;
    char value_9;
    uint64 *pointer_2;
    uint64 buffer_1[11];
    uint8 buffer_2[53];

    value_1 = *((uint32 *)pointer_1 + 68);
    value_2 = arg_2;
    value_3 = *(uint64 *)arg_4;
    value_13 = arg_1;
    value_10 = arg_4;
    value_14 = value_2;
    value_4 = value_2 >> 8;
    value_11 = value_1;
    value_5 = value_3;
    value_6 = *((uint64 *)pointer_1 + 1);
    value_12 = swap_bytes64(value_6);
    *((uint64 *)pointer_1 + 1) = value_6 + 1;
    buffer_2[0] = HIGH8(value_6);
    buffer_2[1] = BYTE6(value_6);
    buffer_2[2] = BYTE5(value_6);
    buffer_2[3] = BYTE4(value_6);
    buffer_2[4] = BYTE3(value_6);
    buffer_2[5] = BYTE2(value_6);
    buffer_2[6] = BYTE1(value_6);
    buffer_2[7] = value_6;
    buffer_2[8] = arg_1;
    buffer_2[9] = BYTE1(value_2);
    buffer_2[10] = value_2;
    buffer_2[11] = BYTE1(value_3);
    buffer_2[12] = value_3;
    br_ccm_init(buffer_1, (int64)pointer_1 + 16);
    br_ccm_reset(buffer_1, &value_11, 12, 13, value_5, *((uint64 *)pointer_1 + 35));
    br_ccm_aad_inject(buffer_1, buffer_2, 13);
    br_ccm_flip(buffer_1);
    br_ccm_run(buffer_1, 1, arg_3, value_5);
    br_ccm_get_tag(buffer_1, arg_3 + value_5);
    value_7 = *((uint64 *)pointer_1 + 35);
    result = arg_3 - 13;
    *(uint64 *)(arg_3 - 8) = value_12;
    value_8 = value_5 + value_7 + 8;
    *(uint8 *)(arg_3 - 13) = value_13;
    value_9 = value_14;
    *(uint8 *)(arg_3 - 12) = value_4;
    *(uint8 *)(arg_3 - 11) = value_9;
    pointer_2 = (uint64 *)value_10;
    *(uint8 *)(arg_3 - 10) = HIGH8(value_8);
    *(uint8 *)(arg_3 - 9) = value_8;
    *pointer_2 = value_5 + value_7 + 13;
    return result;
}

// Sets up CCM encryption of records.
int64 out_ccm_init(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    int64 result;

    *(uint64 *)pointer_1 = &online_crypto_data_a3adf8;
    *((uint64 *)pointer_1 + 1) = 0;
    (*(void (**)(char *, int64, int64))(arg_1 + 16))((char *)pointer_1 + 16, arg_2, arg_3);
    result = *(uint32 *)arg_4;
    *((uint32 *)pointer_1 + 68) = result;
    *((uint64 *)pointer_1 + 35) = arg_5;
    return result;
}

// Binds a CCM context to a block cipher.
void br_ccm_init(uint64 *pointer_1, int64 arg_1) {
    *pointer_1 = arg_1;
}

// Starts a CCM computation with a nonce.
int64 br_ccm_reset(uint64 *pointer_1, void *pointer_2, uint64 arg_1, uint64 arg_2, uint64 arg_3, int64 arg_4) {
    int64 result, value_1, value_2, value_3;
    char value_4;
    int value_5;
    void *pointer_3;
    uint8 dest[27];
    void *src;

    result = 0;
    if (arg_1 - 14 >= 0xFFFFFFFFFFFFFFF9LL && !(((uint64)(arg_4 - 4) >= 0xD) | arg_4 & 1)) {
        pointer_1[10] = arg_4;
        src = pointer_2;
        value_5 = 14 - arg_1;
        value_4 = ((arg_2 != 0) << 6) | (14 - arg_1) | (4 * arg_4 - 8);
        memcpy(dest, pointer_2, arg_1);
        value_1 = 0;
        do {
            dest[value_1 + 14] = arg_3;
            arg_3 >>= 8;
            --value_1;
        } while (-(int64)(uint32)(15 - arg_1) != value_1);
        result = 0;
        if (!arg_3) {
            AT(uint128, pointer_1, 3) = 0u;
            (*(void (**)(uint64, uint64 *, char *, int64))(*(uint64 *)*pointer_1 + 48LL))(*pointer_1, pointer_1 + 3, &value_4, 16);
            if (HIGH32(arg_2)) {
                *((uint16 *)pointer_1 + 28) = -1;
                pointer_3 = src;
                *((uint8 *)pointer_1 + 58) = HIGH8(arg_2);
                *((uint8 *)pointer_1 + 59) = BYTE6(arg_2);
                *((uint8 *)pointer_1 + 60) = BYTE5(arg_2);
                *((uint8 *)pointer_1 + 61) = BYTE4(arg_2);
                value_2 = 65;
                *((uint8 *)pointer_1 + 62) = BYTE3(arg_2);
                *((uint8 *)pointer_1 + 63) = BYTE2(arg_2);
                *((uint8 *)pointer_1 + 64) = BYTE1(arg_2);
                value_3 = 10;
            } else if (arg_2 < 0xFF00) {
                pointer_3 = src;
                if (!arg_2) {
                    value_3 = 0;
                    goto LABEL_13;
                }
                value_3 = 2;
                value_2 = 57;
                *((uint8 *)pointer_1 + 56) = BYTE1(arg_2);
            } else {
                pointer_3 = src;
                *((uint16 *)pointer_1 + 28) = -257;
                value_2 = 61;
                *((uint8 *)pointer_1 + 58) = BYTE3(arg_2);
                *((uint8 *)pointer_1 + 59) = BYTE2(arg_2);
                *((uint8 *)pointer_1 + 60) = BYTE1(arg_2);
                value_3 = 6;
            }
            *((uint8 *)pointer_1 + value_2) = arg_2;
        LABEL_13:
            pointer_1[9] = value_3;
            *((uint8 *)pointer_1 + 8) = value_5;
            memcpy((char *)pointer_1 + 9, pointer_3, arg_1);
            memset((char *)pointer_1 + arg_1 + 9, 0, (uint32)(15 - arg_1));
            AT(uint128, pointer_1, 5) = 0u;
            (*(void (**)(uint64, uint64 *, uint64 *, int64))(*(uint64 *)*pointer_1 + 40LL))(*pointer_1, pointer_1 + 1, pointer_1 + 5, 16);
            return 1;
        }
    }
    return result;
}

// Feeds additional authenticated data.
void *br_ccm_aad_inject(uint64 *pointer_1, char *text_1, uint64 arg_1) {
    int64 value_1, value_3;
    uint64 value_2, value_5;
    char value_4;
    char *text_2;
    char *text_3;
    void *result;

    value_1 = pointer_1[9];
    text_2 = text_1;
    if (!value_1) {
        value_2 = arg_1;
    LABEL_6:
        value_4 = value_2;
        value_5 = value_2 & 0xFFFFFFFFFFFFFFF0LL;
        value_3 = value_4 & 0xF;
        (*(void (**)(uint64, uint64 *, char *, uint64))(*(uint64 *)*pointer_1 + 48LL))(*pointer_1, pointer_1 + 3, text_2, value_5);
        result = memcpy(pointer_1 + 7, &text_2[value_5], (uint32)value_3);
        goto LABEL_7;
    }
    text_3 = (char *)pointer_1 + value_1 + 56;
    value_2 = arg_1 - (16 - value_1);
    if (arg_1 >= 16 - value_1) {
        memcpy(text_3, text_1, 16 - value_1);
        text_2 = &text_1[16 - value_1];
        (*(void (**)(uint64, uint64 *, uint64 *, int64))(*(uint64 *)*pointer_1 + 48LL))(*pointer_1, pointer_1 + 3, pointer_1 + 7, 16);
        goto LABEL_6;
    }
    result = memcpy(text_3, text_1, arg_1);
    value_3 = arg_1 + value_1;
LABEL_7:
    pointer_1[9] = value_3;
    return result;
}

// Ends the additional data.
int64 br_ccm_flip(uint64 *pointer_1) {
    int64 value_1, result;

    value_1 = pointer_1[9];
    if (value_1) {
        memset((char *)pointer_1 + value_1 + 56, 0, 16 - value_1);
        result =
            (*(int64(**)(uint64, uint64 *, uint64 *, int64))(*(uint64 *)*pointer_1 + 48LL))(*pointer_1, pointer_1 + 3, pointer_1 + 7, 16);
        pointer_1[9] = 0;
    }
    return result;
}

// Encrypts or decrypts CCM data.
uint64 br_ccm_run(uint64 *pointer_1, int arg_1, uint64 arg_2, uint64 arg_3) {
    int64 value_1, value_6, value_8, value_9, value_10, value_12;
    uint64 value_2, value_3, result, value_4, value_5, value_7, value_11, value_16, value_18, value_19;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12;
    uint128 wide_13, wide_14, wide_15, wide_16;
    char value_13, value_14, value_15, value_17, value_20, value_21, value_22;
    char *text_1;
    char *text_2;
    char *text_3;
    char *text_4;
    uint64 *pointer_2;

    value_1 = pointer_1[9];
    value_2 = arg_3;
    value_3 = arg_2;
    if (!value_1)
        goto LABEL_38;
    result = 16 - value_1;
    if (16 - value_1 >= arg_3)
        result = arg_3;
    if (!arg_1) {
        if (!result)
            goto LABEL_36;
        text_2 = (char *)pointer_1 + value_1 + 56;
        if (result < 8 || (uint64)text_2 < arg_2 + result && arg_2 < (uint64)pointer_1 + value_1 + result + 56) {
            value_5 = 0;
            goto LABEL_31;
        }
        if (result >= 0x40) {
            text_4 = (char *)pointer_1 + value_1 + 88;
            value_10 = 0;
            value_5 = result & 0xFFFFFFFFFFFFFFC0LL;
            do {
                wide_9 = AT(uint128, value_3, value_10);
                wide_10 = *(uint128 *)(value_3 + value_10 + 16);
                wide_11 = *(uint128 *)(value_3 + value_10 + 32);
                wide_12 = *(uint128 *)(value_3 + value_10 + 48);
                wide_14 = JOIN128(*((uint64 *)&wide_10 + 1), *(uint64 *)(value_3 + value_10 + 16)) ^ *(uint128 *)&text_4[value_10 - 16];
                wide_13 = JOIN128(*((uint64 *)&wide_9 + 1), AT(uint64, value_3, value_10)) ^ *(uint128 *)&text_4[value_10 - 32];
                wide_16 = JOIN128(*((uint64 *)&wide_12 + 1), *(uint64 *)(value_3 + value_10 + 48)) ^ *(uint128 *)&text_4[value_10 + 16];
                wide_15 = JOIN128(*((uint64 *)&wide_11 + 1), *(uint64 *)(value_3 + value_10 + 32)) ^ *(uint128 *)&text_4[value_10];
                AT(uint128, value_3, value_10) = wide_13;
                *(uint128 *)(value_3 + value_10 + 16) = wide_14;
                *(uint128 *)(value_3 + value_10 + 32) = wide_15;
                *(uint128 *)(value_3 + value_10 + 48) = wide_16;
                *(uint128 *)&text_4[value_10 - 32] = wide_13;
                *(uint128 *)&text_4[value_10 - 16] = wide_14;
                *(uint128 *)&text_4[value_10] = wide_15;
                *(uint128 *)&text_4[value_10 + 16] = wide_16;
                value_10 += 64;
            } while (value_5 != value_10);
            if (result == value_5)
                goto LABEL_36;
            if ((result & 0x38) == 0) {
                do {
                LABEL_31:
                    value_13 = text_2[value_5] ^ AT(uint8, value_3, value_5);
                    AT(uint8, value_3, value_5) = value_13;
                    text_2[value_5++] = value_13;
                LABEL_32:;
                } while (result != value_5);
                goto LABEL_36;
            }
        } else {
            value_5 = 0;
        }
        value_11 = value_5;
        value_5 = result & 0xFFFFFFFFFFFFFFF8LL;
        do {
            value_12 = *(uint64 *)&text_2[value_11] ^ AT(uint64, value_3, value_11);
            AT(uint64, value_3, value_11) = value_12;
            *(uint64 *)&text_2[value_11] = value_12;
            value_11 += 8LL;
        } while (value_5 != value_11);
        goto LABEL_32;
    }
    if (result) {
        text_1 = (char *)pointer_1 + value_1 + 56;
        if (result < 8 || arg_2 < (uint64)pointer_1 + value_1 + result + 56 && (uint64)text_1 < arg_2 + result) {
            value_4 = 0;
            do {
            LABEL_35:
                value_14 = AT(uint8, value_3, value_4);
                value_15 = value_14 ^ text_1[value_4];
                text_1[value_4] = value_14;
                *(uint8 *)(value_3 + value_4++) = value_15;
            LABEL_34:;
            } while (result != value_4);
            goto LABEL_36;
        }
        if (result < 0x40) {
            value_4 = 0;
            goto LABEL_21;
        }
        text_3 = (char *)pointer_1 + value_1 + 88;
        value_6 = 0;
        value_4 = result & 0xFFFFFFFFFFFFFFC0LL;
        do {
            wide_1 = AT(uint128, value_3, value_6);
            wide_2 = *(uint128 *)(value_3 + value_6 + 16);
            wide_3 = *(uint128 *)(value_3 + value_6 + 32);
            wide_4 = *(uint128 *)(value_3 + value_6 + 48);
            wide_6 = wide_2 ^ *(uint128 *)&text_3[value_6 - 16];
            wide_5 = wide_1 ^ *(uint128 *)&text_3[value_6 - 32];
            *(uint128 *)&text_3[value_6 - 32] = wide_1;
            *(uint128 *)&text_3[value_6 - 16] = wide_2;
            wide_8 = wide_4 ^ *(uint128 *)&text_3[value_6 + 16];
            wide_7 = wide_3 ^ *(uint128 *)&text_3[value_6];
            *(uint128 *)&text_3[value_6] = wide_3;
            *(uint128 *)&text_3[value_6 + 16] = wide_4;
            AT(uint128, value_3, value_6) = wide_5;
            *(uint128 *)(value_3 + value_6 + 16) = wide_6;
            *(uint128 *)(value_3 + value_6 + 32) = wide_7;
            *(uint128 *)(value_3 + value_6 + 48) = wide_8;
            value_6 += 64;
        } while (value_4 != value_6);
        if (result != value_4) {
            if ((result & 0x38) == 0)
                goto LABEL_35;
        LABEL_21:
            value_7 = value_4;
            value_4 = result & 0xFFFFFFFFFFFFFFF8LL;
            do {
                value_8 = AT(uint64, value_3, value_7);
                value_9 = value_8 ^ *(uint64 *)&text_1[value_7];
                *(uint64 *)&text_1[value_7] = value_8;
                AT(uint64, value_3, value_7) = value_9;
                value_7 += 8LL;
            } while (value_4 != value_7);
            goto LABEL_34;
        }
    }
LABEL_36:
    value_16 = result + value_1;
    if (value_16 < 0x10)
        goto LABEL_45;
    value_2 -= result;
    value_3 += result;
    (*(void (**)(uint64, uint64 *, uint64 *, int64))(*(uint64 *)*pointer_1 + 48LL))(*pointer_1, pointer_1 + 3, pointer_1 + 7, 16);
LABEL_38:
    value_17 = value_2;
    value_18 = value_2 & 0xFFFFFFFFFFFFFFF0LL;
    result = (*(int64(**)(uint64, uint64 *, uint64 *, uint64, uint64))(*(uint64 *)*pointer_1 + 8LL * (arg_1 != 0) + 24))(
        *pointer_1, pointer_1 + 1, pointer_1 + 3, value_3, value_18);
    value_16 = value_17 & 0xF;
    if (value_16) {
        value_19 = value_18 + value_3;
        pointer_2 = pointer_1 + 7;
        AT(uint128, pointer_1, 7) = 0u;
        (*(void (**)(uint64, uint64 *, uint64 *, int64))(*(uint64 *)*pointer_1 + 40LL))(*pointer_1, pointer_1 + 1, pointer_1 + 7, 16);
        result = 0;
        if (arg_1) {
            do {
                value_20 = AT(uint8, value_19, result);
                value_21 = value_20 ^ *((uint8 *)pointer_2 + result);
                *((uint8 *)pointer_2 + result) = value_20;
                *(uint8 *)(value_19 + result++) = value_21;
            } while (value_16 != result);
        } else {
            do {
                value_22 = *((uint8 *)pointer_2 + result) ^ AT(uint8, value_19, result);
                AT(uint8, value_19, result) = value_22;
                *((uint8 *)pointer_2 + result++) = value_22;
            } while (value_16 != result);
        }
    } else {
        value_16 = 0;
    }
LABEL_45:
    pointer_1[9] = value_16;
    return result;
}

// Writes the CCM tag.
int64 br_ccm_get_tag(uint64 *pointer_1, void *pointer_2) {
    int64 value_1;
    uint64 value_2, value_3;

    value_1 = pointer_1[9];
    if (value_1) {
        memset((char *)pointer_1 + value_1 + 56, 0, 16 - value_1);
        (*(void (**)(uint64, uint64 *, uint64 *, int64))(*(uint64 *)*pointer_1 + 48LL))(*pointer_1, pointer_1 + 3, pointer_1 + 7, 16);
    }
    if (pointer_1[10]) {
        value_2 = 0;
        do {
            *((uint8 *)pointer_1 + value_2 + 24) ^= *((uint8 *)pointer_1 + value_2 + 40);
            ++value_2;
            value_3 = pointer_1[10];
        } while (value_2 < value_3);
    } else {
        value_3 = 0;
    }
    memcpy(pointer_2, pointer_1 + 3, value_3);
    return pointer_1[10];
}

// Compares the CCM tag in constant time.
int64 br_ccm_check_tag(uint64 *pointer_1, int64 arg_1) {
    int64 value_1;
    uint32 value_2, value_13;
    uint64 value_3, value_4, value_6, value_7, value_8, value_9, value_10, value_11, value_12;
    uint32 value_5;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_23, wide_24;
    Vec256 vector_1, vector_2, vector_3, vector_4;
    uint128 wide_17, wide_18, wide_19, wide_20, wide_21, wide_22;
    Vec128 vector_5, vector_6, vector_7, vector_8;
    uint8 value_14;
    uint64 dest[6];

    value_1 = pointer_1[9];
    if (value_1) {
        memset((char *)pointer_1 + value_1 + 56, 0, 16 - value_1);
        (*(void (**)(uint64, uint64 *, uint64 *, int64))(*(uint64 *)*pointer_1 + 48LL))(*pointer_1, pointer_1 + 3, pointer_1 + 7, 16);
    }
    value_2 = 1;
    if (pointer_1[10]) {
        value_3 = 0;
        do {
            *((uint8 *)pointer_1 + value_3 + 24) ^= *((uint8 *)pointer_1 + value_3 + 40);
            ++value_3;
            value_4 = pointer_1[10];
        } while (value_3 < value_4);
        memcpy(dest, pointer_1 + 3, value_4);
        if (value_4) {
            if (value_4 < 4) {
                value_5 = 0;
                value_6 = 0;
                goto LABEL_18;
            }
            if (value_4 >= 0x20) {
                wide_1 = 0u;
                wide_2 = 0u;
                value_7 = 0;
                wide_3 = 0u;
                wide_4 = 0u;
                wide_5 = 0u;
                wide_6 = 0u;
                wide_7 = 0u;
                wide_8 = 0u;
                value_6 = value_4 & 0xFFFFFFFFFFFFFFE0LL;
                do {
                    value_8 = dest[value_7 / 8 + 1] ^ *(uint64 *)(arg_1 + value_7 + 8);
                    value_9 = dest[value_7 / 8] ^ AT(uint64, arg_1, value_7);
                    value_10 = dest[value_7 / 8 + 2] ^ *(uint64 *)(arg_1 + value_7 + 16);
                    value_11 = dest[value_7 / 8 + 3] ^ *(uint64 *)(arg_1 + value_7 + 24);
                    value_7 += 32LL;
                    vector_1 = v256_pmovzxbd((Vec128)value_8);
                    vector_2 = v256_pmovzxbd((Vec128)value_9);
                    vector_3 = v256_pmovzxbd((Vec128)value_10);
                    *(uint64 *)&wide_9 = wide_3 | vector_1.m256i_i64[0];
                    *((uint64 *)&wide_9 + 1) = *((uint64 *)&wide_3 + 1) | vector_1.m256i_i64[1];
                    *(uint64 *)&wide_10 = wide_4 | vector_1.m256i_i64[2];
                    *((uint64 *)&wide_10 + 1) = *((uint64 *)&wide_4 + 1) | vector_1.m256i_i64[3];
                    wide_3 = wide_9;
                    wide_4 = wide_10;
                    vector_4 = v256_pmovzxbd((Vec128)value_11);
                    *(uint64 *)&wide_11 = wide_1 | vector_2.m256i_i64[0];
                    *((uint64 *)&wide_11 + 1) = *((uint64 *)&wide_1 + 1) | vector_2.m256i_i64[1];
                    *(uint64 *)&wide_12 = wide_2 | vector_2.m256i_i64[2];
                    *((uint64 *)&wide_12 + 1) = *((uint64 *)&wide_2 + 1) | vector_2.m256i_i64[3];
                    wide_1 = wide_11;
                    wide_2 = wide_12;
                    *(uint64 *)&wide_13 = wide_5 | vector_3.m256i_i64[0];
                    *((uint64 *)&wide_13 + 1) = *((uint64 *)&wide_5 + 1) | vector_3.m256i_i64[1];
                    *(uint64 *)&wide_14 = wide_6 | vector_3.m256i_i64[2];
                    *((uint64 *)&wide_14 + 1) = *((uint64 *)&wide_6 + 1) | vector_3.m256i_i64[3];
                    wide_5 = wide_13;
                    wide_6 = wide_14;
                    *(uint64 *)&wide_15 = wide_7 | vector_4.m256i_i64[0];
                    *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_7 + 1) | vector_4.m256i_i64[1];
                    *(uint64 *)&wide_16 = wide_8 | vector_4.m256i_i64[2];
                    *((uint64 *)&wide_16 + 1) = *((uint64 *)&wide_8 + 1) | vector_4.m256i_i64[3];
                    wide_7 = wide_15;
                    wide_8 = wide_16;
                } while (value_6 != value_7);
                wide_19 = JOIN128(*((uint64 *)&wide_3 + 1), wide_9) | JOIN128(*((uint64 *)&wide_1 + 1), wide_11);
                wide_20 = JOIN128(*((uint64 *)&wide_4 + 1), wide_10) | JOIN128(*((uint64 *)&wide_2 + 1), wide_12);
                wide_17 = wide_19;
                wide_18 = wide_20;
                wide_21 = JOIN128(*((uint64 *)&wide_5 + 1), wide_13) | JOIN128(*((uint64 *)&wide_17 + 1), wide_19);
                wide_22 = JOIN128(*((uint64 *)&wide_6 + 1), wide_14) | JOIN128(*((uint64 *)&wide_18 + 1), wide_20);
                *(uint64 *)&wide_23 = wide_15 | wide_13 | wide_19;
                *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_7 + 1) | *((uint64 *)&wide_21 + 1);
                *(uint64 *)&wide_24 = wide_16 | wide_14 | wide_20;
                *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_8 + 1) | *((uint64 *)&wide_22 + 1);
                vector_5 = (Vec128)(wide_23 | wide_24 | *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(wide_23 | wide_24), 238)));
                value_5 = vector_5.m128i_i32[0] | v_pshufd(vector_5, 85).m128i_u32[0];
                if (value_4 == value_6)
                    return (value_5 - 1) >> 31;
                if ((value_4 & 0x1C) == 0) {
                    do {
                    LABEL_18:
                        value_14 = *((uint8 *)dest + value_6) ^ AT(uint8, arg_1, value_6);
                        ++value_6;
                        value_5 |= value_14;
                    LABEL_19:;
                    } while (value_4 != value_6);
                    return (value_5 - 1) >> 31;
                }
            } else {
                value_6 = 0;
                value_5 = 0;
            }
            vector_6 = (Vec128)value_5;
            value_12 = value_6;
            value_6 = value_4 & 0xFFFFFFFFFFFFFFFCLL;
            do {
                value_13 = *(uint32 *)((char *)dest + value_12) ^ AT(uint32, arg_1, value_12);
                value_12 += 4LL;
                vector_7 = (Vec128)(*(uint128 *)&vector_6 | *(uint128 *)&PUT_DOWN(v_pmovzxbd((Vec128)value_13)));
                vector_6 = vector_7;
            } while (value_6 != value_12);
            vector_8 = (Vec128)(*(uint128 *)&vector_7 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_7, 238)));
            value_5 = vector_8.m128i_i32[0] | v_pshufd(vector_8, 85).m128i_u32[0];
            goto LABEL_19;
        }
    }
    return value_2;
}

// Checks an incoming ChaCha20-Poly1305 record length.
int64 chapol_check_length(int64 arg_1, int64 arg_2) {
    return (uint64)(arg_2 - 16) < 0x4001;
}

// Decrypts and verifies a ChaCha20-Poly1305 record.
int64 chapol_decrypt(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4) {
    int64 value_1;
    Vec128 vector_1; // r10 OVERLAPPED
    Vec128 vector_2; // r8 OVERLAPPED
    Vec128 vector_3;
    int64 value_2;
    Vec128 vector_4; // rcx OVERLAPPED
    int128 wide_1;
    uint8 buffer_1[12];
    uint8 buffer_2[45];

    value_1 = *(uint64 *)arg_4;
    buffer_2[8] = arg_1;
    buffer_2[9] = BYTE1(arg_2);
    buffer_2[10] = arg_2;
    vector_4.m128i_i64[1] = value_1 - 16;
    buffer_2[11] = (uint16)(value_1 - 16) >> 8;
    buffer_2[12] = value_1 - 16;
    *(uint64 *)buffer_1 = *((uint64 *)pointer_1 + 6);
    *(uint32 *)&buffer_1[8] = *((uint32 *)pointer_1 + 14);
    vector_4.m128i_i64[0] = *((uint64 *)pointer_1 + 1);
    vector_1.m128i_i64[1] = HIGH8(vector_4.m128i_i64[0]);
    *((uint64 *)pointer_1 + 1) = vector_4.m128i_i64[0] + 1;
    vector_1.m128i_i64[0] = HIGH16(vector_4.m128i_i64[0]);
    vector_2.m128i_i64[1] = (uint64)vector_4.m128i_i64[0] >> 40;
    vector_2.m128i_i64[0] = HIGH32(vector_4.m128i_i64[0]);
    vector_3.m128i_i64[1] = HIGH16(vector_4.m128i_i32[0]);
    vector_3.m128i_i64[0] = HIGH8(vector_4.m128i_i32[0]);
    value_2 = (uint32)vector_4.m128i_i32[0] >> 8;
    buffer_2[0] = vector_4.m128i_i8[7];
    buffer_2[1] = vector_4.m128i_i8[6];
    buffer_2[2] = vector_4.m128i_i8[5];
    buffer_2[3] = vector_4.m128i_i8[4];
    buffer_2[4] = vector_4.m128i_i8[3];
    buffer_2[5] = vector_4.m128i_i8[2];
    buffer_2[6] = vector_4.m128i_i8[1];
    buffer_2[7] = vector_4.m128i_i8[0];
    *(uint64 *)&buffer_1[4] ^=
        v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)HIGH8(vector_4.m128i_i64[0]), vector_1, 1),
                                                              *(Vec128 *)((char *)&vector_1 - 8), 2),
                                                     vector_2, 3),
                                            vector_3, 4),
                                   *(Vec128 *)((char *)&vector_2 - 8), 5),
                          *(Vec128 *)((char *)&vector_4 - 8), 6),
                 vector_4, 7)
            .m128i_u64[0];
    (*((void (**)(char *, uint8 *, int64, int64, uint8 *, int64, int128 *, uint64, uint64))pointer_1 + 9))(
        (char *)pointer_1 + 16, buffer_1, arg_3, value_1 - 16, buffer_2, 13, &wide_1, *((uint64 *)pointer_1 + 8), 0);
    if (!v_ptestz((Vec128)(*(uint128 *)(arg_3 + value_1 - 16) ^ wide_1), (Vec128)(*(uint128 *)(arg_3 + value_1 - 16) ^ wide_1)))
        return 0;
    *(uint64 *)arg_4 = vector_4.m128i_i64[1];
    return arg_3;
}

// Sets up ChaCha20-Poly1305 decryption.
int64 in_chapol_init(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4) {
    int128 wide_1;
    int64 result;

    *(uint64 *)pointer_1 = &online_crypto_data_a3ae18;
    *((uint64 *)pointer_1 + 1) = 0;
    *((uint64 *)pointer_1 + 8) = arg_1;
    *((uint64 *)pointer_1 + 9) = arg_2;
    wide_1 = AT(uint128, arg_3, 16);
    *((uint128 *)pointer_1 + 1) = *(uint128 *)arg_3;
    *((uint128 *)pointer_1 + 2) = wide_1;
    *((uint64 *)pointer_1 + 6) = *(uint64 *)arg_4;
    result = AT(uint32, arg_4, 8);
    *((uint32 *)pointer_1 + 14) = result;
    return result;
}

// Computes the plaintext room in a record.
uint64 chapol_max_plaintext(int64 arg_1, int64 *pointer_1, uint64 *pointer_2) {
    int64 value_1, value_2;
    uint64 result;

    value_1 = *pointer_1;
    value_2 = 0x4000;
    result = *pointer_2 - value_1 - 16;
    if (result < 0x4000)
        value_2 = *pointer_2 - value_1 - 16;
    *pointer_2 = value_1 + value_2;
    return result;
}

// Encrypts and tags a ChaCha20-Poly1305 record.
int64 chapol_encrypt(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4) {
    int64 value_1; // rbx OVERLAPPED
    char value_2;
    uint32 value_3;
    int64 value_4;
    Vec128 vector_1; // rdx OVERLAPPED
    Vec128 vector_2;
    Vec128 vector_3;
    Vec128 vector_4;
    Vec128 vector_5;
    Vec128 vector_6;
    int64 result;
    uint8 buffer_1[12];
    uint8 buffer_2[53];

    value_1 = *(uint64 *)arg_4;
    value_2 = arg_2;
    value_3 = (uint32)arg_2 >> 8;
    buffer_2[8] = arg_1;
    buffer_2[9] = BYTE1(arg_2);
    buffer_2[10] = arg_2;
    buffer_2[11] = BYTE1(value_1);
    buffer_2[12] = value_1;
    value_4 = arg_3 + value_1;
    *(uint64 *)buffer_1 = *((uint64 *)pointer_1 + 6);
    *(uint32 *)&buffer_1[8] = *((uint32 *)pointer_1 + 14);
    vector_1.m128i_i64[1] = *((uint64 *)pointer_1 + 1);
    *((uint64 *)pointer_1 + 1) = vector_1.m128i_i64[1] + 1;
    buffer_2[0] = vector_1.m128i_i8[15];
    vector_1.m128i_i64[0] = HIGH16(vector_1.m128i_i64[1]);
    buffer_2[1] = vector_1.m128i_i8[14];
    vector_2 = v_pinsrb((Vec128)HIGH8(vector_1.m128i_i64[1]), vector_1, 1);
    vector_1.m128i_i64[0] = (uint64)vector_1.m128i_i64[1] >> 40;
    buffer_2[2] = vector_1.m128i_i8[13];
    vector_3 = v_pinsrb(vector_2, vector_1, 2);
    vector_1.m128i_i64[0] = HIGH32(vector_1.m128i_i64[1]);
    buffer_2[3] = vector_1.m128i_i8[12];
    vector_4 = v_pinsrb(vector_3, vector_1, 3);
    vector_1.m128i_i64[0] = HIGH8(vector_1.m128i_i32[2]);
    buffer_2[4] = vector_1.m128i_i8[11];
    vector_5 = v_pinsrb(vector_4, vector_1, 4);
    vector_1.m128i_i64[0] = HIGH16(vector_1.m128i_i32[2]);
    buffer_2[5] = vector_1.m128i_i8[10];
    vector_6 = v_pinsrb(vector_5, vector_1, 5);
    vector_1.m128i_i64[0] = (uint32)vector_1.m128i_i32[2] >> 8;
    buffer_2[6] = vector_1.m128i_i8[9];
    buffer_2[7] = vector_1.m128i_i8[8];
    *(uint64 *)&buffer_1[4] ^= v_pinsrb(v_pinsrb(vector_6, vector_1, 6), *(Vec128 *)(&value_1 - 1), 7).m128i_u64[0];
    (*((void (**)(char *, uint8 *, int64, int64, uint8 *, int64, int64, uint64, int64))pointer_1 + 9))(
        (char *)pointer_1 + 16, buffer_1, arg_3, value_1, buffer_2, 13, value_4, *((uint64 *)pointer_1 + 8), 1);
    *(uint8 *)(arg_3 - 5) = arg_1;
    *(uint8 *)(arg_3 - 4) = value_3;
    *(uint8 *)(arg_3 - 3) = value_2;
    result = arg_3 - 5;
    *(uint8 *)(arg_3 - 2) = (uint16)(value_1 + 16) >> 8;
    *(uint8 *)(arg_3 - 1) = value_1 + 16;
    *(uint64 *)arg_4 = value_1 + 21;
    return result;
}

// Sets up ChaCha20-Poly1305 encryption.
int64 out_chapol_init(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4) {
    int128 wide_1;
    int64 result;

    *(uint64 *)pointer_1 = &online_crypto_data_a3ae38;
    *((uint64 *)pointer_1 + 1) = 0;
    *((uint64 *)pointer_1 + 8) = arg_1;
    *((uint64 *)pointer_1 + 9) = arg_2;
    wide_1 = AT(uint128, arg_3, 16);
    *((uint128 *)pointer_1 + 1) = *(uint128 *)arg_3;
    *((uint128 *)pointer_1 + 2) = wide_1;
    *((uint64 *)pointer_1 + 6) = *(uint64 *)arg_4;
    result = AT(uint32, arg_4, 8);
    *((uint32 *)pointer_1 + 14) = result;
    return result;
}

// Checks an incoming GCM record length.
int64 gcm_check_length(int64 arg_1, int64 arg_2) {
    return (uint64)(arg_2 - 24) < 0x4001;
}

// Decrypts and verifies a GCM record.
uint64 *gcm_decrypt(int64 arg_1, char arg_2, int16 arg_3, uint64 *pointer_1, uint64 *pointer_2) {
    uint64 value_2;
    int64 value_3, value_4;
    int128 wide_1;
    char value_5, value_6, value_7, value_8;
    uint64 *value_1;
    uint8 buffer_1[12];
    uint8 buffer_2[53];

    value_1 = pointer_1 + 1;
    value_4 = *pointer_2;
    value_2 = *pointer_2 - 24;
    value_3 = AT(uint64, arg_1, 8);
    AT(uint64, arg_1, 8) = value_3 + 1;
    *(uint32 *)buffer_1 = 0;
    *(uint32 *)&buffer_1[3] = 0;
    buffer_1[7] = 104;
    wide_1 = 0u;
    buffer_2[0] = HIGH8(value_3);
    buffer_2[1] = BYTE6(value_3);
    buffer_2[2] = BYTE5(value_3);
    buffer_2[3] = BYTE4(value_3);
    buffer_2[4] = BYTE3(value_3);
    buffer_2[5] = BYTE2(value_3);
    buffer_2[6] = BYTE1(value_3);
    buffer_2[7] = value_3;
    buffer_2[8] = arg_2;
    buffer_2[9] = HIGH8(arg_3);
    buffer_2[10] = arg_3;
    buffer_2[11] = BYTE1(value_2);
    buffer_2[12] = value_2;
    buffer_1[8] = value_2 >> 53;
    buffer_1[9] = value_2 >> 45;
    buffer_1[10] = value_2 >> 37;
    buffer_1[11] = value_2 >> 29;
    value_5 = (uint32)value_2 >> 21;
    value_6 = (uint32)value_2 >> 13;
    value_7 = (uint32)value_2 >> 5;
    value_8 = 8 * value_2;
    (*(void (**)(int128 *, int64, uint8 *, int64))(arg_1 + 272))(&wide_1, arg_1 + 284, buffer_2, 13);
    (*(void (**)(int128 *, int64, uint64 *, uint64))(arg_1 + 272))(&wide_1, arg_1 + 284, value_1, value_2);
    (*(void (**)(int128 *, int64, uint8 *, int64))(arg_1 + 272))(&wide_1, arg_1 + 284, buffer_1, 16);
    *(uint32 *)buffer_1 = AT(uint32, arg_1, 280);
    *(uint64 *)&buffer_1[4] = *pointer_1;
    (*(void (**)(int64, uint8 *, int64, uint64 *, uint64))(AT(uint64, arg_1, 16) + 24LL))(arg_1 + 16, buffer_1, 2, value_1, value_2);
    (*(void (**)(int64, uint8 *, int64, int128 *, int64))(AT(uint64, arg_1, 16) + 24LL))(arg_1 + 16, buffer_1, 1, &wide_1, 16);
    if (!v_ptestz((Vec128)(*(uint128 *)((char *)pointer_1 + value_4 - 16) ^ wide_1),
                  (Vec128)(*(uint128 *)((char *)pointer_1 + value_4 - 16) ^ wide_1)))
        return 0;
    *pointer_2 = value_2;
    return value_1;
}

// Sets up GCM decryption of records.
int64 in_gcm_init(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    int64 value_1;
    int value_2;

    *(uint64 *)pointer_1 = &online_crypto_data_a3ae58;
    *((uint64 *)pointer_1 + 1) = 0;
    (*(void (**)(char *, int64, int64))(arg_1 + 16))((char *)pointer_1 + 16, arg_2, arg_3);
    *((uint64 *)pointer_1 + 34) = arg_4;
    *((uint32 *)pointer_1 + 70) = *(uint32 *)arg_5;
    *(uint128 *)((char *)pointer_1 + 284) = 0u;
    value_2 = 0;
    value_1 = 0;
    return (*(int64(**)(char *, int64 *, uint64, char *, int64))(arg_1 + 24))((char *)pointer_1 + 16, &value_1, 0, (char *)pointer_1 + 284,
                                                                              16);
}

// Computes the plaintext room in a GCM record.
int64 gcm_max_plaintext(int64 arg_1, int64 *pointer_1, int64 *pointer_2) {
    int64 value_1, value_2, result;

    value_1 = *pointer_1;
    *pointer_1 += 8;
    value_2 = 0x4000;
    if ((uint64)(*pointer_2 - value_1 - 24) < 0x4000)
        value_2 = *pointer_2 - value_1 - 24;
    result = value_2 + value_1 + 8;
    *pointer_2 = result;
    return result;
}

// Encrypts and tags a GCM record.
int64 gcm_encrypt(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4) {
    uint64 value_1;
    int64 value_2, result, value_4;
    char value_3, value_8, value_9, value_10, value_11;
    int128 wide_1;
    uint32 value_5, value_7;
    int value_6;
    uint64 *pointer_2;
    uint8 buffer_1[12];
    uint8 buffer_2[53];

    value_1 = *(uint64 *)arg_4;
    value_4 = arg_4;
    value_7 = arg_2;
    value_6 = arg_1;
    wide_1 = 0u;
    *(uint64 *)(arg_3 - 8) = swap_bytes64(*((uint64 *)pointer_1 + 1));
    *(uint32 *)buffer_1 = *((uint32 *)pointer_1 + 70);
    *(uint64 *)&buffer_1[4] = *(uint64 *)(arg_3 - 8);
    (*(void (**)(char *, uint8 *, int64, int64, uint64))(*((uint64 *)pointer_1 + 2) + 24LL))((char *)pointer_1 + 16, buffer_1, 2, arg_3,
                                                                                             value_1);
    (*(void (**)(char *, uint8 *, int64, int128 *, int64))(*((uint64 *)pointer_1 + 2) + 24LL))((char *)pointer_1 + 16, buffer_1, 1, &wide_1,
                                                                                               16);
    value_2 = *((uint64 *)pointer_1 + 1);
    *((uint64 *)pointer_1 + 1) = value_2 + 1;
    *(uint32 *)buffer_1 = 0;
    *(uint32 *)&buffer_1[3] = 0;
    buffer_1[7] = 104;
    buffer_2[0] = HIGH8(value_2);
    buffer_2[1] = BYTE6(value_2);
    buffer_2[2] = BYTE5(value_2);
    buffer_2[3] = BYTE4(value_2);
    buffer_2[4] = BYTE3(value_2);
    buffer_1[8] = value_1 >> 53;
    buffer_2[5] = BYTE2(value_2);
    buffer_2[6] = BYTE1(value_2);
    buffer_2[7] = value_2;
    buffer_1[9] = value_1 >> 45;
    buffer_1[10] = value_1 >> 37;
    buffer_2[8] = value_6;
    buffer_2[9] = BYTE1(value_7);
    value_5 = value_7 >> 8;
    buffer_2[10] = value_7;
    buffer_2[11] = BYTE1(value_1);
    buffer_2[12] = value_1;
    buffer_1[11] = value_1 >> 29;
    value_8 = (uint32)value_1 >> 21;
    value_9 = (uint32)value_1 >> 13;
    value_10 = (uint32)value_1 >> 5;
    value_11 = 8 * value_1;
    AT(uint128, arg_3, value_1) = 0u;
    (*((void (**)(uint64, char *, uint8 *, int64))pointer_1 + 34))(arg_3 + value_1, (char *)pointer_1 + 284, buffer_2, 13);
    (*((void (**)(uint64, char *, int64, uint64))pointer_1 + 34))(arg_3 + value_1, (char *)pointer_1 + 284, arg_3, value_1);
    (*((void (**)(uint64, char *, uint8 *, int64))pointer_1 + 34))(arg_3 + value_1, (char *)pointer_1 + 284, buffer_1, 16);
    value_3 = value_6;
    result = arg_3 - 13;
    AT(uint128, arg_3, value_1) ^= wide_1;
    *(uint8 *)(arg_3 - 13) = value_3;
    *(uint8 *)(arg_3 - 12) = value_5;
    *(uint8 *)(arg_3 - 11) = value_7;
    *(uint8 *)(arg_3 - 10) = (uint16)(value_1 + 24) >> 8;
    pointer_2 = (uint64 *)value_4;
    *(uint8 *)(arg_3 - 9) = value_1 + 24;
    *pointer_2 = value_1 + 29;
    return result;
}

// Sets up GCM encryption of records.
int64 out_gcm_init(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    int64 value_1;
    int value_2;

    *(uint64 *)pointer_1 = &online_crypto_data_a3ae78;
    *((uint64 *)pointer_1 + 1) = 0;
    (*(void (**)(char *, int64, int64))(arg_1 + 16))((char *)pointer_1 + 16, arg_2, arg_3);
    *((uint64 *)pointer_1 + 34) = arg_4;
    *((uint32 *)pointer_1 + 70) = *(uint32 *)arg_5;
    *(uint128 *)((char *)pointer_1 + 284) = 0u;
    value_2 = 0;
    value_1 = 0;
    return (*(int64(**)(char *, int64 *, uint64, char *, int64))(arg_1 + 24))((char *)pointer_1 + 16, &value_1, 0, (char *)pointer_1 + 284,
                                                                              16);
}

// ============================================================================
//  Keys And Random
// ============================================================================

// TLS 1.0 key derivation function.
int64 br_tls10_prf(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    uint64 value_1;
    int64 result;

    value_1 = (uint64)(arg_3 + 1) >> 1;
    memset(pointer_1, 0, arg_1);
    br_tls_phash(pointer_1, arg_1, &online_crypto_data_a3aa50, arg_2, value_1, arg_4);
    br_tls_phash(pointer_1, arg_1, &online_crypto_data_a3aa88, arg_3 + arg_2 - value_1, value_1, arg_4);
    return result;
}

// Expands a secret with HMAC for the TLS PRF.
void br_tls_phash(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    uint64 value_1, value_6, value_7, value_8, value_10, value_11, value_12;
    int64 value_2, value_3, value_4, value_5, value_9, value_13, value_14, value_15, value_16;
    uint8 buffer_1[280];
    uint8 buffer_2[136];
    uint8 buffer_3[64];
    uint8 buffer_4[64];
    char *s;

    s = (char *)arg_5;
    if (arg_1) {
        value_11 = arg_1;
        value_14 = arg_4;
        value_13 = value_16;
        value_1 = strlen(s);
        value_12 = (AT(uint32, arg_2, 8) >> 8) & 0x7F;
        br_hmac_key_init(buffer_2, arg_2, arg_3, value_14);
        br_hmac_init(buffer_1, buffer_2, 0);
        value_14 = value_1;
        br_hmac_update(buffer_1);
        if (value_15) {
            value_2 = value_15;
            value_3 = value_16 + 8;
            do {
                br_hmac_update(buffer_1);
                value_3 += 16;
                --value_2;
            } while (value_2);
        }
        br_hmac_out(buffer_1, buffer_4);
        value_13 += 8;
        while (1) {
            br_hmac_init(buffer_1, buffer_2, 0);
            br_hmac_update(buffer_1);
            br_hmac_update(buffer_1);
            if (value_15) {
                value_4 = value_13;
                value_5 = value_15;
                do {
                    br_hmac_update(buffer_1);
                    value_4 += 16;
                    --value_5;
                } while (value_5);
            }
            br_hmac_out(buffer_1, buffer_3);
            value_6 = value_11;
            value_7 = value_11;
            if (value_12 < value_11)
                value_7 = value_12;
            if (!(uint32)value_12) {
                value_7 = 0;
                goto LABEL_19;
            }
            if (value_7 < 8)
                break;
            value_9 = 0;
            value_8 = value_7 & 0x78;
            do {
                *(uint64 *)((char *)pointer_1 + value_9) ^= *(uint64 *)&buffer_3[value_9];
                value_9 += 8;
            } while (value_8 != value_9);
            if (value_7 != value_8)
                goto LABEL_18;
        LABEL_19:
            value_10 = value_6 - value_7;
            if (!value_10)
                return;
            value_11 = value_10;
            pointer_1 = (char *)pointer_1 + value_7;
            br_hmac_init(buffer_1, buffer_2, 0);
            br_hmac_update(buffer_1);
            br_hmac_out(buffer_1, buffer_4);
        }
        value_8 = 0;
        do {
        LABEL_18:
            *((uint8 *)pointer_1 + value_8) ^= buffer_3[value_8];
            ++value_8;
        } while (value_7 != value_8);
        goto LABEL_19;
    }
}

extern Vec256 ymmword_AEB480;
extern Vec256 ymmword_AEA4E0;

// Prepares an HMAC key.
int64 br_hmac_key_init(uint64 *pointer_1, int64 arg_1, uint8 *pointer_2, uint64 arg_2) {
    uint64 value_1, value_4, value_5, value_6, value_10, value_11, value_12;
    int64 value_2, value_7, value_8, value_13;
    uint32 value_3, value_9;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20;
    Vec256 dest, vector_1, vector_2;
    uint64 *pointer_3;
    uint64 *pointer_4;
    uint8 src[64];
    uint64 buffer_1[26];
    Vec256 buffer_2[5];
    void *s;
    uint64 *pointer_5;
    uint64 *pointer_6;

    *pointer_1 = arg_1;
    buffer_1[0] = arg_1;
    value_1 = arg_2;
    value_2 = arg_1;
    pointer_6 = pointer_1;
    value_3 = AT(uint32, arg_1, 8);
    if (arg_2 <= 1LL << ((value_3 >> 23) & 0xF)) {
        pointer_3 = pointer_1;
    } else {
        (*(void (**)(uint64 *))(arg_1 + 16))(buffer_1);
        (*(void (**)(uint64 *, uint8 *, uint64))(arg_1 + 24))(buffer_1, pointer_2, value_1);
        pointer_3 = pointer_6;
        pointer_2 = src;
        (*(void (**)(uint64 *, uint8 *))(arg_1 + 32))(buffer_1, src);
        value_1 = (AT(uint32, arg_1, 8) >> 8) & 0x7F;
        value_2 = buffer_1[0];
        value_3 = *(uint32 *)(buffer_1[0] + 8LL);
    }
    pointer_5 = pointer_3 + 1;
    memcpy(&dest, pointer_2, value_1);
    if (!value_1)
        goto LABEL_18;
    if (value_1 >= 8) {
        if (value_1 >= 0x80) {
            wide_1 = *(uint128 *)ymmword_AEB480.m256_f32;
            wide_2 = *(uint128 *)&ymmword_AEB480.m256_f32[4];
            value_5 = 0;
            value_4 = value_1 & 0xFFFFFFFFFFFFFF80LL;
            do {
                *(uint64 *)&wide_3 = *(uint64 *)&dest.m256_f32[value_5 / 4] ^ 0x3636363636363636LL;
                *((uint64 *)&wide_3 + 1) = *((uint64 *)&wide_1 + 1) ^ *(uint64 *)&dest.m256_f32[value_5 / 4 + 2];
                *(uint64 *)&wide_4 = *(uint64 *)&dest.m256_f32[value_5 / 4 + 4] ^ 0x3636363636363636LL;
                *((uint64 *)&wide_4 + 1) = *((uint64 *)&wide_2 + 1) ^ *(uint64 *)&dest.m256_f32[value_5 / 4 + 6];
                *(uint64 *)&wide_5 = *(uint64 *)&vector_1.m256_f32[value_5 / 4] ^ 0x3636363636363636LL;
                *((uint64 *)&wide_5 + 1) = *((uint64 *)&wide_1 + 1) ^ *(uint64 *)&vector_1.m256_f32[value_5 / 4 + 2];
                *(uint64 *)&wide_6 = *(uint64 *)&vector_1.m256_f32[value_5 / 4 + 4] ^ 0x3636363636363636LL;
                *((uint64 *)&wide_6 + 1) = *((uint64 *)&wide_2 + 1) ^ *(uint64 *)&vector_1.m256_f32[value_5 / 4 + 6];
                *(uint64 *)&wide_7 = *(uint64 *)&vector_2.m256_f32[value_5 / 4] ^ 0x3636363636363636LL;
                *((uint64 *)&wide_7 + 1) = *((uint64 *)&wide_1 + 1) ^ *(uint64 *)&vector_2.m256_f32[value_5 / 4 + 2];
                *(uint64 *)&wide_8 = *(uint64 *)&vector_2.m256_f32[value_5 / 4 + 4] ^ 0x3636363636363636LL;
                *((uint64 *)&wide_8 + 1) = *((uint64 *)&wide_2 + 1) ^ *(uint64 *)&vector_2.m256_f32[value_5 / 4 + 6];
                *(uint64 *)&wide_9 = *(uint64 *)buffer_2[value_5 / 0x20].m256_f32 ^ 0x3636363636363636LL;
                *((uint64 *)&wide_9 + 1) = *((uint64 *)&wide_1 + 1) ^ *(uint64 *)&buffer_2[value_5 / 0x20].m256_f32[2];
                *(uint64 *)&wide_10 = *(uint64 *)&buffer_2[value_5 / 0x20].m256_f32[4] ^ 0x3636363636363636LL;
                *((uint64 *)&wide_10 + 1) = *((uint64 *)&wide_2 + 1) ^ *(uint64 *)&buffer_2[value_5 / 0x20].m256_f32[6];
                *(uint128 *)&dest.m256_f32[value_5 / 4] = wide_3;
                *(uint128 *)&dest.m256_f32[value_5 / 4 + 4] = wide_4;
                *(uint128 *)&vector_1.m256_f32[value_5 / 4] = wide_5;
                *(uint128 *)&vector_1.m256_f32[value_5 / 4 + 4] = wide_6;
                *(uint128 *)&vector_2.m256_f32[value_5 / 4] = wide_7;
                *(uint128 *)&vector_2.m256_f32[value_5 / 4 + 4] = wide_8;
                *(uint128 *)buffer_2[value_5 / 0x20].m256_f32 = wide_9;
                *(uint128 *)&buffer_2[value_5 / 0x20].m256_f32[4] = wide_10;
                value_5 += 128LL;
            } while (value_4 != value_5);
            if (value_1 == value_4)
                goto LABEL_18;
            if ((value_1 & 0x78) == 0)
                goto LABEL_16;
        } else {
            value_4 = 0;
        }
        value_6 = value_4;
        value_4 = value_1 & 0xFFFFFFFFFFFFFFF8LL;
        do {
            *(uint64 *)((char *)dest.m256_f32 + value_6) ^= 0x3636363636363636uLL;
            value_6 += 8LL;
        } while (value_4 != value_6);
        goto LABEL_17;
    }
    value_4 = 0;
    do {
    LABEL_16:
        *((uint8 *)dest.m256_f32 + value_4++) ^= 0x36u;
    LABEL_17:;
    } while (value_1 != value_4);
LABEL_18:
    s = (char *)&dest + value_1;
    value_7 = 1LL << ((value_3 >> 23) & 0xF);
    memset((char *)&dest + value_1, 54, value_7 - value_1);
    (*(void (**)(uint64 *))(value_2 + 16))(buffer_1);
    (*(void (**)(uint64 *, Vec256 *, int64))(buffer_1[0] + 24LL))(buffer_1, &dest, value_7);
    pointer_4 = pointer_6;
    (*(void (**)(uint64 *, uint64 *))(buffer_1[0] + 40LL))(buffer_1, pointer_5);
    value_8 = buffer_1[0];
    value_9 = *(uint32 *)(buffer_1[0] + 8LL);
    memcpy(&dest, pointer_2, value_1);
    if (!value_1)
        goto LABEL_32;
    if (value_1 < 8) {
        value_10 = 0;
        goto LABEL_30;
    }
    if (value_1 < 0x80) {
        value_10 = 0;
        goto LABEL_27;
    }
    wide_11 = *(uint128 *)ymmword_AEA4E0.m256_f32;
    wide_12 = *(uint128 *)&ymmword_AEA4E0.m256_f32[4];
    value_11 = 0;
    value_10 = value_1 & 0xFFFFFFFFFFFFFF80LL;
    do {
        *(uint64 *)&wide_13 = *(uint64 *)&dest.m256_f32[value_11 / 4] ^ 0x5C5C5C5C5C5C5C5CLL;
        *((uint64 *)&wide_13 + 1) = *((uint64 *)&wide_11 + 1) ^ *(uint64 *)&dest.m256_f32[value_11 / 4 + 2];
        *(uint64 *)&wide_14 = *(uint64 *)&dest.m256_f32[value_11 / 4 + 4] ^ 0x5C5C5C5C5C5C5C5CLL;
        *((uint64 *)&wide_14 + 1) = *((uint64 *)&wide_12 + 1) ^ *(uint64 *)&dest.m256_f32[value_11 / 4 + 6];
        *(uint64 *)&wide_15 = *(uint64 *)&vector_1.m256_f32[value_11 / 4] ^ 0x5C5C5C5C5C5C5C5CLL;
        *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_11 + 1) ^ *(uint64 *)&vector_1.m256_f32[value_11 / 4 + 2];
        *(uint64 *)&wide_16 = *(uint64 *)&vector_1.m256_f32[value_11 / 4 + 4] ^ 0x5C5C5C5C5C5C5C5CLL;
        *((uint64 *)&wide_16 + 1) = *((uint64 *)&wide_12 + 1) ^ *(uint64 *)&vector_1.m256_f32[value_11 / 4 + 6];
        *(uint64 *)&wide_17 = *(uint64 *)&vector_2.m256_f32[value_11 / 4] ^ 0x5C5C5C5C5C5C5C5CLL;
        *((uint64 *)&wide_17 + 1) = *((uint64 *)&wide_11 + 1) ^ *(uint64 *)&vector_2.m256_f32[value_11 / 4 + 2];
        *(uint64 *)&wide_18 = *(uint64 *)&vector_2.m256_f32[value_11 / 4 + 4] ^ 0x5C5C5C5C5C5C5C5CLL;
        *((uint64 *)&wide_18 + 1) = *((uint64 *)&wide_12 + 1) ^ *(uint64 *)&vector_2.m256_f32[value_11 / 4 + 6];
        *(uint64 *)&wide_19 = *(uint64 *)buffer_2[value_11 / 0x20].m256_f32 ^ 0x5C5C5C5C5C5C5C5CLL;
        *((uint64 *)&wide_19 + 1) = *((uint64 *)&wide_11 + 1) ^ *(uint64 *)&buffer_2[value_11 / 0x20].m256_f32[2];
        *(uint64 *)&wide_20 = *(uint64 *)&buffer_2[value_11 / 0x20].m256_f32[4] ^ 0x5C5C5C5C5C5C5C5CLL;
        *((uint64 *)&wide_20 + 1) = *((uint64 *)&wide_12 + 1) ^ *(uint64 *)&buffer_2[value_11 / 0x20].m256_f32[6];
        *(uint128 *)&dest.m256_f32[value_11 / 4] = wide_13;
        *(uint128 *)&dest.m256_f32[value_11 / 4 + 4] = wide_14;
        *(uint128 *)&vector_1.m256_f32[value_11 / 4] = wide_15;
        *(uint128 *)&vector_1.m256_f32[value_11 / 4 + 4] = wide_16;
        *(uint128 *)&vector_2.m256_f32[value_11 / 4] = wide_17;
        *(uint128 *)&vector_2.m256_f32[value_11 / 4 + 4] = wide_18;
        *(uint128 *)buffer_2[value_11 / 0x20].m256_f32 = wide_19;
        *(uint128 *)&buffer_2[value_11 / 0x20].m256_f32[4] = wide_20;
        value_11 += 128LL;
    } while (value_10 != value_11);
    if (value_1 == value_10)
        goto LABEL_32;
    if ((value_1 & 0x78) != 0) {
    LABEL_27:
        value_12 = value_10;
        value_10 = value_1 & 0xFFFFFFFFFFFFFFF8LL;
        do {
            *(uint64 *)((char *)dest.m256_f32 + value_12) ^= 0x5C5C5C5C5C5C5C5CuLL;
            value_12 += 8LL;
        } while (value_10 != value_12);
        goto LABEL_31;
    }
    do {
    LABEL_30:
        *((uint8 *)dest.m256_f32 + value_10++) ^= 0x5Cu;
    LABEL_31:;
    } while (value_1 != value_10);
LABEL_32:
    value_13 = 1LL << ((value_9 >> 23) & 0xF);
    memset(s, 92, value_13 - value_1);
    (*(void (**)(uint64 *))(value_8 + 16))(buffer_1);
    (*(void (**)(uint64 *, Vec256 *, int64))(buffer_1[0] + 24LL))(buffer_1, &dest, value_13);
    return (*(int64(**)(uint64 *, uint64 *))(buffer_1[0] + 40LL))(buffer_1, pointer_4 + 9);
}

// Starts an HMAC computation.
uint64 br_hmac_init(void *pointer_1, uint64 arg_1, int64 arg_2) {
    int64 value_1, value_2;
    int128 wide_1, wide_2, wide_3;
    uint64 result, value_3;

    value_1 = *(uint64 *)arg_1;
    value_2 = 1LL << ((*(uint32 *)(*(uint64 *)arg_1 + 8LL) >> 23) & 0xF);
    (*(void (**)(void *))(*(uint64 *)arg_1 + 16LL))(pointer_1);
    (*(void (**)(void *, uint64, int64))(value_1 + 48))(pointer_1, arg_1 + 8, value_2);
    wide_2 = AT(uint128, arg_1, 88);
    wide_1 = AT(uint128, arg_1, 72);
    wide_3 = AT(uint128, arg_1, 120);
    *((uint128 *)pointer_1 + 15) = AT(uint128, arg_1, 104);
    *((uint128 *)pointer_1 + 16) = wide_3;
    *((uint128 *)pointer_1 + 13) = wide_1;
    *((uint128 *)pointer_1 + 14) = wide_2;
    result = (AT(uint32, value_1, 8) >> 8) & 0x7F;
    value_3 = result;
    if (arg_2 < result)
        value_3 = arg_2;
    if (!arg_2)
        value_3 = (AT(uint32, value_1, 8) >> 8) & 0x7F;
    *((uint64 *)pointer_1 + 34) = value_3;
    return result;
}

// Feeds data into an HMAC.
int64 br_hmac_update(int64 arg_1) {
    return (*(int64(**)(int64))(*(uint64 *)arg_1 + 24LL))(arg_1);
}

// Writes the HMAC value.
int64 br_hmac_out(int64 *pointer_1, void *pointer_2) {
    int64 value_1, value_2;
    uint8 buffer_1[208];
    uint8 src[64];
    void *dest;

    value_1 = *pointer_1;
    dest = pointer_2;
    (*(void (**)(int64 *, uint8 *))(value_1 + 32))(pointer_1, src);
    value_2 = 1LL << ((AT(uint32, value_1, 8) >> 23) & 0xF);
    (*(void (**)(uint8 *))(value_1 + 16))(buffer_1);
    (*(void (**)(uint8 *, int64 *, int64))(value_1 + 48))(buffer_1, pointer_1 + 26, value_2);
    (*(void (**)(uint8 *, uint8 *, uint64))(value_1 + 24))(buffer_1, src, (AT(uint32, value_1, 8) >> 8) & 0x7F);
    (*(void (**)(uint8 *, uint8 *))(value_1 + 32))(buffer_1, src);
    memcpy(dest, src, pointer_1[34]);
    return pointer_1[34];
}

// TLS 1.2 PRF with SHA-256.
int64 br_tls12_sha256_prf(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    int64 result;

    memset(pointer_1, 0, arg_1);
    br_tls_phash(pointer_1, arg_1, &online_crypto_data_a3aa18, arg_2, arg_3, arg_4);
    return result;
}

// TLS 1.2 PRF with SHA-384.
int64 br_tls12_sha384_prf(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    int64 result;

    memset(pointer_1, 0, arg_1);
    br_tls_phash(pointer_1, arg_1, &online_crypto_data_a3aac0, arg_2, arg_3, arg_4);
    return result;
}

// Sets up the HMAC random generator.
int64 br_hmac_drbg_init(uint64 *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3) {
    uint64 value_1;

    *pointer_1 = &online_crypto_data_a3ab48;
    value_1 = (AT(uint32, arg_1, 8) >> 8) & 0x7F;
    memset(pointer_1 + 1, 0, value_1);
    memset(pointer_1 + 9, 1, value_1);
    pointer_1[17] = arg_1;
    return br_hmac_drbg_update(pointer_1, arg_2, arg_3);
}

// Mixes seed data into the generator.
int64 br_hmac_drbg_update(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 value_1, value_2, value_3, value_4, value_5, result, value_6, value_7, value_8, value_9, value_10, value_11;
    char value_12;
    uint8 buffer_1[280];
    uint8 buffer_2[136];

    value_1 = AT(uint64, arg_1, 136);
    value_11 = arg_3;
    value_9 = arg_2;
    value_10 = arg_1 + 8;
    value_2 = (AT(uint32, value_1, 8) >> 8) & 0x7F;
    value_7 = value_2;
    br_hmac_key_init(buffer_2, value_1, arg_1 + 8, value_2);
    br_hmac_init(buffer_1, buffer_2, 0);
    br_hmac_update(buffer_1);
    value_12 = 0;
    br_hmac_update(buffer_1);
    br_hmac_update(buffer_1);
    value_3 = value_10;
    br_hmac_out(buffer_1, value_10);
    value_4 = value_3;
    value_5 = value_7;
    value_8 = value_1;
    br_hmac_key_init(buffer_2, value_1, value_4, value_7);
    br_hmac_init(buffer_1, buffer_2, 0);
    br_hmac_update(buffer_1);
    result = br_hmac_out(buffer_1, arg_1 + 72);
    if (value_11) {
        br_hmac_init(buffer_1, buffer_2, 0);
        br_hmac_update(buffer_1);
        value_12 = 1;
        br_hmac_update(buffer_1);
        br_hmac_update(buffer_1);
        value_6 = value_10;
        br_hmac_out(buffer_1, value_10);
        br_hmac_key_init(buffer_2, value_8, value_6, value_5);
        br_hmac_init(buffer_1, buffer_2, 0);
        br_hmac_update(buffer_1);
        return br_hmac_out(buffer_1, arg_1 + 72);
    }
    return result;
}

// Produces random bytes.
int64 br_hmac_drbg_generate(void *pointer_1, int64 arg_1, int64 arg_2) {
    int64 value_1, value_4;
    uint64 value_2, value_3;
    char value_5;
    void *pointer_2;
    char *text_1;
    char *text_2;
    uint8 buffer_1[280];
    uint8 buffer_2[136];
    void *src;
    char *text_3;
    char *text_4;

    value_1 = *((uint64 *)pointer_1 + 17);
    text_4 = (char *)pointer_1;
    text_3 = (char *)pointer_1 + 8;
    value_2 = (AT(uint32, value_1, 8) >> 8) & 0x7F;
    value_4 = value_1;
    br_hmac_key_init(buffer_2, value_1, (char *)pointer_1 + 8, value_2);
    if (arg_2) {
        src = text_4 + 72;
        pointer_2 = text_4 + 72;
        do {
            br_hmac_init(buffer_1, buffer_2, 0);
            br_hmac_update(buffer_1);
            br_hmac_out(buffer_1, pointer_2);
            value_3 = value_2;
            if (arg_2 < value_2)
                value_3 = arg_2;
            memcpy((void *)arg_1, pointer_2, value_3);
            arg_1 += value_3;
            arg_2 -= value_3;
        } while (arg_2);
    }
    br_hmac_init(buffer_1, buffer_2, 0);
    text_1 = text_4 + 72;
    br_hmac_update(buffer_1);
    value_5 = 0;
    br_hmac_update(buffer_1);
    text_2 = text_3;
    br_hmac_out(buffer_1, text_3);
    br_hmac_key_init(buffer_2, value_4, text_2, value_2);
    br_hmac_init(buffer_1, buffer_2, 0);
    br_hmac_update(buffer_1);
    return br_hmac_out(buffer_1, text_1);
}

// Picks the system entropy source.
// clang-format off
void * br_prng_seeder_system(const char **pointer_1)
{
  __int64 _RAX;
  __int64 _RCX;
  void *result;
  char *text;

  _RAX = 0;
  __asm { cpuid }
  if ( !(uint32)_RAX )
    goto LABEL_3;
  _RAX = 1;
  __asm { cpuid }
  if ( (_RCX & 0x40000000) != 0 )
  {
    result = seeder_rdrand;
    if ( !pointer_1 )
      return result;
    text = "rdrand";
  }
  else
  {
LABEL_3:
    result = seeder_urandom;
    if ( !pointer_1 )
      return result;
    text = "urandom";
  }
  *pointer_1 = text;
  return result;
}
// clang-format on

extern _UNKNOWN _CF;

// Seeds from the RDRAND instruction.
// clang-format off
int64  seeder_rdrand(int64 arg_1)
{
  __int64 _ECX;
  uint64 value_1;
  uint8 buffer_1[32];

  value_1 = -4;
  do
  {
    __asm { rdrand  ecx }
    if ( (((uint32)(_ECX - 1) < 0xFFFFFFFE) & _CF) == 0 )
    {
      __asm { rdrand  ecx }
      if ( (((uint32)(_ECX - 1) < 0xFFFFFFFE) & _CF) == 0 )
      {
        __asm { rdrand  ecx }
        if ( (((uint32)(_ECX - 1) < 0xFFFFFFFE) & _CF) == 0 )
        {
          __asm { rdrand  ecx }
          if ( (((uint32)(_ECX - 1) < 0xFFFFFFFE) & _CF) == 0 )
          {
            __asm { rdrand  ecx }
            if ( (((uint32)(_ECX - 1) < 0xFFFFFFFE) & _CF) == 0 )
            {
              __asm { rdrand  ecx }
              if ( (((uint32)(_ECX - 1) < 0xFFFFFFFE) & _CF) == 0 )
              {
                __asm { rdrand  ecx }
                if ( (((uint32)(_ECX - 1) < 0xFFFFFFFE) & _CF) == 0 )
                {
                  __asm { rdrand  ecx }
                  if ( (((uint32)(_ECX - 1) < 0xFFFFFFFE) & _CF) == 0 )
                  {
                    __asm { rdrand  ecx }
                    if ( (((uint32)(_ECX - 1) < 0xFFFFFFFE) & _CF) == 0 )
                    {
                      __asm { rdrand  ecx }
                      if ( !_CF || (uint32)(_ECX - 1) > 0xFFFFFFFD )
                        return seeder_urandom(arg_1);
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    *(uint32 *)&buffer_1[value_1 + 4] = _ECX;
    value_1 += 4LL;
  }
  while ( value_1 < 0x1C );
  (*(void ( **)(int64, uint8 *, int64))(*(uint64 *)arg_1 + 24LL))(arg_1, buffer_1, 32);
  return 1;
}
// clang-format on

// Seeds from /dev/urandom.
int64 seeder_urandom(int64 arg_1) {
    uint32 value_1;
    int value_2, value_3;
    uint64 value_4;
    int64 value_5;
    uint8 buf[80];

    value_1 = 0;
    value_2 = open("/dev/urandom", 0);
    if (value_2 >= 0) {
        value_3 = value_2;
        value_4 = 0;
        do {
            value_5 = read(value_3, &buf[value_4], 32 - value_4);
            if (value_5 >= 0) {
                value_4 += value_5;
            } else if (*__error() != 4) {
                close(value_3);
                return 0;
            }
        } while (value_4 < 0x20);
        close(value_3);
        value_1 = 0;
        if (value_4 == 32) {
            (*(void (**)(int64, uint8 *, int64))(*(uint64 *)arg_1 + 24LL))(arg_1, buf, 32);
            return 1;
        }
    }
    return value_1;
}

// Selects the AES CBC implementations.
void *br_ssl_engine_set_default_aes_cbc(uint64 *pointer_1) {
    void *vtable;
    void *result;

    pointer_1[441] = &online_crypto_data_a3ad98;
    pointer_1[442] = &online_crypto_data_a3adb8;
    vtable = br_aes_x86ni_cbcenc_get_vtable(pointer_1);
    result = br_aes_x86ni_cbcdec_get_vtable();
    if (result == 0 || vtable == 0) {
        vtable = &online_crypto_data_a3aeb8;
        result = &online_crypto_data_a3ae98;
    }
    pointer_1[432] = vtable;
    pointer_1[433] = result;
    return result;
}

// Selects the AES CCM implementations.
void *br_ssl_engine_set_default_aes_ccm(uint64 *pointer_1) {
    void *result;

    pointer_1[447] = &online_crypto_data_a3add8;
    pointer_1[448] = &online_crypto_data_a3adf8;
    result = br_aes_x86ni_ctrcbc_get_vtable(pointer_1);
    if (!result)
        result = &online_crypto_data_a3aef8;
    pointer_1[435] = result;
    return result;
}

// Selects the AES GCM implementations.
void *br_ssl_engine_set_default_aes_gcm(uint64 *pointer_1) {
    void *vtable;
    int64 (*result)();

    pointer_1[443] = &online_crypto_data_a3ae58;
    pointer_1[444] = &online_crypto_data_a3ae78;
    vtable = br_aes_x86ni_ctr_get_vtable(pointer_1);
    if (!vtable)
        vtable = &online_crypto_data_a3aed8;
    pointer_1[434] = vtable;
    result = br_ghash_pclmul_get();
    if (!result)
        result = br_ghash_ctmul64;
    pointer_1[438] = result;
    return result;
}

// Returns the carry-less multiply GHASH if supported.
// clang-format off
void *br_ghash_pclmul_get()
{
  __int64 _RAX;
  __int64 _RCX;
  _RAX = 0;
  __asm { cpuid }
  if ( !(uint32)_RAX )
    return 0;
  _RAX = 1;
  __asm { cpuid }
  if ( (_RCX & 2) != 0 )
    return br_ghash_pclmul;
  else
    return 0;
}
// clang-format on

// GHASH using carry-less multiply.
#ifdef TO_READ // Not accepted by the compiler yet; the ELF has it from exact/loader/online_crypto.s.
int64 br_ghash_pclmul(Vec128 *pointer_1, Vec128 *pointer_2, Vec128 *pointer_3, uint64 arg_1) {
    uint64 value_1, value_2;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec128 vector_15, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23, vector_24, vector_25,
        vector_26, vector_27, vector_28;
    Vec128 vector_29, vector_30, vector_31, vector_32, vector_33, vector_34, vector_35, vector_36, vector_37, vector_38, vector_39,
        vector_40, vector_41, vector_42;
    Vec128 vector_43, vector_44, vector_45, vector_46, vector_47, vector_48;
    int64 result, value_3;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_11, wide_12;
    uint128 wide_10;
    Vec128 *pointer_4;
    int8 *pointer_5;
    uint8 dest[64];

    pointer_4 = pointer_3;
    value_1 = arg_1 & 0x3F;
    value_2 = arg_1 >> 6;
    pointer_5 = &pointer_3->m128i_i8[arg_1 & 0xFFFFFFFFFFFFFFC0LL];
    if ((arg_1 & 0xF) != 0) {
        *(uint64 *)&wide_11 = pointer_1;
        *(uint64 *)&wide_12 = pointer_2;
        memcpy(dest, pointer_5, value_1);
        memset(&dest[value_1], 0, (((uint32)value_1 + 15) & 0xFFFFFFF0) - value_1);
        pointer_2 = (Vec128 *)wide_12;
        pointer_1 = (Vec128 *)wide_11;
        pointer_5 = dest;
    }
    vector_1 = *pointer_2;
    result = 0x7FFFFFFFFFFFFFFFLL;
    vector_2 = v_pshufb(*pointer_1, (Vec128)block_ab8d60);
    _XMM0 = v_pshufb(vector_1, (Vec128)block_ab8d60);
    wide_1 = *(uint128 *)&PUT_DOWN(v_pshufd(_XMM0, 14)) ^ *(uint128 *)&_XMM0;
    _XMM1 = wide_1;
    if (value_2) {
        _XMM3 = _XMM0;
        __asm { pclmulqdq xmm3, xmm0, 11h }
        vector_3 = v_pshufd(_XMM3, 14);
        _XMM4 = _XMM0;
        __asm { pclmulqdq xmm4, xmm0, 0 }
        vector_4 = v_pshufd(_XMM4, 14);
        vector_5 = v_paddq(_XMM4, _XMM4);
        vector_6 = v_psrlq(_XMM4, 63);
        vector_7 = (Vec128)(*(uint128 *)&vector_6 | *(uint128 *)&PUT_DOWN(v_paddq(vector_4, vector_4)));
        wide_2 =
            block_ab5910 & *(uint128 *)&_XMM4 ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_5, 7)) ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_5, 2));
        vector_8 = (Vec128)(*(uint128 *)&PUT_DOWN(v_psllq(_XMM4, 63)) ^ *(uint128 *)&PUT_DOWN(v_psllq(_XMM4, 58)) ^ *(uint128 *)&vector_7);
        vector_9 = (Vec128)(*(uint128 *)&PUT_DOWN(v_psrlq(vector_8, 2)) ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_8, 1)) ^
                            *(uint128 *)&PUT_DOWN(v_psrlq(vector_8, 7)) ^
                            (*(uint128 *)&PUT_DOWN(v_psrlq(_XMM3, 63)) | *(uint128 *)&PUT_DOWN(v_paddq(vector_3, vector_3))) ^
                            *(uint128 *)&vector_8);
        wide_3 = wide_2 ^ (*(uint128 *)&PUT_DOWN(v_psrlq(vector_4, 63)) | *(uint128 *)&PUT_DOWN(v_paddq(_XMM3, _XMM3))) ^
                 *(uint128 *)&PUT_DOWN(v_psllq(vector_6, 63));
        _XMM7 = wide_1;
        vector_10 = (Vec128)(*(uint128 *)&vector_5 ^ wide_3 ^ *(uint128 *)&PUT_DOWN(v_psllq(vector_7, 57)) ^
                             *(uint128 *)&PUT_DOWN(v_psllq(vector_7, 62)));
        _XMM9 = *(uint128 *)&vector_9 ^ *(uint128 *)&vector_10;
        _XMM3 = v_punpcklqdq(vector_10, vector_9);
        _XMM4 = _XMM0;
        __asm { pclmulqdq xmm4, xmm3, 11h }
        _XMM6 = _XMM0;
        __asm
            {
      pclmulqdq xmm6, xmm3, 0
      pclmulqdq xmm7, xmm9, 0
            }
        vector_11 = v_paddq(_XMM6, _XMM6);
        wide_11 = _XMM9;
        vector_12 = v_pshufd(_XMM4, 14);
        vector_13 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(*(uint128 *)&_XMM4 ^ _XMM7 ^ *(uint128 *)&_XMM6), 14)) ^ *(uint128 *)&_XMM4);
        vector_14 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(_XMM6, 14)) ^ *(uint128 *)&_XMM4 ^ _XMM7 ^ *(uint128 *)&_XMM6);
        vector_15 = v_psrlq(_XMM6, 63);
        vector_16 = (Vec128)(*(uint128 *)&vector_15 | *(uint128 *)&PUT_DOWN(v_paddq(vector_14, vector_14)));
        vector_17 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_psllq(_XMM6, 63)) ^ *(uint128 *)&PUT_DOWN(v_psllq(_XMM6, 58)) ^ *(uint128 *)&vector_16);
        vector_18 = (Vec128)(*(uint128 *)&PUT_DOWN(v_psrlq(vector_17, 7)) ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_17, 2)) ^
                             *(uint128 *)&PUT_DOWN(v_psrlq(vector_17, 1)) ^
                             (*(uint128 *)&PUT_DOWN(v_paddq(vector_12, vector_12)) | *(uint128 *)&PUT_DOWN(v_psrlq(vector_13, 63))) ^
                             *(uint128 *)&vector_17);
        wide_4 = block_ab5910 & *(uint128 *)&_XMM6 ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_11, 7)) ^
                 *(uint128 *)&PUT_DOWN(v_psrlq(vector_11, 2)) ^ *(uint128 *)&PUT_DOWN(v_psllq(vector_16, 57)) ^
                 *(uint128 *)&PUT_DOWN(v_psllq(vector_16, 62)) ^ *(uint128 *)&PUT_DOWN(v_psllq(vector_15, 63)) ^ *(uint128 *)&vector_11 ^
                 (*(uint128 *)&PUT_DOWN(v_psrlq(vector_14, 63)) | *(uint128 *)&PUT_DOWN(v_paddq(vector_13, vector_13)));
        _XMM6 = v_punpcklqdq((Vec128)wide_4, vector_18);
        wide_5 = *(uint128 *)&vector_18 ^ wide_4;
        _XMM9 = _XMM3;
        wide_12 = wide_5;
        _XMM4 = _XMM3;
        __asm
            {
      pclmulqdq xmm4, xmm3, 11h
      pclmulqdq xmm9, xmm3, 0
            }
        vector_19 = v_pshufd(_XMM4, 14);
        vector_20 = v_paddq(_XMM9, _XMM9);
        vector_21 = v_pshufd(_XMM9, 14);
        wide_6 = *(uint128 *)&PUT_DOWN(v_psrlq(vector_21, 63)) | *(uint128 *)&PUT_DOWN(v_paddq(_XMM4, _XMM4));
        vector_22 = v_psrlq(_XMM9, 63);
        wide_7 =
            *(uint128 *)&_XMM9 & block_ab5910 ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_20, 7)) ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_20, 2));
        vector_23 = (Vec128)(*(uint128 *)&PUT_DOWN(v_paddq(vector_21, vector_21)) | *(uint128 *)&vector_22);
        vector_24 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_psllq(_XMM9, 63)) ^ *(uint128 *)&PUT_DOWN(v_psllq(_XMM9, 58)) ^ *(uint128 *)&vector_23);
        vector_25 = (Vec128)((*(uint128 *)&PUT_DOWN(v_paddq(vector_19, vector_19)) | *(uint128 *)&PUT_DOWN(v_psrlq(_XMM4, 63))) ^
                             *(uint128 *)&PUT_DOWN(v_psrlq(vector_24, 7)) ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_24, 2)) ^
                             *(uint128 *)&PUT_DOWN(v_psrlq(vector_24, 1)) ^ *(uint128 *)&vector_24);
        vector_26 =
            (Vec128)(*(uint128 *)&vector_20 ^ *(uint128 *)&PUT_DOWN(v_psllq(vector_23, 57)) ^
                     *(uint128 *)&PUT_DOWN(v_psllq(vector_23, 62)) ^ wide_7 ^ *(uint128 *)&PUT_DOWN(v_psllq(vector_22, 63)) ^ wide_6);
        _XMM8 = v_punpcklqdq(vector_26, vector_25);
        _XMM9 = *(uint128 *)&vector_25 ^ *(uint128 *)&vector_26;
        do {
            vector_27 = *pointer_4;
            vector_28 = pointer_4[1];
            vector_29 = pointer_4[2];
            vector_30 = pointer_4[3];
            pointer_4 += 4;
            _XMM13 = v_pshufb(vector_28, (Vec128)block_ab8d60);
            _XMM7 = v_pshufb(vector_29, (Vec128)block_ab8d60);
            _XMM11 = v_pshufb(vector_30, (Vec128)block_ab8d60);
            _XMM12 = (Vec128)(*(uint128 *)&vector_2 ^ *(uint128 *)&PUT_DOWN(v_pshufb(vector_27, (Vec128)block_ab8d60)));
            _XMM15 = _XMM13;
            _XMM14 = _XMM7;
            _XMM5 = *(uint128 *)&_XMM13 ^ *(uint128 *)&PUT_DOWN(v_pshufd(_XMM13, 14));
            _XMM10 = *(uint128 *)&PUT_DOWN(v_pshufd(_XMM7, 14)) ^ *(uint128 *)&_XMM7;
            _XMM4 = _XMM12;
            __asm
                {
        pclmulqdq xmm4, xmm8, 11h
        pclmulqdq xmm15, xmm6, 11h
        pclmulqdq xmm14, xmm3, 11h
                }
            wide_8 = _XMM15 ^ _XMM14;
            _XMM14 = _XMM11;
            __asm { pclmulqdq xmm14, xmm0, 11h }
            _XMM15 = *(uint128 *)&PUT_DOWN(v_pshufd(_XMM11, 14)) ^ *(uint128 *)&_XMM11;
            vector_31 = (Vec128)(_XMM14 ^ wide_8 ^ _XMM4);
            _XMM14 = *(uint128 *)&_XMM12 ^ *(uint128 *)&PUT_DOWN(v_pshufd(_XMM12, 14));
            __asm
                {
        pclmulqdq xmm12, xmm8, 0
        pclmulqdq xmm13, xmm6, 0
        pclmulqdq xmm7, xmm3, 0
                }
            __asm {pclmulqdq xmm11, xmm0, 0 pclmulqdq xmm14, xmm9, 0} vector_32 = (Vec128)(_XMM11 ^ _XMM12 ^ _XMM13 ^ _XMM7);
            _XMM7 = wide_12;
            __asm { pclmulqdq xmm5, xmm7, 0 }
            _XMM7 = wide_11;
            __asm { pclmulqdq xmm10, xmm7, 0 }
            __asm {pclmulqdq xmm15, xmm1, 0} --value_2;
            vector_33 = v_paddq(vector_32, vector_32);
            wide_9 = _XMM14 ^ _XMM10 ^ _XMM5 ^ _XMM15 ^ *(uint128 *)&vector_31;
            vector_34 = v_pshufd(vector_31, 238);
            wide_10 = *(uint128 *)&vector_32 & 0x7FFFFFFFFFFFFFFFLL ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_33, 7)) ^
                      *(uint128 *)&PUT_DOWN(v_psrlq(vector_33, 2));
            vector_35 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(*(uint128 *)&vector_32 ^ wide_9), 14)) ^ *(uint128 *)&vector_31);
            vector_36 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_32, 14)) ^ *(uint128 *)&vector_32 ^ wide_9);
            vector_37 = v_psrlq(vector_32, 63);
            vector_38 = (Vec128)(*(uint128 *)&vector_37 | *(uint128 *)&PUT_DOWN(v_paddq(vector_36, vector_36)));
            vector_39 = (Vec128)(*(uint128 *)&PUT_DOWN(v_psllq(vector_32, 63)) ^ *(uint128 *)&PUT_DOWN(v_psllq(vector_32, 58)) ^
                                 *(uint128 *)&vector_38);
            vector_2 = v_punpcklqdq(
                (Vec128)(*(uint128 *)&PUT_DOWN(v_psllq(vector_38, 62)) ^ *(uint128 *)&PUT_DOWN(v_psllq(vector_37, 63)) ^ wide_10 ^
                         *(uint128 *)&PUT_DOWN(v_psllq(vector_38, 57)) ^ *(uint128 *)&vector_33 ^
                         (*(uint128 *)&PUT_DOWN(v_psrlq(vector_36, 63)) | *(uint128 *)&PUT_DOWN(v_paddq(vector_35, vector_35)))),
                (Vec128)(*(uint128 *)&vector_39 ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_39, 7)) ^
                         *(uint128 *)&PUT_DOWN(v_psrlq(vector_39, 2)) ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_39, 1)) ^
                         (*(uint128 *)&PUT_DOWN(v_psrlq(vector_35, 63)) | *(uint128 *)&PUT_DOWN(v_paddq(vector_34, vector_34)))));
        } while (value_2);
    }
    if ((uint32)(value_1 + 15) >> 4) {
        value_3 = 0;
        do {
            vector_40 = *(Vec128 *)&pointer_5[value_3];
            value_3 += 16;
            _XMM4 = (Vec128)(*(uint128 *)&vector_2 ^ *(uint128 *)&PUT_DOWN(v_pshufb(vector_40, (Vec128)block_ab8d60)));
            _XMM6 = _XMM4;
            __asm { pclmulqdq xmm6, xmm0, 11h }
            _XMM5 = *(uint128 *)&_XMM4 ^ *(uint128 *)&PUT_DOWN(v_pshufd(_XMM4, 14));
            __asm { pclmulqdq xmm4, xmm0, 0 }
            __asm {pclmulqdq xmm5, xmm1, 0} vector_41 = v_psrlq(_XMM4, 63);
            vector_42 = (Vec128)(*(uint128 *)&_XMM6 ^ *(uint128 *)&_XMM4 ^ _XMM5);
            vector_43 = (Vec128)v_shufpd(_XMM6, _XMM6, 3);
            vector_44 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(_XMM4, 14)) ^ *(uint128 *)&vector_42);
            vector_45 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_42, 14)) ^ *(uint128 *)&_XMM6);
            vector_46 = (Vec128)(*(uint128 *)&vector_41 | *(uint128 *)&PUT_DOWN(v_paddq(vector_44, vector_44)));
            vector_47 = v_paddq(_XMM4, _XMM4);
            vector_48 =
                (Vec128)(*(uint128 *)&PUT_DOWN(v_psllq(_XMM4, 63)) ^ *(uint128 *)&PUT_DOWN(v_psllq(_XMM4, 58)) ^ *(uint128 *)&vector_46);
            vector_2 = v_punpcklqdq(
                (Vec128)(*(uint128 *)&_XMM4 & 0x7FFFFFFFFFFFFFFFLL ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_47, 7)) ^
                         *(uint128 *)&PUT_DOWN(v_psrlq(vector_47, 2)) ^ *(uint128 *)&PUT_DOWN(v_psllq(vector_46, 57)) ^
                         *(uint128 *)&PUT_DOWN(v_psllq(vector_46, 62)) ^ *(uint128 *)&PUT_DOWN(v_psllq(vector_41, 63)) ^
                         *(uint128 *)&vector_47 ^
                         (*(uint128 *)&PUT_DOWN(v_psrlq(vector_44, 63)) | *(uint128 *)&PUT_DOWN(v_paddq(vector_45, vector_45)))),
                (Vec128)(*(uint128 *)&PUT_DOWN(v_psrlq(vector_48, 7)) ^ *(uint128 *)&PUT_DOWN(v_psrlq(vector_48, 2)) ^
                         *(uint128 *)&PUT_DOWN(v_psrlq(vector_48, 1)) ^
                         (*(uint128 *)&PUT_DOWN(v_psrlq(vector_45, 63)) | *(uint128 *)&PUT_DOWN(v_paddq(vector_43, vector_43))) ^
                         *(uint128 *)&vector_48));
        } while (16 * ((uint32)(value_1 + 15) >> 4) != value_3);
    }
    *pointer_1 = v_pshufb(vector_2, (Vec128)block_ab8d60);
    return result;
}
#endif

extern Vec256 ymmword_AEB8C0;
extern Vec256 ymmword_AE8E00;
extern Vec256 ymmword_AECC00;
extern Vec256 ymmword_AEB580;

// Portable constant time GHASH.
int64 br_ghash_ctmul64(Vec128 *pointer_1, Vec128 *pointer_2, Vec128 *pointer_3, uint64 arg_1) {
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_29, wide_30, wide_31, wide_32, wide_33, wide_34, wide_35, wide_36, wide_37, wide_38, wide_39, wide_40, wide_41, wide_42;
    int128 wide_43, wide_44, wide_45, wide_46, wide_47, wide_48, wide_49, wide_50, wide_52, wide_53, wide_54, wide_55, wide_56, wide_57;
    int128 wide_58, wide_60, wide_61, wide_62, wide_63, wide_64, wide_65, wide_67, wide_68, wide_69, wide_70, wide_71, wide_72;
    Vec128 vector_1, vector_3, vector_4, vector_5, vector_6, vector_9, vector_25, vector_26, vector_27, vector_28, vector_29, vector_30,
        vector_74;
    Vec256 vector_2, vector_7, vector_8, vector_10, vector_11, vector_12, vector_13, vector_14, vector_15, vector_16, vector_17, vector_20,
        vector_23, vector_31;
    Vec256 vector_32, vector_33, vector_34, vector_35, vector_36, vector_37, vector_38, vector_39, vector_40, vector_41, vector_42,
        vector_43, vector_44, vector_45;
    Vec256 vector_46, vector_47, vector_48, vector_49, vector_50, vector_51, vector_52, vector_53, vector_54, vector_55, vector_56,
        vector_57, vector_58, vector_59;
    Vec256 vector_60, vector_61, vector_62, vector_63, vector_64, vector_65, vector_66, vector_67, vector_68, vector_69, vector_70,
        vector_71, vector_72, vector_73;
    Vec256 vector_18, vector_19, vector_21, vector_22, vector_24, vector_75, vector_76, vector_77, vector_78, vector_79, vector_80,
        vector_81, vector_82, vector_83;
    Vec256 vector_84, vector_85, vector_86, vector_87, vector_88, vector_89, vector_90, vector_91, vector_92, vector_93, vector_94,
        vector_95, vector_96, vector_97;
    Vec256 vector_98;
    int64 value_1, value_6, value_16, value_19, value_22, result;
    uint64 value_2, value_3, value_4, value_5, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14, value_15,
        value_17;
    uint64 value_18, value_20, value_21, n;
    uint128 wide_51, wide_59, wide_66;
    Vec128 *pointer_4;
    Vec128 *pointer_5;
    uint8 dest[16];

    n = arg_1;
    wide_2 = *(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab93a0), (Vec128)online_crypto_block_ab5f90)) |
             *(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab6990), (Vec128)online_crypto_block_ab7100)) |
             *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab89c0)) |
             *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab8fd0)) |
             *(uint128 *)&PUT_DOWN(v_psllq((Vec128)(*(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab6980),
                                                                                   (Vec128)online_crypto_block_ab5f90)) |
                                                    *(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab7d30),
                                                                                   (Vec128)online_crypto_block_ab7100)) |
                                                    *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab76e0)) |
                                                    *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab6c30))),
                                           32));
    wide_1 = wide_2;
    if (arg_1) {
        wide_3 = block_ab5ba0;
        pointer_5 = pointer_1;
        vector_1 = v_psllq((Vec128)(*(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(*pointer_2, (Vec128)online_crypto_block_ab6980),
                                                                   (Vec128)online_crypto_block_ab5f90)) |
                                    *(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(*pointer_2, (Vec128)online_crypto_block_ab7d30),
                                                                   (Vec128)online_crypto_block_ab7100)) |
                                    *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_2, (Vec128)online_crypto_block_ab76e0)) |
                                    *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_2, (Vec128)online_crypto_block_ab6c30))),
                           32);
        wide_4 =
            *(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(*pointer_2, (Vec128)online_crypto_block_ab93a0), (Vec128)online_crypto_block_ab5f90)) |
            *(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(*pointer_2, (Vec128)online_crypto_block_ab6990), (Vec128)online_crypto_block_ab7100)) |
            *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_2, (Vec128)online_crypto_block_ab89c0)) |
            *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_2, (Vec128)online_crypto_block_ab8fd0));
        *(uint128 *)vector_2.m256i_i8 = wide_4 | *(uint128 *)&vector_1;
        vector_2.m256i_i64[2] = 0;
        vector_2.m256i_i64[3] = 0;
        vector_3 = v_pshufb((Vec128)(wide_4 | *(uint128 *)&vector_1), (Vec128)block_ab5b90);
        vector_4 = v_pshufd((Vec128)(wide_4 | *(uint128 *)&vector_1), 238);
        *(uint64 *)&wide_5 = (wide_4 | vector_1.m128i_i64[0]) ^ vector_4.m128i_i64[0];
        *((uint64 *)&wide_5 + 1) = wide_5;
        vector_5 = v_pshufb((Vec128)block_ab89b0, (Vec128)(block_ab5ba0 & *(uint128 *)&vector_3));
        vector_6 = v_pshufb((Vec128)block_ab7360, (Vec128)(block_ab5ba0 & *(uint128 *)&PUT_DOWN(v_psrlw(vector_3, 4))));
        *(uint128 *)vector_7.m256i_i8 = *(uint128 *)&vector_5 | *(uint128 *)&vector_6;
        vector_7.m256i_i64[2] = 0;
        vector_7.m256i_i64[3] = 0;
        wide_6 = *(uint128 *)ymmword_AEB8C0.m256_f32;
        wide_7 = *(uint128 *)&ymmword_AEB8C0.m256_f32[4];
        *(uint128 *)vector_8.m256i_i8 = *(uint128 *)&vector_4 & online_crypto_block_ab83c0;
        vector_8.m256i_i64[2] = 0;
        vector_8.m256i_i64[3] = 0;
        vector_9 = v_pshufd((Vec128)(*(uint128 *)&vector_5 | *(uint128 *)&vector_6), 238);
        *(uint128 *)vector_10.m256i_i8 = *(uint128 *)&vector_4 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)&vector_10.m256i_u64[2] = *(uint128 *)&vector_4 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)vector_11.m256i_i8 = wide_5 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)&vector_11.m256i_u64[2] = wide_5 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)vector_12.m256i_i8 = *(uint128 *)&vector_4 & online_crypto_block_ab83c0;
        *(uint128 *)&vector_12.m256i_u64[2] = *(uint128 *)&vector_4 & online_crypto_block_ab83c0;
        *(uint128 *)vector_13.m256i_i8 = wide_5 & online_crypto_block_ab83c0;
        vector_13.m256i_i64[2] = 0;
        vector_13.m256i_i64[3] = 0;
        *(uint128 *)vector_98.m256_f32 = *(uint128 *)&vector_4 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)&vector_98.m256_f32[4] = *(uint128 *)&vector_4 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)vector_97.m256_f32 = wide_5 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)&vector_97.m256_f32[4] = wide_5 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        vector_96 = (Vec256)v256_pblendd(v256_pshufd(vector_10, 78), vector_12, 60);
        *(uint128 *)vector_12.m256i_i8 = wide_5 & online_crypto_block_ab83c0;
        *(uint128 *)&vector_12.m256i_u64[2] = wide_5 & online_crypto_block_ab83c0;
        vector_95 = (Vec256)v256_pblendd(v256_pshufd(vector_11, 78), vector_12, 60);
        *(uint128 *)vector_11.m256i_i8 = *(uint128 *)&vector_9 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)&vector_11.m256i_u64[2] = *(uint128 *)&vector_9 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)vector_12.m256i_i8 = *(uint128 *)&vector_9 & online_crypto_block_ab83c0;
        vector_12.m256i_i64[2] = 0;
        vector_12.m256i_i64[3] = 0;
        *(uint128 *)vector_10.m256i_i8 = *(uint128 *)&vector_9 & online_crypto_block_ab83c0;
        *(uint128 *)&vector_10.m256i_u64[2] = *(uint128 *)&vector_9 & online_crypto_block_ab83c0;
        *(uint128 *)vector_94.m256_f32 = *(uint128 *)&vector_9 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)&vector_94.m256_f32[4] = *(uint128 *)&vector_9 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        vector_93 = (Vec256)v256_pblendd(v256_pshufd(vector_11, 78), vector_10, 60);
        vector_10.m256i_i64[0] = vector_5.m128i_i64[0] | vector_6.m128i_i64[0];
        vector_10.m256i_i64[1] = vector_5.m128i_i64[0] | vector_6.m128i_i64[0];
        vector_14 = v256_permq(vector_7, 85);
        *(uint128 *)vector_15.m256i_i8 = *(uint128 *)vector_10.m256i_i8 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)&vector_15.m256i_u64[2] = *(uint128 *)vector_10.m256i_i8 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)vector_11.m256i_i8 = *(uint128 *)vector_10.m256i_i8 & online_crypto_block_ab83c0;
        vector_11.m256i_i64[2] = 0;
        vector_11.m256i_i64[3] = 0;
        *(uint128 *)vector_16.m256i_i8 = *(uint128 *)vector_10.m256i_i8 & online_crypto_block_ab83c0;
        *(uint128 *)&vector_16.m256i_u64[2] = *(uint128 *)vector_10.m256i_i8 & online_crypto_block_ab83c0;
        vector_17 = v256_permq(vector_11, 80);
        *(uint128 *)vector_92.m256_f32 = *(uint128 *)vector_10.m256i_i8 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)&vector_92.m256_f32[4] = *(uint128 *)vector_10.m256i_i8 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        vector_18 = (Vec256)v256_pblendd(v256_pshufd(vector_15, 78), vector_16, 60);
        vector_19 = online_crypto_block_aec120;
        vector_75 = (Vec256)vector_17;
        vector_91 = vector_18;
        vector_20 = v256_permq(vector_2, 85);
        *(uint64 *)&wide_8 = vector_14.m256i_i64[0] & 0x4444444444444444LL;
        *((uint64 *)&wide_8 + 1) = *(uint64 *)&vector_19.m256_f32[2] & vector_14.m256i_i64[1];
        *(uint64 *)&wide_9 = vector_14.m256i_i64[2] & 0x2222222222222222LL;
        *((uint64 *)&wide_9 + 1) = *(uint64 *)&vector_19.m256_f32[6] & vector_14.m256i_i64[3];
        *(uint64 *)&wide_10 = wide_5 & 0x4444444444444444LL;
        *((uint64 *)&wide_10 + 1) = *(uint64 *)&vector_19.m256_f32[2] & wide_5;
        *(uint64 *)&wide_11 = wide_5 & 0x2222222222222222LL;
        *((uint64 *)&wide_11 + 1) = *(uint64 *)&vector_19.m256_f32[6] & wide_5;
        *(uint64 *)&wide_12 = vector_20.m256i_i64[0] & 0x4444444444444444LL;
        *((uint64 *)&wide_12 + 1) = vector_20.m256i_i64[1] & *(uint64 *)&vector_19.m256_f32[2];
        *(uint64 *)&wide_13 = vector_20.m256i_i64[2] & 0x2222222222222222LL;
        *((uint64 *)&wide_13 + 1) = vector_20.m256i_i64[3] & *(uint64 *)&vector_19.m256_f32[6];
        *(uint128 *)vector_21.m256_f32 = wide_12;
        *(uint128 *)&vector_21.m256_f32[4] = wide_13;
        *(uint128 *)vector_88.m256_f32 = wide_8;
        *(uint128 *)&vector_88.m256_f32[4] = wide_9;
        vector_14.m256i_i64[0] = (vector_5.m128i_i64[0] | vector_6.m128i_i64[0]) ^ vector_9.m128i_i64[0];
        vector_14.m256i_i64[1] = vector_14.m256i_i64[0];
        *(uint128 *)vector_90.m256_f32 = wide_10;
        *(uint128 *)&vector_90.m256_f32[4] = wide_11;
        *(uint64 *)&wide_14 = (vector_5.m128i_i64[0] | vector_6.m128i_i64[0]) & 0x4444444444444444LL;
        *((uint64 *)&wide_14 + 1) = (vector_5.m128i_i64[0] | vector_6.m128i_i64[0]) & *(uint64 *)&vector_19.m256_f32[2];
        *(uint64 *)&wide_15 = (vector_5.m128i_i64[0] | vector_6.m128i_i64[0]) & 0x2222222222222222LL;
        *((uint64 *)&wide_15 + 1) = (vector_5.m128i_i64[0] | vector_6.m128i_i64[0]) & *(uint64 *)&vector_19.m256_f32[6];
        *(uint128 *)vector_77.m256_f32 = wide_12;
        *(uint128 *)&vector_77.m256_f32[4] = wide_13;
        *(uint128 *)vector_89.m256_f32 = wide_14;
        *(uint128 *)&vector_89.m256_f32[4] = wide_15;
        *(uint64 *)&wide_16 = vector_14.m256i_i64[0] & 0x4444444444444444LL;
        *((uint64 *)&wide_16 + 1) = *(uint64 *)&vector_19.m256_f32[2] & vector_14.m256i_i64[0];
        *(uint64 *)&wide_17 = vector_14.m256i_i64[0] & 0x2222222222222222LL;
        *((uint64 *)&wide_17 + 1) = *(uint64 *)&vector_19.m256_f32[6] & vector_14.m256i_i64[0];
        *(uint128 *)vector_22.m256_f32 = wide_16;
        *(uint128 *)&vector_22.m256_f32[4] = wide_17;
        vector_23.m256i_i64[2] = 0;
        vector_23.m256i_i64[3] = 0;
        *(uint64 *)&wide_18 = vector_2.m256i_i64[0] & 0x8888888888888888LL;
        *((uint64 *)&wide_18 + 1) = vector_2.m256i_i64[0] & *((uint64 *)&wide_6 + 1);
        *(uint64 *)&wide_19 = vector_2.m256i_i64[0] & 0x1111111111111111LL;
        *((uint64 *)&wide_19 + 1) = vector_2.m256i_i64[0] & *((uint64 *)&wide_7 + 1);
        *(uint128 *)vector_85.m256_f32 = wide_18;
        *(uint128 *)&vector_85.m256_f32[4] = wide_19;
        *(uint64 *)&wide_20 = vector_2.m256i_i64[0] & 0x4444444444444444LL;
        *((uint64 *)&wide_20 + 1) = vector_2.m256i_i64[0] & 0x4444444444444444LL;
        *(uint64 *)&wide_21 = vector_2.m256i_i64[0] & 0x2222222222222222LL;
        *((uint64 *)&wide_21 + 1) = vector_2.m256i_i64[0] & 0x1111111111111111LL;
        *(uint128 *)vector_24.m256_f32 = *(uint128 *)vector_14.m256i_i8 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)&vector_24.m256_f32[4] = *(uint128 *)vector_14.m256i_i8 & *(uint128 *)ymmword_AEB8C0.m256_f32;
        *(uint128 *)vector_14.m256i_i8 &= online_crypto_block_ab83c0;
        *(uint128 *)vector_23.m256i_i8 = *(uint128 *)vector_14.m256i_i8;
        *(uint128 *)&vector_14.m256i_u64[2] = *(uint128 *)vector_14.m256i_i8;
        *(uint128 *)vector_76.m256_f32 = wide_16;
        *(uint128 *)&vector_76.m256_f32[4] = wide_17;
        vector_87 = vector_24;
        vector_86 = (Vec256)v256_pblendd(v256_pshufd((Vec256)vector_24, 78), vector_14, 60);
        vector_81 = (Vec256)v256_permq(vector_8, 80);
        vector_79 = (Vec256)v256_permq(vector_12, 80);
        *(uint128 *)vector_84.m256_f32 = wide_20;
        *(uint128 *)&vector_84.m256_f32[4] = wide_21;
        *(uint64 *)&wide_22 = vector_2.m256i_i64[0] & 0x2222222222222222LL;
        *((uint64 *)&wide_22 + 1) = vector_2.m256i_i64[0] & 0x8888888888888888LL;
        *(uint64 *)&wide_23 = vector_2.m256i_i64[0] & 0x4444444444444444LL;
        *((uint64 *)&wide_23 + 1) = vector_2.m256i_i64[0] & 0x2222222222222222LL;
        *(uint64 *)&wide_24 = vector_2.m256i_i64[0] & 0x1111111111111111LL;
        *((uint64 *)&wide_24 + 1) = vector_2.m256i_i64[0] & 0x1111111111111111LL;
        *(uint64 *)&wide_25 = vector_2.m256i_i64[0] & 0x8888888888888888LL;
        *((uint64 *)&wide_25 + 1) = vector_2.m256i_i64[0] & 0x4444444444444444LL;
        *(uint128 *)vector_83.m256_f32 = wide_22;
        *(uint128 *)&vector_83.m256_f32[4] = wide_23;
        *(uint128 *)vector_82.m256_f32 = wide_24;
        *(uint128 *)&vector_82.m256_f32[4] = wide_25;
        vector_80 = (Vec256)v256_permq(vector_13, 80);
        vector_78 = (Vec256)v256_permq(vector_23, 80);
        do {
            if (n >= 0x10) {
                n -= 16LL;
                pointer_4 = pointer_3++;
            } else {
                pointer_4 = (Vec128 *)dest;
                memcpy(dest, pointer_3, n);
                memset(&dest[n], 0, 16 - n);
                vector_17 = (Vec256)vector_75;
                vector_22 = vector_76;
                vector_21 = vector_77;
                wide_3 = block_ab5ba0;
                n = 0;
            }
            vector_25 = *pointer_4;
            wide_26 = *(uint128 *)ymmword_AE8E00.m256_f32;
            wide_27 = *(uint128 *)&ymmword_AE8E00.m256_f32[4];
            wide_28 = *(uint128 *)ymmword_AECC00.m256_f32;
            wide_29 = *(uint128 *)&ymmword_AECC00.m256_f32[4];
            vector_26 =
                (Vec128)(wide_1 ^ (*(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(vector_25, (Vec128)online_crypto_block_ab93a0),
                                                                  (Vec128)online_crypto_block_ab5f90)) |
                                   *(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(vector_25, (Vec128)online_crypto_block_ab6990),
                                                                  (Vec128)online_crypto_block_ab7100)) |
                                   *(uint128 *)&PUT_DOWN(v_pshufb(vector_25, (Vec128)online_crypto_block_ab89c0)) |
                                   *(uint128 *)&PUT_DOWN(v_pshufb(vector_25, (Vec128)online_crypto_block_ab8fd0)) |
                                   *(uint128 *)&PUT_DOWN(v_psllq(
                                       (Vec128)(*(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(vector_25, (Vec128)online_crypto_block_ab6980),
                                                                               (Vec128)online_crypto_block_ab5f90)) |
                                                *(uint128 *)&PUT_DOWN(v_psllvq(v_pshufb(vector_25, (Vec128)online_crypto_block_ab7d30),
                                                                               (Vec128)online_crypto_block_ab7100)) |
                                                *(uint128 *)&PUT_DOWN(v_pshufb(vector_25, (Vec128)online_crypto_block_ab76e0)) |
                                                *(uint128 *)&PUT_DOWN(v_pshufb(vector_25, (Vec128)online_crypto_block_ab6c30))),
                                       32))));
            vector_27 = v_pshufb(vector_26, (Vec128)block_ab5b90);
            vector_28 = v_pshufb((Vec128)block_ab89b0, (Vec128)(wide_3 & *(uint128 *)&vector_27));
            vector_29 = v_pshufb((Vec128)block_ab7360, (Vec128)(wide_3 & *(uint128 *)&PUT_DOWN(v_psrlw(vector_27, 4))));
            vector_30 = (Vec128)(*(uint128 *)&vector_28 | *(uint128 *)&vector_29);
            *(uint64 *)&wide_30 = vector_26.m128i_i64[0] & 0x2222222222222222LL;
            *((uint64 *)&wide_30 + 1) = vector_26.m128i_i64[0] & 0x4444444444444444LL;
            *(uint128 *)vector_31.m256i_i8 = wide_30;
            vector_31.m256i_i64[2] = 0;
            vector_31.m256i_i64[3] = 0;
            *(uint64 *)&wide_31 = vector_26.m128i_i64[0] & 0x1111111111111111LL;
            *((uint64 *)&wide_31 + 1) = vector_26.m128i_i64[0] & 0x8888888888888888LL;
            *(uint128 *)vector_32.m256i_i8 = wide_31;
            vector_32.m256i_i64[2] = 0;
            vector_32.m256i_i64[3] = 0;
            *(uint128 *)vector_33.m256i_i8 = online_crypto_block_ab8070 & *(uint128 *)&PUT_DOWN(v_pshufd(vector_26, 238));
            vector_33.m256i_i64[2] = 0;
            vector_33.m256i_i64[3] = 0;
            vector_34 = v256_permq(vector_32, 1);
            vector_35 = v256_permq(vector_32, 84);
            value_1 = (vector_28.m128i_i64[0] | vector_29.m128i_i64[0]) & 0x4444444444444444LL;
            vector_36 = v256_permq(vector_31, 1);
            vector_37 = v256_permq(vector_31, 84);
            vector_38 = v256_paddq(v256_pmuludq((Vec256)vector_83, vector_34),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_34, v256_psrlq((Vec256)vector_83, 32)),
                                                         v256_pmuludq((Vec256)vector_83, v256_psrlq(vector_34, 32))),
                                              32));
            vector_39 = v256_paddq(v256_pmuludq((Vec256)vector_84, vector_36),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_36, v256_psrlq((Vec256)vector_84, 32)),
                                                         v256_pmuludq((Vec256)vector_84, v256_psrlq(vector_36, 32))),
                                              32));
            *(uint64 *)&wide_32 = vector_38.m256i_i64[0] ^ vector_39.m256i_i64[0];
            *((uint64 *)&wide_32 + 1) = vector_38.m256i_i64[1] ^ vector_39.m256i_i64[1];
            *(uint64 *)&wide_33 = vector_38.m256i_i64[2] ^ vector_39.m256i_i64[2];
            *((uint64 *)&wide_33 + 1) = vector_38.m256i_i64[3] ^ vector_39.m256i_i64[3];
            *(uint128 *)vector_39.m256i_i8 = wide_32;
            *(uint128 *)&vector_39.m256i_u64[2] = wide_33;
            vector_40 = v256_paddq(v256_pmuludq(vector_37, (Vec256)vector_85),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_37, v256_psrlq((Vec256)vector_85, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_37, 32), (Vec256)vector_85)),
                                              32));
            vector_41 = v256_paddq(v256_pmuludq(vector_35, (Vec256)vector_82),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_35, v256_psrlq((Vec256)vector_82, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_35, 32), (Vec256)vector_82)),
                                              32));
            wide_34 = *(uint128 *)vector_41.m256i_i8;
            *(uint64 *)&wide_35 = vector_40.m256i_i64[0] ^ vector_41.m256i_i64[0];
            *((uint64 *)&wide_35 + 1) = vector_40.m256i_i64[1] ^ vector_41.m256i_i64[1];
            *(uint64 *)&wide_36 = vector_40.m256i_i64[2] ^ vector_41.m256i_i64[2];
            *((uint64 *)&wide_36 + 1) = vector_40.m256i_i64[3] ^ vector_41.m256i_i64[3];
            *(uint128 *)vector_40.m256i_i8 = wide_35;
            *(uint128 *)&vector_40.m256i_u64[2] = wide_36;
            *(uint128 *)vector_40.m256i_i8 = JOIN128(vector_39.m256i_u64[1], wide_32) ^ JOIN128(vector_40.m256i_u64[1], wide_35);
            wide_37 = *(uint128 *)vector_40.m256i_i8;
            *(uint64 *)&wide_38 = vector_40.m256i_i64[0] & 0x1111111111111111LL;
            *((uint64 *)&wide_38 + 1) = *((uint64 *)&wide_26 + 1) & vector_40.m256i_i64[1];
            value_2 =
                vector_40.m256i_i64[0] & 0x1111111111111111LL | (wide_33 ^ wide_36) & 0x4444444444444444LL |
                v_pshufd((Vec128)(wide_38 | JOIN128(*((uint64 *)&wide_27 + 1), 0x4444444444444444LL) &
                                                (JOIN128(vector_39.m256i_u64[3], wide_33) ^ JOIN128(vector_40.m256i_u64[3], wide_36))),
                         238)
                    .m128i_u64[0];
            vector_42 = v256_permq(vector_33, 20);
            vector_43 = v256_permq(vector_33, 65);
            vector_44 = v256_paddq(v256_pmuludq(vector_42, (Vec256)vector_98),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_42, v256_psrlq((Vec256)vector_98, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_42, 32), (Vec256)vector_98)),
                                              32));
            vector_45 = v256_paddq(v256_pmuludq(vector_43, (Vec256)vector_81),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_43, v256_psrlq((Vec256)vector_81, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_43, 32), (Vec256)vector_81)),
                                              32));
            *(uint64 *)&wide_39 = vector_44.m256i_i64[0] ^ vector_45.m256i_i64[0];
            *((uint64 *)&wide_39 + 1) = vector_44.m256i_i64[1] ^ vector_45.m256i_i64[1];
            *(uint64 *)&wide_40 = vector_44.m256i_i64[2] ^ vector_45.m256i_i64[2];
            *((uint64 *)&wide_40 + 1) = vector_44.m256i_i64[3] ^ vector_45.m256i_i64[3];
            *(uint128 *)vector_45.m256i_i8 = wide_39;
            *(uint128 *)&vector_45.m256i_u64[2] = wide_40;
            vector_44.m256i_i64[0] = vector_26.m128i_i64[1] & 0x4444444444444444LL;
            vector_44.m256i_i64[1] = vector_26.m128i_i64[1] & 0x4444444444444444LL;
            vector_44.m256i_i64[2] = vector_26.m128i_i64[1] & 0x4444444444444444LL;
            vector_44.m256i_i64[3] = vector_26.m128i_i64[1] & 0x4444444444444444LL;
            vector_46 = v256_paddq(v256_pmuludq((Vec256)vector_21, vector_44),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_44, v256_psrlq((Vec256)vector_21, 32)),
                                                         v256_pmuludq((Vec256)vector_21, v256_psrlq(vector_44, 32))),
                                              32));
            *(uint64 *)&wide_41 = wide_39 ^ vector_46.m256i_i64[0];
            *((uint64 *)&wide_41 + 1) = vector_45.m256i_i64[1] ^ vector_46.m256i_i64[1];
            *(uint64 *)&wide_42 = wide_40 ^ vector_46.m256i_i64[2];
            *((uint64 *)&wide_42 + 1) = vector_45.m256i_i64[3] ^ vector_46.m256i_i64[3];
            *(uint128 *)vector_45.m256i_i8 = wide_41;
            *(uint128 *)&vector_45.m256i_u64[2] = wide_42;
            vector_46.m256i_i64[0] = vector_26.m128i_i64[1] & 0x8888888888888888LL;
            vector_46.m256i_i64[1] = vector_26.m128i_i64[1] & 0x8888888888888888LL;
            vector_46.m256i_i64[2] = vector_26.m128i_i64[1] & 0x8888888888888888LL;
            vector_46.m256i_i64[3] = vector_26.m128i_i64[1] & 0x8888888888888888LL;
            vector_47 = v256_paddq(v256_pmuludq(vector_46, (Vec256)vector_96),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_46, v256_psrlq((Vec256)vector_96, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_46, 32), (Vec256)vector_96)),
                                              32));
            *(uint64 *)&wide_43 = wide_41 ^ vector_47.m256i_i64[0];
            *((uint64 *)&wide_43 + 1) = vector_45.m256i_i64[1] ^ vector_47.m256i_i64[1];
            *(uint64 *)&wide_44 = wide_42 ^ vector_47.m256i_i64[2];
            *((uint64 *)&wide_44 + 1) = vector_45.m256i_i64[3] ^ vector_47.m256i_i64[3];
            *(uint128 *)vector_45.m256i_i8 = wide_43;
            *(uint128 *)&vector_45.m256i_u64[2] = wide_44;
            *(uint64 *)&wide_45 = (wide_41 ^ vector_47.m256i_i64[0]) & 0x1111111111111111LL;
            *((uint64 *)&wide_45 + 1) = *((uint64 *)&wide_28 + 1) & vector_45.m256i_i64[1];
            value_3 = wide_45 | (wide_42 ^ vector_47.m256i_i64[2]) & 0x8888888888888888LL |
                      v_pshufd((Vec128)(wide_45 | JOIN128(*((uint64 *)&wide_29 + 1), 0x8888888888888888LL) &
                                                      JOIN128(vector_45.m256i_u64[3], (uint64)wide_42 ^ vector_47.m256i_i64[2])),
                               238)
                          .m128i_u64[0];
            *(uint64 *)&wide_46 = vector_26.m128i_i64[1] ^ vector_26.m128i_i64[0];
            *((uint64 *)&wide_46 + 1) = vector_26.m128i_i64[1] ^ vector_26.m128i_i64[0];
            *(uint128 *)vector_47.m256i_i8 = online_crypto_block_ab8070 & wide_46;
            vector_47.m256i_i64[2] = 0;
            vector_47.m256i_i64[3] = 0;
            vector_48 = v256_permq(vector_47, 20);
            vector_49 = v256_permq(vector_47, 65);
            vector_50 = v256_paddq(v256_pmuludq((Vec256)vector_97, vector_48),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_48, v256_psrlq((Vec256)vector_97, 32)),
                                                         v256_pmuludq((Vec256)vector_97, v256_psrlq(vector_48, 32))),
                                              32));
            vector_51 = v256_paddq(v256_pmuludq((Vec256)vector_80, vector_49),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_49, v256_psrlq((Vec256)vector_80, 32)),
                                                         v256_pmuludq((Vec256)vector_80, v256_psrlq(vector_49, 32))),
                                              32));
            *(uint64 *)&wide_47 = vector_50.m256i_i64[0] ^ vector_51.m256i_i64[0];
            *((uint64 *)&wide_47 + 1) = vector_50.m256i_i64[1] ^ vector_51.m256i_i64[1];
            *(uint64 *)&wide_48 = vector_50.m256i_i64[2] ^ vector_51.m256i_i64[2];
            *((uint64 *)&wide_48 + 1) = vector_50.m256i_i64[3] ^ vector_51.m256i_i64[3];
            *(uint128 *)vector_51.m256i_i8 = wide_47;
            *(uint128 *)&vector_51.m256i_u64[2] = wide_48;
            vector_50.m256i_i64[0] = (vector_26.m128i_i64[1] ^ vector_26.m128i_i64[0]) & 0x4444444444444444LL;
            vector_50.m256i_i64[1] = vector_50.m256i_i64[0];
            vector_50.m256i_i64[2] = vector_50.m256i_i64[0];
            vector_50.m256i_i64[3] = vector_50.m256i_i64[0];
            vector_52 = v256_paddq(v256_pmuludq((Vec256)vector_90, vector_50),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_50, v256_psrlq((Vec256)vector_90, 32)),
                                                         v256_pmuludq((Vec256)vector_90, v256_psrlq(vector_50, 32))),
                                              32));
            vector_53.m256i_i64[0] = (vector_26.m128i_i64[1] ^ vector_26.m128i_i64[0]) & 0x8888888888888888LL;
            vector_53.m256i_i64[1] = vector_53.m256i_i64[0];
            vector_53.m256i_i64[2] = vector_53.m256i_i64[0];
            vector_53.m256i_i64[3] = vector_53.m256i_i64[0];
            vector_54 = v256_paddq(v256_pmuludq((Vec256)vector_95, vector_53),
                                   v256_psllq(v256_paddq(v256_pmuludq(v256_psrlq(vector_53, 32), (Vec256)vector_95),
                                                         v256_pmuludq(vector_53, v256_psrlq((Vec256)vector_95, 32))),
                                              32));
            *(uint64 *)&wide_49 = vector_52.m256i_i64[0] ^ vector_54.m256i_i64[0];
            *((uint64 *)&wide_49 + 1) = vector_52.m256i_i64[1] ^ vector_54.m256i_i64[1];
            *(uint64 *)&wide_50 = vector_52.m256i_i64[2] ^ vector_54.m256i_i64[2];
            *((uint64 *)&wide_50 + 1) = vector_52.m256i_i64[3] ^ vector_54.m256i_i64[3];
            *(uint128 *)vector_52.m256i_i8 = wide_49;
            *(uint128 *)&vector_52.m256i_u64[2] = wide_50;
            wide_51 = JOIN128(*((uint64 *)&wide_28 + 1), 0x1111111111111111LL) &
                          (JOIN128(vector_51.m256i_u64[1], wide_47) ^ JOIN128(vector_52.m256i_u64[1], wide_49)) |
                      JOIN128(*((uint64 *)&wide_29 + 1), 0x8888888888888888LL) &
                          (JOIN128(vector_51.m256i_u64[3], wide_48) ^ JOIN128(vector_52.m256i_u64[3], wide_50));
            *(uint64 *)&wide_52 = vector_30.m128i_i64[0] & 0x2222222222222222LL;
            *((uint64 *)&wide_52 + 1) = vector_30.m128i_i64[0] & 0x1111111111111111LL;
            *(uint128 *)vector_51.m256i_i8 = wide_52;
            vector_51.m256i_i64[2] = 0;
            vector_51.m256i_i64[3] = 0;
            *(uint128 *)vector_55.m256i_i8 = online_crypto_block_ab8070 & *(uint128 *)&PUT_DOWN(v_pshufd(vector_30, 238));
            vector_55.m256i_i64[2] = 0;
            vector_55.m256i_i64[3] = 0;
            vector_56 = v256_permq(vector_51, 20);
            vector_57 = v256_permq(vector_51, 65);
            value_4 = value_3 ^ (wide_51 | v_pshufd((Vec128)wide_51, 238).m128i_u64[0]);
            vector_58 = v256_paddq(v256_pmuludq((Vec256)vector_92, vector_56),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_56, v256_psrlq((Vec256)vector_92, 32)),
                                                         v256_pmuludq((Vec256)vector_92, v256_psrlq(vector_56, 32))),
                                              32));
            vector_59 =
                v256_paddq(v256_pmuludq(vector_17, vector_57), v256_psllq(v256_paddq(v256_pmuludq(vector_57, v256_psrlq(vector_17, 32)),
                                                                                     v256_pmuludq(vector_17, v256_psrlq(vector_57, 32))),
                                                                          32));
            *(uint64 *)&wide_53 = vector_58.m256i_i64[0] ^ vector_59.m256i_i64[0];
            *((uint64 *)&wide_53 + 1) = vector_58.m256i_i64[1] ^ vector_59.m256i_i64[1];
            *(uint64 *)&wide_54 = vector_58.m256i_i64[2] ^ vector_59.m256i_i64[2];
            *((uint64 *)&wide_54 + 1) = vector_58.m256i_i64[3] ^ vector_59.m256i_i64[3];
            *(uint128 *)vector_59.m256i_i8 = wide_53;
            *(uint128 *)&vector_59.m256i_u64[2] = wide_54;
            vector_58.m256i_i64[0] = value_1;
            vector_58.m256i_i64[1] = value_1;
            vector_58.m256i_i64[2] = value_1;
            vector_58.m256i_i64[3] = value_1;
            vector_60 = v256_paddq(v256_pmuludq((Vec256)vector_89, vector_58),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_58, v256_psrlq((Vec256)vector_89, 32)),
                                                         v256_pmuludq((Vec256)vector_89, v256_psrlq(vector_58, 32))),
                                              32));
            *(uint64 *)&wide_55 = wide_53 ^ vector_60.m256i_i64[0];
            *((uint64 *)&wide_55 + 1) = vector_59.m256i_i64[1] ^ vector_60.m256i_i64[1];
            *(uint64 *)&wide_56 = wide_54 ^ vector_60.m256i_i64[2];
            *((uint64 *)&wide_56 + 1) = vector_59.m256i_i64[3] ^ vector_60.m256i_i64[3];
            *(uint128 *)vector_59.m256i_i8 = wide_55;
            *(uint128 *)&vector_59.m256i_u64[2] = wide_56;
            vector_60.m256i_i64[0] = vector_30.m128i_i64[0] & 0x8888888888888888LL;
            vector_60.m256i_i64[1] = vector_30.m128i_i64[0] & 0x8888888888888888LL;
            vector_60.m256i_i64[2] = vector_30.m128i_i64[0] & 0x8888888888888888LL;
            vector_60.m256i_i64[3] = vector_30.m128i_i64[0] & 0x8888888888888888LL;
            vector_61 = v256_paddq(v256_pmuludq((Vec256)vector_91, vector_60),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_60, v256_psrlq((Vec256)vector_91, 32)),
                                                         v256_pmuludq((Vec256)vector_91, v256_psrlq(vector_60, 32))),
                                              32));
            *(uint64 *)&wide_57 = wide_55 ^ vector_61.m256i_i64[0];
            *((uint64 *)&wide_57 + 1) = vector_59.m256i_i64[1] ^ vector_61.m256i_i64[1];
            *(uint64 *)&wide_58 = wide_56 ^ vector_61.m256i_i64[2];
            *((uint64 *)&wide_58 + 1) = vector_59.m256i_i64[3] ^ vector_61.m256i_i64[3];
            *(uint128 *)vector_59.m256i_i8 = wide_57;
            *(uint128 *)&vector_59.m256i_u64[2] = wide_58;
            wide_59 = JOIN128(*((uint64 *)&wide_28 + 1), 0x1111111111111111LL) &
                          JOIN128(vector_59.m256i_u64[1], (uint64)wide_55 ^ vector_61.m256i_i64[0]) |
                      JOIN128(*((uint64 *)&wide_29 + 1), 0x8888888888888888LL) &
                          JOIN128(vector_59.m256i_u64[3], (uint64)wide_56 ^ vector_61.m256i_i64[2]);
            value_5 = wide_59 | v_pshufd((Vec128)wide_59, 238).m128i_u64[0];
            vector_62 = v256_permq(vector_55, 20);
            vector_63 = v256_permq(vector_55, 65);
            vector_64 = v256_paddq(v256_pmuludq(vector_62, (Vec256)vector_94),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_62, v256_psrlq((Vec256)vector_94, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_62, 32), (Vec256)vector_94)),
                                              32));
            vector_65 = v256_paddq(v256_pmuludq(vector_63, (Vec256)vector_79),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_63, v256_psrlq((Vec256)vector_79, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_63, 32), (Vec256)vector_79)),
                                              32));
            *(uint64 *)&wide_60 = vector_64.m256i_i64[0] ^ vector_65.m256i_i64[0];
            *((uint64 *)&wide_60 + 1) = vector_64.m256i_i64[1] ^ vector_65.m256i_i64[1];
            *(uint64 *)&wide_61 = vector_64.m256i_i64[2] ^ vector_65.m256i_i64[2];
            *((uint64 *)&wide_61 + 1) = vector_64.m256i_i64[3] ^ vector_65.m256i_i64[3];
            *(uint128 *)vector_65.m256i_i8 = wide_60;
            *(uint128 *)&vector_65.m256i_u64[2] = wide_61;
            vector_64.m256i_i64[0] = vector_30.m128i_i64[1] & 0x4444444444444444LL;
            vector_64.m256i_i64[1] = vector_30.m128i_i64[1] & 0x4444444444444444LL;
            vector_64.m256i_i64[2] = vector_30.m128i_i64[1] & 0x4444444444444444LL;
            vector_64.m256i_i64[3] = vector_30.m128i_i64[1] & 0x4444444444444444LL;
            vector_66 = v256_paddq(v256_pmuludq(vector_64, (Vec256)vector_88),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_64, v256_psrlq((Vec256)vector_88, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_64, 32), (Vec256)vector_88)),
                                              32));
            *(uint64 *)&wide_62 = wide_60 ^ vector_66.m256i_i64[0];
            *((uint64 *)&wide_62 + 1) = vector_65.m256i_i64[1] ^ vector_66.m256i_i64[1];
            *(uint64 *)&wide_63 = wide_61 ^ vector_66.m256i_i64[2];
            *((uint64 *)&wide_63 + 1) = vector_65.m256i_i64[3] ^ vector_66.m256i_i64[3];
            *(uint128 *)vector_65.m256i_i8 = wide_62;
            *(uint128 *)&vector_65.m256i_u64[2] = wide_63;
            vector_66.m256i_i64[0] = vector_30.m128i_i64[1] & 0x8888888888888888LL;
            vector_66.m256i_i64[1] = vector_30.m128i_i64[1] & 0x8888888888888888LL;
            vector_66.m256i_i64[2] = vector_30.m128i_i64[1] & 0x8888888888888888LL;
            vector_66.m256i_i64[3] = vector_30.m128i_i64[1] & 0x8888888888888888LL;
            vector_67 = v256_paddq(v256_pmuludq(vector_66, (Vec256)vector_93),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_66, v256_psrlq((Vec256)vector_93, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_66, 32), (Vec256)vector_93)),
                                              32));
            *(uint64 *)&wide_64 = wide_62 ^ vector_67.m256i_i64[0];
            *((uint64 *)&wide_64 + 1) = vector_65.m256i_i64[1] ^ vector_67.m256i_i64[1];
            *(uint64 *)&wide_65 = wide_63 ^ vector_67.m256i_i64[2];
            *((uint64 *)&wide_65 + 1) = vector_65.m256i_i64[3] ^ vector_67.m256i_i64[3];
            *(uint128 *)vector_65.m256i_i8 = wide_64;
            *(uint128 *)&vector_65.m256i_u64[2] = wide_65;
            wide_66 = JOIN128(*((uint64 *)&wide_28 + 1), 0x1111111111111111LL) &
                          JOIN128(vector_65.m256i_u64[1], (uint64)wide_62 ^ vector_67.m256i_i64[0]) |
                      JOIN128(*((uint64 *)&wide_29 + 1), 0x8888888888888888LL) &
                          JOIN128(vector_65.m256i_u64[3], (uint64)wide_63 ^ vector_67.m256i_i64[2]);
            *(uint64 *)&wide_59 = v_pshufd((Vec128)wide_66, 238).m128i_u64[0];
            *(uint64 *)&wide_67 = (vector_30.m128i_i64[1] ^ vector_30.m128i_i64[0]) & 0x2222222222222222LL;
            *((uint64 *)&wide_67 + 1) = (vector_30.m128i_i64[1] ^ vector_30.m128i_i64[0]) & 0x1111111111111111LL;
            *(uint128 *)vector_65.m256i_i8 = wide_67;
            vector_65.m256i_i64[2] = 0;
            vector_65.m256i_i64[3] = 0;
            vector_68 = v256_permq(vector_65, 20);
            vector_69 = v256_permq(vector_65, 65);
            vector_70 = v256_paddq(v256_pmuludq(vector_68, (Vec256)vector_87),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_68, v256_psrlq((Vec256)vector_87, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_68, 32), (Vec256)vector_87)),
                                              32));
            vector_71 = v256_paddq(v256_pmuludq(vector_69, (Vec256)vector_78),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_69, v256_psrlq((Vec256)vector_78, 32)),
                                                         v256_pmuludq(v256_psrlq(vector_69, 32), (Vec256)vector_78)),
                                              32));
            *(uint64 *)&wide_68 = vector_70.m256i_i64[0] ^ vector_71.m256i_i64[0];
            *((uint64 *)&wide_68 + 1) = vector_70.m256i_i64[1] ^ vector_71.m256i_i64[1];
            *(uint64 *)&wide_69 = vector_70.m256i_i64[2] ^ vector_71.m256i_i64[2];
            *((uint64 *)&wide_69 + 1) = vector_70.m256i_i64[3] ^ vector_71.m256i_i64[3];
            *(uint128 *)vector_71.m256i_i8 = wide_68;
            *(uint128 *)&vector_71.m256i_u64[2] = wide_69;
            vector_70.m256i_i64[0] = (vector_30.m128i_i64[1] ^ vector_30.m128i_i64[0]) & 0x4444444444444444LL;
            vector_70.m256i_i64[1] = vector_70.m256i_i64[0];
            vector_70.m256i_i64[2] = vector_70.m256i_i64[0];
            vector_70.m256i_i64[3] = vector_70.m256i_i64[0];
            vector_72 = v256_paddq(v256_pmuludq((Vec256)vector_22, vector_70),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_70, v256_psrlq((Vec256)vector_22, 32)),
                                                         v256_pmuludq((Vec256)vector_22, v256_psrlq(vector_70, 32))),
                                              32));
            value_6 = value_5 ^ (wide_66 | wide_59);
            value_7 = swap_bytes64(value_5);
            value_8 = swap_bytes64(_bzhi_u64(wide_66 | wide_59, 63));
            vector_61.m256i_i64[0] = (vector_30.m128i_i64[1] ^ vector_30.m128i_i64[0]) & 0x8888888888888888LL;
            vector_61.m256i_i64[1] = vector_61.m256i_i64[0];
            vector_61.m256i_i64[2] = vector_61.m256i_i64[0];
            vector_61.m256i_i64[3] = vector_61.m256i_i64[0];
            vector_73 = v256_paddq(v256_pmuludq((Vec256)vector_86, vector_61),
                                   v256_psllq(v256_paddq(v256_pmuludq(vector_61, v256_psrlq((Vec256)vector_86, 32)),
                                                         v256_pmuludq((Vec256)vector_86, v256_psrlq(vector_61, 32))),
                                              32));
            *(uint64 *)&wide_70 = vector_72.m256i_i64[0] ^ vector_73.m256i_i64[0];
            *((uint64 *)&wide_70 + 1) = vector_72.m256i_i64[1] ^ vector_73.m256i_i64[1];
            *(uint64 *)&wide_71 = vector_72.m256i_i64[2] ^ vector_73.m256i_i64[2];
            *((uint64 *)&wide_71 + 1) = vector_72.m256i_i64[3] ^ vector_73.m256i_i64[3];
            *(uint128 *)vector_72.m256i_i8 = wide_70;
            *(uint128 *)&vector_72.m256i_u64[2] = wide_71;
            value_9 = (value_7 >> 4) & 0xF0F0F0F0F0F0F0FLL | (16 * (value_7 & 0xF0F0F0F0F0F0F0FLL));
            value_10 = ((value_9 >> 2) & 0x3333333333333333LL) + 4 * (value_9 & 0x3333333333333333LL);
            value_11 = ((((value_10 >> 1) & 0x5555555555555554LL) + 2 * (value_10 & 0x5555555555555555LL)) >> 1) ^ value_2 ^ value_4;
            value_12 = (value_8 >> 4) & 0xF0F0F0F0F0F0F07LL | (16 * (value_8 & 0xF0F0F0F0F0F0F0FLL));
            value_13 = ((value_12 >> 2) & 0x3333333333333331LL) + 4 * (value_12 & 0x3333333333333333LL);
            value_14 = (((value_13 >> 1) & 0x5555555555555554LL) + 2 * (value_13 & 0x5555555555555555LL)) | ((uint64)wide_44 >> 63);
            value_15 = swap_bytes64(
                _bzhi_u64(((wide_68 ^ wide_70) & 0x1111111111111111LL | (wide_69 ^ wide_71) & 0x888888888888888LL |
                           v_pshufd((Vec128)((JOIN128(vector_71.m256i_u64[1], wide_68) ^ JOIN128(vector_72.m256i_u64[1], wide_70)) &
                                                 *(uint128 *)ymmword_AEB580.m256_f32 |
                                             (JOIN128(vector_71.m256i_u64[3], wide_69) ^ JOIN128(vector_72.m256i_u64[3], wide_71)) &
                                                 *(uint128 *)&ymmword_AEB580.m256_f32[4]),
                                    238)
                               .m128i_u64[0]) ^
                              value_6,
                          63));
            value_16 = 2 * value_2;
            value_17 = (value_15 >> 4) & 0xF0F0F0F0F0F0F07LL | (16 * (value_15 & 0xF0F0F0F0F0F0F0FLL));
            value_18 = ((value_17 >> 2) & 0x3333333333333331LL) + 4 * (value_17 & 0x3333333333333333LL);
            value_19 = (*((uint64 *)&wide_37 + 1) >> 63) + 2 * value_11;
            value_20 =
                ((2 * value_3) ^ (((value_18 >> 1) & 0x5555555555555554LL) + 2 * (value_18 & 0x5555555555555555LL)) | (value_11 >> 63)) ^
                _bzhi_u64(value_2, 63) ^ ((2 * value_2) >> 2) ^ ((2 * value_2) >> 7);
            value_21 = value_19 ^ ((uint64)wide_34 << 63) ^ (value_2 << 58);
            vector_74 = v_punpcklqdq((Vec128)value_20, v_psrlq((Vec128)value_21, 2));
            wide_72 = *(uint128 *)&PUT_DOWN(v_punpcklqdq(v_psllq((Vec128)(uint64)value_19, 62), (Vec128)value_14)) ^
                      *(uint128 *)&PUT_DOWN(v_punpcklqdq(v_psllq((Vec128)(uint64)value_19, 63), v_psrlq((Vec128)value_21, 1))) ^
                      *(uint128 *)&PUT_DOWN(v_punpcklqdq(v_psllq((Vec128)(uint64)value_19, 57), v_psrlq((Vec128)value_21, 7))) ^
                      *(uint128 *)&PUT_DOWN(v_punpcklqdq((Vec128)(uint64)value_16, (Vec128)value_21));
            wide_1 = *(uint128 *)&vector_74 ^ wide_72;
        } while (n);
        pointer_1 = pointer_5;
        value_22 = vector_74.m128i_i64[1] ^ *((uint64 *)&wide_72 + 1);
        result = vector_74.m128i_i64[0] ^ wide_72;
    } else {
        value_22 = *((uint64 *)&wide_2 + 1);
        result = wide_2;
    }
    pointer_1->m128i_i8[0] = HIGH8(value_22);
    pointer_1->m128i_i8[1] = BYTE6(value_22);
    pointer_1->m128i_i8[2] = BYTE5(value_22);
    pointer_1->m128i_i8[3] = BYTE4(value_22);
    pointer_1->m128i_i8[4] = BYTE3(value_22);
    pointer_1->m128i_i8[5] = BYTE2(value_22);
    pointer_1->m128i_i8[6] = BYTE1(value_22);
    pointer_1->m128i_i8[7] = value_22;
    pointer_1->m128i_i8[8] = HIGH8(result);
    pointer_1->m128i_i8[9] = BYTE6(result);
    pointer_1->m128i_i8[10] = BYTE5(result);
    pointer_1->m128i_i8[11] = BYTE4(result);
    pointer_1->m128i_i8[12] = BYTE3(result);
    pointer_1->m128i_i8[13] = BYTE2(result);
    pointer_1->m128i_i8[14] = BYTE1(result);
    pointer_1->m128i_i8[15] = result;
    return result;
}

// Selects the ChaCha20-Poly1305 implementations.
void *br_ssl_engine_set_default_chapol(uint64 *pointer_1) {
    int64 (*current_br_chacha20_ct_run)();
    int64 (*result)(int, int, int, int, int, int, int64, int64, int);

    pointer_1[445] = &online_crypto_data_a3ae18;
    pointer_1[446] = &online_crypto_data_a3ae38;
    current_br_chacha20_ct_run = (int64 (*)())((void *(*)())br_chacha20_sse2_get)(pointer_1);
    if (!current_br_chacha20_ct_run)
        current_br_chacha20_ct_run = br_chacha20_ct_run;
    pointer_1[439] = current_br_chacha20_ct_run;
    result = (int64 (*)(int, int, int, int, int, int, int64, int64, int))sub_171F20(pointer_1);
    if (!result)
        result = library_170f90;
    pointer_1[440] = result;
    return result;
}

// Selects the 3DES CBC implementations.
void *br_ssl_engine_set_default_des_cbc(uint64 *pointer_1) {
    void *result;

    result = &online_crypto_data_a3ad98;
    pointer_1[441] = &online_crypto_data_a3ad98;
    pointer_1[442] = &online_crypto_data_a3adb8;
    pointer_1[436] = &online_crypto_data_a3b008;
    pointer_1[437] = &online_crypto_data_a3afe8;
    return result;
}

// Selects the elliptic curve and ECDSA verify code.
void *br_ssl_engine_set_default_ecdsa(int64 arg_1) {
    void *result;

    result = &online_crypto_data_a3ab68;
    AT(uint64, arg_1, 3592) = &online_crypto_data_a3ab68;
    AT(uint64, arg_1, 3608) = br_ecdsa_i31_vrfy_asn1;
    return result;
}

// ============================================================================
//  Hash Functions
// ============================================================================

// SHA-256 compression of one block.
int64 br_sha2small_round(void *pointer_1, int64 arg_1) {
    int64 value_1, result;
    Vec128 vector_1, vector_2, vector_3, vector_4;
    int32 value_2, value_3, value_4, value_5, value_7, value_8, value_20, value_27, value_29, value_30;
    int value_6, value_10, value_11, value_12, value_13, value_14, value_15, value_16, value_17, value_18, value_19, value_21, value_22,
        value_23;
    int value_24, value_25, value_26, value_28, value_31, value_32, value_33;
    uint64 value_9;
    Vec128 *pointer_2;
    uint32 buffer_1[16];
    uint32 buffer_2[66];
    Vec128 *pointer_3;

    value_1 = 16;
    br_range_dec32be(buffer_2, 0x10u, pointer_1);
    do {
        buffer_2[value_1] = (__ROR4__(buffer_1[value_1 + 1], 7) ^ __ROR4__(buffer_1[value_1 + 1], 18) ^ (buffer_1[value_1 + 1] >> 3)) +
                            buffer_1[value_1] + buffer_1[value_1 + 9] +
                            (__ROR4__(buffer_1[value_1 + 14], 17) ^ __ROR4__(buffer_1[value_1 + 14], 19) ^ (buffer_1[value_1 + 14] >> 10));
        ++value_1;
    } while (value_1 != 64);
    vector_1 = *(Vec128 *)arg_1;
    vector_2 = AT(Vec128, arg_1, 16);
    value_2 = *(uint32 *)arg_1;
    value_3 = AT(uint32, arg_1, 4);
    value_4 = AT(uint32, arg_1, 8);
    value_5 = AT(uint32, arg_1, 12);
    value_6 = AT(uint32, arg_1, 16);
    LOW32(result) = AT(uint32, arg_1, 20);
    value_7 = AT(uint32, arg_1, 24);
    value_8 = AT(uint32, arg_1, 28);
    value_9 = -8;
    pointer_3 = (Vec128 *)arg_1;
    do {
        value_10 = buffer_2[value_9 + 8] + online_crypto_data_349c950[value_9 + 8] +
                   (__ROR4__(value_6, 6) ^ __ROR4__(value_6, 11) ^ __ROR4__(value_6, 25)) + value_8 +
                   (value_7 & ~value_6 | value_6 & result);
        value_11 = value_10 + value_5;
        value_12 = value_10 + (__ROR4__(value_2, 2) ^ __ROR4__(value_2, 13) ^ __ROR4__(value_2, 22)) +
                   (value_4 & value_3 | value_2 & (value_4 | value_3));
        value_13 = (__ROR4__(value_11, 6) ^ __ROR4__(value_11, 11) ^ __ROR4__(value_11, 25)) + (result & ~value_11 | value_11 & value_6) +
                   buffer_2[value_9 + 9] + online_crypto_data_349c950[value_9 + 9] + value_7;
        value_14 = value_13 + value_4;
        value_15 = (__ROR4__(value_12, 2) ^ __ROR4__(value_12, 13) ^ __ROR4__(value_12, 22)) +
                   (value_3 & value_2 | value_12 & (value_3 | value_2)) + value_13;
        value_16 = (__ROR4__(value_14, 6) ^ __ROR4__(value_14, 11) ^ __ROR4__(value_14, 25)) + (value_6 & ~value_14 | value_14 & value_11) +
                   buffer_2[value_9 + 10] + online_crypto_data_349c950[value_9 + 10] + result;
        value_17 = value_16 + value_3;
        value_18 = (__ROR4__(value_15, 2) ^ __ROR4__(value_15, 13) ^ __ROR4__(value_15, 22)) +
                   (value_2 & value_12 | value_15 & (value_2 | value_12)) + value_16;
        value_19 = (__ROR4__(value_17, 6) ^ __ROR4__(value_17, 11) ^ __ROR4__(value_17, 25)) +
                   (value_11 & ~value_17 | value_17 & value_14) + buffer_2[value_9 + 11] + online_crypto_data_349c950[value_9 + 11] +
                   value_6;
        value_20 = value_19 + value_2;
        value_21 = value_19 + (__ROR4__(value_18, 2) ^ __ROR4__(value_18, 13) ^ __ROR4__(value_18, 22)) +
                   (value_12 & value_15 | value_18 & (value_12 | value_15));
        value_22 = value_14 & ~value_20 | value_20 & value_17;
        value_23 = buffer_2[value_9 + 13] + online_crypto_data_349c950[value_9 + 13] + value_14;
        value_24 = (__ROR4__(value_20, 6) ^ __ROR4__(value_20, 11) ^ __ROR4__(value_20, 25)) + value_22 + buffer_2[value_9 + 12] +
                   online_crypto_data_349c950[value_9 + 12] + value_11;
        value_8 = value_24 + value_12;
        value_25 = online_crypto_data_349c950[value_9 + 14] + buffer_2[value_9 + 14];
        value_33 = value_18 & value_21;
        value_5 = value_24 + (__ROR4__(value_21, 2) ^ __ROR4__(value_21, 13) ^ __ROR4__(value_21, 22)) +
                  (value_15 & value_18 | value_21 & (value_15 | value_18));
        value_26 = online_crypto_data_349c950[value_9 + 15] + buffer_2[value_9 + 15];
        value_9 += 8LL;
        value_27 = value_23 + (value_17 & ~value_8 | value_8 & value_20);
        value_28 = value_18 & value_21 | value_5 & (value_18 | value_21);
        value_29 = value_20 + value_26;
        value_30 = (__ROR4__(value_8, 6) ^ __ROR4__(value_8, 11) ^ __ROR4__(value_8, 25)) + value_27;
        value_7 = value_30 + value_15;
        value_31 = (__ROR4__(value_7, 6) ^ __ROR4__(value_7, 11) ^ __ROR4__(value_7, 25)) + value_17 + value_25 +
                   (value_20 & ~value_7 | value_7 & value_8);
        result = (uint32)(value_31 + value_18);
        value_32 =
            (__ROR4__(result, 6) ^ __ROR4__(result, 11) ^ __ROR4__(result, 25)) + value_29 + (value_8 & ~(uint32)result | result & value_7);
        value_6 = value_32 + value_21;
        value_4 = value_30 + (__ROR4__(value_5, 2) ^ __ROR4__(value_5, 13) ^ __ROR4__(value_5, 22)) + value_28;
        value_3 = value_31 + (__ROR4__(value_4, 2) ^ __ROR4__(value_4, 13) ^ __ROR4__(value_4, 22)) +
                  (value_21 & value_5 | value_4 & (value_5 | value_21));
        value_2 = value_32 + (__ROR4__(value_3, 2) ^ __ROR4__(value_3, 13) ^ __ROR4__(value_3, 22)) +
                  (value_5 & value_4 | value_3 & (value_5 | value_4));
    } while (value_9 < 0x38);
    vector_3.m128i_i32[0] = value_2;
    pointer_2 = pointer_3;
    vector_3.m128i_i32[1] = value_3;
    vector_3.m128i_i32[2] = value_4;
    vector_3.m128i_i32[3] = value_5;
    *pointer_3 = v_paddd(vector_3, vector_1);
    vector_4.m128i_i32[0] = value_32 + value_21;
    vector_4.m128i_i32[1] = result;
    vector_4.m128i_i32[2] = value_7;
    vector_4.m128i_i32[3] = value_8;
    pointer_2[1] = v_paddd(vector_4, vector_2);
    return result;
}

// Starts a SHA-224 hash.
void *br_sha224_init(int64 arg_1) {
    void *result;

    result = &online_crypto_data_a3a9e0;
    *(uint64 *)arg_1 = &online_crypto_data_a3a9e0;
    AT(uint128, arg_1, 80) = online_crypto_data_349c910;
    AT(uint128, arg_1, 96) = data_349c920;
    AT(uint64, arg_1, 72) = 0;
    return result;
}

// Feeds data into a SHA-224 or SHA-256 hash.
void *br_sha224_update(void *pointer_1, uint64 arg_1, int64 arg_2) {
    int64 value_1, value_3;
    uint64 value_2, value_4;
    void *result;
    char *text_1;

    value_1 = *((uint64 *)pointer_1 + 9);
    result = (void *)(value_1 + arg_2);
    *((uint64 *)pointer_1 + 9) = value_1 + arg_2;
    if (arg_2) {
        value_2 = arg_2;
        value_3 = value_1 & 0x3F;
        text_1 = (char *)pointer_1 + 8;
        do {
            value_4 = 64 - value_3;
            if (64 - value_3 >= value_2)
                value_4 = value_2;
            result = memcpy(&text_1[value_3], (void *)arg_1, value_4);
            value_3 += value_4;
            if (value_3 == 64) {
                result = (void *)br_sha2small_round(text_1, (int64)pointer_1 + 80);
                value_3 = 0;
            }
            arg_1 += value_4;
            value_2 -= value_4;
        } while (value_2);
    }
    return result;
}

// Writes the SHA-224 digest.
int64 br_sha224_out(int64 arg_1, int64 arg_2) {
    return sha2small_out(arg_1, arg_2, 7u);
}

// Pads and writes a SHA-2 digest of the given length.
int64 sha2small_out(int64 arg_1, int64 arg_2, uint32 arg_3) {
    int64 value_1, result, value_3;
    uint64 value_2, value_4;
    int128 wide_1, wide_2, wide_3;
    Vec256 vector_1, dest;
    char *text_1;

    value_1 = AT(uint64, arg_1, 72);
    value_2 = value_1 & 0x3F;
    memcpy(&dest, (void *)(arg_1 + 8), value_2);
    wide_2 = AT(uint128, arg_1, 96);
    wide_1 = AT(uint128, arg_1, 80);
    text_1 = (char *)dest.m256_f32 + value_2 + 1;
    *((uint8 *)dest.m256_f32 + value_2) = 0x80;
    *(uint128 *)vector_1.m256_f32 = wide_1;
    *(uint128 *)&vector_1.m256_f32[4] = wide_2;
    if (value_2 < 0x38) {
        memset(text_1, 0, 55 - value_2);
    } else {
        memset(text_1, 0, value_2 ^ 0x3F);
        br_sha2small_round(&dest, &vector_1);
        value_3 = 0;
        wide_3 = 0u;
        memset(&dest, 0, sizeof(dest));
        value_1 = AT(uint64, arg_1, 72);
    }
    value_4 = swap_bytes64(8 * value_1);
    br_sha2small_round(&dest, &vector_1);
    br_range_enc32be(arg_2, &vector_1, arg_3);
    return result;
}

// Saves the hash state.
int64 br_sha224_state(int64 arg_1, int64 arg_2) {
    br_range_enc32be(arg_2, arg_1 + 80, 8u);
    return AT(uint64, arg_1, 72);
}

// Restores the hash state.
int64 br_sha224_set_state(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    result = br_range_dec32be(arg_1 + 80, 8u, arg_2);
    AT(uint64, arg_1, 72) = arg_3;
    return result;
}

// Starts a SHA-256 hash.
void *br_sha256_init(int64 arg_1) {
    void *result;

    result = &online_crypto_data_a3aa18;
    *(uint64 *)arg_1 = &online_crypto_data_a3aa18;
    AT(uint128, arg_1, 80) = online_crypto_data_349c930;
    AT(uint128, arg_1, 96) = data_349c940;
    AT(uint64, arg_1, 72) = 0;
    return result;
}

// Writes the SHA-256 digest.
int64 br_sha256_out(int64 arg_1, int64 arg_2) {
    return sha2small_out(arg_1, arg_2, 8u);
}

// Reads big endian words.
int64 br_range_dec32be(uint64 arg_1, uint64 arg_2, uint64 arg_3) {
    int64 result, value_3, value_4;
    uint64 value_1, value_2, value_5;
    Vec128 vector_1, vector_2;
    Vec256 vector_3, vector_4, vector_5, vector_6, vector_7;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5;

    if (arg_2) {
        if (arg_2 < 8 || arg_3 < arg_1 + 4 * arg_2 && arg_1 < arg_3 + 4 * arg_2) {
            result = arg_3;
            value_1 = arg_1;
            value_2 = arg_2;
        LABEL_5:
            value_3 = 0;
            do {
                *(uint32 *)(value_1 + 4 * value_3) = swap_bytes32(*(uint32 *)(result + 4 * value_3));
                ++value_3;
            } while (value_2 != value_3);
            return result;
        }
        value_4 = 0;
        value_5 = arg_2 & 0xFFFFFFFFFFFFFFF8LL;
        value_2 = arg_2 & 7;
        result = arg_3 + 4 * (arg_2 & 0xFFFFFFFFFFFFFFF8LL);
        value_1 = arg_1 + 4 * (arg_2 & 0xFFFFFFFFFFFFFFF8LL);
        do {
            vector_1 = *(Vec128 *)(arg_3 + 4 * value_4);
            vector_2 = *(Vec128 *)(arg_3 + 4 * value_4 + 16);
            *(Vec128 *)vector_3.m256i_i8 = vector_1;
            *(Vec128 *)&vector_3.m256i_u64[2] = vector_2;
            vector_4 = v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xF0B0703u), v_pshufb(vector_2, (Vec128)0xF0B0703u)));
            vector_5 =
                v256_pslld(v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xD090501u), v_pshufb(vector_2, (Vec128)0xD090501u))), 16);
            vector_6 = v256_pslld(vector_3, 24);
            *(uint64 *)&wide_1 = vector_5.m256i_i64[0] | vector_6.m256i_i64[0];
            *((uint64 *)&wide_1 + 1) = vector_5.m256i_i64[1] | vector_6.m256i_i64[1];
            *(uint64 *)&wide_2 = vector_5.m256i_i64[2] | vector_6.m256i_i64[2];
            *((uint64 *)&wide_2 + 1) = vector_5.m256i_i64[3] | vector_6.m256i_i64[3];
            *(uint128 *)vector_6.m256i_i8 = wide_1;
            *(uint128 *)&vector_6.m256i_u64[2] = wide_2;
            vector_7 =
                v256_pslld(v256_pmovzxbd(v_punpckldq(v_pshufb(vector_1, (Vec128)0xE0A0602u), v_pshufb(vector_2, (Vec128)0xE0A0602u))), 8);
            *(uint64 *)&wide_3 = vector_7.m256i_i64[0] | vector_4.m256i_i64[0];
            *((uint64 *)&wide_3 + 1) = vector_7.m256i_i64[1] | vector_4.m256i_i64[1];
            *(uint64 *)&wide_4 = vector_7.m256i_i64[2] | vector_4.m256i_i64[2];
            *((uint64 *)&wide_4 + 1) = vector_7.m256i_i64[3] | vector_4.m256i_i64[3];
            *(uint128 *)vector_4.m256i_i8 = wide_3;
            *(uint128 *)&vector_4.m256i_u64[2] = wide_4;
            *(uint64 *)&wide_5 = wide_1 | wide_3;
            *((uint64 *)&wide_5 + 1) = vector_6.m256i_i64[1] | vector_4.m256i_i64[1];
            *(uint128 *)(arg_1 + 4 * value_4) = wide_5;
            *(uint128 *)(arg_1 + 4 * value_4 + 16) = JOIN128(vector_6.m256i_u64[3], wide_2) | JOIN128(vector_4.m256i_u64[3], wide_4);
            value_4 += 8;
        } while (value_5 != value_4);
        if (arg_2 != value_5)
            goto LABEL_5;
    }
    return result;
}

// Writes big endian words.
void br_range_enc32be(uint64 arg_1, uint64 arg_2, uint64 arg_3) {
    uint64 value_1, value_2, value_3, value_5, value_7;
    int64 value_4, value_6;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_9, vector_24;
    Vec256 vector_5, vector_6, vector_7, vector_8, vector_10, vector_11, vector_12, vector_13, vector_14, vector_15, vector_16, vector_17,
        vector_18, vector_19;
    Vec256 vector_20, vector_21, vector_22, vector_23, vector_25, vector_26, vector_27, vector_28, vector_29, vector_30;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20;

    if (arg_3) {
        if (arg_3 < 4 || arg_2 < arg_1 + 4 * arg_3 && arg_1 < arg_2 + 4 * arg_3) {
            value_1 = arg_1;
            value_2 = arg_3;
            value_3 = arg_2;
            goto LABEL_5;
        }
        if (arg_3 >= 0x10) {
            value_6 = 0;
            value_5 = arg_3 & 0xFFFFFFFFFFFFFFF0LL;
            do {
                vector_2 = *(Vec128 *)(arg_2 + 4 * value_6);
                vector_3 = *(Vec128 *)(arg_2 + 4 * value_6 + 16);
                vector_4 = *(Vec128 *)(arg_2 + 4 * value_6 + 32);
                *(Vec128 *)vector_5.m256i_i8 = v_psrld(vector_2, 24);
                *(Vec128 *)&vector_5.m256i_u64[2] = v_psrld(vector_2, 16);
                *(Vec128 *)vector_6.m256i_i8 = v_psrld(vector_2, 8);
                *(Vec128 *)&vector_6.m256i_u64[2] = vector_2;
                vector_7 = v256_pblendd(v256_permd((Vec256)online_crypto_block_aec5a0, vector_5),
                                        v256_permd((Vec256)online_crypto_block_aeae80, vector_6), 204);
                vector_8 = v256_pblendd(v256_permd((Vec256)online_crypto_block_aea360, vector_5),
                                        v256_permd((Vec256)online_crypto_block_aec5c0, vector_6), 204);
                vector_9 = *(Vec128 *)(arg_2 + 4 * value_6 + 48);
                *(Vec128 *)vector_6.m256i_i8 = v_psrld(vector_3, 24);
                *(uint64 *)&wide_1 = vector_8.m256i_i64[0] & 0xFF000000FFLL;
                *((uint64 *)&wide_1 + 1) = vector_8.m256i_i64[1] & 0xFF000000FFLL;
                *(uint64 *)&wide_2 = vector_8.m256i_i64[2] & 0xFF000000FFLL;
                *((uint64 *)&wide_2 + 1) = vector_8.m256i_i64[3] & 0xFF000000FFLL;
                *(uint128 *)vector_8.m256i_i8 = wide_1;
                *(uint128 *)&vector_8.m256i_u64[2] = wide_2;
                *(uint64 *)&wide_3 = vector_7.m256i_i64[0] & 0xFF000000FFLL;
                *((uint64 *)&wide_3 + 1) = vector_7.m256i_i64[1] & 0xFF000000FFLL;
                *(uint64 *)&wide_4 = vector_7.m256i_i64[2] & 0xFF000000FFLL;
                *((uint64 *)&wide_4 + 1) = vector_7.m256i_i64[3] & 0xFF000000FFLL;
                *(uint128 *)vector_7.m256i_i8 = wide_3;
                *(uint128 *)&vector_7.m256i_u64[2] = wide_4;
                vector_10 = v256_packusdw(vector_7, vector_8);
                *(Vec128 *)&vector_6.m256i_u64[2] = v_psrld(vector_3, 16);
                *(Vec128 *)(arg_1 + 4 * value_6) =
                    v_pshufd(v_packuswb(*(Vec128 *)vector_10.m256i_i8, *(Vec128 *)&vector_10.m256i_u64[2]), 216);
                *(Vec128 *)vector_11.m256i_i8 = v_psrld(vector_3, 8);
                *(Vec128 *)&vector_11.m256i_u64[2] = vector_3;
                vector_12 = v256_permd((Vec256)online_crypto_block_aeae80, vector_11);
                vector_13 = v256_pblendd(v256_permd((Vec256)online_crypto_block_aea360, vector_6),
                                         v256_permd((Vec256)online_crypto_block_aec5c0, vector_11), 204);
                vector_14 = v256_pblendd(v256_permd((Vec256)online_crypto_block_aec5a0, vector_6), vector_12, 204);
                *(uint64 *)&wide_5 = vector_13.m256i_i64[0] & 0xFF000000FFLL;
                *((uint64 *)&wide_5 + 1) = vector_13.m256i_i64[1] & 0xFF000000FFLL;
                *(uint64 *)&wide_6 = vector_13.m256i_i64[2] & 0xFF000000FFLL;
                *((uint64 *)&wide_6 + 1) = vector_13.m256i_i64[3] & 0xFF000000FFLL;
                *(uint128 *)vector_13.m256i_i8 = wide_5;
                *(uint128 *)&vector_13.m256i_u64[2] = wide_6;
                *(uint64 *)&wide_7 = vector_14.m256i_i64[0] & 0xFF000000FFLL;
                *((uint64 *)&wide_7 + 1) = vector_14.m256i_i64[1] & 0xFF000000FFLL;
                *(uint64 *)&wide_8 = vector_14.m256i_i64[2] & 0xFF000000FFLL;
                *((uint64 *)&wide_8 + 1) = vector_14.m256i_i64[3] & 0xFF000000FFLL;
                *(uint128 *)vector_14.m256i_i8 = wide_7;
                *(uint128 *)&vector_14.m256i_u64[2] = wide_8;
                vector_15 = v256_packusdw(vector_14, vector_13);
                *(Vec128 *)vector_14.m256i_i8 = v_psrld(vector_4, 24);
                *(Vec128 *)&vector_14.m256i_u64[2] = v_psrld(vector_4, 16);
                *(Vec128 *)(arg_1 + 4 * value_6 + 16) =
                    v_pshufd(v_packuswb(*(Vec128 *)vector_15.m256i_i8, *(Vec128 *)&vector_15.m256i_u64[2]), 216);
                *(Vec128 *)vector_16.m256i_i8 = v_psrld(vector_4, 8);
                *(Vec128 *)&vector_16.m256i_u64[2] = vector_4;
                vector_17 = v256_permd((Vec256)online_crypto_block_aeae80, vector_16);
                vector_18 = v256_pblendd(v256_permd((Vec256)online_crypto_block_aea360, vector_14),
                                         v256_permd((Vec256)online_crypto_block_aec5c0, vector_16), 204);
                vector_19 = v256_pblendd(v256_permd((Vec256)online_crypto_block_aec5a0, vector_14), vector_17, 204);
                *(uint64 *)&wide_9 = vector_18.m256i_i64[0] & 0xFF000000FFLL;
                *((uint64 *)&wide_9 + 1) = vector_18.m256i_i64[1] & 0xFF000000FFLL;
                *(uint64 *)&wide_10 = vector_18.m256i_i64[2] & 0xFF000000FFLL;
                *((uint64 *)&wide_10 + 1) = vector_18.m256i_i64[3] & 0xFF000000FFLL;
                *(uint128 *)vector_18.m256i_i8 = wide_9;
                *(uint128 *)&vector_18.m256i_u64[2] = wide_10;
                *(uint64 *)&wide_11 = vector_19.m256i_i64[0] & 0xFF000000FFLL;
                *((uint64 *)&wide_11 + 1) = vector_19.m256i_i64[1] & 0xFF000000FFLL;
                *(uint64 *)&wide_12 = vector_19.m256i_i64[2] & 0xFF000000FFLL;
                *((uint64 *)&wide_12 + 1) = vector_19.m256i_i64[3] & 0xFF000000FFLL;
                *(uint128 *)vector_19.m256i_i8 = wide_11;
                *(uint128 *)&vector_19.m256i_u64[2] = wide_12;
                vector_20 = v256_packusdw(vector_19, vector_18);
                *(Vec128 *)vector_19.m256i_i8 = v_psrld(vector_9, 24);
                *(Vec128 *)&vector_19.m256i_u64[2] = v_psrld(vector_9, 16);
                *(Vec128 *)(arg_1 + 4 * value_6 + 32) =
                    v_pshufd(v_packuswb(*(Vec128 *)vector_20.m256i_i8, *(Vec128 *)&vector_20.m256i_u64[2]), 216);
                *(Vec128 *)vector_20.m256i_i8 = v_psrld(vector_9, 8);
                *(Vec128 *)&vector_20.m256i_u64[2] = vector_9;
                vector_21 = v256_pblendd(v256_permd((Vec256)online_crypto_block_aec5a0, vector_19),
                                         v256_permd((Vec256)online_crypto_block_aeae80, vector_20), 204);
                vector_22 = v256_pblendd(v256_permd((Vec256)online_crypto_block_aea360, vector_19),
                                         v256_permd((Vec256)online_crypto_block_aec5c0, vector_20), 204);
                *(uint64 *)&wide_13 = vector_22.m256i_i64[0] & 0xFF000000FFLL;
                *((uint64 *)&wide_13 + 1) = vector_22.m256i_i64[1] & 0xFF000000FFLL;
                *(uint64 *)&wide_14 = vector_22.m256i_i64[2] & 0xFF000000FFLL;
                *((uint64 *)&wide_14 + 1) = vector_22.m256i_i64[3] & 0xFF000000FFLL;
                *(uint128 *)vector_22.m256i_i8 = wide_13;
                *(uint128 *)&vector_22.m256i_u64[2] = wide_14;
                *(uint64 *)&wide_15 = vector_21.m256i_i64[0] & 0xFF000000FFLL;
                *((uint64 *)&wide_15 + 1) = vector_21.m256i_i64[1] & 0xFF000000FFLL;
                *(uint64 *)&wide_16 = vector_21.m256i_i64[2] & 0xFF000000FFLL;
                *((uint64 *)&wide_16 + 1) = vector_21.m256i_i64[3] & 0xFF000000FFLL;
                *(uint128 *)vector_21.m256i_i8 = wide_15;
                *(uint128 *)&vector_21.m256i_u64[2] = wide_16;
                vector_23 = v256_packusdw(vector_21, vector_22);
                *(Vec128 *)(arg_1 + 4 * value_6 + 48) =
                    v_pshufd(v_packuswb(*(Vec128 *)vector_23.m256i_i8, *(Vec128 *)&vector_23.m256i_u64[2]), 216);
                value_6 += 16;
            } while (value_5 != value_6);
            if (arg_3 == value_5)
                return;
            if ((arg_3 & 0xC) == 0) {
                value_1 = arg_1 + 4 * value_5;
                value_3 = arg_2 + 4 * value_5;
                value_2 = arg_3 & 0xF;
            LABEL_5:
                value_4 = 0;
                do {
                    vector_1.m128i_i32[0] = *(uint32 *)(value_3 + 4 * value_4);
                    vector_1.m128i_i32[1] = vector_1.m128i_i32[0];
                    vector_1.m128i_i32[2] = vector_1.m128i_i32[0];
                    vector_1.m128i_i32[3] = vector_1.m128i_i32[0];
                    *(uint32 *)(value_1 + 4 * value_4++) = v_pshufb(vector_1, (Vec128)0xC090603u).m128i_u32[0];
                } while (value_2 != value_4);
                return;
            }
        } else {
            value_5 = 0;
        }
        value_7 = arg_3 & 0xFFFFFFFFFFFFFFFCLL;
        value_2 = arg_3 & 3;
        value_1 = arg_1 + 4 * (arg_3 & 0xFFFFFFFFFFFFFFFCLL);
        value_3 = arg_2 + 4 * (arg_3 & 0xFFFFFFFFFFFFFFFCLL);
        do {
            vector_24 = *(Vec128 *)(arg_2 + 4 * value_5);
            *(Vec128 *)vector_25.m256i_i8 = v_psrld(vector_24, 24);
            *(Vec128 *)&vector_25.m256i_u64[2] = v_psrld(vector_24, 16);
            *(Vec128 *)vector_26.m256i_i8 = v_psrld(vector_24, 8);
            *(Vec128 *)&vector_26.m256i_u64[2] = vector_24;
            vector_27 = v256_permd((Vec256)online_crypto_block_aeae80, vector_26);
            vector_28 = v256_pblendd(v256_permd((Vec256)online_crypto_block_aea360, vector_25),
                                     v256_permd((Vec256)online_crypto_block_aec5c0, vector_26), 204);
            vector_29 = v256_pblendd(v256_permd((Vec256)online_crypto_block_aec5a0, vector_25), vector_27, 204);
            *(uint64 *)&wide_17 = vector_28.m256i_i64[0] & 0xFF000000FFLL;
            *((uint64 *)&wide_17 + 1) = vector_28.m256i_i64[1] & 0xFF000000FFLL;
            *(uint64 *)&wide_18 = vector_28.m256i_i64[2] & 0xFF000000FFLL;
            *((uint64 *)&wide_18 + 1) = vector_28.m256i_i64[3] & 0xFF000000FFLL;
            *(uint128 *)vector_28.m256i_i8 = wide_17;
            *(uint128 *)&vector_28.m256i_u64[2] = wide_18;
            *(uint64 *)&wide_19 = vector_29.m256i_i64[0] & 0xFF000000FFLL;
            *((uint64 *)&wide_19 + 1) = vector_29.m256i_i64[1] & 0xFF000000FFLL;
            *(uint64 *)&wide_20 = vector_29.m256i_i64[2] & 0xFF000000FFLL;
            *((uint64 *)&wide_20 + 1) = vector_29.m256i_i64[3] & 0xFF000000FFLL;
            *(uint128 *)vector_25.m256i_i8 = wide_19;
            *(uint128 *)&vector_25.m256i_u64[2] = wide_20;
            vector_30 = v256_packusdw(vector_25, vector_28);
            *(Vec128 *)(arg_1 + 4 * value_5) = v_pshufd(v_packuswb(*(Vec128 *)vector_30.m256i_i8, *(Vec128 *)&vector_30.m256i_u64[2]), 216);
            value_5 += 4LL;
        } while (value_7 != value_5);
        if (arg_3 != value_7)
            goto LABEL_5;
    }
}

// MD5 compression of one block.
int64 br_md5_round(void *pointer_1, int64 arg_1) {
    int value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14;
    int value_15, value_16, value_17, value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27,
        value_28;
    int value_29, value_30, value_31, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40, value_41,
        value_42;
    int value_43, value_44, value_45, value_46, value_47, value_48, value_49, value_50, value_51, value_52, value_53, value_54, value_55,
        value_56;
    int value_57, value_58, value_59, value_60, value_61, value_62, value_63, value_64, value_65, value_66, value_67, value_68, value_69,
        value_70;
    int value_71, value_72, value_73, value_78, value_79, value_81, value_82, value_85, value_87, value_88, value_89, value_90;
    Vec128 vector_1;
    int32 value_74;
    int64 result, value_91, value_92, value_93, value_94, value_95, value_96, value_97;
    uint32 value_75, value_76, value_77, value_80, value_83, value_84, value_86;

    value_1 = AT(uint32, arg_1, 8);
    value_2 = AT(uint32, arg_1, 4);
    value_3 = AT(uint32, arg_1, 12);
    value_4 = *(uint32 *)arg_1 + (value_3 & ~value_2 | value_2 & value_1);
    br_range_dec32le(&value_75, 0x10u, pointer_1);
    value_91 = value_75;
    value_97 = value_76;
    value_5 = value_2 + __ROR4__(value_75 + value_4 - 680876936, 25);
    value_95 = value_84;
    value_6 = value_5 + __ROR4__(value_76 + value_3 + (value_1 & ~value_5 | value_5 & value_2) - 389564586, 20);
    value_94 = value_77;
    value_7 = value_6 + __ROR4__(value_77 + value_1 + (value_2 & ~value_6 | value_6 & value_5) + 606105819, 15);
    value_8 = value_7 + __ROR4__(value_78 + value_2 + (value_5 & ~value_7 | value_7 & value_6) - 1044525330, 10);
    value_9 = value_8 + __ROR4__(value_79 + value_5 + (value_6 & ~value_8 | value_8 & value_7) - 176418897, 25);
    value_96 = value_80;
    value_10 = value_9 + __ROR4__(value_80 + value_6 + (value_7 & ~value_9 | value_9 & value_8) + 1200080426, 20);
    value_11 = value_10 + __ROR4__(value_81 + value_7 + (value_8 & ~value_10 | value_10 & value_9) - 1473231341, 15);
    value_12 = value_11 + __ROR4__(value_82 + value_8 + (value_9 & ~value_11 | value_11 & value_10) - 45705983, 10);
    value_93 = value_83;
    value_13 = value_12 + __ROR4__(value_83 + value_9 + (value_10 & ~value_12 | value_12 & value_11) + 1770035416, 25);
    value_14 = value_13 + __ROR4__(value_84 + value_10 + (value_11 & ~value_13 | value_13 & value_12) - 1958414417, 20);
    value_15 = value_14 + __ROR4__(value_85 + value_11 + (value_12 & ~value_14 | value_14 & value_13) - 42063, 15);
    value_92 = value_86;
    value_16 = value_15 + __ROR4__(value_86 + value_12 + (value_13 & ~value_15 | value_15 & value_14) - 1990404162, 10);
    value_17 = value_16 + __ROR4__(value_87 + value_13 + (value_14 & ~value_16 | value_16 & value_15) + 1804603682, 25);
    value_18 = value_17 + __ROR4__(value_88 + value_14 + (value_15 & ~value_17 | value_17 & value_16) - 40341101, 20);
    value_19 = value_18 + __ROR4__(value_89 + value_15 + (value_16 & ~value_18 | value_18 & value_17) - 1502002290, 15);
    value_20 = value_19 + __ROR4__(value_90 + value_16 + (value_17 & ~value_19 | value_19 & value_18) + 1236535329, 10);
    value_21 = value_20 + __ROR4__(value_76 + value_17 + (value_18 & value_20 | value_19 & ~value_18) - 165796510, 27);
    value_22 = value_21 + __ROR4__(value_81 + value_18 + (value_19 & value_21 | value_20 & ~value_19) - 1069501632, 23);
    value_23 = value_22 + __ROR4__(value_86 + value_19 + (value_20 & value_22 | value_21 & ~value_20) + 643717713, 18);
    value_24 = value_23 + __ROR4__(value_75 + value_20 + (value_21 & value_23 | value_22 & ~value_21) - 373897302, 12);
    value_25 = value_24 + __ROR4__(value_80 + value_21 + (value_22 & value_24 | value_23 & ~value_22) - 701558691, 27);
    value_26 =
        value_25 + __ROR4__((uint32)0x2441453LL + value_85 + value_22 + (uint64)(value_23 & value_25 | value_24 & (uint32)~value_23), 23);
    value_27 = value_26 + __ROR4__(value_90 + value_23 + (value_24 & value_26 | value_25 & ~value_24) - 660478335, 18);
    value_28 = value_27 + __ROR4__(value_79 + value_24 + (value_25 & value_27 | value_26 & ~value_25) - 405537848, 12);
    value_29 = value_28 + __ROR4__(value_84 + value_25 + (value_26 & value_28 | value_27 & ~value_26) + 568446438, 27);
    value_30 = value_29 + __ROR4__(value_89 + value_26 + (value_27 & value_29 | value_28 & ~value_27) - 1019803690, 23);
    value_31 = value_30 + __ROR4__(value_78 + value_27 + (value_28 & value_30 | value_29 & ~value_28) - 187363961, 18);
    value_32 = value_31 + __ROR4__(value_83 + value_28 + (value_29 & value_31 | value_30 & ~value_29) + 1163531501, 12);
    value_33 = value_32 + __ROR4__(value_88 + value_29 + (value_30 & value_32 | value_31 & ~value_30) - 1444681467, 27);
    value_34 = value_33 + __ROR4__(value_77 + value_30 + (value_31 & value_33 | value_32 & ~value_31) - 51403784, 23);
    value_35 = value_34 + __ROR4__(value_82 + value_31 + (value_32 & value_34 | value_33 & ~value_32) + 1735328473, 18);
    value_36 = value_35 + __ROR4__(value_87 + value_32 + (value_33 & value_35 | value_34 & ~value_33) - 1926607734, 12);
    value_37 = value_36 + __ROR4__(value_80 + value_33 + (value_34 ^ value_36 ^ value_35) - 378558, 28);
    value_38 = value_37 + __ROR4__((value_37 ^ value_36 ^ value_35) + value_83 + value_34 - 2022574463, 21);
    value_39 = value_38 + __ROR4__((value_38 ^ value_36 ^ value_37) + value_86 + value_35 + 1839030562, 16);
    value_40 = value_39 + __ROR4__((value_39 ^ value_37 ^ value_38) + value_89 + value_36 - 35309556, 9);
    value_41 = value_40 + __ROR4__(value_76 + value_37 + (value_38 ^ value_40 ^ value_39) - 1530992060, 28);
    value_42 = value_41 + __ROR4__((value_41 ^ value_40 ^ value_39) + value_79 + value_38 + 1272893353, 21);
    value_43 = value_42 + __ROR4__((value_42 ^ value_40 ^ value_41) + value_82 + value_39 - 155497632, 16);
    value_44 = value_43 + __ROR4__((value_43 ^ value_41 ^ value_42) + value_85 + value_40 - 1094730640, 9);
    value_45 = value_44 + __ROR4__(value_88 + value_41 + (value_42 ^ value_44 ^ value_43) + 681279174, 28);
    value_46 = value_45 + __ROR4__((value_45 ^ value_44 ^ value_43) + value_75 + value_42 - 358537222, 21);
    value_47 = value_46 + __ROR4__((value_46 ^ value_44 ^ value_45) + value_78 + value_43 - 722521979, 16);
    value_48 = value_47 + __ROR4__((uint32)0x4881D05LL + (value_47 ^ value_45 ^ value_46) + (uint64)(uint32)(value_81 + value_44), 9);
    value_49 = value_48 + __ROR4__(value_84 + value_45 + (value_46 ^ value_48 ^ value_47) - 640364487, 28);
    value_50 = value_49 + __ROR4__((value_49 ^ value_48 ^ value_47) + value_87 + value_46 - 421815835, 21);
    value_51 = value_50 + __ROR4__((value_50 ^ value_48 ^ value_49) + value_90 + value_47 + 530742520, 16);
    value_52 = __ROR4__((value_51 ^ value_49 ^ value_50) + value_77 + value_48 - 995338651, 9);
    value_53 = value_50 + value_82;
    value_54 = value_51 + value_52;
    value_55 = value_54 + __ROR4__(value_75 + value_49 + (value_51 ^ (value_54 | ~value_50)) - 198630844, 26);
    value_56 = value_51 + value_89;
    value_57 = value_55 + __ROR4__((value_54 ^ (value_55 | ~value_51)) + value_53 + 1126891415, 22);
    value_58 = value_57 + __ROR4__((value_55 ^ (value_57 | ~value_54)) + value_56 - 1416354905, 17);
    value_59 = value_58 + __ROR4__((value_57 ^ (value_58 | ~value_55)) + value_54 + value_80 - 57434055, 11);
    value_60 = value_59 + __ROR4__(value_87 + value_55 + (value_58 ^ (value_59 | ~value_57)) + 1700485571, 26);
    value_61 = value_60 + __ROR4__((value_59 ^ (value_60 | ~value_58)) + value_57 + value_78 - 1894986606, 22);
    value_62 = value_61 + __ROR4__((value_60 ^ (value_61 | ~value_59)) + value_58 + value_85 - 1051523, 17);
    value_63 = value_62 + value_81;
    value_64 = value_62 + __ROR4__((value_61 ^ (value_62 | ~value_60)) + value_59 + value_76 - 2054922799, 11);
    value_65 = value_64 + __ROR4__(value_83 + value_60 + (value_62 ^ (value_64 | ~value_61)) + 1873313359, 26);
    value_66 = value_65 + __ROR4__((value_64 ^ (value_65 | ~value_62)) + value_61 + value_90 - 30611744, 22);
    value_67 = value_64 + value_88;
    value_68 = value_66 + __ROR4__((value_65 ^ (value_66 | ~value_64)) + value_63 - 1560198380, 17);
    value_69 = __ROR4__((value_66 ^ (value_68 | ~value_65)) + value_67 + 1309151649, 11);
    value_70 = value_68 + value_77;
    value_71 = value_68 + value_69;
    value_72 = __ROR4__(value_79 + value_65 + (value_68 ^ (value_71 | ~value_66)) - 145523070, 26);
    vector_1.m128i_i32[0] = value_71 + value_72;
    value_73 = value_71 + value_72 + __ROR4__((value_71 ^ ((value_71 + value_72) | ~value_68)) + value_66 + value_86 - 1120210379, 22);
    value_74 = value_73 + __ROR4__(((value_71 + value_72) ^ (value_73 | ~value_71)) + value_70 + 718787259, 17);
    result = (uint32)(value_74 + __ROR4__((value_73 ^ (value_74 | ~(value_71 + value_72))) + value_71 + value_84 - 343485551, 11));
    vector_1.m128i_i32[1] = result;
    vector_1.m128i_i32[2] = value_74;
    vector_1.m128i_i32[3] = value_73;
    *(Vec128 *)arg_1 = v_paddd(vector_1, *(Vec128 *)arg_1);
    return result;
}

// Starts an MD5 hash.
void *br_md5_init(int64 arg_1) {
    void *result;

    result = &online_crypto_data_a3aa50;
    *(uint64 *)arg_1 = &online_crypto_data_a3aa50;
    AT(uint128, arg_1, 80) = online_crypto_data_349ca50;
    AT(uint64, arg_1, 72) = 0;
    return result;
}

// Feeds data into MD5.
void *br_md5_update(void *pointer_1, uint64 arg_1, int64 arg_2) {
    uint64 value_1, value_3;
    int64 value_2;
    void *result;

    if (arg_2) {
        value_1 = arg_2;
        value_2 = *((uint64 *)pointer_1 + 9) & 0x3FLL;
        do {
            value_3 = 64 - value_2;
            if (64 - value_2 >= value_1)
                value_3 = value_1;
            result = memcpy((char *)pointer_1 + value_2 + 8, (void *)arg_1, value_3);
            *((uint64 *)pointer_1 + 9) += value_3;
            value_2 += value_3;
            if (value_2 == 64) {
                result = (void *)br_md5_round((char *)pointer_1 + 8, (int64)pointer_1 + 80);
                value_2 = 0;
            }
            arg_1 += value_3;
            value_1 -= value_3;
        } while (value_1);
    }
    return result;
}

// Writes the MD5 digest.
int64 br_md5_out(int64 arg_1, int64 arg_2) {
    int64 value_1, result, value_3, value_4;
    uint64 value_2;
    int128 wide_1, wide_2;
    Vec256 dest;
    char *text_1;
    uint128 buffer_1[3];

    value_1 = AT(uint64, arg_1, 72);
    value_2 = value_1 & 0x3F;
    memcpy(&dest, (void *)(arg_1 + 8), value_2);
    wide_1 = AT(uint128, arg_1, 80);
    text_1 = (char *)dest.m256_f32 + value_2 + 1;
    *((uint8 *)dest.m256_f32 + value_2) = 0x80;
    buffer_1[0] = wide_1;
    if (value_2 < 0x38) {
        memset(text_1, 0, 55 - value_2);
    } else {
        memset(text_1, 0, value_2 ^ 0x3F);
        br_md5_round(&dest, buffer_1);
        value_3 = 0;
        wide_2 = 0u;
        memset(&dest, 0, sizeof(dest));
        value_1 = AT(uint64, arg_1, 72);
    }
    value_4 = 8 * value_1;
    br_md5_round(&dest, buffer_1);
    br_range_enc32le(arg_2, buffer_1, 4u);
    return result;
}

// Saves the MD5 state.
int64 br_md5_state(int64 arg_1, int64 arg_2) {
    br_range_enc32le(arg_2, arg_1 + 80, 4u);
    return AT(uint64, arg_1, 72);
}

// Restores the MD5 state.
int64 br_md5_set_state(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    result = br_range_dec32le(arg_1 + 80, 4u, arg_2);
    AT(uint64, arg_1, 72) = arg_3;
    return result;
}

// Reads little endian words.
int64 br_range_dec32le(int64 arg_1, uint64 arg_2, int64 arg_3) {
    int64 result, value_1, value_2, value_4;
    uint64 value_3, value_5;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7;

    if (arg_2) {
        if (arg_2 < 4 || (uint64)(arg_1 - arg_3) < 0x80) {
            value_1 = arg_3;
            value_2 = arg_1;
        LABEL_4:
            value_3 = arg_2;
        LABEL_14:
            result = 0;
            do {
                *(uint32 *)(value_2 + 4 * result) = *(uint32 *)(value_1 + 4 * result);
                ++result;
            } while (value_3 != result);
            return result;
        }
        if (arg_2 >= 0x20) {
            value_4 = 0;
            result = arg_2 & 0xFFFFFFFFFFFFFFE0LL;
            do {
                wide_1 = *(uint128 *)(arg_3 + 4 * value_4 + 16);
                wide_3 = *(uint128 *)(arg_3 + 4 * value_4 + 48);
                wide_2 = *(uint128 *)(arg_3 + 4 * value_4 + 32);
                wide_5 = *(uint128 *)(arg_3 + 4 * value_4 + 80);
                wide_4 = *(uint128 *)(arg_3 + 4 * value_4 + 64);
                wide_7 = *(uint128 *)(arg_3 + 4 * value_4 + 112);
                wide_6 = *(uint128 *)(arg_3 + 4 * value_4 + 96);
                *(uint128 *)(arg_1 + 4 * value_4) = *(uint128 *)(arg_3 + 4 * value_4);
                *(uint128 *)(arg_1 + 4 * value_4 + 16) = wide_1;
                *(uint128 *)(arg_1 + 4 * value_4 + 32) = wide_2;
                *(uint128 *)(arg_1 + 4 * value_4 + 48) = wide_3;
                *(uint128 *)(arg_1 + 4 * value_4 + 64) = wide_4;
                *(uint128 *)(arg_1 + 4 * value_4 + 80) = wide_5;
                *(uint128 *)(arg_1 + 4 * value_4 + 96) = wide_6;
                *(uint128 *)(arg_1 + 4 * value_4 + 112) = wide_7;
                value_4 += 32;
            } while (result != value_4);
            if (arg_2 == result)
                return result;
            if ((arg_2 & 0x1C) == 0) {
                value_1 = arg_3 + 4 * result;
                value_2 = arg_1 + 4 * result;
                arg_2 &= 0x1Fu;
                goto LABEL_4;
            }
        } else {
            result = 0;
        }
        value_5 = arg_2 & 0xFFFFFFFFFFFFFFFCLL;
        value_3 = arg_2 & 3;
        value_1 = arg_3 + 4 * (arg_2 & 0xFFFFFFFFFFFFFFFCLL);
        value_2 = arg_1 + 4 * (arg_2 & 0xFFFFFFFFFFFFFFFCLL);
        do {
            *(uint128 *)(arg_1 + 4 * result) = *(uint128 *)(arg_3 + 4 * result);
            result += 4;
        } while (value_5 != result);
        if (arg_2 != value_5)
            goto LABEL_14;
    }
    return result;
}

// Writes little endian words.
void br_range_enc32le(int64 arg_1, int64 arg_2, uint64 arg_3) {
    int64 value_1, value_3, value_5, value_7;
    uint64 value_2, value_4, value_6;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7;

    if (arg_3) {
        if (arg_3 < 4 || (uint64)(arg_1 - arg_2) < 0x80) {
            value_1 = arg_1;
            value_2 = arg_3;
            value_3 = arg_2;
            goto LABEL_13;
        }
        if (arg_3 >= 0x20) {
            value_5 = 0;
            value_4 = arg_3 & 0xFFFFFFFFFFFFFFE0LL;
            do {
                wide_1 = *(uint128 *)(arg_2 + 4 * value_5 + 16);
                wide_3 = *(uint128 *)(arg_2 + 4 * value_5 + 48);
                wide_2 = *(uint128 *)(arg_2 + 4 * value_5 + 32);
                wide_5 = *(uint128 *)(arg_2 + 4 * value_5 + 80);
                wide_4 = *(uint128 *)(arg_2 + 4 * value_5 + 64);
                wide_7 = *(uint128 *)(arg_2 + 4 * value_5 + 112);
                wide_6 = *(uint128 *)(arg_2 + 4 * value_5 + 96);
                *(uint128 *)(arg_1 + 4 * value_5) = *(uint128 *)(arg_2 + 4 * value_5);
                *(uint128 *)(arg_1 + 4 * value_5 + 16) = wide_1;
                *(uint128 *)(arg_1 + 4 * value_5 + 32) = wide_2;
                *(uint128 *)(arg_1 + 4 * value_5 + 48) = wide_3;
                *(uint128 *)(arg_1 + 4 * value_5 + 64) = wide_4;
                *(uint128 *)(arg_1 + 4 * value_5 + 80) = wide_5;
                *(uint128 *)(arg_1 + 4 * value_5 + 96) = wide_6;
                *(uint128 *)(arg_1 + 4 * value_5 + 112) = wide_7;
                value_5 += 32;
            } while (value_4 != value_5);
            if (arg_3 == value_4)
                return;
            if ((arg_3 & 0x1C) == 0) {
                value_1 = arg_1 + 4 * value_4;
                value_3 = arg_2 + 4 * value_4;
                value_2 = arg_3 & 0x1F;
            LABEL_13:
                value_7 = 0;
                do {
                    *(uint32 *)(value_1 + 4 * value_7) = *(uint32 *)(value_3 + 4 * value_7);
                    ++value_7;
                } while (value_2 != value_7);
                return;
            }
        } else {
            value_4 = 0;
        }
        value_6 = arg_3 & 0xFFFFFFFFFFFFFFFCLL;
        value_2 = arg_3 & 3;
        value_1 = arg_1 + 4 * (arg_3 & 0xFFFFFFFFFFFFFFFCLL);
        value_3 = arg_2 + 4 * (arg_3 & 0xFFFFFFFFFFFFFFFCLL);
        do {
            *(uint128 *)(arg_1 + 4 * value_4) = *(uint128 *)(arg_2 + 4 * value_4);
            value_4 += 4LL;
        } while (value_6 != value_4);
        if (arg_3 != value_6)
            goto LABEL_13;
    }
}

// SHA-1 compression of one block.
Vec128 *br_sha1_round(void *pointer_1, int64 arg_1) {
    int value_1, value_2, value_5, value_7, value_8, value_10, value_11, value_12, value_13, value_14, value_15, value_16, value_17,
        value_19;
    int value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27, value_28, value_30, value_31, value_32, value_33,
        value_34;
    int value_35, value_36, value_37, value_38, value_39, value_40, value_42, value_44, value_45, value_46, value_47, value_48, value_49,
        value_50;
    int value_51, value_52, value_53;
    int32 value_3, value_4, value_9, value_41;
    int64 i;
    uint64 value_6, value_18, value_29, value_43;
    Vec128 vector_1;
    Vec128 *result;
    uint32 buffer_1[80];
    Vec128 *pointer_2;

    value_1 = *(uint32 *)arg_1;
    value_2 = AT(uint32, arg_1, 4);
    value_3 = AT(uint32, arg_1, 8);
    value_4 = AT(uint32, arg_1, 12);
    value_5 = AT(uint32, arg_1, 16);
    pointer_2 = (Vec128 *)arg_1;
    br_range_dec32be(buffer_1, 0x10u, pointer_1);
    for (i = 0; i != 64; ++i)
        buffer_1[i + 16] = __ROR4__(buffer_1[i] ^ buffer_1[i + 2] ^ buffer_1[i + 13] ^ buffer_1[i + 8], 31);
    value_6 = -5;
    do {
        value_7 = buffer_1[value_6 + 5] + value_5 + __ROR4__(value_1, 27) + (value_4 & ~value_2 | value_2 & value_3) + 1518500249;
        value_8 = value_3 & ~value_1;
        value_9 = buffer_1[value_6 + 7] + value_3;
        value_10 = __ROR4__(value_2, 2);
        value_11 = buffer_1[value_6 + 8] + value_10;
        value_5 = __ROR4__(value_7, 2);
        value_12 = __ROR4__(value_7, 27) + buffer_1[value_6 + 6] + value_4 + (value_8 | value_1 & value_10) + 1518500249;
        value_13 = __ROR4__(value_1, 2);
        value_4 = __ROR4__(value_12, 2);
        value_14 = value_10 & ~value_7 | value_7 & value_13;
        value_15 = value_13 & ~value_12;
        value_16 = buffer_1[value_6 + 9] + value_13;
        value_6 += 5LL;
        value_17 = __ROR4__(value_12, 27) + value_14 + value_9 + 1518500249;
        value_3 = __ROR4__(value_17, 2);
        value_2 = __ROR4__(value_17, 27) + (value_15 | value_12 & value_5) + value_11 + 1518500249;
        value_1 = __ROR4__(value_2, 27) + (value_5 & ~value_17 | value_17 & value_4) + value_16 + 1518500249;
    } while (value_6 < 0xF);
    value_18 = 15;
    do {
        value_19 = buffer_1[value_18 + 5] + value_5 + __ROR4__(value_1, 27) + (value_4 ^ value_2 ^ value_3) + 1859775393;
        value_20 = __ROR4__(value_2, 2);
        value_5 = __ROR4__(value_19, 2);
        value_21 = __ROR4__(value_19, 27) + buffer_1[value_18 + 6] + value_4 + (value_20 ^ value_1 ^ value_3) + 1859775393;
        value_22 = __ROR4__(value_1, 2);
        value_4 = __ROR4__(value_21, 2);
        value_23 = value_20 ^ value_22;
        value_24 = buffer_1[value_18 + 8] + value_20;
        value_25 = (value_19 ^ value_23) + buffer_1[value_18 + 7] + value_3;
        value_26 = value_22 ^ value_5;
        value_27 = buffer_1[value_18 + 9] + value_22;
        value_28 = __ROR4__(value_21, 27) + value_25 + 1859775393;
        value_18 += 5LL;
        value_3 = __ROR4__(value_28, 2);
        value_2 = __ROR4__(value_28, 27) + (value_21 ^ value_26) + value_24 + 1859775393;
        value_1 = __ROR4__(value_2, 27) + (value_28 ^ value_5 ^ value_4) + value_27 + 1859775393;
    } while (value_18 < 0x23);
    value_29 = 35;
    do {
        value_30 = __ROR4__(value_2, 2);
        value_31 =
            buffer_1[value_29 + 5] + value_5 + __ROR4__(value_1, 27) + (value_3 & value_4 | value_2 & (value_3 | value_4)) - 1894007588;
        value_5 = __ROR4__(value_31, 2);
        value_32 =
            __ROR4__(value_31, 27) + buffer_1[value_29 + 6] + value_4 + (value_30 & value_3 | value_1 & (value_30 | value_3)) - 1894007588;
        value_33 = __ROR4__(value_1, 2);
        value_4 = __ROR4__(value_32, 2);
        value_34 = value_30 | value_33;
        value_35 = value_30 & value_33;
        value_36 = buffer_1[value_29 + 8] + value_30;
        value_37 = value_32 & (value_33 | value_5);
        value_38 = value_35 | value_31 & value_34;
        value_39 = value_33 & value_5;
        value_40 = buffer_1[value_29 + 9] + value_33;
        value_41 = value_38 + buffer_1[value_29 + 7] + value_3;
        value_29 += 5LL;
        value_42 = __ROR4__(value_32, 27) + value_41 - 1894007588;
        value_3 = __ROR4__(value_42, 2);
        value_2 = __ROR4__(value_42, 27) + (value_39 | value_37) + value_36 - 1894007588;
        value_1 = __ROR4__(value_2, 27) + (value_5 & value_4 | value_42 & (value_5 | value_4)) + value_40 - 1894007588;
    } while (value_29 < 0x37);
    value_43 = 55;
    do {
        value_44 = buffer_1[value_43 + 5] + value_5 + __ROR4__(value_1, 27) + (value_4 ^ value_2 ^ value_3) - 899497514;
        value_45 = __ROR4__(value_2, 2);
        value_5 = __ROR4__(value_44, 2);
        value_46 = __ROR4__(value_44, 27) + buffer_1[value_43 + 6] + value_4 + (value_45 ^ value_1 ^ value_3) - 899497514;
        value_47 = __ROR4__(value_1, 2);
        value_4 = __ROR4__(value_46, 2);
        value_48 = value_45 ^ value_47;
        value_49 = buffer_1[value_43 + 8] + value_45;
        value_50 = (value_44 ^ value_48) + buffer_1[value_43 + 7] + value_3;
        value_51 = value_47 ^ value_5;
        value_52 = buffer_1[value_43 + 9] + value_47;
        value_53 = __ROR4__(value_46, 27) + value_50 - 899497514;
        value_43 += 5LL;
        value_3 = __ROR4__(value_53, 2);
        value_2 = __ROR4__(value_53, 27) + (value_46 ^ value_51) + value_49 - 899497514;
        value_1 = __ROR4__(value_2, 27) + (value_53 ^ value_5 ^ value_4) + value_52 - 899497514;
    } while (value_43 < 0x4B);
    vector_1.m128i_i32[0] = value_1;
    result = pointer_2;
    vector_1.m128i_i32[1] = value_2;
    vector_1.m128i_i32[2] = value_3;
    vector_1.m128i_i32[3] = value_4;
    *pointer_2 = v_paddd(vector_1, *pointer_2);
    result[1].m128i_i32[0] += value_5;
    return result;
}

// Starts a SHA-1 hash.
void *br_sha1_init(int64 arg_1) {
    void *result;

    result = &online_crypto_data_a3aa88;
    *(uint64 *)arg_1 = &online_crypto_data_a3aa88;
    AT(uint32, arg_1, 96) = -1009589776;
    AT(uint128, arg_1, 80) = online_crypto_data_349ca60;
    AT(uint64, arg_1, 72) = 0;
    return result;
}

// Feeds data into SHA-1.
void *br_sha1_update(void *pointer_1, uint64 arg_1, int64 arg_2) {
    uint64 value_1, value_3;
    int64 value_2;
    void *result;

    if (arg_2) {
        value_1 = arg_2;
        value_2 = *((uint64 *)pointer_1 + 9) & 0x3FLL;
        do {
            value_3 = 64 - value_2;
            if (64 - value_2 >= value_1)
                value_3 = value_1;
            result = memcpy((char *)pointer_1 + value_2 + 8, (void *)arg_1, value_3);
            *((uint64 *)pointer_1 + 9) += value_3;
            value_2 += value_3;
            if (value_2 == 64) {
                result = br_sha1_round((char *)pointer_1 + 8, (int64)pointer_1 + 80);
                value_2 = 0;
            }
            arg_1 += value_3;
            value_1 -= value_3;
        } while (value_1);
    }
    return result;
}

// Writes the SHA-1 digest.
int64 br_sha1_out(int64 arg_1, int64 arg_2) {
    int64 value_1, result, value_4;
    uint64 value_2, value_5;
    int value_3, value_6;
    Vec256 dest;
    int128 wide_1, wide_2;
    char *text_1;

    value_1 = AT(uint64, arg_1, 72);
    value_2 = value_1 & 0x3F;
    memcpy(&dest, (void *)(arg_1 + 8), value_2);
    text_1 = (char *)dest.m256_f32 + value_2 + 1;
    wide_2 = AT(uint128, arg_1, 80);
    value_3 = AT(uint32, arg_1, 96);
    *((uint8 *)dest.m256_f32 + value_2) = 0x80;
    value_6 = value_3;
    if (value_2 < 0x38) {
        memset(text_1, 0, 55 - value_2);
    } else {
        memset(text_1, 0, value_2 ^ 0x3F);
        br_sha1_round(&dest, &wide_2);
        value_4 = 0;
        wide_1 = 0u;
        memset(&dest, 0, sizeof(dest));
        value_1 = AT(uint64, arg_1, 72);
    }
    value_5 = swap_bytes64(8 * value_1);
    br_sha1_round(&dest, &wide_2);
    br_range_enc32be(arg_2, &wide_2, 5u);
    return result;
}

// Saves the SHA-1 state.
int64 br_sha1_state(int64 arg_1, int64 arg_2) {
    br_range_enc32be(arg_2, arg_1 + 80, 5u);
    return AT(uint64, arg_1, 72);
}

// Restores the SHA-1 state.
int64 br_sha1_set_state(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    result = br_range_dec32be(arg_1 + 80, 5u, arg_2);
    AT(uint64, arg_1, 72) = arg_3;
    return result;
}

// Starts a SHA-384 hash.
void *br_sha384_init(int64 arg_1) {
    void *result;

    result = &online_crypto_data_a3aac0;
    *(uint64 *)arg_1 = &online_crypto_data_a3aac0;
    AT(Vec256, arg_1, 144) = online_crypto_block_349ca80;
    AT(Vec256, arg_1, 176) = online_crypto_block_349caa0;
    AT(uint64, arg_1, 136) = 0;
    return result;
}

// Feeds data into SHA-384 or SHA-512.
void *br_sha384_update(void *pointer_1, uint64 arg_1, int64 arg_2) {
    int64 value_1, value_3;
    uint64 value_2, value_4;
    void *result;
    char *text_1;

    value_1 = *((uint64 *)pointer_1 + 17);
    result = (void *)(value_1 + arg_2);
    *((uint64 *)pointer_1 + 17) = value_1 + arg_2;
    if (arg_2) {
        value_2 = arg_2;
        value_3 = value_1 & 0x7F;
        text_1 = (char *)pointer_1 + 8;
        do {
            value_4 = 128 - value_3;
            if (128 - value_3 >= value_2)
                value_4 = value_2;
            result = memcpy(&text_1[value_3], (void *)arg_1, value_4);
            value_3 += value_4;
            if (value_3 == 128) {
                result = (void *)br_sha2big_round(text_1, (int64)pointer_1 + 144);
                value_3 = 0;
            }
            arg_1 += value_4;
            value_2 -= value_4;
        } while (value_2);
    }
    return result;
}

// Writes the SHA-384 digest.
int64 br_sha384_out(int64 arg_1, int64 arg_2) {
    int64 result;

    sha2big_out(arg_1, arg_2, 6u);
    return result;
}

// Pads and writes a long SHA-2 digest.
void sha2big_out(int64 arg_1, int64 arg_2, uint32 arg_3) {
    uint64 value_1, value_2;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5;
    Vec256 vector_1, vector_2, dest, vector_3, vector_4;
    char *text_1;
    uint8 buffer_1[64];

    value_1 = AT(uint64, arg_1, 136);
    value_2 = value_1 & 0x7F;
    memcpy(&dest, (void *)(arg_1 + 8), value_2);
    wide_2 = AT(uint128, arg_1, 160);
    wide_1 = AT(uint128, arg_1, 144);
    wide_4 = AT(uint128, arg_1, 192);
    wide_3 = AT(uint128, arg_1, 176);
    text_1 = (char *)dest.m256_f32 + value_2 + 1;
    *((uint8 *)dest.m256_f32 + value_2) = 0x80;
    *(uint128 *)vector_1.m256_f32 = wide_1;
    *(uint128 *)&vector_1.m256_f32[4] = wide_2;
    *(uint128 *)vector_2.m256_f32 = wide_3;
    *(uint128 *)&vector_2.m256_f32[4] = wide_4;
    if (value_2 < 0x70) {
        memset(text_1, 0, 111 - value_2);
    } else {
        memset(text_1, 0, value_2 ^ 0x7F);
        br_sha2big_round(&dest, &vector_1);
        wide_5 = 0u;
        memset(&vector_4, 0, sizeof(vector_4));
        memset(&vector_3, 0, sizeof(vector_3));
        memset(&dest, 0, sizeof(dest));
        value_1 = AT(uint64, arg_1, 136);
    }
    memset(buffer_1, 0, 7);
    buffer_1[7] = value_1 >> 61;
    buffer_1[8] = value_1 >> 53;
    buffer_1[9] = value_1 >> 45;
    buffer_1[10] = value_1 >> 37;
    buffer_1[11] = value_1 >> 29;
    buffer_1[12] = (uint32)value_1 >> 21;
    buffer_1[13] = (uint32)value_1 >> 13;
    buffer_1[14] = (uint32)value_1 >> 5;
    buffer_1[15] = 8 * value_1;
    br_sha2big_round(&dest, &vector_1);
    br_range_enc64be(arg_2, &vector_1, arg_3);
}

// Saves the SHA-384 state.
int64 br_sha384_state(int64 arg_1, int64 arg_2) {
    br_range_enc64be(arg_2, arg_1 + 144, 8);
    return AT(uint64, arg_1, 136);
}

// Restores the SHA-384 state.
int64 br_sha384_set_state(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    result = AS(int64, ((int64 (*)())br_range_dec64be)(arg_1 + 144, 8, arg_2));
    AT(uint64, arg_1, 136) = arg_3;
    return result;
}

// Starts a SHA-512 hash.
void *br_sha512_init(int64 arg_1) {
    void *result;

    result = &online_crypto_data_a3aaf8;
    *(uint64 *)arg_1 = &online_crypto_data_a3aaf8;
    AT(Vec256, arg_1, 144) = online_crypto_block_349cac0;
    AT(Vec256, arg_1, 176) = online_crypto_block_349cae0;
    AT(uint64, arg_1, 136) = 0;
    return result;
}

// Writes the SHA-512 digest.
int64 br_sha512_out(int64 arg_1, int64 arg_2) {
    int64 result;

    sha2big_out(arg_1, arg_2, 8u);
    return result;
}

// SHA-512 compression of one block.
int64 br_sha2big_round(void *pointer_1, int64 arg_1) {
    int64 i, value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_10, value_11, value_12, value_13, value_14;
    int64 value_15, value_16, value_17, value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27,
        result;
    int64 value_28, value_29, value_30, value_31, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40,
        value_41;
    uint64 value_9;
    uint64 *pointer_2;
    uint64 buffer_1[80];
    uint64 *pointer_3;

    br_range_dec64be(buffer_1, 16, pointer_1);
    for (i = 0; i != 64; ++i)
        buffer_1[i + 16] = (__ROR8__(buffer_1[i + 1], 1) ^ __ROR8__(buffer_1[i + 1], 8) ^ (buffer_1[i + 1] >> 7)) + buffer_1[i] +
                           buffer_1[i + 9] + (__ROR8__(buffer_1[i + 14], 19) ^ __ROR8__(buffer_1[i + 14], 61) ^ (buffer_1[i + 14] >> 6));
    value_1 = *(uint64 *)arg_1;
    value_2 = AT(uint64, arg_1, 8);
    value_3 = AT(uint64, arg_1, 16);
    value_4 = AT(uint64, arg_1, 24);
    value_5 = AT(uint64, arg_1, 32);
    value_6 = AT(uint64, arg_1, 40);
    value_7 = AT(uint64, arg_1, 48);
    pointer_3 = (uint64 *)arg_1;
    value_8 = AT(uint64, arg_1, 56);
    value_9 = -8;
    value_41 = value_1;
    value_40 = value_2;
    value_39 = value_3;
    value_38 = value_4;
    value_37 = value_5;
    value_36 = value_6;
    value_35 = value_7;
    value_34 = value_8;
    do {
        value_10 = buffer_1[value_9 + 8] + online_crypto_data_349cb00[value_9 + 8] +
                   (__ROR8__(value_5, 14) ^ __ROR8__(value_5, 18) ^ __ROR8__(value_5, 41)) + value_8 +
                   (value_7 & ~value_5 | value_5 & value_6);
        value_11 = value_10 + value_4;
        value_12 = value_10 + (__ROR8__(value_1, 28) ^ __ROR8__(value_1, 34) ^ __ROR8__(value_1, 39)) +
                   (value_3 & value_2 | value_1 & (value_3 | value_2));
        value_13 = (__ROR8__(value_11, 14) ^ __ROR8__(value_11, 18) ^ __ROR8__(value_11, 41)) + (value_6 & ~value_11 | value_11 & value_5) +
                   buffer_1[value_9 + 9] + online_crypto_data_349cb00[value_9 + 9] + value_7;
        value_14 = value_13 + value_3;
        value_15 = (__ROR8__(value_12, 28) ^ __ROR8__(value_12, 34) ^ __ROR8__(value_12, 39)) +
                   (value_2 & value_1 | value_12 & (value_2 | value_1)) + value_13;
        value_16 = (__ROR8__(value_14, 14) ^ __ROR8__(value_14, 18) ^ __ROR8__(value_14, 41)) +
                   (value_5 & ~value_14 | value_14 & value_11) + buffer_1[value_9 + 10] + online_crypto_data_349cb00[value_9 + 10] +
                   value_6;
        value_17 = value_16 + value_2;
        value_18 = (__ROR8__(value_15, 28) ^ __ROR8__(value_15, 34) ^ __ROR8__(value_15, 39)) +
                   (value_1 & value_12 | value_15 & (value_1 | value_12)) + value_16;
        value_19 = (__ROR8__(value_17, 14) ^ __ROR8__(value_17, 18) ^ __ROR8__(value_17, 41)) +
                   (value_11 & ~value_17 | value_17 & value_14) + buffer_1[value_9 + 11] + online_crypto_data_349cb00[value_9 + 11] +
                   value_5;
        value_20 = value_19 + value_1;
        value_21 = (__ROR8__(value_18, 28) ^ __ROR8__(value_18, 34) ^ __ROR8__(value_18, 39)) +
                   (value_12 & value_15 | value_18 & (value_12 | value_15)) + value_19;
        value_22 = (__ROR8__(value_20, 14) ^ __ROR8__(value_20, 18) ^ __ROR8__(value_20, 41)) +
                   (value_14 & ~value_20 | value_20 & value_17) + buffer_1[value_9 + 12] + online_crypto_data_349cb00[value_9 + 12] +
                   value_11;
        value_8 = value_22 + value_12;
        value_4 = value_22 + (__ROR8__(value_21, 28) ^ __ROR8__(value_21, 34) ^ __ROR8__(value_21, 39)) +
                  (value_15 & value_18 | value_21 & (value_15 | value_18));
        value_23 = (__ROR8__(value_8, 14) ^ __ROR8__(value_8, 18) ^ __ROR8__(value_8, 41)) + (value_17 & ~value_8 | value_8 & value_20) +
                   buffer_1[value_9 + 13] + online_crypto_data_349cb00[value_9 + 13] + value_14;
        value_7 = value_23 + value_15;
        value_3 = value_23 + (__ROR8__(value_4, 28) ^ __ROR8__(value_4, 34) ^ __ROR8__(value_4, 39)) +
                  (value_18 & value_21 | value_4 & (value_18 | value_21));
        value_24 = value_17 + online_crypto_data_349cb00[value_9 + 14] + buffer_1[value_9 + 14];
        value_25 = online_crypto_data_349cb00[value_9 + 15] + buffer_1[value_9 + 15];
        value_9 += 8LL;
        value_26 =
            (__ROR8__(value_7, 14) ^ __ROR8__(value_7, 18) ^ __ROR8__(value_7, 41)) + (value_20 & ~value_7 | value_7 & value_8) + value_24;
        value_6 = value_26 + value_18;
        value_2 = value_26 + (__ROR8__(value_3, 28) ^ __ROR8__(value_3, 34) ^ __ROR8__(value_3, 39)) +
                  (value_21 & value_4 | value_3 & (value_21 | value_4));
        value_27 = (__ROR8__(value_6, 14) ^ __ROR8__(value_6, 18) ^ __ROR8__(value_6, 41)) + (value_8 & ~value_6 | value_6 & value_7) +
                   value_20 + value_25;
        value_5 = value_27 + value_21;
        value_1 = value_27 + (__ROR8__(value_2, 28) ^ __ROR8__(value_2, 34) ^ __ROR8__(value_2, 39)) +
                  (value_4 & value_3 | value_2 & (value_4 | value_3));
    } while (value_9 < 0x48);
    result = value_40 + value_2;
    value_28 = value_39 + value_3;
    value_29 = value_38 + value_4;
    value_30 = value_37 + value_5;
    value_31 = value_36 + value_6;
    value_32 = value_35 + value_7;
    value_33 = value_34 + value_8;
    pointer_2 = pointer_3;
    *pointer_3 = value_41 + value_1;
    pointer_2[1] = result;
    pointer_2[2] = value_28;
    pointer_2[3] = value_29;
    pointer_2[4] = value_30;
    pointer_2[5] = value_31;
    pointer_2[6] = value_32;
    pointer_2[7] = value_33;
    return result;
}

// Writes big endian 64 bit words.
void br_range_enc64be(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 i;

    if (arg_3) {
        for (i = 0; i != arg_3; ++i)
            *(uint64 *)(arg_1 + 8 * i) = swap_bytes64(*(uint64 *)(arg_2 + 8 * i));
    }
}

// Reads big endian 64 bit words.
void br_range_dec64be(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 i;

    if (arg_2) {
        for (i = 0; i != arg_2; ++i)
            *(uint64 *)(arg_1 + 8 * i) = swap_bytes64(*(uint64 *)(arg_3 + 8 * i));
    }
}

// ============================================================================
//  RSA And Big Numbers
// ============================================================================

// Sets the RSA public operation of the client.
int64 br_ssl_client_set_default_rsapub(int64 arg_1) {
    int64 result;

    result = ((void *(*)())br_rsa_public_get_default)(arg_1);
    AT(uint64, arg_1, 3712) = result;
    return result;
}

// Returns the default RSA public function.
void *br_rsa_public_get_default() {
    return br_rsa_i31_public;
}

// RSA public key operation.
int64 br_rsa_i31_public(int64 arg_1, int64 arg_2, int64 arg_3) {
    uint64 value_1;
    int64 result, value_2, value_3, value_4, value_5, value_6;
    uint8 *pointer_1;
    int128 wide_1; // rdx OVERLAPPED
    uint64 value_7;
    uint32 *pointer_2;
    uint8 br_i31_ninv31_2;
    uint32 value_8;
    uint32 buffer_1[542];
    int64 value_9;
    int64 value_10;

    value_1 = AT(uint64, arg_3, 8);
    result = 0;
    if (value_1) {
        pointer_1 = *(uint8 **)arg_3;
        value_2 = 8 * value_1;
        value_3 = 8 * value_1 + 30;
        while (!*pointer_1) {
            ++pointer_1;
            value_3 -= 8;
            value_2 -= 8;
            if (!--value_1)
                return result;
        }
        if (value_1 < 0x201 && arg_2 == value_1) {
            value_4 = 31;
            value_9 = arg_3;
            value_5 = (int64)pointer_1;
            if (value_2 < 31)
                value_4 = value_2;
            value_6 = value_3 - value_4;
            wide_1 = (uint64)value_6;
            *(int128 *)((char *)&wide_1 - 8) = 0x842108421084211uLL;
            value_10 = arg_1;
            value_7 = ((uint64)(((wide_1 * (uint128)0x842108421084211uLL) >> 64) +
                                ((uint64)(value_6 - ((wide_1 * (uint128)0x842108421084211uLL) >> 64)) >> 1)) >>
                       4) +
                      3;
            pointer_2 = &buffer_1[2 * (value_7 >> 1)];
            br_i31_decode(buffer_1, value_5, arg_2);
            br_i31_ninv31_2 = br_i31_ninv31(buffer_1[1]);
            value_8 = br_i31_ninv31_2 & (uint8)br_i31_decode_mod(pointer_2, arg_1, arg_2, buffer_1) & 1;
            ((int64 (*)())br_i31_modpow_opt)(pointer_2, 270 - (value_7 & 0xFFFFFFFFFFFFFFFELL));
            br_i31_encode(value_10, arg_2, pointer_2);
            return value_8;
        }
    }
    return result;
}

// Reads a big number from bytes.
int64 br_i31_decode(uint32 *pointer_1, int64 arg_1, int64 arg_2) {
    int64 value_1, result;
    int value_2;
    uint32 value_3, value_4;

    if (arg_2) {
        value_1 = 1;
        value_2 = 0;
        value_3 = 0;
        do {
            while (1) {
                value_4 = *(uint8 *)(arg_1 + arg_2 - 1);
                value_3 |= value_4 << value_2;
                if (value_2 < 23)
                    break;
                pointer_1[value_1] = value_3 & 0x7FFFFFFF;
                value_3 = value_4 >> ~(uint8)value_2;
                ++value_1;
                value_2 -= 23;
                if (!--arg_2)
                    goto LABEL_6;
            }
            value_2 += 8;
            --arg_2;
        } while (arg_2);
    LABEL_6:
        if (value_2)
            pointer_1[value_1++] = value_3;
    } else {
        value_1 = 1;
    }
    result = br_i31_bit_length((int64)(pointer_1 + 1), value_1 - 1);
    *pointer_1 = result;
    return result;
}

// Returns the encoded bit length of a big number.
int64 br_i31_bit_length(int64 arg_1, int64 arg_2) {
    uint32 value_1, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13;
    int value_2, value_4, value_5;
    bool value_3;

    if (arg_2) {
        value_1 = 0;
        value_2 = 0;
        do {
            value_3 = value_1 == 0;
            if (!value_1)
                value_1 = *(uint32 *)(arg_1 + 4 * arg_2 - 4);
            --arg_2;
            if (value_3)
                value_2 = arg_2;
        } while (arg_2);
        value_4 = 32 * value_2;
    } else {
        value_4 = 0;
        value_1 = 0;
    }
    value_5 = value_4 | (value_1 != 0);
    value_6 = ((value_1 | (0xFFFF - value_1)) >> 27) & 0xFFFFFFF0;
    value_7 = value_1 >> value_6;
    value_8 = (value_7 | (255 - value_7)) >> 31;
    value_9 = value_7 >> (8 * (((value_7 | (255 - value_7)) & 0x80000000) != 0));
    value_10 = (value_9 | (15 - value_9)) >> 31;
    value_11 = value_9 >> (4 * (((value_9 | (15 - value_9)) & 0x80000000) != 0));
    value_12 = (value_5 | value_6) + 8 * value_8 + 4 * value_10 + 2 * ((value_11 | (3 - value_11)) >> 31);
    value_13 = value_11 >> (2 * (((value_11 | (3 - value_11)) & 0x80000000) != 0));
    return ((value_13 | (1 - value_13)) >> 31) + value_12;
}

// Computes the Montgomery inverse constant.
int64 br_i31_ninv31(int arg_1) {
    int value_1;

    value_1 = (2 - arg_1) * (2 - arg_1 * (2 - arg_1));
    return -(arg_1 & 1) &
           (value_1 * (2 - arg_1 * value_1) * (2 - arg_1 * value_1 * (2 - arg_1 * value_1)) *
            (arg_1 * value_1 * (2 - arg_1 * value_1) * (2 - arg_1 * value_1 * (2 - arg_1 * value_1)) + 2147483646)) &
           0x7FFFFFFF;
}

// Reads a number that must be below the modulus.
int64 br_i31_decode_mod(uint32 *pointer_1, int64 arg_1, uint64 arg_2, uint32 *pointer_2) {
    uint64 value_1, value_2, value_3, value_4, value_7, value_14, value_17;
    int value_5, value_6, value_10, value_12, value_15, value_16, value_19;
    uint32 value_8, value_9, value_11, value_18, value_20;
    bool value_13;
    int64 result;
    uint8 *pointer_3;
    uint8 *pointer_4;

    value_1 = (uint32)(*pointer_2 + 31) >> 5;
    value_2 = (uint32)(4 * value_1);
    if (value_2 <= arg_2)
        value_2 = arg_2;
    value_3 = value_2 + 4;
    if (value_3) {
        pointer_3 = (uint8 *)(arg_2 + arg_1 - 1);
        value_4 = 1;
        value_5 = 0;
        value_6 = 0;
        value_7 = 0;
        value_8 = 0;
        do {
            value_9 = 0;
            if (value_7 < arg_2)
                value_9 = *pointer_3;
            value_10 = value_6 | (value_9 << value_5);
            if (value_5 < 23) {
                value_5 += 8;
            } else {
                value_11 = value_10 & 0x7FFFFFFF;
                value_12 = 1;
                if (value_4 <= value_1) {
                    value_11 = (((pointer_2[value_4] - value_11) & ~pointer_2[value_4]) >> 31) |
                               ((int)(pointer_2[value_4] | (value_11 - pointer_2[value_4])) >> 31);
                    value_12 = value_11;
                }
                value_13 = value_11 == 0;
                value_10 = value_9 >> ~(uint8)value_5;
                if (!value_13)
                    value_8 = value_12;
                ++value_4;
                value_5 -= 23;
            }
            ++value_7;
            --pointer_3;
            value_6 = value_10;
        } while (value_3 != value_7);
        pointer_4 = (uint8 *)(arg_2 + arg_1 - 1);
        value_14 = 1;
        value_15 = 0;
        value_16 = 0;
        value_17 = 0;
        value_18 = (value_8 >> 1) | value_8 & 0xFFFFFFFE;
        do {
            value_20 = 0;
            if (value_17 < arg_2)
                value_20 = *pointer_4;
            value_19 = value_16 | (value_20 << value_15);
            if (value_15 < 23) {
                value_15 += 8;
            } else {
                if (value_14 <= value_1)
                    pointer_1[value_14] = value_18 & 0x7FFFFFFF & value_19;
                ++value_14;
                value_19 = value_20 >> ~(uint8)value_15;
                value_15 -= 23;
            }
            ++value_17;
            --pointer_4;
            value_16 = value_19;
        } while (value_3 != value_17);
        result = (value_18 >> 1) & 1;
        *pointer_1 = *pointer_2;
    } else {
        result = 0;
        *pointer_1 = *pointer_2;
    }
    return result;
}

// Windowed modular exponentiation.
int64 br_i31_modpow_opt(char *src, uint8 *pointer_1, int64 arg_1, int *pointer_2, uint32 arg_2, uint64 *pointer_3, uint64 arg_3) {
    uint64 value_1, value_2, value_5, value_7, value_8, value_9, value_10, value_11, value_12, value_17, value_20;
    int64 value_3, value_4, value_6, value_13, value_14, result, value_19, value_22;
    int value_15, value_16, value_23;
    int64 value_18, value_21;
    char *text_1;
    char *text_2;
    char *text_3;
    uint64 *pointer_4;
    uint64 *pointer_5; // rcx OVERLAPPED
    uint64 i;
    uint64 value_24;
    uint32 value_25;
    char *text_4;
    int value_26;
    uint64 *pointer_6;
    bool value_27;
    int value_28;
    int value_29;
    uint32 value_30;
    int value_31;
    uint64 *pointer_7;
    int value_32;
    int value_33;
    int64 value_34;
    uint64 value_35;
    int64 value_36;
    int64 value_37;
    int64 value_38;
    char *text_5;
    int64 value_39;
    int64 value_40;
    uint64 value_41;
    int128 wide_1;
    int128 wide_2;
    int128 wide_3;
    int128 wide_4;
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
    int128 wide_15;
    int128 wide_16;
    int128 wide_17;
    int128 wide_18;
    int128 wide_19;
    int128 wide_20;
    int64 value_42;
    int64 value_43;
    char *text_6;
    int value_44;
    int64 j;
    int64 value_45;
    int64 value_46;
    char *text_7;
    char *text_8;
    char *text_9;
    char *text_10;
    int128 wide_21;
    int128 wide_22;
    int128 wide_23;
    int128 wide_24;
    int128 wide_25;
    int128 wide_26;
    int128 wide_27;
    char *text_11;
    int128 wide_28;
    char *text_12;
    uint32 value_47;
    int64 k;
    uint64 value_48;
    uint64 value_49; // rdx OVERLAPPED
    uint64 value_50;
    uint128 wide_29;
    uint64 value_51;
    int64 m;
    uint64 value_52;
    uint128 wide_30;
    int64 value_53;
    uint64 value_54;
    uint64 value_55;
    uint64 value_56;
    int64 value_57;
    uint64 value_58;
    int64 value_59;
    uint64 value_60;
    char *text_13;
    uint64 value_61;
    uint64 value_62;
    int64 value_63;
    uint64 value_64;
    int64 value_65;
    uint64 ii;
    uint64 value_66;
    int64 value_67;
    int128 wide_31;
    int128 wide_32;
    uint64 value_68;
    uint64 value_69;
    int128 wide_33;
    Vec256 vector_1;
    int128 wide_34;
    int128 wide_35;
    Vec128 vector_2;
    int128 wide_36;
    int128 wide_37;
    Vec128 vector_3;
    Vec128 vector_4;
    Vec128 vector_5;
    Vec128 vector_6;
    Vec256 vector_7;
    int128 wide_38;
    int128 wide_39;
    int128 wide_40;
    Vec256 vector_8;
    int128 wide_41;
    uint64 value_70;
    char *text_14;
    char *text_15;
    int64 value_71;
    int64 value_72;
    int64 value_73;
    uint8 *pointer_8;
    char *text_16;
    int value_74;
    char *text_17;
    int value_75;
    bool value_76;
    int value_77;
    int value_78;
    uint64 n;
    char *srca;
    uint64 value_79;
    int64 value_80;
    char *s;
    uint32 value_81;
    char value_82;
    int64 value_83;
    int64 value_84;
    int64 value_85;
    int value_86;
    int *pointer_9;
    char *text_18;
    uint64 value_87;
    char *text_19;
    uint32 value_88;
    int value_89;
    uint32 value_90;

    value_88 = *pointer_2 + 31;
    value_1 = value_88 >> 5;
    value_2 = value_1 + 1;
    if (value_88 < 0x80 || (value_3 = (uint32)value_2 >> 1, 4 * value_3 > arg_3)) {
        result = 0;
        if (arg_3 > value_1) {
            br_i31_modpow(src, pointer_1, arg_1, pointer_2, arg_2, pointer_3, (char *)pointer_3 + 4 * value_2);
            return 1;
        }
    } else {
        value_81 = value_1 + 1;
        pointer_8 = pointer_1;
        value_79 = (uint32)(*pointer_2 + 31) >> 5;
        if ((uint32)value_2 >> 1) {
            value_4 = (uint32)value_2 >> 1;
            do {
                br_i31_muladd_small(src, 0, pointer_2);
                br_i31_muladd_small(src, 0, pointer_2);
                --value_4;
            } while (value_4);
        }
        value_5 = value_88 >> 5;
        value_6 = value_81 & 0xFFFFFFFE;
        value_7 = arg_3 - value_6;
        if (value_88 >> 5) {
            value_8 = 0;
            do {
                value_13 = value_8 | 1;
                if ((value_8 | 1) == value_79) {
                    value_14 = (uint32)(4 * value_79);
                    value_10 = *(uint32 *)((char *)pointer_2 + value_14);
                    value_11 = *(uint32 *)&src[value_14];
                    value_9 = value_8 + 2;
                } else {
                    value_9 = value_8 + 2;
                    value_10 = (uint32)pointer_2[value_13] + ((uint64)(uint32)pointer_2[value_8 + 2] << 31);
                    value_11 = *(uint32 *)&src[4 * value_13] + ((uint64) * (uint32 *)&src[4 * value_8 + 8] << 31);
                }
                value_12 = value_8 >> 1;
                pointer_3[value_12] = value_10;
                pointer_3[value_3 + value_12] = value_11;
                value_8 = value_9;
            } while (value_9 < value_79);
        }
        text_1 = (char *)&pointer_3[value_6];
        value_15 = 5;
        pointer_9 = pointer_2;
        text_16 = src;
        srca = text_1;
        if (value_3 + (uint64)(uint32)(32 * value_3) <= value_7 || (value_15 = 4, value_3 + (uint64)(uint32)(16 * value_3) <= value_7) ||
            (value_15 = 3, 9 * value_3 <= value_7) || (value_15 = 2, 5 * value_3 <= value_7)) {
            value_19 = arg_2;
            value_20 = (uint32)(8 * value_3);
            text_2 = &text_1[value_20];
            value_87 = value_20;
            text_3 = &text_2[value_20];
            s = text_2;
            value_21 = value_19 * (value_19 * *pointer_3 + 2);
            LOW8(value_19) = 62;
            value_84 = _bzhi_u64(value_21, value_19);
            memcpy(&text_2[value_20], &pointer_3[value_3], value_20);
            value_86 = value_15;
            value_22 = (uint32)(1 << value_15) - 2LL;
            pointer_4 = &pointer_3[5 * value_3];
            do {
                br_i62_montymul(pointer_4, text_3, &pointer_3[value_3], pointer_3, value_3, value_84);
                pointer_4 = (uint64 *)((char *)pointer_4 + value_87);
                text_3 += value_87;
                --value_22;
            } while (value_22);
            src = text_16;
            value_5 = value_79;
            value_18 = value_84;
            value_82 = 1;
        } else {
            value_16 = arg_2;
            value_17 = (uint32)(8 * value_3);
            s = &text_1[value_17];
            LOW8(value_16) = 62;
            value_18 = _bzhi_u64(arg_2 * (arg_2 * *pointer_3 + 2LL), value_16);
            memcpy(&text_1[value_17], &pointer_3[value_3], value_17);
            value_86 = 1;
            value_82 = 0;
        }
        text_15 = src + 4;
        value_23 = *pointer_9;
        *(uint32 *)src = *pointer_9;
        memset(src + 4, 0, ((uint32)(value_23 + 31) >> 3) & 0xFFFFFFFC);
        *(uint32 *)&src[4 * ((uint32)(*pointer_9 + 31) >> 5)] = 1;
        br_i31_muladd_small(src, 0, pointer_9);
        if ((value_5 & 1) != 0)
            br_i31_muladd_small(src, 0, pointer_9);
        pointer_5 = pointer_3;
        value_85 = value_18;
        if ((uint32)value_5) {
            for (i = 0; i < value_5; i += 2LL) {
                if (value_5 - 1 == i)
                    value_24 = *(uint32 *)&src[4 * value_5];
                else
                    value_24 = *(uint32 *)&src[4 * i + 4] + ((uint64) * (uint32 *)&src[4 * i + 8] << 31);
                pointer_3[value_3 + i / 2] = value_24;
            }
        }
        value_25 = value_88;
        text_4 = (char *)&pointer_3[value_3];
        if (arg_1) {
            value_26 = 0;
            value_90 = 0;
            value_71 = value_3;
            n = (uint32)(8 * value_3);
            text_19 = &srca[n];
            value_74 = _bzhi_u32(-1, value_86);
            text_14 = (char *)pointer_3 + (uint32)(32 * value_3);
            value_80 = (uint32)value_3 & 0xFFFFFFF0;
            value_83 = (uint32)value_3 & 0xFFFFFFFC;
            value_72 = value_81 >> 5 << 7;
            pointer_6 = &pointer_3[3 * value_3 + 12];
            text_18 = (char *)pointer_3 + n + 96;
            text_17 = (char *)pointer_3 + (uint32)(16 * value_3) + 96;
            value_27 = 1;
            do {
                if (value_26 < value_86) {
                    if (!value_27) {
                        value_31 = 0;
                        value_33 = value_26;
                        value_73 = (uint32)(1 << value_26);
                        arg_1 = 0;
                        value_89 = _bzhi_u32(value_90, value_26);
                        if (value_26 <= 0)
                            goto LABEL_40;
                        goto LABEL_37;
                    }
                    --arg_1;
                    value_26 += 8;
                    value_28 = *pointer_8++;
                    value_90 = value_28 | (value_90 << 8);
                }
                value_29 = value_26 - value_86;
                value_30 = value_90 >> value_29;
                value_31 = value_29;
                value_26 = value_86;
                value_89 = value_74 & value_30;
                value_73 = (uint32)(1 << value_86);
            LABEL_37:
                pointer_7 = &pointer_5[value_3];
                value_32 = value_26;
                value_75 = value_31;
                value_77 = value_26;
                do {
                    br_i62_montymul(srca, pointer_7, pointer_7, pointer_5, value_71, value_85);
                    memcpy(pointer_7, srca, n);
                    pointer_5 = pointer_3;
                    --value_32;
                } while (value_32);
                value_3 = value_71;
                value_31 = value_75;
                value_33 = value_77;
            LABEL_40:
                text_4 = (char *)&pointer_5[value_3];
                value_78 = value_31;
                if (value_82) {
                    memset(s, 0, n);
                    pointer_5 = pointer_3;
                    if (value_33) {
                        value_34 = value_73;
                        if ((uint32)value_73 < 3)
                            value_34 = 2;
                        value_35 = value_34 * n;
                        value_36 = value_34;
                        value_37 = (int64)&s[n + 96];
                        value_38 = 1;
                        value_76 = &srca[n + n] < text_14 && text_19 < &text_19[value_35];
                        text_5 = &s[n];
                        while (!value_3) {
                        LABEL_45:
                            ++value_38;
                            value_37 += n;
                            text_5 += n;
                            if (value_38 == value_36)
                                goto LABEL_69;
                        }
                        if (value_76 || value_88 < 0xE0) {
                            value_39 = 0;
                        } else {
                            if (value_88 >= 0x3E0) {
                                value_41 = 0;
                                do {
                                    if (value_38 == value_89) {
                                        wide_1 = *(uint128 *)(value_37 + value_41 - 96);
                                        wide_2 = *(uint128 *)(value_37 + value_41 - 96 + 16);
                                        wide_3 = *(uint128 *)(value_37 + value_41 - 64);
                                        wide_4 = *(uint128 *)(value_37 + value_41 - 64 + 16);
                                        wide_5 = *(uint128 *)(value_37 + value_41 - 32);
                                        wide_6 = *(uint128 *)(value_37 + value_41 - 32 + 16);
                                        wide_7 = AT(uint128, value_37, value_41);
                                        wide_8 = *(uint128 *)(value_37 + value_41 + 16);
                                    } else {
                                        wide_1 = 0u;
                                        wide_2 = 0u;
                                        wide_3 = 0u;
                                        wide_4 = 0u;
                                        wide_5 = 0u;
                                        wide_6 = 0u;
                                        wide_7 = 0u;
                                        wide_8 = 0u;
                                    }
                                    *(uint64 *)&wide_9 = wide_1 | pointer_6[value_41 / 8 - 12];
                                    *((uint64 *)&wide_9 + 1) = *((uint64 *)&wide_1 + 1) | pointer_6[value_41 / 8 - 11];
                                    *(uint64 *)&wide_10 = wide_2 | pointer_6[value_41 / 8 - 10];
                                    *((uint64 *)&wide_10 + 1) = *((uint64 *)&wide_2 + 1) | pointer_6[value_41 / 8 - 9];
                                    *(uint64 *)&wide_11 = wide_3 | pointer_6[value_41 / 8 - 8];
                                    *((uint64 *)&wide_11 + 1) = *((uint64 *)&wide_3 + 1) | pointer_6[value_41 / 8 - 7];
                                    *(uint64 *)&wide_12 = wide_4 | pointer_6[value_41 / 8 - 6];
                                    *((uint64 *)&wide_12 + 1) = *((uint64 *)&wide_4 + 1) | pointer_6[value_41 / 8 - 5];
                                    *(uint64 *)&wide_13 = wide_5 | pointer_6[value_41 / 8 - 4];
                                    *((uint64 *)&wide_13 + 1) = *((uint64 *)&wide_5 + 1) | pointer_6[value_41 / 8 - 3];
                                    *(uint64 *)&wide_14 = wide_6 | pointer_6[value_41 / 8 - 2];
                                    *((uint64 *)&wide_14 + 1) = *((uint64 *)&wide_6 + 1) | pointer_6[value_41 / 8 - 1];
                                    *(uint64 *)&wide_15 = wide_7 | pointer_6[value_41 / 8];
                                    *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_7 + 1) | pointer_6[value_41 / 8 + 1];
                                    *(uint64 *)&wide_16 = wide_8 | pointer_6[value_41 / 8 + 2];
                                    *((uint64 *)&wide_16 + 1) = *((uint64 *)&wide_8 + 1) | pointer_6[value_41 / 8 + 3];
                                    *(uint128 *)&pointer_6[value_41 / 8 - 12] = wide_9;
                                    *(uint128 *)&pointer_6[value_41 / 8 - 10] = wide_10;
                                    *(uint128 *)&pointer_6[value_41 / 8 - 8] = wide_11;
                                    *(uint128 *)&pointer_6[value_41 / 8 - 6] = wide_12;
                                    *(uint128 *)&pointer_6[value_41 / 8 - 4] = wide_13;
                                    *(uint128 *)&pointer_6[value_41 / 8 - 2] = wide_14;
                                    *(uint128 *)&pointer_6[value_41 / 8] = wide_15;
                                    *(uint128 *)&pointer_6[value_41 / 8 + 2] = wide_16;
                                    value_41 += 128LL;
                                } while (value_72 != value_41);
                                if ((uint32)value_3 == (uint32)value_80)
                                    goto LABEL_45;
                                value_39 = value_80;
                                value_40 = value_80;
                                if ((value_81 & 0x18) == 0)
                                    goto LABEL_67;
                            } else {
                                value_40 = 0;
                            }
                            do {
                                if (value_38 == value_89) {
                                    wide_17 = *(uint128 *)&text_5[8 * value_40];
                                    wide_18 = *(uint128 *)&text_5[8 * value_40 + 16];
                                } else {
                                    wide_17 = 0u;
                                    wide_18 = 0u;
                                }
                                *(uint64 *)&wide_19 = wide_17 | *(uint64 *)&text_19[8 * value_40];
                                *((uint64 *)&wide_19 + 1) = *((uint64 *)&wide_17 + 1) | *(uint64 *)&text_19[8 * value_40 + 8];
                                *(uint64 *)&wide_20 = wide_18 | *(uint64 *)&text_19[8 * value_40 + 16];
                                *((uint64 *)&wide_20 + 1) = *((uint64 *)&wide_18 + 1) | *(uint64 *)&text_19[8 * value_40 + 24];
                                *(uint128 *)&text_19[8 * value_40] = wide_19;
                                *(uint128 *)&text_19[8 * value_40 + 16] = wide_20;
                                value_40 += 4;
                            } while (value_83 != value_40);
                            value_39 = value_83;
                            if ((uint32)value_3 == (uint32)value_83)
                                goto LABEL_45;
                        }
                        do {
                        LABEL_67:
                            if (value_38 == value_89)
                                value_42 = *(uint64 *)&text_5[8 * value_39];
                            else
                                value_42 = 0;
                            *(uint64 *)&text_19[8 * value_39++] |= value_42;
                        } while (value_3 != value_39);
                        goto LABEL_45;
                    }
                }
            LABEL_69:
                br_i62_montymul(srca, text_4, s, pointer_5, value_3, value_85);
                value_25 = value_88;
                value_43 = value_83;
                text_6 = text_17;
                value_44 = value_89;
                if (value_3) {
                    if (value_88 < 0xE0) {
                        for (j = 0; j != value_3; ++j) {
                        LABEL_86:
                            text_12 = &srca[8 * j];
                            if (!value_44)
                                text_12 = &text_4[8 * j];
                            *(uint64 *)&text_4[8 * j] = *(uint64 *)text_12;
                        }
                        goto LABEL_32;
                    }
                    if (value_88 >= 0x3E0) {
                        value_46 = 0;
                        do {
                            text_7 = &text_6[value_46];
                            text_8 = &text_6[value_46 - 96];
                            text_9 = &text_6[value_46 - 64];
                            text_10 = &text_17[value_46 - 32];
                            if (!value_44) {
                                text_10 = &text_18[value_46 - 32];
                                text_7 = &text_18[value_46];
                                text_8 = (char *)pointer_3 + n + value_46;
                                text_9 = &text_18[value_46 - 64];
                            }
                            value_44 = value_89;
                            wide_22 = *((uint128 *)text_9 + 1);
                            wide_21 = *(uint128 *)text_9;
                            wide_23 = *((uint128 *)text_8 + 1);
                            wide_25 = *((uint128 *)text_10 + 1);
                            wide_24 = *(uint128 *)text_10;
                            wide_27 = *((uint128 *)text_7 + 1);
                            wide_26 = *(uint128 *)text_7;
                            text_6 = text_17;
                            *(uint128 *)((char *)pointer_3 + n + value_46) = *(uint128 *)text_8;
                            *(uint128 *)((char *)pointer_3 + n + value_46 + 16) = wide_23;
                            *(uint128 *)&text_18[value_46 - 64] = wide_21;
                            *(uint128 *)&text_18[value_46 - 48] = wide_22;
                            *(uint128 *)&text_18[value_46 - 32] = wide_24;
                            *(uint128 *)&text_18[value_46 - 16] = wide_25;
                            *(uint128 *)&text_18[value_46] = wide_26;
                            *(uint128 *)&text_18[value_46 + 16] = wide_27;
                            value_46 += 128;
                        } while (value_72 != value_46);
                        value_25 = value_88;
                        value_43 = value_83;
                        if ((uint32)value_3 == (uint32)value_80)
                            goto LABEL_32;
                        j = value_80;
                        value_45 = value_80;
                        if ((value_81 & 0x18) == 0)
                            goto LABEL_86;
                    } else {
                        value_45 = 0;
                    }
                    do {
                        text_11 = &srca[8 * value_45];
                        if (!value_44)
                            text_11 = &text_4[8 * value_45];
                        wide_28 = *((uint128 *)text_11 + 1);
                        *(uint128 *)&text_4[8 * value_45] = *(uint128 *)text_11;
                        *(uint128 *)&text_4[8 * value_45 + 16] = wide_28;
                        value_45 += 4;
                    } while (value_43 != value_45);
                    j = value_43;
                    if ((uint32)value_3 == (uint32)value_43)
                        goto LABEL_32;
                    goto LABEL_86;
                }
            LABEL_32:
                value_26 = value_78;
                value_27 = arg_1 != 0;
                pointer_5 = pointer_3;
            } while (arg_1 != 0 || value_78 > 0);
        }
        value_47 = value_25;
        if (value_3) {
            for (k = 0; k != value_3; ++k) {
                value_48 = pointer_5[value_3];
                value_50 = *pointer_5;
                *(uint128 *)(&pointer_5 - 1) = value_48 * 4 * value_85;
                wide_29 = value_49 * (uint128)value_50 + 4 * value_48;
                value_51 = ((uint64)wide_29 >> 62) + 4LL * *((uint64 *)&wide_29 + 1);
                if (value_3 != 1) {
                    for (m = 1; m != value_3; ++m) {
                        value_52 = pointer_5[m];
                        *(uint128 *)(&pointer_5 - 1) = value_49;
                        wide_30 =
                            (uint64)(4LL * *(uint64 *)&text_4[8 * m]) + (value_51 & 0xFFFFFFFFFFFFFFFCLL) + value_49 * (uint128)value_52;
                        *(uint64 *)&text_4[8 * m - 8] = (uint64)wide_30 >> 2;
                        value_51 = ((uint64)wide_30 >> 62) + 4LL * *((uint64 *)&wide_30 + 1);
                    }
                }
                *(uint64 *)&text_4[8 * value_3 - 8] = value_51 >> 2;
            }
            value_53 = (uint32)(8 * value_3);
            value_54 = 0;
            value_55 = 0;
            do {
                value_56 = pointer_5[value_55 / 8] + value_54;
                value_57 = *(uint64 *)((char *)pointer_5 + value_53 + value_55);
                value_55 += 8LL;
                value_58 = value_57 - value_56;
                value_54 = value_58 >> 63;
            } while (value_53 != value_55);
            value_59 = (uint32)(8 * value_3);
            value_60 = 0;
            LOW8(value_58) = 62;
            text_13 = (char *)pointer_5 + value_59;
            value_61 = (uint32)(value_54 - 1) | ((uint64)(uint32)(value_54 - 1) << 32);
            value_62 = 0;
            do {
                value_63 = *(uint64 *)&text_13[value_62];
                value_64 = value_63 - (pointer_5[value_62 / 8] + value_60);
                value_65 = _bzhi_u64(value_61 & value_64, value_58);
                value_60 = value_64 >> 63;
                *(uint64 *)&text_13[value_62] = value_63 & ~value_61 | value_65;
                value_62 += 8LL;
            } while (value_59 != value_62);
        }
        result = 1;
        if ((uint32)value_79) {
            if (value_47 < 0x3E0) {
                ii = 0;
                goto LABEL_120;
            }
            value_66 = (4 * value_79 - 4) & 0xFFFFFFFFFFFFFFF8LL;
            if (text_15 < (char *)&pointer_3[value_3 + 1] + value_66 && text_4 < &text_16[value_66 + 12]) {
                for (ii = 0; ii < value_79; ii += 2LL) {
                LABEL_120:
                    value_70 = *(uint64 *)&text_4[4 * ii];
                    *(uint32 *)&text_16[4 * ii + 4] = *(uint32 *)&text_4[4 * ii] & 0x7FFFFFFF;
                    if (ii + 1 < value_79)
                        *(uint32 *)&text_16[4 * ii + 8] = value_70 >> 31;
                }
                return result;
            }
            value_67 = 5;
            *(uint64 *)&wide_31 = value_79;
            *((uint64 *)&wide_31 + 1) = value_79;
            LOW32(wide_32) = 0x7FFFFFFF;
            DWORD1(wide_32) = 0x7FFFFFFF;
            DWORD2(wide_32) = 0x7FFFFFFF;
            HIGH32(wide_32) = 0x7FFFFFFF;
            value_68 = (((value_79 - 1) >> 1) + 1) & 0xFFFFFFFFFFFFFFFCLL;
            ii = 2 * value_68;
            value_69 = value_68;
            wide_33 = wide_31 | block_ab8b60;
            *(uint64 *)&wide_34 = value_79 | 0x8000000000000000LL;
            *((uint64 *)&wide_34 + 1) = value_79 | 0x8000000000000000LL;
            *(uint64 *)&wide_35 = value_79 | 0x8000000000000000LL;
            *((uint64 *)&wide_35 + 1) = value_79 | 0x8000000000000000LL;
            *(uint128 *)vector_1.m256i_i8 = wide_34;
            *(uint128 *)&vector_1.m256i_u64[2] = wide_35;
            do {
                wide_36 = *(uint128 *)&text_4[4 * value_67 - 4];
                vector_2 = *(Vec128 *)&text_4[4 * value_67 - 20];
                wide_37 = *(uint128 *)&PUT_DOWN(v_shufps(vector_2, *(Vec128 *)&text_4[4 * value_67 - 4], 136)) & wide_32;
                vector_3 = (Vec128)(uint64)(value_67 - 4);
                *(uint32 *)&text_16[4 * value_67 - 16] = wide_37;
                *(uint32 *)&text_16[4 * value_67 - 8] = DWORD1(wide_37);
                *(uint32 *)&text_16[4 * value_67] = DWORD2(wide_37);
                *(uint32 *)&text_16[4 * value_67 + 8] = HIGH32(wide_37);
                if ((v_pcmpgtq((Vec128)wide_33, (Vec128)(*(uint128 *)&vector_3 ^ block_ab8b60)).m128i_u8[0] & 1) != 0)
                    *(uint32 *)&text_16[4 * value_67 - 12] = vector_2.m128_u64[0] >> 31;
                vector_4 = v_punpcklqdq(vector_3, (Vec128)(uint64)(value_67 - 2));
                vector_5 = vector_4;
                vector_6 = v_punpcklqdq((Vec128)(uint64)value_67, (Vec128)(uint64)(value_67 + 2));
                if ((v_pcmpgtq((Vec128)wide_33, (Vec128)(*(uint128 *)&vector_4 ^ block_ab8b60)).m128i_i8[8] & 1) != 0)
                    *(uint32 *)&text_16[4 * value_67 - 4] = vector_2.m128_u64[1] >> 31;
                *(uint64 *)&wide_38 = vector_4.m128i_i64[0] ^ 0x8000000000000000LL;
                *((uint64 *)&wide_38 + 1) = vector_5.m128i_i64[1] ^ 0x8000000000000000LL;
                *(uint64 *)&wide_39 = vector_6.m128i_i64[0] ^ 0x8000000000000000LL;
                *((uint64 *)&wide_39 + 1) = vector_6.m128i_i64[1] ^ 0x8000000000000000LL;
                *(uint128 *)vector_7.m256i_i8 = wide_38;
                *(uint128 *)&vector_7.m256i_u64[2] = wide_39;
                wide_40 = wide_36;
                vector_8 = v256_pcmpgtq(vector_1, vector_7);
                wide_41 = *(uint128 *)&vector_8.m256i_u64[2];
                *(uint128 *)vector_8.m256i_i8 = *(uint128 *)&vector_8.m256i_u64[2];
                if ((vector_8.m256i_i8[0] & 1) != 0)
                    *(uint32 *)&text_16[4 * value_67 + 4] = (uint64)wide_40 >> 31;
                if ((BYTE8(wide_41) & 1) != 0)
                    *(uint32 *)&text_16[4 * value_67 + 12] = *((uint64 *)&wide_40 + 1) >> 31;
                value_67 += 8;
                value_69 -= 4LL;
            } while (value_69);
            if (((value_79 - 1) >> 1) + 1 != value_68)
                goto LABEL_120;
        }
    }
    return result;
}

// Montgomery multiplication on 62 bit limbs.
uint64 br_i62_montymul(uint64 *pointer_1, int64 arg_1, uint64 *pointer_2, uint64 *pointer_3, uint64 arg_2, int64 arg_3) {
    int64 value_1, value_4, value_5;
    uint64 result, value_2, value_3;
    int128 wide_1; // rax OVERLAPPED
    uint64 value_6;
    int64 value_7;
    int64 value_8;
    int64 value_9;
    uint128 wide_2;
    int64 value_10;
    uint128 wide_3;
    uint128 wide_4;
    uint128 wide_5;
    int64 value_11;
    int128 wide_6;
    uint64 value_12;
    uint64 value_13;
    int64 value_14;
    uint64 value_15;
    int64 value_16;
    uint64 value_17;
    uint64 value_18;
    int64 value_19;
    int64 value_20;
    uint64 value_21;
    int64 value_22;
    uint64 value_23;
    int64 value_24;
    int64 value_25;

    value_1 = arg_2 - 1;
    memset(pointer_1, 0, 8 * arg_2);
    result = arg_2 - 1;
    if (arg_2) {
        value_2 = value_1 & 0xFFFFFFFFFFFFFFFCLL;
        value_3 = 0;
        value_4 = 0;
        value_5 = 4 * arg_3;
        value_25 = 4 * arg_3;
        while (1) {
            value_24 = value_4;
            value_23 = value_3;
            *(uint64 *)&wide_1 = 4LL * *(uint64 *)(arg_1 + 8 * value_4);
            *(int128 *)((char *)&wide_1 + 8) = *pointer_2;
            wide_1 = (uint64)wide_1;
            value_6 = ((uint64)(value_5 * *pointer_1) * (uint128)*pointer_3 +
                       JOIN128((*(int128 *)((char *)&wide_1 + 8) * (uint128)(uint64)wide_1) >> 64, 0) + (uint64)(4LL * *pointer_1)) >>
                      64;
            if (value_2)
                break;
            value_11 = 1;
            if (arg_2 > 1)
                goto LABEL_10;
        LABEL_3:
            LOW8(wide_1) = 62;
            value_5 = value_25;
            value_3 = (value_6 + value_23) >> 62;
            pointer_1[arg_2 - 1] = _bzhi_u64(value_6 + value_23, wide_1);
            value_4 = value_24 + 1;
            if (value_24 + 1 == arg_2) {
                value_13 = 0;
                value_14 = 0;
                do {
                    value_15 = pointer_3[value_14] + value_13;
                    value_16 = pointer_1[value_14++];
                    value_17 = value_16 - value_15;
                    value_13 = value_17 >> 63;
                } while (arg_2 != value_14);
                value_18 = 0;
                LOW8(value_17) = 62;
                result = -((uint32)value_13 ^ 1 | (uint32)value_3) | ((uint64) - ((uint32)value_13 ^ 1 | (uint32)value_3) << 32);
                value_19 = 0;
                do {
                    value_20 = pointer_1[value_19];
                    value_21 = value_20 - (pointer_3[value_19] + value_18);
                    value_22 = _bzhi_u64(result & value_21, value_17);
                    value_18 = value_21 >> 63;
                    pointer_1[value_19++] = value_20 & ~result | value_22;
                } while (arg_2 != value_19);
                return result;
            }
        }
        value_7 = 4;
        do {
            value_8 = value_7;
            value_9 = 4LL * pointer_1[value_7 - 3];
            wide_2 = (uint64)wide_1 * (uint128)pointer_2[value_7 - 3] + JOIN128((0 * (uint128)pointer_3[value_7 - 3]) >> 64, 4 * value_6);
            value_10 = pointer_1[value_7 - 2];
            pointer_1[value_8 - 4] = (uint64)(value_9 + wide_2) >> 2;
            wide_3 = (uint64)wide_1 * (uint128)pointer_2[value_8 - 2] + JOIN128((0 * (uint128)pointer_3[value_8 - 2]) >> 64, 0) +
                     (uint64)(4 * value_10) +
                     JOIN128((uint64)((JOIN128(value_6 >> 62, value_9) + wide_2) >> 64) >> 62,
                             4 * ((JOIN128(value_6 >> 62, value_9) + wide_2) >> 64));
            pointer_1[value_8 - 3] = (uint64)wide_3 >> 2;
            wide_4 = (uint64)wide_1 * (uint128)pointer_2[value_8 - 1] + JOIN128((0 * (uint128)pointer_3[value_8 - 1]) >> 64, 0) +
                     (uint64)(4LL * pointer_1[value_8 - 1]) + JOIN128(*((uint64 *)&wide_3 + 1) >> 62, 4LL * *((uint64 *)&wide_3 + 1));
            pointer_1[value_8 - 2] = (uint64)wide_4 >> 2;
            wide_5 = JOIN128((((uint64)wide_1 * (uint128)pointer_2[value_8]) >> 64) + ((0 * (uint128)pointer_3[value_8]) >> 64),
                             (uint64)wide_1 * pointer_2[value_8]) +
                     (uint64)(4LL * pointer_1[value_8]) + JOIN128(*((uint64 *)&wide_4 + 1) >> 62, 4LL * *((uint64 *)&wide_4 + 1));
            value_6 = *((uint64 *)&wide_5 + 1);
            value_7 = value_8 + 4;
            pointer_1[value_8 - 1] = (uint64)wide_5 >> 2;
        } while (value_8 + 1 <= value_2);
        value_11 = value_8 + 1;
        if (value_8 + 1 >= arg_2)
            goto LABEL_3;
        do {
        LABEL_10:
            *(uint64 *)&wide_6 = 4LL * pointer_1[value_11];
            *((uint64 *)&wide_6 + 1) =
                ((uint64)wide_1 * (uint128)pointer_2[value_11] + JOIN128((0 * (uint128)pointer_3[value_11]) >> 64, 4 * value_6)) >> 64;
            value_12 = wide_6 + wide_1 * pointer_2[value_11] + 4 * value_6;
            value_6 = (wide_6 + JOIN128(value_6 >> 62, wide_1 * pointer_2[value_11] + 4 * value_6)) >> 64;
            pointer_1[value_11++ - 1] = value_12 >> 2;
        } while (arg_2 != value_11);
        goto LABEL_3;
    }
    return result;
}

// Shifts in a word and reduces modulo.
void br_i31_muladd_small(void *pointer_1, int64 arg_1, int64 arg_2) {
    uint32 value_1, value_4, value_10, value_12, value_15, value_17, value_20, value_22, value_23, value_24, value_26;
    int64 value_2, value_6, value_13, value_14, i, value_18;
    int value_3, value_5, value_8, value_9, value_11, br_divrem_2, value_16, value_21, value_25, value_27, value_28, value_29;
    char value_7;
    uint64 value_19;
    char buffer_1[4];

    value_1 = *(uint32 *)arg_2;
    if (*(uint32 *)arg_2) {
        if (value_1 > 0x1F) {
            value_29 = arg_1;
            value_2 = (value_1 + 31) >> 5;
            value_3 = value_1 & 0x1F;
            value_4 = *((uint32 *)pointer_1 + value_2);
            value_26 = value_4;
            if (value_3) {
                value_5 = value_3;
                value_6 = (uint32)(4 * value_2);
                LOW8(value_5) = value_3 ^ 0x1F;
                value_27 = value_5;
                value_28 = (*(uint32 *)((char *)pointer_1 + value_6 - 4) >> value_3) | (value_4 << (value_3 ^ 0x1F)) & 0x7FFFFFFF;
                memmove((char *)pointer_1 + 8, (char *)pointer_1 + 4, value_6 - 4);
                value_7 = value_27;
                *((uint32 *)pointer_1 + 1) = value_29;
                value_8 = *(uint32 *)((char *)pointer_1 + value_6 - 4) >> value_3;
                value_9 = *(uint32 *)(arg_2 + value_6 - 4) >> value_3;
                value_10 = value_28;
                value_11 = value_8 | (*(uint32 *)((char *)pointer_1 + value_6) << value_7) & 0x7FFFFFFF;
                value_12 = value_9 | (AT(uint32, arg_2, value_6) << value_7) & 0x7FFFFFFF;
            } else {
                value_13 = (uint32)(4 * value_2);
                value_10 = value_4;
                memmove((char *)pointer_1 + 8, (char *)pointer_1 + 4, value_13 - 4);
                *((uint32 *)pointer_1 + 1) = value_29;
                value_11 = *(uint32 *)((char *)pointer_1 + value_13);
                value_12 = AT(uint32, arg_2, value_13);
            }
            br_divrem_2 = br_divrem((void *)(value_10 >> 1), value_11 | (value_10 << 31), value_12, buffer_1);
            if (value_2) {
                value_14 = 0x7FFFFFFF;
                value_15 = (br_divrem_2 - 1) ^ -(br_divrem_2 == 0);
                value_16 = 1;
                if (value_10 != value_12)
                    value_14 = value_15;
                value_17 = 0;
                for (i = 0; i != value_2; ++i) {
                    value_18 = *(uint32 *)(arg_2 + 4 * i + 4);
                    value_19 = value_14 * value_18 + value_17;
                    value_20 = *((uint32 *)pointer_1 + i + 1) - (value_19 & 0x7FFFFFFF);
                    value_21 = *(uint32 *)(arg_2 + 4 * i + 4) - (value_20 & 0x7FFFFFFF);
                    *((uint32 *)pointer_1 + i + 1) = value_20 & 0x7FFFFFFF;
                    value_22 = (value_21 & (uint32) ~(uint32)value_18) >> 31;
                    if ((uint32)value_18 != (value_20 & 0x7FFFFFFF))
                        value_16 = value_22;
                    value_17 = (value_19 >> 31) + (value_20 >> 31);
                }
            } else {
                value_16 = 1;
                value_17 = 0;
            }
            value_23 = ((value_26 - value_17) & ~(value_26 ^ value_17) | (value_26 ^ value_17) & value_17) >> 31;
            value_24 = (value_16 | (((value_17 - value_26) & ~(value_26 ^ value_17) | value_26 & (value_26 ^ value_17)) >> 31)) & ~value_23;
            br_i31_add(pointer_1, arg_2, value_23);
            br_i31_sub(pointer_1, arg_2, value_24);
        } else {
            br_divrem((void *)(*((uint32 *)pointer_1 + 1) >> 1), (uint32)arg_1 | (*((uint32 *)pointer_1 + 1) << 31), AT(uint32, arg_2, 4),
                      &value_25);
            *((uint32 *)pointer_1 + 1) = value_25;
        }
    }
}

// Constant time division of 64 by 32 bits.
int64 br_divrem(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3) {
    int value_1, value_3, value_5, value_8, value_12, value_13;
    uint32 value_2, value_4, value_6, value_7, value_9, value_10, value_11, value_14;
    int64 result;

    value_1 = 0;
    value_2 = 32;
    value_3 = 1;
    if ((uint32)pointer_1 == (uint32)arg_2)
        LOW32(pointer_1) = 0;
    do {
        value_4 = ((uint32)pointer_1 << value_3) | ((uint32)arg_1 >> --value_2);
        value_5 = arg_2 ^ value_4;
        value_6 = value_4 - arg_2;
        value_7 = ((int)(value_6 & ~value_5 | arg_2 & value_5) >= 0) | ((uint32)pointer_1 >> value_2);
        value_8 = (int)pointer_1;
        value_9 = value_6 >> value_3++;
        value_10 = value_7 - 1;
        value_11 = value_7 << value_2;
        value_12 = -value_7;
        value_1 |= value_11;
        LOW32(pointer_1) = value_10 & value_8 | value_12 & value_9;
        LOW32(arg_1) = value_10 & arg_1 | (arg_1 - ((uint32)arg_2 << value_2)) & value_12;
    } while (value_2 > 1);
    value_13 = arg_1 - arg_2;
    value_14 = ((int)((arg_1 - arg_2) & ~(arg_2 ^ arg_1) | arg_2 & (arg_2 ^ arg_1)) >= 0) | (uint32)pointer_1;
    result = value_14 | value_1;
    *(uint32 *)arg_3 = arg_1 & (value_14 - 1) | value_13 & -value_14;
    return result;
}

// Conditionally adds two big numbers.
int64 br_i31_add(uint32 *pointer_1, int64 arg_1, int arg_2) {
    int64 result, value_2, value_4;
    uint32 value_1, value_5, value_7;
    int value_3, value_6;

    result = 0;
    value_1 = *pointer_1 + 63;
    if (value_1 >= 0x40) {
        value_2 = value_1 >> 5;
        value_3 = -arg_2;
        value_4 = 1;
        value_5 = 0;
        do {
            value_6 = pointer_1[value_4];
            value_7 = *(uint32 *)(arg_1 + 4 * value_4) + value_6 + value_5;
            result = value_7 >> 31;
            pointer_1[value_4++] = value_6 & ~value_3 | value_3 & value_7 & 0x7FFFFFFF;
            value_5 = value_7 >> 31;
        } while (value_2 != value_4);
    }
    return result;
}

// Conditionally subtracts two big numbers.
int64 br_i31_sub(uint32 *pointer_1, int64 arg_1, int arg_2) {
    int64 result, value_2, value_4;
    uint32 value_1, value_7;
    int value_3, value_5, value_6, value_8;

    result = 0;
    value_1 = *pointer_1 + 63;
    if (value_1 >= 0x40) {
        value_2 = value_1 >> 5;
        value_3 = -arg_2;
        value_4 = 1;
        LOW32(result) = 0;
        do {
            value_5 = pointer_1[value_4];
            value_6 = value_5 & ~value_3;
            value_7 = value_5 - (*(uint32 *)(arg_1 + 4 * value_4) + result);
            value_8 = value_3 & value_7 & 0x7FFFFFFF;
            result = value_7 >> 31;
            pointer_1[value_4++] = value_6 | value_8;
        } while (value_2 != value_4);
    }
    return result;
}

// Modular exponentiation.
int64 br_i31_modpow(char *src, int64 arg_1, int64 arg_2, uint32 *pointer_1, uint32 br_i31_ninv31_2, void *pointer_2, void *srca) {
    uint64 value_1, n;
    int value_2;
    uint32 value_3, value_4, value_5;
    int64 result;
    uint32 *pointer_3;

    value_1 = ((uint32)(*pointer_1 + 63) >> 3) & 0xFFFFFFFC;
    n = (uint32)value_1;
    memcpy(pointer_2, src, value_1);
    br_i31_to_monty(pointer_2, pointer_1);
    value_2 = *pointer_1;
    pointer_3 = pointer_1;
    value_3 = 0;
    *(uint32 *)src = *pointer_1;
    memset(src + 4, 0, ((uint32)(value_2 + 31) >> 3) & 0xFFFFFFFC);
    *((uint32 *)src + 1) = 1;
    result = (uint32)(8 * arg_2);
    if ((uint32)result) {
        value_5 = 8 * arg_2;
        do {
            value_4 = (*(uint8 *)(arg_2 + arg_1 + (int)~(value_3 >> 3)) >> (value_3 & 7)) & 1;
            br_i31_montymul(srca, src, pointer_2, pointer_3, br_i31_ninv31_2);
            br_ccopy(value_4, src, srca, n);
            br_i31_montymul(srca, pointer_2, pointer_2, pointer_3, br_i31_ninv31_2);
            memcpy(pointer_2, srca, n);
            result = value_5;
            ++value_3;
        } while (value_5 != value_3);
    }
    return result;
}

// Converts to Montgomery form.
int64 br_i31_to_monty(void *pointer_1, int64 arg_1) {
    uint32 i;
    int64 result;

    for (i = (uint32)(*(uint32 *)arg_1 + 31) >> 5; i; --i)
        br_i31_muladd_small(pointer_1, 0, arg_1);
    return result;
}

// Montgomery multiplication.
int64 br_i31_montymul(int *pointer_1, int64 arg_1, int64 arg_2, int *pointer_2, int br_i31_ninv31_2) {
    int value_1, value_5, br_i31_sub_2;
    uint32 value_2;
    uint64 value_3, value_8, value_9, value_11, value_12, value_13, value_14, value_15;
    int64 value_4, value_6, value_7, value_10;

    value_1 = *pointer_2;
    value_2 = 0;
    *pointer_1 = *pointer_2;
    value_3 = (uint32)(value_1 + 31) >> 5;
    memset(pointer_1 + 1, 0, ((uint32)(value_1 + 31) >> 3) & 0xFFFFFFFC);
    if ((uint32)value_3) {
        value_2 = 0;
        value_4 = 0;
        do {
            value_6 = *(uint32 *)(arg_1 + 4 * value_4 + 4);
            value_7 = (br_i31_ninv31_2 * (pointer_1[1] + (uint32)value_6 * AT(uint32, arg_2, 4))) & 0x7FFFFFFF;
            if ((value_3 & 0xFFFFFFFC) != 0) {
                value_8 = 0;
                value_9 = 0;
                do {
                    value_10 = (uint32)pointer_1[value_8 + 2];
                    value_11 = value_9 + (uint32)pointer_1[value_8 + 1] + value_6 * *(uint32 *)(arg_2 + 4 * value_8 + 4) +
                               value_7 * (uint32)pointer_2[value_8 + 1];
                    pointer_1[value_8] = value_11 & 0x7FFFFFFF;
                    value_12 = (value_11 >> 31) + value_10 + value_6 * *(uint32 *)(arg_2 + 4 * value_8 + 8) +
                               value_7 * (uint32)pointer_2[value_8 + 2];
                    pointer_1[value_8 + 1] = value_12 & 0x7FFFFFFF;
                    value_13 = (value_12 >> 31) + (uint32)pointer_1[value_8 + 3] + value_6 * *(uint32 *)(arg_2 + 4 * value_8 + 12) +
                               value_7 * (uint32)pointer_2[value_8 + 3];
                    pointer_1[value_8 + 2] = value_13 & 0x7FFFFFFF;
                    value_14 = (value_13 >> 31) + (uint32)pointer_1[value_8 + 4] + value_6 * *(uint32 *)(arg_2 + 4 * value_8 + 16) +
                               value_7 * (uint32)pointer_2[value_8 + 4];
                    pointer_1[value_8 + 3] = value_14 & 0x7FFFFFFF;
                    value_8 += 4LL;
                    value_9 = value_14 >> 31;
                } while (value_8 < (value_3 & 0xFFFFFFFC));
                if (value_8 >= value_3)
                    goto LABEL_3;
            } else {
                value_9 = 0;
                value_8 = 0;
            }
            do {
                value_15 = value_9 + (uint32)pointer_1[value_8 + 1] + value_6 * *(uint32 *)(arg_2 + 4 * value_8 + 4) +
                           value_7 * (uint32)pointer_2[value_8 + 1];
                pointer_1[value_8++] = value_15 & 0x7FFFFFFF;
                value_9 = value_15 >> 31;
            } while (value_3 != value_8);
        LABEL_3:
            ++value_4;
            value_5 = value_9 + value_2;
            value_2 = ((uint32)value_9 + value_2) >> 31;
            pointer_1[value_3] = value_5 & 0x7FFFFFFF;
        } while (value_4 != value_3);
    }
    *pointer_1 = *pointer_2;
    br_i31_sub_2 = br_i31_sub(pointer_1, pointer_2, 0);
    return br_i31_sub(pointer_1, pointer_2, br_i31_sub_2 ^ 1 | value_2);
}

// Constant time conditional copy.
void br_ccopy(uint32 arg_1, uint64 arg_2, uint64 arg_3, uint64 arg_4) {
    uint64 value_1, value_2, value_3, value_5, value_7;
    int64 value_4, value_6;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24;
    Vec128 vector_6;

    if (arg_4) {
        LOW8(arg_1) = -(char)arg_1;
        if (arg_4 < 8 || arg_3 < arg_2 + arg_4 && arg_2 < arg_3 + arg_4)
            goto LABEL_4;
        if (arg_4 >= 0x80) {
            value_6 = 0;
            value_5 = arg_4 & 0xFFFFFFFFFFFFFF80LL;
            vector_1 = v256_pbroadcastb((Vec128)arg_1);
            do {
                vector_2 = v256_pandn(vector_1, AT(Vec256, arg_2, value_6));
                *(uint64 *)&wide_3 = vector_1.m256i_i64[0] & AT(uint64, arg_3, value_6);
                *((uint64 *)&wide_3 + 1) = vector_1.m256i_i64[1] & *(uint64 *)(arg_3 + value_6 + 8);
                *(uint64 *)&wide_4 = vector_1.m256i_i64[2] & *(uint64 *)(arg_3 + value_6 + 16);
                *((uint64 *)&wide_4 + 1) = vector_1.m256i_i64[3] & *(uint64 *)(arg_3 + value_6 + 24);
                wide_1 = wide_3;
                wide_2 = wide_4;
                *(uint64 *)&wide_7 = vector_1.m256i_i64[0] & *(uint64 *)(arg_3 + value_6 + 32);
                *((uint64 *)&wide_7 + 1) = vector_1.m256i_i64[1] & *(uint64 *)(arg_3 + value_6 + 40);
                *(uint64 *)&wide_8 = vector_1.m256i_i64[2] & *(uint64 *)(arg_3 + value_6 + 48);
                *((uint64 *)&wide_8 + 1) = vector_1.m256i_i64[3] & *(uint64 *)(arg_3 + value_6 + 56);
                wide_5 = wide_7;
                wide_6 = wide_8;
                *(uint64 *)&wide_11 = vector_1.m256i_i64[0] & *(uint64 *)(arg_3 + value_6 + 64);
                *((uint64 *)&wide_11 + 1) = vector_1.m256i_i64[1] & *(uint64 *)(arg_3 + value_6 + 72);
                *(uint64 *)&wide_12 = vector_1.m256i_i64[2] & *(uint64 *)(arg_3 + value_6 + 80);
                *((uint64 *)&wide_12 + 1) = vector_1.m256i_i64[3] & *(uint64 *)(arg_3 + value_6 + 88);
                wide_9 = wide_11;
                wide_10 = wide_12;
                *(uint64 *)&wide_15 = vector_1.m256i_i64[0] & *(uint64 *)(arg_3 + value_6 + 96);
                *((uint64 *)&wide_15 + 1) = vector_1.m256i_i64[1] & *(uint64 *)(arg_3 + value_6 + 104);
                *(uint64 *)&wide_16 = vector_1.m256i_i64[2] & *(uint64 *)(arg_3 + value_6 + 112);
                *((uint64 *)&wide_16 + 1) = vector_1.m256i_i64[3] & *(uint64 *)(arg_3 + value_6 + 120);
                wide_13 = wide_15;
                wide_14 = wide_16;
                *(uint64 *)&wide_17 = wide_3 | vector_2.m256i_i64[0];
                *((uint64 *)&wide_17 + 1) = *((uint64 *)&wide_1 + 1) | vector_2.m256i_i64[1];
                *(uint64 *)&wide_18 = wide_4 | vector_2.m256i_i64[2];
                *((uint64 *)&wide_18 + 1) = *((uint64 *)&wide_2 + 1) | vector_2.m256i_i64[3];
                vector_3 = v256_pandn(vector_1, *(Vec256 *)(arg_2 + value_6 + 32));
                *(uint64 *)&wide_19 = wide_7 | vector_3.m256i_i64[0];
                *((uint64 *)&wide_19 + 1) = *((uint64 *)&wide_5 + 1) | vector_3.m256i_i64[1];
                *(uint64 *)&wide_20 = wide_8 | vector_3.m256i_i64[2];
                *((uint64 *)&wide_20 + 1) = *((uint64 *)&wide_6 + 1) | vector_3.m256i_i64[3];
                vector_4 = v256_pandn(vector_1, *(Vec256 *)(arg_2 + value_6 + 64));
                *(uint64 *)&wide_21 = wide_11 | vector_4.m256i_i64[0];
                *((uint64 *)&wide_21 + 1) = *((uint64 *)&wide_9 + 1) | vector_4.m256i_i64[1];
                *(uint64 *)&wide_22 = wide_12 | vector_4.m256i_i64[2];
                *((uint64 *)&wide_22 + 1) = *((uint64 *)&wide_10 + 1) | vector_4.m256i_i64[3];
                vector_5 = v256_pandn(vector_1, *(Vec256 *)(arg_2 + value_6 + 96));
                AT(uint128, arg_2, value_6) = wide_17;
                *(uint128 *)(arg_2 + value_6 + 16) = wide_18;
                *(uint128 *)(arg_2 + value_6 + 32) = wide_19;
                *(uint128 *)(arg_2 + value_6 + 48) = wide_20;
                *(uint128 *)(arg_2 + value_6 + 64) = wide_21;
                *(uint128 *)(arg_2 + value_6 + 80) = wide_22;
                *(uint64 *)&wide_23 = wide_15 | vector_5.m256i_i64[0];
                *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_13 + 1) | vector_5.m256i_i64[1];
                *(uint64 *)&wide_24 = wide_16 | vector_5.m256i_i64[2];
                *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_14 + 1) | vector_5.m256i_i64[3];
                *(uint128 *)(arg_2 + value_6 + 96) = wide_23;
                *(uint128 *)(arg_2 + value_6 + 112) = wide_24;
                value_6 += 128;
            } while (value_5 != value_6);
            if (arg_4 == value_5)
                return;
            if ((arg_4 & 0x78) == 0) {
                arg_4 &= 0x7Fu;
                arg_2 += value_5;
                arg_3 += value_5;
            LABEL_4:
                value_1 = arg_4;
                value_2 = arg_2;
                value_3 = arg_3;
            LABEL_5:
                value_4 = 0;
                do {
                    AT(uint8, value_2, value_4) ^= (uint8)arg_1 & (AT(uint8, value_2, value_4) ^ AT(uint8, value_3, value_4));
                    ++value_4;
                } while (value_1 != value_4);
                return;
            }
        } else {
            value_5 = 0;
        }
        value_7 = arg_4 & 0xFFFFFFFFFFFFFFF8LL;
        value_1 = arg_4 & 7;
        value_2 = arg_2 + (arg_4 & 0xFFFFFFFFFFFFFFF8LL);
        value_3 = arg_3 + (arg_4 & 0xFFFFFFFFFFFFFFF8LL);
        vector_6 = v_pbroadcastb((Vec128)arg_1);
        do {
            AT(uint64, arg_2, value_5) =
                AT(uint64, arg_3, value_5) & vector_6.m128i_i64[0] | v_pandn(vector_6, (Vec128)AT(uint64, arg_2, value_5)).m128i_u64[0];
            value_5 += 8LL;
        } while (value_7 != value_5);
        if (arg_4 != value_7)
            goto LABEL_5;
    }
}

// Writes a big number as bytes.
uint64 br_i31_encode(char *text_1, uint64 arg_1, uint32 *pointer_1) {
    uint64 result, value_2;
    uint32 value_1, value_4, value_5, value_6;
    int value_3;
    char value_7;
    Vec128 vector_1;
    char *text_2;

    result = arg_1;
    value_1 = (uint32)(*pointer_1 + 31) >> 5;
    if (!value_1)
        return (uint64)memset(text_1, 0, arg_1);
    if (!arg_1)
        return result;
    text_2 = &text_1[arg_1];
    value_2 = 1;
    value_3 = 0;
    value_4 = 0;
    while (1) {
        value_5 = 0;
        if (value_2 <= value_1)
            value_5 = pointer_1[value_2];
        if (value_3)
            break;
        value_3 = 31;
    LABEL_5:
        ++value_2;
        value_4 = value_5;
        if (!result)
            return result;
    }
    value_6 = value_4 | (value_5 << value_3);
    if (result >= 4) {
        value_7 = value_3--;
        result -= 4LL;
        value_5 >>= -value_7;
        vector_1.m128i_i32[0] = value_6;
        vector_1.m128i_i32[1] = value_6;
        vector_1.m128i_i32[2] = value_6;
        vector_1.m128i_i32[3] = value_6;
        *((uint32 *)text_2 - 1) = v_pshufb(vector_1, (Vec128)0xC090603u).m128i_u32[0];
        text_2 -= 4;
        goto LABEL_5;
    }
    if (result != 1) {
        if (result != 2) {
            result = HIGH16(value_6);
            *(text_2 - 3) = BYTE2(value_6);
        }
        *(text_2 - 2) = BYTE1(value_6);
    }
    *(text_2 - 1) = value_6;
    return result;
}

// ============================================================================
//  Elliptic Curves
// ============================================================================

// Returns a curve's generator point.
int64 ec_all_generator(int arg_1) {
    int64 value_1;

    // Never set in the original either: leftovers of the registers.
    value_1 = 0;
    if (arg_1 == 29)
        return (int64)c25519_generator(29, value_1);
    if (arg_1 == 23)
        return (int64)p256_generator(23, value_1);
    return ec_prime_generator(*(void **)&arg_1, value_1);
}

// Returns a curve's order.
int64 ec_all_order(int arg_1) {
    int64 value_1;

    // Never set in the original either: leftovers of the registers.
    value_1 = 0;
    if (arg_1 == 29)
        return (int64)c25519_order(29, value_1);
    if (arg_1 == 23)
        return (int64)p256_order(23, value_1);
    return ec_prime_order(*(void **)&arg_1, value_1);
}

// Returns where the X coordinate lies in a point.
int64 ec_all_xoff(int arg_1) {
    int64 value_1;

    // Never set in the original either: leftovers of the registers.
    value_1 = 0;
    if (arg_1 == 29)
        return c25519_xoff(29, value_1);
    if (arg_1 == 23)
        return p256_xoff(23, value_1);
    return ec_prime_xoff(*(void **)&arg_1, value_1);
}

// Multiplies a point by a scalar on any curve.
int64 ec_all_mul(int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int arg_5, double amount_1) {
    if (arg_5 == 29)
        return ((int64 (*)())c25519_mul)(arg_1, arg_2, arg_3, arg_4, 29, amount_1);
    if (arg_5 == 23)
        return p256_mul(arg_1, arg_2, arg_3, arg_4);
    return ec_prime_mul(arg_1, arg_2, arg_3, arg_4, amount_1);
}

// Multiplies the generator on any curve.
int64 ec_all_mulgen(Vec256 *pointer_1, int64 arg_1, int64 arg_2, int arg_3) {
    if (arg_3 == 29)
        return c25519_mulgen(pointer_1, arg_1, arg_2);
    if (arg_3 == 23)
        return p256_mulgen(pointer_1, arg_1, arg_2);
    return ec_prime_mulgen(pointer_1, arg_1, arg_2, arg_3);
}

// Computes a sum of two point products on any curve.
int64 ec_all_muladd(int64 arg_1, int64 arg_2, int arg_3, int arg_4, int arg_5, int arg_6) {
    int64 value_1;
    int value_2;

    if (value_2 == 29)
        return ((int64 (*)(int64, int64, int, int, int, int, int64, int64))0x163DE0LL)(arg_1, arg_2, arg_3, arg_4, arg_5, arg_6, value_1,
                                                                                       29);
    if (value_2 == 23)
        return ((int64 (*)(int64, int64, int, int, int, int, int64, int64))0x15FD80LL)(arg_1, arg_2, arg_3, arg_4, arg_5, arg_6, value_1,
                                                                                       23);
    return ec_prime_muladd(arg_1, arg_2, arg_3, arg_4, arg_5, arg_6, value_1, value_2);
}

// Returns the P-256 generator.
void *p256_generator(int64 arg_1, int64 arg_2) {
    void *result;

    result = &online_crypto_data_349ce10;
    *(uint64 *)arg_2 = 65;
    return result;
}

// Returns the P-256 order.
void *p256_order(int64 arg_1, int64 arg_2) {
    void *result;

    result = &online_crypto_data_349ce60;
    *(uint64 *)arg_2 = 32;
    return result;
}

// Returns the X offset of a P-256 point.
int64 p256_xoff(int64 arg_1, int64 arg_2) {
    int64 result;

    result = 1;
    *(uint64 *)arg_2 = 32;
    return result;
}

// Multiplies a P-256 point by a scalar.
int64 p256_mul(int64 arg_1, int64 arg_2, int64 arg_3, uint64 arg_4) {
    int64 result, value_5, i;
    BOOL value_1;
    uint32 value_2;
    uint64 value_3, value_6;
    bool value_4;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_10;
    Vec256 vector_1, vector_2;
    uint128 wide_9;
    Vec128 vector_3, vector_4, vector_5;
    int value_7, value_8, value_9;
    uint128 buffer_1[9];

    result = 0;
    if (arg_2 == 65) {
        value_1 = 0;
        if (arg_4 > 0x20) {
        LABEL_25:
            value_9 = value_1 & p256_point_decode(buffer_1, arg_1);
            p256_point_mul(buffer_1, arg_3, arg_4);
            return value_9 & (uint32)p256_point_encode(arg_1, buffer_1);
        }
        value_2 = 0;
        if (!arg_4) {
            value_4 = 0;
        LABEL_24:
            value_1 = value_4;
            goto LABEL_25;
        }
        if (arg_4 < 4) {
            value_3 = 0;
            goto LABEL_16;
        }
        if (arg_4 >= 0x10) {
            wide_1 = 0u;
            wide_2 = 0u;
            value_5 = 0;
            wide_3 = 0u;
            wide_4 = 0u;
            value_3 = arg_4 & 0x30;
            do {
                vector_1 = v256_pmovzxbd(AT(Vec128, arg_3, value_5));
                vector_2 = v256_pmovzxbd(*(Vec128 *)(arg_3 + value_5 + 8));
                value_5 += 16;
                *(uint64 *)&wide_5 = wide_1 | vector_1.m256i_i64[0];
                *((uint64 *)&wide_5 + 1) = *((uint64 *)&wide_1 + 1) | vector_1.m256i_i64[1];
                *(uint64 *)&wide_6 = wide_2 | vector_1.m256i_i64[2];
                *((uint64 *)&wide_6 + 1) = *((uint64 *)&wide_2 + 1) | vector_1.m256i_i64[3];
                wide_1 = wide_5;
                wide_2 = wide_6;
                *(uint64 *)&wide_7 = wide_3 | vector_2.m256i_i64[0];
                *((uint64 *)&wide_7 + 1) = *((uint64 *)&wide_3 + 1) | vector_2.m256i_i64[1];
                *(uint64 *)&wide_8 = wide_4 | vector_2.m256i_i64[2];
                *((uint64 *)&wide_8 + 1) = *((uint64 *)&wide_4 + 1) | vector_2.m256i_i64[3];
                wide_3 = wide_7;
                wide_4 = wide_8;
            } while (value_3 != value_5);
            wide_9 = JOIN128(*((uint64 *)&wide_3 + 1), wide_7) | JOIN128(*((uint64 *)&wide_1 + 1), wide_5) |
                     JOIN128(*((uint64 *)&wide_4 + 1), wide_8) | JOIN128(*((uint64 *)&wide_2 + 1), wide_6) |
                     *(uint128 *)&PUT_DOWN(
                         v_pshufd((Vec128)(JOIN128(*((uint64 *)&wide_3 + 1), wide_7) | JOIN128(*((uint64 *)&wide_1 + 1), wide_5) |
                                           JOIN128(*((uint64 *)&wide_4 + 1), wide_8) | JOIN128(*((uint64 *)&wide_2 + 1), wide_6)),
                                  238));
            value_2 = wide_9 | v_pshufd((Vec128)wide_9, 85).m128i_u32[0];
            if (arg_4 == value_3) {
            LABEL_18:
                value_4 = value_2 != 0;
                if (arg_4 == 32) {
                    value_8 = 0;
                    for (i = 0; i != 32; ++i) {
                        if (!value_8)
                            value_8 = (char)((AT(uint8, arg_3, i) > (uint32)online_crypto_data_349ce60[i]) -
                                             (AT(uint8, arg_3, i) < (uint32)online_crypto_data_349ce60[i]));
                    }
                    value_4 = value_2 != 0 && value_8 < 0;
                }
                goto LABEL_24;
            }
            if ((arg_4 & 0xC) == 0) {
                do {
                LABEL_16:
                    value_7 = *(uint8 *)(arg_3 + value_3++);
                    value_2 |= value_7;
                LABEL_17:;
                } while (arg_4 != value_3);
                goto LABEL_18;
            }
        } else {
            value_3 = 0;
            value_2 = 0;
        }
        wide_10 = value_2;
        value_6 = value_3;
        value_3 = arg_4 & 0x3C;
        do {
            vector_3 = v_pmovzxbd((Vec128)AT(uint32, arg_3, value_6));
            value_6 += 4LL;
            vector_4 = (Vec128)(wide_10 | *(uint128 *)&vector_3);
            wide_10 |= *(uint128 *)&vector_3;
        } while (value_3 != value_6);
        vector_5 = (Vec128)(*(uint128 *)&vector_4 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_4, 238)));
        value_2 = vector_5.m128i_i32[0] | v_pshufd(vector_5, 85).m128i_u32[0];
        goto LABEL_17;
    }
    return result;
}

// Multiplies the P-256 generator.
int64 p256_mulgen(int64 arg_1, int64 arg_2, int64 arg_3) {
    uint8 buffer_1[112];

    p256_point_mulgen(buffer_1, &online_crypto_data_349cec0, arg_2, arg_3);
    p256_point_encode(arg_1, buffer_1);
    return 65;
}

// Computes a sum of two P-256 products.
int64 p256_muladd(int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5, int64 arg_6) {
    int64 result, value_3, value_4, value_7, value_8, value_9;
    int p256_point_decode_2, p256_point_add_2, p256_point_decode_3;
    uint64 value_1, value_2, value_5, value_6;
    uint128 wide_1, wide_2;
    int128 wide_3;
    uint128 buffer_1[6];
    uint128 buffer_2[4];

    result = 0;
    if (arg_3 == 65) {
        value_8 = arg_1;
        p256_point_decode_3 = p256_point_decode(buffer_2, arg_1);
        p256_point_mul(buffer_2, arg_4, arg_5);
        if (arg_2) {
            p256_point_decode_2 = p256_point_decode(buffer_1, arg_2);
            p256_point_decode_3 &= p256_point_decode_2;
            p256_point_mul(buffer_1, arg_6, value_9);
        } else {
            p256_point_mulgen(buffer_1, &online_crypto_data_349cec0, arg_6, value_9);
        }
        p256_point_add_2 = p256_point_add((uint64 *)buffer_2, buffer_1);
        value_1 = (wide_3 + (uint128)1uLL) >> 64;
        value_2 = value_1 - 0x100000000LL;
        value_3 =
            (int64)(__CFADD__(value_1, 0xFFFFFFFF00000000LL) + (uint64)__CFADD__(__CFADD__(wide_3, 1), *((uint64 *)&wide_3 + 1)) - 1) >> 63;
        wide_1 = value_6 + JOIN128(value_3, value_3);
        wide_2 = JOIN128(*((int64 *)&wide_1 + 1) >> 63, *((int64 *)&wide_1 + 1) >> 63) + (uint64)value_7;
        value_4 = -(__CFADD__((*((int64 *)&wide_1 + 1) >> 63) + value_7, 0xFFFFFFFFLL) + *((uint64 *)&wide_2 + 1));
        value_5 = ((wide_2 + 0xFFFFFFFF) >> 64) - 1;
        *(uint64 *)&wide_3 = value_5 & wide_3 | value_4 & (wide_3 + 1);
        *((uint64 *)&wide_3 + 1) = value_5 & *((uint64 *)&wide_3 + 1) | value_4 & value_2;
        value_6 = value_5 & value_6 | value_4 & wide_1;
        value_7 = value_7 & value_5 | value_4 & (wide_2 + 0xFFFFFFFF);
        LOW32(value_4) = (((*((uint64 *)&wide_3 + 1) | value_6 | (uint64)wide_3 | value_7) >> 32) | DWORD2(wide_3) | (uint32)value_6 |
                          (uint32)wide_3 | (uint32)value_7) == 0;
        p256_point_double((uint64 *)buffer_1);
        br_ccopy(value_4 & ~p256_point_add_2, buffer_2, buffer_1, 0x60u);
        p256_point_encode(value_8, buffer_2);
        return p256_point_decode_3 & ~((uint32)value_4 & p256_point_add_2);
    }
    return result;
}

// Reads and validates an encoded P-256 point.
int64 p256_point_decode(uint128 *pointer_1, char *text_1) {
    uint64 value_1, value_3, value_4, value_5, value_6, value_7, value_8, value_10, value_11, value_12, value_13, value_14, value_16,
        value_25;
    uint64 value_28, value_30, value_31, value_32, value_34, value_36, value_37, value_43, value_44, value_46, value_51, value_56, value_58,
        value_61;
    uint64 value_62, value_63, value_64, value_65, value_69, value_70, value_71, value_72, value_73;
    char value_2, value_74;
    int128 wide_1, wide_4, wide_5, wide_12, wide_15, wide_20;
    uint128 wide_2, wide_3, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_13, wide_14, wide_16, wide_17, wide_18, wide_19;
    bool value_9, value_18;
    int64 value_15, value_17, value_19, value_21, value_29, value_38, value_40, value_41, value_42, value_48, value_49, value_50, value_52,
        value_54;
    int64 value_55, value_57, value_59, value_60, value_66, value_67, value_68;
    int64 value_20, value_22, value_23, value_24, value_26, value_27, value_33, value_35, value_39, value_45, value_47, value_53;
    Vec256 vector_1, vector_2;
    uint64 buffer_1[2];
    uint64 buffer_2[2];
    uint128 *pointer_2;

    value_1 = AT(uint64, text_1, 1);
    value_2 = *text_1;
    pointer_2 = pointer_1;
    *(uint64 *)&vector_2.m256_f32[6] = swap_bytes64(value_1);
    value_74 = value_2;
    *(uint64 *)&vector_2.m256_f32[4] = swap_bytes64(AT(uint64, text_1, 9));
    *(uint64 *)&vector_2.m256_f32[2] = swap_bytes64(AT(uint64, text_1, 17));
    *(uint64 *)vector_2.m256_f32 = swap_bytes64(AT(uint64, text_1, 25));
    *(uint64 *)&vector_1.m256_f32[6] = swap_bytes64(AT(uint64, text_1, 33));
    *(uint64 *)&vector_1.m256_f32[4] = swap_bytes64(AT(uint64, text_1, 41));
    *(uint64 *)&vector_1.m256_f32[2] = swap_bytes64(AT(uint64, text_1, 49));
    *(uint64 *)vector_1.m256_f32 = swap_bytes64(AT(uint64, text_1, 57));
    p256_montymul(&vector_2, &vector_2, &online_crypto_data_349ce80);
    p256_montymul(&vector_1, &vector_1, &online_crypto_data_349ce80);
    p256_montymul(buffer_1, &vector_1, &vector_1);
    p256_montymul(buffer_2, &vector_2, &vector_2);
    p256_montymul(buffer_2, buffer_2, &vector_2);
    wide_1 = *(uint128 *)&vector_2.m256_f32[4];
    wide_2 = JOIN128((buffer_1[0] - (uint128)buffer_2[0]) >> 64, (buffer_1[0] - (uint128)buffer_2[0]) >> 64) + buffer_1[1] -
             (uint128)buffer_2[1];
    value_3 = *((uint64 *)&wide_2 + 1) + value_70 - value_72;
    wide_3 = (int64)((*((int64 *)&wide_2 + 1) + value_70 - (uint128)value_72) >> 64) + value_71 - (uint128)value_73;
    value_4 = ((uint64)(buffer_1[0] - buffer_2[0]) - (uint128)(BYTE8(wide_3) & 1)) >> 64;
    value_5 = (*((uint64 *)&wide_3 + 1) << 32) & 0x100000000LL;
    value_7 = value_5 + value_4 + wide_2;
    value_6 = (JOIN128(value_3, value_5) + JOIN128(value_4, value_4) + (uint64)wide_2) >> 64;
    value_8 = (BYTE8(wide_3) & 1) + (uint64)wide_3;
    value_9 = value_8 < value_5;
    value_10 = value_8 - value_5;
    value_11 = (__CFADD__(__CFADD__(value_3, value_6), value_10) + __CFADD__(BYTE8(wide_3) & 1, wide_3) - value_9) & 1;
    value_12 = value_11 + __CFADD__(value_3, value_6) + value_10;
    value_14 = buffer_1[0] - buffer_2[0] - (BYTE8(wide_3) & 1) - value_11;
    value_13 = (buffer_1[0] - buffer_2[0] - (uint64)(BYTE8(wide_3) & 1) -
                (uint128)((__CFADD__(__CFADD__(value_3, value_6), value_10) + __CFADD__(BYTE8(wide_3) & 1, wide_3) - value_9) & 1)) >>
               64;
    value_11 <<= 32;
    value_16 = value_11 + value_13 + value_7;
    value_15 = (JOIN128(value_6, value_11) + JOIN128(value_13, value_13) + value_7) >> 64;
    value_17 = __CFADD__(value_6, value_15) + value_12 - value_11;
    value_18 = __CFADD__(__CFADD__(*(uint64 *)vector_2.m256_f32, value_14), *(uint64 *)&vector_2.m256_f32[2]);
    value_9 = __CFADD__(*(uint64 *)&vector_2.m256_f32[4], value_15);
    value_19 = *(uint64 *)&vector_2.m256_f32[4] + value_15;
    value_20 = value_9;
    value_9 = __CFADD__(*(uint64 *)&vector_2.m256_f32[6], value_17);
    value_21 = *(uint64 *)&vector_2.m256_f32[6] + value_17;
    value_22 = value_9;
    value_9 = __CFADD__(__CFADD__(value_16, (*(uint128 *)vector_2.m256_f32 + JOIN128(value_16, value_14)) >> 64), value_19);
    *(uint64 *)&wide_4 = __CFADD__(value_16, (*(uint128 *)vector_2.m256_f32 + JOIN128(value_16, value_14)) >> 64) + value_19;
    value_9 |= __CFADD__(value_18, wide_4);
    *(uint64 *)&wide_4 = value_18 + (uint64)wide_4;
    value_24 = value_9;
    value_9 = __CFADD__(value_9, value_20);
    value_23 = value_24 + value_20;
    value_9 |= __CFADD__(value_21, value_23);
    value_25 = value_9 + value_22;
    value_27 = value_9;
    value_26 = value_22 + value_27 + *(uint64 *)vector_2.m256_f32 + value_14;
    value_29 = __CFADD__(value_27, *(uint64 *)vector_2.m256_f32 + value_14) |
               (uint8)__CFADD__(value_22, value_27 + *(uint64 *)vector_2.m256_f32 + value_14);
    value_28 = value_29 + ((*(uint128 *)vector_2.m256_f32 + JOIN128(value_16, value_14)) >> 64);
    value_9 = value_28 < value_25 << 32;
    value_30 = value_28 - (value_25 << 32);
    *((uint64 *)&wide_4 + 1) =
        -(int64)((__CFADD__(value_29, (*(uint128 *)vector_2.m256_f32 + JOIN128(value_16, value_14)) >> 64) - value_9) & 1);
    wide_5 = *((uint64 *)&wide_4 + 1) + wide_4;
    wide_6 = *((int64 *)&wide_5 + 1) + (value_25 << 32) + (uint64)(value_21 + value_23) - (uint128)value_25;
    value_9 = __CFADD__(*((uint64 *)&wide_6 + 1), value_26);
    value_31 = *((uint64 *)&wide_6 + 1) + value_26;
    value_33 = value_9;
    value_9 = __CFADD__(value_9, value_30);
    value_32 = value_33 + value_30;
    LOW8(value_3) = value_9;
    value_9 = value_32 < *((uint64 *)&wide_6 + 1) << 32;
    value_34 = value_32 - (*((uint64 *)&wide_6 + 1) << 32);
    wide_7 = JOIN128(0xFFFFFFFFLL * *((uint64 *)&wide_6 + 1) + (int64)wide_6, -(int64)(((uint8)value_3 - value_9) & 1)) +
             JOIN128(-(int64)(((uint8)value_3 - value_9) & 1), wide_5);
    wide_8 = *(uint128 *)vector_2.m256_f32 + JOIN128(value_34, value_31);
    LOW8(value_25) = __CFADD__(__CFADD__(*(uint64 *)vector_2.m256_f32, value_31), *(uint64 *)&vector_2.m256_f32[2]);
    value_9 = __CFADD__(*(uint64 *)&vector_2.m256_f32[4], wide_5 - (((uint8)value_3 - value_9) & 1));
    value_35 = __CFADD__(*(uint64 *)&vector_2.m256_f32[6], *((uint64 *)&wide_7 + 1));
    *(uint64 *)&wide_5 = (uint8)value_25 + __CFADD__(value_34, (*(uint128 *)vector_2.m256_f32 + JOIN128(value_34, value_31)) >> 64) +
                         *(uint64 *)&vector_2.m256_f32[4] + wide_7;
    value_36 = (__CFADD__(__CFADD__(value_34, (*(uint128 *)vector_2.m256_f32 + JOIN128(value_34, value_31)) >> 64),
                          *(uint64 *)&vector_2.m256_f32[4] + wide_7) |
                (uint8)__CFADD__((uint8)value_25, __CFADD__(value_34, (*(uint128 *)vector_2.m256_f32 + JOIN128(value_34, value_31)) >> 64) +
                                                      *(uint64 *)&vector_2.m256_f32[4] + wide_7)) +
               (uint64)value_9;
    value_9 = __CFADD__(__CFADD__(__CFADD__(value_34, (*(uint128 *)vector_2.m256_f32 + JOIN128(value_34, value_31)) >> 64),
                                  *(uint64 *)&vector_2.m256_f32[4] + wide_7) |
                            (uint8)__CFADD__((uint8)value_25,
                                             __CFADD__(value_34, (*(uint128 *)vector_2.m256_f32 + JOIN128(value_34, value_31)) >> 64) +
                                                 *(uint64 *)&vector_2.m256_f32[4] + wide_7),
                        value_9) |
              __CFADD__(*(uint64 *)&vector_2.m256_f32[6] + *((uint64 *)&wide_7 + 1), value_36);
    value_37 = value_9 + value_35;
    value_39 = value_9;
    value_38 = value_35 + value_39 + wide_8;
    value_40 = __CFADD__(value_39, wide_8) | (uint8)__CFADD__(value_35, value_39 + wide_8);
    value_41 = value_40 + *((uint64 *)&wide_8 + 1) - (value_37 << 32);
    value_42 =
        (JOIN128(-(int64)((__CFADD__(value_40, *((uint64 *)&wide_8 + 1)) - (value_40 + *((uint64 *)&wide_8 + 1) < value_37 << 32)) & 1),
                 -(int64)((__CFADD__(value_40, *((uint64 *)&wide_8 + 1)) - (value_40 + *((uint64 *)&wide_8 + 1) < value_37 << 32)) & 1)) +
         (uint64)wide_5) >>
        64;
    *(uint64 *)&wide_5 =
        wide_5 - ((__CFADD__(value_40, *((uint64 *)&wide_8 + 1)) - (value_40 + *((uint64 *)&wide_8 + 1) < value_37 << 32)) & 1);
    wide_9 = value_42 + (value_37 << 32) + *(uint64 *)&vector_2.m256_f32[6] + *((uint64 *)&wide_7 + 1) + value_36 - (uint128)value_37;
    value_9 = __CFADD__(*((uint64 *)&wide_9 + 1), value_38);
    value_43 = *((uint64 *)&wide_9 + 1) + value_38;
    value_45 = value_9;
    value_9 = __CFADD__(value_9, value_41);
    value_44 = value_45 + value_41;
    LOW8(value_42) = value_9;
    value_9 = value_44 < *((uint64 *)&wide_9 + 1) << 32;
    value_46 = value_44 - (*((uint64 *)&wide_9 + 1) << 32);
    wide_10 = JOIN128(0xFFFFFFFFLL * *((uint64 *)&wide_9 + 1) + (int64)wide_9, -(int64)(((uint8)value_42 - value_9) & 1)) +
              JOIN128(-(int64)(((uint8)value_42 - value_9) & 1), wide_5);
    wide_11 = *(uint128 *)vector_2.m256_f32 + JOIN128(value_46, value_43);
    LOW8(value_42) = __CFADD__(__CFADD__(*(uint64 *)vector_2.m256_f32, value_43), *(uint64 *)&vector_2.m256_f32[2]);
    value_47 = __CFADD__(*(uint64 *)&vector_2.m256_f32[4], wide_10);
    value_48 = __CFADD__(*(uint64 *)&vector_2.m256_f32[6], *((uint64 *)&wide_10 + 1));
    *(uint64 *)&wide_5 = __CFADD__(value_46, (*(uint128 *)vector_2.m256_f32 + JOIN128(value_46, value_43)) >> 64) +
                         *(uint64 *)&vector_2.m256_f32[4] + wide_10;
    value_50 = __CFADD__(__CFADD__(value_46, (*(uint128 *)vector_2.m256_f32 + JOIN128(value_46, value_43)) >> 64),
                         *(uint64 *)&vector_2.m256_f32[4] + wide_10) |
               (uint8)__CFADD__((uint8)value_42, wide_5);
    value_9 = __CFADD__(value_50, value_47);
    value_49 = value_50 + value_47;
    value_9 |= __CFADD__(*(uint64 *)&vector_2.m256_f32[6] + *((uint64 *)&wide_10 + 1), value_49);
    value_51 = value_9 + value_48;
    value_53 = value_9;
    value_9 = __CFADD__(value_53, *(uint64 *)vector_2.m256_f32 + value_43);
    value_52 = value_53 + *(uint64 *)vector_2.m256_f32 + value_43;
    value_9 |= __CFADD__(value_48, value_52);
    value_52 += value_48;
    value_54 = value_9 + *((uint64 *)&wide_11 + 1) - (value_51 << 32);
    value_55 =
        (JOIN128(
             -(int64)((__CFADD__(value_9, *((uint64 *)&wide_11 + 1)) - ((uint64)value_9 + *((uint64 *)&wide_11 + 1) < value_51 << 32)) & 1),
             -(int64)((__CFADD__(value_9, *((uint64 *)&wide_11 + 1)) - ((uint64)value_9 + *((uint64 *)&wide_11 + 1) < value_51 << 32)) &
                      1)) +
         (uint8)value_42 + (uint64)wide_5) >>
        64;
    *(uint64 *)&wide_5 =
        (uint8)value_42 + (uint64)wide_5 -
        ((__CFADD__(value_9, *((uint64 *)&wide_11 + 1)) - ((uint64)value_9 + *((uint64 *)&wide_11 + 1) < value_51 << 32)) & 1);
    *((uint64 *)&wide_12 + 1) = value_55 >> 63;
    value_57 = (value_51 << 32) + *(uint64 *)&vector_2.m256_f32[6] + *((uint64 *)&wide_10 + 1) + value_49 - value_51;
    value_56 =
        ((value_51 << 32) + (uint64)(*(uint64 *)&vector_2.m256_f32[6] + *((uint64 *)&wide_10 + 1) + value_49) - (uint128)value_51) >> 64;
    *(uint64 *)&wide_12 = value_57;
    value_9 = __CFADD__(__CFADD__((JOIN128(value_56, value_55) + wide_12) >> 64, value_52), value_54);
    value_58 = __CFADD__((JOIN128(value_56, value_55) + wide_12) >> 64, value_52) + value_54;
    wide_13 = JOIN128(-(int64)((value_9 - (value_58 < (uint64)((JOIN128(value_56, value_55) + wide_12) >> 64 << 32))) & 1),
                      -(int64)((value_9 - (value_58 < (uint64)((JOIN128(value_56, value_55) + wide_12) >> 64 << 32))) & 1)) +
              JOIN128(0xFFFFFFFF * ((JOIN128(value_56, value_55) + wide_12) >> 64) + value_55 + value_57, wide_5);
    wide_14 = (uint64)(((JOIN128(value_56, value_55) + wide_12) >> 64) + value_52) + (uint128)0x2763209DD63B4221uLL;
    wide_15 = (uint64)(value_58 - ((JOIN128(value_56, value_55) + wide_12) >> 64 << 32)) + (int128)(*((uint64 *)&wide_14 + 1) - 1LL) +
              0x530FFA32877BCF70LL;
    *((uint64 *)&wide_5 + 1) =
        (*((uint64 *)&wide_15 + 1) - 1LL +
         (uint128)((uint64)wide_5 - ((value_9 - (value_58 < (uint64)((JOIN128(value_56, value_55) + wide_12) >> 64 << 32))) & 1)) +
         0x1A5DDF5408DED12ALL) >>
        64;
    *(uint64 *)&wide_12 = *((uint64 *)&wide_15 + 1) - 1LL + wide_5 -
                          ((value_9 - (value_58 < (uint64)((JOIN128(value_56, value_55) + wide_12) >> 64 << 32))) & 1) +
                          0x1A5DDF5408DED12ALL;
    *(uint64 *)&wide_5 = *((uint64 *)&wide_13 + 1) + *((uint64 *)&wide_5 + 1) - 1LL + 0x23CFF9E2FB78B7CCLL;
    value_59 = ((*((uint64 *)&wide_13 + 1) + (int128)(*((uint64 *)&wide_5 + 1) - 1LL) + (uint128)0x23CFF9E2FB78B7CCuLL) >> 64) - 1;
    value_60 = value_59 & 1;
    value_61 = ((uint64)wide_14 - (uint128)(value_59 & 1)) >> 64;
    value_62 = (value_59 << 32) & 0x100000000LL;
    value_64 = value_62 + value_61 + wide_15;
    value_63 = (JOIN128(wide_12, value_62) + JOIN128(value_61, value_61) + (uint64)wide_15) >> 64;
    value_9 = __CFADD__(value_60, wide_5);
    *(uint64 *)&wide_5 = value_60 + wide_5;
    value_65 = (__CFADD__(__CFADD__(wide_12, value_63), wide_5 - value_62) + value_9 - ((uint64)wide_5 < value_62)) & 1;
    *(uint64 *)&wide_5 = value_65 + __CFADD__(wide_12, value_63) + wide_5 - value_62;
    *(uint64 *)&wide_12 = ((uint64)(wide_14 - value_60) - (uint128)value_65) >> 64;
    value_66 = wide_14 - value_60 - value_65;
    value_65 <<= 32;
    wide_16 = JOIN128(value_63, value_65) + JOIN128(wide_12, wide_12) + value_64;
    *(uint64 *)&wide_5 = __CFADD__(value_63, *((uint64 *)&wide_16 + 1)) + wide_5 - value_65;
    value_67 =
        ((__CFADD__(__CFADD__(value_66, 1), 0xFFFFFFFF00000000LL) | (uint8)__CFADD__(wide_16, __CFADD__(value_66, 1) - 0x100000000LL)) -
         1LL) >>
        63;
    value_68 = (int64)((*((uint64 *)&wide_16 + 1) + JOIN128(value_67, value_67)) >> 64) >> 63;
    wide_17 = JOIN128(value_68, value_68) + (uint64)wide_5;
    wide_18 = wide_17 + 0xFFFFFFFF;
    wide_19 = JOIN128(*((uint64 *)&wide_17 + 1), value_68 + (int64)wide_5) + 0xFFFFFFFF;
    value_69 = (*((uint64 *)&wide_19 + 1) - 1LL) & value_66 | -*((uint64 *)&wide_18 + 1) & (value_66 + 1) |
               (*((uint64 *)&wide_19 + 1) - 1LL) & wide_16 |
               -*((uint64 *)&wide_18 + 1) & (wide_16 + __CFADD__(value_66, 1) - 0x100000000LL) |
               (*((uint64 *)&wide_19 + 1) - 1LL) & *((uint64 *)&wide_16 + 1) |
               -*((uint64 *)&wide_18 + 1) & (*((uint64 *)&wide_16 + 1) + value_67) | wide_5 & (*((uint64 *)&wide_19 + 1) - 1LL) |
               -*((uint64 *)&wide_18 + 1) & wide_19;
    *(uint64 *)&wide_12 = pointer_2;
    *pointer_2 = *(uint128 *)vector_2.m256_f32;
    AT(uint128, wide_12, 16) = wide_1;
    wide_20 = *(uint128 *)&vector_1.m256_f32[4];
    AT(uint128, wide_12, 32) = *(uint128 *)vector_1.m256_f32;
    AT(uint128, wide_12, 48) = wide_20;
    AT(Vec256, wide_12, 64) = online_crypto_block_aed1e0;
    return ((HIGH32(value_69) | (uint32)value_69) == 0) & (uint8)(value_74 == 4);
}

// Scalar multiplication of a P-256 point. Careful: this C does not know where the original gets r8, r9 from; the
// ELF uses the exact code.
int64 p256_point_mul(uint128 *pointer_1, int64 arg_1, int64 arg_2) {
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27;
    int64 value_1, value_3, value_5, value_6, value_7, value_8, i, value_9, value_10, value_12, value_13, value_14;
    int value_2, value_4, value_15;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec256 vector_15, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23;
    char value_11;
    char *text_1;
    Vec256 *pointer_2;
    Vec256 *pointer_3;
    uint8 buffer_1[32];
    uint8 buffer_2[32];
    uint8 buffer_3[32];
    uint8 buffer_4[32];
    uint8 buffer_5[32];
    uint8 buffer_6[32];
    uint8 buffer_7[32];
    uint8 buffer_8[32];
    uint128 *pointer_4;

    // Never set in the original either: leftovers of the registers.
    value_9 = 0;
    value_10 = 0;
    wide_2 = pointer_1[1];
    wide_1 = *pointer_1;
    wide_4 = pointer_1[3];
    wide_3 = pointer_1[2];
    wide_6 = pointer_1[5];
    wide_5 = pointer_1[4];
    value_1 = 2;
    text_1 = &value_11;
    value_13 = arg_2;
    value_14 = arg_1;
    pointer_4 = pointer_1;
    *(uint128 *)vector_6.m256_f32 = wide_5;
    *(uint128 *)&vector_6.m256_f32[4] = wide_6;
    *(uint128 *)vector_5.m256_f32 = wide_3;
    *(uint128 *)&vector_5.m256_f32[4] = wide_4;
    *(uint128 *)vector_4.m256_f32 = wide_1;
    *(uint128 *)&vector_4.m256_f32[4] = wide_2;
    do {
        wide_8 = *(uint128 *)&vector_1.m256_f32[24 * ((uint32)value_1 >> 1) + 4];
        wide_7 = *(uint128 *)&vector_1.m256_f32[24 * ((uint32)value_1 >> 1)];
        wide_10 = *(uint128 *)&vector_2.m256_f32[24 * ((uint32)value_1 >> 1) + 4];
        wide_9 = *(uint128 *)&vector_2.m256_f32[24 * ((uint32)value_1 >> 1)];
        wide_12 = *(uint128 *)&vector_3.m256_f32[24 * ((uint32)value_1 >> 1) + 4];
        wide_11 = *(uint128 *)&vector_3.m256_f32[24 * ((uint32)value_1 >> 1)];
        *((uint128 *)text_1 + 4) = wide_11;
        *((uint128 *)text_1 + 5) = wide_12;
        *((uint128 *)text_1 + 2) = wide_9;
        *((uint128 *)text_1 + 3) = wide_10;
        *(uint128 *)text_1 = wide_7;
        *((uint128 *)text_1 + 1) = wide_8;
        if ((value_1 & 1) != 0)
            p256_point_add((uint64 *)text_1, (int64)(&vector_4 + 3 * ((uint32)value_1 >> 1)));
        else
            p256_point_double((uint64 *)text_1);
        ++value_1;
        text_1 += 96;
    } while (value_1 != 16);
    wide_14 = *(uint128 *)&vector_6.m256_f32[4];
    wide_13 = *(uint128 *)vector_6.m256_f32;
    vector_6 = vector_7;
    *(uint128 *)vector_23.m256_f32 = wide_13;
    *(uint128 *)&vector_23.m256_f32[4] = wide_14;
    *(uint128 *)vector_7.m256_f32 = wide_13;
    *(uint128 *)&vector_7.m256_f32[4] = wide_14;
    ((uint64 (*)())p256_montymul)(&vector_21, &vector_6, &vector_7, *(double *)&wide_13);
    wide_16 = *(uint128 *)&vector_8.m256_f32[4];
    wide_15 = *(uint128 *)vector_8.m256_f32;
    vector_8 = vector_9;
    *(uint128 *)vector_23.m256_f32 = wide_15;
    *(uint128 *)&vector_23.m256_f32[4] = wide_16;
    *(uint128 *)vector_9.m256_f32 = wide_15;
    *(uint128 *)&vector_9.m256_f32[4] = wide_16;
    ((uint64 (*)())p256_montymul)(buffer_1, &vector_8, &vector_9, *(double *)&wide_15);
    wide_18 = *(uint128 *)&vector_10.m256_f32[4];
    wide_17 = *(uint128 *)vector_10.m256_f32;
    vector_10 = vector_11;
    *(uint128 *)vector_23.m256_f32 = wide_17;
    *(uint128 *)&vector_23.m256_f32[4] = wide_18;
    *(uint128 *)vector_11.m256_f32 = wide_17;
    *(uint128 *)&vector_11.m256_f32[4] = wide_18;
    ((uint64 (*)())p256_montymul)(buffer_2, &vector_10, &vector_11, *(double *)&wide_17);
    wide_20 = *(uint128 *)&vector_12.m256_f32[4];
    wide_19 = *(uint128 *)vector_12.m256_f32;
    vector_12 = vector_13;
    *(uint128 *)vector_23.m256_f32 = wide_19;
    *(uint128 *)&vector_23.m256_f32[4] = wide_20;
    *(uint128 *)vector_13.m256_f32 = wide_19;
    *(uint128 *)&vector_13.m256_f32[4] = wide_20;
    ((uint64 (*)())p256_montymul)(buffer_3, &vector_12, &vector_13, *(double *)&wide_19);
    wide_22 = *(uint128 *)&vector_14.m256_f32[4];
    wide_21 = *(uint128 *)vector_14.m256_f32;
    vector_14 = vector_15;
    *(uint128 *)vector_23.m256_f32 = wide_21;
    *(uint128 *)&vector_23.m256_f32[4] = wide_22;
    *(uint128 *)vector_15.m256_f32 = wide_21;
    *(uint128 *)&vector_15.m256_f32[4] = wide_22;
    ((uint64 (*)())p256_montymul)(buffer_4, &vector_14, &vector_15, *(double *)&wide_21);
    wide_24 = *(uint128 *)&vector_16.m256_f32[4];
    wide_23 = *(uint128 *)vector_16.m256_f32;
    vector_16 = vector_17;
    *(uint128 *)vector_23.m256_f32 = wide_23;
    *(uint128 *)&vector_23.m256_f32[4] = wide_24;
    *(uint128 *)vector_17.m256_f32 = wide_23;
    *(uint128 *)&vector_17.m256_f32[4] = wide_24;
    ((uint64 (*)())p256_montymul)(buffer_5, &vector_16, &vector_17, *(double *)&wide_23);
    wide_25 = *(uint128 *)&vector_18.m256_f32[4];
    wide_26 = *(uint128 *)vector_18.m256_f32;
    vector_18 = vector_19;
    *(uint128 *)vector_23.m256_f32 = wide_26;
    *(uint128 *)&vector_23.m256_f32[4] = wide_25;
    *(uint128 *)vector_19.m256_f32 = wide_26;
    *(uint128 *)&vector_19.m256_f32[4] = wide_25;
    ((uint64 (*)())p256_montymul)(buffer_6, &vector_18, &vector_19, *(double *)&wide_26);
    *(uint64 *)&wide_26 = *(uint64 *)vector_20.m256_f32;
    value_2 = 1;
    value_3 = 2;
    vector_22 = vector_20;
    vector_20 = online_crypto_block_aed1e0;
    do {
        ((uint64 (*)())p256_montymul)(&vector_6, &vector_6, buffer_1, *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_7, &vector_7, buffer_1, *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_8, &vector_8, &vector_21 + ((2u >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_9, &vector_9, &vector_21 + ((3u >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_10, &vector_10, &vector_21 + ((4u >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_11, &vector_11, &vector_21 + ((5u >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_12, &vector_12, &vector_21 + ((6u >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_13, &vector_13, &vector_21 + ((7u >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_14, &vector_14, &vector_21 + ((8u >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_15, &vector_15, &vector_21 + ((9u >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_16, &vector_16, &vector_21 + ((0xAu >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_17, &vector_17, &vector_21 + ((0xBu >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_18, &vector_18, &vector_21 + ((0xCu >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_19, &vector_19, &vector_21 + ((0xDu >> value_2) ^ 1), *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(&vector_20, &vector_20, &vector_21 + ((0xEu >> value_2) ^ 1), *(double *)&wide_26);
        value_12 = value_3;
        value_15 = ((int)value_3 + 14) >> value_2;
        value_4 = value_15 >> 1;
        if (value_15 >> 1 > 0) {
            pointer_2 = &vector_21;
            value_5 = (uint32)value_4;
            pointer_3 = &vector_21;
            do {
                ((uint64 (*)())p256_montymul)(pointer_3, pointer_2, &pointer_2[1], *(double *)&wide_26);
                pointer_2 += 2;
                ++pointer_3;
                --value_5;
            } while (value_5);
        }
        if ((value_15 & 1) != 0) {
            value_6 = 8LL * value_15;
            value_7 = 8LL * value_4;
            wide_27 = *(uint128 *)&vector_21.m256_f32[value_6 + 4];
            wide_26 = *(uint128 *)&vector_21.m256_f32[value_6];
            *(uint128 *)&vector_21.m256_f32[value_7] = wide_26;
            *(uint128 *)&vector_21.m256_f32[value_7 + 4] = wide_27;
        }
        ++value_2;
        value_3 = (uint32)(2 * value_12);
    } while (value_2 != 4);
    p256_field_invert(&vector_23, &vector_21);
    value_8 = 0;
    for (i = 0; i != 1440; i += 96) {
        ((uint64 (*)())p256_montymul)(buffer_7, (char *)&vector_6 + i, &vector_23, *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(buffer_8, buffer_7, buffer_7, *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)(buffer_7, buffer_7, buffer_8, *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)((char *)&vector_4 + value_8, (char *)&vector_4 + i, buffer_8, *(double *)&wide_26);
        ((uint64 (*)())p256_montymul)((char *)&vector_5 + value_8, (char *)&vector_5 + i, buffer_7, *(double *)&wide_26);
        value_8 += 64;
    }
    return ((int64 (*)(uint128 *, Vec256 *, int64, int64, int64, int64, double, double, double))p256_point_mulgen)(
        pointer_4, &vector_4, value_14, value_13, value_9, value_10, *(double *)&wide_26, AS_DOUBLE(1), *(double *)&wide_11);
}

// Converts a point to affine form and writes it.
int64 p256_point_encode(int64 arg_1, int64 arg_2) {
    uint64 value_1, value_2, value_3, value_4, value_5, value_6, value_8, value_10, value_24, value_25, value_26, value_28, value_29,
        value_31;
    uint64 value_33, value_35, value_36, value_37, value_40, value_41, value_42, value_44;
    int128 wide_1, wide_6, wide_7, wide_8;
    int64 value_7;
    int64 value_9, value_11, value_12, value_13, value_14, value_15, value_16, value_17, value_18, value_19, value_20, value_21, value_22,
        value_23;
    int64 value_27, value_30, value_32, value_34, value_38, value_39, value_43, value_45;
    uint128 wide_2, wide_3, wide_4, wide_5;
    Vec128 vector_1;

    value_38 = arg_2;
    p256_field_invert(&wide_7, arg_2 + 64);
    p256_montymul(&value_35, &wide_7, &wide_7);
    p256_montymul(&wide_7, &wide_7, &value_35);
    p256_montymul(&value_35, arg_2, &value_35);
    p256_montymul(&wide_7, arg_2 + 32, &wide_7);
    p256_montymul(&value_35, &value_35, &online_crypto_data_349cea0);
    p256_montymul(&wide_7, &wide_7, &online_crypto_data_349cea0);
    value_1 = value_37;
    value_2 = value_35;
    value_3 = value_36;
    wide_8 = wide_7;
    value_6 = value_36;
    value_41 = value_37;
    wide_1 = wide_7 + 1;
    value_39 = wide_7 + 1;
    value_7 =
        __CFADD__(*((uint64 *)&wide_1 + 1), 0xFFFFFFFF00000000LL) + (uint64)__CFADD__(__CFADD__(wide_7, 1), *((uint64 *)&wide_7 + 1)) - 1;
    value_43 = *((uint64 *)&wide_1 + 1) - 0x100000000LL;
    *(uint8 *)arg_1 = 4;
    value_42 = value_8;
    value_40 = value_1 + (value_7 >> 63);
    value_9 = (int64)((JOIN128(value_7 >> 63, value_1) + (uint64)(value_7 >> 63)) >> 64) >> 63;
    wide_2 = JOIN128(value_9, value_9) + value_8;
    value_45 = -(__CFADD__(value_9 + value_8, 0xFFFFFFFFLL) + *((uint64 *)&wide_2 + 1));
    value_10 = ((wide_2 + 0xFFFFFFFF) >> 64) - 1;
    wide_3 = JOIN128(value_36, value_2) + 1;
    value_44 = value_2 + 1;
    value_11 =
        (int64)(__CFADD__(*((uint64 *)&wide_3 + 1), 0xFFFFFFFF00000000LL) + (uint64)__CFADD__(__CFADD__(value_2, 1), value_6) - 1) >> 63;
    wide_4 = value_4 + JOIN128(value_11, value_11);
    wide_5 = JOIN128(*((int64 *)&wide_4 + 1) >> 63, *((int64 *)&wide_4 + 1) >> 63) + value_5;
    value_13 = wide_5 >> 64;
    value_12 = wide_5;
    value_14 = -(__CFADD__(value_12, 0xFFFFFFFFLL) + value_13);
    value_15 = value_45;
    value_16 = __CFADD__(value_12, 0xFFFFFFFFLL) + value_13 - 1;
    value_17 = value_16 & value_2;
    value_18 = value_16 & value_3;
    value_19 = value_16 & value_4;
    value_20 = value_5 & value_16;
    value_21 = *((uint64 *)&wide_8 + 1);
    value_22 = value_20 | value_14 & (value_12 + 0xFFFFFFFFLL);
    value_23 = value_19 | value_14 & wide_4;
    value_24 = value_41;
    AT(uint8, arg_1, 1) = HIGH8(value_22);
    value_25 = value_10 & value_21;
    AT(uint8, arg_1, 2) = BYTE6(value_22);
    value_26 = value_10 & value_24;
    AT(uint8, arg_1, 3) = BYTE5(value_22);
    AT(uint8, arg_1, 4) = BYTE4(value_22);
    AT(uint8, arg_1, 5) = BYTE3(value_22);
    AT(uint8, arg_1, 6) = BYTE2(value_22);
    AT(uint8, arg_1, 7) = BYTE1(value_22);
    AT(uint8, arg_1, 8) = value_22;
    value_27 = wide_8;
    AT(uint8, arg_1, 9) = HIGH8(value_23);
    AT(uint8, arg_1, 10) = BYTE6(value_23);
    value_28 = value_10 & value_27;
    value_29 = value_42 & value_10;
    AT(uint8, arg_1, 11) = BYTE5(value_23);
    AT(uint8, arg_1, 12) = BYTE4(value_23);
    AT(uint8, arg_1, 13) = BYTE3(value_23);
    AT(uint8, arg_1, 14) = BYTE2(value_23);
    AT(uint8, arg_1, 15) = BYTE1(value_23);
    AT(uint8, arg_1, 16) = value_23;
    LOW16(value_23) = value_18 | value_14 & WORD4(wide_3);
    AT(uint8, arg_1, 17) = (value_18 | value_14 & (uint64)(*((uint64 *)&wide_3 + 1) - 0x100000000LL)) >> 56;
    AT(uint16, arg_1, 18) = JOIN16((uint16)((value_18 | value_14 & (uint64)(*((uint64 *)&wide_3 + 1) - 0x100000000LL)) >> 32) >> 8,
                                   (value_18 | value_14 & (uint64)(*((uint64 *)&wide_3 + 1) - 0x100000000LL)) >> 48);
    AT(uint8, arg_1, 20) = (value_18 | value_14 & (uint64)(*((uint64 *)&wide_3 + 1) - 0x100000000LL)) >> 32;
    AT(uint8, arg_1, 21) = ((uint32)value_18 | (uint32)value_14 & DWORD2(wide_3)) >> 24;
    AT(uint8, arg_1, 22) = ((uint32)value_18 | (uint32)value_14 & DWORD2(wide_3)) >> 16;
    AT(uint8, arg_1, 23) = BYTE1(value_23);
    AT(uint8, arg_1, 24) = value_23;
    value_30 = value_17 | value_14 & value_44;
    AT(uint8, arg_1, 25) = HIGH8(value_30);
    AT(uint8, arg_1, 26) = BYTE6(value_30);
    AT(uint8, arg_1, 27) = BYTE5(value_30);
    AT(uint8, arg_1, 28) = BYTE4(value_30);
    AT(uint8, arg_1, 29) = BYTE3(value_30);
    AT(uint8, arg_1, 30) = BYTE2(value_30);
    AT(uint8, arg_1, 31) = BYTE1(value_30);
    AT(uint8, arg_1, 32) = value_30;
    LOW16(value_30) = value_29 | value_15 & (wide_2 - 1);
    AT(uint8, arg_1, 33) = (value_29 | value_15 & ((uint64)wide_2 + 0xFFFFFFFFLL)) >> 56;
    AT(uint16, arg_1, 34) = JOIN16((uint16)((value_29 | value_15 & ((uint64)wide_2 + 0xFFFFFFFFLL)) >> 32) >> 8,
                                   (value_29 | value_15 & ((uint64)wide_2 + 0xFFFFFFFFLL)) >> 48);
    AT(uint8, arg_1, 36) = (value_29 | value_15 & ((uint64)wide_2 + 0xFFFFFFFFLL)) >> 32;
    AT(uint8, arg_1, 37) = ((uint32)value_29 | (uint32)value_15 & ((uint32)wide_2 - 1)) >> 24;
    AT(uint8, arg_1, 38) = ((uint32)value_29 | (uint32)value_15 & ((uint32)wide_2 - 1)) >> 16;
    AT(uint8, arg_1, 39) = BYTE1(value_30);
    AT(uint8, arg_1, 40) = value_30;
    value_31 = value_26 | value_15 & value_40;
    AT(uint8, arg_1, 41) = HIGH8(value_31);
    AT(uint8, arg_1, 42) = BYTE6(value_31);
    AT(uint8, arg_1, 43) = BYTE5(value_31);
    AT(uint8, arg_1, 44) = BYTE4(value_31);
    AT(uint8, arg_1, 45) = BYTE3(value_31);
    AT(uint8, arg_1, 46) = BYTE2(value_31);
    AT(uint8, arg_1, 47) = BYTE1(value_31);
    AT(uint8, arg_1, 48) = value_31;
    value_32 = value_25 | value_15 & value_43;
    AT(uint8, arg_1, 49) = HIGH8(value_32);
    AT(uint8, arg_1, 50) = BYTE6(value_32);
    AT(uint8, arg_1, 51) = BYTE5(value_32);
    AT(uint8, arg_1, 52) = BYTE4(value_32);
    AT(uint8, arg_1, 53) = BYTE3(value_32);
    AT(uint8, arg_1, 54) = BYTE2(value_32);
    AT(uint8, arg_1, 55) = BYTE1(value_32);
    AT(uint8, arg_1, 56) = value_32;
    value_33 = value_28 | value_15 & value_39;
    AT(uint8, arg_1, 57) = HIGH8(value_33);
    AT(uint8, arg_1, 58) = BYTE6(value_33);
    AT(uint8, arg_1, 59) = BYTE5(value_33);
    AT(uint8, arg_1, 60) = BYTE4(value_33);
    AT(uint8, arg_1, 61) = BYTE3(value_33);
    AT(uint8, arg_1, 62) = BYTE2(value_33);
    value_34 = value_38;
    AT(uint8, arg_1, 63) = BYTE1(value_33);
    AT(uint8, arg_1, 64) = value_33;
    vector_1 = (Vec128)(AT(uint128, value_34, 64) | AT(uint128, value_34, 80));
    wide_6 = *(uint128 *)&vector_1 | *(uint128 *)&PUT_DOWN(v_pshufd(vector_1, 238));
    return (DWORD1(wide_6) | (uint32)wide_6) != 0;
}

// P-256 field Montgomery multiplication.
uint64 p256_montymul(uint64 *pointer_1, uint64 *pointer_2, uint64 *pointer_3) {
    uint64 value_1, value_3, value_5, value_7, value_8, value_10, value_11, value_12, value_14, value_15, value_16, result, value_20;
    int64 value_2, value_4, value_6, value_9, value_13, value_17, value_19;
    uint128 wide_1, wide_2, wide_3, wide_4;
    bool value_18;

    value_1 = *pointer_3;
    value_2 = 1;
    value_3 = value_1 * *pointer_2;
    value_20 = value_1;
    value_4 = (value_1 * (uint128)(uint64)*pointer_2) >> 64;
    value_5 = pointer_3[2];
    value_6 = value_4 + (value_3 << 32);
    wide_1 = value_3 + pointer_3[3] * (uint128)(uint64)*pointer_2 +
             ((value_5 * (uint128)(uint64)*pointer_2 + HIGH32(value_3) +
               (uint64)(__CFADD__(value_4, value_3 << 32) + ((0 * (uint128)(uint64)*pointer_2) >> 64))) >>
              64);
    value_7 = (wide_1 + value_3 * (uint128)0xFFFFFFFF00000000LL) >> 64;
    value_8 = __CFADD__(__CFADD__(wide_1, 0xFFFFFFFF00000000LL * value_3), (value_3 * (uint128)0xFFFFFFFF00000000LL) >> 64) |
              (uint8)__CFADD__(*((uint64 *)&wide_1 + 1), value_7);
    *((uint64 *)&wide_2 + 1) = wide_1 - (value_3 << 32);
    do {
        value_9 = pointer_2[value_2] * value_20;
        value_10 = pointer_2[value_2];
        value_11 = value_6 + value_9;
        value_12 = (JOIN128((0 + value_10 * (uint128)0LL) >> 64, (value_10 * (uint128)value_20) >> 64) + __CFADD__(value_6, value_9)) >> 64;
        value_13 = ((value_10 * (uint128)value_20) >> 64) + __CFADD__(value_6, value_9);
        value_14 = *((uint64 *)&wide_2 + 1) + value_10 * value_5 + value_12;
        value_16 = (((*((uint64 *)&wide_2 + 1) + value_10 * (uint128)value_5 + value_12) >> 64) + value_7 + value_10 * (uint128)0LL) >> 64;
        value_15 = ((*((uint64 *)&wide_2 + 1) + value_10 * (uint128)value_5 + value_12) >> 64) + value_7;
        value_17 = (0 * (uint128)0xFFFFFFFF00000001LL) >> 64;
        value_6 = value_13;
        wide_2 = JOIN128(value_15, value_14) + HIGH32(value_11);
        value_18 = __CFADD__(__CFADD__(value_15, *((uint64 *)&wide_2 + 1)), value_17);
        value_19 = __CFADD__(value_15, *((uint64 *)&wide_2 + 1)) + value_17;
        value_18 |= __CFADD__(value_16 + value_8, value_19);
        value_7 = value_16 + value_8 + value_19;
        value_8 = (JOIN128(value_18, value_8) + value_16) >> 64;
        ++value_2;
    } while (value_2 != 4);
    result = value_8 << 32;
    wide_3 = (uint64)wide_2 - (uint128)(value_8 << 32) + __CFADD__(value_8, value_13);
    wide_4 = JOIN128(*((int64 *)&wide_3 + 1) >> 63, *((int64 *)&wide_3 + 1) >> 63) + *((uint64 *)&wide_2 + 1);
    *pointer_1 = value_8 + value_13;
    pointer_1[1] = wide_3;
    pointer_1[2] = wide_4;
    pointer_1[3] = (*((int64 *)&wide_4 + 1) >> 63) + (value_8 << 32) + value_7 - value_8;
    return result;
}

// Doubles a P-256 point.
#ifdef TO_READ // Not accepted by the compiler yet; the ELF has it from exact/loader/online_crypto.s.
uint64 p256_point_double(uint64 *pointer_1) {
    uint64 value_1, value_2, value_3, value_5, value_8, value_9, value_10, value_11, value_13, value_14, value_15, value_16, value_19,
        value_20;
    uint64 value_22, value_23, value_24, value_27, value_29, value_35, value_40, value_42, value_43, value_44, value_46, value_47, value_48,
        value_49;
    uint64 value_50, value_51, value_54, value_56, value_57, value_58, value_59, value_60, value_61, value_62, value_63, value_64, value_65,
        value_66;
    uint64 value_67, value_68, value_69, value_70, value_72, value_73, value_74, value_75, value_78, value_81, value_82, value_83, value_84,
        value_85;
    uint64 result, value_86, value_87, value_88, value_89, value_91;
    int128 wide_1, wide_2, wide_3, wide_7, wide_10, wide_11, wide_13, wide_14, wide_18, wide_41, wide_43;
    int64 value_4, value_28, value_31, value_37, value_52;
    bool value_6, value_30, value_53, value_79;
    int64 value_7, value_12, value_17, value_18, value_21, value_25, value_26, value_32, value_33, value_34, value_36, value_38, value_39,
        value_41;
    int64 value_45, value_55, value_71, value_76, value_77, value_80, value_90, value_92;
    uint128 wide_4, wide_5, wide_6, wide_8, wide_9, wide_12, wide_15, wide_16, wide_17, wide_19, wide_20, wide_21, wide_22, wide_23;
    uint128 wide_24, wide_25, wide_26, wide_27, wide_28, wide_29, wide_30, wide_31, wide_32, wide_33, wide_34, wide_35, wide_36, wide_37;
    uint128 wide_38, wide_39, wide_40, wide_42, wide_44;
    char *text_1;
    uint64 *pointer_2;
    uint64 *pointer_3;
    uint64 *pointer_4;
    uint8 buffer_1[24];
    uint64 *pointer_5;
    uint64 *pointer_6;

    pointer_5 = pointer_1 + 8;
    p256_montymul(&wide_43, pointer_5, pointer_5);
    value_1 = pointer_1[1];
    value_2 = *pointer_1;
    value_3 = pointer_1[2];
    pointer_4 = pointer_1;
    wide_1 = JOIN128(value_1, value_2) + wide_43;
    value_4 = __CFADD__(__CFADD__(value_2, wide_43), value_1);
    value_5 = pointer_1[3];
    value_6 = __CFADD__(__CFADD__(*((uint64 *)&wide_43 + 1), __CFADD__(value_2, wide_43) + value_1), value_4);
    value_7 = __CFADD__(*((uint64 *)&wide_43 + 1), __CFADD__(value_2, wide_43) + value_1) + value_4;
    value_6 |= __CFADD__(value_3, value_7);
    value_7 += value_3;
    value_8 = value_6 + __CFADD__(wide_44, value_7) + value_5 + *((uint64 *)&wide_44 + 1);
    pointer_6 = (uint64 *)__CFADD__(value_5, *((uint64 *)&wide_44 + 1));
    LOW8(value_92) = __CFADD__(__CFADD__(wide_44, value_7), value_5 + *((uint64 *)&wide_44 + 1)) |
                     __CFADD__(value_6, __CFADD__(wide_44, value_7) + value_5 + *((uint64 *)&wide_44 + 1));
    value_9 = (uint64)pointer_6 + (uint8)value_92;
    value_10 = (value_2 - (uint128)(uint64)wide_43) >> 64;
    value_12 = (JOIN128(value_10, value_10) + value_1 - (uint128) * ((uint64 *)&wide_43 + 1)) >> 64;
    value_11 = value_10 + value_1 - *((uint64 *)&wide_43 + 1);
    *(uint64 *)&wide_2 = (value_12 + value_3 - (uint128)(uint64)wide_44) >> 64;
    value_13 = value_12 + value_3 - wide_44;
    *((uint64 *)&wide_2 + 1) = (value_5 - (uint128) * ((uint64 *)&wide_44 + 1)) >> 64;
    wide_3 = wide_2 + JOIN128((int64)wide_2 >> 63, value_5 - *((uint64 *)&wide_44 + 1));
    *(uint64 *)&wide_2 = ((wide_2 + JOIN128((int64)wide_2 >> 63, value_5 - *((uint64 *)&wide_44 + 1))) >> 64) & 1;
    value_14 = (value_2 - (uint64)wide_43 - (uint128)(BYTE8(wide_3) & 1)) >> 64;
    value_15 = (*((uint64 *)&wide_3 + 1) << 32) & 0x100000000LL;
    value_90 = 0x100000000LL;
    wide_4 = JOIN128(value_13, value_15) + JOIN128(value_14, value_14) + value_11;
    value_16 = (__CFADD__(__CFADD__(value_13, *((uint64 *)&wide_4 + 1)), wide_2 + wide_3 - value_15) + __CFADD__(wide_2, wide_3) -
                ((uint64)wide_2 + (uint64)wide_3 < value_15)) &
               1;
    value_17 = value_16 + __CFADD__(value_13, *((uint64 *)&wide_4 + 1)) + wide_2 + wide_3 - value_15;
    value_6 = (uint8)value_92 != 0;
    LOW8(value_92) = value_92 - 1;
    text_1 = (char *)pointer_6 + value_6 + (uint64)wide_1;
    value_18 = __CFADD__(value_6, wide_1) | (uint8)__CFADD__(pointer_6, value_6 + (uint64)wide_1);
    value_19 = value_18 + *((uint64 *)&wide_1 + 1) - (value_9 << 32);
    wide_5 =
        JOIN128(-(int64)((__CFADD__(value_18, *((uint64 *)&wide_1 + 1)) - (value_18 + *((uint64 *)&wide_1 + 1) < value_9 << 32)) & 1),
                -(int64)((__CFADD__(value_18, *((uint64 *)&wide_1 + 1)) - (value_18 + *((uint64 *)&wide_1 + 1) < value_9 << 32)) & 1)) +
        (uint64)(wide_44 + value_7);
    wide_6 = *((int64 *)&wide_5 + 1) + (value_9 << 32) + value_8 - (uint128)value_9;
    value_6 = __CFADD__(__CFADD__(*((uint64 *)&wide_6 + 1), text_1), value_19);
    value_20 = __CFADD__(*((uint64 *)&wide_6 + 1), text_1) + value_19;
    value_91 = (uint64)&text_1[*((uint64 *)&wide_6 + 1)];
    *(uint64 *)buffer_1 = value_20 - (*((uint64 *)&wide_6 + 1) << 32);
    *((uint64 *)&wide_2 + 1) = wide_6 + 0xFFFFFFFFLL * *((uint64 *)&wide_6 + 1);
    *(uint64 *)&wide_2 = -(int64)((value_6 - (value_20 < *((uint64 *)&wide_6 + 1) << 32)) & 1);
    *(uint128 *)&buffer_1[8] = wide_2 + JOIN128(wide_2, wide_5);
    *(uint64 *)&wide_2 = (value_2 - (uint64)wide_43 - (BYTE8(wide_3) & 1) - (uint128)value_16) >> 64;
    value_21 = value_2 - wide_43 - (BYTE8(wide_3) & 1) - value_16;
    value_16 <<= 32;
    *(uint64 *)&wide_43 = value_21;
    *((uint64 *)&wide_43 + 1) = wide_2 + wide_4 + value_16;
    wide_44 = JOIN128(value_17 - value_16, *((uint64 *)&wide_4 + 1)) + ((JOIN128(wide_2, wide_2) + (uint64)wide_4 + value_16) >> 64);
    p256_montymul(&wide_41, &wide_43, &value_91);
    value_22 = *((uint64 *)&wide_42 + 1) >> 63 << 32;
    value_24 = (((uint64)wide_41 >> 63) + 2LL * *((uint64 *)&wide_41 + 1) - (uint128)value_22) >> 64;
    value_23 = ((uint64)wide_41 >> 63) + 2LL * *((uint64 *)&wide_41 + 1) - value_22;
    wide_8 = JOIN128(value_24, value_24) + (uint64)((*((uint64 *)&wide_41 + 1) >> 63) + 2 * wide_42);
    *(uint64 *)&wide_7 = wide_8;
    value_25 = (*((uint64 *)&wide_42 + 1) >> 63) + 2 * wide_41;
    wide_9 = *((int64 *)&wide_8 + 1) + ((uint64)wide_42 >> 63) - (uint128)(*((uint64 *)&wide_42 + 1) >> 63) +
             (uint64)(2LL * *((uint64 *)&wide_42 + 1)) + value_22;
    value_6 = __CFADD__(*((uint64 *)&wide_9 + 1), value_25);
    value_26 = *((uint64 *)&wide_9 + 1) + value_25;
    value_28 = value_6;
    value_6 = __CFADD__(value_6, value_23);
    value_27 = value_28 + value_23;
    LOW8(value_9) = value_6;
    value_6 = value_27 < *((uint64 *)&wide_9 + 1) << 32;
    value_29 = value_27 - (*((uint64 *)&wide_9 + 1) << 32);
    *((uint64 *)&wide_7 + 1) = -(int64)(((uint8)value_9 - value_6) & 1);
    wide_10 = JOIN128(0xFFFFFFFFLL * *((uint64 *)&wide_9 + 1) + (int64)wide_9, *((uint64 *)&wide_7 + 1)) + wide_7;
    wide_11 = wide_41 + JOIN128(value_29, value_26);
    value_30 = __CFADD__(__CFADD__(wide_41, value_26), *((uint64 *)&wide_41 + 1));
    *(uint64 *)&wide_7 = wide_42 + *((uint64 *)&wide_7 + 1) + wide_8;
    value_31 = __CFADD__(wide_42, *((uint64 *)&wide_7 + 1) + wide_8);
    value_32 = __CFADD__(*((uint64 *)&wide_42 + 1), *((uint64 *)&wide_10 + 1));
    value_6 = __CFADD__(__CFADD__(value_29, (wide_41 + JOIN128(value_29, value_26)) >> 64), wide_7);
    *(uint64 *)&wide_7 = __CFADD__(value_29, (wide_41 + JOIN128(value_29, value_26)) >> 64) + (uint64)wide_7;
    value_34 = value_6 | (uint8)__CFADD__(value_30, wide_7);
    value_6 = __CFADD__(value_34, value_31);
    value_33 = value_34 + value_31;
    value_6 |= __CFADD__(*((uint64 *)&wide_42 + 1) + *((uint64 *)&wide_10 + 1), value_33);
    value_35 = value_6 + value_32;
    value_37 = value_6;
    value_6 = __CFADD__(value_37, wide_41 + value_26);
    value_36 = value_37 + wide_41 + value_26;
    value_6 |= __CFADD__(value_32, value_36);
    value_36 += value_32;
    value_38 = value_6 + *((uint64 *)&wide_11 + 1) - (value_35 << 32);
    value_39 =
        (JOIN128(
             -(int64)((__CFADD__(value_6, *((uint64 *)&wide_11 + 1)) - ((uint64)value_6 + *((uint64 *)&wide_11 + 1) < value_35 << 32)) & 1),
             -(int64)((__CFADD__(value_6, *((uint64 *)&wide_11 + 1)) - ((uint64)value_6 + *((uint64 *)&wide_11 + 1) < value_35 << 32)) &
                      1)) +
         value_30 + (uint64)wide_7) >>
        64;
    *(uint64 *)&wide_7 =
        value_30 + (uint64)wide_7 -
        ((__CFADD__(value_6, *((uint64 *)&wide_11 + 1)) - ((uint64)value_6 + *((uint64 *)&wide_11 + 1) < value_35 << 32)) & 1);
    wide_12 = value_39 + (value_35 << 32) + (uint64)(*((uint64 *)&wide_42 + 1) + *((uint64 *)&wide_10 + 1) + value_33) - (uint128)value_35;
    value_6 = __CFADD__(__CFADD__(*((uint64 *)&wide_12 + 1), value_36), value_38);
    value_40 = __CFADD__(*((uint64 *)&wide_12 + 1), value_36) + value_38;
    *(uint64 *)&wide_43 = *((uint64 *)&wide_12 + 1) + value_36;
    *((uint64 *)&wide_43 + 1) = value_40 - (*((uint64 *)&wide_12 + 1) << 32);
    *((uint64 *)&wide_13 + 1) = 0xFFFFFFFFLL * *((uint64 *)&wide_12 + 1) + wide_12;
    *(uint64 *)&wide_13 = -(int64)((value_6 - (value_40 < *((uint64 *)&wide_12 + 1) << 32)) & 1);
    wide_44 = wide_13 + JOIN128(wide_13, wide_7);
    pointer_6 = pointer_4 + 4;
    p256_montymul(&wide_41, pointer_4 + 4, pointer_4 + 4);
    value_41 = (*((uint64 *)&wide_42 + 1) >> 63) + 2 * wide_41;
    value_42 = *((uint64 *)&wide_42 + 1) >> 63 << 32;
    *((uint64 *)&wide_7 + 1) = (((uint64)wide_41 >> 63) + 2LL * *((uint64 *)&wide_41 + 1) - (uint128)value_42) >> 64;
    value_43 = ((uint64)wide_41 >> 63) + 2LL * *((uint64 *)&wide_41 + 1) - value_42;
    *(uint64 *)&wide_7 = (*((uint64 *)&wide_41 + 1) >> 63) + 2 * wide_42;
    wide_14 = *((uint64 *)&wide_7 + 1) + wide_7;
    wide_15 = *((int64 *)&wide_14 + 1) + value_42 + (uint64)(2LL * *((uint64 *)&wide_42 + 1)) + ((uint64)wide_42 >> 63) -
              (uint128)(*((uint64 *)&wide_42 + 1) >> 63);
    value_6 = __CFADD__(__CFADD__(*((uint64 *)&wide_15 + 1), value_41), value_43);
    value_44 = __CFADD__(*((uint64 *)&wide_15 + 1), value_41) + value_43;
    *(uint64 *)&wide_41 = *((uint64 *)&wide_15 + 1) + value_41;
    *((uint64 *)&wide_41 + 1) = value_44 - (*((uint64 *)&wide_15 + 1) << 32);
    value_45 = -(int64)((value_6 - (value_44 < *((uint64 *)&wide_15 + 1) << 32)) & 1);
    wide_42 = JOIN128(0xFFFFFFFFLL * *((uint64 *)&wide_15 + 1) + (int64)wide_15, value_45) + JOIN128(value_45, wide_14);
    p256_montymul(&value_91, pointer_4, (uint64 *)&wide_41);
    value_46 = (*(uint64 *)&buffer_1[16] >> 63) + 2 * value_91;
    value_47 = *(uint64 *)&buffer_1[16] >> 63 << 32;
    value_48 = ((value_91 >> 63) + 2LL * *(uint64 *)buffer_1 - (uint128)value_47) >> 64;
    value_49 = (value_91 >> 63) + 2LL * *(uint64 *)buffer_1 - value_47;
    wide_16 = (int64)((JOIN128(value_48, value_48) + (uint64)((*(uint64 *)buffer_1 >> 63) + 2LL * *(uint64 *)&buffer_1[8])) >> 64) +
              value_47 + (*(uint64 *)&buffer_1[8] >> 63) - (uint128)(*(uint64 *)&buffer_1[16] >> 63) +
              (uint64)(2LL * *(uint64 *)&buffer_1[16]);
    value_6 = __CFADD__(*((uint64 *)&wide_16 + 1), value_46);
    value_50 = *((uint64 *)&wide_16 + 1) + value_46;
    value_52 = value_6;
    value_6 = __CFADD__(value_6, value_49);
    value_51 = value_52 + value_49;
    value_53 = value_6;
    value_6 = value_51 < *((uint64 *)&wide_16 + 1) << 32;
    value_54 = value_51 - (*((uint64 *)&wide_16 + 1) << 32);
    wide_17 = JOIN128(0xFFFFFFFFLL * *((uint64 *)&wide_16 + 1) + (int64)wide_16, -(int64)((value_53 - value_6) & 1)) +
              JOIN128(-(int64)((value_53 - value_6) & 1), value_48 + (*(uint64 *)buffer_1 >> 63) + 2LL * *(uint64 *)&buffer_1[8]);
    p256_montymul(pointer_4, &wide_43, (uint64 *)&wide_43);
    *((uint64 *)&wide_18 + 1) = (*pointer_4 - (uint128)value_50) >> 64;
    wide_19 = pointer_4[1] - (uint128)value_54;
    *(uint64 *)&wide_18 = wide_19;
    value_55 = (JOIN128(*((uint64 *)&wide_19 + 1), *((uint64 *)&wide_18 + 1)) + wide_18) >> 64;
    value_56 = value_55 + pointer_4[2] - wide_17;
    wide_20 = (int64)((value_55 + pointer_4[2] - (uint128)(uint64)wide_17) >> 64) + pointer_4[3] - (uint128) * ((uint64 *)&wide_17 + 1);
    value_57 = (*pointer_4 - value_50 - (uint128)(BYTE8(wide_20) & 1)) >> 64;
    value_58 = (*((uint64 *)&wide_20 + 1) << 32) & 0x100000000LL;
    wide_21 = JOIN128(value_56, value_58) + JOIN128(value_57, value_57) + (uint64)(*((uint64 *)&wide_18 + 1) + wide_19);
    value_6 = (BYTE8(wide_20) & 1) + (uint64)wide_20 < value_58;
    value_59 = (BYTE8(wide_20) & 1) + (uint64)wide_20 - value_58;
    value_60 = (__CFADD__(__CFADD__(value_56, *((uint64 *)&wide_21 + 1)), value_59) + __CFADD__(BYTE8(wide_20) & 1, wide_20) - value_6) & 1;
    *((uint64 *)&wide_18 + 1) = value_60 + __CFADD__(value_56, *((uint64 *)&wide_21 + 1)) + value_59;
    wide_22 =
        *pointer_4 - value_50 - (BYTE8(wide_20) & 1) -
        (uint128)((__CFADD__(__CFADD__(value_56, *((uint64 *)&wide_21 + 1)), value_59) + __CFADD__(BYTE8(wide_20) & 1, wide_20) - value_6) &
                  1);
    value_60 <<= 32;
    wide_23 =
        JOIN128(*((uint64 *)&wide_21 + 1), value_60) + JOIN128(*((uint64 *)&wide_22 + 1), *((uint64 *)&wide_22 + 1)) + (uint64)wide_21;
    wide_24 = JOIN128(((uint64)wide_22 - (uint128)value_50) >> 64, ((uint64)wide_22 - (uint128)value_50) >> 64) + (uint64)wide_23 -
              (uint128)value_54;
    value_61 = *((uint64 *)&wide_24 + 1) + *((uint64 *)&wide_23 + 1) - wide_17;
    wide_25 = (int64)((*((int64 *)&wide_24 + 1) + *((uint64 *)&wide_23 + 1) - (uint128)(uint64)wide_17) >> 64) +
              __CFADD__(*((uint64 *)&wide_21 + 1), *((uint64 *)&wide_23 + 1)) + *((uint64 *)&wide_18 + 1) - value_60 -
              (uint128) * ((uint64 *)&wide_17 + 1);
    value_62 = ((uint64)wide_22 - value_50 - (uint128)(BYTE8(wide_25) & 1)) >> 64;
    value_63 = (*((uint64 *)&wide_25 + 1) << 32) & 0x100000000LL;
    wide_26 = JOIN128(value_61, value_63) + JOIN128(value_62, value_62) + (uint64)wide_24;
    value_6 = (BYTE8(wide_25) & 1) + (uint64)wide_25 < value_63;
    value_64 = (BYTE8(wide_25) & 1) + (uint64)wide_25 - value_63;
    value_65 = (__CFADD__(__CFADD__(value_61, *((uint64 *)&wide_26 + 1)), value_64) + __CFADD__(BYTE8(wide_25) & 1, wide_25) - value_6) & 1;
    *((uint64 *)&wide_18 + 1) = value_65 + __CFADD__(value_61, *((uint64 *)&wide_26 + 1)) + value_64;
    wide_27 =
        (uint64)wide_22 - value_50 - (BYTE8(wide_25) & 1) -
        (uint128)((__CFADD__(__CFADD__(value_61, *((uint64 *)&wide_26 + 1)), value_64) + __CFADD__(BYTE8(wide_25) & 1, wide_25) - value_6) &
                  1);
    value_65 <<= 32;
    wide_28 =
        JOIN128(*((uint64 *)&wide_26 + 1), value_65) + JOIN128(*((uint64 *)&wide_27 + 1), *((uint64 *)&wide_27 + 1)) + (uint64)wide_26;
    *((uint64 *)&wide_18 + 1) = __CFADD__(*((uint64 *)&wide_26 + 1), *((uint64 *)&wide_28 + 1)) + *((uint64 *)&wide_18 + 1) - value_65;
    wide_29 = JOIN128((value_50 - (uint128)(uint64)wide_27) >> 64, (value_50 - (uint128)(uint64)wide_27) >> 64) + value_54 -
              (uint128)(uint64)wide_28;
    value_66 = *((uint64 *)&wide_29 + 1) + wide_17 - *((uint64 *)&wide_28 + 1);
    wide_30 = (int64)((*((int64 *)&wide_29 + 1) + (uint64)wide_17 - (uint128) * ((uint64 *)&wide_28 + 1)) >> 64) +
              *((uint64 *)&wide_17 + 1) - (uint128) * ((uint64 *)&wide_18 + 1);
    *((uint64 *)&wide_14 + 1) = (value_50 - (uint64)wide_27 - (uint128)(BYTE8(wide_30) & 1)) >> 64;
    value_92 = value_50 - wide_27 - (BYTE8(wide_30) & 1);
    value_67 = (*((uint64 *)&wide_30 + 1) << 32) & 0x100000000LL;
    wide_31 = JOIN128(value_66, value_67) + JOIN128(*((uint64 *)&wide_14 + 1), *((uint64 *)&wide_14 + 1)) + (uint64)wide_29;
    value_68 = (BYTE8(wide_30) & 1) + (uint64)wide_30 - value_67;
    value_69 = (__CFADD__(__CFADD__(value_66, *((uint64 *)&wide_31 + 1)), value_68) + __CFADD__(BYTE8(wide_30) & 1, wide_30) -
                ((BYTE8(wide_30) & 1) + (uint64)wide_30 < value_67)) &
               1;
    value_6 = __CFADD__(value_66, *((uint64 *)&wide_31 + 1));
    pointer_2 = pointer_4;
    value_70 = value_69 + value_6 + value_68;
    *pointer_4 = wide_27;
    AT(uint128, pointer_2, 1) = wide_28;
    pointer_2[3] = *((uint64 *)&wide_18 + 1);
    p256_montymul(&value_86, pointer_6, pointer_5);
    value_71 = (value_89 >> 63) + 2 * value_86;
    pointer_5 = (uint64 *)(2 * value_89);
    value_72 = value_89 >> 63 << 32;
    *(uint64 *)&wide_14 = ((value_86 >> 63) + 2 * value_87 - (uint128)value_72) >> 64;
    value_73 = (value_86 >> 63) + 2 * value_87 - value_72;
    wide_32 = JOIN128(wide_14, wide_14) + (value_87 >> 63) + 2 * value_88;
    wide_33 = *((int64 *)&wide_32 + 1) + value_72 + 2 * value_89 + (value_88 >> 63) - (uint128)(value_89 >> 63);
    value_6 = __CFADD__(__CFADD__(*((uint64 *)&wide_33 + 1), value_71), value_73);
    value_74 = __CFADD__(*((uint64 *)&wide_33 + 1), value_71) + value_73;
    pointer_2[8] = *((uint64 *)&wide_33 + 1) + value_71;
    pointer_2[9] = value_74 - (*((uint64 *)&wide_33 + 1) << 32);
    pointer_3 = pointer_6;
    *(uint64 *)&wide_14 = value_92;
    *((uint128 *)pointer_2 + 5) = JOIN128(-(int64)((value_6 - (value_74 < *((uint64 *)&wide_33 + 1) << 32)) & 1),
                                          -(int64)((value_6 - (value_74 < *((uint64 *)&wide_33 + 1) << 32)) & 1)) +
                                  JOIN128(0xFFFFFFFFLL * *((uint64 *)&wide_33 + 1) + (int64)wide_33, wide_32);
    value_75 = ((uint64)wide_14 - (uint128)value_69) >> 64;
    *(uint64 *)&wide_14 = wide_14 - value_69;
    value_69 <<= 32;
    value_91 = wide_14;
    *(uint128 *)buffer_1 = JOIN128(*((uint64 *)&wide_31 + 1), value_69) + JOIN128(value_75, value_75) + (uint64)wide_31;
    *(uint64 *)&buffer_1[16] = __CFADD__(*((uint64 *)&wide_31 + 1), *(uint64 *)&buffer_1[8]) + value_70 - value_69;
    p256_montymul(pointer_3, &wide_43, &value_91);
    p256_montymul(&value_86, &wide_41, (uint64 *)&wide_41);
    value_76 = (value_89 >> 63) + 2 * value_86;
    *((uint64 *)&wide_14 + 1) = ((value_86 >> 63) + 2 * value_87 - (uint128)(value_89 >> 63 << 32)) >> 64;
    value_77 = (value_86 >> 63) + 2 * value_87 - (value_89 >> 63 << 32);
    wide_34 = (int64)((JOIN128(*((uint64 *)&wide_14 + 1), *((uint64 *)&wide_14 + 1)) + (value_87 >> 63) + 2 * value_88) >> 64) +
              2 * value_89 + (value_88 >> 63) - (uint128)(value_89 >> 63) + (value_89 >> 63 << 32);
    value_6 = __CFADD__(__CFADD__(*((uint64 *)&wide_34 + 1), value_76), value_77);
    value_78 = __CFADD__(*((uint64 *)&wide_34 + 1), value_76) + value_77;
    value_79 = value_6;
    value_6 = value_78 < *((uint64 *)&wide_34 + 1) << 32;
    wide_35 =
        JOIN128(-(int64)((value_79 - value_6) & 1), -(int64)((value_79 - value_6) & 1)) +
        JOIN128((int64)wide_34 + 0xFFFFFFFFLL * *((uint64 *)&wide_34 + 1), *((uint64 *)&wide_14 + 1) + (value_87 >> 63) + 2 * value_88);
    wide_36 = pointer_2[4] - (uint128)(uint64)(*((uint64 *)&wide_34 + 1) + value_76);
    wide_37 = JOIN128(*((uint64 *)&wide_36 + 1), *((uint64 *)&wide_36 + 1)) + pointer_2[5] -
              (uint128)(value_78 - (*((uint64 *)&wide_34 + 1) << 32));
    value_80 = (*((int64 *)&wide_37 + 1) + pointer_2[6] -
                (uint128)(*((uint64 *)&wide_14 + 1) + (value_87 >> 63) + 2 * value_88 - ((value_79 - value_6) & 1))) >>
               64;
    *((uint64 *)&wide_14 + 1) = *((uint64 *)&wide_37 + 1) + pointer_2[6] -
                                (*((uint64 *)&wide_14 + 1) + (value_87 >> 63) + 2 * value_88 - ((value_79 - value_6) & 1));
    wide_38 = value_80 + pointer_2[7] - (uint128) * ((uint64 *)&wide_35 + 1);
    value_81 = ((uint64)wide_36 - (uint128)(BYTE8(wide_38) & 1)) >> 64;
    *(uint64 *)&wide_14 = wide_36 - (BYTE8(wide_38) & 1);
    value_82 = value_90 & (*((uint64 *)&wide_38 + 1) << 32);
    wide_39 = JOIN128(*((uint64 *)&wide_14 + 1), value_82) + JOIN128(value_81, value_81) + (uint64)wide_37;
    value_83 = (BYTE8(wide_38) & 1) + (uint64)wide_38 - value_82;
    value_84 = (__CFADD__(__CFADD__(*((uint64 *)&wide_14 + 1), *((uint64 *)&wide_39 + 1)), value_83) +
                __CFADD__(BYTE8(wide_38) & 1, wide_38) - ((BYTE8(wide_38) & 1) + (uint64)wide_38 < value_82)) &
               1;
    value_85 = value_84 + __CFADD__(*((uint64 *)&wide_14 + 1), *((uint64 *)&wide_39 + 1)) + value_83;
    pointer_2[4] = wide_14 - value_84;
    *(uint64 *)&wide_14 = -(int64)((uint64)wide_14 < value_84);
    value_84 <<= 32;
    wide_40 = JOIN128(*((uint64 *)&wide_39 + 1), value_84) + JOIN128(wide_14, wide_14) + (uint64)wide_39;
    result = value_84 + wide_14 + wide_39;
    AT(uint128, pointer_2, 5) = wide_40;
    pointer_2[7] = __CFADD__(*((uint64 *)&wide_39 + 1), *((uint64 *)&wide_40 + 1)) + value_85 - value_84;
    return result;
}
#endif

// Adds two P-256 points.
int64 p256_point_add(uint64 *pointer_1, int64 arg_1) {
    uint128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_11, wide_12, wide_13, wide_14, wide_15;
    uint128 wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_26, wide_27, wide_28, wide_29, wide_30;
    uint128 wide_31;
    int64 value_1, value_10, value_11, value_12, value_13, value_14, value_15, value_16, value_18, value_28, value_30, value_31, value_41,
        value_44;
    int64 value_47, value_52, value_53, value_56, value_61, value_62, value_69, value_71, value_72, value_77, value_80, value_81, value_90,
        value_92;
    int64 value_93, value_94, value_95, value_96;
    uint64 value_2, value_3, value_5, value_6, value_7, value_8, value_9, value_17, value_19, value_20, value_21, value_22, value_23,
        value_24;
    uint64 value_25, value_26, value_27, value_29, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40,
        value_42;
    uint64 value_43, value_45, value_46, value_48, value_49, value_50, value_51, value_54, value_55, value_57, value_58, value_59, value_60,
        value_63;
    uint64 value_64, value_65, value_66, value_67, value_68, value_70, value_73, value_74, value_75, value_78, value_79, value_82, value_83,
        value_84;
    uint64 value_85, value_86, value_87, value_88, value_89, value_91;
    bool value_4;
    int128 wide_10, wide_25;
    int64 value_76;
    uint64 *pointer_2;
    uint64 *pointer_3;
    uint8 buffer_1[32];
    uint64 buffer_2[4];
    uint64 buffer_3[2];
    uint64 *pointer_4;
    uint64 *pointer_5;
    uint64 *pointer_6;

    pointer_6 = pointer_1;
    value_80 = arg_1 + 64;
    p256_montymul(buffer_2, value_80, value_80);
    p256_montymul(&value_84, pointer_1, buffer_2);
    p256_montymul(&value_90, arg_1 + 64, buffer_2);
    pointer_5 = pointer_1 + 4;
    p256_montymul(buffer_2, pointer_1 + 4, &value_90);
    pointer_4 = pointer_1 + 8;
    p256_montymul(&value_90, pointer_4, pointer_4);
    p256_montymul(&value_88, arg_1, &value_90);
    p256_montymul(buffer_3, pointer_1 + 8, &value_90);
    p256_montymul(&value_90, arg_1 + 32, buffer_3);
    wide_1 = JOIN128(((uint64)value_90 - (uint128)buffer_2[0]) >> 64, ((uint64)value_90 - (uint128)buffer_2[0]) >> 64) + value_91 -
             (uint128)buffer_2[1];
    wide_2 = *((int64 *)&wide_1 + 1) + (uint64)value_92 - (uint128)buffer_2[2];
    wide_3 = (uint64)value_93 - (uint128)buffer_2[3];
    value_1 = (BYTE8(wide_3) + __CFADD__(*((uint64 *)&wide_2 + 1), wide_3) + (uint8)(*((int64 *)&wide_2 + 1) >> 63)) & 1;
    value_2 = ((uint64)(value_90 - buffer_2[0]) -
               (uint128)((BYTE8(wide_3) + __CFADD__(*((uint64 *)&wide_2 + 1), wide_3) + (uint8)(*((int64 *)&wide_2 + 1) >> 63)) & 1)) >>
              64;
    wide_4 = JOIN128(wide_2, value_1 << 32) + JOIN128(value_2, value_2) + (uint64)wide_1;
    value_3 = value_1 + *((uint64 *)&wide_2 + 1) + wide_3;
    value_4 = value_3 < value_1 << 32;
    value_5 = value_3 - (value_1 << 32);
    value_6 = (__CFADD__(__CFADD__(wide_2, *((uint64 *)&wide_4 + 1)), value_5) + __CFADD__(value_1, *((uint64 *)&wide_2 + 1) + wide_3) -
               value_4) &
              1;
    value_7 = value_6 + __CFADD__(wide_2, *((uint64 *)&wide_4 + 1)) + value_5;
    value_8 = ((uint64)(value_90 - buffer_2[0] - value_1) - (uint128)value_6) >> 64;
    value_9 = value_90 - buffer_2[0] - value_1 - value_6;
    value_6 <<= 32;
    wide_5 = JOIN128(*((uint64 *)&wide_4 + 1), value_6) + JOIN128(value_8, value_8) + (uint64)wide_4;
    value_10 = __CFADD__(*((uint64 *)&wide_4 + 1), *((uint64 *)&wide_5 + 1)) + value_7 - value_6;
    value_81 = wide_5 + __CFADD__(value_9, 1) - 0x100000000LL;
    value_11 = ((__CFADD__(__CFADD__(value_9, 1), 0xFFFFFFFF00000000LL) | (uint8)__CFADD__(wide_5, __CFADD__(value_9, 1) - 0x100000000LL)) -
                1LL) >>
               63;
    value_95 = *((uint64 *)&wide_5 + 1) + value_11;
    wide_6 = JOIN128((int64)((*((uint64 *)&wide_5 + 1) + JOIN128(value_11, value_11)) >> 64) >> 63,
                     (int64)((*((uint64 *)&wide_5 + 1) + JOIN128(value_11, value_11)) >> 64) >> 63) +
             (uint64)value_10;
    value_13 = wide_6 >> 64;
    value_12 = wide_6;
    value_14 = -(__CFADD__(value_12, 0xFFFFFFFFLL) + value_13);
    value_15 = __CFADD__(value_12, 0xFFFFFFFFLL) + value_13 - 1;
    value_96 = value_12 + 0xFFFFFFFFLL;
    wide_7 = JOIN128((value_88 - (uint128)value_84) >> 64, (value_88 - (uint128)value_84) >> 64) + value_89 - (uint128)value_85;
    value_16 = (*((int64 *)&wide_7 + 1) + (uint64)wide_31 - (uint128)value_86) >> 64;
    value_17 = *((uint64 *)&wide_7 + 1) + wide_31 - value_86;
    wide_8 = *((uint64 *)&wide_31 + 1) - (uint128)value_87;
    value_18 = (BYTE8(wide_8) + __CFADD__(value_16, wide_8) + (uint8)(value_16 >> 63)) & 1;
    value_19 = (value_88 - value_84 - (uint128)((BYTE8(wide_8) + __CFADD__(value_16, wide_8) + (uint8)(value_16 >> 63)) & 1)) >> 64;
    value_20 = value_88 - value_84 - value_18;
    wide_9 = JOIN128(value_17, value_18 << 32) + JOIN128(value_19, value_19) + (uint64)wide_7;
    value_21 = value_18 + value_16 + wide_8;
    LOW8(value_16) = __CFADD__(value_18, value_16 + wide_8);
    value_4 = value_21 < value_18 << 32;
    value_22 = value_21 - (value_18 << 32);
    value_23 = (__CFADD__(__CFADD__(value_17, *((uint64 *)&wide_9 + 1)), value_22) + (uint8)value_16 - value_4) & 1;
    value_24 = value_23 + __CFADD__(value_17, *((uint64 *)&wide_9 + 1)) + value_22;
    value_25 = (value_20 - (uint128)value_23) >> 64;
    value_26 = value_20 - value_23;
    value_23 <<= 32;
    value_88 = value_26;
    value_89 = value_25 + wide_9 + value_23;
    wide_31 = JOIN128(value_24 - value_23, *((uint64 *)&wide_9 + 1)) + ((JOIN128(value_25, value_25) + (uint64)wide_9 + value_23) >> 64);
    value_96 = value_10 & value_15 | value_14 & value_96;
    value_95 = value_15 & *((uint64 *)&wide_5 + 1) | value_14 & value_95;
    value_94 = value_15 & value_9 | value_14 & (value_9 + 1);
    value_90 = value_94;
    value_27 = value_15 & wide_5 | value_14 & value_81;
    value_91 = value_27;
    value_92 = value_95;
    value_93 = value_96;
    p256_montymul(buffer_1, &value_88, &value_88);
    p256_montymul(&value_82, &value_84, buffer_1);
    p256_montymul(buffer_3, buffer_1, &value_88);
    pointer_2 = pointer_6;
    p256_montymul(pointer_6, &value_90, &value_90);
    *((uint64 *)&wide_10 + 1) = (*pointer_2 - (uint128)buffer_3[0]) >> 64;
    wide_11 = pointer_2[1] - (uint128)buffer_3[1];
    *(uint64 *)&wide_10 = wide_11;
    value_28 = (JOIN128(*((uint64 *)&wide_11 + 1), *((uint64 *)&wide_10 + 1)) + wide_10) >> 64;
    value_30 = (value_28 + pointer_2[2] - (uint128)value_78) >> 64;
    value_29 = value_28 + pointer_2[2] - value_78;
    wide_12 = pointer_2[3] - (uint128)value_79;
    value_31 = (BYTE8(wide_12) + __CFADD__(value_30, wide_12) + (uint8)(value_30 >> 63)) & 1;
    value_33 = (*pointer_2 - buffer_3[0] - (uint128)((BYTE8(wide_12) + __CFADD__(value_30, wide_12) + (uint8)(value_30 >> 63)) & 1)) >> 64;
    value_32 = *pointer_2 - buffer_3[0] - value_31;
    wide_13 = JOIN128(value_29, value_31 << 32) + JOIN128(value_33, value_33) + (uint64)(*((uint64 *)&wide_10 + 1) + wide_11);
    *((uint64 *)&wide_10 + 1) = value_31 + value_30 + wide_12;
    LOW8(value_30) = __CFADD__(value_31, value_30 + wide_12);
    value_4 = *((uint64 *)&wide_10 + 1) < (uint64)(value_31 << 32);
    *((uint64 *)&wide_10 + 1) -= value_31 << 32;
    value_34 = wide_30;
    value_35 = (__CFADD__(__CFADD__(value_29, *((uint64 *)&wide_13 + 1)), *((uint64 *)&wide_10 + 1)) + (uint8)value_30 - value_4) & 1;
    value_4 = __CFADD__(value_29, *((uint64 *)&wide_13 + 1));
    value_36 = value_83;
    *((uint64 *)&wide_10 + 1) += value_35 + value_4;
    value_38 = (value_32 - (uint128)value_35) >> 64;
    value_37 = value_32 - value_35;
    value_35 <<= 32;
    wide_14 = JOIN128(*((uint64 *)&wide_13 + 1), value_35) + JOIN128(value_38, value_38) + (uint64)wide_13;
    value_39 = value_82;
    *((uint64 *)&wide_10 + 1) = __CFADD__(*((uint64 *)&wide_13 + 1), *((uint64 *)&wide_14 + 1)) + *((uint64 *)&wide_10 + 1) - value_35;
    value_40 = (value_37 - (uint128)value_82) >> 64;
    *(uint64 *)&wide_10 = value_40 + wide_14 - value_83;
    value_41 = ((int64)((JOIN128(value_40, value_40) + (uint64)wide_14 - (uint128)value_83) >> 64) + *((uint64 *)&wide_14 + 1) -
                (uint128)(uint64)wide_30) >>
               64;
    value_42 = ((JOIN128(value_40, value_40) + (uint64)wide_14 - (uint128)value_83) >> 64) + *((uint64 *)&wide_14 + 1) - wide_30;
    value_43 = *((uint64 *)&wide_30 + 1);
    wide_15 = *((uint64 *)&wide_10 + 1) - (uint128) * ((uint64 *)&wide_30 + 1);
    value_44 = (BYTE8(wide_15) + __CFADD__(value_41, wide_15) + (uint8)(value_41 >> 63)) & 1;
    value_46 = (value_37 - value_82 - (uint128)((BYTE8(wide_15) + __CFADD__(value_41, wide_15) + (uint8)(value_41 >> 63)) & 1)) >> 64;
    value_45 = value_37 - value_82 - value_44;
    wide_16 = JOIN128(value_42, value_44 << 32) + JOIN128(value_46, value_46) + (uint64)wide_10;
    *((uint64 *)&wide_10 + 1) = value_44 + value_41 + wide_15;
    LOW8(value_41) = __CFADD__(value_44, value_41 + wide_15);
    value_4 = *((uint64 *)&wide_10 + 1) < (uint64)(value_44 << 32);
    value_47 = *((uint64 *)&wide_10 + 1) - (value_44 << 32);
    value_48 = (__CFADD__(__CFADD__(value_42, *((uint64 *)&wide_16 + 1)), value_47) + (uint8)value_41 - value_4) & 1;
    *((uint64 *)&wide_10 + 1) = value_48 + __CFADD__(value_42, *((uint64 *)&wide_16 + 1)) + value_47;
    value_50 = (value_45 - (uint128)value_48) >> 64;
    value_49 = value_45 - value_48;
    value_48 <<= 32;
    wide_17 = JOIN128(*((uint64 *)&wide_16 + 1), value_48) + JOIN128(value_50, value_50) + (uint64)wide_16;
    wide_18 = JOIN128((value_49 - (uint128)value_82) >> 64, (value_49 - (uint128)value_82) >> 64) + (uint64)wide_17 - (uint128)value_83;
    value_52 = (*((int64 *)&wide_18 + 1) + *((uint64 *)&wide_17 + 1) - (uint128)(uint64)wide_30) >> 64;
    value_51 = *((uint64 *)&wide_18 + 1) + *((uint64 *)&wide_17 + 1) - wide_30;
    wide_19 = __CFADD__(*((uint64 *)&wide_16 + 1), *((uint64 *)&wide_17 + 1)) + *((uint64 *)&wide_10 + 1) - value_48 -
              (uint128) * ((uint64 *)&wide_30 + 1);
    value_53 = (BYTE8(wide_19) + __CFADD__(value_52, wide_19) + (uint8)(value_52 >> 63)) & 1;
    value_55 = (value_49 - value_82 - (uint128)((BYTE8(wide_19) + __CFADD__(value_52, wide_19) + (uint8)(value_52 >> 63)) & 1)) >> 64;
    value_54 = value_49 - value_82 - value_53;
    wide_20 = JOIN128(value_51, value_53 << 32) + JOIN128(value_55, value_55) + (uint64)wide_18;
    value_4 = __CFADD__(value_53, value_52 + wide_19);
    *((uint64 *)&wide_10 + 1) = value_53 + value_52 + wide_19;
    value_56 = *((uint64 *)&wide_10 + 1) - (value_53 << 32);
    value_57 = (__CFADD__(__CFADD__(value_51, *((uint64 *)&wide_20 + 1)), value_56) + value_4 -
                (*((uint64 *)&wide_10 + 1) < (uint64)(value_53 << 32))) &
               1;
    *((uint64 *)&wide_10 + 1) = value_57 + __CFADD__(value_51, *((uint64 *)&wide_20 + 1)) + value_56;
    value_59 = (value_54 - (uint128)value_57) >> 64;
    value_58 = value_54 - value_57;
    value_57 <<= 32;
    *pointer_2 = value_58;
    wide_21 = JOIN128(*((uint64 *)&wide_20 + 1), value_57) + JOIN128(value_59, value_59) + (uint64)wide_20;
    AT(uint128, pointer_2, 1) = wide_21;
    *((uint64 *)&wide_10 + 1) = __CFADD__(*((uint64 *)&wide_20 + 1), *((uint64 *)&wide_21 + 1)) + *((uint64 *)&wide_10 + 1) - value_57;
    pointer_2[3] = *((uint64 *)&wide_10 + 1);
    wide_22 = JOIN128((value_39 - (uint128)value_58) >> 64, (value_39 - (uint128)value_58) >> 64) + value_36 - (uint128)(uint64)wide_21;
    value_61 = (*((int64 *)&wide_22 + 1) + value_34 - (uint128) * ((uint64 *)&wide_21 + 1)) >> 64;
    value_60 = *((uint64 *)&wide_22 + 1) + value_34 - *((uint64 *)&wide_21 + 1);
    wide_23 = value_43 - (uint128) * ((uint64 *)&wide_10 + 1);
    value_62 = (BYTE8(wide_23) + __CFADD__(value_61, wide_23) + (uint8)(value_61 >> 63)) & 1;
    value_63 = (value_39 - value_58 - (uint128)((BYTE8(wide_23) + __CFADD__(value_61, wide_23) + (uint8)(value_61 >> 63)) & 1)) >> 64;
    wide_24 = JOIN128(value_60, value_62 << 32) + JOIN128(value_63, value_63) + (uint64)wide_22;
    value_64 = value_62 + value_61 + wide_23;
    value_4 = value_64 < value_62 << 32;
    value_65 = value_64 - (value_62 << 32);
    value_66 =
        (__CFADD__(__CFADD__(value_60, *((uint64 *)&wide_24 + 1)), value_65) + __CFADD__(value_62, value_61 + wide_23) - value_4) & 1;
    value_67 = value_66 + __CFADD__(value_60, *((uint64 *)&wide_24 + 1)) + value_65;
    *(uint64 *)&wide_10 = (value_39 - value_58 - value_62 - (uint128)value_66) >> 64;
    value_68 = value_39 - value_58 - value_62 - value_66;
    value_66 <<= 32;
    value_82 = value_68;
    value_83 = wide_10 + wide_24 + value_66;
    wide_30 = JOIN128(value_67 - value_66, *((uint64 *)&wide_24 + 1)) + ((JOIN128(wide_10, wide_10) + (uint64)wide_24 + value_66) >> 64);
    p256_montymul(pointer_5, &value_90, &value_82);
    p256_montymul(&value_84, buffer_3, buffer_2);
    pointer_3 = pointer_4;
    *((uint64 *)&wide_25 + 1) = (pointer_2[4] - (uint128)value_84) >> 64;
    wide_26 = pointer_2[5] - (uint128)value_85;
    *(uint64 *)&wide_25 = wide_26;
    value_69 = (JOIN128(*((uint64 *)&wide_26 + 1), *((uint64 *)&wide_25 + 1)) + wide_25) >> 64;
    value_71 = (value_69 + pointer_2[6] - (uint128)value_86) >> 64;
    value_70 = value_69 + pointer_2[6] - value_86;
    wide_27 = pointer_2[7] - (uint128)value_87;
    value_72 = (BYTE8(wide_27) + __CFADD__(value_71, wide_27) + (uint8)(value_71 >> 63)) & 1;
    value_74 = (pointer_2[4] - value_84 - (uint128)((BYTE8(wide_27) + __CFADD__(value_71, wide_27) + (uint8)(value_71 >> 63)) & 1)) >> 64;
    value_73 = pointer_2[4] - value_84 - value_72;
    wide_28 = JOIN128(value_70, value_72 << 32) + JOIN128(value_74, value_74) + (uint64)(*((uint64 *)&wide_25 + 1) + wide_26);
    *((uint64 *)&wide_25 + 1) = value_72 + value_71 + wide_27;
    value_4 = *((uint64 *)&wide_25 + 1) < (uint64)(value_72 << 32);
    *((uint64 *)&wide_25 + 1) -= value_72 << 32;
    value_75 = (__CFADD__(__CFADD__(value_70, *((uint64 *)&wide_28 + 1)), *((uint64 *)&wide_25 + 1)) +
                __CFADD__(value_72, value_71 + wide_27) - value_4) &
               1;
    *((uint64 *)&wide_25 + 1) += value_75 + __CFADD__(value_70, *((uint64 *)&wide_28 + 1));
    value_76 = ((uint32)value_94 | (uint32)value_27 | (uint32)value_95 | (uint32)value_96 |
                ((value_94 | value_27 | value_95 | value_96) >> 32)) != 0;
    pointer_2[4] = value_73 - value_75;
    value_77 = -(int64)(value_73 < value_75);
    value_75 <<= 32;
    wide_29 = JOIN128(*((uint64 *)&wide_28 + 1), value_75) + JOIN128(value_77, value_77) + (uint64)wide_28;
    AT(uint128, pointer_2, 5) = wide_29;
    pointer_2[7] = __CFADD__(*((uint64 *)&wide_28 + 1), *((uint64 *)&wide_29 + 1)) + *((uint64 *)&wide_25 + 1) - value_75;
    p256_montymul(&value_84, pointer_3, value_80);
    p256_montymul(pointer_3, &value_84, &value_88);
    return value_76;
}

extern _UNKNOWN __SET_PAIR__;

// Table based multiplication of the generator. Careful: this C does not know where the original gets r15, xmm4_8
// from; the ELF uses the exact code.
uint128 *p256_point_mulgen(uint128 *pointer_1, int64 arg_1, uint8 *pointer_2, int64 arg_2) {
    int64 value_1, value_2, value_5, value_7, value_9, value_12, value_13, value_14, value_22, value_24, value_25, value_26, value_28,
        value_29;
    int64 value_37, value_41, value_53, value_54, value_65, value_66, value_67, value_90, value_94, value_95, value_96, value_97, value_100,
        value_101;
    int64 value_102, value_103, value_104;
    int value_3, value_4, value_6, value_8, value_91, value_92, value_93;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_22, wide_23, wide_26, wide_27, wide_29, wide_30, wide_31, wide_32, wide_33, wide_34, wide_35;
    int128 wide_36, wide_37, wide_38, wide_39, wide_40, wide_41, wide_42, wide_43, wide_44, wide_45, wide_46, wide_47;
    double amount_1, amount_2, amount_3, amount_4, amount_5, amount_6, amount_7, amount_8, amount_9, amount_10, amount_11, amount_12;
    uint64 value_10, value_11, value_15, value_16, value_17, value_18, value_19, value_21, value_23, value_27, value_30, value_31, value_32,
        value_33;
    uint64 value_34, value_35, value_36, value_38, value_39, value_40, value_42, value_43, value_44, value_45, value_46, value_47, value_48,
        value_49;
    uint64 value_50, value_51, value_52, value_55, value_56, value_57, value_58, value_59, value_60, value_61, value_62, value_63, value_64,
        value_68;
    uint64 value_69, value_70, value_71, value_72, value_73, value_74, value_75, value_76, value_77, value_78, value_79, value_80, value_81,
        value_82;
    uint64 value_83, value_84, value_85, value_86, value_87, value_88, value_89, value_98, value_99, value_105, value_106, value_107,
        value_108;
    uint128 wide_18, wide_19, wide_20, wide_21, wide_24, wide_25, wide_28, wide_48;
    bool value_20;
    Vec128 vector_1;
    Vec256 vector_2, vector_3, vector_4;
    Vec256 vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12, vector_13, vector_14, vector_15;
    uint128 *result;
    uint128 *pointer_3;
    uint8 *pointer_4;
    uint8 buffer_1[104];

    // Never set in the original either: leftovers of the registers.
    value_11 = 0;
    value_12 = 0;
    amount_3 = 0;
    value_13 = 0;
    amount_4 = 0;
    value_14 = 0;
    amount_5 = 0;
    amount_6 = 0;
    amount_7 = 0;
    amount_8 = 0;
    amount_9 = 0;
    amount_10 = 0;
    amount_11 = 0;
    amount_12 = 0;
    pointer_3 = pointer_1;
    memset(&vector_11, 0, sizeof(vector_11));
    memset(&vector_10, 0, sizeof(vector_10));
    memset(&vector_9, 0, sizeof(vector_9));
    if (arg_2) {
        value_2 = arg_1;
        value_3 = 1;
        value_101 = arg_1;
        do {
            value_4 = *pointer_2;
            LOW8(value_1) = 1;
            value_100 = arg_2;
            pointer_4 = pointer_2;
            do {
                value_104 = value_1;
                value_93 = value_3;
                p256_point_double((uint64 *)&vector_9);
                p256_point_double((uint64 *)&vector_9);
                p256_point_double((uint64 *)&vector_9);
                p256_point_double((uint64 *)&vector_9);
                wide_1 = 0u;
                wide_2 = 0u;
                LOW32(value_5) = 1;
                wide_3 = 0u;
                wide_4 = 0u;
                value_92 = value_4;
                value_6 = (uint8)value_4 >> 4;
                value_7 = 32;
                do {
                    value_8 = value_5 ^ value_6;
                    value_5 = (uint32)(value_5 + 1);
                    value_9 = (value_8 - 1) >> 31;
                    *(uint64 *)&wide_7 = value_9 & *(uint64 *)(value_2 + value_7 - 32);
                    *((uint64 *)&wide_7 + 1) = value_9 & *(uint64 *)(value_2 + value_7 - 24);
                    *(uint64 *)&wide_8 = value_9 & *(uint64 *)(value_2 + value_7 - 32 + 16);
                    *((uint64 *)&wide_8 + 1) = value_9 & *(uint64 *)(value_2 + value_7 - 32 + 24);
                    wide_5 = wide_7;
                    wide_6 = wide_8;
                    *(uint64 *)&wide_11 = value_9 & AT(uint64, value_2, value_7);
                    *((uint64 *)&wide_11 + 1) = value_9 & *(uint64 *)(value_2 + value_7 + 8);
                    *(uint64 *)&wide_12 = value_9 & *(uint64 *)(value_2 + value_7 + 16);
                    *((uint64 *)&wide_12 + 1) = value_9 & *(uint64 *)(value_2 + value_7 + 24);
                    wide_9 = wide_11;
                    wide_10 = wide_12;
                    value_7 += 64;
                    *(uint64 *)&wide_13 = wide_1 | wide_7;
                    *((uint64 *)&wide_13 + 1) = *((uint64 *)&wide_1 + 1) | *((uint64 *)&wide_5 + 1);
                    *(uint64 *)&wide_14 = wide_2 | wide_8;
                    *((uint64 *)&wide_14 + 1) = *((uint64 *)&wide_2 + 1) | *((uint64 *)&wide_6 + 1);
                    wide_1 = wide_13;
                    wide_2 = wide_14;
                    *(uint64 *)&wide_15 = wide_3 | wide_11;
                    *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_3 + 1) | *((uint64 *)&wide_9 + 1);
                    *(uint64 *)&wide_16 = wide_4 | wide_12;
                    *((uint64 *)&wide_16 + 1) = *((uint64 *)&wide_4 + 1) | *((uint64 *)&wide_10 + 1);
                    wide_3 = wide_15;
                    wide_4 = wide_16;
                } while (value_7 != 992);
                amount_1 = *(double *)vector_9.m256_f32;
                ((long (*)())__SET_PAIR__)(value_11, *(uint64 *)&amount_2, *(uint128 *)vector_10.m256_f32);
                value_10 = *(uint64 *)vector_10.m256_f32;
                value_91 = value_6;
                *(uint128 *)vector_14.m256_f32 = wide_13;
                *(uint128 *)&vector_14.m256_f32[4] = wide_14;
                *(uint128 *)vector_15.m256_f32 = wide_15;
                *(uint128 *)&vector_15.m256_f32[4] = wide_16;
                *(uint128 *)vector_12.m256_f32 = wide_13;
                *(uint128 *)&vector_12.m256_f32[4] = wide_14;
                *(uint128 *)vector_13.m256_f32 = wide_15;
                *(uint128 *)&vector_13.m256_f32[4] = wide_16;
                wide_45 = *(uint128 *)&vector_10.m256_f32[4];
                vector_6 = vector_9;
                vector_7 = vector_10;
                vector_8 = vector_11;
                vector_5 = vector_9;
                ((uint64 (*)())p256_montymul)(&value_94, &vector_8, &vector_8, value_5, *(double *)vector_9.m256_f32,
                                              *(double *)vector_10.m256_f32, *(double *)&wide_13, *(double *)&wide_15,
                                              *(double *)vector_11.m256_f32);
                ((uint64 (*)())p256_montymul)(&value_98, &vector_14, &value_94, value_12, amount_1, amount_2, *(double *)&wide_13,
                                              *(double *)&wide_15, amount_3);
                ((uint64 (*)())p256_montymul)(&value_105, &vector_8, &value_94, value_13, amount_1, amount_2, *(double *)&wide_13,
                                              *(double *)&wide_15, amount_4);
                ((uint64 (*)())p256_montymul)(&value_94, &vector_15, &value_105, value_14, amount_1, amount_2, *(double *)&wide_13,
                                              *(double *)&wide_15, amount_5);
                ((long (*)())__SET_PAIR__)(wide_17, wide_17, (uint64)value_94 - (uint128)value_10);
                *((uint64 *)&wide_17 + 1) = ((uint64)value_95 - (uint128)value_11) >> 64;
                wide_18 = (int64)((wide_17 + JOIN128(value_94 - value_10, value_95 - value_11)) >> 64) + (uint64)value_96 -
                          (uint128)(uint64)wide_45;
                wide_19 = *((int64 *)&wide_18 + 1) + (uint64)value_97 - (uint128) * ((uint64 *)&wide_45 + 1);
                value_15 = (value_94 - value_10 - (uint128)(BYTE8(wide_19) & 1)) >> 64;
                value_16 = (*((uint64 *)&wide_19 + 1) << 32) & 0x100000000LL;
                value_18 = value_16 + value_15 + wide_17 + value_95 - value_11;
                value_17 = (JOIN128(wide_18, value_16) + JOIN128(value_15, value_15) + (uint64)wide_17 + value_95 - value_11) >> 64;
                value_19 = (BYTE8(wide_19) & 1) + (uint64)wide_19;
                value_20 = value_19 < value_16;
                value_21 = value_19 - value_16;
                *(uint64 *)&wide_17 =
                    (__CFADD__(__CFADD__(wide_18, value_17), value_21) + __CFADD__(BYTE8(wide_19) & 1, wide_19) - value_20) & 1;
                value_22 = wide_17 + __CFADD__(wide_18, value_17) + value_21;
                value_24 = value_94 - value_10 - (BYTE8(wide_19) & 1) - wide_17;
                value_23 =
                    (value_94 - value_10 - (BYTE8(wide_19) & 1) -
                     (uint128)((__CFADD__(__CFADD__(wide_18, value_17), value_21) + __CFADD__(BYTE8(wide_19) & 1, wide_19) - value_20) &
                               1)) >>
                    64;
                *(uint64 *)&wide_17 = (uint64)wide_17 << 32;
                value_103 = value_24;
                wide_20 = JOIN128(value_17, wide_17) + JOIN128(value_23, value_23) + value_18;
                value_25 = __CFADD__(value_17, *((uint64 *)&wide_20 + 1)) + value_22 - wide_17;
                *(uint64 *)&wide_17 = ((__CFADD__(__CFADD__(value_103, 1), wide_20) |
                                        (uint8)__CFADD__(__CFADD__(value_103, 1) + (uint64)wide_20, 0xFFFFFFFF00000000LL)) -
                                       1LL) >>
                                      63;
                *((uint64 *)&wide_45 + 1) = *((uint64 *)&wide_20 + 1) + wide_17;
                value_26 = (int64)((*((uint64 *)&wide_20 + 1) + JOIN128(wide_17, wide_17)) >> 64) >> 63;
                value_27 = value_25 + value_26;
                *(uint64 *)&wide_17 = value_25 + value_26;
                value_28 = __CFADD__(value_25, value_26) + value_26;
                *(uint64 *)&wide_17 = -(__CFADD__(wide_17, 0xFFFFFFFFLL) + value_28);
                value_29 = ((JOIN128(value_28, value_27) + 0xFFFFFFFF) >> 64) - 1;
                value_102 = wide_17;
                *(uint64 *)&wide_17 = (value_98 - (uint128) * (uint64 *)vector_5.m256_f32) >> 64;
                value_30 = ((JOIN128(wide_17, wide_17) + value_99 - (uint128) * (uint64 *)&vector_5.m256_f32[2]) >> 64) + wide_46 -
                           *(uint64 *)&vector_5.m256_f32[4];
                wide_21 = (int64)(((int64)((JOIN128(wide_17, wide_17) + value_99 - (uint128) * (uint64 *)&vector_5.m256_f32[2]) >> 64) +
                                   (uint64)wide_46 - (uint128) * (uint64 *)&vector_5.m256_f32[4]) >>
                                  64) +
                          *((uint64 *)&wide_46 + 1) - (uint128) * (uint64 *)&vector_5.m256_f32[6];
                value_31 = (value_98 - *(uint64 *)vector_5.m256_f32 - (uint128)(BYTE8(wide_21) & 1)) >> 64;
                value_32 = (*((uint64 *)&wide_21 + 1) << 32) & 0x100000000LL;
                value_34 = value_32 + value_31 + wide_17 + value_99 - *(uint64 *)&vector_5.m256_f32[2];
                value_33 = (JOIN128(value_30, value_32) + JOIN128(value_31, value_31) + (uint64)wide_17 + value_99 -
                            *(uint64 *)&vector_5.m256_f32[2]) >>
                           64;
                value_35 = (BYTE8(wide_21) & 1) + (uint64)wide_21;
                value_20 = value_35 < value_32;
                value_36 = value_35 - value_32;
                *(uint64 *)&wide_17 =
                    (__CFADD__(__CFADD__(value_30, value_33), value_36) + __CFADD__(BYTE8(wide_21) & 1, wide_21) - value_20) & 1;
                value_37 = wide_17 + __CFADD__(value_30, value_33) + value_36;
                value_39 = value_98 - *(uint64 *)vector_5.m256_f32 - (BYTE8(wide_21) & 1) - wide_17;
                value_38 =
                    (value_98 - *(uint64 *)vector_5.m256_f32 - (BYTE8(wide_21) & 1) -
                     (uint128)((__CFADD__(__CFADD__(value_30, value_33), value_36) + __CFADD__(BYTE8(wide_21) & 1, wide_21) - value_20) &
                               1)) >>
                    64;
                *(uint64 *)&wide_17 = (uint64)wide_17 << 32;
                value_98 = value_39;
                value_40 = value_38 + value_34 + wide_17;
                *(uint64 *)&wide_22 = (JOIN128(value_38, value_38) + value_34 + (uint64)wide_17) >> 64;
                *((uint64 *)&wide_22 + 1) = value_37 - wide_17;
                value_99 = value_40;
                wide_46 = value_33 + wide_22;
                value_94 = value_29 & value_103 | value_102 & (value_103 + 1);
                value_95 = value_29 & wide_20 | value_102 & (__CFADD__(value_24, 1) + (uint64)wide_20 - 0x100000000LL);
                value_96 = value_29 & *((uint64 *)&wide_20 + 1) | value_102 & *((uint64 *)&wide_45 + 1);
                value_97 = value_25 & value_29 | value_102 & (value_27 + 0xFFFFFFFF);
                ((uint64 (*)())p256_montymul)(buffer_1, &value_98, &value_98, wide_46, amount_1, amount_2, *(double *)&wide_13,
                                              *(double *)&wide_15, amount_6);
                ((uint64 (*)())p256_montymul)(&wide_47, &vector_9, buffer_1, wide_22, amount_1, amount_2, *(double *)&wide_13,
                                              *(double *)&wide_15, amount_7);
                ((uint64 (*)())p256_montymul)(&value_105, buffer_1, &value_98, wide_22, amount_1, amount_2, *(double *)&wide_13,
                                              *(double *)&wide_15, amount_8);
                ((uint64 (*)())p256_montymul)(&vector_6, &value_94, &value_94, wide_22, amount_1, amount_2, *(double *)&wide_13,
                                              *(double *)&wide_15, amount_9);
                *((uint64 *)&wide_23 + 1) = (*(uint64 *)vector_6.m256_f32 - (uint128)value_105) >> 64;
                *(uint64 *)&wide_23 = *(uint64 *)&vector_6.m256_f32[2] - value_106;
                value_41 =
                    (JOIN128((*(uint64 *)&vector_6.m256_f32[2] - (uint128)value_106) >> 64, *((uint64 *)&wide_23 + 1)) + wide_23) >> 64;
                value_42 = value_41 + *(uint64 *)&vector_6.m256_f32[4] - value_107;
                wide_24 = (int64)((value_41 + *(uint64 *)&vector_6.m256_f32[4] - (uint128)value_107) >> 64) +
                          *(uint64 *)&vector_6.m256_f32[6] - (uint128)value_108;
                value_43 = (*(uint64 *)vector_6.m256_f32 - value_105 - (uint128)(BYTE8(wide_24) & 1)) >> 64;
                value_44 = (*((uint64 *)&wide_24 + 1) << 32) & 0x100000000LL;
                value_46 = value_44 + value_43 + *((uint64 *)&wide_23 + 1) + *(uint64 *)&vector_6.m256_f32[2] - value_106;
                value_45 = (JOIN128(value_42, value_44) + JOIN128(value_43, value_43) + *((uint64 *)&wide_23 + 1) +
                            *(uint64 *)&vector_6.m256_f32[2] - value_106) >>
                           64;
                *((uint64 *)&wide_23 + 1) = (BYTE8(wide_24) & 1) + (uint64)wide_24;
                value_20 = *((uint64 *)&wide_23 + 1) < value_44;
                *((uint64 *)&wide_23 + 1) -= value_44;
                value_47 = (__CFADD__(__CFADD__(value_42, value_45), *((uint64 *)&wide_23 + 1)) + __CFADD__(BYTE8(wide_24) & 1, wide_24) -
                            value_20) &
                           1;
                *((uint64 *)&wide_23 + 1) += value_47 + __CFADD__(value_42, value_45);
                value_48 = (*(uint64 *)vector_6.m256_f32 - value_105 - (BYTE8(wide_24) & 1) - (uint128)value_47) >> 64;
                *(uint64 *)&wide_22 = *(uint64 *)vector_6.m256_f32 - value_105 - (BYTE8(wide_24) & 1) - value_47;
                value_47 <<= 32;
                value_50 = value_47 + value_48 + value_46;
                value_49 = (JOIN128(value_45, value_47) + JOIN128(value_48, value_48) + value_46) >> 64;
                *((uint64 *)&wide_23 + 1) = __CFADD__(value_45, value_49) + *((uint64 *)&wide_23 + 1) - value_47;
                value_51 = ((uint64)wide_22 - (uint128)(uint64)wide_47) >> 64;
                *((uint64 *)&wide_22 + 1) =
                    ((int64)((JOIN128(value_51, value_51) + value_50 - (uint128) * ((uint64 *)&wide_47 + 1)) >> 64) + value_49 -
                     (uint128)(uint64)wide_48) >>
                    64;
                value_52 = ((JOIN128(value_51, value_51) + value_50 - (uint128) * ((uint64 *)&wide_47 + 1)) >> 64) + value_49 - wide_48;
                value_53 = (*((int64 *)&wide_22 + 1) + *((uint64 *)&wide_23 + 1) - (uint128) * ((uint64 *)&wide_48 + 1)) >> 64;
                *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_22 + 1) + *((uint64 *)&wide_23 + 1) - *((uint64 *)&wide_48 + 1);
                value_54 = value_53 & 1;
                value_55 = ((uint64)(wide_22 - wide_47) - (uint128)(value_53 & 1)) >> 64;
                *(uint64 *)&wide_22 = wide_22 - wide_47 - value_54;
                value_56 = (value_53 << 32) & 0x100000000LL;
                value_58 = value_56 + value_55 + value_51 + value_50 - *((uint64 *)&wide_47 + 1);
                value_57 =
                    (JOIN128(value_52, value_56) + JOIN128(value_55, value_55) + value_51 + value_50 - *((uint64 *)&wide_47 + 1)) >> 64;
                value_20 = __CFADD__(value_54, *((uint64 *)&wide_23 + 1));
                *((uint64 *)&wide_23 + 1) += value_54;
                BYTE8(wide_22) = value_20;
                value_20 = *((uint64 *)&wide_23 + 1) < value_56;
                value_59 = *((uint64 *)&wide_23 + 1) - value_56;
                *((uint64 *)&wide_22 + 1) = (__CFADD__(__CFADD__(value_52, value_57), value_59) + BYTE8(wide_22) - value_20) & 1;
                *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_22 + 1) + __CFADD__(value_52, value_57) + value_59;
                value_60 = ((uint64)wide_22 - (uint128) * ((uint64 *)&wide_22 + 1)) >> 64;
                *(uint64 *)&wide_22 = wide_22 - *((uint64 *)&wide_22 + 1);
                *((uint64 *)&wide_22 + 1) <<= 32;
                value_62 = *((uint64 *)&wide_22 + 1) + value_60 + value_58;
                value_61 = (JOIN128(value_57, *((uint64 *)&wide_22 + 1)) + JOIN128(value_60, value_60) + value_58) >> 64;
                *((uint64 *)&wide_23 + 1) = __CFADD__(value_57, value_61) + *((uint64 *)&wide_23 + 1) - *((uint64 *)&wide_22 + 1);
                value_63 = ((uint64)wide_22 - (uint128)(uint64)wide_47) >> 64;
                *(uint64 *)&wide_23 = value_63 + value_62 - *((uint64 *)&wide_47 + 1);
                value_65 = ((int64)((JOIN128(value_63, value_63) + value_62 - (uint128) * ((uint64 *)&wide_47 + 1)) >> 64) + value_61 -
                            (uint128)(uint64)wide_48) >>
                           64;
                value_64 = ((JOIN128(value_63, value_63) + value_62 - (uint128) * ((uint64 *)&wide_47 + 1)) >> 64) + value_61 - wide_48;
                value_66 = (value_65 + *((uint64 *)&wide_23 + 1) - (uint128) * ((uint64 *)&wide_48 + 1)) >> 64;
                *((uint64 *)&wide_23 + 1) = value_65 + *((uint64 *)&wide_23 + 1) - *((uint64 *)&wide_48 + 1);
                value_67 = value_66 & 1;
                value_68 = ((uint64)(wide_22 - wide_47) - (uint128)(value_66 & 1)) >> 64;
                *(uint64 *)&wide_22 = wide_22 - wide_47 - value_67;
                value_69 = (value_66 << 32) & 0x100000000LL;
                value_71 = value_69 + value_68 + wide_23;
                value_70 = (JOIN128(value_64, value_69) + JOIN128(value_68, value_68) + (uint64)wide_23) >> 64;
                value_20 = __CFADD__(value_67, *((uint64 *)&wide_23 + 1));
                *((uint64 *)&wide_23 + 1) += value_67;
                BYTE8(wide_22) = value_20;
                value_20 = *((uint64 *)&wide_23 + 1) < value_69;
                value_72 = *((uint64 *)&wide_23 + 1) - value_69;
                *((uint64 *)&wide_22 + 1) = (__CFADD__(__CFADD__(value_64, value_70), value_72) + BYTE8(wide_22) - value_20) & 1;
                *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_22 + 1) + __CFADD__(value_64, value_70) + value_72;
                value_73 = ((uint64)wide_22 - (uint128) * ((uint64 *)&wide_22 + 1)) >> 64;
                *(uint64 *)&wide_22 = wide_22 - *((uint64 *)&wide_22 + 1);
                *((uint64 *)&wide_22 + 1) <<= 32;
                *(uint64 *)vector_6.m256_f32 = wide_22;
                value_75 = *((uint64 *)&wide_22 + 1) + value_73 + value_71;
                value_74 = (JOIN128(value_70, *((uint64 *)&wide_22 + 1)) + JOIN128(value_73, value_73) + value_71) >> 64;
                *(uint128 *)&vector_6.m256_f32[2] = JOIN128(value_74, value_75);
                *((uint64 *)&wide_23 + 1) = __CFADD__(value_70, value_74) + *((uint64 *)&wide_23 + 1) - *((uint64 *)&wide_22 + 1);
                value_76 = ((uint64)wide_47 - (uint128)(uint64)wide_22) >> 64;
                *(uint64 *)&vector_6.m256_f32[6] = *((uint64 *)&wide_23 + 1);
                value_77 = value_76 + *((uint64 *)&wide_47 + 1) - value_75;
                value_78 = ((JOIN128(value_76, value_76) + *((uint64 *)&wide_47 + 1) - (uint128)value_75) >> 64) + wide_48 - value_74;
                wide_25 = (int64)(((int64)((JOIN128(value_76, value_76) + *((uint64 *)&wide_47 + 1) - (uint128)value_75) >> 64) +
                                   (uint64)wide_48 - (uint128)value_74) >>
                                  64) +
                          JOIN128(-(int64)(*((uint64 *)&wide_48 + 1) < *((uint64 *)&wide_23 + 1)),
                                  *((uint64 *)&wide_48 + 1) - *((uint64 *)&wide_23 + 1));
                value_79 = ((uint64)(wide_47 - wide_22) - (uint128)(BYTE8(wide_25) & 1)) >> 64;
                value_80 = (*((uint64 *)&wide_25 + 1) << 32) & 0x100000000LL;
                value_82 = value_80 + value_79 + value_77;
                value_81 = (JOIN128(value_78, value_80) + JOIN128(value_79, value_79) + value_77) >> 64;
                value_83 = (BYTE8(wide_25) & 1) + (uint64)wide_25;
                value_20 = value_83 < value_80;
                value_84 = value_83 - value_80;
                *((uint64 *)&wide_22 + 1) =
                    (__CFADD__(__CFADD__(value_78, value_81), value_84) + __CFADD__(BYTE8(wide_25) & 1, wide_25) - value_20) & 1;
                value_85 = *((uint64 *)&wide_22 + 1) + __CFADD__(value_78, value_81) + value_84;
                *(uint64 *)&wide_23 =
                    ((uint64)wide_47 - (uint64)wide_22 - (uint64)(BYTE8(wide_25) & 1) - (uint128) * ((uint64 *)&wide_22 + 1)) >> 64;
                *(uint64 *)&wide_26 = wide_47 - wide_22 - (BYTE8(wide_25) & 1) - *((uint64 *)&wide_22 + 1);
                *((uint64 *)&wide_22 + 1) <<= 32;
                *((uint64 *)&wide_26 + 1) = wide_23 + value_82 + *((uint64 *)&wide_22 + 1);
                wide_47 = wide_26;
                wide_48 = JOIN128(value_85 - *((uint64 *)&wide_22 + 1), value_81) +
                          ((JOIN128(wide_23, wide_23) + value_82 + *((uint64 *)&wide_22 + 1)) >> 64);
                ((uint64 (*)())p256_montymul)(&vector_7, &value_94, &wide_47, wide_22, amount_1, amount_2, *(double *)&wide_13,
                                              *(double *)&wide_15, amount_10);
                ((uint64 (*)())p256_montymul)(&vector_5, &value_105, &vector_10, wide_22, amount_1, amount_2, *(double *)&wide_13,
                                              *(double *)&wide_15, amount_11);
                *((uint64 *)&wide_27 + 1) = (*(uint64 *)vector_7.m256_f32 - (uint128) * (uint64 *)vector_5.m256_f32) >> 64;
                *(uint64 *)&wide_27 = *(uint64 *)&vector_7.m256_f32[2] - *(uint64 *)&vector_5.m256_f32[2];
                *(uint64 *)&wide_26 = (JOIN128((*(uint64 *)&vector_7.m256_f32[2] - (uint128) * (uint64 *)&vector_5.m256_f32[2]) >> 64,
                                               *((uint64 *)&wide_27 + 1)) +
                                       wide_27) >>
                                      64;
                *((uint64 *)&wide_26 + 1) = wide_26 + *(uint64 *)&vector_7.m256_f32[4] - *(uint64 *)&vector_5.m256_f32[4];
                wide_28 = (int64)(((int64)wide_26 + *(uint64 *)&vector_7.m256_f32[4] - (uint128) * (uint64 *)&vector_5.m256_f32[4]) >> 64) +
                          *(uint64 *)&vector_7.m256_f32[6] - (uint128) * (uint64 *)&vector_5.m256_f32[6];
                *(uint64 *)&wide_26 =
                    ((uint64)(*(uint64 *)vector_7.m256_f32 - *(uint64 *)vector_5.m256_f32) - (uint128)(BYTE8(wide_28) & 1)) >> 64;
                value_86 = (*((uint64 *)&wide_28 + 1) << 32) & 0x100000000LL;
                value_87 =
                    value_86 + wide_26 + *((uint64 *)&wide_27 + 1) + *(uint64 *)&vector_7.m256_f32[2] - *(uint64 *)&vector_5.m256_f32[2];
                *(uint64 *)&wide_26 =
                    (JOIN128(*((uint64 *)&wide_26 + 1), value_86) + JOIN128(wide_26, wide_26) +
                     (uint64)(*((uint64 *)&wide_27 + 1) + *(uint64 *)&vector_7.m256_f32[2] - *(uint64 *)&vector_5.m256_f32[2])) >>
                    64;
                *((uint64 *)&wide_27 + 1) = (BYTE8(wide_28) & 1) + (uint64)wide_28;
                value_20 = *((uint64 *)&wide_27 + 1) < value_86;
                *((uint64 *)&wide_27 + 1) -= value_86;
                value_88 = (__CFADD__(__CFADD__(*((uint64 *)&wide_26 + 1), wide_26), *((uint64 *)&wide_27 + 1)) +
                            __CFADD__(BYTE8(wide_28) & 1, wide_28) - value_20) &
                           1;
                *((uint64 *)&wide_27 + 1) += value_88 + __CFADD__(*((uint64 *)&wide_26 + 1), wide_26);
                DWORD2(wide_22) = value_91 != 0;
                *(uint64 *)&wide_22 =
                    (*(uint64 *)vector_7.m256_f32 - *(uint64 *)vector_5.m256_f32 - (uint64)(BYTE8(wide_28) & 1) - (uint128)value_88) >> 64;
                *(uint64 *)vector_7.m256_f32 =
                    *(uint64 *)vector_7.m256_f32 - *(uint64 *)vector_5.m256_f32 - (BYTE8(wide_28) & 1) - value_88;
                value_88 <<= 32;
                value_89 = value_88 + wide_22 + value_87;
                *(uint64 *)&wide_22 = (JOIN128(wide_26, value_88) + JOIN128(wide_22, wide_22) + value_87) >> 64;
                *(uint128 *)&vector_7.m256_f32[2] = JOIN128(wide_22, value_89);
                *(uint64 *)&vector_7.m256_f32[6] = __CFADD__(wide_26, wide_22) + *((uint64 *)&wide_27 + 1) - value_88;
                ((uint64 (*)())p256_montymul)(&vector_8, &vector_8, &value_98, wide_22, amount_1, amount_2, *(double *)&wide_13,
                                              *(double *)&wide_15, amount_12);
                value_90 = -(int64)(DWORD2(wide_22) & (uint32)value_93);
                vector_1.m128i_i64[0] = value_90;
                vector_1.m128i_i64[1] = value_90;
                *(uint64 *)&wide_31 = value_90 & *(uint64 *)vector_12.m256_f32;
                *((uint64 *)&wide_31 + 1) = value_90 & *(uint64 *)&vector_12.m256_f32[2];
                *(uint64 *)&wide_32 = value_90 & *(uint64 *)&vector_12.m256_f32[4];
                *((uint64 *)&wide_32 + 1) = value_90 & *(uint64 *)&vector_12.m256_f32[6];
                wide_29 = wide_31;
                wide_30 = wide_32;
                *(Vec128 *)vector_2.m256i_i8 = vector_1;
                *(Vec128 *)&vector_2.m256i_u64[2] = v_punpcklqdq(vector_1, (Vec128)(-(DWORD2(wide_22) & value_93) & 0xFFFFFFFE));
                *(uint128 *)vector_9.m256_f32 |= JOIN128(*((uint64 *)&wide_29 + 1), (uint64)value_90 & *(uint64 *)vector_12.m256_f32);
                *(uint128 *)&vector_9.m256_f32[4] |=
                    JOIN128(*((uint64 *)&wide_30 + 1), (uint64)value_90 & *(uint64 *)&vector_12.m256_f32[4]);
                *(uint64 *)&wide_35 = value_90 & *(uint64 *)vector_13.m256_f32;
                *((uint64 *)&wide_35 + 1) = value_90 & *(uint64 *)&vector_13.m256_f32[2];
                *(uint64 *)&wide_36 = value_90 & *(uint64 *)&vector_13.m256_f32[4];
                *((uint64 *)&wide_36 + 1) = value_90 & *(uint64 *)&vector_13.m256_f32[6];
                wide_33 = wide_35;
                wide_34 = wide_36;
                *(uint64 *)&wide_37 = value_90 & 1;
                *((uint64 *)&wide_37 + 1) = value_90 & 0xFFFFFFFF00000000LL;
                *(uint128 *)vector_3.m256i_i8 = wide_37;
                *(uint128 *)&vector_3.m256i_u64[2] = 0u;
                vector_4 = v256_pblendd(vector_3, vector_2, 240);
                *(uint128 *)vector_10.m256_f32 |= JOIN128(*((uint64 *)&wide_33 + 1), (uint64)value_90 & *(uint64 *)vector_13.m256_f32);
                *(uint128 *)&vector_10.m256_f32[4] |=
                    JOIN128(*((uint64 *)&wide_34 + 1), (uint64)value_90 & *(uint64 *)&vector_13.m256_f32[4]);
                *(uint64 *)&wide_38 = vector_4.m256i_i64[0] | *(uint64 *)vector_11.m256_f32;
                *((uint64 *)&wide_38 + 1) = vector_4.m256i_i64[1] | *(uint64 *)&vector_11.m256_f32[2];
                *(uint64 *)&wide_39 = vector_4.m256i_i64[2] | *(uint64 *)&vector_11.m256_f32[4];
                *((uint64 *)&wide_39 + 1) = vector_4.m256i_i64[3] | *(uint64 *)&vector_11.m256_f32[6];
                *(uint128 *)vector_11.m256_f32 = wide_38;
                *(uint128 *)&vector_11.m256_f32[4] = wide_39;
                br_ccopy(DWORD2(wide_22) & ~value_93, &vector_9, &vector_6, 0x60u);
                value_3 = value_93 & ~DWORD2(wide_22);
                value_2 = value_101;
                value_1 = 0;
                value_4 = 16 * value_92;
            } while ((value_104 & 1) != 0);
            pointer_2 = pointer_4 + 1;
            arg_2 = value_100 - 1;
        } while (value_100 != 1);
    }
    wide_41 = *(uint128 *)&vector_9.m256_f32[4];
    wide_40 = *(uint128 *)vector_9.m256_f32;
    wide_43 = *(uint128 *)&vector_10.m256_f32[4];
    wide_42 = *(uint128 *)vector_10.m256_f32;
    wide_44 = *(uint128 *)&vector_11.m256_f32[4];
    result = pointer_3;
    pointer_3[4] = *(uint128 *)vector_11.m256_f32;
    result[5] = wide_44;
    result[2] = wide_42;
    result[3] = wide_43;
    *result = wide_40;
    result[1] = wide_41;
    return result;
}

// Inverts a P-256 field element.
uint128 *p256_field_invert(uint128 *pointer_1, Vec256 *pointer_2) {
    int128 wide_1, wide_2, wide_3;
    int value_1, value_2;
    double amount_1;
    Vec256 vector_1, vector_2;
    Vec256 *pointer_3;
    uint128 *result;
    uint128 *pointer_4;

    wide_2 = *(uint128 *)&pointer_2->m256_f32[4];
    wide_1 = *(uint128 *)pointer_2->m256_f32;
    value_1 = 30;
    pointer_4 = pointer_1;
    *(uint128 *)vector_2.m256_f32 = wide_1;
    *(uint128 *)&vector_2.m256_f32[4] = wide_2;
    do {
        ((uint64 (*)())p256_montymul)(&vector_2, &vector_2, &vector_2, *(double *)&wide_1);
        ((uint64 (*)())p256_montymul)(&vector_2, &vector_2, pointer_2, *(double *)&wide_1);
        --value_1;
    } while (value_1);
    amount_1 = *(double *)vector_2.m256_f32;
    value_2 = 224;
    vector_1 = vector_2;
    do {
        ((uint64 (*)())p256_montymul)(&vector_1, &vector_1, &vector_1, amount_1);
        if (value_2 > 64) {
            pointer_3 = pointer_2;
            if (value_2 == 224)
                goto LABEL_5;
            pointer_3 = pointer_2;
            if (value_2 == 192)
                goto LABEL_5;
            if (value_2 == 65) {
            LABEL_4:
                pointer_3 = &vector_2;
            LABEL_5:
                ((uint64 (*)())p256_montymul)(&vector_1, &vector_1, pointer_3, amount_1);
            }
        } else {
            pointer_3 = pointer_2;
            switch (value_2) {
            case 0:
            case 2:
                goto LABEL_5;
            case 3:
            case 34:
                goto LABEL_4;
            default:
                break;
            }
        }
    } while (value_2-- != 0);
    wide_3 = *(uint128 *)&vector_1.m256_f32[4];
    result = pointer_4;
    *pointer_4 = *(uint128 *)vector_1.m256_f32;
    result[1] = wide_3;
    return result;
}

// Returns the Curve25519 base point.
Vec256 *c25519_generator(int64 arg_1, int64 arg_2) {
    Vec256 *result;

    result = &online_crypto_block_349d280;
    *(uint64 *)arg_2 = 32;
    return result;
}

// Returns the Curve25519 order.
void *c25519_order(int64 arg_1, int64 arg_2) {
    void *result;

    result = &online_crypto_data_349d2a0;
    *(uint64 *)arg_2 = 32;
    return result;
}

// Returns the X offset of a Curve25519 point.
int64 c25519_xoff(int64 arg_1, int64 arg_2) {
    int64 result;

    result = 0;
    *(uint64 *)arg_2 = 32;
    return result;
}

// Curve25519 scalar multiplication.
#ifdef TO_READ // Not accepted by the compiler yet; the ELF has it from exact/loader/online_crypto.s.
int64 c25519_mul(Vec256 *pointer_1, int64 arg_1, const void *pointer_2, uint64 arg_2) {
    int64 result, value_3, value_4, value_5, value_6, value_8, value_9, value_12, value_13, value_14, value_15, value_16, value_18,
        value_21;
    int64 value_34, value_36, value_43, value_45, value_47, value_57, value_67, value_68, value_70, value_82, value_84, value_86, value_87,
        value_89;
    int64 value_90, value_91, value_93, value_95, value_106, value_107, value_112, value_115, value_116, value_117, value_118, value_121,
        value_122, value_125;
    int64 value_126, value_127;
    int128 wide_1, wide_2, wide_3, wide_11, wide_12, wide_13, wide_14, wide_15, wide_16, wide_18, wide_19, wide_20, wide_21, wide_22;
    int128 wide_23, wide_24, wide_26, wide_27, wide_28, wide_29, wide_31, wide_32, wide_33;
    uint32 value_1, value_2, value_97, value_128;
    uint64 value_7, value_10, value_11, value_17, value_23, value_24, value_25, value_26, value_27, value_28, value_29, value_30, value_31,
        value_37;
    uint64 value_38, value_39, value_40, value_41, value_42, value_46, value_48, value_49, value_50, value_51, value_52, value_53, value_54,
        value_58;
    uint64 value_59, value_60, value_61, value_62, value_64, value_65, value_69, value_71, value_73, value_75, value_77, value_79, value_83,
        value_85;
    uint64 value_88, value_92, value_102, value_104, value_105, value_108, value_110, value_111, value_114, value_119, value_120, value_123,
        value_124;
    bool value_19;
    int64 value_20, value_22, value_44, value_72, value_74, value_76, value_78;
    uint128 wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_17, wide_25, wide_30;
    int64 value_32, value_33, value_55, value_56, value_66, value_80, value_81, value_94, value_100, value_103, value_109, value_113;
    int value_35, value_63, value_96, value_98, value_99;
    Vec256 vector_1, vector_3, vector_4;
    Vec256 vector_2, vector_5, vector_6, vector_7, vector_8, vector_9;
    double amount_1, amount_2;
    char value_101;
    uint8 s[31];
    uint64 buffer_1[4];
    uint128 buffer_2[2];
    Vec256 *pointer_3;

    result = 0;
    if (arg_1 == 32 && arg_2 < 0x21) {
        wide_1 = *(uint128 *)pointer_1->m256i_i8;
        wide_2 = *(uint128 *)&pointer_1->m256i_u64[2];
        pointer_3 = pointer_1;
        value_1 = 0;
        *(uint128 *)vector_5.m256_f32 = wide_1 & *(uint128 *)ymmword_AE87E0.m256_f32;
        *(uint128 *)&vector_5.m256_f32[4] = wide_2 & *(uint128 *)&ymmword_AE87E0.m256_f32[4];
        *(uint128 *)&vector_8.m256_f32[4] = 0u;
        *(uint128 *)vector_8.m256_f32 = 1u;
        memset(&vector_7, 0, sizeof(vector_7));
        *(uint64 *)vector_6.m256_f32 = 1;
        *(uint128 *)vector_9.m256_f32 = wide_1 & *(uint128 *)ymmword_AE87E0.m256_f32;
        *(uint128 *)&vector_9.m256_f32[4] = wide_2 & *(uint128 *)&ymmword_AE87E0.m256_f32[4];
        *(uint128 *)&vector_6.m256_f32[2] = *(uint128 *)&vector_8.m256_f32[2];
        *(uint64 *)&vector_6.m256_f32[6] = 0;
        memset(s, 0, 32 - arg_2);
        memcpy(&s[-arg_2 + 32], pointer_2, arg_2);
        value_101 &= 0xF8u;
        value_2 = 254;
        s[0] = s[0] & 0x3F | 0x40;
        do {
            value_128 = value_2;
            value_118 = ((uint8)s[-(value_2 >> 3) + 31] >> (value_2 & 7)) & 1;
            value_3 = -(int64)((uint32)value_118 ^ value_1);
            value_4 = value_3 & (*(uint64 *)vector_8.m256_f32 ^ *(uint64 *)vector_9.m256_f32);
            value_5 = value_4 ^ *(uint64 *)vector_8.m256_f32;
            *(uint64 *)&wide_33 = *(uint64 *)vector_9.m256_f32 ^ value_4;
            *(uint64 *)vector_8.m256_f32 = value_5;
            value_6 = value_3 & (*(uint64 *)&vector_8.m256_f32[2] ^ *(uint64 *)&vector_9.m256_f32[2]);
            value_7 = value_6 ^ *(uint64 *)&vector_8.m256_f32[2];
            *(uint64 *)&vector_8.m256_f32[2] = value_7;
            *((uint64 *)&wide_33 + 1) = *(uint64 *)&vector_9.m256_f32[2] ^ value_6;
            value_8 = value_3 & (*(uint64 *)&vector_8.m256_f32[4] ^ *(uint64 *)&vector_9.m256_f32[4]);
            value_123 = *(uint64 *)&vector_9.m256_f32[4] ^ value_8;
            value_124 = value_8 ^ *(uint64 *)&vector_8.m256_f32[4];
            value_9 = value_3 & (*(uint64 *)&vector_8.m256_f32[6] ^ *(uint64 *)&vector_9.m256_f32[6]);
            value_10 = value_9 ^ *(uint64 *)&vector_8.m256_f32[6];
            value_11 = *(uint64 *)&vector_9.m256_f32[6] ^ value_9;
            value_12 = value_3 & (*(uint64 *)vector_7.m256_f32 ^ *(uint64 *)vector_6.m256_f32);
            value_13 = value_12 ^ *(uint64 *)vector_7.m256_f32;
            *(uint64 *)&wide_32 = *(uint64 *)vector_6.m256_f32 ^ value_12;
            value_14 = value_3 & (*(uint64 *)&vector_7.m256_f32[2] ^ *(uint64 *)&vector_6.m256_f32[2]);
            value_127 = value_14 ^ *(uint64 *)&vector_7.m256_f32[2];
            *((uint64 *)&wide_32 + 1) = *(uint64 *)&vector_6.m256_f32[2] ^ value_14;
            value_15 = value_3 & (*(uint64 *)&vector_7.m256_f32[4] ^ *(uint64 *)&vector_6.m256_f32[4]);
            value_126 = value_15 ^ *(uint64 *)&vector_7.m256_f32[4];
            value_121 = *(uint64 *)&vector_6.m256_f32[4] ^ value_15;
            value_16 = value_3 & (*(uint64 *)&vector_7.m256_f32[6] ^ *(uint64 *)&vector_6.m256_f32[6]);
            value_17 = __CFADD__(value_5, value_13) + value_7;
            value_122 = *(uint64 *)&vector_6.m256_f32[6] ^ value_16;
            value_18 = value_16 ^ *(uint64 *)&vector_7.m256_f32[6];
            value_125 = value_18;
            value_19 = __CFADD__(value_127, value_17);
            *(uint64 *)&wide_3 = value_127 + value_17;
            value_20 = __CFADD__(__CFADD__(value_5, value_13), value_7);
            value_22 = value_19;
            value_19 = __CFADD__(value_19, value_20);
            value_21 = value_22 + value_20;
            value_19 |= __CFADD__(value_124, value_21);
            value_21 += value_124;
            LOW8(value_6) = value_19;
            value_19 = __CFADD__(value_126, value_21);
            *((uint64 *)&wide_3 + 1) = value_126 + value_21;
            value_23 = value_18;
            LOW8(value_18) = 63;
            wide_4 =
                JOIN128(__CFADD__(value_19, (uint8)value_6) | (uint8)__CFADD__(value_10, value_19 + (uint64)(uint8)value_6), value_23) +
                value_10 + value_19 + (uint64)(uint8)value_6;
            value_24 =
                ((uint64)wide_4 >> 63) + 2LL * *((uint64 *)&wide_4 + 1) + 18LL * ((uint32)((uint64)wide_4 >> 63) + 2 * DWORD2(wide_4));
            value_108 = value_5 + value_13 + value_24;
            wide_28 = __CFADD__(value_5 + value_13, value_24) + wide_3;
            value_109 = __CFADD__(__CFADD__(__CFADD__(value_5 + value_13, value_24), wide_3), *((uint64 *)&wide_3 + 1)) +
                        _bzhi_u64(wide_4, value_18);
            f255_montymul(&wide_29, &value_108, 0.0, 0.0, *(double *)&wide_1);
            wide_5 = (uint64)value_5 - (uint128)(uint64)value_13 + 0xFFFFFFFFFFFFFFDALL;
            value_25 = value_127 + 1LL - *((uint64 *)&wide_5 + 1);
            value_19 = value_7 < value_25;
            value_26 = value_7 - value_25;
            value_27 = value_19 + (uint64)__CFADD__(value_127, 1LL - *((uint64 *)&wide_5 + 1));
            value_19 = __CFADD__(value_126, value_27);
            value_28 = value_126 + value_27;
            value_29 = value_124 - value_28;
            value_30 = (value_124 < value_28) + (uint64)value_19;
            value_19 = __CFADD__(value_125, value_30);
            value_31 = value_125 + value_30;
            LOW32(value_28) = value_19;
            value_19 = value_10 < value_31;
            value_32 = value_10 - value_31;
            LOW8(value_31) = -(char)(value_19 + value_28);
            LOW8(value_28) = 63;
            value_33 = _bzhi_u64(value_32, value_28);
            value_34 = (~(uint8)value_31 & 0x26) + ((value_32 >> 63) & 0x13);
            value_112 = value_5 - value_13 - 38 + value_34;
            wide_30 = JOIN128(value_29, __CFADD__(value_5 - value_13 - 38, value_34)) + value_26;
            value_113 = __CFADD__(__CFADD__(__CFADD__(value_5 - value_13 - 38, value_34), value_26), value_29) + value_33;
            f255_montymul(&value_114, &value_112, 0.0, 0.0, *(double *)&wide_1);
            LOW8(value_35) = 63;
            wide_31 = wide_29;
            value_36 = 1 - (((uint64)wide_29 - (uint128)value_114 + 0xFFFFFFFFFFFFFFDALL) >> 64);
            value_19 = __CFADD__(value_115, value_36);
            value_37 = value_115 + value_36;
            value_38 = (*((uint64 *)&wide_29 + 1) < value_37) + (uint64)value_19;
            value_19 = __CFADD__(value_116, value_38);
            value_39 = value_116 + value_38;
            value_40 = *((uint64 *)&wide_29 + 1) - value_37;
            value_119 = value_110;
            value_41 = (value_110 < value_39) + (uint64)value_19;
            value_19 = __CFADD__(value_117, value_41);
            value_42 = value_117 + value_41;
            value_120 = value_111;
            value_43 = (((value_111 < value_42) + value_19 - 1) & 0x26) + (((int64)(value_111 - value_42) >> 63) & 0x13);
            value_126 = wide_29 - value_114 - 38 + value_43;
            value_127 = __CFADD__(wide_29 - value_114 - 38, value_43) + value_40;
            value_125 = __CFADD__(__CFADD__(wide_29 - value_114 - 38, value_43), value_40) + value_110 - value_39;
            value_124 = __CFADD__(__CFADD__(__CFADD__(wide_29 - value_114 - 38, value_43), value_40), value_110 - value_39) +
                        _bzhi_u64(value_111 - value_42, value_35);
            value_44 = __CFADD__(__CFADD__(wide_33, wide_32), *((uint64 *)&wide_33 + 1));
            value_19 = __CFADD__(__CFADD__(*((uint64 *)&wide_32 + 1), (uint128)(wide_33 + wide_32) >> 64), value_44);
            value_45 = __CFADD__(*((uint64 *)&wide_32 + 1), (uint128)(wide_33 + wide_32) >> 64) + value_44;
            value_19 |= __CFADD__(value_123, value_45);
            value_45 += value_123;
            wide_6 = JOIN128(__CFADD__(__CFADD__(value_121, value_45), value_19) |
                                 (uint8)__CFADD__(value_11, __CFADD__(value_121, value_45) + (uint64)value_19),
                             value_122) +
                     value_11 + __CFADD__(value_121, value_45) + (uint64)value_19;
            value_46 =
                ((uint64)wide_6 >> 63) + 2LL * *((uint64 *)&wide_6 + 1) + 18LL * ((uint32)((uint64)wide_6 >> 63) + 2 * DWORD2(wide_6));
            buffer_2[0] = wide_33 + wide_32 + value_46;
            buffer_2[1] = JOIN128(_bzhi_u64(wide_6, value_35),
                                  __CFADD__(__CFADD__(wide_33 + wide_32, value_46), (uint128)(wide_33 + wide_32) >> 64)) +
                          (uint64)(value_121 + value_45);
            value_47 = 1 - (((uint64)wide_33 - (uint128)(uint64)wide_32 + 0xFFFFFFFFFFFFFFDALL) >> 64);
            value_19 = __CFADD__(*((uint64 *)&wide_32 + 1), value_47);
            value_48 = *((uint64 *)&wide_32 + 1) + value_47;
            buffer_1[0] = value_126;
            value_49 = *((uint64 *)&wide_33 + 1) - value_48;
            value_50 = (*((uint64 *)&wide_33 + 1) < value_48) + (uint64)value_19;
            value_19 = __CFADD__(value_121, value_50);
            value_51 = value_121 + value_50;
            value_52 = value_123 - value_51;
            value_53 = (value_123 < value_51) + (uint64)value_19;
            value_19 = __CFADD__(value_122, value_53);
            value_54 = value_122 + value_53;
            LOW32(value_51) = value_19;
            value_19 = value_11 < value_54;
            value_55 = value_11 - value_54;
            LOW8(value_54) = -(char)(value_19 + value_51);
            LOW8(value_51) = 63;
            value_56 = _bzhi_u64(value_55, value_51);
            value_57 = (~(uint8)value_54 & 0x26) + ((value_55 >> 63) & 0x13);
            wide_25 = JOIN128(value_49, (uint64)wide_33 - (uint64)wide_32 - 38LL) + (uint64)value_57;
            value_102 = __CFADD__(__CFADD__(wide_33 - wide_32 - 38, value_57), value_49) + value_52;
            value_103 = __CFADD__(__CFADD__(__CFADD__(wide_33 - wide_32 - 38, value_57), value_49), value_52) + value_56;
            buffer_1[1] = value_127;
            buffer_1[2] = value_125;
            buffer_1[3] = value_124;
            f255_montymul(&wide_26, &wide_25, 0.0, 0.0, *(double *)&wide_1);
            f255_montymul(&wide_27, buffer_2, 0.0, 0.0, *(double *)&wide_1);
            value_58 = wide_27;
            value_60 = *((uint64 *)&wide_26 + 1);
            value_59 = wide_26;
            value_61 = value_104;
            value_62 = value_105;
            LOW8(value_63) = 63;
            value_123 = *((uint64 *)&wide_27 + 1);
            *((uint64 *)&wide_33 + 1) = value_106;
            *(uint64 *)&wide_33 = value_107;
            value_64 = value_104 +
                       (__CFADD__(__CFADD__(wide_26, wide_27), *((uint64 *)&wide_27 + 1)) |
                        (uint8)__CFADD__(*((uint64 *)&wide_26 + 1), (uint128)(wide_26 + wide_27) >> 64)) +
                       value_106;
            value_65 = value_105 +
                       (__CFADD__(__CFADD__(__CFADD__(wide_26, wide_27), *((uint64 *)&wide_27 + 1)) |
                                      (uint8)__CFADD__(*((uint64 *)&wide_26 + 1), (uint128)(wide_26 + wide_27) >> 64),
                                  value_106) |
                        (uint8)__CFADD__(value_104, (__CFADD__(__CFADD__(wide_26, wide_27), *((uint64 *)&wide_27 + 1)) |
                                                     (uint8)__CFADD__(*((uint64 *)&wide_26 + 1), (uint128)(wide_26 + wide_27) >> 64)) +
                                                        value_106)) +
                       value_107;
            value_66 = _bzhi_u64(value_65, value_63);
            value_67 =
                19 *
                ((value_65 >> 63) +
                 2LL * (__CFADD__(__CFADD__(__CFADD__(__CFADD__(wide_26, wide_27), *((uint64 *)&wide_27 + 1)) |
                                                (uint8)__CFADD__(*((uint64 *)&wide_26 + 1), (uint128)(wide_26 + wide_27) >> 64),
                                            value_106) |
                                      (uint8)__CFADD__(value_104,
                                                       (__CFADD__(__CFADD__(wide_26, wide_27), *((uint64 *)&wide_27 + 1)) |
                                                        (uint8)__CFADD__(*((uint64 *)&wide_26 + 1), (uint128)(wide_26 + wide_27) >> 64)) +
                                                           value_106),
                                  value_107) |
                        (uint8)__CFADD__(
                            value_105,
                            (__CFADD__(__CFADD__(__CFADD__(wide_26, wide_27), *((uint64 *)&wide_27 + 1)) |
                                           (uint8)__CFADD__(*((uint64 *)&wide_26 + 1), (uint128)(wide_26 + wide_27) >> 64),
                                       value_106) |
                             (uint8)__CFADD__(value_104, (__CFADD__(__CFADD__(wide_26, wide_27), *((uint64 *)&wide_27 + 1)) |
                                                          (uint8)__CFADD__(*((uint64 *)&wide_26 + 1), (uint128)(wide_26 + wide_27) >> 64)) +
                                                             value_106)) +
                                value_107)));
            *(uint128 *)vector_9.m256_f32 = wide_26 + wide_27 + (uint64)value_67;
            *(uint64 *)&vector_9.m256_f32[4] =
                __CFADD__(__CFADD__(wide_26 + wide_27, value_67), (uint128)(wide_26 + wide_27) >> 64) + value_64;
            *(uint64 *)&vector_9.m256_f32[6] =
                __CFADD__(__CFADD__(__CFADD__(wide_26 + wide_27, value_67), (uint128)(wide_26 + wide_27) >> 64), value_64) + value_66;
            f255_montymul(&vector_9, &vector_9, 0.0, 0.0, *(double *)&wide_1);
            value_68 = (value_59 - (uint128)value_58) >> 64;
            value_69 = value_59 - value_58;
            value_19 = __CFADD__(value_69, -38);
            value_69 -= 38LL;
            value_70 = 1 - (value_19 + value_68);
            value_19 = __CFADD__(value_123, value_70);
            value_71 = value_123 + value_70;
            value_72 = value_19;
            value_19 = value_60 < value_71;
            value_73 = value_60 - value_71;
            value_74 = value_19 + value_72;
            value_19 = __CFADD__(*((uint64 *)&wide_33 + 1), value_74);
            value_75 = *((uint64 *)&wide_33 + 1) + value_74;
            value_76 = value_19;
            value_19 = value_61 < value_75;
            value_77 = value_61 - value_75;
            value_78 = value_19 + value_76;
            value_19 = __CFADD__(wide_33, value_78);
            value_79 = wide_33 + value_78;
            LOW32(value_75) = value_19;
            value_19 = value_62 < value_79;
            value_80 = value_62 - value_79;
            LOW8(value_79) = -(char)(value_19 + value_75);
            LOW8(value_75) = 63;
            value_81 = _bzhi_u64(value_80, value_75);
            value_82 = (~(uint8)value_79 & 0x26) + ((value_80 >> 63) & 0x13);
            value_19 = __CFADD__(value_69, value_82);
            value_83 = value_69 + value_82;
            value_1 = value_118;
            *(uint64 *)vector_6.m256_f32 = value_83;
            *(uint128 *)&vector_6.m256_f32[2] = JOIN128(value_77, value_19) + value_73;
            *(uint64 *)&vector_6.m256_f32[6] = (JOIN128(value_81, __CFADD__(value_19, value_73)) + value_77) >> 64;
            f255_montymul(&vector_6, &vector_6, 0.0, 0.0, *(double *)&wide_1);
            f255_montymul(&vector_6, &vector_5, 0.0, 0.0, *(double *)&wide_1);
            f255_montymul(&vector_8, &wide_29, 0.0, 0.0, *(double *)&wide_1);
            value_84 = ((uint64)value_125 * (uint128)0x1DB41uLL) >> 64;
            value_85 = value_84 + __CFADD__(((uint64)value_127 * (uint128)0x1DB41uLL) >> 64, 121665 * value_125) + 121665 * value_124;
            value_86 = (value_85 >> 63) +
                       2 * ((__CFADD__(__CFADD__(((uint64)value_127 * (uint128)0x1DB41uLL) >> 64, 121665 * value_125), 121665 * value_124) |
                             (uint8)__CFADD__(value_84, __CFADD__(((uint64)value_127 * (uint128)0x1DB41uLL) >> 64, 121665 * value_125) +
                                                            121665 * value_124)) +
                            ((value_124 * (uint128)0x1DB41uLL) >> 64));
            value_87 = (uint32)(9 * value_86);
            value_88 = value_86 + 2 * value_87;
            LOW8(value_87) = 63;
            wide_7 = JOIN128(121665 * value_127, 121665 * value_126) + value_88;
            wide_8 = JOIN128(_bzhi_u64(value_85, 0), __CFADD__(__CFADD__(121665 * value_126, value_88), 121665 * value_127)) + 0;
            value_89 = (*((int64 *)&wide_8 + 1) >> 63) & 0x13;
            wide_9 = wide_7 + (uint64)value_89;
            wide_10 = JOIN128(_bzhi_u64(*((int64 *)&wide_8 + 1), 0), __CFADD__(__CFADD__(wide_7, value_89), *((uint64 *)&wide_7 + 1))) +
                      (uint64)wide_8;
            wide_11 = wide_31 + wide_9;
            value_91 = __CFADD__(__CFADD__(wide_31, wide_9), *((uint64 *)&wide_9 + 1)) |
                       (uint8)__CFADD__(*((uint64 *)&wide_31 + 1), (wide_31 + wide_9) >> 64);
            value_90 = value_91 + wide_10;
            value_93 = __CFADD__(value_91, wide_10) | (uint8)__CFADD__(value_119, value_91 + wide_10);
            value_92 = value_120 + value_93 + *((uint64 *)&wide_10 + 1);
            value_94 = _bzhi_u64(value_92, value_87);
            value_95 = 19 * ((value_92 >> 63) + 2LL * (__CFADD__(value_93, *((uint64 *)&wide_10 + 1)) |
                                                       (uint8)__CFADD__(value_120, value_93 + *((uint64 *)&wide_10 + 1))));
            *(uint64 *)vector_7.m256_f32 = wide_31 + wide_9 + value_95;
            *(uint128 *)&vector_7.m256_f32[2] = JOIN128(value_119 + value_90, __CFADD__(wide_11, value_95)) + *((uint64 *)&wide_11 + 1);
            *(uint64 *)&vector_7.m256_f32[6] =
                (JOIN128(value_94, __CFADD__(__CFADD__(wide_11, value_95), *((uint64 *)&wide_11 + 1))) + value_119 + value_90) >> 64;
            f255_montymul(&vector_7, buffer_1, 0.0, 0.0, *(double *)&wide_1);
            value_2 = value_128 - 1;
        } while (value_128);
        wide_12 = *(uint128 *)vector_8.m256_f32;
        wide_13 = *(uint128 *)&vector_8.m256_f32[4];
        wide_14 = *(uint128 *)vector_9.m256_f32;
        wide_15 = *(uint128 *)&vector_9.m256_f32[4];
        vector_1.m256i_i64[0] = -(int64)value_1;
        vector_1.m256i_i64[1] = vector_1.m256i_i64[0];
        vector_1.m256i_i64[2] = vector_1.m256i_i64[0];
        vector_1.m256i_i64[3] = vector_1.m256i_i64[0];
        *(uint64 *)&wide_18 = *(uint64 *)vector_9.m256_f32 ^ *(uint64 *)vector_8.m256_f32;
        *((uint64 *)&wide_18 + 1) = *((uint64 *)&wide_14 + 1) ^ *((uint64 *)&wide_12 + 1);
        wide_16 = wide_18;
        wide_17 = JOIN128(*((uint64 *)&wide_15 + 1), *(uint64 *)&vector_9.m256_f32[4]) ^
                  JOIN128(*((uint64 *)&wide_13 + 1), *(uint64 *)&vector_8.m256_f32[4]);
        *(uint64 *)&wide_21 = (*(uint64 *)vector_9.m256_f32 ^ *(uint64 *)vector_8.m256_f32) & vector_1.m256i_i64[0];
        *((uint64 *)&wide_21 + 1) = *((uint64 *)&wide_16 + 1) & vector_1.m256i_i64[0];
        *(uint64 *)&wide_22 = (*(uint64 *)&vector_9.m256_f32[4] ^ *(uint64 *)&vector_8.m256_f32[4]) & vector_1.m256i_i64[0];
        *((uint64 *)&wide_22 + 1) = *((uint64 *)&wide_17 + 1) & vector_1.m256i_i64[0];
        wide_19 = wide_21;
        wide_20 = wide_22;
        *(uint64 *)&wide_23 = wide_21 ^ *(uint64 *)vector_8.m256_f32;
        *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_19 + 1) ^ *((uint64 *)&wide_12 + 1);
        *(uint128 *)vector_8.m256_f32 = wide_23;
        *(uint128 *)&vector_8.m256_f32[4] =
            JOIN128(*((uint64 *)&wide_20 + 1), wide_22) ^ JOIN128(*((uint64 *)&wide_13 + 1), *(uint64 *)&vector_8.m256_f32[4]);
        vector_2 = (Vec256)v256_pblendvb((Vec256)vector_7, (Vec256)vector_6, vector_1);
        *(uint128 *)vector_9.m256_f32 ^= wide_21;
        vector_7 = vector_2;
        *(uint64 *)&vector_9.m256_f32[4] ^= wide_22;
        amount_1 = *(double *)&vector_9.m256_f32[4];
        vector_5 = vector_2;
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, *(double *)&vector_9.m256_f32[4], *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        f255_montymul(&vector_5, &vector_5, *(double *)vector_2.m256_f32, amount_1, *(double *)&wide_21);
        amount_2 = *(double *)vector_5.m256_f32;
        value_96 = 14;
        vector_9 = vector_5;
        do {
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            --value_96;
        } while (value_96);
        value_97 = 14;
        value_98 = 65515;
        do {
            f255_montymul(&vector_9, &vector_9, amount_2, amount_1, *(double *)&wide_21);
            if (_bittest(&value_98, value_97))
                f255_montymul(&vector_9, &vector_7, amount_2, amount_1, *(double *)&wide_21);
            value_19 = value_97-- != 0;
        } while (value_19);
        f255_montymul(&vector_8, &vector_8, amount_2, amount_1, *(double *)&wide_21);
        LOW8(value_99) = 63;
        wide_24 = __CFADD__(*(uint64 *)vector_8.m256_f32, 19) + *(uint128 *)&vector_8.m256_f32[2];
        value_100 = __CFADD__(__CFADD__(__CFADD__(*(uint64 *)vector_8.m256_f32, 19), *(uint64 *)&vector_8.m256_f32[2]),
                              *(uint64 *)&vector_8.m256_f32[4]) +
                    *(uint64 *)&vector_8.m256_f32[6];
        *(Vec128 *)vector_3.m256i_i8 = v_punpcklqdq((Vec128)(uint64)(*(uint64 *)vector_8.m256_f32 + 19LL), (Vec128)(uint64)wide_24);
        *(Vec128 *)&vector_3.m256i_u64[2] =
            v_punpcklqdq((Vec128) * ((uint64 *)&wide_24 + 1), (Vec128)(uint64)_bzhi_u64(value_100, value_99));
        vector_4.m256i_i64[0] = value_100 >> 63;
        vector_4.m256i_i64[1] = value_100 >> 63;
        vector_4.m256i_i64[2] = value_100 >> 63;
        vector_4.m256i_i64[3] = value_100 >> 63;
        *pointer_3 = v256_pblendvb((Vec256)vector_8, vector_3, vector_4);
        return 1;
    }
    return result;
}
#endif

// Multiplies the Curve25519 base point.
int64 c25519_mulgen(Vec256 *pointer_1, int64 arg_1, int64 arg_2) {
    *pointer_1 = online_crypto_block_349d280;
    ((int64 (*)())c25519_mul)(pointer_1, 32, arg_1, arg_2, AS_DOUBLE(9));
    return 32;
}

// Always fails as Curve25519 has no point addition.
int64 c25519_muladd(void) {
    return 0;
}

// Multiplication modulo 2^255-19.
int64 f255_montymul(int64 arg_1, uint64 *pointer_1, uint64 *pointer_2) {
    int128 wide_1, wide_2, wide_3, wide_4, wide_7, wide_8, wide_10, value_34;
    uint64 value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_9, value_11, value_12, value_14, value_15, value_16,
        value_18;
    uint64 value_24, value_33, value_35, value_36, value_37, value_38, value_39;
    bool value_8;
    int64 value_10, value_13, value_17, value_19, value_20, value_21, value_22, value_23, value_26, value_28, value_29;
    uint128 wide_5, wide_6, wide_9;
    int64 value_25, value_27, value_30, value_31, value_32;

    *(uint64 *)&wide_1 = *pointer_2;
    value_1 = pointer_1[1];
    value_36 = pointer_2[1];
    value_37 = pointer_2[3];
    value_39 = *pointer_2 * *pointer_1;
    wide_2 = *pointer_1;
    value_2 = ((uint128)value_36 * wide_2) >> 64;
    value_3 = value_36 * wide_2;
    wide_2 = (uint64)wide_2;
    value_5 = ((uint128)pointer_2[2] * wide_2) >> 64;
    value_4 = pointer_2[2] * wide_2;
    value_35 = pointer_2[2];
    wide_2 = (uint64)wide_2;
    value_7 = ((uint128)value_37 * wide_2) >> 64;
    value_6 = value_37 * wide_2;
    *(uint64 *)&wide_2 = (value_1 * (uint128)*pointer_2) >> 64;
    value_8 = __CFADD__(__CFADD__(value_2, value_4), value_6);
    value_9 = __CFADD__(value_2, value_4) + value_6;
    value_8 |= __CFADD__(value_5, value_9);
    value_9 += value_5;
    *((uint64 *)&wide_3 + 1) = value_7 + value_8 + value_1 * value_37;
    value_8 = __CFADD__(wide_2, value_2 + value_4 + value_1 * value_36);
    value_10 = wide_2 + value_2 + value_4 + value_1 * value_36;
    value_38 = value_3;
    value_11 = pointer_1[2];
    value_12 = (value_9 + value_1 * (uint128)value_35) >> 64;
    *(uint64 *)&wide_3 = value_9 + value_1 * value_35;
    value_13 = (value_11 * (uint128)(uint64)wide_1) >> 64;
    wide_4 = JOIN128(value_12, value_8) + wide_3;
    value_14 = value_8 + (uint64)wide_3 + value_11 * value_36;
    value_8 = __CFADD__(__CFADD__(value_10, value_11 * wide_1), value_14);
    value_15 = __CFADD__(value_10, value_11 * wide_1) + value_14;
    value_8 |= __CFADD__(value_13, value_15);
    value_15 += value_13;
    wide_5 = value_11 * (uint128)value_35 + *((uint64 *)&wide_4 + 1) + value_8;
    wide_6 = 0 + value_11 * (uint128)value_37;
    wide_7 = value_36;
    value_16 = pointer_1[3];
    wide_1 = (uint64)wide_1;
    value_17 = (value_16 * (uint128)(uint64)wide_1) >> 64;
    *(uint64 *)&wide_1 = value_16 * wide_1;
    LOW32(value_10) = __CFADD__(*((uint64 *)&wide_5 + 1), wide_6) + DWORD2(wide_6);
    wide_8 = (uint64)wide_5 + value_16 * wide_7;
    value_8 = __CFADD__(value_15, wide_1);
    *(uint64 *)&wide_1 = value_15 + wide_1;
    *((uint64 *)&wide_3 + 1) = value_17 + value_8 + (uint64)wide_8;
    LOW8(value_10) = 63;
    wide_9 =
        value_16 * (uint128)value_37 + (uint64)__CFADD__(*((uint64 *)&wide_5 + 1), wide_6) + *((uint64 *)&wide_6 + 1) +
        (uint64)(__CFADD__((__CFADD__(value_8, wide_8) | (uint8)__CFADD__(value_17, value_8 + (uint64)wide_8)) + *((uint64 *)&wide_8 + 1),
                           value_16 * value_35) +
                 ((value_16 * (uint128)value_35) >> 64));
    value_18 = 19 * (((uint64)wide_1 >> 63) + 2LL * *((uint64 *)&wide_3 + 1));
    value_19 = ((*((uint64 *)&wide_3 + 1) >> 63) * (uint128)0x13uLL) >> 64;
    value_8 = __CFADD__(((((uint64)wide_1 >> 63) + 2LL * *((uint64 *)&wide_3 + 1)) * (uint128)0x13uLL) >> 64,
                        19LL * (*((uint64 *)&wide_3 + 1) >> 63));
    value_20 = (JOIN128(*((uint64 *)&wide_3 + 1) >> 63, ((uint64)wide_1 >> 63) + 2LL * *((uint64 *)&wide_3 + 1)) * 0x13) >> 64;
    value_21 = (0 * (uint128)0x13uLL) >> 64;
    value_22 = value_19 + value_8;
    *((uint64 *)&wide_3 + 1) = value_21 + __CFADD__(value_19, value_8);
    value_23 = __CFADD__(value_21, __CFADD__(value_19, value_8)) + value_21;
    *(uint64 *)&wide_3 = (-(*((uint64 *)&wide_9 + 1) >> 62) & 0x169) + (*((uint64 *)&wide_3 + 1) >> 63) + 2 * value_23 +
                         18LL * ((uint32)(*((uint64 *)&wide_3 + 1) >> 63) + 2 * (uint32)value_23);
    value_8 = __CFADD__(value_39, value_18);
    value_24 = value_39 + value_18;
    value_25 = value_8;
    value_8 = __CFADD__(value_38, value_20);
    value_26 = value_38 + value_20;
    value_27 = value_8;
    value_8 = __CFADD__(*((uint64 *)&wide_1 + 1), value_22);
    value_28 = *((uint64 *)&wide_1 + 1) + value_22;
    *(uint64 *)&wide_7 = value_8;
    *((uint64 *)&wide_3 + 1) = _bzhi_u64(wide_1, value_10) + _bzhi_u64(*((int64 *)&wide_3 + 1), value_10);
    value_8 = __CFADD__(wide_3, value_24);
    value_29 = wide_3 + value_24;
    value_30 = value_8;
    value_8 = __CFADD__(value_8, value_26);
    *(uint64 *)&wide_10 = value_30 + value_26;
    value_8 |= __CFADD__(value_25, wide_10);
    *(uint64 *)&wide_10 = value_25 + wide_10;
    value_31 = value_8;
    value_8 = __CFADD__(value_8, value_27);
    *((uint64 *)&wide_10 + 1) = value_31 + value_27;
    value_8 |= __CFADD__(value_28, *((uint64 *)&wide_10 + 1));
    *((uint64 *)&wide_10 + 1) += value_28;
    value_32 = value_8;
    value_8 = __CFADD__(value_8, wide_7);
    *(uint64 *)&wide_7 = value_32 + wide_7;
    value_8 |= __CFADD__(*((uint64 *)&wide_3 + 1), wide_7);
    *(uint64 *)&wide_7 = *((uint64 *)&wide_3 + 1) + wide_7;
    value_33 = 19 * (((uint64)wide_7 >> 63) + 2LL * value_8);
    value_8 = __CFADD__(__CFADD__(__CFADD__(value_29, value_33), wide_10), *((uint64 *)&wide_10 + 1));
    value_34 = __CFADD__(value_29, value_33) + wide_10;
    *(uint64 *)arg_1 = value_29 + value_33;
    AT(uint128, arg_1, 8) = value_34;
    AT(uint64, arg_1, 24) = value_8 + _bzhi_u64(wide_7, value_10);
    return value_34;
}

// Returns a prime curve's generator.
int64 ec_prime_generator(void *pointer_1, int64 arg_1) {
    int64 value_1;

    value_1 = (int64) * (&online_crypto_pointer_a3acc8 + (int)pointer_1 - 23);
    *(uint64 *)arg_1 = AT(uint64, value_1, 32);
    return AT(uint64, value_1, 24);
}

// Returns a prime curve's order.
int64 ec_prime_order(void *pointer_1, int64 arg_1) {
    int64 value_1;

    value_1 = (int64) * (&online_crypto_pointer_a3acc8 + (int)pointer_1 - 23);
    *(uint64 *)arg_1 = AT(uint64, value_1, 16);
    return AT(uint64, value_1, 8);
}

// Returns the X offset for a prime curve.
int64 ec_prime_xoff(void *pointer_1, int64 arg_1) {
    *(uint64 *)arg_1 = *((uint64 *)*(&online_crypto_pointer_a3acc8 + (int)pointer_1 - 23) + 4) >> 1;
    return 1;
}

// Scalar multiplication on a generic prime curve.
int64 ec_prime_mul(uint8 *pointer_1, void *pointer_2, int64 arg_1, int64 arg_2, int arg_3) {
    int64 result, value_2;
    uint32 value_1, value_3, ec_point_decode_2;
    double amount_1, amount_2, amount_3, amount_4;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12;
    int value_4;
    uint8 **pointer_3;
    uint32 *pointer_4;
    uint8 buffer_1[152];
    uint32 s[19];

    result = 0;
    if (pointer_2 == *(&online_crypto_pointer_a3ac50 + 5 * arg_3 - 111)) {
        pointer_3 = &online_crypto_pointer_a3ac50 + 5 * arg_3;
        ec_point_decode_2 = ec_point_decode(&vector_1, pointer_1, pointer_2, pointer_3 - 115);
        ((int64 (*)())ec_point_mul)(&vector_1, arg_1, arg_2, pointer_3 - 115);
        pointer_4 = (uint32 *)*(pointer_3 - 115);
        value_1 = *pointer_4;
        *pointer_1 = 4;
        amount_1 = *(double *)vector_5.m256_f32;
        amount_2 = *(double *)vector_4.m256_f32;
        value_2 = (value_1 - (value_1 >> 5) + 7) >> 3;
        amount_3 = *(double *)vector_2.m256_f32;
        amount_4 = *(double *)vector_3.m256_f32;
        vector_12 = vector_5;
        vector_9 = vector_4;
        vector_6 = vector_1;
        vector_8 = vector_3;
        vector_7 = vector_2;
        value_3 = *pointer_4;
        memset(s, 0, ((*pointer_4 + 63) >> 3) & 0xFFFFFFFC);
        s[0] = value_3;
        s[1] = 1;
        ((int64 (*)())run_code)(&vector_6, buffer_1, pointer_3 - 115, &online_crypto_data_349d5b0, amount_1, amount_3, amount_4, amount_2);
        br_i31_encode(pointer_1 + 1, value_2, &vector_6);
        br_i31_encode(&pointer_1[value_2 + 1], value_2, &vector_8.m256_f32[3]);
        return ec_point_decode_2;
    }
    return result;
}

// Multiplies the generator of a prime curve.
int64 ec_prime_mulgen(void *pointer_1, int64 arg_1, int64 arg_2, uint32 arg_3) {
    int64 value_1;
    uint64 value_2;

    value_1 = (int64) * (&online_crypto_pointer_a3acc8 + (int)arg_3 - 23);
    value_2 = AT(uint64, value_1, 32);
    memcpy(pointer_1, *(void **)(value_1 + 24), value_2);
    ec_prime_mul(pointer_1, value_2, arg_1, arg_2, arg_3);
    return value_2;
}

// Computes a sum of two products on a prime curve.
int64 ec_prime_muladd(uint8 *pointer_1, int64 arg_1, void *pointer_2, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5, int arg_6) {
    int64 value_1, result, value_3, value_6, value_7, value_9;
    int ec_point_decode_2, run_code_2, br_i31_iszero_2, value_5, value_8;
    uint32 value_2, value_4;
    double amount_1, amount_2, amount_3, amount_4;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12;
    uint32 **pointer_3;
    uint32 *pointer_4;
    uint8 *pointer_5;
    uint8 buffer_1[228];
    uint8 buffer_2[152];
    uint32 s[19];
    Vec256 buffer_3[2];
    uint8 *pointer_6;

    value_1 = arg_1;
    result = 0;
    if (pointer_2 == *(&online_crypto_pointer_a3ac50 + 5 * arg_6 - 111)) {
        pointer_3 = (uint32 **)(&online_crypto_pointer_a3ac50 + 5 * arg_6 - 115);
        value_7 = arg_2;
        value_6 = arg_3;
        value_9 = arg_4;
        pointer_6 = pointer_1;
        ec_point_decode_2 = ec_point_decode(&vector_8, pointer_1, pointer_2, pointer_3);
        if (!arg_1)
            value_1 = *((uint64 *)*(&online_crypto_pointer_a3acc8 + arg_6 - 23) + 3);
        value_8 = ec_point_decode_2 & ec_point_decode(buffer_1, value_1, pointer_2, pointer_3);
        ((int64 (*)())ec_point_mul)(&vector_8, value_7, value_6, pointer_3);
        ((int64 (*)())ec_point_mul)(buffer_1, value_9, arg_5, pointer_3);
        run_code_2 = run_code(&vector_8, buffer_1, pointer_3, &online_crypto_data_349d570);
        LOW32(value_9) = run_code_2;
        run_code(buffer_1, buffer_1, pointer_3, &online_crypto_data_349d540);
        br_i31_iszero_2 = br_i31_iszero(&buffer_3[0].m256_f32[6]);
        br_ccopy(br_i31_iszero_2 & ~run_code_2, &vector_8, buffer_1, 0xE4u);
        pointer_4 = *pointer_3;
        pointer_5 = pointer_6;
        value_2 = **pointer_3;
        *pointer_6 = 4;
        amount_1 = *(double *)vector_12.m256_f32;
        amount_2 = *(double *)vector_11.m256_f32;
        value_3 = (value_2 - (value_2 >> 5) + 7) >> 3;
        vector_6 = buffer_3[1];
        vector_5 = buffer_3[0];
        amount_3 = *(double *)vector_9.m256_f32;
        amount_4 = *(double *)vector_10.m256_f32;
        vector_7 = vector_12;
        vector_4 = vector_11;
        vector_1 = vector_8;
        vector_3 = vector_10;
        vector_2 = vector_9;
        value_4 = *pointer_4;
        memset(s, 0, ((*pointer_4 + 63) >> 3) & 0xFFFFFFFC);
        s[0] = value_4;
        s[1] = 1;
        run_code(&vector_1, buffer_2, pointer_3, &online_crypto_data_349d5b0);
        ((uint64 (*)())br_i31_encode)(pointer_5 + 1, value_3, &vector_1, amount_1, amount_3, amount_4, amount_2);
        ((uint64 (*)())br_i31_encode)(&pointer_5[value_3 + 1], value_3, &vector_3.m256_f32[3], amount_1, amount_3, amount_4, amount_2);
        return value_8 & ~((uint32)value_9 & br_i31_iszero_2);
    }
    return result;
}

// Reads and validates a prime curve point.
int64 ec_point_decode(int64 arg_1, uint8 *pointer_1, int64 arg_2, int **pointer_2) {
    int value_1, br_i31_decode_mod_3, value_3, value_4, value_5;
    int64 result, value_6, value_7;
    uint32 value_2;
    uint8 br_i31_decode_mod_2;
    int *pointer_3;
    uint8 dest[76];
    uint8 buffer_1[76];
    uint32 s[19];

    AT(uint32, arg_1, 224) = 0;
    AT(uint128, arg_1, 192) = 0u;
    AT(uint128, arg_1, 208) = 0u;
    AT(uint128, arg_1, 160) = 0u;
    AT(uint128, arg_1, 176) = 0u;
    AT(uint128, arg_1, 128) = 0u;
    AT(uint128, arg_1, 144) = 0u;
    AT(uint128, arg_1, 96) = 0u;
    AT(uint128, arg_1, 112) = 0u;
    AT(uint128, arg_1, 64) = 0u;
    AT(uint128, arg_1, 80) = 0u;
    AT(uint128, arg_1, 32) = 0u;
    AT(uint128, arg_1, 48) = 0u;
    *(uint128 *)arg_1 = 0u;
    AT(uint128, arg_1, 16) = 0u;
    pointer_3 = *pointer_2;
    value_1 = *pointer_3;
    AT(uint32, arg_1, 152) = *pointer_3;
    AT(uint32, arg_1, 76) = value_1;
    *(uint32 *)arg_1 = value_1;
    result = 0;
    if (arg_2 == (((*pointer_3 - ((uint32)*pointer_3 >> 5) + 7) >> 2) | 1LL)) {
        value_2 = (*pointer_3 - ((uint32)*pointer_3 >> 5) + 7) >> 3;
        value_6 = arg_1;
        value_7 = arg_1 + 76;
        br_i31_decode_mod_2 = br_i31_decode_mod(arg_1, pointer_1 + 1, value_2, AS(uint32 *, 0.0));
        br_i31_decode_mod_3 = br_i31_decode_mod(arg_1 + 76, &pointer_1[value_2 + 1], value_2, AS(uint32 *, 0.0));
        value_3 = br_i31_decode_mod_2 & (*pointer_1 == 4);
        value_4 = **pointer_2;
        value_5 = br_i31_decode_mod_3 & value_3;
        memcpy(dest, pointer_2[2], ((uint32)(value_4 + 63) >> 3) & 0xFFFFFFFC);
        memcpy(buffer_1, pointer_2[1], ((uint32)(value_4 + 63) >> 3) & 0xFFFFFFFC);
        memset(s, 0, ((uint32)(value_4 + 63) >> 3) & 0xFFFFFFFC);
        s[0] = value_4;
        s[1] = 1;
        return value_5 & ~(uint32)run_code(value_6, dest, pointer_2, &online_crypto_data_349d520);
    }
    return result;
}

// Multiplies a point on a prime curve. Careful: this C does not know where the original gets r8, r9 from; the
// ELF uses the exact code.
int64 ec_point_mul(int128 *pointer_1, uint8 *pointer_2, int64 arg_1, uint32 **pointer_3, int64 arg_2, int64 arg_3) {
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_29, wide_30, wide_31, wide_32, wide_33, wide_34, wide_35, wide_36, wide_37, wide_38, wide_39, wide_40;
    int64 value_1, value_2, value_3, value_4, value_7, value_8, value_11, value_12, result, value_17;
    double amount_1;
    int value_5, value_6, value_9, value_10, value_13, value_14, value_15, value_16, value_18;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec256 vector_15, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23, vector_24, vector_25,
        vector_26, vector_27, vector_28;
    uint32 **pointer_4;
    uint32 **pointer_5;
    int128 *pointer_6;
    int128 *pointer_7;
    uint8 buffer_1[228];
    uint8 *pointer_8;
    uint32 **pointer_9;
    int128 *pointer_10;

    // Never set in the original either: leftovers of the registers.
    value_1 = 0;
    value_2 = 0;
    value_3 = 0;
    value_4 = 0;
    value_7 = 0;
    value_8 = 0;
    value_11 = 0;
    value_12 = 0;
    wide_1 = pointer_1[1];
    wide_3 = pointer_1[3];
    wide_2 = pointer_1[2];
    wide_5 = pointer_1[5];
    wide_4 = pointer_1[4];
    wide_7 = pointer_1[7];
    wide_6 = pointer_1[6];
    *(uint128 *)vector_1.m256_f32 = *pointer_1;
    *(uint128 *)&vector_1.m256_f32[4] = wide_1;
    *(uint128 *)vector_2.m256_f32 = wide_2;
    *(uint128 *)&vector_2.m256_f32[4] = wide_3;
    *(uint128 *)vector_3.m256_f32 = wide_4;
    *(uint128 *)&vector_3.m256_f32[4] = wide_5;
    *(uint128 *)vector_4.m256_f32 = wide_6;
    *(uint128 *)&vector_4.m256_f32[4] = wide_7;
    wide_8 = pointer_1[9];
    *(uint128 *)vector_5.m256_f32 = pointer_1[8];
    *(uint128 *)&vector_5.m256_f32[4] = wide_8;
    wide_9 = pointer_1[11];
    *(uint128 *)vector_6.m256_f32 = pointer_1[10];
    *(uint128 *)&vector_6.m256_f32[4] = wide_9;
    wide_10 = pointer_1[13];
    *(uint128 *)vector_7.m256_f32 = pointer_1[12];
    *(uint128 *)&vector_7.m256_f32[4] = wide_10;
    value_13 = *((uint32 *)pointer_1 + 56);
    ((void (*)(Vec256 *, Vec256 *, uint32 **, void *, int64, int64, double, double, double, double))run_code)(
        &vector_1, &vector_1, pointer_3, &online_crypto_data_349d540, arg_2, arg_3, *(double *)vector_7.m256_f32, *(double *)&wide_2,
        *(double *)&wide_4, *(double *)&wide_6);
    wide_11 = *pointer_1;
    wide_12 = pointer_1[1];
    wide_14 = pointer_1[3];
    wide_13 = pointer_1[2];
    wide_16 = pointer_1[5];
    wide_15 = pointer_1[4];
    wide_18 = pointer_1[7];
    wide_17 = pointer_1[6];
    pointer_4 = pointer_3;
    pointer_10 = pointer_1;
    *(uint128 *)vector_8.m256_f32 = wide_11;
    *(uint128 *)&vector_8.m256_f32[4] = wide_12;
    *(uint128 *)vector_9.m256_f32 = wide_13;
    *(uint128 *)&vector_9.m256_f32[4] = wide_14;
    *(uint128 *)vector_10.m256_f32 = wide_15;
    *(uint128 *)&vector_10.m256_f32[4] = wide_16;
    *(uint128 *)vector_11.m256_f32 = wide_17;
    *(uint128 *)&vector_11.m256_f32[4] = wide_18;
    wide_19 = pointer_1[9];
    *(uint128 *)vector_12.m256_f32 = pointer_1[8];
    *(uint128 *)&vector_12.m256_f32[4] = wide_19;
    wide_20 = pointer_1[11];
    *(uint128 *)vector_13.m256_f32 = pointer_1[10];
    *(uint128 *)&vector_13.m256_f32[4] = wide_20;
    wide_21 = pointer_1[13];
    *(uint128 *)vector_14.m256_f32 = pointer_1[12];
    *(uint128 *)&vector_14.m256_f32[4] = wide_21;
    value_14 = *((uint32 *)pointer_1 + 56);
    ((void (*)(Vec256 *, Vec256 *, uint32 **, void *, int64, int64, double, double, double, double))run_code)(
        &vector_8, &vector_1, pointer_4, &online_crypto_data_349d570, value_1, value_2, *(double *)vector_14.m256_f32, *(double *)&wide_13,
        *(double *)&wide_15, *(double *)&wide_17);
    amount_1 = 0.0;
    pointer_9 = pointer_4;
    memset(&buffer_1[4], 0, 224);
    *(uint32 *)&buffer_1[152] = **pointer_4;
    *(uint32 *)&buffer_1[76] = *(uint32 *)&buffer_1[152];
    *(uint32 *)buffer_1 = *(uint32 *)&buffer_1[152];
    if (arg_1) {
        value_5 = 1;
        do {
            value_17 = arg_1;
            value_6 = 6;
            pointer_8 = pointer_2;
            do {
                pointer_5 = pointer_9;
                pointer_6 = pointer_10;
                value_18 = value_5;
                ((int64 (*)())run_code)(
                    buffer_1, buffer_1, pointer_9, &online_crypto_data_349d540, value_3, value_4, amount_1, *(double *)&wide_13,
                    *(double *)&wide_15, *(double *)&wide_17, *(uint64 *)vector_1.m256_f32, *(uint64 *)&vector_1.m256_f32[2],
                    *(uint64 *)&vector_1.m256_f32[4], *(uint64 *)&vector_1.m256_f32[6], *(uint64 *)vector_2.m256_f32,
                    *(uint64 *)&vector_2.m256_f32[2], *(uint64 *)&vector_2.m256_f32[4], *(uint64 *)&vector_2.m256_f32[6],
                    *(uint64 *)vector_3.m256_f32, *(uint64 *)&vector_3.m256_f32[2], *(uint64 *)&vector_3.m256_f32[4],
                    *(uint64 *)&vector_3.m256_f32[6], *(uint64 *)vector_4.m256_f32, *(uint64 *)&vector_4.m256_f32[2],
                    *(uint64 *)&vector_4.m256_f32[4], *(uint64 *)&vector_4.m256_f32[6], *(uint64 *)vector_5.m256_f32,
                    *(uint64 *)&vector_5.m256_f32[2], *(uint64 *)&vector_5.m256_f32[4], *(uint64 *)&vector_5.m256_f32[6],
                    *(uint64 *)vector_6.m256_f32, *(uint64 *)&vector_6.m256_f32[2], *(uint64 *)&vector_6.m256_f32[4],
                    *(uint64 *)&vector_6.m256_f32[6], *(uint64 *)vector_7.m256_f32, *(uint64 *)&vector_7.m256_f32[2],
                    *(uint64 *)&vector_7.m256_f32[4], *(uint64 *)&vector_7.m256_f32[6], value_13);
                ((int64 (*)())run_code)(
                    buffer_1, buffer_1, pointer_5, &online_crypto_data_349d540, value_7, value_8, amount_1, *(double *)&wide_13,
                    *(double *)&wide_15, *(double *)&wide_17, *(uint64 *)vector_1.m256_f32, *(uint64 *)&vector_1.m256_f32[2],
                    *(uint64 *)&vector_1.m256_f32[4], *(uint64 *)&vector_1.m256_f32[6], *(uint64 *)vector_2.m256_f32,
                    *(uint64 *)&vector_2.m256_f32[2], *(uint64 *)&vector_2.m256_f32[4], *(uint64 *)&vector_2.m256_f32[6],
                    *(uint64 *)vector_3.m256_f32, *(uint64 *)&vector_3.m256_f32[2], *(uint64 *)&vector_3.m256_f32[4],
                    *(uint64 *)&vector_3.m256_f32[6], *(uint64 *)vector_4.m256_f32, *(uint64 *)&vector_4.m256_f32[2],
                    *(uint64 *)&vector_4.m256_f32[4], *(uint64 *)&vector_4.m256_f32[6], *(uint64 *)vector_5.m256_f32,
                    *(uint64 *)&vector_5.m256_f32[2], *(uint64 *)&vector_5.m256_f32[4], *(uint64 *)&vector_5.m256_f32[6],
                    *(uint64 *)vector_6.m256_f32, *(uint64 *)&vector_6.m256_f32[2], *(uint64 *)&vector_6.m256_f32[4],
                    *(uint64 *)&vector_6.m256_f32[6], *(uint64 *)vector_7.m256_f32, *(uint64 *)&vector_7.m256_f32[2],
                    *(uint64 *)&vector_7.m256_f32[4], *(uint64 *)&vector_7.m256_f32[6], value_13);
                wide_22 = *pointer_6;
                wide_23 = pointer_6[1];
                wide_24 = pointer_6[3];
                wide_25 = pointer_6[4];
                wide_26 = pointer_6[5];
                wide_27 = pointer_6[6];
                wide_28 = pointer_6[7];
                *(uint128 *)vector_16.m256_f32 = pointer_6[2];
                *(uint128 *)&vector_16.m256_f32[4] = wide_24;
                *(uint128 *)vector_17.m256_f32 = wide_25;
                *(uint128 *)&vector_17.m256_f32[4] = wide_26;
                *(uint128 *)vector_18.m256_f32 = wide_27;
                *(uint128 *)&vector_18.m256_f32[4] = wide_28;
                *(uint128 *)vector_15.m256_f32 = wide_22;
                *(uint128 *)&vector_15.m256_f32[4] = wide_23;
                *(uint64 *)&wide_17 = *(uint64 *)&buffer_1[96];
                wide_29 = pointer_6[9];
                *(uint128 *)vector_19.m256_f32 = pointer_6[8];
                *(uint128 *)&vector_19.m256_f32[4] = wide_29;
                wide_30 = pointer_6[11];
                *(uint128 *)vector_20.m256_f32 = pointer_6[10];
                *(uint128 *)&vector_20.m256_f32[4] = wide_30;
                wide_31 = pointer_6[13];
                *(uint128 *)vector_21.m256_f32 = pointer_6[12];
                amount_1 = *(double *)vector_21.m256_f32;
                *(uint128 *)&vector_21.m256_f32[4] = wide_31;
                value_9 = *((uint32 *)pointer_6 + 56);
                vector_28 = *(Vec256 *)&buffer_1[192];
                vector_27 = *(Vec256 *)&buffer_1[160];
                *(uint64 *)&wide_15 = *(uint64 *)&buffer_1[64];
                vector_25 = *(Vec256 *)&buffer_1[96];
                vector_22 = *(Vec256 *)buffer_1;
                value_15 = value_9;
                vector_26 = *(Vec256 *)&buffer_1[128];
                *(uint64 *)&wide_13 = *(uint64 *)&buffer_1[32];
                value_16 = *(uint32 *)&buffer_1[224];
                vector_24 = *(Vec256 *)&buffer_1[64];
                vector_23 = *(Vec256 *)&buffer_1[32];
                LOW32(pointer_5) = (*pointer_2 >> value_6) & 3;
                value_10 = (uint32)pointer_5 != 0;
                br_ccopy((uint32)pointer_5 == 2, &vector_15, &vector_1, 0xE4u);
                br_ccopy((uint32)pointer_5 == 3, &vector_15, &vector_8, 0xE4u);
                ((int64 (*)())run_code)(
                    &vector_22, &vector_15, pointer_9, &online_crypto_data_349d570, value_11, value_12, amount_1, *(double *)&wide_13,
                    *(double *)&wide_15, *(double *)&wide_17, *(uint64 *)vector_1.m256_f32, *(uint64 *)&vector_1.m256_f32[2],
                    *(uint64 *)&vector_1.m256_f32[4], *(uint64 *)&vector_1.m256_f32[6], *(uint64 *)vector_2.m256_f32,
                    *(uint64 *)&vector_2.m256_f32[2], *(uint64 *)&vector_2.m256_f32[4], *(uint64 *)&vector_2.m256_f32[6],
                    *(uint64 *)vector_3.m256_f32, *(uint64 *)&vector_3.m256_f32[2], *(uint64 *)&vector_3.m256_f32[4],
                    *(uint64 *)&vector_3.m256_f32[6], *(uint64 *)vector_4.m256_f32, *(uint64 *)&vector_4.m256_f32[2],
                    *(uint64 *)&vector_4.m256_f32[4], *(uint64 *)&vector_4.m256_f32[6], *(uint64 *)vector_5.m256_f32,
                    *(uint64 *)&vector_5.m256_f32[2], *(uint64 *)&vector_5.m256_f32[4], *(uint64 *)&vector_5.m256_f32[6],
                    *(uint64 *)vector_6.m256_f32, *(uint64 *)&vector_6.m256_f32[2], *(uint64 *)&vector_6.m256_f32[4],
                    *(uint64 *)&vector_6.m256_f32[6], *(uint64 *)vector_7.m256_f32, *(uint64 *)&vector_7.m256_f32[2],
                    *(uint64 *)&vector_7.m256_f32[4], *(uint64 *)&vector_7.m256_f32[6], value_13);
                br_ccopy(value_10 & value_18, buffer_1, &vector_15, 0xE4u);
                br_ccopy(value_10 & ~value_18, buffer_1, &vector_22, 0xE4u);
                value_6 -= 2;
                value_5 = value_18 & ~value_10;
                pointer_2 = pointer_8;
            } while (value_6 != -2);
            pointer_2 = pointer_8 + 1;
            arg_1 = value_17 - 1;
        } while (value_17 != 1);
    }
    pointer_7 = pointer_10;
    *((uint32 *)pointer_10 + 56) = *(uint32 *)&buffer_1[224];
    wide_32 = *(uint128 *)&buffer_1[208];
    pointer_7[12] = *(uint128 *)&buffer_1[192];
    pointer_7[13] = wide_32;
    wide_33 = *(uint128 *)&buffer_1[176];
    pointer_7[10] = *(uint128 *)&buffer_1[160];
    pointer_7[11] = wide_33;
    pointer_7[8] = *(uint128 *)&buffer_1[128];
    *((uint64 *)pointer_7 + 18) = *(uint64 *)&buffer_1[144];
    *((uint32 *)pointer_7 + 38) = *(uint32 *)&buffer_1[152];
    result = *(uint32 *)&buffer_1[156];
    *((uint32 *)pointer_7 + 39) = *(uint32 *)&buffer_1[156];
    wide_35 = *(uint128 *)&buffer_1[16];
    wide_34 = *(uint128 *)buffer_1;
    wide_37 = *(uint128 *)&buffer_1[48];
    wide_36 = *(uint128 *)&buffer_1[32];
    wide_39 = *(uint128 *)&buffer_1[80];
    wide_38 = *(uint128 *)&buffer_1[64];
    wide_40 = *(uint128 *)&buffer_1[112];
    pointer_7[6] = *(uint128 *)&buffer_1[96];
    pointer_7[7] = wide_40;
    pointer_7[4] = wide_38;
    pointer_7[5] = wide_39;
    pointer_7[2] = wide_36;
    pointer_7[3] = wide_37;
    *pointer_7 = wide_34;
    pointer_7[1] = wide_35;
    return result;
}

// Runs the small program of curve field operations.
int64 run_code(int128 *pointer_1, int128 *pointer_2, int64 *pointer_3, uint16 *pointer_4) {
    int value_1, br_i31_sub_2, br_i31_add_2, br_i31_add_3, br_i31_sub_3, br_i31_iszero_2, value_8, value_9;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_29, wide_30, wide_31, wide_32, wide_33, wide_34;
    uint16 value_2;
    uint32 value_3, value_4, value_5, value_10;
    int64 value_6, value_7, result;
    Vec256 src, vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13;
    int64 *pointer_5;
    uint16 *pointer_6;
    int64 *pointer_7;
    uint32 *pointer_8;
    int128 *pointer_9;
    char buffer_1[80];
    int128 *pointer_10;
    int64 *pointer_11;

    value_1 = *((uint32 *)pointer_1 + 56);
    pointer_11 = pointer_3;
    pointer_10 = pointer_1;
    value_8 = value_1;
    wide_1 = pointer_1[13];
    *(uint128 *)vector_6.m256_f32 = pointer_1[12];
    *(uint128 *)&vector_6.m256_f32[4] = wide_1;
    wide_2 = pointer_1[11];
    *(uint128 *)vector_5.m256_f32 = pointer_1[10];
    *(uint128 *)&vector_5.m256_f32[4] = wide_2;
    wide_3 = pointer_1[9];
    *(uint128 *)vector_4.m256_f32 = pointer_1[8];
    *(uint128 *)&vector_4.m256_f32[4] = wide_3;
    wide_4 = *pointer_1;
    wide_5 = pointer_1[1];
    wide_6 = pointer_1[2];
    wide_7 = pointer_1[3];
    wide_8 = pointer_1[4];
    wide_9 = pointer_1[5];
    wide_10 = pointer_1[7];
    *(uint128 *)vector_3.m256_f32 = pointer_1[6];
    *(uint128 *)&vector_3.m256_f32[4] = wide_10;
    *(uint128 *)vector_2.m256_f32 = wide_8;
    *(uint128 *)&vector_2.m256_f32[4] = wide_9;
    *(uint128 *)vector_1.m256_f32 = wide_6;
    *(uint128 *)&vector_1.m256_f32[4] = wide_7;
    *(uint128 *)src.m256_f32 = wide_4;
    *(uint128 *)&src.m256_f32[4] = wide_5;
    value_9 = *((uint32 *)pointer_2 + 56);
    wide_11 = pointer_2[13];
    *(uint128 *)vector_13.m256_f32 = pointer_2[12];
    *(uint128 *)&vector_13.m256_f32[4] = wide_11;
    wide_12 = pointer_2[11];
    *(uint128 *)vector_12.m256_f32 = pointer_2[10];
    *(uint128 *)&vector_12.m256_f32[4] = wide_12;
    wide_13 = pointer_2[9];
    *(uint128 *)vector_11.m256_f32 = pointer_2[8];
    *(uint128 *)&vector_11.m256_f32[4] = wide_13;
    wide_15 = pointer_2[1];
    wide_14 = *pointer_2;
    wide_17 = pointer_2[3];
    wide_16 = pointer_2[2];
    wide_19 = pointer_2[5];
    wide_18 = pointer_2[4];
    wide_21 = pointer_2[7];
    wide_20 = pointer_2[6];
    *(uint128 *)vector_10.m256_f32 = wide_20;
    *(uint128 *)&vector_10.m256_f32[4] = wide_21;
    *(uint128 *)vector_9.m256_f32 = wide_18;
    *(uint128 *)&vector_9.m256_f32[4] = wide_19;
    *(uint128 *)vector_8.m256_f32 = wide_16;
    *(uint128 *)&vector_8.m256_f32[4] = wide_17;
    *(uint128 *)vector_7.m256_f32 = wide_14;
    *(uint128 *)&vector_7.m256_f32[4] = wide_15;
    value_2 = *pointer_4;
    if (*pointer_4) {
        value_10 = 1;
        pointer_6 = pointer_4 + 1;
        do {
            value_4 = HIGH8(value_2) & 0xF;
            pointer_7 = pointer_5;
            pointer_5 = (int64 *)((uint8)value_2 >> 4);
            value_5 = value_2 & 0xF;
            switch (value_2 >> 12) {
            case 0:
                value_6 = 19LL * value_4;
                wide_22 = *(uint128 *)&src.m256_f32[19 * (uint32)pointer_5 + 4];
                wide_14 = *(uint128 *)&src.m256_f32[19 * (uint32)pointer_5];
                wide_23 = *(uint128 *)&vector_1.m256_f32[19 * (uint32)pointer_5 + 4];
                wide_16 = *(uint128 *)&vector_1.m256_f32[19 * (uint32)pointer_5];
                wide_24 = *(uint128 *)&vector_1.m256_f32[19 * (uint32)pointer_5 + 7];
                wide_18 = *(uint128 *)&vector_1.m256_f32[19 * (uint32)pointer_5 + 3];
                *(uint128 *)&vector_1.m256_f32[value_6 + 3] = wide_18;
                *(uint128 *)&vector_1.m256_f32[value_6 + 7] = wide_24;
                *(uint128 *)&vector_1.m256_f32[value_6] = wide_16;
                *(uint128 *)&vector_1.m256_f32[value_6 + 4] = wide_23;
                *(uint128 *)&src.m256_f32[value_6] = wide_14;
                *(uint128 *)&src.m256_f32[value_6 + 4] = wide_22;
                break;
            case 1:
                pointer_8 = (uint32 *)&src.m256_f32[19 * value_4];
                br_i31_add_2 = br_i31_add(pointer_8, (int64)&src + 76 * ((uint8)value_2 >> 4), 1);
                pointer_5 = pointer_11;
                br_i31_add_3 = br_i31_add_2;
                br_i31_sub_3 = br_i31_sub(pointer_8, *pointer_11, 0);
                br_i31_sub(pointer_8, *pointer_5, br_i31_sub_3 ^ 1 | br_i31_add_3);
                break;
            case 2:
                value_7 = *pointer_11;
                br_i31_sub_2 = br_i31_sub(&src.m256_f32[19 * value_4], (int64)&src + 76 * ((uint8)value_2 >> 4), 1);
                br_i31_add(&src.m256_f32[19 * value_4], value_7, br_i31_sub_2);
                break;
            case 3:
                ((int64 (*)())br_i31_montymul)((char *)&src + 76 * value_4, (char *)&src + 76 * ((uint8)value_2 >> 4),
                                               (char *)&src + 76 * (value_2 & 0xF), *pointer_11, *((uint32 *)pointer_11 + 6),
                                               *(double *)&wide_14, *(double *)&wide_16, *(double *)&wide_18, *(double *)&wide_20);
                break;
            case 4:
                value_3 = (uint32)(*(uint32 *)*pointer_11 - (*(uint32 *)*pointer_11 >> 5) + 7) >> 3;
                ((uint64 (*)())br_i31_encode)(buffer_1, value_3);
                buffer_1[value_3 - 1] -= 2;
                ((int64 (*)())br_i31_modpow)((char *)&src + 76 * value_4, (char *)&src + 76 * value_5);
                break;
            default:
                pointer_5 = pointer_7;
                br_i31_iszero_2 = br_i31_iszero(&src.m256_f32[19 * value_4]);
                value_10 &= ~br_i31_iszero_2;
                break;
            }
            value_2 = *pointer_6++;
        } while (value_2);
    } else {
        value_10 = 1;
    }
    pointer_9 = pointer_10;
    *((uint32 *)pointer_10 + 56) = value_8;
    result = value_10;
    wide_25 = *(uint128 *)&vector_6.m256_f32[4];
    pointer_9[12] = *(uint128 *)vector_6.m256_f32;
    pointer_9[13] = wide_25;
    wide_26 = *(uint128 *)&vector_5.m256_f32[4];
    pointer_9[10] = *(uint128 *)vector_5.m256_f32;
    pointer_9[11] = wide_26;
    wide_27 = *(uint128 *)&vector_4.m256_f32[4];
    pointer_9[8] = *(uint128 *)vector_4.m256_f32;
    pointer_9[9] = wide_27;
    wide_29 = *(uint128 *)&src.m256_f32[4];
    wide_28 = *(uint128 *)src.m256_f32;
    wide_31 = *(uint128 *)&vector_1.m256_f32[4];
    wide_30 = *(uint128 *)vector_1.m256_f32;
    wide_33 = *(uint128 *)&vector_2.m256_f32[4];
    wide_32 = *(uint128 *)vector_2.m256_f32;
    wide_34 = *(uint128 *)&vector_3.m256_f32[4];
    pointer_9[6] = *(uint128 *)vector_3.m256_f32;
    pointer_9[7] = wide_34;
    pointer_9[4] = wide_32;
    pointer_9[5] = wide_33;
    pointer_9[2] = wide_30;
    pointer_9[3] = wide_31;
    *pointer_9 = wide_28;
    pointer_9[1] = wide_29;
    return result;
}

// Tells whether a big number is zero.
int64 br_i31_iszero(uint32 *pointer_1) {
    uint32 value_1;
    int64 value_2, value_4, value_5, value_6, value_7, value_8;
    uint32 value_3;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_7, vector_8;
    uint128 wide_17, wide_18, wide_19, wide_20, wide_21, wide_22;
    Vec128 vector_6, vector_9;
    uint32 *pointer_2;

    value_1 = *pointer_1 + 31;
    LOW32(value_2) = value_1 >> 5;
    if (!(value_1 >> 5))
        return 1;
    value_2 = (uint32)value_2;
    value_3 = 0;
    if (value_1 < 0x100)
        goto LABEL_3;
    if (value_1 < 0x400) {
        value_5 = 0;
        value_3 = 0;
        goto LABEL_11;
    }
    pointer_2 = &pointer_1[(uint32)value_2 - 7];
    wide_1 = 0u;
    wide_2 = 0u;
    value_6 = 0;
    wide_3 = 0u;
    wide_4 = 0u;
    wide_5 = 0u;
    wide_6 = 0u;
    wide_7 = 0u;
    wide_8 = 0u;
    value_5 = (uint32)value_2 & 0xFFFFFFE0;
    do {
        vector_1 = v256_permq(v256_pshufd(*(Vec256 *)&pointer_2[value_6], 27), 78);
        *(uint64 *)&wide_9 = vector_1.m256i_i64[0] | wide_1;
        *((uint64 *)&wide_9 + 1) = vector_1.m256i_i64[1] | *((uint64 *)&wide_1 + 1);
        *(uint64 *)&wide_10 = vector_1.m256i_i64[2] | wide_2;
        *((uint64 *)&wide_10 + 1) = vector_1.m256i_i64[3] | *((uint64 *)&wide_2 + 1);
        wide_1 = wide_9;
        wide_2 = wide_10;
        vector_2 = v256_permq(v256_pshufd(*(Vec256 *)&pointer_2[value_6 - 8], 27), 78);
        *(uint64 *)&wide_11 = vector_2.m256i_i64[0] | wide_3;
        *((uint64 *)&wide_11 + 1) = vector_2.m256i_i64[1] | *((uint64 *)&wide_3 + 1);
        *(uint64 *)&wide_12 = vector_2.m256i_i64[2] | wide_4;
        *((uint64 *)&wide_12 + 1) = vector_2.m256i_i64[3] | *((uint64 *)&wide_4 + 1);
        wide_3 = wide_11;
        wide_4 = wide_12;
        vector_3 = v256_permq(v256_pshufd(*(Vec256 *)&pointer_2[value_6 - 16], 27), 78);
        *(uint64 *)&wide_13 = vector_3.m256i_i64[0] | wide_5;
        *((uint64 *)&wide_13 + 1) = vector_3.m256i_i64[1] | *((uint64 *)&wide_5 + 1);
        *(uint64 *)&wide_14 = vector_3.m256i_i64[2] | wide_6;
        *((uint64 *)&wide_14 + 1) = vector_3.m256i_i64[3] | *((uint64 *)&wide_6 + 1);
        wide_5 = wide_13;
        wide_6 = wide_14;
        vector_4 = *(Vec256 *)&pointer_2[value_6 - 24];
        value_6 -= 32;
        vector_5 = v256_permq(v256_pshufd(vector_4, 27), 78);
        *(uint64 *)&wide_15 = vector_5.m256i_i64[0] | wide_7;
        *((uint64 *)&wide_15 + 1) = vector_5.m256i_i64[1] | *((uint64 *)&wide_7 + 1);
        *(uint64 *)&wide_16 = vector_5.m256i_i64[2] | wide_8;
        *((uint64 *)&wide_16 + 1) = vector_5.m256i_i64[3] | *((uint64 *)&wide_8 + 1);
        wide_7 = wide_15;
        wide_8 = wide_16;
    } while (-(int64)(32 * (value_1 >> 10)) != value_6);
    wide_19 = JOIN128(*((uint64 *)&wide_3 + 1), wide_11) | JOIN128(*((uint64 *)&wide_1 + 1), wide_9);
    wide_20 = JOIN128(*((uint64 *)&wide_4 + 1), wide_12) | JOIN128(*((uint64 *)&wide_2 + 1), wide_10);
    wide_17 = wide_19;
    wide_18 = wide_20;
    wide_21 = JOIN128(*((uint64 *)&wide_5 + 1), wide_13) | JOIN128(*((uint64 *)&wide_17 + 1), wide_19);
    wide_22 = JOIN128(*((uint64 *)&wide_6 + 1), wide_14) | JOIN128(*((uint64 *)&wide_18 + 1), wide_20);
    *(uint64 *)&wide_23 = wide_15 | wide_13 | wide_19;
    *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_7 + 1) | *((uint64 *)&wide_21 + 1);
    *(uint64 *)&wide_24 = wide_16 | wide_14 | wide_20;
    *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_8 + 1) | *((uint64 *)&wide_22 + 1);
    vector_6 = (Vec128)(wide_23 | wide_24 | *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(wide_23 | wide_24), 238)));
    value_3 = vector_6.m128i_i32[0] | v_pshufd(vector_6, 85).m128i_u32[0];
    if ((uint32)value_5 == (uint32)value_2)
        return value_3 == 0;
    if ((value_2 & 0x18) != 0) {
    LABEL_11:
        wide_25 = value_3;
        wide_26 = 0u;
        value_7 = -value_5;
        value_4 = value_2 & 7;
        value_8 = -(int64)(8 * (value_1 >> 8));
        do {
            vector_7 = *(Vec256 *)&pointer_1[(uint32)value_2 - 7 + value_7];
            value_7 -= 8;
            vector_8 = v256_permq(v256_pshufd(vector_7, 27), 78);
            *(uint64 *)&wide_27 = vector_8.m256i_i64[0] | wide_25;
            *((uint64 *)&wide_27 + 1) = vector_8.m256i_i64[1] | *((uint64 *)&wide_25 + 1);
            *(uint64 *)&wide_28 = vector_8.m256i_i64[2] | wide_26;
            *((uint64 *)&wide_28 + 1) = vector_8.m256i_i64[3] | *((uint64 *)&wide_26 + 1);
            wide_25 = wide_27;
            wide_26 = wide_28;
        } while (value_8 != value_7);
        vector_9 = (Vec128)(wide_27 | wide_28 | *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)(wide_27 | wide_28), 238)));
        value_3 = vector_9.m128i_i32[0] | v_pshufd(vector_9, 85).m128i_u32[0];
        if ((value_2 & 0xFFFFFFF8) == (uint32)value_2)
            return value_3 == 0;
        goto LABEL_14;
    }
    value_2 &= 0x1Fu;
LABEL_3:
    value_4 = value_2;
    do
    LABEL_14:
        value_3 |= pointer_1[value_4--];
    while (value_4);
    return value_3 == 0;
}

// Verifies an ASN.1 encoded ECDSA signature.
int64 br_ecdsa_i31_vrfy_asn1(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    int64 result;
    uint64 asn1_to_raw;
    uint8 buffer_1[344];

    result = 0;
    if ((uint64)arg_5 <= 0x90) {
        memcpy(buffer_1, (void *)arg_4, arg_5);
        asn1_to_raw = br_ecdsa_asn1_to_raw(buffer_1, arg_5);
        return br_ecdsa_i31_vrfy_raw(pointer_1, arg_1, arg_2, arg_3, buffer_1, asn1_to_raw);
    }
    return result;
}

// Converts an ECDSA signature to raw form.
int64 br_ecdsa_asn1_to_raw(uint8 *pointer_1, uint64 arg_1) {
    uint64 value_1, value_4, value_6, value_9, value_10, value_11;
    int64 value_2, value_3, value_7, value_12, value_13;
    bool value_5;
    uint8 value_8;
    uint8 *pointer_2;
    uint8 *pointer_3;
    uint8 *pointer_4;
    uint8 *pointer_5;
    uint8 buffer_1[264];
    uint8 *pointer_6;

    if (arg_1 < 8 || *pointer_1 != 48)
        return 0;
    value_1 = (uint8)pointer_1[1];
    if (value_1 < 0x81) {
        value_2 = 2;
        if (arg_1 - 2 != value_1)
            return 0;
    } else {
        if ((uint32)value_1 != 129)
            return 0;
        value_2 = 3;
        if (arg_1 - 3 != (uint8)pointer_1[2])
            return 0;
    }
    if (pointer_1[value_2] != 2)
        return 0;
    value_3 = (uint8)pointer_1[value_2 + 1];
    if ((value_3 & 0x80u) != 0LL)
        return 0;
    value_4 = value_2 + value_3 + 4;
    value_5 = arg_1 < value_4;
    value_6 = arg_1 - value_4;
    if (value_5)
        return 0;
    value_7 = value_2 + value_3 + 2;
    if (pointer_1[value_7] != 2)
        return 0;
    pointer_2 = &pointer_1[value_7];
    value_8 = pointer_2[1];
    value_9 = value_8;
    if ((value_8 & 0x80u) != 0 || value_6 != value_8)
        return 0;
    pointer_3 = &pointer_1[value_2 + 2];
    if (pointer_1[value_2 + 1]) {
        value_10 = (uint8)pointer_1[value_2 + 1];
        while (!*pointer_3) {
            ++pointer_3;
            if (!--value_10) {
                pointer_3 = pointer_2;
                goto LABEL_18;
            }
        }
    } else {
    LABEL_18:
        value_10 = 0;
    }
    pointer_4 = &pointer_1[value_4];
    pointer_6 = pointer_1;
    if (value_8) {
        pointer_5 = &pointer_1[value_2 + 4 + value_8 + value_3];
        while (!*pointer_4) {
            ++pointer_4;
            if (!--value_9) {
                pointer_4 = pointer_5;
                goto LABEL_24;
            }
        }
    } else {
    LABEL_24:
        value_9 = 0;
    }
    value_11 = value_9;
    if (value_10 > value_9)
        value_11 = value_10;
    value_13 = 2 * value_11;
    memset(buffer_1, 0, 2 * value_11);
    memcpy(&buffer_1[value_11 - value_10], pointer_3, value_10);
    memcpy(&buffer_1[2 * value_11 - value_9], pointer_4, value_9);
    value_12 = value_13;
    memcpy(pointer_6, buffer_1, value_13);
    return value_12;
}

// Verifies a raw ECDSA signature.
int64 br_ecdsa_i31_vrfy_raw(uint32 *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, uint64 arg_5) {
    int value_1, br_i31_sub_2, value_9, br_i31_sub_3;
    uint32 value_2, value_3, br_i31_ninv31_2, value_10, br_i31_ninv31_3;
    uint64 value_4, value_6, value_7, value_8, value_13, n;
    int64 value_5, value_12;
    double br_i31_montymul_2, br_i31_montymul_3;
    char value_11;
    uint32 *pointer_2;
    void *pointer_3;
    uint8 buffer_1[143];
    uint8 buffer_2[80];
    uint8 buffer_3[80];
    uint8 buffer_4[80];
    uint8 dest[80];
    uint32 buffer_5[20];
    uint32 buffer_6[20];
    uint32 buffer_7[20];
    uint32 *pointer_4;
    uint32 *pointer_5;
    void *src;

    value_1 = *pointer_1;
    value_2 = 0;
    if (_bittest(&value_1, *(uint32 *)arg_3)) {
        value_3 = *(uint32 *)arg_3 - 23;
        if (value_3 <= 2 && (arg_5 & 1) == 0) {
            pointer_2 = (uint32 *)*(&online_crypto_pointer_a3ad58 + value_3);
            value_4 = AT(uint64, arg_3, 16);
            if (value_4 == *((uint64 *)pointer_2 + 4)) {
                pointer_3 = (void *)*((uint64 *)pointer_2 + 1);
                pointer_5 = pointer_2;
                value_5 = *((uint64 *)pointer_2 + 2);
                pointer_4 = pointer_1;
                value_13 = value_4;
                value_12 = arg_3;
                value_6 = arg_5 >> 1;
                src = pointer_3;
                n = value_5;
                br_i31_decode(buffer_7, pointer_3, value_5);
                br_i31_ninv31_3 = br_i31_ninv31(buffer_7[1]);
                if ((uint32)br_i31_decode_mod(buffer_3, arg_4, value_6, buffer_7)) {
                    if ((uint32)br_i31_decode_mod(buffer_6, value_6 + arg_4, value_6, buffer_7) && !(uint32)br_i31_iszero(buffer_6)) {
                        br_i31_from_monty(buffer_6, (int)buffer_7, br_i31_ninv31_3);
                        value_7 = n;
                        memcpy(dest, src, n);
                        buffer_4[value_7 + 79] -= 2;
                        ((int64 (*)())br_i31_modpow)(buffer_6, buffer_4);
                        br_ecdsa_i31_bits2int(buffer_5, arg_1, arg_2, buffer_7[0]);
                        br_i31_sub_2 = br_i31_sub(buffer_5, buffer_7, 0);
                        br_i31_sub(buffer_5, buffer_7, br_i31_sub_2 ^ 1);
                        br_i31_ninv31_2 = br_i31_ninv31_3;
                        br_i31_montymul_2 = br_i31_montymul(buffer_4, buffer_5, buffer_6, buffer_7, br_i31_ninv31_3);
                        ((uint64 (*)())br_i31_encode)(buffer_2, value_7, buffer_4, br_i31_montymul_2);
                        br_i31_montymul_3 = br_i31_montymul(buffer_5, buffer_3, buffer_6, buffer_7, br_i31_ninv31_2);
                        ((uint64 (*)())br_i31_encode)(dest, value_7, buffer_5, br_i31_montymul_3);
                        value_8 = value_13;
                        memcpy(&value_11, *(void **)(value_12 + 8), value_13);
                        value_9 = (*((int64(**)(char *, uint64, uint64, uint8 *, uint64, uint8 *, uint64, uint64))pointer_4 + 6))(
                            &value_11, 0, value_8, dest, value_7, buffer_2, value_7, *pointer_5);
                        buffer_5[0] = buffer_7[0];
                        memset(&buffer_5[1], 0, ((buffer_7[0] + 31) >> 3) & 0xFFFFFFFC);
                        br_i31_decode(buffer_5, buffer_1, value_8 >> 1);
                        buffer_5[0] = buffer_7[0];
                        br_i31_sub_3 = br_i31_sub(buffer_5, buffer_7, 0);
                        br_i31_sub(buffer_5, buffer_7, br_i31_sub_3 ^ 1);
                        value_10 = value_9 & ~(uint32)br_i31_sub(buffer_5, buffer_3, 1);
                        return value_10 & (uint32)br_i31_iszero(buffer_5);
                    }
                }
            }
        }
    }
    return value_2;
}

// Converts out of Montgomery form.
int64 br_i31_from_monty(void *pointer_1, int arg_1, int64 arg_2) {
    uint32 value_1;
    int64 i, value_2, value_4;
    uint64 value_3, value_5;
    int br_i31_sub_2;

    value_1 = (uint32)(**(uint32 **)&arg_1 + 31) >> 5;
    if (value_1) {
        for (i = 0; i != value_1; ++i) {
            value_2 = ((uint32)arg_2 * *((uint32 *)pointer_1 + 1)) & 0x7FFFFFFF;
            value_3 = (*((uint32 *)pointer_1 + 1) + value_2 * (uint64) * (uint32 *)(*(uint64 *)&arg_1 + 4LL)) >> 31;
            if (value_1 != 1) {
                value_4 = 0;
                do {
                    value_5 = value_3 + *((uint32 *)pointer_1 + value_4 + 2) + value_2 * *(uint32 *)(*(uint64 *)&arg_1 + 4 * value_4 + 8);
                    *((uint32 *)pointer_1 + value_4 + 1) = value_5 & 0x7FFFFFFF;
                    value_3 = value_5 >> 31;
                    ++value_4;
                } while (value_1 - 1LL != value_4);
            }
            *((uint32 *)pointer_1 + value_1) = value_3;
        }
    }
    br_i31_sub_2 = br_i31_sub(pointer_1, *(int64 *)&arg_1, 0);
    return br_i31_sub(pointer_1, *(int64 *)&arg_1, br_i31_sub_2 ^ 1u);
}

// Turns a hash into a number of the order's length.
int64 br_ecdsa_i31_bits2int(uint32 *pointer_1, int64 arg_1, int64 arg_2, uint32 arg_3) {
    int64 value_1, value_5, result;
    char value_2;
    uint32 value_3, value_4;
    uint32 *pointer_2;

    value_1 = arg_2;
    value_2 = 0;
    pointer_2 = pointer_1 + 1;
    value_3 = arg_3 >> 5;
    *pointer_1 = arg_3;
    value_4 = arg_3 - (arg_3 >> 5);
    value_5 = (arg_3 - value_3 + 7) >> 3;
    if (8 * (int)arg_2 > value_4) {
        value_1 = value_5;
        value_2 = -(char)value_4 & 7;
    }
    memset(pointer_2, 0, ((arg_3 + 31) >> 3) & 0xFFFFFFFC);
    br_i31_decode(pointer_1, arg_1, value_1);
    result = br_i31_rshift(pointer_1, value_2);
    *pointer_1 = arg_3;
    return result;
}

// Shifts a big number right.
int64 br_i31_rshift(uint32 *pointer_1, char arg_1) {
    int64 result, value_2;
    int value_1, value_4;
    uint32 value_3;

    result = (uint32)(*pointer_1 + 31) >> 5;
    if ((uint32)result) {
        value_1 = pointer_1[1] >> arg_1;
        if ((uint32)result != 1) {
            value_2 = 1;
            do {
                value_3 = pointer_1[value_2 + 1];
                value_4 = value_1 | (value_3 << (31 - arg_1));
                value_1 = value_3 >> arg_1;
                pointer_1[value_2++] = value_4 & 0x7FFFFFFF;
            } while ((uint32)result != value_2);
        }
        pointer_1[(uint32)result] = value_1;
    }
    return result;
}

// ============================================================================
//  AES DES ChaCha
// ============================================================================

// Sets up AES CBC decryption, 64 bit version.
int64 br_aes_ct64_cbcdec_init(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    *(uint64 *)arg_1 = &online_crypto_data_a3ae98;
    result = br_aes_ct64_keysched(arg_1 + 8, arg_2, arg_3);
    AT(uint32, arg_1, 248) = result;
    return result;
}

// function_1699c0 could not be turned into C (882 bytes). The ELF has it from exact/loader/online_crypto.s.

// Bitsliced AES S-box on 64 bit words.
int64 br_aes_ct64_bitslice_Sbox(int64 *pointer_1) {
    int64 value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14;
    int64 value_15, value_16, value_17, value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27,
        value_28;
    int64 value_29, value_30, value_31, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40, value_41,
        value_42;
    int64 value_43, value_44, value_45, value_46, value_47, value_48, value_49, value_50, value_51, value_52, value_53, value_54, value_55,
        result;
    int64 value_56, value_57, value_58, value_59, value_60, value_61, value_62, value_63, value_64, value_65, value_66, value_67, value_68,
        value_69;
    int64 value_70, value_71, value_72, value_73, value_74;
    int64 *pointer_2;

    value_1 = pointer_1[7];
    value_2 = pointer_1[6];
    value_3 = pointer_1[4];
    value_4 = pointer_1[2];
    value_5 = pointer_1[1];
    pointer_2 = pointer_1;
    value_67 = value_1;
    value_66 = *pointer_1;
    value_6 = value_2 ^ pointer_1[5];
    value_60 = value_1 ^ value_5;
    value_7 = value_3 ^ value_4;
    value_74 = value_3 ^ value_4;
    value_58 = value_6 ^ *pointer_1;
    value_70 = value_3 ^ value_4 ^ value_1 ^ value_5;
    value_71 = value_1 ^ value_4;
    value_69 = value_58 ^ value_5;
    value_63 = value_3 ^ value_58;
    value_73 = value_1 ^ value_3;
    value_8 = value_70 ^ pointer_1[3];
    value_9 = value_8 ^ value_4;
    value_10 = value_2 ^ value_8;
    value_61 = value_9;
    value_11 = value_6 ^ value_9;
    value_12 = value_1 ^ value_3 ^ value_10;
    value_13 = value_6 ^ value_9;
    value_14 = value_12 ^ value_6;
    value_15 = value_73 & (value_73 ^ value_10);
    value_72 = value_12 ^ value_13;
    value_16 = value_15 ^ value_7 & (value_12 ^ value_13);
    value_17 = value_15 ^ value_71 & value_11;
    value_64 = value_66 ^ value_9;
    value_18 = value_16 ^ (value_71 ^ value_58 ^ value_5) & (value_66 ^ value_9) ^ value_70 & value_9 ^ value_10;
    value_19 = value_17 ^ value_70 & value_9 ^ value_11 ^ value_71 ^ value_66 & value_63;
    value_20 = value_16 ^ value_60 ^ value_60 & value_14 ^ value_14 ^ value_58 & (value_58 ^ value_5);
    value_21 = value_19 ^ value_18;
    value_22 = value_20 & value_18;
    value_68 = value_67 ^ value_58;
    value_23 = value_17 ^ value_14 ^ (value_67 ^ value_58) & (value_66 ^ value_12) ^ value_67 ^ value_60 & value_14;
    value_24 = value_19 ^ value_21 & (value_22 ^ value_23);
    value_25 = value_24 & (value_66 ^ value_12);
    value_26 = (value_20 ^ value_23) & (value_22 ^ value_19);
    value_27 = value_23 & (value_22 ^ value_26);
    value_28 = value_23 ^ value_26;
    value_29 = value_27 ^ value_20;
    value_62 = (value_27 ^ value_20) & value_61;
    value_30 = value_28 ^ value_24;
    value_31 = value_70 & (value_27 ^ value_20);
    value_32 = value_28 ^ value_29;
    value_33 = (value_28 ^ value_24) & value_12;
    value_34 = value_21 ^ value_24 & (value_22 ^ value_23 ^ value_27);
    value_65 = value_32 & value_64;
    value_35 = value_28 & value_66;
    value_36 = value_34 & value_58;
    value_37 = value_69 & value_34;
    value_38 = value_24 ^ value_34;
    value_39 = value_32 ^ value_34;
    value_40 = (value_71 ^ value_69) & value_32;
    value_59 = value_36;
    value_41 = value_38 & value_14;
    value_42 = value_25 ^ value_37;
    value_43 = value_28 & value_66 ^ value_25;
    value_44 = (value_28 ^ value_24 ^ value_39) & value_72;
    value_45 = value_74 & (value_28 ^ value_24 ^ value_39);
    value_46 = value_40 ^ value_63 & value_28;
    value_47 = value_31 ^ value_40;
    value_48 = value_44 ^ value_41 ^ value_33;
    value_49 = value_45 ^ value_73 & value_30;
    value_50 = value_41 ^ value_62 ^ value_35 ^ value_60 & value_38;
    value_51 = value_50 ^ value_68 & value_24;
    value_52 = value_49 ^ value_42 ^ value_50;
    value_53 = value_59 ^ value_49;
    value_54 = value_53 ^ value_44 ^ value_39 & value_11;
    value_55 = value_47 ^ value_53;
    result = ~value_52;
    value_56 = value_54 ^ value_51;
    value_57 = value_55 ^ value_65 ^ value_41 ^ value_62;
    pointer_2[7] = value_48 ^ value_55;
    pointer_2[6] = ~(value_57 ^ value_48 ^ value_59);
    pointer_2[5] = ~(value_56 ^ value_48 ^ value_59 ^ value_45 ^ value_71 & value_39);
    pointer_2[4] = value_57;
    pointer_2[3] = value_43 ^ value_55 ^ value_65;
    pointer_2[2] = value_56 ^ value_46;
    pointer_2[1] = ~(value_54 ^ value_42 ^ value_60 & value_38);
    *pointer_2 = result;
    return result;
}

// Switches data between normal and bitsliced form. Careful: this C does not know where the original gets ymm5
// from; the ELF uses the exact code.
uint64 br_aes_ct64_ortho(Vec128 *pointer_1) {
    Vec256 vector_1, vector_3, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12, vector_13, vector_14, vector_16,
        vector_17, vector_19;
    Vec256 vector_20, vector_21, vector_23, vector_24, vector_25, vector_26, vector_27, vector_28;
    Vec128 vector_2, vector_4, vector_5, vector_18, vector_22, vector_29;
    int64 value_1, value_3;
    uint64 value_2, value_4, result;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25;
    Vec256 vector_15;

    // Never set in the original either: leftovers of the registers.
    memset_zero(vector_1);
    vector_2 = pointer_1[2];
    *(uint128 *)vector_3.m256i_i8 = block_ab69b0;
    *(uint128 *)&vector_3.m256i_u64[2] = block_ab69b0;
    value_1 = pointer_1[1].m128i_i64[1];
    value_2 = pointer_1[3].m128i_u64[0];
    value_3 = pointer_1[3].m128i_i64[1];
    vector_4 = v_paddq(vector_2, vector_2);
    vector_5 = v_psrlq(vector_2, 1);
    wide_1 = *(uint128 *)&vector_2 & online_crypto_block_ab69a0;
    value_4 = pointer_1[1].m128i_u64[0];
    wide_2 = *(uint128 *)&PUT_DOWN(v_palignr(vector_5, vector_4, 8)) & block_ab69b0;
    result = (value_4 & 0x5555555555555555LL) + 2 * (value_1 & 0xD555555555555555LL);
    *(Vec128 *)vector_6.m256i_i8 = v_punpcklqdq(v_paddq((Vec128)pointer_1->m128i_u64[1], (Vec128)pointer_1->m128i_u64[1]),
                                                (Vec128)((value_4 >> 1) & 0x5555555555555555LL));
    vector_5.m128i_i64[0] = wide_2 | wide_1;
    vector_5.m128i_i64[1] = 4 * ((value_2 >> 1) & 0x5555555555555555LL | value_3 & 0xAAAAAAAAAAAAAAAALL);
    *(Vec128 *)vector_7.m256i_i8 = vector_5;
    *(Vec128 *)&vector_7.m256i_u64[2] = v_psrlq((Vec128)(wide_2 | wide_1), 2);
    *(uint64 *)&wide_3 = (uint64)pointer_1->m128i_i64[0] >> 1;
    *((uint64 *)&wide_3 + 1) = wide_3;
    *(uint128 *)&vector_6.m256i_u64[2] = wide_3;
    *(uint64 *)&wide_3 = 0xAAAAAAAAAAAAAAAALL;
    vector_8.m256i_i64[0] = (value_2 & 0x5555555555555555LL) + 2 * (value_3 & 0xD555555555555555LL);
    vector_8.m256i_i64[1] = vector_8.m256i_i64[0];
    vector_8.m256i_i64[2] = vector_8.m256i_i64[0];
    vector_8.m256i_i64[3] = vector_8.m256i_i64[0];
    vector_9 = v256_permq(vector_6, 196);
    *(Vec128 *)vector_10.m256i_i8 = v_pblendd((Vec128)(wide_2 | wide_1), v_psllq(*(Vec128 *)vector_8.m256i_i8, 2), 3);
    vector_10.m256i_i64[2] = 0;
    vector_10.m256i_i64[3] = 0;
    vector_11 = v256_pblendd(vector_10, vector_8, 48);
    vector_8.m256i_i64[0] = (value_2 >> 1) & 0x5555555555555555LL | value_3 & 0xAAAAAAAAAAAAAAAALL;
    vector_8.m256i_i64[1] = vector_8.m256i_i64[0];
    vector_8.m256i_i64[2] = vector_8.m256i_i64[0];
    vector_8.m256i_i64[3] = vector_8.m256i_i64[0];
    *((uint64 *)&wide_3 + 1) = value_1 & 0xAAAAAAAAAAAAAAAALL;
    *(uint128 *)vector_12.m256i_i8 = wide_3;
    vector_12.m256i_i64[2] = 0;
    vector_12.m256i_i64[3] = 0;
    vector_13 = v256_pblendd(vector_3, vector_12, 15);
    *(uint64 *)&wide_4 = vector_9.m256i_i64[0] & 0xAAAAAAAAAAAAAAAALL;
    *((uint64 *)&wide_4 + 1) = vector_9.m256i_i64[1] & vector_3.m256i_i64[1];
    *(uint64 *)&wide_5 = vector_9.m256i_i64[2] & 0xAAAAAAAAAAAAAAAALL;
    *((uint64 *)&wide_5 + 1) = vector_9.m256i_i64[3] & vector_3.m256i_i64[3];
    *(uint128 *)vector_3.m256i_i8 = wide_4;
    *(uint128 *)&vector_3.m256i_u64[2] = wide_5;
    vector_14 = v256_pblendd(vector_11, vector_8, 192);
    vector_15 = online_crypto_block_aeb8e0;
    *(uint64 *)&wide_6 = vector_9.m256i_i64[0] | vector_13.m256i_i64[0];
    *((uint64 *)&wide_6 + 1) = vector_9.m256i_i64[1] | vector_13.m256i_i64[1];
    *(uint64 *)&wide_7 = vector_9.m256i_i64[2] | vector_13.m256i_i64[2];
    *((uint64 *)&wide_7 + 1) = vector_9.m256i_i64[3] | vector_13.m256i_i64[3];
    *(uint128 *)vector_9.m256i_i8 = wide_6;
    *(uint128 *)&vector_9.m256i_u64[2] = wide_7;
    vector_16 = v256_pblendd(vector_3, vector_9, 12);
    *(uint64 *)&wide_8 = vector_14.m256i_i64[0] & 0xCCCCCCCCCCCCCCCCLL;
    *((uint64 *)&wide_8 + 1) = vector_14.m256i_i64[1] & *(uint64 *)&vector_15.m256_f32[2];
    *(uint64 *)&wide_9 = vector_14.m256i_i64[2] & 0xCCCCCCCCCCCCCCCCLL;
    *((uint64 *)&wide_9 + 1) = vector_14.m256i_i64[3] & *(uint64 *)&vector_15.m256_f32[6];
    *(uint128 *)vector_14.m256i_i8 = wide_8;
    *(uint128 *)&vector_14.m256i_u64[2] = wide_9;
    vector_17 = v256_pandn((Vec256)online_crypto_block_aeb8e0, vector_7);
    vector_18.m128i_i64[0] = wide_8 | vector_17.m256i_i64[0];
    vector_18.m128i_i64[1] = vector_14.m256i_i64[1] | vector_17.m256i_i64[1];
    *(uint64 *)&wide_10 = wide_9 | vector_17.m256i_i64[2];
    *((uint64 *)&wide_10 + 1) = vector_14.m256i_i64[3] | vector_17.m256i_i64[3];
    *(Vec128 *)vector_14.m256i_i8 = vector_18;
    *(uint128 *)&vector_14.m256i_u64[2] = wide_10;
    *(Vec128 *)vector_17.m256i_i8 = v_psllq(vector_18, 4);
    vector_17.m256i_i64[2] = 0;
    vector_17.m256i_i64[3] = 0;
    *(Vec128 *)vector_19.m256i_i8 = *pointer_1;
    vector_19.m256i_i64[2] = 0;
    vector_19.m256i_i64[3] = 0;
    vector_20 = v256_pblendd(v256_permq(vector_19, 68), v256_pcmpeqd(vector_1, vector_1), 12);
    vector_21 = (Vec256)online_crypto_block_aed4e0;
    *(uint64 *)&wide_11 = vector_20.m256i_i64[0] & 0x5555555555555555LL;
    *((uint64 *)&wide_11 + 1) = vector_20.m256i_i64[1] & vector_21.m256i_i64[1];
    *(uint64 *)&wide_12 = vector_20.m256i_i64[2] & 0x5555555555555555LL;
    *((uint64 *)&wide_12 + 1) = vector_20.m256i_i64[3] & vector_21.m256i_i64[3];
    *(uint128 *)vector_20.m256i_i8 = wide_11;
    *(uint128 *)&vector_20.m256i_u64[2] = wide_12;
    *(uint64 *)&wide_13 = vector_16.m256i_i64[0] | wide_11;
    *((uint64 *)&wide_13 + 1) = vector_16.m256i_i64[1] | vector_20.m256i_i64[1];
    vector_22.m128i_i64[0] = vector_16.m256i_i64[2] | wide_12;
    vector_22.m128i_i64[1] = vector_16.m256i_i64[3] | vector_20.m256i_i64[3];
    *(uint128 *)vector_16.m256i_i8 = wide_13;
    *(Vec128 *)&vector_16.m256i_u64[2] = vector_22;
    vector_21.m256i_i64[0] = result;
    vector_21.m256i_i64[1] = result;
    vector_21.m256i_i64[2] = result;
    vector_21.m256i_i64[3] = result;
    vector_23 = v256_psrlvq(v256_pblendd(vector_16, v256_psllvq(vector_9, (Vec256)online_crypto_block_aed4e0), 12),
                            (Vec256)online_crypto_block_aed200);
    *(Vec128 *)vector_16.m256i_i8 = v_pblendd(v_psllq(*(Vec128 *)vector_21.m256i_i8, 2), vector_22, 12);
    *(uint128 *)&vector_16.m256i_u64[2] = wide_6;
    vector_24 = v256_pblendd(vector_16, vector_21, 48);
    *(uint64 *)&wide_14 = vector_24.m256i_i64[0] & 0xCCCCCCCCCCCCCCCCLL;
    *((uint64 *)&wide_14 + 1) = vector_24.m256i_i64[1] & *(uint64 *)&vector_15.m256_f32[2];
    *(uint64 *)&wide_15 = vector_24.m256i_i64[2] & 0xCCCCCCCCCCCCCCCCLL;
    *((uint64 *)&wide_15 + 1) = vector_24.m256i_i64[3] & *(uint64 *)&vector_15.m256_f32[6];
    *(uint128 *)vector_24.m256i_i8 = wide_14;
    *(uint128 *)&vector_24.m256i_u64[2] = wide_15;
    vector_25 = v256_pandn((Vec256)online_crypto_block_aeb8e0, vector_23);
    *(uint64 *)&wide_16 = wide_14 | vector_25.m256i_i64[0];
    *((uint64 *)&wide_16 + 1) = vector_24.m256i_i64[1] | vector_25.m256i_i64[1];
    *(uint64 *)&wide_17 = wide_15 | vector_25.m256i_i64[2];
    *((uint64 *)&wide_17 + 1) = vector_24.m256i_i64[3] | vector_25.m256i_i64[3];
    *(uint128 *)vector_25.m256i_i8 = wide_16;
    *(uint128 *)&vector_25.m256i_u64[2] = wide_17;
    vector_26 = v256_psrlq(vector_25, 4);
    vector_23.m256i_i64[0] = 16LL * *((uint64 *)&wide_10 + 1);
    vector_23.m256i_i64[1] = 16LL * *((uint64 *)&wide_10 + 1);
    vector_23.m256i_i64[2] = 16LL * *((uint64 *)&wide_10 + 1);
    vector_23.m256i_i64[3] = 16LL * *((uint64 *)&wide_10 + 1);
    *(uint64 *)&wide_18 = vector_26.m256i_i64[0] & 0xF0F0F0F0F0F0F0FLL;
    *((uint64 *)&wide_18 + 1) = vector_26.m256i_i64[1] & 0xF0F0F0F0F0F0F0FLL;
    *(uint64 *)&wide_19 = vector_26.m256i_i64[2] & 0xF0F0F0F0F0F0F0FLL;
    *((uint64 *)&wide_19 + 1) = vector_26.m256i_i64[3] & 0xF0F0F0F0F0F0F0FLL;
    *(uint128 *)vector_26.m256i_i8 = wide_18;
    *(uint128 *)&vector_26.m256i_u64[2] = wide_19;
    vector_27 = v256_pblendd(vector_25, vector_23, 192);
    *(uint64 *)&wide_20 = vector_27.m256i_i64[0] & 0xF0F0F0F0F0F0F0FLL;
    *((uint64 *)&wide_20 + 1) = vector_27.m256i_i64[1] & 0xF0F0F0F0F0F0F0FLL;
    *(uint64 *)&wide_21 = vector_27.m256i_i64[2] & 0xF0F0F0F0F0F0F0FLL;
    *((uint64 *)&wide_21 + 1) = vector_27.m256i_i64[3] & 0xF0F0F0F0F0F0F0F0LL;
    *(uint128 *)vector_27.m256i_i8 = wide_20;
    *(uint128 *)&vector_27.m256i_u64[2] = wide_21;
    vector_21.m256i_i64[0] = 16 * wide_10;
    vector_21.m256i_i64[1] = 16 * wide_10;
    vector_21.m256i_i64[2] = 16 * wide_10;
    vector_21.m256i_i64[3] = 16 * wide_10;
    vector_28 = v256_pblendd(v256_punpckhqdq(vector_21, vector_25), vector_17, 15);
    *(uint64 *)&wide_22 = vector_28.m256i_i64[0] & 0xF0F0F0F0F0F0F0F0LL;
    *((uint64 *)&wide_22 + 1) = vector_28.m256i_i64[1] & 0xF0F0F0F0F0F0F0F0LL;
    *(uint64 *)&wide_23 = vector_28.m256i_i64[2] & 0xF0F0F0F0F0F0F0F0LL;
    *((uint64 *)&wide_23 + 1) = vector_28.m256i_i64[3] & 0xF0F0F0F0F0F0F0FLL;
    *(uint128 *)vector_28.m256i_i8 = wide_22;
    *(uint128 *)&vector_28.m256i_u64[2] = wide_23;
    *pointer_1 = (Vec128)(JOIN128(vector_28.m256i_u64[1], wide_22) | JOIN128(vector_27.m256i_u64[1], wide_20));
    pointer_1[1] = (Vec128)(JOIN128(vector_28.m256i_u64[3], wide_23) | JOIN128(vector_27.m256i_u64[3], wide_21));
    *(uint64 *)&wide_24 = vector_18.m128i_i64[0] & 0xF0F0F0F0F0F0F0F0LL;
    *((uint64 *)&wide_24 + 1) = vector_14.m256i_i64[1] & 0xF0F0F0F0F0F0F0F0LL;
    *(uint64 *)&wide_25 = wide_10 & 0xF0F0F0F0F0F0F0F0LL;
    *((uint64 *)&wide_25 + 1) = vector_14.m256i_i64[3] & 0xF0F0F0F0F0F0F0F0LL;
    *(uint128 *)vector_14.m256i_i8 = wide_24;
    *(uint128 *)&vector_14.m256i_u64[2] = wide_25;
    vector_29.m128i_i64[0] = vector_18.m128i_i64[0] & 0xF0F0F0F0F0F0F0F0LL | wide_18;
    vector_29.m128i_i64[1] = vector_14.m256i_i64[1] | vector_26.m256i_i64[1];
    pointer_1[2] = vector_29;
    pointer_1[3] =
        (Vec128)(JOIN128(vector_14.m256i_u64[3], (uint64)wide_10 & 0xF0F0F0F0F0F0F0F0LL) | JOIN128(vector_26.m256i_u64[3], wide_19));
    return result;
}

// Spreads a block into two bitslice words.
uint64 br_aes_ct64_interleave_in(uint64 *pointer_1, uint64 *pointer_2, uint32 *pointer_3) {
    uint64 value_1, value_2, value_3, value_4, result;

    value_1 = pointer_3[1] | ((uint64)pointer_3[1] << 16);
    value_2 = pointer_3[2] | ((uint64)pointer_3[2] << 16);
    value_3 = (*pointer_3 | ((uint64)*pointer_3 << 16)) & 0xFFFF0000FFFFLL;
    value_4 = (pointer_3[3] | ((uint64)pointer_3[3] << 16)) & 0xFFFF0000FFFFLL;
    *pointer_1 = (value_3 | (value_3 << 8)) & 0xFF00FF00FF00FFLL |
                 (((value_2 & 0xFFFF0000FFFFLL) << 16) | ((value_2 & 0xFFFF0000FFFFLL) << 8)) & 0xFF00FF00FF00FF00LL;
    result = value_1 & 0xFF000000FFLL | ((value_1 & 0xFFFF0000FFFFLL) << 8) & 0xFF00FF00FF00FFLL |
             ((value_4 << 16) | (value_4 << 8)) & 0xFF00FF00FF00FF00LL;
    *pointer_2 = result;
    return result;
}

// Collects a block from two bitslice words.
void br_aes_ct64_interleave_out(Vec128 *pointer_1, uint64 arg_1, uint64 arg_2) {
    Vec128 vector_1, vector_2, vector_3;
    int128 wide_1;

    vector_1 = v_punpcklqdq((Vec128)arg_1, (Vec128)arg_2);
    wide_1 = *(uint128 *)&vector_1 & online_crypto_block_ab6ef0;
    vector_2 = v_pshufb(vector_1, (Vec128)online_crypto_block_ab7ee0);
    vector_3 = v_pblendw((Vec128)(*(uint128 *)&PUT_DOWN(v_psrlq((Vec128)wide_1, 8)) | wide_1), (Vec128)0, 170);
    *pointer_1 = v_punpcklqdq((Vec128)(*(uint128 *)&PUT_DOWN(v_pshufb(vector_3, (Vec128)online_crypto_block_ab89e0)) |
                                       *(uint128 *)&PUT_DOWN(v_pshufd(vector_3, 232))),
                              v_pshufd((Vec128)(*(uint128 *)&PUT_DOWN(v_psrlvq(vector_2, (Vec128)online_crypto_block_ab7b60)) |
                                                *(uint128 *)&PUT_DOWN(v_psrlvq(vector_2, (Vec128)online_crypto_block_ab7110))),
                                       232));
}

// Expands an AES key, 64 bit version.
int64 br_aes_ct64_keysched(int64 arg_1, int64 arg_2, uint64 arg_3) {
    int64 result, value_1, value_2, value_5, value_6, value_9, value_13, value_20, value_21, value_22;
    uint64 value_3, value_4, value_12, value_14, value_15, value_16, value_17, value_18, value_19;
    int value_7, value_10, value_11;
    uint32 value_8;
    int128 wide_1, wide_2;
    Vec256 vector_1, vector_2;
    Vec256 vector_3, vector_4;
    char *text_1;
    uint32 buffer_1[62];
    char *text_2;

    if (arg_3 == 16) {
        value_22 = arg_1;
        value_1 = 10;
    } else if (arg_3 == 32) {
        value_1 = 14;
        value_22 = arg_1;
    } else {
        result = 0;
        if (arg_3 != 24)
            return result;
        value_22 = arg_1;
        value_1 = 12;
    }
    value_20 = value_1;
    value_2 = (uint32)(4 * value_1);
    value_3 = arg_3 >> 2;
    br_range_dec32le(buffer_1, arg_3 >> 2, arg_2);
    value_19 = arg_3;
    value_4 = arg_3 & 0xFFFFFFFFFFFFFFFCLL;
    value_21 = value_2;
    value_5 = value_2 - value_3;
    value_18 = value_3;
    value_6 = 0;
    value_7 = 0;
    value_8 = *(uint32 *)((char *)&buffer_1[-1] + value_4);
    text_1 = (char *)buffer_1 + value_4;
    value_9 = value_5 + 4;
    value_10 = 0;
    text_2 = text_1;
    do {
        if (value_7) {
            if (value_19 >= 0x1C && value_7 == 4) {
                *(uint128 *)&vector_3.m256_f32[4] = 0u;
                memset(&vector_4, 0, sizeof(vector_4));
                *(uint128 *)vector_3.m256_f32 = value_8;
                br_aes_ct64_ortho((Vec128 *)&vector_3);
                br_aes_ct64_bitslice_Sbox((int64 *)&vector_3);
                br_aes_ct64_ortho((Vec128 *)&vector_3);
                value_8 = LOW32(vector_3.m256_f32[0]);
            }
        } else {
            *(uint128 *)&vector_3.m256_f32[4] = 0u;
            memset(&vector_4, 0, sizeof(vector_4));
            *(uint128 *)vector_3.m256_f32 = (uint32)__ROR4__(value_8, 8);
            br_aes_ct64_ortho((Vec128 *)&vector_3);
            br_aes_ct64_bitslice_Sbox((int64 *)&vector_3);
            br_aes_ct64_ortho((Vec128 *)&vector_3);
            value_8 = LOW32(vector_3.m256_f32[0]) ^ online_crypto_data_349e797[value_10];
        }
        value_8 ^= buffer_1[value_6];
        ++value_7;
        *(uint32 *)&text_2[4 * value_6] = value_8;
        value_11 = value_7 == value_18;
        if (value_7 == (uint32)value_18)
            value_7 = 0;
        ++value_6;
        value_10 += value_11;
    } while (value_9 != value_6);
    value_12 = (uint32)value_21;
    value_13 = value_22;
    value_14 = -4;
    do {
        value_15 = ((uint32)buffer_1[value_14 + 6] | ((uint64)(uint32)buffer_1[value_14 + 6] << 16)) & 0xFFFF0000FFFFLL;
        value_16 = ((uint32)buffer_1[value_14 + 7] | ((uint64)(uint32)buffer_1[value_14 + 7] << 16)) & 0xFFFF0000FFFFLL;
        value_17 = ((uint32)buffer_1[value_14 + 5] | ((uint64)(uint32)buffer_1[value_14 + 5] << 16)) & 0xFF000000FFLL |
                   ((((uint32)buffer_1[value_14 + 5] | ((uint64)(uint32)buffer_1[value_14 + 5] << 16)) & 0xFFFF0000FFFFLL) << 8) &
                       0xFF00FF00FF00FFLL |
                   ((value_16 << 16) | (value_16 << 8)) & 0xFF00FF00FF00FF00LL;
        *(uint64 *)&wide_1 = ((uint32)buffer_1[value_14 + 4] | ((uint64)(uint32)buffer_1[value_14 + 4] << 16)) & 0xFF000000FFLL |
                             ((((uint32)buffer_1[value_14 + 4] | ((uint64)(uint32)buffer_1[value_14 + 4] << 16)) & 0xFFFF0000FFFFLL) << 8) &
                                 0xFF00FF00FF00FFLL |
                             ((value_15 << 16) | (value_15 << 8)) & 0xFF00FF00FF00FF00LL;
        *((uint64 *)&wide_1 + 1) = wide_1;
        *(uint64 *)&wide_2 = wide_1;
        *((uint64 *)&wide_2 + 1) = wide_1;
        *(uint128 *)vector_3.m256_f32 = wide_1;
        *(uint128 *)&vector_3.m256_f32[4] = wide_2;
        *(uint64 *)&wide_1 = value_17;
        *((uint64 *)&wide_1 + 1) = value_17;
        *(uint64 *)&wide_2 = value_17;
        *((uint64 *)&wide_2 + 1) = value_17;
        *(uint128 *)vector_4.m256_f32 = wide_1;
        *(uint128 *)&vector_4.m256_f32[4] = wide_2;
        br_aes_ct64_ortho((Vec128 *)&vector_3);
        vector_1 = v256_punpcklqdq((Vec256)vector_3, (Vec256)vector_4);
        vector_2 = v256_punpckhqdq((Vec256)vector_3, (Vec256)vector_4);
        *(uint128 *)(value_13 + 4 * value_14 + 16) =
            *(uint128 *)&PUT_DOWN(v_pblendd(*(Vec128 *)vector_3.m256_f32, *(Vec128 *)vector_4.m256_f32, 12)) & online_crypto_block_ab8260 |
            *(uint128 *)&PUT_DOWN(v_palignr(*(Vec128 *)vector_4.m256_f32, *(Vec128 *)vector_3.m256_f32, 8)) & online_crypto_block_ab8070 |
            *(uint128 *)&vector_1.m256i_u64[2] & online_crypto_block_ab7910 |
            *(uint128 *)&vector_2.m256i_u64[2] & online_crypto_block_ab5940;
        value_14 += 4LL;
    } while (value_14 < value_12);
    return value_20;
}

// Expands the compact round keys.
int64 br_aes_ct64_skey_expand(uint64 arg_1, int arg_2, uint64 arg_3) {
    int value_1, value_8;
    int64 result, value_2, value_5, value_6, value_7, value_9;
    uint32 value_3;
    uint64 value_4;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11;
    bool value_10;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8;

    value_1 = 2 * arg_2;
    result = (uint32)(value_1 + 2);
    if (value_1 != -2) {
        result = (uint32)result;
        if ((uint32)(value_1 - 6) > 0x3FFFFFF8 || arg_1 < arg_3 + 8LL * (uint32)result && arg_3 < arg_1 + 32LL * (uint32)result) {
            value_2 = 0;
            value_3 = 0;
            do {
            LABEL_5:
                value_4 = *(uint64 *)(arg_3 + 8 * value_2++);
                *(uint64 *)(arg_1 + 8LL * value_3) = 15 * (value_4 & 0x1111111111111111LL);
                *(uint64 *)(arg_1 + 8LL * (value_3 + 1)) = 15 * ((value_4 >> 1) & 0x1111111111111111LL);
                *(uint64 *)(arg_1 + 8LL * (value_3 + 2)) = 15 * ((value_4 >> 2) & 0x1111111111111111LL);
                value_5 = value_3 + 3;
                value_3 += 4;
                *(uint64 *)(arg_1 + 8 * value_5) = 15 * ((value_4 >> 3) & 0x1111111111111111LL);
            } while ((uint32)result != value_2);
            return result;
        }
        value_6 = 0;
        value_2 = result & 0x7FFFFFFC;
        value_3 = 4 * value_2;
        value_7 = value_2;
        do {
            vector_1 = *(Vec256 *)(arg_3 + 2 * value_6);
            *(uint128 *)vector_2.m256i_i8 = *(uint128 *)vector_1.m256i_i8;
            value_8 = value_6;
            value_6 += 16;
            value_9 = value_8 & 0xFFFFFFF0;
            value_10 = value_7 == 4;
            value_7 -= 4;
            vector_3 = v256_psrlq(vector_1, 1);
            vector_4 = v256_psrlq(vector_1, 2);
            vector_5 = v256_psrlq(vector_1, 3);
            *(uint128 *)vector_6.m256i_i8 = *(uint128 *)vector_3.m256i_i8;
            *(uint128 *)&vector_6.m256i_u64[2] = *(uint128 *)vector_5.m256i_i8;
            *(uint128 *)&vector_2.m256i_u64[2] = *(uint128 *)vector_4.m256i_i8;
            vector_7 = v256_punpcklqdq(vector_1, vector_3);
            vector_8 = v256_punpcklqdq(vector_2, vector_6);
            vector_9 = v256_punpckhqdq(vector_2, vector_6);
            vector_10 = v256_perm2i128(v256_punpckhqdq(vector_1, vector_3), v256_punpckhqdq(vector_4, vector_5), 49);
            vector_11 = v256_perm2i128(vector_7, v256_punpcklqdq(vector_4, vector_5), 49);
            *(uint64 *)&wide_1 = vector_8.m256i_i64[0] & 0x1111111111111111LL;
            *((uint64 *)&wide_1 + 1) = vector_8.m256i_i64[1] & 0x1111111111111111LL;
            *(uint64 *)&wide_2 = vector_8.m256i_i64[2] & 0x1111111111111111LL;
            *((uint64 *)&wide_2 + 1) = vector_8.m256i_i64[3] & 0x1111111111111111LL;
            *(uint128 *)vector_5.m256i_i8 = wide_1;
            *(uint128 *)&vector_5.m256i_u64[2] = wide_2;
            *(uint64 *)&wide_3 = vector_9.m256i_i64[0] & 0x1111111111111111LL;
            *((uint64 *)&wide_3 + 1) = vector_9.m256i_i64[1] & 0x1111111111111111LL;
            *(uint64 *)&wide_4 = vector_9.m256i_i64[2] & 0x1111111111111111LL;
            *((uint64 *)&wide_4 + 1) = vector_9.m256i_i64[3] & 0x1111111111111111LL;
            *(uint128 *)vector_4.m256i_i8 = wide_3;
            *(uint128 *)&vector_4.m256i_u64[2] = wide_4;
            *(uint64 *)&wide_5 = vector_10.m256i_i64[0] & 0x1111111111111111LL;
            *((uint64 *)&wide_5 + 1) = vector_10.m256i_i64[1] & 0x1111111111111111LL;
            *(uint64 *)&wide_6 = vector_10.m256i_i64[2] & 0x1111111111111111LL;
            *((uint64 *)&wide_6 + 1) = vector_10.m256i_i64[3] & 0x1111111111111111LL;
            *(uint128 *)vector_10.m256i_i8 = wide_5;
            *(uint128 *)&vector_10.m256i_u64[2] = wide_6;
            *(uint64 *)&wide_7 = vector_11.m256i_i64[0] & 0x1111111111111111LL;
            *((uint64 *)&wide_7 + 1) = vector_11.m256i_i64[1] & 0x1111111111111111LL;
            *(uint64 *)&wide_8 = vector_11.m256i_i64[2] & 0x1111111111111111LL;
            *((uint64 *)&wide_8 + 1) = vector_11.m256i_i64[3] & 0x1111111111111111LL;
            *(uint128 *)vector_3.m256i_i8 = wide_7;
            *(uint128 *)&vector_3.m256i_u64[2] = wide_8;
            *(Vec256 *)(arg_1 + 8 * value_9) = v256_psubq(v256_psllq(vector_5, 4), vector_5);
            *(Vec256 *)(arg_1 + 8 * value_9 + 32) = v256_psubq(v256_psllq(vector_4, 4), vector_4);
            *(Vec256 *)(arg_1 + 8 * value_9 + 96) = v256_psubq(v256_psllq(vector_10, 4), vector_10);
            *(Vec256 *)(arg_1 + 8 * value_9 + 64) = v256_psubq(v256_psllq(vector_3, 4), vector_3);
        } while (!value_10);
        if ((uint32)value_2 != (uint32)result)
            goto LABEL_5;
    }
    return result;
}

// Sets up AES CBC encryption.
int64 br_aes_ct64_cbcenc_init(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    *(uint64 *)arg_1 = &online_crypto_data_a3aeb8;
    result = br_aes_ct64_keysched(arg_1 + 8, arg_2, arg_3);
    AT(uint32, arg_1, 248) = result;
    return result;
}

// Encrypts in CBC mode.
int64 br_aes_ct64_cbcenc_run(int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, double amount_1, double amount_2) {
    int value_1;
    int64 value_2, value_3, value_4, result, value_5, value_6;
    Vec128 vector_1;
    uint8 buffer_1[960];
    Vec128 buffer_2[2];
    uint64 buffer_3[4];
    Vec128 buffer_4[4];

    value_1 = AT(uint32, arg_1, 248);
    value_5 = arg_1;
    br_aes_ct64_skey_expand(buffer_1, value_1, arg_1 + 8);
    value_6 = arg_2;
    br_range_dec32le(&vector_1, 4u, arg_2);
    if (arg_4) {
        value_2 = arg_4;
        value_3 = 0;
        do {
            value_4 = value_2;
            buffer_4[0] = (Vec128)(AT(uint128, arg_3, value_3) ^ *(uint128 *)&vector_1);
            ((uint64 (*)())br_aes_ct64_interleave_in)(buffer_2, buffer_3, buffer_4, *(double *)buffer_4[0].m128i_i64, amount_2);
            br_aes_ct64_ortho(buffer_2);
            br_aes_ct64_bitslice_encrypt(AT(uint32, value_5, 248), buffer_1, buffer_2);
            br_aes_ct64_ortho(buffer_2);
            br_aes_ct64_interleave_out(buffer_4, buffer_2[0].m128i_u64[0], buffer_3[0]);
            amount_2 = *(double *)buffer_4[0].m128i_i64;
            value_2 = value_4;
            vector_1 = buffer_4[0];
            AT(Vec128, arg_3, value_3) = buffer_4[0];
            value_3 += 16;
        } while (value_4 != value_3);
    }
    br_range_enc32le(value_6, &vector_1, 4u);
    return result;
}

// Sets up AES CTR mode.
int64 br_aes_ct64_ctr_init(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    *(uint64 *)arg_1 = &online_crypto_data_a3aed8;
    result = br_aes_ct64_keysched(arg_1 + 8, arg_2, arg_3);
    AT(uint32, arg_1, 248) = result;
    return result;
}

// Encrypts or decrypts in CTR mode.
int64 br_aes_ct64_ctr_run(int64 arg_1, int64 arg_2, uint32 arg_3, int64 arg_4, uint64 arg_5) {
    int value_1;
    double amount_1, amount_2;
    uint32 value_2;
    int64 value_3, value_4, value_7, value_8, value_18, value_20, value_21, value_30, value_31;
    int128 wide_1, wide_2, wide_3, wide_4, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14, wide_15;
    uint128 wide_5, wide_6, wide_7, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23;
    uint64 value_5, value_6, value_9, value_10, value_11, value_12, value_13, value_14, value_15, value_16, value_17, value_19, value_22,
        value_23;
    uint64 value_24, value_25, value_26, value_27, value_28, value_29;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6;
    Vec128 vector_7;
    Vec256 *pointer_1;
    uint8 buffer_1[960];

    value_1 = AT(uint32, arg_1, 248);
    value_21 = arg_1;
    br_aes_ct64_skey_expand(buffer_1, value_1, arg_1 + 8);
    br_range_dec32le(&vector_1, 3u, arg_2);
    vector_1.m256_f32[6] = vector_1.m256_f32[2];
    *(uint64 *)&vector_1.m256_f32[4] = *(uint64 *)vector_1.m256_f32;
    *(uint64 *)vector_2.m256_f32 = *(uint64 *)vector_1.m256_f32;
    vector_2.m256_f32[2] = vector_1.m256_f32[2];
    *(uint64 *)&vector_2.m256_f32[4] = *(uint64 *)vector_1.m256_f32;
    vector_2.m256_f32[6] = vector_1.m256_f32[2];
    if (arg_5) {
        value_30 = arg_4;
        value_31 = 0;
        value_22 = arg_5;
        value_29 = arg_5;
        while (1) {
            amount_1 = *(double *)vector_1.m256_f32;
            amount_2 = *(double *)vector_2.m256_f32;
            vector_5 = vector_1;
            vector_6 = vector_2;
            LOW32(vector_5.m256_f32[3]) = swap_bytes32(arg_3);
            LOW32(vector_5.m256_f32[7]) = swap_bytes32(arg_3 + 1);
            LOW32(vector_6.m256_f32[3]) = swap_bytes32(arg_3 + 2);
            LOW32(vector_6.m256_f32[7]) = swap_bytes32(arg_3 + 3);
            ((uint64 (*)())br_aes_ct64_interleave_in)(&vector_7, &value_25, &vector_5, *(double *)vector_1.m256_f32,
                                                      *(double *)vector_2.m256_f32);
            ((uint64 (*)())br_aes_ct64_interleave_in)(&vector_7.m128i_u64[1], &value_26, &vector_5.m256_f32[4], amount_1, amount_2);
            ((uint64 (*)())br_aes_ct64_interleave_in)(&value_23, &value_27, &vector_6, amount_1, amount_2);
            ((uint64 (*)())br_aes_ct64_interleave_in)(&value_24, &value_28, &vector_6.m256_f32[4], amount_1, amount_2);
            br_aes_ct64_ortho(&vector_7);
            br_aes_ct64_bitslice_encrypt(AT(uint32, value_21, 248), buffer_1, &vector_7);
            br_aes_ct64_ortho(&vector_7);
            br_aes_ct64_interleave_out((Vec128 *)&vector_5, vector_7.m128i_u64[0], value_25);
            br_aes_ct64_interleave_out((Vec128 *)&vector_5.m256_f32[4], vector_7.m128i_u64[1], value_26);
            br_aes_ct64_interleave_out((Vec128 *)&vector_6, value_23, value_27);
            br_aes_ct64_interleave_out((Vec128 *)&vector_6.m256_f32[4], value_24, value_28);
            br_range_enc32le(&vector_3, &vector_5, 0x10u);
            value_2 = value_29;
            if (value_29 < 0x41)
                break;
            value_3 = value_30;
            value_4 = value_31;
            value_29 -= 64LL;
            arg_3 += 4;
            wide_1 = AT(uint128, value_30, value_31);
            wide_2 = *(uint128 *)(value_30 + value_31 + 16);
            wide_3 = *(uint128 *)(value_30 + value_31 + 32);
            wide_4 = *(uint128 *)(value_30 + value_31 + 48);
            wide_5 = JOIN128(*((uint64 *)&wide_2 + 1), *(uint64 *)(value_30 + value_31 + 16)) ^ *(uint128 *)&vector_3.m256_f32[4];
            wide_7 = JOIN128(*((uint64 *)&wide_4 + 1), *(uint64 *)(value_30 + value_31 + 48)) ^ *(uint128 *)&vector_4.m256_f32[4];
            wide_6 = JOIN128(*((uint64 *)&wide_3 + 1), *(uint64 *)(value_30 + value_31 + 32)) ^ *(uint128 *)vector_4.m256_f32;
            AT(uint128, value_30, value_31) =
                JOIN128(*((uint64 *)&wide_1 + 1), AT(uint64, value_30, value_31)) ^ *(uint128 *)vector_3.m256_f32;
            *(uint128 *)(value_3 + value_4 + 16) = wide_5;
            *(uint128 *)(value_3 + value_4 + 32) = wide_6;
            *(uint128 *)(value_3 + value_4 + 48) = wide_7;
            value_31 = value_4 + 64;
        }
        value_5 = value_22;
        value_6 = 0;
        value_7 = value_30;
        value_8 = value_31;
        if (value_22 >= 0x40)
            value_6 = value_22 - 64;
        value_9 = (value_6 + 63) & 0xFFFFFFFFFFFFFFC0LL;
        value_10 = value_22 - value_9;
        if (value_22 - value_9 < 8) {
            value_11 = value_29;
            pointer_1 = &vector_3;
            value_12 = value_31 + value_30;
            goto LABEL_18;
        }
        if (value_10 >= 0x80) {
            value_14 = 0;
            value_13 = value_10 & 0xFFFFFFFFFFFFFF80LL;
            do {
                value_15 = value_7 + value_14;
                wide_8 = *(uint128 *)(value_8 + value_7 + value_14);
                wide_9 = *(uint128 *)(value_8 + value_7 + value_14 + 16);
                wide_10 = *(uint128 *)(value_8 + value_7 + value_14 + 32);
                wide_11 = *(uint128 *)(value_8 + value_7 + value_14 + 48);
                wide_12 = *(uint128 *)(value_8 + value_7 + value_14 + 64);
                wide_13 = *(uint128 *)(value_8 + value_7 + value_14 + 80);
                wide_14 = *(uint128 *)(value_8 + value_7 + value_14 + 96);
                wide_15 = *(uint128 *)(value_8 + value_7 + value_14 + 112);
                wide_17 = JOIN128(*((uint64 *)&wide_9 + 1), *(uint64 *)(value_8 + value_7 + value_14 + 16)) ^
                          *(uint128 *)&vector_3.m256_f32[value_14 / 4 + 4];
                wide_16 = JOIN128(*((uint64 *)&wide_8 + 1), *(uint64 *)(value_8 + value_7 + value_14)) ^
                          *(uint128 *)&vector_3.m256_f32[value_14 / 4];
                wide_19 = JOIN128(*((uint64 *)&wide_11 + 1), *(uint64 *)(value_8 + value_7 + value_14 + 48)) ^
                          *(uint128 *)&vector_4.m256_f32[value_14 / 4 + 4];
                wide_18 = JOIN128(*((uint64 *)&wide_10 + 1), *(uint64 *)(value_8 + value_7 + value_14 + 32)) ^
                          *(uint128 *)&vector_4.m256_f32[value_14 / 4];
                wide_21 = JOIN128(*((uint64 *)&wide_13 + 1), *(uint64 *)(value_8 + value_7 + value_14 + 80)) ^
                          *(uint128 *)&vector_5.m256_f32[value_14 / 4 + 4];
                wide_20 = JOIN128(*((uint64 *)&wide_12 + 1), *(uint64 *)(value_8 + value_7 + value_14 + 64)) ^
                          *(uint128 *)&vector_5.m256_f32[value_14 / 4];
                wide_23 = JOIN128(*((uint64 *)&wide_15 + 1), *(uint64 *)(value_8 + value_7 + value_14 + 112)) ^
                          *(uint128 *)&vector_6.m256_f32[value_14 / 4 + 4];
                wide_22 = JOIN128(*((uint64 *)&wide_14 + 1), *(uint64 *)(value_8 + value_7 + value_14 + 96)) ^
                          *(uint128 *)&vector_6.m256_f32[value_14 / 4];
                value_14 += 128LL;
                AT(uint128, value_8, value_15) = wide_16;
                *(uint128 *)(value_8 + value_15 + 16) = wide_17;
                *(uint128 *)(value_8 + value_15 + 32) = wide_18;
                *(uint128 *)(value_8 + value_15 + 48) = wide_19;
                *(uint128 *)(value_8 + value_15 + 64) = wide_20;
                *(uint128 *)(value_8 + value_15 + 80) = wide_21;
                *(uint128 *)(value_8 + value_15 + 96) = wide_22;
                *(uint128 *)(value_8 + value_15 + 112) = wide_23;
            } while (value_13 != value_14);
            if (value_10 == value_13)
                goto LABEL_20;
            if ((value_10 & 0x78) == 0) {
                pointer_1 = (Vec256 *)((char *)&vector_3 + value_13);
                value_12 = value_8 + value_13 + value_7;
                value_11 = value_5 - value_13 - value_8;
            LABEL_18:
                value_20 = 0;
                do {
                    AT(uint8, value_12, value_20) ^= *((uint8 *)pointer_1->m256_f32 + value_20);
                    ++value_20;
                } while (value_11 != value_20);
            LABEL_20:
                arg_3 += value_2 >> 4;
                return arg_3;
            }
        } else {
            value_13 = 0;
        }
        value_16 = value_5 & 7;
        value_17 = value_10 - value_16;
        pointer_1 = (Vec256 *)((char *)&vector_3 + value_17);
        value_12 = value_17 + value_7 + value_8;
        value_11 = value_16 + value_9 - value_8;
        do {
            value_18 = *(uint64 *)((char *)vector_3.m256_f32 + value_13);
            value_19 = value_7 + value_13;
            value_13 += 8LL;
            AT(uint64, value_8, value_19) ^= value_18;
        } while (value_17 != value_13);
        if (!value_16)
            goto LABEL_20;
        goto LABEL_18;
    }
    return arg_3;
}

// Sets up the combined CTR and CBC-MAC code.
int64 br_aes_ct64_ctrcbc_init(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    *(uint64 *)arg_1 = &online_crypto_data_a3aef8;
    result = br_aes_ct64_keysched(arg_1 + 8, arg_2, arg_3);
    AT(uint32, arg_1, 248) = result;
    return result;
}

// CTR encryption for CCM.
uint64 br_aes_ct64_ctrcbc_ctr(int64 arg_1, Vec128 *pointer_1, uint128 *pointer_2, uint64 arg_2) {
    int value_1, value_9;
    uint64 result, value_2, value_3, value_4, value_13, value_15, value_16, value_17, value_19, value_21, value_22, value_23, value_24,
        value_25;
    uint64 value_26, value_27;
    uint128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    uint128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23;
    uint32 value_5, value_6, value_7, value_8, value_10, value_11, value_12;
    char value_14;
    int64 value_18, value_20;
    Vec256 vector_1, vector_2, vector_3;
    Vec128 s, vector_4, vector_5, vector_6;
    Vec256 vector_7, vector_8, vector_9;
    uint128 *pointer_3;
    uint128 *pointer_4;
    Vec256 *pointer_5;
    uint128 *pointer_6;
    uint64 buffer_1[120];
    uint8 buffer_2[8];
    Vec128 *pointer_7;
    uint128 *pointer_8;

    value_1 = AT(uint32, arg_1, 248);
    value_20 = arg_1;
    result = br_aes_ct64_skey_expand(buffer_1, value_1, arg_1 + 8);
    wide_1 = *(uint128 *)&PUT_DOWN(v_psllvd(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab93b0), (Vec128)online_crypto_block_ab76f0)) |
             *(uint128 *)&PUT_DOWN(v_psllvd(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab8270), (Vec128)online_crypto_block_ab83d0));
    wide_2 = wide_1 | *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_1, (Vec128)online_crypto_block_ab7d40)) |
             *(uint128 *)&PUT_DOWN(v_psrld(*pointer_1, 24));
    *(uint128 *)vector_9.m256_f32 = wide_2;
    if (arg_2) {
        pointer_8 = pointer_2;
        pointer_7 = pointer_1;
        value_21 = arg_2;
        while (1) {
            value_19 = arg_2;
            value_2 = arg_2 >> 2;
            if (arg_2 >= 0x40)
                LOW32(value_2) = 16;
            if ((int)value_2 <= 0) {
                LOW32(value_4) = 0;
            } else {
                value_3 = (uint32)value_2;
                value_4 = 0;
                value_5 = LOW32(vector_9.m256_f32[3]);
                value_6 = LOW32(vector_9.m256_f32[0]);
                value_7 = LOW32(vector_9.m256_f32[1]);
                value_8 = LOW32(vector_9.m256_f32[2]);
                value_9 = -2 - LOW32(vector_9.m256_f32[3]);
                do {
                    s.m128i_i32[value_4] = swap_bytes32(value_6);
                    value_10 = value_6;
                    s.m128i_i32[value_4 + 1] = swap_bytes32(value_7);
                    s.m128i_i32[value_4 + 2] = swap_bytes32(value_8);
                    s.m128i_i32[value_4 + 3] = swap_bytes32(value_5);
                    value_11 = value_5++ & value_9;
                    value_12 = value_11 >> 31;
                    value_8 += value_12;
                    if (value_8)
                        value_12 = 0;
                    value_7 += value_12;
                    if (value_7)
                        value_12 = 0;
                    value_4 += 4LL;
                    --value_9;
                    value_6 = value_10 + value_12;
                } while (value_4 < value_3);
                LOW32(wide_2) = value_6;
                DWORD1(wide_2) = value_7;
                DWORD2(wide_2) = value_8;
                HIGH32(wide_2) = value_5;
                *(uint128 *)vector_9.m256_f32 = wide_2;
            }
            memset((char *)&s + 4 * (uint32)value_4, 0, 4LL * (16 - (int)value_4));
            ((uint64 (*)())br_aes_ct64_interleave_in)(&vector_9.m256_f32[4], &value_24, &s, *(double *)&wide_2, *(double *)&wide_1);
            ((uint64 (*)())br_aes_ct64_interleave_in)(&vector_9.m256_f32[6], &value_25, &vector_4, *(double *)&wide_2, *(double *)&wide_1);
            ((uint64 (*)())br_aes_ct64_interleave_in)(&value_22, &value_26, &vector_5, *(double *)&wide_2, *(double *)&wide_1);
            ((uint64 (*)())br_aes_ct64_interleave_in)(&value_23, &value_27, &vector_6, *(double *)&wide_2, *(double *)&wide_1);
            br_aes_ct64_ortho((Vec128 *)&vector_9.m256_f32[4]);
            br_aes_ct64_bitslice_encrypt(AT(uint32, value_20, 248), buffer_1, (Vec256 *)&vector_9.m256_f32[4]);
            br_aes_ct64_ortho((Vec128 *)&vector_9.m256_f32[4]);
            br_aes_ct64_interleave_out(&s, *(uint64 *)&vector_9.m256_f32[4], value_24);
            br_aes_ct64_interleave_out(&vector_4, *(uint64 *)&vector_9.m256_f32[6], value_25);
            br_aes_ct64_interleave_out(&vector_5, value_22, value_26);
            br_aes_ct64_interleave_out(&vector_6, value_23, value_27);
            br_range_enc32le(&vector_7, &s, 0x10u);
            value_13 = value_19;
            if (value_19 < 0x41)
                break;
            pointer_3 = pointer_8;
            arg_2 = value_19 - 64;
            wide_3 = *pointer_8;
            wide_4 = pointer_8[1];
            wide_5 = pointer_8[2];
            wide_6 = pointer_8[3];
            wide_7 = JOIN128(*((uint64 *)&wide_4 + 1), *((uint64 *)pointer_8 + 2)) ^ *(uint128 *)&vector_7.m256_f32[4];
            *(uint64 *)&wide_2 = *(uint64 *)pointer_8 ^ *(uint64 *)vector_7.m256_f32;
            wide_8 = JOIN128(*((uint64 *)&wide_6 + 1), *((uint64 *)pointer_8 + 6)) ^ *(uint128 *)&vector_8.m256_f32[4];
            wide_1 = JOIN128(*((uint64 *)&wide_5 + 1), *((uint64 *)pointer_8 + 4)) ^ *(uint128 *)vector_8.m256_f32;
            *pointer_8 = JOIN128(*((uint64 *)&wide_3 + 1), *(uint64 *)pointer_8) ^ *(uint128 *)vector_7.m256_f32;
            pointer_3[1] = wide_7;
            pointer_3[2] = wide_1;
            pointer_3[3] = wide_8;
            pointer_8 = pointer_3 + 4;
        }
        value_14 = value_21;
        value_15 = 0;
        if (value_21 >= 0x40)
            value_15 = value_21 - 64;
        result = value_21 - ((value_15 + 63) & 0xFFFFFFFFFFFFFFC0LL);
        if (result < 8) {
            pointer_4 = pointer_8;
            pointer_1 = pointer_7;
            pointer_5 = &vector_7;
            goto LABEL_29;
        }
        pointer_1 = pointer_7;
        pointer_6 = pointer_8;
        if (result >= 0x80) {
            value_17 = 0;
            value_16 = result & 0xFFFFFFFFFFFFFF80LL;
            do {
                wide_9 = pointer_6[value_17 / 0x10];
                wide_10 = pointer_6[value_17 / 0x10 + 1];
                wide_11 = pointer_6[value_17 / 0x10 + 2];
                wide_12 = pointer_6[value_17 / 0x10 + 3];
                wide_13 = pointer_6[value_17 / 0x10 + 4];
                wide_14 = pointer_6[value_17 / 0x10 + 5];
                wide_15 = pointer_6[value_17 / 0x10 + 6];
                wide_16 = pointer_6[value_17 / 0x10 + 7];
                wide_17 = JOIN128(*((uint64 *)&wide_10 + 1), *(uint64 *)&pointer_6[value_17 / 0x10 + 1]) ^
                          *(uint128 *)&vector_7.m256_f32[value_17 / 4 + 4];
                wide_19 = JOIN128(*((uint64 *)&wide_12 + 1), *(uint64 *)&pointer_6[value_17 / 0x10 + 3]) ^
                          *(uint128 *)&vector_8.m256_f32[value_17 / 4 + 4];
                wide_18 = JOIN128(*((uint64 *)&wide_11 + 1), *(uint64 *)&pointer_6[value_17 / 0x10 + 2]) ^
                          *(uint128 *)&vector_8.m256_f32[value_17 / 4];
                wide_21 = JOIN128(*((uint64 *)&wide_14 + 1), *(uint64 *)&pointer_6[value_17 / 0x10 + 5]) ^
                          *(uint128 *)((char *)&value_20 + value_17);
                wide_20 = JOIN128(*((uint64 *)&wide_13 + 1), *(uint64 *)&pointer_6[value_17 / 0x10 + 4]) ^ *(uint128 *)&buffer_2[value_17];
                wide_23 = JOIN128(*((uint64 *)&wide_16 + 1), *(uint64 *)&pointer_6[value_17 / 0x10 + 7]) ^
                          *(uint128 *)&vector_9.m256_f32[value_17 / 4 + 4];
                wide_22 = JOIN128(*((uint64 *)&wide_15 + 1), *(uint64 *)&pointer_6[value_17 / 0x10 + 6]) ^
                          *(uint128 *)&vector_9.m256_f32[value_17 / 4];
                pointer_6[value_17 / 0x10] = JOIN128(*((uint64 *)&wide_9 + 1), *(uint64 *)&pointer_6[value_17 / 0x10]) ^
                                             *(uint128 *)&vector_7.m256_f32[value_17 / 4];
                pointer_6[value_17 / 0x10 + 1] = wide_17;
                pointer_6[value_17 / 0x10 + 2] = wide_18;
                pointer_6[value_17 / 0x10 + 3] = wide_19;
                pointer_6[value_17 / 0x10 + 4] = wide_20;
                pointer_6[value_17 / 0x10 + 5] = wide_21;
                pointer_6[value_17 / 0x10 + 6] = wide_22;
                pointer_6[value_17 / 0x10 + 7] = wide_23;
                value_17 += 128LL;
            } while (value_16 != value_17);
            if (result == value_16)
                goto LABEL_31;
            if ((result & 0x78) == 0) {
                pointer_5 = (Vec256 *)((char *)&vector_7 + value_16);
                value_13 -= value_16;
                pointer_4 = (uint128 *)((char *)pointer_6 + value_16);
            LABEL_29:
                result = 0;
                do {
                    *((uint8 *)pointer_4 + result) ^= *((uint8 *)pointer_5->m256_f32 + result);
                    ++result;
                } while (value_13 != result);
                goto LABEL_31;
            }
        } else {
            value_16 = 0;
        }
        value_18 = value_14 & 7;
        result -= value_18;
        pointer_5 = (Vec256 *)((char *)&vector_7 + result);
        pointer_4 = (uint128 *)((char *)pointer_6 + result);
        value_13 -= result;
        do {
            *(uint64 *)((char *)pointer_6 + value_16) ^= *(uint64 *)((char *)vector_7.m256_f32 + value_16);
            value_16 += 8LL;
        } while (result != value_16);
        if (value_18)
            goto LABEL_29;
    }
LABEL_31:
    *(Vec128 *)vector_1.m256i_i8 = v_pshufd(*(Vec128 *)vector_9.m256_f32, 80);
    vector_1.m256i_i64[2] = 0;
    vector_1.m256i_i64[3] = 0;
    *(Vec128 *)vector_2.m256i_i8 = v_pshufd(*(Vec128 *)vector_9.m256_f32, 250);
    vector_2.m256i_i64[2] = 0;
    vector_2.m256i_i64[3] = 0;
    vector_3 = v256_packusdw(v256_pshufb(v256_permq(vector_1, 80), (Vec256)online_crypto_block_aecf00),
                             v256_pshufb(v256_permq(vector_2, 80), (Vec256)online_crypto_block_aecf00));
    *pointer_1 = v_pshufd(v_packuswb(*(Vec128 *)vector_3.m256i_i8, *(Vec128 *)&vector_3.m256i_u64[2]), 216);
    return result;
}

// CBC-MAC over blocks.
uint128 *br_aes_ct64_ctrcbc_mac(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3) {
    Vec128 vector_1, vector_4;
    int64 value_1, value_2, value_3;
    Vec256 vector_2, vector_3;
    uint128 *result;
    uint8 buffer_1[960];
    uint128 *pointer_2;

    br_aes_ct64_skey_expand(buffer_1, *((uint32 *)pointer_1 + 62), (uint64)pointer_1 + 8);
    vector_1 = *(Vec128 *)arg_1;
    pointer_2 = (uint128 *)arg_1;
    memset(&vector_3, 0, sizeof(vector_3));
    memset(&vector_2, 0, sizeof(vector_2));
    if (arg_3) {
        value_2 = arg_2;
        value_1 = 0;
        value_3 = arg_3;
        do {
            vector_4 = (Vec128)(*(uint128 *)&vector_1 ^ AT(uint128, value_2, value_1));
            ((uint64 (*)())br_aes_ct64_interleave_in)(&vector_2, &vector_3, &vector_4, *(double *)vector_4.m128i_i64, 0.0);
            br_aes_ct64_ortho((Vec128 *)&vector_2);
            br_aes_ct64_bitslice_encrypt(*((uint32 *)pointer_1 + 62), buffer_1, &vector_2);
            br_aes_ct64_ortho((Vec128 *)&vector_2);
            br_aes_ct64_interleave_out(&vector_4, *(uint64 *)vector_2.m256_f32, *(uint64 *)vector_3.m256_f32);
            vector_1 = vector_4;
            value_1 += 16;
        } while (value_3 != value_1);
    }
    result = pointer_2;
    *pointer_2 = AS(uint128, vector_1);
    return result;
}

// Encrypts in CTR mode and updates the CBC-MAC.
void br_aes_ct64_ctrcbc_encrypt(int64 arg_1, Vec128 *pointer_1, Vec128 *pointer_2, uint128 *pointer_3, int64 arg_2) {
    Vec128 vector_1, vector_2, vector_3, vector_7, vector_10, vector_11;
    uint32 value_1, value_2, value_3, value_4, value_6, value_8, value_9, value_10;
    int128 wide_1, wide_2;
    int value_5, value_7;
    int64 i, value_11, value_12, value_13, value_14, value_15;
    Vec256 vector_4, vector_5, vector_6;
    Vec256 vector_8, vector_9;
    int32 value_16;
    Vec128 *pointer_4;
    uint8 buffer_1[960];
    Vec128 *pointer_5;
    Vec128 *pointer_6;
    uint128 *pointer_7;

    pointer_4 = pointer_1;
    br_aes_ct64_skey_expand(buffer_1, AT(uint32, arg_1, 248), arg_1 + 8);
    vector_1 = *pointer_2;
    vector_2 = (Vec128)(*(uint128 *)&PUT_DOWN(
                            v_psllvd(v_pshufb(*pointer_4, (Vec128)online_crypto_block_ab93b0), (Vec128)online_crypto_block_ab76f0)) |
                        *(uint128 *)&PUT_DOWN(
                            v_psllvd(v_pshufb(*pointer_4, (Vec128)online_crypto_block_ab8270), (Vec128)online_crypto_block_ab83d0)) |
                        *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_4, (Vec128)online_crypto_block_ab7d40)) |
                        *(uint128 *)&PUT_DOWN(v_psrld(*pointer_4, 24)));
    memset(&vector_9, 0, sizeof(vector_9));
    memset(&vector_8, 0, sizeof(vector_8));
    if (arg_2) {
        pointer_7 = pointer_3;
        value_13 = arg_1;
        pointer_5 = pointer_2;
        pointer_6 = pointer_1;
        value_14 = arg_2;
        vector_7 = vector_1;
        vector_10.m128i_i64[0] = JOIN64(swap_bytes32(vector_2.m128i_u32[1]), swap_bytes32(vector_2.m128i_u32[0]));
        vector_10.m128i_i64[1] = JOIN64(swap_bytes32(vector_2.m128i_u32[3]), swap_bytes32(vector_2.m128i_u32[2]));
        value_15 = vector_2.m128i_u32[3];
        vector_11 = vector_1;
        value_1 = (vector_2.m128i_i32[3] & (uint32)(-2 - vector_2.m128i_i32[3])) >> 31;
        value_2 = value_1 + vector_2.m128i_i32[2];
        if (value_1 + vector_2.m128i_i32[2])
            value_1 = 0;
        value_3 = value_1 + vector_2.m128i_i32[1];
        if (value_1 + vector_2.m128i_i32[1])
            value_1 = 0;
        value_16 = value_3;
        value_4 = vector_2.m128i_i32[0] + value_1;
        ((uint64 (*)())br_aes_ct64_interleave_in)(&vector_8, &vector_9, &vector_10, *(double *)vector_2.m128i_i64, 0.0);
        ((uint64 (*)())br_aes_ct64_interleave_in)(&vector_8.m256_f32[2], &vector_9.m256_f32[2], &vector_11, *(double *)vector_2.m128i_i64,
                                                  0.0);
        br_aes_ct64_ortho((Vec128 *)&vector_8);
        br_aes_ct64_bitslice_encrypt(AT(uint32, value_13, 248), buffer_1, &vector_8);
        br_aes_ct64_ortho((Vec128 *)&vector_8);
        br_aes_ct64_interleave_out(&vector_10, *(uint64 *)vector_8.m256_f32, *(uint64 *)vector_9.m256_f32);
        br_aes_ct64_interleave_out(&vector_11, *(uint64 *)&vector_8.m256_f32[2], *(uint64 *)&vector_9.m256_f32[2]);
        wide_1 = *(uint128 *)&vector_10 ^ *pointer_7;
        *pointer_7 = wide_1;
        vector_3 = (Vec128)(wide_1 ^ *(uint128 *)&vector_7);
        if (value_14 == 16) {
            value_15 = (uint32)(value_15 + 1);
        } else {
            value_12 = 0;
            value_14 -= 32;
            value_5 = -3 - value_15;
            for (i = (uint32)(value_15 + 2);; i = (uint32)(value_15 + 1)) {
                value_6 = value_4;
                value_7 = value_5;
                value_15 = i;
                vector_10.m128i_i64[0] = JOIN64(swap_bytes32(value_16), swap_bytes32(value_4));
                vector_10.m128i_i64[1] = JOIN64(swap_bytes32(i - 1), swap_bytes32(value_2));
                vector_11 = vector_3;
                value_8 = (value_5 & (uint32)(i - 1)) >> 31;
                value_9 = value_8 + value_2;
                if (value_9)
                    value_8 = 0;
                vector_7.m128i_i32[0] = value_9;
                value_10 = value_8 + value_16;
                if (value_8 + value_16)
                    value_8 = 0;
                value_16 = value_10;
                value_4 = value_6 + value_8;
                ((uint64 (*)())br_aes_ct64_interleave_in)(&vector_8, &vector_9, &vector_10, *(double *)vector_3.m128i_i64, 0.0);
                ((uint64 (*)())br_aes_ct64_interleave_in)(&vector_8.m256_f32[2], &vector_9.m256_f32[2], &vector_11,
                                                          *(double *)vector_3.m128i_i64, 0.0);
                br_aes_ct64_ortho((Vec128 *)&vector_8);
                br_aes_ct64_bitslice_encrypt(AT(uint32, value_13, 248), buffer_1, &vector_8);
                br_aes_ct64_ortho((Vec128 *)&vector_8);
                br_aes_ct64_interleave_out(&vector_10, *(uint64 *)vector_8.m256_f32, *(uint64 *)vector_9.m256_f32);
                br_aes_ct64_interleave_out(&vector_11, *(uint64 *)&vector_8.m256_f32[2], *(uint64 *)&vector_9.m256_f32[2]);
                value_11 = value_12;
                wide_2 = *(uint128 *)&vector_10 ^ *(uint128 *)((char *)pointer_7 + value_12 + 16);
                *(uint128 *)((char *)pointer_7 + value_12 + 16) = wide_2;
                vector_3 = (Vec128)(wide_2 ^ *(uint128 *)&vector_11);
                if (value_14 == value_11)
                    break;
                value_2 = vector_7.m128i_i32[0];
                value_12 = value_11 + 16;
                value_5 = value_7 - 1;
            }
            value_2 = vector_7.m128i_i32[0];
        }
        vector_10 = vector_3;
        ((uint64 (*)())br_aes_ct64_interleave_in)(&vector_8, &vector_9, &vector_10, *(double *)vector_3.m128i_i64, 0.0);
        br_aes_ct64_ortho((Vec128 *)&vector_8);
        br_aes_ct64_bitslice_encrypt(AT(uint32, value_13, 248), buffer_1, &vector_8);
        br_aes_ct64_ortho((Vec128 *)&vector_8);
        br_aes_ct64_interleave_out(&vector_10, *(uint64 *)vector_8.m256_f32, *(uint64 *)vector_9.m256_f32);
        vector_2.m128i_i32[0] = value_4;
        vector_2.m128i_i32[1] = value_16;
        vector_1 = vector_10;
        pointer_4 = pointer_6;
        pointer_2 = pointer_5;
        vector_2.m128i_i32[2] = value_2;
        vector_2.m128i_i32[3] = value_15;
    }
    *(Vec128 *)vector_4.m256i_i8 = v_pshufd(vector_2, 80);
    vector_4.m256i_i64[2] = 0;
    vector_4.m256i_i64[3] = 0;
    *(Vec128 *)vector_5.m256i_i8 = v_pshufd(vector_2, 250);
    vector_5.m256i_i64[2] = 0;
    vector_5.m256i_i64[3] = 0;
    vector_6 = v256_packusdw(v256_pshufb(v256_permq(vector_4, 80), (Vec256)online_crypto_block_aecf00),
                             v256_pshufb(v256_permq(vector_5, 80), (Vec256)online_crypto_block_aecf00));
    *pointer_4 = v_pshufd(v_packuswb(*(Vec128 *)vector_6.m256i_i8, *(Vec128 *)&vector_6.m256i_u64[2]), 216);
    *pointer_2 = vector_1;
}

// Updates the CBC-MAC and decrypts in CTR mode.
int64 br_aes_ct64_ctrcbc_decrypt(int64 arg_1, Vec128 *pointer_1, Vec128 *pointer_2, int64 arg_2, int64 arg_3) {
    int64 result, value_6, value_12, value_13, value_14;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5;
    uint32 value_1, value_2, value_3, value_4, value_8, value_10, value_11, value_15, value_16, value_18;
    int32 value_5;
    int value_7, value_9, value_17;
    Vec256 vector_6, vector_7, vector_8, vector_9, vector_10, vector_13;
    Vec256 vector_11, vector_12;
    Vec128 *pointer_3;
    uint8 buffer_1[960];
    Vec128 *pointer_4;
    Vec128 *pointer_5;

    pointer_3 = pointer_1;
    result = br_aes_ct64_skey_expand(buffer_1, AT(uint32, arg_1, 248), arg_1 + 8);
    vector_1 = (Vec128)(*(uint128 *)&PUT_DOWN(
                            v_psllvd(v_pshufb(*pointer_3, (Vec128)online_crypto_block_ab93b0), (Vec128)online_crypto_block_ab76f0)) |
                        *(uint128 *)&PUT_DOWN(
                            v_psllvd(v_pshufb(*pointer_3, (Vec128)online_crypto_block_ab8270), (Vec128)online_crypto_block_ab83d0)) |
                        *(uint128 *)&PUT_DOWN(v_pshufb(*pointer_3, (Vec128)online_crypto_block_ab7d40)) |
                        *(uint128 *)&PUT_DOWN(v_psrld(*pointer_3, 24)));
    vector_2 = *pointer_2;
    memset(&vector_12, 0, sizeof(vector_12));
    memset(&vector_11, 0, sizeof(vector_11));
    if (arg_3) {
        value_14 = arg_2;
        value_12 = arg_3;
        value_1 = vector_1.m128i_u32[3];
        pointer_5 = pointer_1;
        value_2 = vector_1.m128i_i32[0];
        value_3 = vector_1.m128i_u32[1];
        value_4 = vector_1.m128i_u32[2];
        LOW32(result) = vector_2.m128i_i32[0];
        value_5 = vector_2.m128i_i32[3];
        pointer_4 = pointer_2;
        vector_3 = v_pshufd(vector_2, 233);
        value_6 = 0;
        value_13 = arg_1;
        value_7 = -2 - vector_1.m128i_i32[3];
        do {
            vector_13.m256i_i64[0] = JOIN64(swap_bytes32(value_3), swap_bytes32(value_2));
            vector_13.m256i_i32[2] = swap_bytes32(value_4);
            value_8 = value_2;
            value_17 = value_7;
            value_9 = *(uint32 *)(arg_2 + value_6 + 12) ^ value_5;
            vector_4 = (Vec128)swap_bytes32(value_1);
            vector_4.m128i_i32[1] = AT(uint32, arg_2, value_6);
            value_10 = (value_1 & value_7) >> 31;
            value_18 = value_1 + 1;
            value_15 = value_10 + value_4;
            vector_13.m256i_i32[7] = value_9;
            vector_5 = (Vec128) * (uint64 *)(arg_2 + value_6 + 4);
            if (value_10 + value_4)
                value_10 = 0;
            value_11 = value_10 + value_3;
            if (value_11)
                value_10 = 0;
            value_16 = value_11;
            value_2 = value_8 + value_10;
            *(uint128 *)((char *)&vector_13.m256i_u64[1] + 4) =
                *(uint128 *)&PUT_DOWN(v_punpcklqdq(vector_4, vector_5)) ^
                *(uint128 *)&PUT_DOWN(v_punpcklqdq(v_psllq((Vec128)(uint32)result, 32), vector_3));
            br_aes_ct64_interleave_in((uint64 *)&vector_11, (uint64 *)&vector_12, (uint32 *)&vector_13);
            br_aes_ct64_interleave_in((uint64 *)&vector_11.m256_f32[2], (uint64 *)&vector_12.m256_f32[2], &vector_13.m256i_u32[4]);
            br_aes_ct64_ortho((Vec128 *)&vector_11);
            br_aes_ct64_bitslice_encrypt(AT(uint32, value_13, 248), buffer_1, &vector_11);
            br_aes_ct64_ortho((Vec128 *)&vector_11);
            br_aes_ct64_interleave_out((Vec128 *)&vector_13, *(uint64 *)vector_11.m256_f32, *(uint64 *)vector_12.m256_f32);
            br_aes_ct64_interleave_out((Vec128 *)&vector_13.m256i_u64[2], *(uint64 *)&vector_11.m256_f32[2],
                                       *(uint64 *)&vector_12.m256_f32[2]);
            value_1 = value_18;
            value_3 = value_16;
            value_4 = value_15;
            value_7 = value_17 - 1;
            *(Vec128 *)vector_6.m256i_i8 = v_pshufd(*(Vec128 *)vector_13.m256i_i8, 250);
            vector_6.m256i_i64[2] = 0;
            vector_6.m256i_i64[3] = 0;
            vector_7 = v256_packusdw(v256_pmovzxbd(*(Vec128 *)vector_13.m256i_i8),
                                     v256_pshufb(v256_permq(vector_6, 80), (Vec256)online_crypto_block_ae82a0));
            AT(uint128, arg_2, value_6) ^=
                *(uint128 *)&PUT_DOWN(v_pshufd(v_packuswb(*(Vec128 *)vector_7.m256i_i8, *(Vec128 *)&vector_7.m256i_u64[2]), 216));
            value_6 += 16;
            vector_3 = (Vec128) * (uint64 *)((char *)&vector_13.m256i_u64[2] + 4);
            result = vector_13.m256i_u32[4];
            value_5 = vector_13.m256i_i32[7];
        } while (value_12 != value_6);
        vector_2 = *(Vec128 *)&vector_13.m256i_u64[2];
        vector_1.m128i_i32[0] = value_2;
        pointer_2 = pointer_4;
        pointer_3 = pointer_5;
        vector_1.m128i_i32[1] = value_3;
        vector_1.m128i_i32[2] = value_4;
        vector_1.m128i_i32[3] = value_1;
    }
    *(Vec128 *)vector_8.m256i_i8 = v_pshufd(vector_1, 80);
    vector_8.m256i_i64[2] = 0;
    vector_8.m256i_i64[3] = 0;
    *(Vec128 *)vector_9.m256i_i8 = v_pshufd(vector_1, 250);
    vector_9.m256i_i64[2] = 0;
    vector_9.m256i_i64[3] = 0;
    vector_10 = v256_packusdw(v256_pshufb(v256_permq(vector_8, 80), (Vec256)online_crypto_block_aecf00),
                              v256_pshufb(v256_permq(vector_9, 80), (Vec256)online_crypto_block_aecf00));
    *pointer_3 = v_pshufd(v_packuswb(*(Vec128 *)vector_10.m256i_i8, *(Vec128 *)&vector_10.m256i_u64[2]), 216);
    *pointer_2 = vector_2;
    return result;
}

// Bitsliced AES decryption rounds.
int64 br_aes_ct64_bitslice_decrypt(int arg_1, uint64 *pointer_1, Vec256 *pointer_2) {
    int64 value_1, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14,
        value_15;
    int64 value_16, value_17, value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27, value_28,
        value_29;
    int64 value_30, value_31, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40, value_41, value_42,
        value_43;
    int64 value_44, value_45, value_46, value_47, value_48, value_49, value_50, value_51, value_52, value_53, value_54, value_55, value_56,
        value_57;
    int64 value_58, value_59, value_60, value_61, value_62, value_63, value_64, value_65, value_66, value_67, value_68, value_69, value_70,
        value_71;
    int64 value_72, value_73, value_74, value_75, value_76, value_77, value_78, value_79, value_80, value_81, value_82, value_83, value_84,
        value_85;
    int64 value_86, value_87, value_88, value_89, value_90, value_91, value_92, value_93, value_94, value_95, value_96, value_97, value_98,
        value_99;
    int64 value_100, value_101, value_102, value_103, result, value_104, value_105, value_106, value_107, value_108, value_109, value_110,
        value_111, value_112;
    int64 value_113, value_114, value_115, value_116, value_117, value_118, value_119, value_120;
    uint32 value_2;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_29, wide_30, wide_31, wide_32, wide_33, wide_34, wide_35, wide_36, wide_37, wide_38, wide_39, wide_40, wide_41, wide_42;
    int128 wide_43, wide_44, wide_45, wide_46, wide_47, wide_48, wide_49, wide_50, wide_51, wide_52, wide_53, wide_54, wide_55, wide_56;
    int128 wide_57, wide_58, wide_59, wide_60, wide_61, wide_62, wide_64, wide_65, wide_66, wide_67, wide_68, wide_69, wide_70, wide_71;
    int128 wide_72, wide_73, wide_74, wide_75, wide_76, wide_77, wide_78, wide_79, wide_80, wide_81, wide_82, wide_83, wide_84, wide_85;
    int128 wide_86;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec256 vector_15, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23, vector_24, vector_25,
        vector_26, vector_27, vector_28;
    Vec256 vector_29, vector_30, vector_31, vector_32;
    uint128 wide_63;

    value_1 = (uint32)(8 * arg_1);
    *(uint128 *)pointer_2->m256i_i8 ^= *(uint128 *)&pointer_1[value_1];
    *(uint128 *)&pointer_2->m256i_u64[2] ^= *(uint128 *)&pointer_1[value_1 + 2];
    *(uint128 *)pointer_2[1].m256i_i8 ^= *(uint128 *)&pointer_1[value_1 + 4];
    *(uint128 *)&pointer_2[1].m256i_u64[2] ^= *(uint128 *)&pointer_1[value_1 + 6];
    value_2 = arg_1 - 1;
    if (value_2) {
        *(uint64 *)&wide_1 = 983040;
        *((uint64 *)&wide_1 + 1) = 983040;
        *(uint64 *)&wide_2 = 983040;
        *((uint64 *)&wide_2 + 1) = 983040;
        *(uint64 *)&wide_3 = 4293918720LL;
        *((uint64 *)&wide_3 + 1) = 4293918720LL;
        *(uint64 *)&wide_4 = 4293918720LL;
        *((uint64 *)&wide_4 + 1) = 4293918720LL;
        *(uint64 *)&wide_5 = 0xF000000000000000LL;
        *((uint64 *)&wide_5 + 1) = 0xF000000000000000LL;
        *(uint64 *)&wide_6 = 0xF000000000000000LL;
        *((uint64 *)&wide_6 + 1) = 0xF000000000000000LL;
        value_3 = 8LL * value_2;
        value_4 = value_2 - 1LL;
        wide_83 = wide_1;
        wide_84 = wide_2;
        *(uint64 *)&wide_1 = 0xFFF000000000000LL;
        *((uint64 *)&wide_1 + 1) = 0xFFF000000000000LL;
        *(uint64 *)&wide_2 = 0xFFF000000000000LL;
        *((uint64 *)&wide_2 + 1) = 0xFFF000000000000LL;
        wide_85 = wide_3;
        wide_86 = wide_4;
        wide_81 = wide_5;
        wide_82 = wide_6;
        wide_79 = wide_1;
        wide_80 = wide_2;
        do {
            wide_7 = wide_85;
            wide_8 = wide_86;
            wide_9 = wide_83;
            wide_10 = wide_84;
            wide_11 = wide_81;
            wide_12 = wide_82;
            wide_13 = wide_79;
            wide_14 = wide_80;
            *(uint128 *)vector_1.m256i_i8 = 0u;
            vector_1.m256i_i64[2] = 0;
            vector_1.m256i_i64[3] = 0;
            vector_2 = pointer_2[1];
            value_120 = value_4;
            value_111 = value_3;
            vector_3 = v256_psllq(*pointer_2, 4);
            vector_4 = v256_pblendw(vector_1, *pointer_2, 17);
            vector_5 = v256_pshufb(*pointer_2, (Vec256)online_crypto_block_ae93a0);
            *(uint64 *)&wide_15 = vector_3.m256i_i64[0] & wide_85;
            *((uint64 *)&wide_15 + 1) = vector_3.m256i_i64[1] & *((uint64 *)&wide_7 + 1);
            *(uint64 *)&wide_16 = vector_3.m256i_i64[2] & wide_86;
            *((uint64 *)&wide_16 + 1) = vector_3.m256i_i64[3] & *((uint64 *)&wide_8 + 1);
            *(uint128 *)vector_3.m256i_i8 = wide_15;
            *(uint128 *)&vector_3.m256i_u64[2] = wide_16;
            *(uint64 *)&wide_17 = wide_15 | vector_4.m256i_i64[0];
            *((uint64 *)&wide_17 + 1) = vector_3.m256i_i64[1] | vector_4.m256i_i64[1];
            *(uint64 *)&wide_18 = wide_16 | vector_4.m256i_i64[2];
            *((uint64 *)&wide_18 + 1) = vector_3.m256i_i64[3] | vector_4.m256i_i64[3];
            *(uint128 *)vector_4.m256i_i8 = wide_17;
            *(uint128 *)&vector_4.m256i_u64[2] = wide_18;
            vector_6 = v256_psrlq(*pointer_2, 12);
            *(uint64 *)&wide_19 = vector_6.m256i_i64[0] & wide_83;
            *((uint64 *)&wide_19 + 1) = vector_6.m256i_i64[1] & *((uint64 *)&wide_9 + 1);
            *(uint64 *)&wide_20 = vector_6.m256i_i64[2] & wide_84;
            *((uint64 *)&wide_20 + 1) = vector_6.m256i_i64[3] & *((uint64 *)&wide_10 + 1);
            *(uint128 *)vector_6.m256i_i8 = wide_19;
            *(uint128 *)&vector_6.m256i_u64[2] = wide_20;
            *(uint64 *)&wide_21 = wide_19 | vector_5.m256i_i64[0];
            *((uint64 *)&wide_21 + 1) = vector_6.m256i_i64[1] | vector_5.m256i_i64[1];
            *(uint64 *)&wide_22 = wide_20 | vector_5.m256i_i64[2];
            *((uint64 *)&wide_22 + 1) = vector_6.m256i_i64[3] | vector_5.m256i_i64[3];
            *(uint128 *)vector_6.m256i_i8 = wide_21;
            *(uint128 *)&vector_6.m256i_u64[2] = wide_22;
            vector_7 = v256_psllq(*pointer_2, 12);
            *(uint128 *)vector_4.m256i_i8 = JOIN128(vector_4.m256i_u64[1], wide_17) | JOIN128(vector_6.m256i_u64[1], wide_21);
            *(uint128 *)&vector_4.m256i_u64[2] = JOIN128(vector_4.m256i_u64[3], wide_18) | JOIN128(vector_6.m256i_u64[3], wide_22);
            vector_8 = v256_pshufb(*pointer_2, (Vec256)online_crypto_block_ae99c0);
            vector_9 = v256_psrlq(*pointer_2, 4);
            *(uint64 *)&wide_23 = wide_81 & vector_7.m256i_i64[0];
            *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_11 + 1) & vector_7.m256i_i64[1];
            *(uint64 *)&wide_24 = wide_82 & vector_7.m256i_i64[2];
            *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_12 + 1) & vector_7.m256i_i64[3];
            *(uint128 *)vector_7.m256i_i8 = wide_23;
            *(uint128 *)&vector_7.m256i_u64[2] = wide_24;
            *(uint64 *)&wide_25 = vector_8.m256i_i64[0] | wide_23;
            *((uint64 *)&wide_25 + 1) = vector_8.m256i_i64[1] | vector_7.m256i_i64[1];
            *(uint64 *)&wide_26 = vector_8.m256i_i64[2] | wide_24;
            *((uint64 *)&wide_26 + 1) = vector_8.m256i_i64[3] | vector_7.m256i_i64[3];
            *(uint128 *)vector_8.m256i_i8 = wide_25;
            *(uint128 *)&vector_8.m256i_u64[2] = wide_26;
            *(uint64 *)&wide_27 = wide_79 & vector_9.m256i_i64[0];
            *((uint64 *)&wide_27 + 1) = *((uint64 *)&wide_13 + 1) & vector_9.m256i_i64[1];
            *(uint64 *)&wide_28 = wide_80 & vector_9.m256i_i64[2];
            *((uint64 *)&wide_28 + 1) = *((uint64 *)&wide_14 + 1) & vector_9.m256i_i64[3];
            *(uint128 *)vector_9.m256i_i8 = wide_27;
            *(uint128 *)&vector_9.m256i_u64[2] = wide_28;
            *(uint128 *)vector_9.m256i_i8 = JOIN128(vector_8.m256i_u64[1], wide_25) | JOIN128(vector_9.m256i_u64[1], wide_27);
            *(uint128 *)&vector_9.m256i_u64[2] = JOIN128(vector_8.m256i_u64[3], wide_26) | JOIN128(vector_9.m256i_u64[3], wide_28);
            vector_10 = v256_pshufb(vector_2, (Vec256)online_crypto_block_ae93a0);
            wide_29 = *(uint128 *)vector_4.m256i_i8 | *(uint128 *)vector_9.m256i_i8;
            wide_30 = *(uint128 *)&vector_4.m256i_u64[2] | *(uint128 *)&vector_9.m256i_u64[2];
            vector_11 = v256_psllq(vector_2, 4);
            *(uint128 *)pointer_2->m256i_i8 = wide_29;
            *(uint128 *)&pointer_2->m256i_u64[2] = wide_30;
            vector_12 = v256_pblendw(vector_1, vector_2, 17);
            *(uint64 *)&wide_31 = vector_11.m256i_i64[0] & wide_85;
            *((uint64 *)&wide_31 + 1) = vector_11.m256i_i64[1] & *((uint64 *)&wide_7 + 1);
            *(uint64 *)&wide_32 = vector_11.m256i_i64[2] & wide_86;
            *((uint64 *)&wide_32 + 1) = vector_11.m256i_i64[3] & *((uint64 *)&wide_8 + 1);
            *(uint128 *)vector_11.m256i_i8 = wide_31;
            *(uint128 *)&vector_11.m256i_u64[2] = wide_32;
            *(uint64 *)&wide_33 = wide_31 | vector_12.m256i_i64[0];
            *((uint64 *)&wide_33 + 1) = vector_11.m256i_i64[1] | vector_12.m256i_i64[1];
            *(uint64 *)&wide_34 = wide_32 | vector_12.m256i_i64[2];
            *((uint64 *)&wide_34 + 1) = vector_11.m256i_i64[3] | vector_12.m256i_i64[3];
            *(uint128 *)vector_12.m256i_i8 = wide_33;
            *(uint128 *)&vector_12.m256i_u64[2] = wide_34;
            vector_13 = v256_psrlq(vector_2, 12);
            *(uint64 *)&wide_35 = vector_13.m256i_i64[0] & wide_83;
            *((uint64 *)&wide_35 + 1) = vector_13.m256i_i64[1] & *((uint64 *)&wide_9 + 1);
            *(uint64 *)&wide_36 = vector_13.m256i_i64[2] & wide_84;
            *((uint64 *)&wide_36 + 1) = vector_13.m256i_i64[3] & *((uint64 *)&wide_10 + 1);
            *(uint128 *)vector_13.m256i_i8 = wide_35;
            *(uint128 *)&vector_13.m256i_u64[2] = wide_36;
            *(uint64 *)&wide_37 = wide_35 | vector_10.m256i_i64[0];
            *((uint64 *)&wide_37 + 1) = vector_13.m256i_i64[1] | vector_10.m256i_i64[1];
            *(uint64 *)&wide_38 = wide_36 | vector_10.m256i_i64[2];
            *((uint64 *)&wide_38 + 1) = vector_13.m256i_i64[3] | vector_10.m256i_i64[3];
            *(uint128 *)vector_13.m256i_i8 = wide_37;
            *(uint128 *)&vector_13.m256i_u64[2] = wide_38;
            vector_14 = v256_psllq(vector_2, 12);
            *(uint128 *)vector_12.m256i_i8 = JOIN128(vector_12.m256i_u64[1], wide_33) | JOIN128(vector_13.m256i_u64[1], wide_37);
            *(uint128 *)&vector_12.m256i_u64[2] = JOIN128(vector_12.m256i_u64[3], wide_34) | JOIN128(vector_13.m256i_u64[3], wide_38);
            vector_15 = v256_pshufb(vector_2, (Vec256)online_crypto_block_ae99c0);
            vector_16 = v256_psrlq(vector_2, 4);
            *(uint64 *)&wide_39 = wide_81 & vector_14.m256i_i64[0];
            *((uint64 *)&wide_39 + 1) = *((uint64 *)&wide_11 + 1) & vector_14.m256i_i64[1];
            *(uint64 *)&wide_40 = wide_82 & vector_14.m256i_i64[2];
            *((uint64 *)&wide_40 + 1) = *((uint64 *)&wide_12 + 1) & vector_14.m256i_i64[3];
            *(uint128 *)vector_14.m256i_i8 = wide_39;
            *(uint128 *)&vector_14.m256i_u64[2] = wide_40;
            *(uint64 *)&wide_41 = vector_15.m256i_i64[0] | wide_39;
            *((uint64 *)&wide_41 + 1) = vector_15.m256i_i64[1] | vector_14.m256i_i64[1];
            *(uint64 *)&wide_42 = vector_15.m256i_i64[2] | wide_40;
            *((uint64 *)&wide_42 + 1) = vector_15.m256i_i64[3] | vector_14.m256i_i64[3];
            *(uint128 *)vector_15.m256i_i8 = wide_41;
            *(uint128 *)&vector_15.m256i_u64[2] = wide_42;
            *(uint64 *)&wide_43 = wide_79 & vector_16.m256i_i64[0];
            *((uint64 *)&wide_43 + 1) = *((uint64 *)&wide_13 + 1) & vector_16.m256i_i64[1];
            *(uint64 *)&wide_44 = wide_80 & vector_16.m256i_i64[2];
            *((uint64 *)&wide_44 + 1) = *((uint64 *)&wide_14 + 1) & vector_16.m256i_i64[3];
            *(uint128 *)vector_16.m256i_i8 = wide_43;
            *(uint128 *)&vector_16.m256i_u64[2] = wide_44;
            *(uint64 *)&wide_45 = wide_41 | wide_43;
            *((uint64 *)&wide_45 + 1) = vector_15.m256i_i64[1] | vector_16.m256i_i64[1];
            *(uint128 *)vector_16.m256i_i8 = wide_45;
            *(uint64 *)&wide_46 = vector_12.m256i_i64[0] | wide_41 | wide_43;
            *((uint64 *)&wide_46 + 1) = vector_12.m256i_i64[1] | vector_16.m256i_i64[1];
            *(uint128 *)pointer_2[1].m256i_i8 = wide_46;
            *(uint128 *)&pointer_2[1].m256i_u64[2] =
                *(uint128 *)&vector_12.m256i_u64[2] | JOIN128(vector_15.m256i_u64[3], wide_42) | JOIN128(vector_16.m256i_u64[3], wide_44);
            value_5 = pointer_2[1].m256i_i64[1];
            value_6 = pointer_2->m256i_i64[1];
            value_7 = pointer_2->m256i_i64[2];
            value_8 = pointer_2[1].m256i_i64[2];
            value_9 = pointer_2[1].m256i_i64[3];
            value_10 = pointer_2->m256i_i64[3];
            value_11 = value_6 ^ value_10;
            value_12 = pointer_2->m256i_i64[0] ^ value_10;
            value_13 = value_6 ^ pointer_2[1].m256i_i64[0];
            value_14 = value_8 ^ value_11;
            value_15 = value_12 ^ value_5;
            value_16 = value_8 ^ value_12;
            value_17 = value_13 ^ value_8;
            value_18 = value_9 ^ value_13;
            value_19 = value_7 ^ value_9;
            value_20 = pointer_2->m256i_i64[0] ^ value_7;
            value_21 = value_19 ^ pointer_2[1].m256i_i64[0];
            pointer_2[1].m256i_i64[3] = value_17;
            pointer_2[1].m256i_i64[2] = value_15;
            pointer_2[1].m256i_i64[1] = value_21;
            pointer_2[1].m256i_i64[0] = value_14;
            pointer_2->m256i_i64[3] = value_5 ^ value_20;
            pointer_2->m256i_i64[2] = ~value_18;
            pointer_2->m256i_i64[1] = value_16;
            pointer_2->m256i_i64[0] = ~(value_5 ^ value_19);
            br_aes_ct64_bitslice_Sbox(pointer_2->m256i_i64);
            value_22 = pointer_2[1].m256i_i64[1];
            value_23 = pointer_2->m256i_i64[1];
            value_24 = pointer_2[1].m256i_i64[2];
            value_25 = pointer_2->m256i_i64[2];
            value_26 = pointer_2[1].m256i_i64[3];
            value_27 = pointer_2->m256i_i64[3];
            value_28 = value_23 ^ value_27;
            value_29 = pointer_2->m256i_i64[0] ^ value_27;
            value_30 = value_23 ^ pointer_2[1].m256i_i64[0];
            value_31 = value_24 ^ value_28;
            value_32 = value_29 ^ value_22;
            value_33 = value_24 ^ value_29;
            value_34 = value_30 ^ value_24;
            value_35 = value_26 ^ value_30;
            value_36 = value_25 ^ value_26;
            value_37 = value_36 ^ pointer_2[1].m256i_i64[0];
            value_38 = value_22 ^ value_36;
            value_39 = value_22 ^ pointer_2->m256i_i64[0] ^ value_25;
            value_40 = ~value_35;
            pointer_2[1].m256i_i64[3] = value_34;
            pointer_2[1].m256i_i64[2] = value_32;
            value_41 = (uint32)value_111 & 0xFFFFFFF8;
            value_42 = ~value_38;
            pointer_2[1].m256i_i64[1] = value_37;
            pointer_2[1].m256i_i64[0] = value_31;
            pointer_2->m256i_i64[3] = value_39;
            pointer_2->m256i_i64[2] = value_40;
            pointer_2->m256i_i64[1] = value_33;
            pointer_2->m256i_i64[0] = value_42;
            value_43 = pointer_1[value_41] ^ value_42;
            pointer_2->m256i_i64[0] = value_43;
            value_44 = pointer_1[value_41 + 1] ^ value_33;
            pointer_2->m256i_i64[1] = value_44;
            value_45 = value_44;
            value_46 = pointer_1[value_41 + 2] ^ value_40;
            pointer_2->m256i_i64[2] = value_46;
            value_47 = pointer_1[value_41 + 3] ^ value_39;
            pointer_2->m256i_i64[3] = value_47;
            value_104 = value_47;
            value_48 = pointer_1[value_41 + 4] ^ value_31;
            value_109 = __ROR8__(value_44, 16);
            pointer_2[1].m256i_i64[0] = value_48;
            value_107 = value_48;
            value_49 = pointer_1[value_41 + 5] ^ value_37;
            pointer_2[1].m256i_i64[1] = value_49;
            value_50 = __ROR8__(value_49, 16);
            value_118 = value_49;
            value_51 = pointer_1[value_41 + 6] ^ value_32;
            value_52 = value_50 ^ value_49;
            value_110 = value_50;
            value_114 = value_43 ^ value_49;
            pointer_2[1].m256i_i64[2] = value_51;
            value_53 = pointer_1[value_41 + 7] ^ value_34;
            value_54 = __ROR8__(value_51, 16);
            value_55 = value_51;
            value_56 = value_45;
            value_57 = value_54;
            value_119 = value_54;
            value_113 = __ROR8__(value_43, 16);
            value_117 = value_109 ^ value_54;
            value_108 = value_53;
            value_58 = value_45 ^ value_109 ^ value_54 ^ value_53 ^ value_52;
            value_59 = __ROR8__(value_53, 16);
            value_60 = value_59 ^ value_57;
            value_116 = value_59;
            value_106 = __ROR8__(value_48, 16);
            value_61 = value_52 ^ value_106 ^ value_48;
            value_115 = __ROR8__(value_58, 32) ^ value_43 ^ value_49 ^ value_109 ^ value_113 ^ value_60;
            value_62 = __ROR8__(value_46, 16);
            value_63 = value_62 ^ value_55 ^ value_43 ^ value_60 ^ value_46;
            value_64 = value_62 ^ value_46 ^ value_43 ^ value_56 ^ value_113 ^ value_52;
            value_105 = __ROR8__(value_104, 16);
            value_112 = value_52 ^ value_105;
            value_65 = value_62 ^ value_109 ^ value_43 ^ value_56 ^ value_60;
            value_66 = value_110 ^ value_55 ^ __ROR8__(value_60 ^ value_62 ^ value_52 ^ value_55 ^ value_104 ^ value_46, 32) ^ value_106 ^
                       value_107 ^ value_104 ^ value_46 ^ value_60 ^ value_62;
            pointer_2->m256i_i64[0] =
                value_116 ^ __ROR8__(value_114 ^ value_113 ^ value_110 ^ value_55, 32) ^ value_108 ^ value_55 ^ value_113 ^ value_52;
            pointer_2->m256i_i64[1] = value_110 ^ value_115;
            pointer_2->m256i_i64[2] = value_55 ^ __ROR8__(value_63, 32) ^ value_65;
            value_67 = __ROR8__(value_108 ^ value_46 ^ value_56 ^ value_117 ^ value_61, 32) ^ value_105 ^ value_104 ^ value_46 ^ value_56 ^
                       value_60 ^ value_109;
            pointer_2->m256i_i64[3] =
                value_55 ^ value_105 ^
                __ROR8__(value_113 ^ value_55 ^ value_116 ^ value_104 ^ value_43 ^ value_56 ^ value_108 ^ value_112, 32) ^ value_64;
            value_3 = value_111 - 8;
            pointer_2[1].m256i_i64[0] = value_67 ^ value_110 ^ value_118 ^ value_106;
            pointer_2[1].m256i_i64[1] = value_66;
            pointer_2[1].m256i_i64[2] = __ROR8__(value_60 ^ value_55 ^ value_105 ^ value_108 ^ value_107 ^ value_104, 32) ^ value_118 ^
                                        value_107 ^ value_104 ^ value_105 ^ value_60 ^ value_108 ^ value_110;
            value_4 = value_120 - 1;
            pointer_2[1].m256i_i64[3] = value_119 ^ __ROR8__(value_107 ^ value_118 ^ value_106 ^ value_116 ^ value_108, 32) ^ value_55 ^
                                        value_107 ^ value_118 ^ value_106 ^ value_116;
        } while ((uint32)value_120);
    }
    *(uint128 *)vector_17.m256i_i8 = 0u;
    vector_17.m256i_i64[2] = 0;
    vector_17.m256i_i64[3] = 0;
    vector_18 = pointer_2[1];
    vector_19 = v256_psllq(*pointer_2, 4);
    vector_20 = v256_pblendw(vector_17, *pointer_2, 17);
    vector_21 = v256_psllq(*pointer_2, 12);
    vector_22 = v256_pshufb(*pointer_2, (Vec256)online_crypto_block_ae93a0);
    *(uint64 *)&wide_47 = vector_19.m256i_i32[0] & 0xFFF00000;
    *((uint64 *)&wide_47 + 1) = vector_19.m256i_i32[2] & 0xFFF00000;
    *(uint64 *)&wide_48 = vector_19.m256i_i32[4] & 0xFFF00000;
    *((uint64 *)&wide_48 + 1) = vector_19.m256i_i32[6] & 0xFFF00000;
    *(uint128 *)vector_19.m256i_i8 = wide_47;
    *(uint128 *)&vector_19.m256i_u64[2] = wide_48;
    *(uint64 *)&wide_49 = vector_21.m256i_i64[0] & 0xF000000000000000LL;
    *((uint64 *)&wide_49 + 1) = vector_21.m256i_i64[1] & 0xF000000000000000LL;
    *(uint64 *)&wide_50 = vector_21.m256i_i64[2] & 0xF000000000000000LL;
    *((uint64 *)&wide_50 + 1) = vector_21.m256i_i64[3] & 0xF000000000000000LL;
    *(uint128 *)vector_21.m256i_i8 = wide_49;
    *(uint128 *)&vector_21.m256i_u64[2] = wide_50;
    *(uint64 *)&wide_51 = wide_47 | vector_20.m256i_i64[0];
    *((uint64 *)&wide_51 + 1) = vector_19.m256i_i64[1] | vector_20.m256i_i64[1];
    *(uint64 *)&wide_52 = wide_48 | vector_20.m256i_i64[2];
    *((uint64 *)&wide_52 + 1) = vector_19.m256i_i64[3] | vector_20.m256i_i64[3];
    *(uint128 *)vector_20.m256i_i8 = wide_51;
    *(uint128 *)&vector_20.m256i_u64[2] = wide_52;
    vector_23 = v256_psrlq(*pointer_2, 12);
    *(uint64 *)&wide_53 = vector_23.m256i_i64[0] & 0xF0000;
    *((uint64 *)&wide_53 + 1) = vector_23.m256i_i64[1] & 0xF0000;
    *(uint64 *)&wide_54 = vector_23.m256i_i64[2] & 0xF0000;
    *((uint64 *)&wide_54 + 1) = vector_23.m256i_i64[3] & 0xF0000;
    *(uint128 *)vector_23.m256i_i8 = wide_53;
    *(uint128 *)&vector_23.m256i_u64[2] = wide_54;
    *(uint64 *)&wide_55 = vector_22.m256i_i64[0] | wide_53;
    *((uint64 *)&wide_55 + 1) = vector_22.m256i_i64[1] | vector_23.m256i_i64[1];
    *(uint64 *)&wide_56 = vector_22.m256i_i64[2] | wide_54;
    *((uint64 *)&wide_56 + 1) = vector_22.m256i_i64[3] | vector_23.m256i_i64[3];
    *(uint128 *)vector_23.m256i_i8 = wide_55;
    *(uint128 *)&vector_23.m256i_u64[2] = wide_56;
    vector_24 = v256_pshufb(*pointer_2, (Vec256)online_crypto_block_ae99c0);
    vector_25 = v256_psrlq(*pointer_2, 4);
    *(uint64 *)&wide_57 = vector_24.m256i_i64[0] | wide_49;
    *((uint64 *)&wide_57 + 1) = vector_24.m256i_i64[1] | vector_21.m256i_i64[1];
    *(uint64 *)&wide_58 = vector_24.m256i_i64[2] | wide_50;
    *((uint64 *)&wide_58 + 1) = vector_24.m256i_i64[3] | vector_21.m256i_i64[3];
    *(uint128 *)vector_24.m256i_i8 = wide_57;
    *(uint128 *)&vector_24.m256i_u64[2] = wide_58;
    *(uint64 *)&wide_59 = vector_25.m256i_i64[0] & 0xFFF000000000000LL;
    *((uint64 *)&wide_59 + 1) = vector_25.m256i_i64[1] & 0xFFF000000000000LL;
    *(uint64 *)&wide_60 = vector_25.m256i_i64[2] & 0xFFF000000000000LL;
    *((uint64 *)&wide_60 + 1) = vector_25.m256i_i64[3] & 0xFFF000000000000LL;
    *(uint128 *)vector_25.m256i_i8 = wide_59;
    *(uint128 *)&vector_25.m256i_u64[2] = wide_60;
    *(uint64 *)&wide_61 = wide_51 | wide_55;
    *((uint64 *)&wide_61 + 1) = vector_20.m256i_i64[1] | vector_23.m256i_i64[1];
    *(uint128 *)vector_20.m256i_i8 = wide_61;
    *(uint64 *)&wide_62 = wide_57 | wide_59;
    *((uint64 *)&wide_62 + 1) = vector_24.m256i_i64[1] | vector_25.m256i_i64[1];
    *(uint128 *)vector_25.m256i_i8 = wide_62;
    wide_63 = JOIN128(vector_20.m256i_u64[3], wide_52) | JOIN128(vector_23.m256i_u64[3], wide_56) |
              JOIN128(vector_24.m256i_u64[3], wide_58) | JOIN128(vector_25.m256i_u64[3], wide_60);
    *(uint128 *)vector_25.m256i_i8 = JOIN128(vector_20.m256i_u64[1], (uint64)wide_51 | (uint64)wide_55) |
                                     JOIN128(vector_25.m256i_u64[1], (uint64)wide_57 | (uint64)wide_59);
    vector_26 = v256_pshufb(vector_18, (Vec256)online_crypto_block_ae93a0);
    *(uint128 *)pointer_2->m256i_i8 = *(uint128 *)vector_25.m256i_i8;
    *(uint128 *)&pointer_2->m256i_u64[2] = wide_63;
    vector_27 = v256_pblendw(vector_17, vector_18, 17);
    vector_28 = v256_psllq(vector_18, 4);
    *(uint64 *)&wide_64 = vector_28.m256i_i32[0] & 0xFFF00000;
    *((uint64 *)&wide_64 + 1) = vector_28.m256i_i32[2] & 0xFFF00000;
    *(uint64 *)&wide_65 = vector_28.m256i_i32[4] & 0xFFF00000;
    *((uint64 *)&wide_65 + 1) = vector_28.m256i_i32[6] & 0xFFF00000;
    *(uint128 *)vector_28.m256i_i8 = wide_64;
    *(uint128 *)&vector_28.m256i_u64[2] = wide_65;
    *(uint64 *)&wide_66 = wide_64 | vector_27.m256i_i64[0];
    *((uint64 *)&wide_66 + 1) = vector_28.m256i_i64[1] | vector_27.m256i_i64[1];
    *(uint64 *)&wide_67 = wide_65 | vector_27.m256i_i64[2];
    *((uint64 *)&wide_67 + 1) = vector_28.m256i_i64[3] | vector_27.m256i_i64[3];
    *(uint128 *)vector_27.m256i_i8 = wide_66;
    *(uint128 *)&vector_27.m256i_u64[2] = wide_67;
    vector_29 = v256_psrlq(vector_18, 12);
    *(uint64 *)&wide_68 = vector_29.m256i_i64[0] & 0xF0000;
    *((uint64 *)&wide_68 + 1) = vector_29.m256i_i64[1] & 0xF0000;
    *(uint64 *)&wide_69 = vector_29.m256i_i64[2] & 0xF0000;
    *((uint64 *)&wide_69 + 1) = vector_29.m256i_i64[3] & 0xF0000;
    *(uint128 *)vector_29.m256i_i8 = wide_68;
    *(uint128 *)&vector_29.m256i_u64[2] = wide_69;
    *(uint64 *)&wide_70 = wide_68 | vector_26.m256i_i64[0];
    *((uint64 *)&wide_70 + 1) = vector_29.m256i_i64[1] | vector_26.m256i_i64[1];
    *(uint64 *)&wide_71 = wide_69 | vector_26.m256i_i64[2];
    *((uint64 *)&wide_71 + 1) = vector_29.m256i_i64[3] | vector_26.m256i_i64[3];
    *(uint128 *)vector_29.m256i_i8 = wide_70;
    *(uint128 *)&vector_29.m256i_u64[2] = wide_71;
    vector_30 = v256_psllq(vector_18, 12);
    *(uint128 *)vector_27.m256i_i8 = JOIN128(vector_27.m256i_u64[1], wide_66) | JOIN128(vector_29.m256i_u64[1], wide_70);
    *(uint128 *)&vector_27.m256i_u64[2] = JOIN128(vector_27.m256i_u64[3], wide_67) | JOIN128(vector_29.m256i_u64[3], wide_71);
    vector_31 = v256_pshufb(vector_18, (Vec256)online_crypto_block_ae99c0);
    vector_32 = v256_psrlq(vector_18, 4);
    *(uint64 *)&wide_72 = vector_30.m256i_i64[0] & 0xF000000000000000LL;
    *((uint64 *)&wide_72 + 1) = vector_30.m256i_i64[1] & 0xF000000000000000LL;
    *(uint64 *)&wide_73 = vector_30.m256i_i64[2] & 0xF000000000000000LL;
    *((uint64 *)&wide_73 + 1) = vector_30.m256i_i64[3] & 0xF000000000000000LL;
    *(uint128 *)vector_30.m256i_i8 = wide_72;
    *(uint128 *)&vector_30.m256i_u64[2] = wide_73;
    *(uint64 *)&wide_74 = vector_31.m256i_i64[0] | wide_72;
    *((uint64 *)&wide_74 + 1) = vector_31.m256i_i64[1] | vector_30.m256i_i64[1];
    *(uint64 *)&wide_75 = vector_31.m256i_i64[2] | wide_73;
    *((uint64 *)&wide_75 + 1) = vector_31.m256i_i64[3] | vector_30.m256i_i64[3];
    *(uint128 *)vector_31.m256i_i8 = wide_74;
    *(uint128 *)&vector_31.m256i_u64[2] = wide_75;
    *(uint64 *)&wide_76 = vector_32.m256i_i64[0] & 0xFFF000000000000LL;
    *((uint64 *)&wide_76 + 1) = vector_32.m256i_i64[1] & 0xFFF000000000000LL;
    *(uint64 *)&wide_77 = vector_32.m256i_i64[2] & 0xFFF000000000000LL;
    *((uint64 *)&wide_77 + 1) = vector_32.m256i_i64[3] & 0xFFF000000000000LL;
    *(uint128 *)vector_32.m256i_i8 = wide_76;
    *(uint128 *)&vector_32.m256i_u64[2] = wide_77;
    *(uint64 *)&wide_78 = wide_74 | wide_76;
    *((uint64 *)&wide_78 + 1) = vector_31.m256i_i64[1] | vector_32.m256i_i64[1];
    *(uint128 *)vector_32.m256i_i8 = wide_78;
    *(uint128 *)pointer_2[1].m256i_i8 = *(uint128 *)vector_27.m256i_i8 | JOIN128(vector_32.m256i_u64[1], (uint64)wide_74 | (uint64)wide_76);
    *(uint128 *)&pointer_2[1].m256i_u64[2] =
        *(uint128 *)&vector_27.m256i_u64[2] | JOIN128(vector_31.m256i_u64[3], wide_75) | JOIN128(vector_32.m256i_u64[3], wide_77);
    value_68 = pointer_2[1].m256i_i64[1];
    value_69 = pointer_2->m256i_i64[1];
    value_70 = pointer_2->m256i_i64[2];
    value_71 = pointer_2[1].m256i_i64[2];
    value_72 = pointer_2[1].m256i_i64[3];
    value_73 = pointer_2->m256i_i64[3];
    value_74 = value_69 ^ value_73;
    value_75 = pointer_2->m256i_i64[0] ^ value_73;
    value_76 = value_69 ^ pointer_2[1].m256i_i64[0];
    value_77 = value_71 ^ value_74;
    value_78 = value_75 ^ value_68;
    value_79 = value_71 ^ value_75;
    value_80 = value_76 ^ value_71;
    value_81 = value_72 ^ value_76;
    value_82 = value_70 ^ value_72;
    value_83 = pointer_2->m256i_i64[0] ^ value_70;
    value_84 = value_82 ^ pointer_2[1].m256i_i64[0];
    pointer_2[1].m256i_i64[3] = value_80;
    pointer_2[1].m256i_i64[2] = value_78;
    pointer_2[1].m256i_i64[1] = value_84;
    pointer_2[1].m256i_i64[0] = value_77;
    pointer_2->m256i_i64[3] = value_68 ^ value_83;
    pointer_2->m256i_i64[2] = ~value_81;
    pointer_2->m256i_i64[1] = value_79;
    pointer_2->m256i_i64[0] = ~(value_68 ^ value_82);
    br_aes_ct64_bitslice_Sbox(pointer_2->m256i_i64);
    value_85 = pointer_2[1].m256i_i64[1];
    value_86 = pointer_2->m256i_i64[1];
    value_87 = pointer_2->m256i_i64[2];
    value_88 = pointer_2[1].m256i_i64[2];
    value_89 = pointer_2[1].m256i_i64[3];
    value_90 = pointer_2->m256i_i64[3];
    value_91 = value_86 ^ value_90;
    value_92 = pointer_2->m256i_i64[0] ^ value_90;
    value_93 = value_86 ^ pointer_2[1].m256i_i64[0];
    value_94 = value_88 ^ value_91;
    value_95 = value_92 ^ value_85;
    value_96 = value_88 ^ value_92;
    value_97 = value_93 ^ value_88;
    value_98 = value_89 ^ value_93;
    value_99 = value_87 ^ value_89;
    value_100 = value_99 ^ pointer_2[1].m256i_i64[0];
    value_101 = value_85 ^ pointer_2->m256i_i64[0] ^ value_87;
    value_102 = ~value_98;
    pointer_2[1].m256i_i64[3] = value_97;
    pointer_2[1].m256i_i64[2] = value_95;
    value_103 = ~(value_85 ^ value_99);
    pointer_2[1].m256i_i64[1] = value_100;
    pointer_2[1].m256i_i64[0] = value_94;
    pointer_2->m256i_i64[3] = value_101;
    pointer_2->m256i_i64[2] = value_102;
    pointer_2->m256i_i64[1] = value_96;
    pointer_2->m256i_i64[0] = value_103;
    pointer_2->m256i_i64[0] = *pointer_1 ^ value_103;
    pointer_2->m256i_i64[1] = pointer_1[1] ^ value_96;
    pointer_2->m256i_i64[2] = pointer_1[2] ^ value_102;
    pointer_2->m256i_i64[3] = pointer_1[3] ^ value_101;
    pointer_2[1].m256i_i64[0] = pointer_1[4] ^ value_94;
    result = pointer_1[5] ^ value_100;
    pointer_2[1].m256i_i64[1] = result;
    pointer_2[1].m256i_i64[2] = pointer_1[6] ^ value_95;
    pointer_2[1].m256i_i64[3] = pointer_1[7] ^ value_97;
    return result;
}

// Bitsliced AES encryption rounds.
int64 br_aes_ct64_bitslice_encrypt(uint32 arg_1, uint64 *pointer_1, Vec256 *pointer_2) {
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_29, wide_30, wide_31, wide_32, wide_33, wide_34, wide_37, wide_38, wide_39, wide_40, wide_41, wide_42, wide_43, wide_44;
    int128 wide_45, wide_46, wide_47, wide_48, wide_49, wide_50, wide_51, wide_52, wide_53, wide_54, wide_55, wide_56, wide_57, wide_58;
    int128 wide_59, wide_60, wide_61, wide_62, wide_63, wide_65, wide_66, wide_67, wide_68, wide_69, wide_70, wide_71, wide_72, wide_73;
    int128 wide_74, wide_75, wide_76, wide_77, wide_78, wide_79, wide_80, wide_81, wide_82, wide_83, wide_84, wide_85, wide_86, wide_87;
    int64 value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14;
    int64 value_15, value_16, value_17, value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27,
        value_28;
    int64 value_29, value_30, value_31, value_32, value_33, value_34, value_35, value_36, value_37, result, value_38;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec256 vector_15, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23, vector_24, vector_25,
        vector_26, vector_27, vector_28;
    Vec256 vector_29, vector_30, vector_31, vector_32;
    uint128 wide_35, wide_36, wide_64;

    *(uint128 *)pointer_2->m256i_i8 ^= *(uint128 *)pointer_1;
    *(uint128 *)&pointer_2->m256i_u64[2] ^= *((uint128 *)pointer_1 + 1);
    *(uint128 *)pointer_2[1].m256i_i8 ^= *((uint128 *)pointer_1 + 2);
    *(uint128 *)&pointer_2[1].m256i_u64[2] ^= *((uint128 *)pointer_1 + 3);
    if (arg_1 >= 2) {
        *(uint64 *)&wide_1 = 4026531840LL;
        *((uint64 *)&wide_1 + 1) = 4026531840LL;
        *(uint64 *)&wide_2 = 4026531840LL;
        *((uint64 *)&wide_2 + 1) = 4026531840LL;
        *(uint64 *)&wide_3 = 268369920;
        *((uint64 *)&wide_3 + 1) = 268369920;
        *(uint64 *)&wide_4 = 268369920;
        *((uint64 *)&wide_4 + 1) = 268369920;
        *(uint64 *)&wide_5 = 0xF000000000000LL;
        *((uint64 *)&wide_5 + 1) = 0xF000000000000LL;
        *(uint64 *)&wide_6 = 0xF000000000000LL;
        *((uint64 *)&wide_6 + 1) = 0xF000000000000LL;
        value_1 = 8;
        wide_84 = wide_1;
        wide_85 = wide_2;
        *(uint64 *)&wide_1 = 0xFFF0000000000000LL;
        *((uint64 *)&wide_1 + 1) = 0xFFF0000000000000LL;
        *(uint64 *)&wide_2 = 0xFFF0000000000000LL;
        *((uint64 *)&wide_2 + 1) = 0xFFF0000000000000LL;
        wide_86 = wide_3;
        wide_87 = wide_4;
        wide_82 = wide_5;
        wide_83 = wide_6;
        wide_80 = wide_1;
        wide_81 = wide_2;
        do {
            br_aes_ct64_bitslice_Sbox(pointer_2->m256i_i64);
            wide_7 = wide_86;
            wide_8 = wide_87;
            wide_9 = wide_84;
            wide_10 = wide_85;
            wide_11 = wide_82;
            wide_12 = wide_83;
            vector_1 = pointer_2[1];
            wide_13 = wide_80;
            wide_14 = wide_81;
            *(uint128 *)vector_2.m256i_i8 = 0u;
            vector_2.m256i_i64[2] = 0;
            vector_2.m256i_i64[3] = 0;
            vector_3 = v256_psrlq(*pointer_2, 4);
            vector_4 = v256_psllq(*pointer_2, 12);
            vector_5 = v256_psrlq(*pointer_2, 12);
            vector_6 = v256_pblendw(vector_2, *pointer_2, 17);
            vector_7 = v256_pshufb(*pointer_2, (Vec256)online_crypto_block_ae99c0);
            *(uint64 *)&wide_15 = wide_86 & vector_3.m256i_i64[0];
            *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_7 + 1) & vector_3.m256i_i64[1];
            *(uint64 *)&wide_16 = wide_87 & vector_3.m256i_i64[2];
            *((uint64 *)&wide_16 + 1) = *((uint64 *)&wide_8 + 1) & vector_3.m256i_i64[3];
            *(uint128 *)vector_3.m256i_i8 = wide_15;
            *(uint128 *)&vector_3.m256i_u64[2] = wide_16;
            *(uint64 *)&wide_17 = wide_84 & vector_4.m256i_i64[0];
            *((uint64 *)&wide_17 + 1) = *((uint64 *)&wide_9 + 1) & vector_4.m256i_i64[1];
            *(uint64 *)&wide_18 = wide_85 & vector_4.m256i_i64[2];
            *((uint64 *)&wide_18 + 1) = *((uint64 *)&wide_10 + 1) & vector_4.m256i_i64[3];
            *(uint128 *)vector_4.m256i_i8 = wide_17;
            *(uint128 *)&vector_4.m256i_u64[2] = wide_18;
            *(uint64 *)&wide_19 = wide_82 & vector_5.m256i_i64[0];
            *((uint64 *)&wide_19 + 1) = *((uint64 *)&wide_11 + 1) & vector_5.m256i_i64[1];
            *(uint64 *)&wide_20 = wide_83 & vector_5.m256i_i64[2];
            *((uint64 *)&wide_20 + 1) = *((uint64 *)&wide_12 + 1) & vector_5.m256i_i64[3];
            *(uint128 *)vector_5.m256i_i8 = wide_19;
            *(uint128 *)&vector_5.m256i_u64[2] = wide_20;
            *(uint64 *)&wide_21 = wide_15 | vector_6.m256i_i64[0];
            *((uint64 *)&wide_21 + 1) = vector_3.m256i_i64[1] | vector_6.m256i_i64[1];
            *(uint64 *)&wide_22 = wide_16 | vector_6.m256i_i64[2];
            *((uint64 *)&wide_22 + 1) = vector_3.m256i_i64[3] | vector_6.m256i_i64[3];
            *(uint128 *)vector_6.m256i_i8 = wide_21;
            *(uint128 *)&vector_6.m256i_u64[2] = wide_22;
            vector_8 = v256_pshufb(*pointer_2, (Vec256)online_crypto_block_ae93a0);
            *(uint64 *)&wide_23 = wide_17 | vector_7.m256i_i64[0];
            *((uint64 *)&wide_23 + 1) = vector_4.m256i_i64[1] | vector_7.m256i_i64[1];
            *(uint64 *)&wide_24 = wide_18 | vector_7.m256i_i64[2];
            *((uint64 *)&wide_24 + 1) = vector_4.m256i_i64[3] | vector_7.m256i_i64[3];
            *(uint128 *)vector_4.m256i_i8 = wide_23;
            *(uint128 *)&vector_4.m256i_u64[2] = wide_24;
            vector_9 = v256_psllq(*pointer_2, 4);
            vector_10 = v256_pblendw(vector_2, vector_1, 17);
            *(uint64 *)&wide_25 = vector_8.m256i_i64[0] | wide_19;
            *((uint64 *)&wide_25 + 1) = vector_8.m256i_i64[1] | vector_5.m256i_i64[1];
            *(uint64 *)&wide_26 = vector_8.m256i_i64[2] | wide_20;
            *((uint64 *)&wide_26 + 1) = vector_8.m256i_i64[3] | vector_5.m256i_i64[3];
            *(uint128 *)vector_8.m256i_i8 = wide_25;
            *(uint128 *)&vector_8.m256i_u64[2] = wide_26;
            vector_11 = v256_psrlq(vector_1, 4);
            *(uint128 *)vector_6.m256i_i8 = JOIN128(vector_6.m256i_u64[1], wide_21) | JOIN128(vector_4.m256i_u64[1], wide_23);
            *(uint128 *)&vector_6.m256i_u64[2] = JOIN128(vector_6.m256i_u64[3], wide_22) | JOIN128(vector_4.m256i_u64[3], wide_24);
            vector_12 = v256_psllq(vector_1, 12);
            *(uint64 *)&wide_27 = wide_80 & vector_9.m256i_i64[0];
            *((uint64 *)&wide_27 + 1) = *((uint64 *)&wide_13 + 1) & vector_9.m256i_i64[1];
            *(uint64 *)&wide_28 = wide_81 & vector_9.m256i_i64[2];
            *((uint64 *)&wide_28 + 1) = *((uint64 *)&wide_14 + 1) & vector_9.m256i_i64[3];
            *(uint128 *)vector_9.m256i_i8 = wide_27;
            *(uint128 *)&vector_9.m256i_u64[2] = wide_28;
            *(uint64 *)&wide_29 = wide_86 & vector_11.m256i_i64[0];
            *((uint64 *)&wide_29 + 1) = *((uint64 *)&wide_7 + 1) & vector_11.m256i_i64[1];
            *(uint64 *)&wide_30 = wide_87 & vector_11.m256i_i64[2];
            *((uint64 *)&wide_30 + 1) = *((uint64 *)&wide_8 + 1) & vector_11.m256i_i64[3];
            *(uint128 *)vector_11.m256i_i8 = wide_29;
            *(uint128 *)&vector_11.m256i_u64[2] = wide_30;
            *(uint64 *)&wide_31 = wide_84 & vector_12.m256i_i64[0];
            *((uint64 *)&wide_31 + 1) = *((uint64 *)&wide_9 + 1) & vector_12.m256i_i64[1];
            *(uint64 *)&wide_32 = wide_85 & vector_12.m256i_i64[2];
            *((uint64 *)&wide_32 + 1) = *((uint64 *)&wide_10 + 1) & vector_12.m256i_i64[3];
            *(uint128 *)vector_12.m256i_i8 = wide_31;
            *(uint128 *)&vector_12.m256i_u64[2] = wide_32;
            *(uint64 *)&wide_33 = wide_29 | vector_10.m256i_i64[0];
            *((uint64 *)&wide_33 + 1) = vector_11.m256i_i64[1] | vector_10.m256i_i64[1];
            *(uint64 *)&wide_34 = wide_30 | vector_10.m256i_i64[2];
            *((uint64 *)&wide_34 + 1) = vector_11.m256i_i64[3] | vector_10.m256i_i64[3];
            *(uint128 *)vector_10.m256i_i8 = wide_33;
            *(uint128 *)&vector_10.m256i_u64[2] = wide_34;
            vector_13 = v256_pshufb(vector_1, (Vec256)online_crypto_block_ae99c0);
            wide_35 = *(uint128 *)vector_6.m256i_i8 | JOIN128(vector_8.m256i_u64[1], wide_25) | JOIN128(vector_9.m256i_u64[1], wide_27);
            wide_36 =
                *(uint128 *)&vector_6.m256i_u64[2] | JOIN128(vector_8.m256i_u64[3], wide_26) | JOIN128(vector_9.m256i_u64[3], wide_28);
            *(uint64 *)&wide_37 = wide_31 | vector_13.m256i_i64[0];
            *((uint64 *)&wide_37 + 1) = vector_12.m256i_i64[1] | vector_13.m256i_i64[1];
            *(uint64 *)&wide_38 = wide_32 | vector_13.m256i_i64[2];
            *((uint64 *)&wide_38 + 1) = vector_12.m256i_i64[3] | vector_13.m256i_i64[3];
            *(uint128 *)vector_8.m256i_i8 = wide_37;
            *(uint128 *)&vector_8.m256i_u64[2] = wide_38;
            vector_14 = v256_psrlq(vector_1, 12);
            vector_15 = v256_pshufb(vector_1, (Vec256)online_crypto_block_ae93a0);
            vector_16 = v256_psllq(vector_1, 4);
            *(uint128 *)pointer_2->m256i_i8 = wide_35;
            *(uint128 *)&pointer_2->m256i_u64[2] = wide_36;
            *(uint64 *)&wide_39 = wide_82 & vector_14.m256i_i64[0];
            *((uint64 *)&wide_39 + 1) = *((uint64 *)&wide_11 + 1) & vector_14.m256i_i64[1];
            *(uint64 *)&wide_40 = wide_83 & vector_14.m256i_i64[2];
            *((uint64 *)&wide_40 + 1) = *((uint64 *)&wide_12 + 1) & vector_14.m256i_i64[3];
            *(uint128 *)vector_14.m256i_i8 = wide_39;
            *(uint128 *)&vector_14.m256i_u64[2] = wide_40;
            *(uint64 *)&wide_41 = wide_80 & vector_16.m256i_i64[0];
            *((uint64 *)&wide_41 + 1) = *((uint64 *)&wide_13 + 1) & vector_16.m256i_i64[1];
            *(uint64 *)&wide_42 = wide_81 & vector_16.m256i_i64[2];
            *((uint64 *)&wide_42 + 1) = *((uint64 *)&wide_14 + 1) & vector_16.m256i_i64[3];
            *(uint128 *)vector_16.m256i_i8 = wide_41;
            *(uint128 *)&vector_16.m256i_u64[2] = wide_42;
            *(uint64 *)&wide_43 = wide_33 | wide_37;
            *((uint64 *)&wide_43 + 1) = vector_10.m256i_i64[1] | vector_8.m256i_i64[1];
            *(uint128 *)vector_8.m256i_i8 = wide_43;
            *(uint64 *)&wide_44 = vector_15.m256i_i64[0] | wide_39;
            *((uint64 *)&wide_44 + 1) = vector_15.m256i_i64[1] | vector_14.m256i_i64[1];
            *(uint64 *)&wide_45 = vector_15.m256i_i64[2] | wide_40;
            *((uint64 *)&wide_45 + 1) = vector_15.m256i_i64[3] | vector_14.m256i_i64[3];
            *(uint128 *)vector_15.m256i_i8 = wide_44;
            *(uint128 *)&vector_15.m256i_u64[2] = wide_45;
            *(uint64 *)&wide_46 = wide_44 | wide_41;
            *((uint64 *)&wide_46 + 1) = vector_15.m256i_i64[1] | vector_16.m256i_i64[1];
            *(uint128 *)vector_16.m256i_i8 = wide_46;
            *(uint64 *)&wide_47 = wide_33 | wide_37 | wide_44 | wide_41;
            *((uint64 *)&wide_47 + 1) = vector_8.m256i_i64[1] | vector_16.m256i_i64[1];
            *(uint128 *)pointer_2[1].m256i_i8 = wide_47;
            *(uint128 *)&pointer_2[1].m256i_u64[2] = JOIN128(vector_10.m256i_u64[3], wide_34) | JOIN128(vector_8.m256i_u64[3], wide_38) |
                                                     JOIN128(vector_15.m256i_u64[3], wide_45) | JOIN128(vector_16.m256i_u64[3], wide_42);
            value_2 = pointer_2[1].m256i_i64[3];
            value_3 = pointer_2->m256i_i64[1];
            value_4 = pointer_2->m256i_i64[2];
            value_5 = pointer_2->m256i_i64[3];
            value_6 = pointer_2[1].m256i_i64[0];
            value_7 = __ROR8__(value_2, 16);
            value_8 = __ROR8__(pointer_2->m256i_i64[0], 16);
            value_9 = __ROR8__(value_3, 16);
            value_10 = __ROR8__(value_4, 16);
            value_11 = __ROR8__(value_5, 16);
            value_12 = value_7 ^ value_2;
            value_13 = value_8 ^ pointer_2->m256i_i64[0];
            value_38 = value_7;
            value_14 = value_9 ^ value_3;
            value_15 = value_10 ^ value_4;
            value_16 = value_11 ^ value_5;
            value_17 = __ROR8__(value_13, 32) ^ value_12 ^ value_8;
            value_18 = __ROR8__(value_14, 32);
            value_19 = value_10 ^ value_14;
            value_20 = __ROR8__(value_6, 16);
            value_21 = value_20 ^ value_6;
            value_22 = __ROR8__(value_15, 32) ^ value_19;
            value_23 = value_9 ^ value_18 ^ value_12 ^ value_13;
            value_24 = pointer_2[1].m256i_i64[1];
            value_25 = value_11 ^ __ROR8__(value_16, 32) ^ value_12 ^ value_15;
            value_26 = value_20 ^ __ROR8__(value_21, 32) ^ value_12 ^ value_16;
            value_27 = __ROR8__(value_24, 16);
            value_28 = value_27 ^ value_24;
            value_29 = value_27 ^ value_21;
            value_30 = pointer_2[1].m256i_i64[2];
            pointer_2->m256i_i64[0] = value_17;
            pointer_2->m256i_i64[1] = value_23;
            pointer_2->m256i_i64[2] = value_22;
            pointer_2->m256i_i64[3] = value_25;
            pointer_2[1].m256i_i64[0] = value_26;
            value_31 = __ROR8__(value_28, 32) ^ value_29;
            pointer_2[1].m256i_i64[1] = value_31;
            value_32 = __ROR8__(value_30, 16);
            value_33 = value_32 ^ value_30;
            value_34 = __ROR8__(value_33, 32) ^ value_32 ^ value_28;
            pointer_2[1].m256i_i64[2] = value_34;
            value_35 = __ROR8__(value_12, 32) ^ value_38 ^ value_33;
            LOW32(value_12) = value_1;
            value_1 += 8;
            pointer_2[1].m256i_i64[3] = value_35;
            value_36 = (uint32)value_12 & 0xFFFFFFF8;
            pointer_2->m256i_i64[0] = pointer_1[value_36] ^ value_17;
            pointer_2->m256i_i64[1] = pointer_1[value_36 + 1] ^ value_23;
            pointer_2->m256i_i64[2] = pointer_1[value_36 + 2] ^ value_22;
            pointer_2->m256i_i64[3] = pointer_1[value_36 + 3] ^ value_25;
            pointer_2[1].m256i_i64[0] = pointer_1[value_36 + 4] ^ value_26;
            pointer_2[1].m256i_i64[1] = pointer_1[value_36 + 5] ^ value_31;
            pointer_2[1].m256i_i64[2] = pointer_1[value_36 + 6] ^ value_34;
            pointer_2[1].m256i_i64[3] = pointer_1[value_36 + 7] ^ value_35;
        } while (8LL * arg_1 != value_1);
    }
    br_aes_ct64_bitslice_Sbox(pointer_2->m256i_i64);
    *(uint128 *)vector_17.m256i_i8 = 0u;
    vector_17.m256i_i64[2] = 0;
    vector_17.m256i_i64[3] = 0;
    vector_18 = pointer_2[1];
    value_37 = 8 * arg_1;
    vector_19 = v256_psrlq(*pointer_2, 4);
    vector_20 = v256_pblendw(vector_17, *pointer_2, 17);
    vector_21 = v256_psrlq(*pointer_2, 12);
    vector_22 = v256_pshufb(*pointer_2, (Vec256)online_crypto_block_ae99c0);
    *(uint64 *)&wide_48 = vector_19.m256i_i32[0] & 0xFFF0000;
    *((uint64 *)&wide_48 + 1) = vector_19.m256i_i32[2] & 0xFFF0000;
    *(uint64 *)&wide_49 = vector_19.m256i_i32[4] & 0xFFF0000;
    *((uint64 *)&wide_49 + 1) = vector_19.m256i_i32[6] & 0xFFF0000;
    *(uint128 *)vector_19.m256i_i8 = wide_48;
    *(uint128 *)&vector_19.m256i_u64[2] = wide_49;
    *(uint64 *)&wide_50 = vector_21.m256i_i64[0] & 0xF000000000000LL;
    *((uint64 *)&wide_50 + 1) = vector_21.m256i_i64[1] & 0xF000000000000LL;
    *(uint64 *)&wide_51 = vector_21.m256i_i64[2] & 0xF000000000000LL;
    *((uint64 *)&wide_51 + 1) = vector_21.m256i_i64[3] & 0xF000000000000LL;
    *(uint128 *)vector_21.m256i_i8 = wide_50;
    *(uint128 *)&vector_21.m256i_u64[2] = wide_51;
    *(uint64 *)&wide_52 = wide_48 | vector_20.m256i_i64[0];
    *((uint64 *)&wide_52 + 1) = vector_19.m256i_i64[1] | vector_20.m256i_i64[1];
    *(uint64 *)&wide_53 = wide_49 | vector_20.m256i_i64[2];
    *((uint64 *)&wide_53 + 1) = vector_19.m256i_i64[3] | vector_20.m256i_i64[3];
    *(uint128 *)vector_20.m256i_i8 = wide_52;
    *(uint128 *)&vector_20.m256i_u64[2] = wide_53;
    vector_23 = v256_psllq(*pointer_2, 12);
    *(uint64 *)&wide_54 = vector_23.m256i_i32[0] & 0xF0000000;
    *((uint64 *)&wide_54 + 1) = vector_23.m256i_i32[2] & 0xF0000000;
    *(uint64 *)&wide_55 = vector_23.m256i_i32[4] & 0xF0000000;
    *((uint64 *)&wide_55 + 1) = vector_23.m256i_i32[6] & 0xF0000000;
    *(uint128 *)vector_23.m256i_i8 = wide_54;
    *(uint128 *)&vector_23.m256i_u64[2] = wide_55;
    *(uint64 *)&wide_56 = vector_22.m256i_i64[0] | wide_54;
    *((uint64 *)&wide_56 + 1) = vector_22.m256i_i64[1] | vector_23.m256i_i64[1];
    *(uint64 *)&wide_57 = vector_22.m256i_i64[2] | wide_55;
    *((uint64 *)&wide_57 + 1) = vector_22.m256i_i64[3] | vector_23.m256i_i64[3];
    *(uint128 *)vector_23.m256i_i8 = wide_56;
    *(uint128 *)&vector_23.m256i_u64[2] = wide_57;
    vector_24 = v256_pshufb(*pointer_2, (Vec256)online_crypto_block_ae93a0);
    vector_25 = v256_psllq(*pointer_2, 4);
    *(uint64 *)&wide_58 = vector_24.m256i_i64[0] | wide_50;
    *((uint64 *)&wide_58 + 1) = vector_24.m256i_i64[1] | vector_21.m256i_i64[1];
    *(uint64 *)&wide_59 = vector_24.m256i_i64[2] | wide_51;
    *((uint64 *)&wide_59 + 1) = vector_24.m256i_i64[3] | vector_21.m256i_i64[3];
    *(uint128 *)vector_24.m256i_i8 = wide_58;
    *(uint128 *)&vector_24.m256i_u64[2] = wide_59;
    *(uint64 *)&wide_60 = vector_25.m256i_i64[0] & 0xFFF0000000000000LL;
    *((uint64 *)&wide_60 + 1) = vector_25.m256i_i64[1] & 0xFFF0000000000000LL;
    *(uint64 *)&wide_61 = vector_25.m256i_i64[2] & 0xFFF0000000000000LL;
    *((uint64 *)&wide_61 + 1) = vector_25.m256i_i64[3] & 0xFFF0000000000000LL;
    *(uint128 *)vector_25.m256i_i8 = wide_60;
    *(uint128 *)&vector_25.m256i_u64[2] = wide_61;
    *(uint64 *)&wide_62 = wide_52 | wide_56;
    *((uint64 *)&wide_62 + 1) = vector_20.m256i_i64[1] | vector_23.m256i_i64[1];
    *(uint128 *)vector_20.m256i_i8 = wide_62;
    *(uint64 *)&wide_63 = wide_58 | wide_60;
    *((uint64 *)&wide_63 + 1) = vector_24.m256i_i64[1] | vector_25.m256i_i64[1];
    *(uint128 *)vector_25.m256i_i8 = wide_63;
    wide_64 = JOIN128(vector_20.m256i_u64[3], wide_53) | JOIN128(vector_23.m256i_u64[3], wide_57) |
              JOIN128(vector_24.m256i_u64[3], wide_59) | JOIN128(vector_25.m256i_u64[3], wide_61);
    *(uint128 *)vector_25.m256i_i8 = JOIN128(vector_20.m256i_u64[1], (uint64)wide_52 | (uint64)wide_56) |
                                     JOIN128(vector_25.m256i_u64[1], (uint64)wide_58 | (uint64)wide_60);
    vector_26 = v256_pshufb(vector_18, (Vec256)online_crypto_block_ae99c0);
    *(uint128 *)pointer_2->m256i_i8 = *(uint128 *)vector_25.m256i_i8;
    *(uint128 *)&pointer_2->m256i_u64[2] = wide_64;
    vector_27 = v256_pblendw(vector_17, vector_18, 17);
    vector_28 = v256_psrlq(vector_18, 4);
    *(uint64 *)&wide_65 = vector_28.m256i_i32[0] & 0xFFF0000;
    *((uint64 *)&wide_65 + 1) = vector_28.m256i_i32[2] & 0xFFF0000;
    *(uint64 *)&wide_66 = vector_28.m256i_i32[4] & 0xFFF0000;
    *((uint64 *)&wide_66 + 1) = vector_28.m256i_i32[6] & 0xFFF0000;
    *(uint128 *)vector_28.m256i_i8 = wide_65;
    *(uint128 *)&vector_28.m256i_u64[2] = wide_66;
    *(uint64 *)&wide_67 = wide_65 | vector_27.m256i_i64[0];
    *((uint64 *)&wide_67 + 1) = vector_28.m256i_i64[1] | vector_27.m256i_i64[1];
    *(uint64 *)&wide_68 = wide_66 | vector_27.m256i_i64[2];
    *((uint64 *)&wide_68 + 1) = vector_28.m256i_i64[3] | vector_27.m256i_i64[3];
    *(uint128 *)vector_27.m256i_i8 = wide_67;
    *(uint128 *)&vector_27.m256i_u64[2] = wide_68;
    vector_29 = v256_psllq(vector_18, 12);
    *(uint64 *)&wide_69 = vector_29.m256i_i32[0] & 0xF0000000;
    *((uint64 *)&wide_69 + 1) = vector_29.m256i_i32[2] & 0xF0000000;
    *(uint64 *)&wide_70 = vector_29.m256i_i32[4] & 0xF0000000;
    *((uint64 *)&wide_70 + 1) = vector_29.m256i_i32[6] & 0xF0000000;
    *(uint128 *)vector_29.m256i_i8 = wide_69;
    *(uint128 *)&vector_29.m256i_u64[2] = wide_70;
    *(uint64 *)&wide_71 = wide_69 | vector_26.m256i_i64[0];
    *((uint64 *)&wide_71 + 1) = vector_29.m256i_i64[1] | vector_26.m256i_i64[1];
    *(uint64 *)&wide_72 = wide_70 | vector_26.m256i_i64[2];
    *((uint64 *)&wide_72 + 1) = vector_29.m256i_i64[3] | vector_26.m256i_i64[3];
    *(uint128 *)vector_29.m256i_i8 = wide_71;
    *(uint128 *)&vector_29.m256i_u64[2] = wide_72;
    vector_30 = v256_psrlq(vector_18, 12);
    *(uint128 *)vector_27.m256i_i8 = JOIN128(vector_27.m256i_u64[1], wide_67) | JOIN128(vector_29.m256i_u64[1], wide_71);
    *(uint128 *)&vector_27.m256i_u64[2] = JOIN128(vector_27.m256i_u64[3], wide_68) | JOIN128(vector_29.m256i_u64[3], wide_72);
    vector_31 = v256_pshufb(vector_18, (Vec256)online_crypto_block_ae93a0);
    vector_32 = v256_psllq(vector_18, 4);
    *(uint64 *)&wide_73 = vector_30.m256i_i64[0] & 0xF000000000000LL;
    *((uint64 *)&wide_73 + 1) = vector_30.m256i_i64[1] & 0xF000000000000LL;
    *(uint64 *)&wide_74 = vector_30.m256i_i64[2] & 0xF000000000000LL;
    *((uint64 *)&wide_74 + 1) = vector_30.m256i_i64[3] & 0xF000000000000LL;
    *(uint128 *)vector_30.m256i_i8 = wide_73;
    *(uint128 *)&vector_30.m256i_u64[2] = wide_74;
    *(uint64 *)&wide_75 = vector_31.m256i_i64[0] | wide_73;
    *((uint64 *)&wide_75 + 1) = vector_31.m256i_i64[1] | vector_30.m256i_i64[1];
    *(uint64 *)&wide_76 = vector_31.m256i_i64[2] | wide_74;
    *((uint64 *)&wide_76 + 1) = vector_31.m256i_i64[3] | vector_30.m256i_i64[3];
    *(uint128 *)vector_31.m256i_i8 = wide_75;
    *(uint128 *)&vector_31.m256i_u64[2] = wide_76;
    *(uint64 *)&wide_77 = vector_32.m256i_i64[0] & 0xFFF0000000000000LL;
    *((uint64 *)&wide_77 + 1) = vector_32.m256i_i64[1] & 0xFFF0000000000000LL;
    *(uint64 *)&wide_78 = vector_32.m256i_i64[2] & 0xFFF0000000000000LL;
    *((uint64 *)&wide_78 + 1) = vector_32.m256i_i64[3] & 0xFFF0000000000000LL;
    *(uint128 *)vector_32.m256i_i8 = wide_77;
    *(uint128 *)&vector_32.m256i_u64[2] = wide_78;
    *(uint64 *)&wide_79 = wide_75 | wide_77;
    *((uint64 *)&wide_79 + 1) = vector_31.m256i_i64[1] | vector_32.m256i_i64[1];
    *(uint128 *)vector_32.m256i_i8 = wide_79;
    *(uint128 *)pointer_2[1].m256i_i8 = *(uint128 *)vector_27.m256i_i8 | JOIN128(vector_32.m256i_u64[1], (uint64)wide_75 | (uint64)wide_77);
    *(uint128 *)&pointer_2[1].m256i_u64[2] =
        *(uint128 *)&vector_27.m256i_u64[2] | JOIN128(vector_31.m256i_u64[3], wide_76) | JOIN128(vector_32.m256i_u64[3], wide_78);
    pointer_2->m256i_i64[0] ^= pointer_1[value_37];
    pointer_2->m256i_i64[1] ^= pointer_1[value_37 + 1];
    pointer_2->m256i_i64[2] ^= pointer_1[value_37 + 2];
    pointer_2->m256i_i64[3] ^= pointer_1[value_37 + 3];
    pointer_2[1].m256i_i64[0] ^= pointer_1[value_37 + 4];
    pointer_2[1].m256i_i64[1] ^= pointer_1[value_37 + 5];
    pointer_2[1].m256i_i64[2] ^= pointer_1[value_37 + 6];
    result = pointer_1[value_37 + 7];
    pointer_2[1].m256i_i64[3] ^= result;
    return result;
}

// Sets up AES CBC decryption, 32 bit version.
int64 br_aes_ct_cbcdec_init(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    *(uint64 *)arg_1 = &online_crypto_data_a3af30;
    result = br_aes_ct_keysched(arg_1 + 8, arg_2, arg_3);
    AT(uint32, arg_1, 248) = result;
    return result;
}

// Decrypts in CBC mode.
int64 br_aes_ct_cbcdec_run(void *pointer_1, int64 arg_1, uint64 arg_2, int64 arg_3) {
    int value_1;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8;
    uint64 value_2, value_7;
    int32 value_3, value_4, value_5, value_6, value_9, value_10, value_12, value_13;
    bool value_8;
    int64 result, value_11;
    Vec256 vector_1;
    uint8 buffer_1[480];
    uint32 *pointer_2;

    value_1 = *((uint32 *)pointer_1 + 62);
    pointer_2 = (uint32 *)pointer_1;
    br_aes_ct_skey_expand(buffer_1, value_1, (uint64)pointer_1 + 8);
    if (arg_3) {
        wide_1 = *(uint128 *)arg_1;
        value_2 = arg_2 + 16;
        value_11 = arg_1;
        while (1) {
            wide_2 = *(uint128 *)(value_2 - 16);
            wide_6 = wide_1;
            vector_1.m256i_i32[0] = wide_2;
            vector_1.m256i_i32[2] = DWORD1(wide_2);
            vector_1.m256i_i32[4] = DWORD2(wide_2);
            wide_8 = wide_2;
            vector_1.m256i_i32[6] = HIGH32(wide_2);
            if ((uint64)arg_3 < 0x20) {
                wide_3 = 0u;
                value_3 = 0;
                value_5 = 0;
                value_4 = 0;
            } else {
                wide_3 = *(uint128 *)value_2;
                value_3 = AT(uint32, value_2, 8);
                value_4 = *(uint32 *)value_2;
                value_5 = AT(uint32, value_2, 4);
            }
            vector_1.m256i_i32[1] = value_4;
            vector_1.m256i_i32[3] = value_5;
            vector_1.m256i_i32[5] = value_3;
            value_12 = value_4;
            value_13 = value_5;
            value_6 = value_3;
            wide_7 = wide_3;
            vector_1.m256i_i32[7] = HIGH32(wide_3);
            br_aes_ct_ortho((uint64 *)&vector_1);
            br_aes_ct_bitslice_decrypt(pointer_2[62], buffer_1, &vector_1);
            br_aes_ct_ortho((uint64 *)&vector_1);
            *(uint128 *)(value_2 - 16) =
                *(uint128 *)&PUT_DOWN(v_shufps(*(Vec128 *)vector_1.m256i_i8, *(Vec128 *)&vector_1.m256i_u64[2], 136)) ^ wide_6;
            if ((uint64)arg_3 <= 0x1F)
                break;
            *(uint64 *)&wide_4 = v_pshufd(*(Vec128 *)((char *)vector_1.m256i_i64 + 4), 232).m128i_u64[0];
            wide_5 = wide_7;
            value_7 = value_2 - 16;
            value_2 += 32LL;
            value_8 = arg_3 == 32;
            arg_3 -= 32;
            DWORD2(wide_4) = vector_1.m256i_i32[5];
            HIGH32(wide_4) = vector_1.m256i_i32[7];
            AT(uint128, value_7, 16) = wide_4 ^ wide_8;
            wide_1 = wide_5;
            if (value_8) {
                arg_1 = value_11;
                value_9 = value_12;
                value_10 = value_13;
                result = HIGH32(wide_5);
                goto LABEL_11;
            }
        }
        arg_1 = value_11;
        value_9 = wide_8;
        value_10 = DWORD1(wide_8);
        value_6 = DWORD2(wide_8);
        result = HIGH32(wide_8);
    } else {
        value_9 = *(uint32 *)arg_1;
        value_10 = AT(uint32, arg_1, 4);
        value_6 = AT(uint32, arg_1, 8);
        result = AT(uint32, arg_1, 12);
    }
LABEL_11:
    *(uint32 *)arg_1 = value_9;
    AT(uint32, arg_1, 4) = value_10;
    AT(uint32, arg_1, 8) = value_6;
    AT(uint32, arg_1, 12) = result;
    return result;
}

// Bitsliced AES S-box on 32 bit words.
int64 br_aes_ct_bitslice_Sbox(uint32 *pointer_1) {
    int value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_9, value_11, value_12, value_14, value_15, value_16, value_17;
    int value_18, value_20, value_21, value_23, value_26, value_27, value_28, value_29, value_30, value_31, value_32, value_36, value_37,
        value_38;
    int value_39, value_42, value_43, value_44, value_45, value_46, value_47, value_48, value_49, value_51, value_52, value_53, value_54,
        value_56;
    int value_58, value_59, value_60, value_61, value_62, value_63, value_64, value_65, value_66, value_67, value_68, value_69, value_70;
    uint32 value_8, value_10, value_13, value_19, value_22, value_24, value_25, value_33, value_34, value_35, value_40, value_41, value_50,
        value_55;
    uint32 value_57;
    int64 result;
    uint32 *pointer_2;
    uint32 *pointer_3;

    pointer_2 = pointer_1;
    value_1 = pointer_1[7];
    value_2 = pointer_1[6];
    value_3 = pointer_1[4];
    value_4 = pointer_2[2];
    value_5 = pointer_2[1];
    pointer_3 = pointer_2;
    value_62 = *pointer_2;
    value_6 = value_2 ^ pointer_2[5];
    value_7 = value_3 ^ value_4;
    value_70 = value_3 ^ value_4;
    value_54 = value_6 ^ *pointer_2;
    value_56 = value_1 ^ value_5;
    value_64 = value_54 ^ value_5;
    value_59 = value_3 ^ value_54;
    value_69 = value_1 ^ value_3;
    value_65 = value_3 ^ value_4 ^ value_1 ^ value_5;
    value_67 = value_1 ^ value_4;
    value_66 = value_1 ^ value_4 ^ value_54 ^ value_5;
    LOW32(pointer_2) = value_65 ^ pointer_2[3];
    value_8 = (uint32)pointer_2 ^ value_4;
    LOW32(pointer_2) = value_2 ^ (uint32)pointer_2;
    value_57 = value_8;
    value_9 = value_6 ^ value_8;
    value_10 = value_1 ^ value_3 ^ (uint32)pointer_2;
    value_11 = value_6 ^ value_8;
    value_12 = value_10 ^ value_6;
    value_68 = value_10 ^ value_11;
    value_13 = value_69 & (value_69 ^ (uint32)pointer_2);
    value_14 = value_13 ^ value_7 & value_68;
    value_15 = value_13 ^ value_67 & value_9;
    value_60 = value_62 ^ value_8;
    value_16 = value_15 ^ value_65 & value_8 ^ value_9 ^ value_67 ^ value_62 & value_59;
    value_17 = value_14 ^ value_56 ^ value_56 & value_12 ^ value_12 ^ value_54 & (value_54 ^ value_5);
    value_63 = value_1 ^ value_54;
    value_18 = value_12 ^ (value_1 ^ value_54) & (value_62 ^ value_10) ^ value_1 ^ (value_1 ^ value_5) & value_12;
    value_19 = value_14 ^ value_66 & (value_62 ^ value_8) ^ value_65 & value_8 ^ (uint32)pointer_2;
    LOW32(pointer_2) = value_17 & value_19;
    value_20 = value_15 ^ value_18;
    value_21 = value_16 ^ value_19;
    value_22 = value_16 ^ value_21 & ((uint32)pointer_2 ^ value_20);
    value_23 = value_22 & (value_62 ^ value_10);
    value_24 = (value_17 ^ value_20) & ((uint32)pointer_2 ^ value_16);
    value_25 = value_20 & ((uint32)pointer_2 ^ value_24);
    value_26 = value_20 ^ value_24;
    value_27 = value_25 ^ value_17;
    value_58 = (value_25 ^ value_17) & value_57;
    value_28 = value_26 ^ value_22;
    value_29 = value_65 & (value_25 ^ value_17);
    value_30 = value_26 ^ value_27;
    value_31 = (value_26 ^ value_22) & value_10;
    LOW32(pointer_2) = value_21 ^ value_22 & ((uint32)pointer_2 ^ value_20 ^ value_25);
    value_61 = value_30 & value_60;
    value_32 = value_26 & value_62;
    value_33 = (uint32)pointer_2 & value_54;
    value_34 = value_64 & (uint32)pointer_2;
    value_35 = value_22 ^ (uint32)pointer_2;
    LOW32(pointer_2) = value_30 ^ (uint32)pointer_2;
    value_36 = value_66 & value_30;
    value_55 = value_33;
    value_37 = value_35 & value_12;
    value_38 = value_23 ^ value_34;
    value_39 = value_26 & value_62 ^ value_23;
    value_40 = (value_26 ^ value_22 ^ (uint32)pointer_2) & value_68;
    value_41 = value_70 & (value_26 ^ value_22 ^ (uint32)pointer_2);
    value_42 = value_36 ^ value_59 & value_26;
    value_43 = value_29 ^ value_36;
    value_44 = value_40 ^ value_37 ^ value_31;
    value_45 = value_41 ^ value_69 & value_28;
    value_46 = value_37 ^ value_58 ^ value_32 ^ value_56 & value_35;
    value_47 = value_46 ^ value_63 & value_22;
    value_48 = value_45 ^ value_38 ^ value_46;
    value_49 = value_55 ^ value_45;
    value_50 = value_49 ^ value_40 ^ (uint32)pointer_2 & value_9;
    value_51 = value_43 ^ value_49;
    result = (uint32)~value_48;
    value_52 = value_50 ^ value_47;
    value_53 = value_51 ^ value_61 ^ value_37 ^ value_58;
    pointer_3[7] = value_44 ^ value_51;
    pointer_3[6] = ~(value_53 ^ value_44 ^ value_55);
    pointer_3[5] = ~(value_52 ^ value_44 ^ value_55 ^ value_41 ^ value_67 & (uint32)pointer_2);
    pointer_3[4] = value_53;
    pointer_3[3] = value_39 ^ value_51 ^ value_61;
    pointer_3[2] = value_52 ^ value_42;
    pointer_3[1] = ~(value_50 ^ value_38 ^ value_56 & value_35);
    *pointer_3 = result;
    return result;
}

// Switches 32 bit data between normal and bitsliced form.
int64 br_aes_ct_ortho(uint64 *pointer_1) {
    uint32 value_1, value_4;
    int value_2, value_3;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_7, vector_8, vector_9, vector_16, vector_19;
    uint128 wide_1, wide_3;
    Vec256 vector_6, vector_10, vector_11, vector_12, vector_13, vector_14, vector_15, vector_17, vector_18, vector_20, vector_21;
    int128 wide_2, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14, wide_15, wide_16;
    int128 wide_17;
    int64 result;

    value_1 = *((uint32 *)pointer_1 + 6);
    value_2 = *((uint32 *)pointer_1 + 7);
    value_3 = (value_1 >> 1) & 0x55555555;
    value_4 = (value_1 & 0x55555555) + 2 * (value_2 & 0xD5555555);
    vector_1 = v_paddd((Vec128) * ((uint32 *)pointer_1 + 5), (Vec128) * ((uint32 *)pointer_1 + 5));
    vector_1.m128i_i32[1] = value_3;
    vector_2.m128i_i64[0] = 0x55555555AAAAAAAALL;
    vector_2.m128i_i64[1] = 0x55555555AAAAAAAALL;
    vector_1.m128i_i32[3] = *((uint32 *)pointer_1 + 4) >> 1;
    vector_3 = v_pshufd(vector_1, 196);
    vector_4 = vector_2;
    vector_4.m128i_i32[1] = value_2 & 0xAAAAAAAA;
    wide_1 = *(uint128 *)&PUT_DOWN(
                 v_pshufd(v_pblendd(v_psrld((Vec128)*pointer_1, 1), v_paddd((Vec128)*pointer_1, (Vec128)*pointer_1), 2), 225)) &
                 JOIN128(0x55555555AAAAAAAALL, 0x55555555AAAAAAAALL) |
             *(uint128 *)&PUT_DOWN(v_pandn(vector_2, (Vec128)*pointer_1));
    vector_5 = (Vec128)pointer_1[1];
    vector_6.m256i_i32[0] = DWORD1(wide_1) >> 2;
    vector_6.m256i_i32[1] = DWORD1(wide_1) >> 2;
    vector_6.m256i_i32[2] = DWORD1(wide_1) >> 2;
    vector_6.m256i_i32[3] = DWORD1(wide_1) >> 2;
    vector_6.m256i_i32[4] = DWORD1(wide_1) >> 2;
    vector_6.m256i_i32[5] = DWORD1(wide_1) >> 2;
    vector_6.m256i_i32[6] = DWORD1(wide_1) >> 2;
    vector_6.m256i_i32[7] = DWORD1(wide_1) >> 2;
    vector_7 = v_psrld(vector_5, 1);
    vector_8 = (Vec128)(*(uint128 *)&vector_3 | *(uint128 *)&vector_4);
    wide_2 = online_crypto_block_aec600;
    wide_3 = *(uint128 *)&PUT_DOWN(v_pshufd(v_pblendd(vector_7, v_paddd(vector_5, vector_5), 2), 225)) &
                 JOIN128(0x55555555AAAAAAAALL, 0x55555555AAAAAAAALL) |
             *(uint128 *)&PUT_DOWN(v_pandn(vector_2, vector_5));
    vector_9.m128i_i64[0] = pointer_1[2];
    vector_9.m128i_i64[1] = vector_9.m128i_i64[0];
    DWORD2(wide_2) = (uint32)wide_1 >> 2;
    *(uint128 *)vector_10.m256i_i8 = wide_2;
    *(uint128 *)&vector_10.m256i_u64[2] = wide_1;
    wide_4 = *(uint128 *)&PUT_DOWN(
                 v_pblendd((Vec128)(*(uint128 *)&vector_3 & JOIN128(0x55555555AAAAAAAALL, 0x55555555AAAAAAAALL)), vector_8, 2)) |
             *(uint128 *)&PUT_DOWN(v_pblendd(vector_9, v_pcmpeqd(vector_7, vector_7), 2)) & online_crypto_block_ab6c40;
    *(Vec128 *)vector_11.m256i_i8 = v_pslld((Vec128)wide_3, 2);
    vector_11.m256i_i64[2] = 0;
    vector_11.m256i_i64[3] = 0;
    vector_12.m256i_i64[0] = wide_3;
    vector_12.m256i_i64[1] = wide_3;
    vector_12.m256i_i64[2] = wide_3;
    vector_12.m256i_i64[3] = wide_3;
    vector_13 = v256_pblendd(vector_10, vector_12, 192);
    vector_14 = v256_permq(v256_pblendd(v256_pblendd(vector_10, vector_12, 200), vector_11, 3), 78);
    *(uint64 *)&wide_5 = vector_14.m256i_i64[0] & 0x3333333333333333LL;
    *((uint64 *)&wide_5 + 1) = vector_14.m256i_i32[2] & 0xCCCCCCCC;
    *(uint64 *)&wide_6 = vector_14.m256i_i64[2] & 0xCCCCCCCCCCCCCCCCLL;
    *((uint64 *)&wide_6 + 1) = vector_14.m256i_i64[3] & 0xCCCCCCCC33333333LL;
    *(uint128 *)vector_14.m256i_i8 = wide_5;
    *(uint128 *)&vector_14.m256i_u64[2] = wide_6;
    vector_15 = v256_pblendd(v256_pblendd(vector_13, vector_6, 128), vector_11, 3);
    *(uint64 *)&wide_7 = vector_15.m256i_i64[0] & 0xCCCCCCCCCCCCCCCCLL;
    *((uint64 *)&wide_7 + 1) = vector_15.m256i_i64[1] & 0x433333333LL;
    *(uint64 *)&wide_8 = vector_15.m256i_i64[2] & 0x3333333333333333LL;
    *((uint64 *)&wide_8 + 1) = vector_15.m256i_i64[3] & 0x33333333CCCCCCCCLL;
    *(uint128 *)vector_12.m256i_i8 = wide_7;
    *(uint128 *)&vector_12.m256i_u64[2] = wide_8;
    wide_9 = *(uint128 *)&PUT_DOWN(v_psrlvd(v_pblendd((Vec128)wide_4, v_psllvd(vector_8, (Vec128)online_crypto_block_ab6c40), 2),
                                            (Vec128)online_crypto_block_ab5dd0)) &
             online_crypto_block_ab5fa0;
    vector_16 = v_punpcklqdq(v_pblendd(v_pslld((Vec128)value_4, 2), v_pshufd((Vec128)wide_4, 238), 2), vector_8);
    vector_16.m128i_i32[2] = value_4;
    wide_10 = *(uint128 *)&vector_16 & online_crypto_block_ab6f00;
    wide_11 = wide_10 | wide_9;
    *(uint128 *)vector_17.m256i_i8 = wide_10 | wide_9;
    vector_17.m256i_i64[2] = 0;
    vector_17.m256i_i64[3] = 0;
    vector_18 = v256_pblendd(vector_14, vector_17, 8);
    *(Vec128 *)vector_11.m256i_i8 = v_pslld((Vec128)(wide_10 | wide_9), 4);
    vector_11.m256i_i64[2] = 0;
    vector_11.m256i_i64[3] = 0;
    *(uint64 *)&wide_12 = vector_18.m256i_i64[0] | vector_15.m256i_i64[0] & 0xCCCCCCCCCCCCCCCCLL;
    *((uint64 *)&wide_12 + 1) = vector_18.m256i_i64[1] | vector_12.m256i_i64[1];
    vector_19.m128i_i64[0] = vector_18.m256i_i64[2] | vector_15.m256i_i64[2] & 0x3333333333333333LL;
    vector_19.m128i_i64[1] = vector_18.m256i_i64[3] | vector_12.m256i_i64[3];
    *(uint128 *)vector_18.m256i_i8 = wide_12;
    *(Vec128 *)&vector_18.m256i_u64[2] = vector_19;
    result = (uint32)(16 * (DWORD2(wide_10) | DWORD2(wide_9)));
    vector_20 = v256_psrlvd(v256_pblendd(vector_18, v256_psllvd(vector_17, vector_12), 8), (Vec256)online_crypto_block_ae7d80);
    DWORD2(wide_9) = 16 * (DWORD2(wide_10) | DWORD2(wide_9));
    LOW32(wide_9) = DWORD2(wide_9);
    DWORD1(wide_9) = DWORD2(wide_9);
    HIGH32(wide_9) = 16 * DWORD2(wide_11);
    *(Vec128 *)vector_18.m256i_i8 = v_punpckhdq((Vec128)wide_9, vector_19);
    *(uint128 *)&vector_18.m256i_u64[2] = wide_11;
    *(uint64 *)&wide_13 = vector_20.m256i_i64[0] & 0xF0F0F0F0F0F0F0FLL;
    *((uint64 *)&wide_13 + 1) = vector_20.m256i_i64[1] & 0xF0F0F0F00F0F0F0FLL;
    *(uint64 *)&wide_14 = vector_20.m256i_i64[2] & 0xF0F0F0F0F0F0F0FLL;
    *((uint64 *)&wide_14 + 1) = vector_20.m256i_i64[3] & 0xF0F0F0F0F0F0F0FLL;
    *(uint128 *)vector_17.m256i_i8 = wide_13;
    *(uint128 *)&vector_17.m256i_u64[2] = wide_14;
    vector_21 = v256_pblendd(vector_18, vector_11, 3);
    *(uint64 *)&wide_15 = vector_21.m256i_i64[0] & 0xF0F0F0F0F0F0F0F0LL;
    *((uint64 *)&wide_15 + 1) = vector_21.m256i_i64[1] & 0xF0F0F0FF0F0F0F0LL;
    *(uint64 *)&wide_16 = vector_21.m256i_i64[2] & 0xF0F0F0F0F0F0F0F0LL;
    *((uint64 *)&wide_16 + 1) = vector_21.m256i_i64[3] & 0xF0F0F0F0F0F0F0F0LL;
    *(uint128 *)vector_21.m256i_i8 = wide_15;
    *(uint128 *)&vector_21.m256i_u64[2] = wide_16;
    *(uint64 *)&wide_17 = wide_15 | vector_20.m256i_i64[0] & 0xF0F0F0F0F0F0F0FLL;
    *((uint64 *)&wide_17 + 1) = vector_21.m256i_i64[1] | vector_17.m256i_i64[1];
    *(uint128 *)pointer_1 = wide_17;
    *((uint128 *)pointer_1 + 1) =
        JOIN128(vector_21.m256i_u64[3], wide_16) | JOIN128(vector_17.m256i_u64[3], vector_20.m256i_i64[2] & 0xF0F0F0F0F0F0F0FLL);
    return result;
}

// Expands an AES key, 32 bit version.
int64 br_aes_ct_keysched(int64 arg_1, int64 arg_2, uint64 arg_3) {
    int64 result, value_1, value_2, value_4, value_7, value_12, value_13, value_18, value_19, value_20, value_21, value_24, value_25,
        value_26;
    int64 value_29, value_30, value_32, value_33, value_34, value_36;
    uint64 value_3, value_16, value_17, value_31, value_35;
    int value_5, value_6, value_8, value_9, value_10, value_11, value_14, value_15, value_22, value_23, value_27, value_28;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_11, vector_12, vector_13, vector_14, vector_15;
    Vec256 vector_6, vector_7, vector_8, vector_9, vector_10, vector_16, vector_17, vector_18;
    uint64 *pointer_1;
    uint8 buffer_1[4];
    uint32 buffer_2[119];

    if (arg_3 == 16) {
        value_1 = 10;
    } else if (arg_3 == 32) {
        value_1 = 14;
    } else {
        result = 0;
        if (arg_3 != 24)
            return result;
        value_1 = 12;
    }
    value_33 = value_1;
    value_2 = (uint32)(4 * value_1);
    value_32 = arg_1;
    value_31 = arg_3;
    value_3 = (uint32)(arg_3 >> 2);
    value_35 = arg_3 >> 2;
    if (value_3 < 4 || (char *)&value_36 + 8 * value_3 - 612 < (char *)buffer_2 || value_3 - 1 >= 0x20000000) {
        value_4 = 0;
    } else {
        value_22 = 0;
        if ((uint32)value_3 >= 0x20) {
            value_4 = (uint32)value_35 & 0xFFFFFFE0;
            value_23 = 0;
            value_24 = value_4;
            do {
                vector_13 = (Vec256)v256_permpd(AT(Vec256, arg_2, value_22), 216);
                vector_14 = (Vec256)v256_permpd(*(Vec256 *)(arg_2 + value_22 + 32), 216);
                vector_15 = (Vec256)v256_permpd(*(Vec256 *)(arg_2 + value_22 + 64), 216);
                vector_16 = *(Vec256 *)(arg_2 + value_22 + 96);
                value_22 += 128;
                *(Vec256 *)&buffer_2[value_23 + 7] = v256_shufps(vector_13, vector_13, 250);
                *(Vec256 *)&buffer_1[4 * value_23] = v256_shufps(vector_13, vector_13, 80);
                *(Vec256 *)&buffer_2[value_23 + 15] = v256_shufps(vector_14, vector_14, 80);
                *(Vec256 *)&buffer_2[value_23 + 23] = v256_shufps(vector_14, vector_14, 250);
                *(Vec256 *)&buffer_2[value_23 + 31] = v256_shufps(vector_15, vector_15, 80);
                vector_17 = v256_permq(vector_16, 216);
                *(Vec256 *)&buffer_2[value_23 + 39] = v256_shufps(vector_15, vector_15, 250);
                *(Vec256 *)&buffer_2[value_23 + 55] = v256_pshufd(vector_17, 250);
                *(Vec256 *)&buffer_2[value_23 + 47] = v256_pshufd(vector_17, 80);
                value_23 += 64;
                value_24 -= 32;
            } while (value_24);
            if ((uint32)value_3 == (uint32)value_4) {
                wide_15 = *(uint128 *)&vector_16.m256i_u64[2];
                value_8 = HIGH32(wide_15);
                goto LABEL_12;
            }
            if ((arg_3 & 0x70) == 0)
                goto LABEL_10;
        } else {
            value_4 = 0;
        }
        value_25 = value_4;
        value_4 = (uint32)value_35 & 0xFFFFFFFC;
        value_26 = value_25;
        value_27 = 2 * value_25;
        value_28 = 4 * value_25;
        value_29 = value_26 - value_4;
        do {
            wide_16 = AT(uint128, arg_2, value_28);
            *(uint128 *)vector_18.m256i_i8 = wide_16;
            vector_18.m256i_i64[2] = 0;
            vector_18.m256i_i64[3] = 0;
            value_28 += 16;
            *(Vec256 *)&buffer_1[4 * value_27] = v256_pshufd(v256_permq(vector_18, 216), 80);
            value_27 += 8;
            value_29 += 4;
        } while (value_29);
        if ((uint32)value_3 == (uint32)value_4) {
            value_8 = HIGH32(wide_16);
            goto LABEL_12;
        }
    }
LABEL_10:
    value_5 = 2 * value_4;
    value_6 = 4 * value_4;
    value_7 = value_3 - value_4;
    do {
        value_8 = AT(uint32, arg_2, value_6);
        value_6 += 4;
        *(uint32 *)&buffer_1[4 * value_5] = value_8;
        buffer_2[value_5] = value_8;
        value_5 += 2;
        --value_7;
    } while (value_7);
LABEL_12:
    value_9 = 0;
    value_10 = 0;
    value_11 = 0;
    value_34 = value_2;
    value_12 = value_35 - value_2 - 4;
    value_30 = (uint32)(2 * value_35);
    do {
        if (value_11) {
            if (value_31 >= 0x1C && value_11 == 4) {
                LOW32(wide_3) = value_8;
                DWORD1(wide_3) = value_8;
                DWORD2(wide_3) = value_8;
                HIGH32(wide_3) = value_8;
                LOW32(wide_4) = value_8;
                DWORD1(wide_4) = value_8;
                DWORD2(wide_4) = value_8;
                HIGH32(wide_4) = value_8;
                wide_17 = wide_3;
                wide_18 = wide_4;
                br_aes_ct_ortho((uint64 *)&wide_17);
                br_aes_ct_bitslice_Sbox(&wide_17);
                br_aes_ct_ortho((uint64 *)&wide_17);
                value_8 = wide_17;
            }
        } else {
            LOW32(wide_1) = __ROR4__(value_8, 8);
            DWORD1(wide_1) = wide_1;
            DWORD2(wide_1) = wide_1;
            HIGH32(wide_1) = wide_1;
            LOW32(wide_2) = wide_1;
            DWORD1(wide_2) = wide_1;
            DWORD2(wide_2) = wide_1;
            HIGH32(wide_2) = wide_1;
            wide_17 = wide_1;
            wide_18 = wide_2;
            br_aes_ct_ortho((uint64 *)&wide_17);
            br_aes_ct_bitslice_Sbox(&wide_17);
            br_aes_ct_ortho((uint64 *)&wide_17);
            value_8 = wide_17 ^ online_crypto_data_349e7a1[value_10];
        }
        ++value_11;
        value_8 ^= *(uint32 *)&buffer_1[4 * value_9];
        value_13 = value_9 + (int)value_30;
        *(uint32 *)&buffer_1[4 * value_13] = value_8;
        buffer_2[value_13] = value_8;
        value_14 = value_11 == value_35;
        if (value_11 == (uint32)value_35)
            value_11 = 0;
        value_9 += 2;
        value_10 += value_14;
        ++value_12;
    } while (value_12);
    value_15 = value_34;
    pointer_1 = (uint64 *)buffer_1;
    value_16 = -4;
    value_17 = (uint32)value_34;
    do {
        br_aes_ct_ortho(pointer_1);
        pointer_1 += 4;
        value_16 += 4LL;
    } while (value_16 < value_17);
    vector_1.m256_f32[0] = -3.0316488e-13;
    vector_1.m256_f32[1] = -3.0316488e-13;
    vector_1.m256_f32[2] = -3.0316488e-13;
    vector_1.m256_f32[3] = -3.0316488e-13;
    vector_1.m256_f32[4] = -3.0316488e-13;
    vector_1.m256_f32[5] = -3.0316488e-13;
    vector_1.m256_f32[6] = -3.0316488e-13;
    vector_1.m256_f32[7] = -3.0316488e-13;
    value_18 = value_32;
    value_19 = value_15 | 4u;
    value_20 = 0;
    value_21 = (uint32)value_19 & 0xFFFFFFF0;
    do {
        vector_2 = *(Vec256 *)&buffer_1[8 * value_20];
        vector_3 = *(Vec256 *)&buffer_2[2 * value_20 + 7];
        vector_4 = *(Vec256 *)&buffer_2[2 * value_20 + 15];
        vector_5 = *(Vec256 *)&buffer_2[2 * value_20 + 23];
        vector_6 = (Vec256)v256_shufps(vector_2, vector_3, 136);
        vector_7 = (Vec256)v256_shufps(vector_2, vector_3, 221);
        vector_8 = (Vec256)v256_shufps(vector_4, vector_5, 136);
        vector_9 = v256_permpd(vector_7, 216);
        vector_10 = v256_permpd((Vec256)v256_shufps(vector_4, vector_5, 221), 216);
        *(uint64 *)&wide_5 = vector_9.m256i_i64[0] & *(uint64 *)vector_1.m256_f32;
        *((uint64 *)&wide_5 + 1) = vector_9.m256i_i64[1] & *(uint64 *)&vector_1.m256_f32[2];
        *(uint64 *)&wide_6 = vector_9.m256i_i64[2] & *(uint64 *)&vector_1.m256_f32[4];
        *((uint64 *)&wide_6 + 1) = vector_9.m256i_i64[3] & *(uint64 *)&vector_1.m256_f32[6];
        *(uint128 *)vector_9.m256i_i8 = wide_5;
        *(uint128 *)&vector_9.m256i_u64[2] = wide_6;
        vector_11 = v256_andnps(vector_1, (Vec256)v256_permpd(vector_6, 216));
        *(uint64 *)&wide_7 = vector_10.m256i_i64[0] & *(uint64 *)vector_1.m256_f32;
        *((uint64 *)&wide_7 + 1) = vector_10.m256i_i64[1] & *(uint64 *)&vector_1.m256_f32[2];
        *(uint64 *)&wide_8 = vector_10.m256i_i64[2] & *(uint64 *)&vector_1.m256_f32[4];
        *((uint64 *)&wide_8 + 1) = vector_10.m256i_i64[3] & *(uint64 *)&vector_1.m256_f32[6];
        *(uint128 *)vector_10.m256i_i8 = wide_7;
        *(uint128 *)&vector_10.m256i_u64[2] = wide_8;
        vector_12 = v256_andnps(vector_1, (Vec256)v256_permpd(vector_8, 216));
        *(uint64 *)&wide_9 = wide_5 | *(uint64 *)vector_11.m256_f32;
        *((uint64 *)&wide_9 + 1) = vector_9.m256i_i64[1] | *(uint64 *)&vector_11.m256_f32[2];
        *(uint64 *)&wide_10 = wide_6 | *(uint64 *)&vector_11.m256_f32[4];
        *((uint64 *)&wide_10 + 1) = vector_9.m256i_i64[3] | *(uint64 *)&vector_11.m256_f32[6];
        *(uint64 *)&wide_11 = wide_7 | *(uint64 *)vector_12.m256_f32;
        *((uint64 *)&wide_11 + 1) = vector_10.m256i_i64[1] | *(uint64 *)&vector_12.m256_f32[2];
        *(uint64 *)&wide_12 = wide_8 | *(uint64 *)&vector_12.m256_f32[4];
        *((uint64 *)&wide_12 + 1) = vector_10.m256i_i64[3] | *(uint64 *)&vector_12.m256_f32[6];
        *(uint128 *)(value_18 + 4 * value_20) = wide_9;
        *(uint128 *)(value_18 + 4 * value_20 + 16) = wide_10;
        *(uint128 *)(value_18 + 4 * value_20 + 32) = wide_11;
        *(uint128 *)(value_18 + 4 * value_20 + 48) = wide_12;
        value_20 += 16;
    } while (value_21 != value_20);
    LOW32(wide_13) = 1431655765;
    DWORD1(wide_13) = 1431655765;
    DWORD2(wide_13) = 1431655765;
    HIGH32(wide_13) = 1431655765;
    LOW32(wide_14) = -1431655766;
    DWORD1(wide_14) = -1431655766;
    DWORD2(wide_14) = -1431655766;
    HIGH32(wide_14) = -1431655766;
    do {
        *(uint128 *)(value_18 + 4 * value_21) =
            *(uint128 *)&PUT_DOWN(v_shufps(*(Vec128 *)&buffer_1[8 * value_21], *(Vec128 *)&buffer_2[2 * value_21 + 3], 221)) & wide_14 |
            *(uint128 *)&PUT_DOWN(v_shufps(*(Vec128 *)&buffer_1[8 * value_21], *(Vec128 *)&buffer_2[2 * value_21 + 3], 136)) & wide_13;
        value_21 += 4;
    } while (value_19 != value_21);
    return value_33;
}

// Expands the compact 32 bit round keys.
int64 br_aes_ct_skey_expand(uint64 arg_1, int arg_2, uint64 arg_3) {
    int value_1, value_4, value_9;
    int64 result, value_2, value_6, value_7, value_8, value_10;
    uint32 value_3, value_5;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6;
    bool value_11;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6;

    value_1 = 4 * arg_2;
    result = (uint32)(value_1 + 4);
    if (value_1 != -4) {
        result = (uint32)result;
        if ((uint32)(value_1 - 12) > 0x7FFFFFF0 || arg_1 < arg_3 + 4LL * (uint32)result && arg_3 < arg_1 + 8LL * (uint32)result) {
            value_2 = 0;
            value_3 = 0;
            do {
            LABEL_5:
                value_4 = *(uint32 *)(arg_3 + 4 * value_2++);
                *(uint32 *)(arg_1 + 4LL * value_3) = 3 * (value_4 & 0x55555555);
                value_5 = value_4 & 0xAAAAAAAA | ((value_4 & 0xAAAAAAAA) >> 1);
                value_6 = value_3 + 1;
                value_3 += 2;
                *(uint32 *)(arg_1 + 4 * value_6) = value_5;
            } while ((uint32)result != value_2);
            return result;
        }
        value_7 = 0;
        value_2 = (uint32)result & 0xFFFFFFF8;
        value_3 = 2 * value_2;
        value_8 = value_2;
        do {
            wide_1 = *(uint128 *)(arg_3 + 2 * value_7);
            wide_2 = *(uint128 *)(arg_3 + 2 * value_7 + 16);
            value_9 = value_7;
            value_7 += 16;
            value_10 = value_9 & 0xFFFFFFF0;
            value_11 = value_8 == 8;
            value_8 -= 8;
            *(uint128 *)vector_1.m256i_i8 = wide_1 & JOIN128(0x5555555555555555LL, 0x5555555555555555LL);
            *(uint128 *)&vector_1.m256i_u64[2] = wide_2 & JOIN128(0x5555555555555555LL, 0x5555555555555555LL);
            *(uint128 *)vector_2.m256i_i8 = wide_1 & JOIN128(0xAAAAAAAAAAAAAAAALL, 0xAAAAAAAAAAAAAAAALL);
            *(uint128 *)&vector_2.m256i_u64[2] = wide_2 & JOIN128(0xAAAAAAAAAAAAAAAALL, 0xAAAAAAAAAAAAAAAALL);
            vector_3 = v256_paddd(vector_1, vector_1);
            *(uint64 *)&wide_3 = vector_1.m256i_i64[0] | vector_3.m256i_i64[0];
            *((uint64 *)&wide_3 + 1) = vector_1.m256i_i64[1] | vector_3.m256i_i64[1];
            *(uint64 *)&wide_4 = vector_1.m256i_i64[2] | vector_3.m256i_i64[2];
            *((uint64 *)&wide_4 + 1) = vector_1.m256i_i64[3] | vector_3.m256i_i64[3];
            *(uint128 *)vector_1.m256i_i8 = wide_3;
            *(uint128 *)&vector_1.m256i_u64[2] = wide_4;
            vector_4 = v256_psrld(vector_2, 1);
            *(uint64 *)&wide_5 = vector_4.m256i_i64[0] | vector_2.m256i_i64[0];
            *((uint64 *)&wide_5 + 1) = vector_4.m256i_i64[1] | vector_2.m256i_i64[1];
            *(uint64 *)&wide_6 = vector_4.m256i_i64[2] | vector_2.m256i_i64[2];
            *((uint64 *)&wide_6 + 1) = vector_4.m256i_i64[3] | vector_2.m256i_i64[3];
            *(uint128 *)vector_2.m256i_i8 = wide_5;
            *(uint128 *)&vector_2.m256i_u64[2] = wide_6;
            vector_5 = v256_punpckhdq(vector_1, vector_2);
            vector_6 = v256_punpckldq(vector_1, vector_2);
            *(Vec256 *)(arg_1 + 4 * value_10 + 32) = v256_perm2i128(vector_6, vector_5, 49);
            *(Vec256 *)(arg_1 + 4 * value_10) = v256_perm2i128(vector_6, vector_5, 32);
        } while (!value_11);
        if ((uint32)value_2 != (uint32)result)
            goto LABEL_5;
    }
    return result;
}

extern Vec256 ymmword_AEAEA0;

// Bitsliced AES decryption rounds on 32 bit words.
int64 br_aes_ct_bitslice_decrypt(int arg_1, uint32 *pointer_1, int *pointer_2) {
    int64 value_1, value_3, value_4, value_26, result, value_70;
    uint32 value_2;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_8, wide_9, wide_10, wide_11, wide_12, wide_15, wide_16, wide_17;
    int128 wide_18, wide_21, wide_22, wide_23, wide_24, wide_25, wide_28, wide_29, wide_30, wide_33, wide_34, wide_35, wide_36, wide_39;
    int128 wide_40, wide_41, wide_42, wide_43, wide_44, wide_45, wide_47, wide_48, wide_49, wide_50, wide_51, wide_52, wide_53, wide_54;
    int128 wide_55, wide_56, wide_57, wide_58;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_11, vector_12, vector_13, vector_14, vector_15,
        vector_16, vector_17;
    uint128 wide_7, wide_13, wide_14, wide_19, wide_20, wide_26, wide_27, wide_31, wide_32, wide_37, wide_38, wide_46;
    Vec128 vector_8, vector_9, vector_10, vector_18, vector_19, vector_20;
    int value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14, value_15, value_16, value_17,
        value_18;
    int value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_27, value_28, value_29, value_30, value_31, value_32,
        value_33;
    int value_34, value_35, value_36, value_37, value_38, value_39, value_40, value_41, value_42, value_43, value_44, value_45, value_46,
        value_47;
    int value_48, value_49, value_50, value_51, value_52, value_53, value_54, value_55, value_56, value_57, value_58, value_59, value_60,
        value_61;
    int value_62, value_63, value_64, value_65, value_66, value_67, value_68, value_69;
    int *pointer_3;

    value_1 = (uint32)(8 * arg_1);
    pointer_3 = pointer_2;
    *pointer_2 ^= pointer_1[value_1];
    pointer_2[1] ^= pointer_1[value_1 + 1];
    pointer_2[2] ^= pointer_1[value_1 + 2];
    pointer_2[3] ^= pointer_1[value_1 + 3];
    pointer_2[4] ^= pointer_1[value_1 + 4];
    pointer_2[5] ^= pointer_1[value_1 + 5];
    pointer_2[6] ^= pointer_1[value_1 + 6];
    pointer_2[7] ^= pointer_1[value_1 + 7];
    value_2 = arg_1 - 1;
    if (value_2) {
        LOW32(wide_1) = 768;
        DWORD1(wide_1) = 768;
        DWORD2(wide_1) = 768;
        HIGH32(wide_1) = 768;
        LOW32(wide_2) = 768;
        DWORD1(wide_2) = 768;
        DWORD2(wide_2) = 768;
        HIGH32(wide_2) = 768;
        LOW32(wide_3) = 15728640;
        DWORD1(wide_3) = 15728640;
        DWORD2(wide_3) = 15728640;
        HIGH32(wide_3) = 15728640;
        LOW32(wide_4) = 15728640;
        DWORD1(wide_4) = 15728640;
        DWORD2(wide_4) = 15728640;
        HIGH32(wide_4) = 15728640;
        LOW32(wide_5) = 64512;
        DWORD1(wide_5) = 64512;
        DWORD2(wide_5) = 64512;
        HIGH32(wide_5) = 64512;
        LOW32(wide_6) = 64512;
        DWORD1(wide_6) = 64512;
        DWORD2(wide_6) = 64512;
        HIGH32(wide_6) = 64512;
        value_3 = 8LL * value_2;
        value_4 = value_2 - 1LL;
        wide_55 = wide_1;
        wide_56 = wide_2;
        LOW32(wide_1) = 983040;
        DWORD1(wide_1) = 983040;
        DWORD2(wide_1) = 983040;
        HIGH32(wide_1) = 983040;
        LOW32(wide_2) = 983040;
        DWORD1(wide_2) = 983040;
        DWORD2(wide_2) = 983040;
        HIGH32(wide_2) = 983040;
        wide_53 = wide_3;
        wide_54 = wide_4;
        LOW32(wide_3) = -1073741824;
        DWORD1(wide_3) = -1073741824;
        DWORD2(wide_3) = -1073741824;
        HIGH32(wide_3) = -1073741824;
        LOW32(wide_4) = -1073741824;
        DWORD1(wide_4) = -1073741824;
        DWORD2(wide_4) = -1073741824;
        HIGH32(wide_4) = -1073741824;
        wide_57 = wide_5;
        wide_58 = wide_6;
        wide_51 = wide_1;
        wide_52 = wide_2;
        LOW32(wide_1) = 1056964608;
        DWORD1(wide_1) = 1056964608;
        DWORD2(wide_1) = 1056964608;
        HIGH32(wide_1) = 1056964608;
        LOW32(wide_2) = 1056964608;
        DWORD1(wide_2) = 1056964608;
        DWORD2(wide_2) = 1056964608;
        HIGH32(wide_2) = 1056964608;
        wide_49 = wide_3;
        wide_50 = wide_4;
        wide_47 = wide_1;
        wide_48 = wide_2;
        do {
            vector_1 = *(Vec256 *)pointer_3;
            value_70 = value_4;
            wide_7 = JOIN128(vector_1.m256i_u64[1], *(uint64 *)pointer_3) & *(uint128 *)ymmword_AEAEA0.m256_f32;
            wide_8 = *(uint128 *)&vector_1.m256i_u64[2] & *(uint128 *)&ymmword_AEAEA0.m256_f32[4];
            vector_2 = v256_pslld(*(Vec256 *)pointer_3, 2);
            *(uint64 *)&wide_9 = vector_2.m256i_i64[0] & wide_57;
            *((uint64 *)&wide_9 + 1) = vector_2.m256i_i64[1] & *((uint64 *)&wide_57 + 1);
            *(uint64 *)&wide_10 = vector_2.m256i_i64[2] & wide_58;
            *((uint64 *)&wide_10 + 1) = vector_2.m256i_i64[3] & *((uint64 *)&wide_58 + 1);
            *(uint128 *)vector_2.m256i_i8 = wide_9;
            *(uint128 *)&vector_2.m256i_u64[2] = wide_10;
            vector_3 = v256_pslld(*(Vec256 *)pointer_3, 4);
            *(uint64 *)&wide_11 = vector_3.m256i_i64[0] & wide_53;
            *((uint64 *)&wide_11 + 1) = vector_3.m256i_i64[1] & *((uint64 *)&wide_53 + 1);
            *(uint64 *)&wide_12 = vector_3.m256i_i64[2] & wide_54;
            *((uint64 *)&wide_12 + 1) = vector_3.m256i_i64[3] & *((uint64 *)&wide_54 + 1);
            *(uint128 *)vector_3.m256i_i8 = wide_11;
            *(uint128 *)&vector_3.m256i_u64[2] = wide_12;
            wide_13 = JOIN128(vector_2.m256i_u64[1], wide_9) | JOIN128(*((uint64 *)&wide_7 + 1), *(uint64 *)pointer_3 & 0xFF000000FFLL);
            wide_14 = JOIN128(vector_2.m256i_u64[3], wide_10) | JOIN128(*((uint64 *)&wide_8 + 1), vector_1.m256i_i64[2] & 0xFF000000FFLL);
            vector_4 = v256_psrld(*(Vec256 *)pointer_3, 6);
            *(uint64 *)&wide_15 = vector_4.m256i_i64[0] & wide_55;
            *((uint64 *)&wide_15 + 1) = vector_4.m256i_i64[1] & *((uint64 *)&wide_55 + 1);
            *(uint64 *)&wide_16 = vector_4.m256i_i64[2] & wide_56;
            *((uint64 *)&wide_16 + 1) = vector_4.m256i_i64[3] & *((uint64 *)&wide_56 + 1);
            *(uint128 *)vector_4.m256i_i8 = wide_15;
            *(uint128 *)&vector_4.m256i_u64[2] = wide_16;
            *(uint128 *)vector_4.m256i_i8 = JOIN128(vector_4.m256i_u64[1], wide_15) | JOIN128(vector_3.m256i_u64[1], wide_11);
            *(uint128 *)&vector_4.m256i_u64[2] = JOIN128(vector_4.m256i_u64[3], wide_16) | JOIN128(vector_3.m256i_u64[3], wide_12);
            vector_5 = v256_pslld(*(Vec256 *)pointer_3, 6);
            *(uint64 *)&wide_17 = vector_5.m256i_i64[0] & wide_49;
            *((uint64 *)&wide_17 + 1) = vector_5.m256i_i64[1] & *((uint64 *)&wide_49 + 1);
            *(uint64 *)&wide_18 = vector_5.m256i_i64[2] & wide_50;
            *((uint64 *)&wide_18 + 1) = vector_5.m256i_i64[3] & *((uint64 *)&wide_50 + 1);
            *(uint128 *)vector_5.m256i_i8 = wide_17;
            *(uint128 *)&vector_5.m256i_u64[2] = wide_18;
            wide_19 = wide_13 | *(uint128 *)vector_4.m256i_i8;
            wide_20 = wide_14 | *(uint128 *)&vector_4.m256i_u64[2];
            vector_6 = v256_psrld(*(Vec256 *)pointer_3, 4);
            *(uint64 *)&wide_21 = vector_6.m256i_i64[0] & wide_51;
            *((uint64 *)&wide_21 + 1) = vector_6.m256i_i64[1] & *((uint64 *)&wide_51 + 1);
            *(uint64 *)&wide_22 = vector_6.m256i_i64[2] & wide_52;
            *((uint64 *)&wide_22 + 1) = vector_6.m256i_i64[3] & *((uint64 *)&wide_52 + 1);
            *(uint128 *)vector_6.m256i_i8 = wide_21;
            *(uint128 *)&vector_6.m256i_u64[2] = wide_22;
            vector_7 = v256_psrld(*(Vec256 *)pointer_3, 2);
            *(uint64 *)&wide_23 = vector_7.m256i_i64[0] & wide_47;
            *((uint64 *)&wide_23 + 1) = vector_7.m256i_i64[1] & *((uint64 *)&wide_47 + 1);
            *(uint64 *)&wide_24 = vector_7.m256i_i64[2] & wide_48;
            *((uint64 *)&wide_24 + 1) = vector_7.m256i_i64[3] & *((uint64 *)&wide_48 + 1);
            *(uint128 *)vector_7.m256i_i8 = wide_23;
            *(uint128 *)&vector_7.m256i_u64[2] = wide_24;
            *(uint128 *)vector_7.m256i_i8 =
                JOIN128(vector_6.m256i_u64[1], wide_21) | JOIN128(vector_5.m256i_u64[1], wide_17) | JOIN128(vector_7.m256i_u64[1], wide_23);
            *(uint128 *)&vector_7.m256i_u64[2] =
                JOIN128(vector_6.m256i_u64[3], wide_22) | JOIN128(vector_5.m256i_u64[3], wide_18) | JOIN128(vector_7.m256i_u64[3], wide_24);
            vector_8 = v_pshufd((Vec128)(wide_19 | *(uint128 *)vector_7.m256i_i8), 71);
            *(uint128 *)pointer_3 = wide_19 | *(uint128 *)vector_7.m256i_i8;
            *((uint128 *)pointer_3 + 1) = wide_20 | *(uint128 *)&vector_7.m256i_u64[2];
            *(Vec128 *)vector_5.m256i_i8 = v_pshufd((Vec128)(wide_20 | *(uint128 *)&vector_7.m256i_u64[2]), 146);
            value_5 = pointer_3[7];
            vector_9 = v_pblendd((Vec128)0, *(Vec128 *)vector_5.m256i_i8, 2);
            wide_25 = *(uint128 *)&vector_8 ^ *(uint128 *)&vector_9 ^
                      *(uint128 *)&PUT_DOWN(v_pblendd((Vec128)(wide_19 | *(uint128 *)vector_7.m256i_i8),
                                                      v_pshufd((Vec128)(wide_20 | *(uint128 *)&vector_7.m256i_u64[2]), 238), 2));
            DWORD1(wide_26) = wide_25;
            DWORD2(wide_26) = wide_25;
            HIGH32(wide_26) = wide_25;
            pointer_3[7] = pointer_3[6] ^ ((uint64)(vector_8.m128i_i64[0] ^ vector_9.m128i_i64[0]) >> 32);
            LOW32(wide_26) = pointer_3[2] ^ value_5;
            value_6 = pointer_3[5] ^ wide_26;
            vector_10 = (Vec128)(*((uint64 *)pointer_3 + 2) ^ wide_26);
            AT(uint64, pointer_3, 5) = vector_10.m128i_i64[0];
            AT(uint128, pointer_3, 1) =
                *(uint128 *)&PUT_DOWN(v_pblendd(*(Vec128 *)vector_5.m256i_i8, v_pcmpeqd(vector_10, vector_10), 2)) ^ wide_25;
            *pointer_3 = ~value_6;
            br_aes_ct_bitslice_Sbox(pointer_3);
            value_7 = pointer_3[4];
            value_8 = pointer_3[3];
            value_9 = pointer_3[1];
            value_10 = pointer_3[5];
            value_11 = *pointer_3;
            value_12 = pointer_3[6];
            value_13 = pointer_3[2];
            value_14 = pointer_2[7];
            value_15 = value_11 ^ value_8;
            value_16 = value_12 ^ value_9 ^ value_8;
            value_17 = value_15 ^ value_10;
            value_18 = value_12 ^ value_15;
            value_19 = value_9 ^ value_7 ^ value_12;
            value_20 = value_14 ^ value_9 ^ value_7;
            value_21 = value_13 ^ value_14;
            pointer_2[7] = value_19;
            value_22 = value_21 ^ value_7;
            value_23 = value_10 ^ value_11 ^ value_13;
            value_24 = ~value_20;
            value_25 = ~(value_10 ^ value_21);
            pointer_2[6] = value_17;
            pointer_2[5] = value_22;
            pointer_2[4] = value_16;
            pointer_2[3] = value_23;
            pointer_2[2] = value_24;
            pointer_2[1] = value_18;
            *pointer_2 = value_25;
            value_26 = (uint32)value_3 & 0xFFFFFFF8;
            value_27 = pointer_1[value_26] ^ value_25;
            *pointer_2 = value_27;
            value_28 = pointer_1[value_26 + 1] ^ value_18;
            pointer_2[1] = value_28;
            value_29 = pointer_1[value_26 + 2] ^ value_24;
            value_61 = __ROR4__(value_28, 8);
            pointer_2[2] = value_29;
            value_30 = pointer_1[value_26 + 3] ^ value_23;
            pointer_2[3] = value_30;
            value_31 = pointer_1[value_26 + 4] ^ value_16;
            pointer_2[4] = value_31;
            value_59 = value_31;
            value_32 = pointer_1[value_26 + 5] ^ value_22;
            pointer_2[5] = value_32;
            value_33 = pointer_1[value_26 + 6] ^ value_17;
            value_68 = __ROR4__(value_32, 8);
            pointer_2[6] = value_33;
            value_69 = __ROR4__(value_33, 8);
            value_62 = value_29 ^ value_28;
            value_66 = pointer_1[value_26 + 7] ^ value_19;
            value_67 = __ROR4__(value_66, 8);
            value_65 = __ROR4__(value_27, 8);
            value_34 = __ROR4__(value_28 ^ value_61 ^ value_69 ^ value_66 ^ value_68 ^ value_32, 16) ^ value_27 ^ value_32 ^ value_61 ^
                       value_65 ^ value_67 ^ value_69;
            value_64 = __ROR4__(value_30, 8);
            value_35 = value_28;
            value_36 = __ROR4__(value_29, 8);
            value_63 = value_27 ^ value_35;
            value_37 = value_65 ^ value_68 ^ value_32;
            value_60 = __ROR4__(value_59, 8);
            *pointer_2 = value_67 ^ __ROR4__(value_27 ^ value_32 ^ value_65 ^ value_68 ^ value_33, 16) ^ value_66 ^ value_33 ^ value_37;
            pointer_2[1] = value_68 ^ value_34;
            value_3 -= 8;
            pointer_2[2] = value_33 ^ __ROR4__(value_36 ^ value_33 ^ value_27 ^ value_67 ^ value_69 ^ value_29, 16) ^ value_36 ^ value_61 ^
                           value_63 ^ value_67 ^ value_69;
            pointer_2[3] = value_33 ^ value_64 ^
                           __ROR4__(value_65 ^ value_33 ^ value_67 ^ value_30 ^ value_63 ^ value_66 ^ value_68 ^ value_32 ^ value_64, 16) ^
                           value_36 ^ value_29 ^ value_63 ^ value_37;
            pointer_2[4] = __ROR4__(value_66 ^ value_62 ^ value_61 ^ value_69 ^ value_68 ^ value_32 ^ value_60 ^ value_59, 16) ^ value_64 ^
                           value_30 ^ value_62 ^ value_67 ^ value_69 ^ value_61 ^ value_68 ^ value_32 ^ value_60;
            pointer_2[5] = value_68 ^ value_33 ^
                           __ROR4__(value_67 ^ value_69 ^ value_36 ^ value_68 ^ value_32 ^ value_33 ^ value_30 ^ value_29, 16) ^ value_60 ^
                           value_59 ^ value_30 ^ value_29 ^ value_67 ^ value_69 ^ value_36;
            pointer_3 = pointer_2;
            pointer_2[6] = __ROR4__(value_67 ^ value_69 ^ value_33 ^ value_64 ^ value_66 ^ value_59 ^ value_30, 16) ^ value_32 ^ value_59 ^
                           value_30 ^ value_64 ^ value_67 ^ value_69 ^ value_66 ^ value_68;
            value_4 = value_70 - 1;
            pointer_2[7] = value_69 ^ __ROR4__(value_59 ^ value_32 ^ value_60 ^ value_67 ^ value_66, 16) ^ value_33 ^ value_59 ^ value_32 ^
                           value_60 ^ value_67;
        } while ((uint32)value_70);
    }
    vector_11 = *(Vec256 *)pointer_3;
    wide_27 = JOIN128(vector_11.m256i_u64[1], *(uint64 *)pointer_3) & *(uint128 *)ymmword_AEAEA0.m256_f32;
    wide_28 = *(uint128 *)&vector_11.m256i_u64[2] & *(uint128 *)&ymmword_AEAEA0.m256_f32[4];
    vector_12 = v256_pslld(*(Vec256 *)pointer_3, 2);
    *(uint64 *)&wide_29 = vector_12.m256i_i64[0] & 0xFC000000FC00LL;
    *((uint64 *)&wide_29 + 1) = vector_12.m256i_i64[1] & 0xFC000000FC00LL;
    *(uint64 *)&wide_30 = vector_12.m256i_i64[2] & 0xFC000000FC00LL;
    *((uint64 *)&wide_30 + 1) = vector_12.m256i_i64[3] & 0xFC000000FC00LL;
    *(uint128 *)vector_12.m256i_i8 = wide_29;
    *(uint128 *)&vector_12.m256i_u64[2] = wide_30;
    wide_31 = JOIN128(vector_12.m256i_u64[1], wide_29) | JOIN128(*((uint64 *)&wide_27 + 1), *(uint64 *)pointer_3 & 0xFF000000FFLL);
    wide_32 = JOIN128(vector_12.m256i_u64[3], wide_30) | JOIN128(*((uint64 *)&wide_28 + 1), vector_11.m256i_i64[2] & 0xFF000000FFLL);
    vector_13 = v256_psrld(*(Vec256 *)pointer_3, 6);
    *(uint64 *)&wide_33 = vector_13.m256i_i64[0] & 0x30000000300LL;
    *((uint64 *)&wide_33 + 1) = vector_13.m256i_i64[1] & 0x30000000300LL;
    *(uint64 *)&wide_34 = vector_13.m256i_i64[2] & 0x30000000300LL;
    *((uint64 *)&wide_34 + 1) = vector_13.m256i_i64[3] & 0x30000000300LL;
    *(uint128 *)vector_13.m256i_i8 = wide_33;
    *(uint128 *)&vector_13.m256i_u64[2] = wide_34;
    vector_14 = v256_pslld(*(Vec256 *)pointer_3, 4);
    *(uint64 *)&wide_35 = vector_14.m256i_i64[0] & 0xF0000000F00000LL;
    *((uint64 *)&wide_35 + 1) = vector_14.m256i_i64[1] & 0xF0000000F00000LL;
    *(uint64 *)&wide_36 = vector_14.m256i_i64[2] & 0xF0000000F00000LL;
    *((uint64 *)&wide_36 + 1) = vector_14.m256i_i64[3] & 0xF0000000F00000LL;
    *(uint128 *)vector_14.m256i_i8 = wide_35;
    *(uint128 *)&vector_14.m256i_u64[2] = wide_36;
    *(uint128 *)vector_13.m256i_i8 = JOIN128(vector_13.m256i_u64[1], wide_33) | JOIN128(vector_14.m256i_u64[1], wide_35);
    *(uint128 *)&vector_13.m256i_u64[2] = JOIN128(vector_13.m256i_u64[3], wide_34) | JOIN128(vector_14.m256i_u64[3], wide_36);
    vector_14.m256i_i32[0] = 983040;
    vector_14.m256i_i32[1] = 983040;
    vector_14.m256i_i32[2] = 983040;
    vector_14.m256i_i32[3] = 983040;
    vector_14.m256i_i32[4] = 983040;
    vector_14.m256i_i32[5] = 983040;
    vector_14.m256i_i32[6] = 983040;
    vector_14.m256i_i32[7] = 983040;
    wide_37 = wide_31 | *(uint128 *)vector_13.m256i_i8;
    wide_38 = wide_32 | *(uint128 *)&vector_13.m256i_u64[2];
    vector_15 = v256_psrld(*(Vec256 *)pointer_3, 4);
    *(uint64 *)&wide_39 = vector_15.m256i_i64[0] & vector_14.m256i_i64[0];
    *((uint64 *)&wide_39 + 1) = vector_15.m256i_i64[1] & vector_14.m256i_i64[1];
    *(uint64 *)&wide_40 = vector_15.m256i_i64[2] & vector_14.m256i_i64[2];
    *((uint64 *)&wide_40 + 1) = vector_15.m256i_i64[3] & vector_14.m256i_i64[3];
    *(uint128 *)vector_15.m256i_i8 = wide_39;
    *(uint128 *)&vector_15.m256i_u64[2] = wide_40;
    vector_16 = v256_pslld(*(Vec256 *)pointer_3, 6);
    vector_17 = v256_psrld(*(Vec256 *)pointer_3, 2);
    *(uint64 *)&wide_41 = vector_16.m256i_i64[0] & 0xC0000000C0000000LL;
    *((uint64 *)&wide_41 + 1) = vector_16.m256i_i64[1] & 0xC0000000C0000000LL;
    *(uint64 *)&wide_42 = vector_16.m256i_i64[2] & 0xC0000000C0000000LL;
    *((uint64 *)&wide_42 + 1) = vector_16.m256i_i64[3] & 0xC0000000C0000000LL;
    *(uint128 *)vector_16.m256i_i8 = wide_41;
    *(uint128 *)&vector_16.m256i_u64[2] = wide_42;
    *(uint128 *)vector_15.m256i_i8 = JOIN128(vector_15.m256i_u64[1], wide_39) | JOIN128(vector_16.m256i_u64[1], wide_41);
    *(uint128 *)&vector_15.m256i_u64[2] = JOIN128(vector_15.m256i_u64[3], wide_40) | JOIN128(vector_16.m256i_u64[3], wide_42);
    vector_16.m256i_i32[0] = 1056964608;
    vector_16.m256i_i32[1] = 1056964608;
    vector_16.m256i_i32[2] = 1056964608;
    vector_16.m256i_i32[3] = 1056964608;
    vector_16.m256i_i32[4] = 1056964608;
    vector_16.m256i_i32[5] = 1056964608;
    vector_16.m256i_i32[6] = 1056964608;
    vector_16.m256i_i32[7] = 1056964608;
    *(uint64 *)&wide_43 = vector_17.m256i_i64[0] & vector_16.m256i_i64[0];
    *((uint64 *)&wide_43 + 1) = vector_17.m256i_i64[1] & vector_16.m256i_i64[1];
    *(uint64 *)&wide_44 = vector_17.m256i_i64[2] & vector_16.m256i_i64[2];
    *((uint64 *)&wide_44 + 1) = vector_17.m256i_i64[3] & vector_16.m256i_i64[3];
    *(uint128 *)vector_17.m256i_i8 = wide_43;
    *(uint128 *)&vector_17.m256i_u64[2] = wide_44;
    *(uint128 *)vector_17.m256i_i8 = *(uint128 *)vector_15.m256i_i8 | JOIN128(vector_17.m256i_u64[1], wide_43);
    *(uint128 *)&vector_17.m256i_u64[2] = *(uint128 *)&vector_15.m256i_u64[2] | JOIN128(vector_17.m256i_u64[3], wide_44);
    vector_18 = v_pshufd((Vec128)(wide_37 | *(uint128 *)vector_17.m256i_i8), 71);
    *(uint128 *)pointer_3 = wide_37 | *(uint128 *)vector_17.m256i_i8;
    *((uint128 *)pointer_3 + 1) = wide_38 | *(uint128 *)&vector_17.m256i_u64[2];
    *(Vec128 *)vector_16.m256i_i8 = v_pshufd((Vec128)(wide_38 | *(uint128 *)&vector_17.m256i_u64[2]), 146);
    value_38 = pointer_3[7];
    vector_19 = v_pblendd((Vec128)0, *(Vec128 *)vector_16.m256i_i8, 2);
    wide_45 = *(uint128 *)&vector_18 ^ *(uint128 *)&vector_19 ^
              *(uint128 *)&PUT_DOWN(v_pblendd((Vec128)(wide_37 | *(uint128 *)vector_17.m256i_i8),
                                              v_pshufd((Vec128)(wide_38 | *(uint128 *)&vector_17.m256i_u64[2]), 238), 2));
    DWORD1(wide_46) = wide_45;
    DWORD2(wide_46) = wide_45;
    HIGH32(wide_46) = wide_45;
    pointer_3[7] = pointer_3[6] ^ ((uint64)(vector_18.m128i_i64[0] ^ vector_19.m128i_i64[0]) >> 32);
    LOW32(wide_46) = pointer_3[2] ^ value_38;
    value_39 = pointer_3[5] ^ wide_46;
    vector_20 = (Vec128)(*((uint64 *)pointer_3 + 2) ^ wide_46);
    AT(uint64, pointer_3, 5) = vector_20.m128i_i64[0];
    AT(uint128, pointer_3, 1) =
        *(uint128 *)&PUT_DOWN(v_pblendd(*(Vec128 *)vector_16.m256i_i8, v_pcmpeqd(vector_20, vector_20), 2)) ^ wide_45;
    *pointer_3 = ~value_39;
    br_aes_ct_bitslice_Sbox(pointer_3);
    value_40 = pointer_3[5];
    value_41 = pointer_3[1];
    value_42 = pointer_3[2];
    value_43 = pointer_3[6];
    value_44 = pointer_3[7];
    value_45 = pointer_3[3];
    value_46 = value_41 ^ value_45;
    value_47 = *pointer_3 ^ value_45;
    value_48 = value_41 ^ pointer_3[4];
    value_49 = value_43 ^ value_46;
    value_50 = value_47 ^ value_40;
    value_51 = value_43 ^ value_47;
    value_52 = value_48 ^ value_43;
    value_53 = value_44 ^ value_48;
    value_54 = value_42 ^ value_44;
    value_55 = value_54 ^ pointer_3[4];
    value_56 = value_40 ^ *pointer_3 ^ value_42;
    value_57 = ~value_53;
    pointer_3[7] = value_52;
    pointer_3[6] = value_50;
    value_58 = ~(value_40 ^ value_54);
    pointer_3[5] = value_55;
    pointer_3[4] = value_49;
    pointer_3[3] = value_56;
    pointer_3[2] = value_57;
    pointer_3[1] = value_51;
    *pointer_3 = value_58;
    *pointer_3 = *pointer_1 ^ value_58;
    pointer_3[1] = pointer_1[1] ^ value_51;
    pointer_3[2] = pointer_1[2] ^ value_57;
    pointer_3[3] = pointer_1[3] ^ value_56;
    pointer_3[4] = pointer_1[4] ^ value_49;
    result = pointer_1[5] ^ (uint32)value_55;
    pointer_3[5] = result;
    pointer_3[6] = pointer_1[6] ^ value_50;
    pointer_3[7] = pointer_1[7] ^ value_52;
    return result;
}

// Returns the AES-NI CBC decryption class if supported. Careful: this C does not know where the original gets
// rdi from; the ELF uses the exact code.
void *br_aes_x86ni_cbcdec_get_vtable(void) {
    int64 value_1;

    // Never set in the original either: leftovers of the registers.
    value_1 = 0;
    if ((uint32)br_aes_x86ni_supported(value_1))
        return &online_crypto_data_a3af50;
    else
        return 0;
}

// Sets up AES-NI CBC decryption.
int64 br_aes_x86ni_cbcdec_init(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    *(uint64 *)arg_1 = &online_crypto_data_a3af50;
    result = br_aes_x86ni_keysched_dec((Vec128 *)(arg_1 + 8), arg_2, arg_3);
    AT(uint32, arg_1, 248) = result;
    return result;
}

// Decrypts in CBC mode with AES-NI.
int64 br_aes_x86ni_cbcdec_run(void *pointer_1, int64 arg_1, uint64 arg_2, int64 arg_3) {
    int64 result, value_2;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9;
    uint64 value_1;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec128 vector_15, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22;
    bool value_3;
    int128 *pointer_2;
    int128 *pointer_3;
    uint128 buffer_1[15];

    result = *((uint32 *)pointer_1 + 62);
    wide_1 = *(uint128 *)arg_1;
    value_1 = 0;
    value_2 = 16LL * ((uint32)((uint32)result == -1) + *((uint32 *)pointer_1 + 62) + 1);
    do {
        buffer_1[value_1 / 0x10] = *(uint128 *)((char *)pointer_1 + ((uint32)value_1 & 0xFFFFFFF0) + 8);
        value_1 += 16LL;
    } while (value_2 != value_1);
    if (arg_3) {
        vector_1 = (Vec128)buffer_1[5];
        vector_2 = (Vec128)buffer_1[6];
        vector_3 = (Vec128)buffer_1[7];
        vector_4 = (Vec128)buffer_1[8];
        vector_5 = (Vec128)buffer_1[9];
        vector_6 = (Vec128)buffer_1[10];
        pointer_2 = (int128 *)(arg_2 + 48);
        vector_22 = (Vec128)buffer_1[1];
        vector_21 = (Vec128)buffer_1[2];
        wide_9 = buffer_1[0];
        vector_20 = (Vec128)buffer_1[3];
        vector_19 = (Vec128)buffer_1[4];
        vector_16 = (Vec128)buffer_1[11];
        vector_15 = (Vec128)buffer_1[12];
        vector_18 = (Vec128)buffer_1[13];
        vector_17 = (Vec128)buffer_1[14];
        while (1) {
            wide_2 = *(pointer_2 - 3);
            if ((uint64)arg_3 < 0x40) {
                wide_3 = *(pointer_2 - 3);
                wide_4 = wide_3;
                wide_5 = wide_3;
                if ((uint64)arg_3 >= 0x20) {
                    wide_3 = *(pointer_2 - 2);
                    if ((uint64)arg_3 < 0x30) {
                        wide_4 = *(pointer_2 - 3);
                        wide_5 = *(pointer_2 - 2);
                    } else {
                        wide_4 = *(pointer_2 - 1);
                        wide_5 = wide_4;
                    }
                }
            } else {
                wide_3 = *(pointer_2 - 2);
                wide_4 = *(pointer_2 - 1);
                wide_5 = *pointer_2;
            }
            wide_8 = wide_1;
            vector_7 = v_aesdec(
                v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec((Vec128)(wide_9 ^ wide_2), vector_22), vector_21),
                                                                      vector_20),
                                                             vector_19),
                                                    vector_1),
                                           vector_2),
                                  vector_3),
                         vector_4),
                vector_5);
            vector_8 = v_aesdec(
                v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec((Vec128)(wide_3 ^ wide_9), vector_22), vector_21),
                                                                      vector_20),
                                                             vector_19),
                                                    vector_1),
                                           vector_2),
                                  vector_3),
                         vector_4),
                vector_5);
            vector_9 = v_aesdec(
                v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec((Vec128)(wide_4 ^ wide_9), vector_22), vector_21),
                                                                      vector_20),
                                                             vector_19),
                                                    vector_1),
                                           vector_2),
                                  vector_3),
                         vector_4),
                vector_5);
            vector_10 = v_aesdec(
                v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec(v_aesdec((Vec128)(wide_9 ^ wide_5), vector_22), vector_21),
                                                                      vector_20),
                                                             vector_19),
                                                    vector_1),
                                           vector_2),
                                  vector_3),
                         vector_4),
                vector_5);
            if ((uint32)result == 12) {
                vector_11 = v_aesdeclast(v_aesdec(v_aesdec(vector_7, vector_6), vector_16), vector_15);
                vector_12 = v_aesdeclast(v_aesdec(v_aesdec(vector_8, vector_6), vector_16), vector_15);
                vector_13 = v_aesdeclast(v_aesdec(v_aesdec(vector_9, vector_6), vector_16), vector_15);
                vector_14 = v_aesdeclast(v_aesdec(v_aesdec(vector_10, vector_6), vector_16), vector_15);
            } else if ((uint32)result == 10) {
                vector_11 = v_aesdeclast(vector_7, vector_6);
                vector_12 = v_aesdeclast(vector_8, vector_6);
                vector_13 = v_aesdeclast(vector_9, vector_6);
                vector_14 = v_aesdeclast(vector_10, vector_6);
            } else {
                vector_11 =
                    v_aesdeclast(v_aesdec(v_aesdec(v_aesdec(v_aesdec(vector_7, vector_6), vector_16), vector_15), vector_18), vector_17);
                vector_12 =
                    v_aesdeclast(v_aesdec(v_aesdec(v_aesdec(v_aesdec(vector_8, vector_6), vector_16), vector_15), vector_18), vector_17);
                vector_13 =
                    v_aesdeclast(v_aesdec(v_aesdec(v_aesdec(v_aesdec(vector_9, vector_6), vector_16), vector_15), vector_18), vector_17);
                vector_14 =
                    v_aesdeclast(v_aesdec(v_aesdec(v_aesdec(v_aesdec(vector_10, vector_6), vector_16), vector_15), vector_18), vector_17);
            }
            wide_6 = *(uint128 *)&vector_12 ^ wide_2;
            wide_7 = wide_3 ^ *(uint128 *)&vector_13;
            *(pointer_2 - 3) = *(uint128 *)&vector_11 ^ wide_8;
            if ((uint64)arg_3 <= 0x3F)
                break;
            *(pointer_2 - 2) = wide_6;
            pointer_3 = pointer_2 - 3;
            *(pointer_2 - 1) = wide_7;
            pointer_2 += 4;
            value_3 = arg_3 == 64;
            arg_3 -= 64;
            wide_1 = wide_5;
            pointer_3[3] = *(uint128 *)&vector_14 ^ wide_4;
            if (value_3)
                goto LABEL_23;
        }
        if ((uint64)arg_3 >= 0x20) {
            *(pointer_2 - 2) = wide_6;
            if ((uint64)arg_3 >= 0x30)
                *(pointer_2 - 1) = wide_7;
        }
    } else {
        wide_5 = wide_1;
    }
LABEL_23:
    *(uint128 *)arg_1 = wide_5;
    return result;
}

// Tells whether the processor has AES-NI.
// clang-format off
int64 br_aes_x86ni_supported(int64 arg_1)
{
  __int64 _RAX;
  __int64 _RCX;
  uint32 value_1;

  _RAX = 0;
  __asm { cpuid }
  if ( !(uint32)_RAX )
    return 0;
  _RAX = 1;
  __asm { cpuid }
  value_1 = 1;
  if ( (~(uint32)_RCX & 0x2080000) != 0 )
    return 0;
  return value_1;
}
// clang-format on

// Makes the AES-NI encryption round keys.
int64 br_aes_x86ni_keysched_enc(void *dest, int64 arg_1, int64 arg_2) {
    uint32 x86ni_keysched_2;
    uint128 src[17];

    x86ni_keysched_2 = x86ni_keysched(src, arg_1, arg_2);
    memcpy(dest, src, 16 * x86ni_keysched_2 + 16);
    return x86ni_keysched_2;
}

// Expands an AES key with AES-NI.
int64 x86ni_keysched(uint128 *pointer_1, int64 arg_1, int64 arg_2) {
    int64 result, value_1;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_6, vector_7, vector_8, vector_10, vector_11, vector_12, vector_14, vector_15,
        vector_16, vector_18;
    Vec128 vector_19, vector_20, vector_22, vector_23, vector_24, vector_26, vector_27, vector_28, vector_30, vector_31, vector_32,
        vector_34, vector_35, vector_36;
    Vec128 vector_38, vector_39, vector_40, vector_41, vector_43, vector_44, vector_45, vector_46, vector_47, vector_49, vector_51,
        vector_53, vector_55, vector_57;
    Vec128 vector_59, vector_62, vector_63, vector_64, vector_65;
    Vec128 vector_5, vector_9, vector_13, vector_17, vector_21, vector_25, vector_29, vector_33, vector_37, vector_42, vector_48, vector_50,
        vector_52, vector_54;
    Vec128 vector_56, vector_58, vector_60, vector_61, vector_66, vector_67, vector_68, vector_69, vector_70, vector_71, vector_72,
        vector_73, vector_74, vector_75;
    Vec128 vector_76, vector_77;

    if (arg_2 == 32) {
        vector_61 = AT(Vec128, arg_1, 16);
        vector_62 = *(Vec128 *)arg_1;
        result = 14;
        value_1 = 14;
        vector_63 = v_pslldq(*(Vec128 *)arg_1, 4);
        vector_64 = v_pslldq(*(Vec128 *)arg_1, 12);
        vector_65 = v_pslldq(*(Vec128 *)arg_1, 8);
        *pointer_1 = *(uint128 *)arg_1;
        pointer_1[1] = AS(uint128, vector_61);
        vector_66 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_61, 1), 255)) ^ *(uint128 *)&vector_63 ^
                             *(uint128 *)&vector_64 ^ *(uint128 *)&vector_65 ^ *(uint128 *)&vector_62);
        pointer_1[2] = AS(uint128, vector_66);
        vector_67 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_61, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_61, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_61, 8)) ^ *(uint128 *)&vector_61 ^
                     *(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_66, 0), 170)));
        pointer_1[3] = AS(uint128, vector_67);
        vector_68 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_67, 2), 255)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_66, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_66, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_66, 8)) ^ *(uint128 *)&vector_66);
        pointer_1[4] = AS(uint128, vector_68);
        vector_69 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_68, 0), 170)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_67, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_67, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_67, 8)) ^ *(uint128 *)&vector_67);
        pointer_1[5] = AS(uint128, vector_69);
        vector_70 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_69, 4), 255)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_68, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_68, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_68, 8)) ^ *(uint128 *)&vector_68);
        pointer_1[6] = AS(uint128, vector_70);
        vector_71 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_70, 0), 170)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_69, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_69, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_69, 8)) ^ *(uint128 *)&vector_69);
        pointer_1[7] = AS(uint128, vector_71);
        vector_72 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_71, 8), 255)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_70, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_70, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_70, 8)) ^ *(uint128 *)&vector_70);
        pointer_1[8] = AS(uint128, vector_72);
        vector_73 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_72, 0), 170)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_71, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_71, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_71, 8)) ^ *(uint128 *)&vector_71);
        pointer_1[9] = AS(uint128, vector_73);
        vector_74 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_73, 16), 255)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_72, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_72, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_72, 8)) ^ *(uint128 *)&vector_72);
        pointer_1[10] = AS(uint128, vector_74);
        vector_75 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_74, 0), 170)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_73, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_73, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_73, 8)) ^ *(uint128 *)&vector_73);
        pointer_1[11] = AS(uint128, vector_75);
        vector_76 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_75, 32), 255)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_74, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_74, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_74, 8)) ^ *(uint128 *)&vector_74);
        pointer_1[12] = AS(uint128, vector_76);
        vector_77 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_76, 0), 170)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_75, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_75, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_75, 8)) ^ *(uint128 *)&vector_75);
        pointer_1[13] = AS(uint128, vector_77);
        vector_40 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_76, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_76, 12)) ^
                     *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_76, 8)) ^ *(uint128 *)&vector_76);
        vector_41 = v_pshufd((Vec128)v_aeskeygenassist(vector_77, 64), 255);
    } else if (arg_2 == 24) {
        vector_42 = (Vec128)v_pshufd(AT(Vec128, arg_1, 8), 78);
        vector_43 = *(Vec128 *)arg_1;
        result = 12;
        value_1 = 12;
        vector_44 = v_pslldq(*(Vec128 *)arg_1, 4);
        vector_45 = v_pslldq(*(Vec128 *)arg_1, 12);
        vector_46 = v_pslldq(*(Vec128 *)arg_1, 8);
        *pointer_1 = *(uint128 *)arg_1;
        vector_47 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_42, 1), 85)) ^ *(uint128 *)&vector_44 ^
                             *(uint128 *)&vector_45 ^ *(uint128 *)&vector_46 ^ *(uint128 *)&vector_43);
        vector_48 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_42, 4)) ^ *(uint128 *)&vector_42 ^
                             *(uint128 *)&PUT_DOWN(v_pshufd(vector_47, 255)));
        pointer_1[1] = AS(uint128, v_punpcklqdq((Vec128)vector_42, vector_47));
        pointer_1[2] = AS(uint128, v_palignr((Vec128)vector_48, vector_47, 8));
        vector_49 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_48, 2), 85)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_47, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_47, 12)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_47, 8)) ^ *(uint128 *)&vector_47);
        pointer_1[3] = AS(uint128, vector_49);
        vector_50 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_48, 4)) ^ *(uint128 *)&vector_48 ^
                             *(uint128 *)&PUT_DOWN(v_pshufd(vector_49, 255)));
        vector_51 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_50, 4), 85)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_49, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_49, 12)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_49, 8)) ^ *(uint128 *)&vector_49);
        vector_52 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_50, 4)) ^ *(uint128 *)&vector_50 ^
                             *(uint128 *)&PUT_DOWN(v_pshufd(vector_51, 255)));
        pointer_1[4] = AS(uint128, v_punpcklqdq((Vec128)vector_50, vector_51));
        pointer_1[5] = AS(uint128, v_palignr((Vec128)vector_52, vector_51, 8));
        vector_53 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_52, 8), 85)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_51, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_51, 12)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_51, 8)) ^ *(uint128 *)&vector_51);
        pointer_1[6] = AS(uint128, vector_53);
        vector_54 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_52, 4)) ^ *(uint128 *)&vector_52 ^
                             *(uint128 *)&PUT_DOWN(v_pshufd(vector_53, 255)));
        vector_55 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_54, 16), 85)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_53, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_53, 12)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_53, 8)) ^ *(uint128 *)&vector_53);
        vector_56 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_54, 4)) ^ *(uint128 *)&vector_54 ^
                             *(uint128 *)&PUT_DOWN(v_pshufd(vector_55, 255)));
        pointer_1[7] = AS(uint128, v_punpcklqdq((Vec128)vector_54, vector_55));
        pointer_1[8] = AS(uint128, v_palignr((Vec128)vector_56, vector_55, 8));
        vector_57 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_56, 32), 85)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_55, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_55, 12)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_55, 8)) ^ *(uint128 *)&vector_55);
        pointer_1[9] = AS(uint128, vector_57);
        vector_58 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_56, 4)) ^ *(uint128 *)&vector_56 ^
                             *(uint128 *)&PUT_DOWN(v_pshufd(vector_57, 255)));
        vector_59 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd((Vec128)v_aeskeygenassist(vector_58, 64), 85)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_57, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_57, 12)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_57, 8)) ^ *(uint128 *)&vector_57);
        vector_60 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_58, 4)) ^ *(uint128 *)&vector_58 ^
                             *(uint128 *)&PUT_DOWN(v_pshufd(vector_59, 255)));
        pointer_1[10] = AS(uint128, v_punpcklqdq((Vec128)vector_58, vector_59));
        pointer_1[11] = AS(uint128, v_palignr((Vec128)vector_60, vector_59, 8));
        vector_40 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslldq(vector_59, 4)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_59, 12)) ^
                             *(uint128 *)&PUT_DOWN(v_pslldq(vector_59, 8)) ^ *(uint128 *)&vector_59);
        vector_41 = v_pshufd((Vec128)v_aeskeygenassist(vector_60, 128), 85);
    } else {
        result = 0;
        if (arg_2 != 16)
            return result;
        vector_1 = *(Vec128 *)arg_1;
        result = 10;
        value_1 = 10;
        vector_2 = (Vec128)v_aeskeygenassist(*(Vec128 *)arg_1, 1);
        vector_3 = v_pslldq(*(Vec128 *)arg_1, 4);
        *pointer_1 = *(uint128 *)arg_1;
        vector_4 = (Vec128)(*(uint128 *)&vector_1 ^ *(uint128 *)&vector_3 ^
                            *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)(*(uint128 *)&vector_1 ^ *(uint128 *)&vector_3), 4)));
        vector_5 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_2, 255)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_4, 4)) ^ *(uint128 *)&vector_4);
        vector_6 = (Vec128)v_aeskeygenassist(vector_5, 2);
        pointer_1[1] = AS(uint128, vector_5);
        vector_7 = (Vec128)(*(uint128 *)&vector_5 ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_5, 4)));
        vector_8 = (Vec128)(*(uint128 *)&vector_7 ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_7, 4)));
        vector_9 =
            (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_6, 255)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_8, 4)) ^ *(uint128 *)&vector_8);
        vector_10 = (Vec128)v_aeskeygenassist(vector_9, 4);
        pointer_1[2] = AS(uint128, vector_9);
        vector_11 = (Vec128)(*(uint128 *)&vector_9 ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_9, 4)));
        vector_12 = (Vec128)(*(uint128 *)&vector_11 ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_11, 4)));
        vector_13 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_10, 255)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_12, 4)) ^
                             *(uint128 *)&vector_12);
        vector_14 = (Vec128)v_aeskeygenassist(vector_13, 8);
        pointer_1[3] = AS(uint128, vector_13);
        vector_15 = (Vec128)(*(uint128 *)&vector_13 ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_13, 4)));
        vector_16 = (Vec128)(*(uint128 *)&vector_15 ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_15, 4)));
        vector_17 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_14, 255)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_16, 4)) ^
                             *(uint128 *)&vector_16);
        vector_18 = (Vec128)v_aeskeygenassist(vector_17, 16);
        pointer_1[4] = AS(uint128, vector_17);
        vector_19 = (Vec128)(*(uint128 *)&vector_17 ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_17, 4)));
        vector_20 = (Vec128)(*(uint128 *)&vector_19 ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_19, 4)));
        vector_21 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_18, 255)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_20, 4)) ^
                             *(uint128 *)&vector_20);
        vector_22 = (Vec128)v_aeskeygenassist(vector_21, 32);
        pointer_1[5] = AS(uint128, vector_21);
        vector_23 = (Vec128)(*(uint128 *)&vector_21 ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_21, 4)));
        vector_24 = (Vec128)(*(uint128 *)&vector_23 ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_23, 4)));
        vector_25 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_22, 255)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_24, 4)) ^
                             *(uint128 *)&vector_24);
        vector_26 = (Vec128)v_aeskeygenassist(vector_25, 64);
        pointer_1[6] = AS(uint128, vector_25);
        vector_27 = (Vec128)(*(uint128 *)&vector_25 ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_25, 4)));
        vector_28 = (Vec128)(*(uint128 *)&vector_27 ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_27, 4)));
        vector_29 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_26, 255)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_28, 4)) ^
                             *(uint128 *)&vector_28);
        vector_30 = (Vec128)v_aeskeygenassist(vector_29, 128);
        pointer_1[7] = AS(uint128, vector_29);
        vector_31 = (Vec128)(*(uint128 *)&vector_29 ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_29, 4)));
        vector_32 = (Vec128)(*(uint128 *)&vector_31 ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_31, 4)));
        vector_33 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_30, 255)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_32, 4)) ^
                             *(uint128 *)&vector_32);
        vector_34 = (Vec128)v_aeskeygenassist(vector_33, 27);
        pointer_1[8] = AS(uint128, vector_33);
        vector_35 = (Vec128)(*(uint128 *)&vector_33 ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_33, 4)));
        vector_36 = (Vec128)(*(uint128 *)&vector_35 ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_35, 4)));
        vector_37 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_34, 255)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_36, 4)) ^
                             *(uint128 *)&vector_36);
        vector_38 = (Vec128)v_aeskeygenassist(vector_37, 54);
        pointer_1[9] = AS(uint128, vector_37);
        vector_39 = (Vec128)(*(uint128 *)&vector_37 ^ *(uint128 *)&PUT_DOWN(v_pslldq((Vec128)vector_37, 4)));
        vector_40 = (Vec128)(*(uint128 *)&vector_39 ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_39, 4)));
        vector_41 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_38, 255)) ^ *(uint128 *)&PUT_DOWN(v_pslldq(vector_40, 4)));
    }
    pointer_1[value_1] = *(uint128 *)&vector_41 ^ *(uint128 *)&vector_40;
    return result;
}

// Makes the AES-NI decryption round keys.
int64 br_aes_x86ni_keysched_dec(Vec128 *pointer_1, int64 arg_1, int64 arg_2) {
    int64 result, value_1;
    Vec128 *pointer_2;
    uint128 buffer_1[16];

    result = (uint32)x86ni_keysched(buffer_1, arg_1, arg_2);
    *pointer_1 = *(Vec128 *)((char *)buffer_1 + (uint32)(16 * result));
    if ((uint32)result >= 2) {
        pointer_2 = pointer_1 + 1;
        value_1 = (uint32)(16 * result) - 16LL;
        do {
            *pointer_2++ = v_aesimc(*(Vec128 *)((char *)buffer_1 + value_1));
            value_1 -= 16;
        } while (value_1);
    }
    *(uint128 *)((char *)pointer_1 + (uint32)(16 * result)) = buffer_1[0];
    return result;
}

// Returns the AES-NI CBC encryption class if supported.
void *br_aes_x86ni_cbcenc_get_vtable(int64 arg_1) {
    if ((uint32)br_aes_x86ni_supported(arg_1))
        return &online_crypto_data_a3af70;
    else
        return 0;
}

// Sets up AES-NI CBC encryption.
int64 br_aes_x86ni_cbcenc_init(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    *(uint64 *)arg_1 = &online_crypto_data_a3af70;
    result = ((int64 (*)())br_aes_x86ni_keysched_enc)((void *)(arg_1 + 8));
    AT(uint32, arg_1, 248) = result;
    return result;
}

// Encrypts in CBC mode with AES-NI.
int64 br_aes_x86ni_cbcenc_run(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result, value_2, i;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec128 vector_15, vector_16;
    uint64 value_1;
    int128 wide_1;
    uint128 buffer_1[15];

    result = *((uint32 *)pointer_1 + 62);
    vector_1 = *(Vec128 *)arg_1;
    value_1 = 0;
    value_2 = 16LL * ((uint32)((uint32)result == -1) + *((uint32 *)pointer_1 + 62) + 1);
    do {
        buffer_1[value_1 / 0x10] = *(uint128 *)((char *)pointer_1 + ((uint32)value_1 & 0xFFFFFFF0) + 8);
        value_1 += 16LL;
    } while (value_2 != value_1);
    if (arg_3) {
        wide_1 = buffer_1[0];
        vector_2 = (Vec128)buffer_1[1];
        vector_3 = (Vec128)buffer_1[2];
        vector_4 = (Vec128)buffer_1[3];
        vector_5 = (Vec128)buffer_1[4];
        vector_6 = (Vec128)buffer_1[5];
        vector_7 = (Vec128)buffer_1[6];
        vector_8 = (Vec128)buffer_1[7];
        vector_9 = (Vec128)buffer_1[8];
        vector_10 = (Vec128)buffer_1[9];
        vector_11 = (Vec128)buffer_1[10];
        vector_12 = (Vec128)buffer_1[11];
        vector_13 = (Vec128)buffer_1[12];
        vector_14 = (Vec128)buffer_1[13];
        vector_15 = (Vec128)buffer_1[14];
        for (i = 0; i != arg_3; i += 16) {
            vector_16 =
                v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(*(uint128 *)&vector_1 ^
                                                                                                          AT(uint128, arg_2, i) ^ wide_1),
                                                                                                 vector_2),
                                                                                        vector_3),
                                                                               vector_4),
                                                                      vector_5),
                                                             vector_6),
                                                    vector_7),
                                           vector_8),
                                  vector_9),
                         vector_10);
            if ((uint32)result == 12) {
                vector_1 = v_aesenclast(v_aesenc(v_aesenc(vector_16, vector_11), vector_12), vector_13);
            } else if ((uint32)result == 10) {
                vector_1 = v_aesenclast(vector_16, vector_11);
            } else {
                vector_1 =
                    v_aesenclast(v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_16, vector_11), vector_12), vector_13), vector_14), vector_15);
            }
            AT(Vec128, arg_2, i) = vector_1;
        }
    }
    *(Vec128 *)arg_1 = vector_1;
    return result;
}

// Returns the AES-NI CTR class if supported.
void *br_aes_x86ni_ctr_get_vtable(int64 arg_1) {
    if ((uint32)br_aes_x86ni_supported(arg_1))
        return &online_crypto_data_a3af90;
    else
        return 0;
}

// Sets up AES-NI CTR mode.
int64 br_aes_x86ni_ctr_init(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    *(uint64 *)arg_1 = &online_crypto_data_a3af90;
    result = ((int64 (*)())br_aes_x86ni_keysched_enc)((void *)(arg_1 + 8));
    AT(uint32, arg_1, 248) = result;
    return result;
}

// Runs CTR mode with AES-NI.
int64 br_aes_x86ni_ctr_run(void *pointer_1, uint32 arg_1, int64 arg_2, int64 arg_3, int64 arg_4) {
    Vec128 vector_1, vector_2, vector_12, vector_13, vector_14, vector_15, vector_36;
    int value_1, value_6, value_7, value_10;
    int64 result, value_2, value_3, value_4, value_12, value_13, value_14;
    Vec128 vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_16, vector_17, vector_18,
        vector_19, vector_20;
    Vec128 vector_21, vector_22, vector_23, vector_24, vector_25, vector_26, vector_27, vector_28, vector_29, vector_30, vector_31,
        vector_32, vector_33, vector_34;
    Vec128 vector_35;
    uint32 value_5, value_11;
    uint64 value_8, value_9;
    int128 wide_1, wide_2, wide_3, wide_4;
    uint128 buffer_1[4];
    uint128 buffer_2[15];

    vector_1 = (Vec128)(uint64) * *(uint64 **)&arg_1;
    value_1 = *((uint32 *)pointer_1 + 62);
    result = (uint32)arg_2;
    vector_1.m128i_i32[2] = *(uint32 *)(*(uint64 *)&arg_1 + 8LL);
    value_2 = 0;
    vector_2.m128i_i32[0] = vector_1.m128i_i32[0];
    vector_2.m128i_i32[1] = vector_1.m128i_i32[0];
    vector_2.m128i_i32[2] = vector_1.m128i_i32[0];
    vector_2.m128i_i32[3] = vector_1.m128i_i32[0];
    vector_36 = v_pblendd(vector_1, vector_2, 8);
    do {
        buffer_2[value_2] = *(uint128 *)((char *)pointer_1 + ((uint32)(value_2 * 16) & 0xFFFFFFF0) + 8);
        ++value_2;
    } while ((value_1 == -1) + value_1 + 1 != value_2);
    if (!arg_4)
        return result;
    vector_3 = (Vec128)buffer_2[2];
    vector_4 = (Vec128)buffer_2[3];
    vector_5 = (Vec128)buffer_2[4];
    vector_6 = (Vec128)buffer_2[5];
    vector_7 = (Vec128)buffer_2[6];
    vector_8 = (Vec128)buffer_2[7];
    vector_9 = (Vec128)buffer_2[8];
    vector_10 = (Vec128)buffer_2[9];
    vector_11 = (Vec128)buffer_2[10];
    value_3 = 0;
    value_4 = 0;
    value_5 = arg_4;
    vector_35 = (Vec128)buffer_2[1];
    vector_32 = (Vec128)buffer_2[11];
    wide_4 = buffer_2[0];
    vector_31 = (Vec128)buffer_2[12];
    vector_34 = (Vec128)buffer_2[13];
    vector_33 = (Vec128)buffer_2[14];
    while (1) {
        value_6 = result;
        vector_12 = vector_36;
        vector_12.m128i_i32[3] = swap_bytes32(result);
        vector_13 = vector_36;
        vector_13.m128i_i32[3] = swap_bytes32(result + 1);
        vector_14 = vector_36;
        vector_14.m128i_i32[3] = swap_bytes32(result + 2);
        value_7 = result + 3;
        vector_15 = vector_36;
        vector_15.m128i_i32[3] = swap_bytes32(value_6 + 3);
        vector_16 = v_aesenc(
            v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(*(uint128 *)&vector_14 ^ wide_4), vector_35), vector_3),
                                                         vector_4),
                                                vector_5),
                                       vector_6),
                              vector_7),
                     vector_8),
            vector_9);
        vector_17 = v_aesenc(
            v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(*(uint128 *)&vector_15 ^ wide_4), vector_35), vector_3),
                                                         vector_4),
                                                vector_5),
                                       vector_6),
                              vector_7),
                     vector_8),
            vector_9);
        vector_18 = v_aesenc(
            v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(*(uint128 *)&vector_12 ^ wide_4), vector_35),
                                                                           vector_3),
                                                                  vector_4),
                                                         vector_5),
                                                vector_6),
                                       vector_7),
                              vector_8),
                     vector_9),
            vector_10);
        vector_19 = v_aesenc(
            v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(*(uint128 *)&vector_13 ^ wide_4), vector_35),
                                                                           vector_3),
                                                                  vector_4),
                                                         vector_5),
                                                vector_6),
                                       vector_7),
                              vector_8),
                     vector_9),
            vector_10);
        vector_20 = v_aesenc(vector_16, vector_10);
        vector_21 = v_aesenc(vector_17, vector_10);
        if (value_1 == 12) {
            vector_26 = v_aesenc(v_aesenc(vector_18, vector_11), vector_32);
            vector_27 = v_aesenc(v_aesenc(vector_19, vector_11), vector_32);
            vector_28 = v_aesenc(v_aesenc(vector_20, vector_11), vector_32);
            vector_29 = v_aesenc(v_aesenc(vector_21, vector_11), vector_32);
            vector_30 = vector_31;
        } else {
            if (value_1 == 10) {
                vector_22 = v_aesenclast(vector_18, vector_11);
                vector_23 = v_aesenclast(vector_19, vector_11);
                vector_24 = v_aesenclast(vector_20, vector_11);
                vector_25 = v_aesenclast(vector_21, vector_11);
                goto LABEL_11;
            }
            vector_26 = v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_18, vector_11), vector_32), vector_31), vector_34);
            vector_27 = v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_19, vector_11), vector_32), vector_31), vector_34);
            vector_28 = v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_20, vector_11), vector_32), vector_31), vector_34);
            vector_29 = v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_21, vector_11), vector_32), vector_31), vector_34);
            vector_30 = vector_33;
        }
        vector_22 = v_aesenclast(vector_26, vector_30);
        vector_23 = v_aesenclast(vector_27, vector_30);
        vector_24 = v_aesenclast(vector_28, vector_30);
        vector_25 = v_aesenclast(vector_29, vector_30);
    LABEL_11:
        value_8 = arg_4 + value_4;
        if ((uint64)(arg_4 + value_4) <= 0x3F)
            break;
        wide_1 = *(uint128 *)&vector_23 ^ *(uint128 *)(arg_3 + value_3 + 16);
        wide_2 = *(uint128 *)&vector_24 ^ *(uint128 *)(arg_3 + value_3 + 32);
        wide_3 = *(uint128 *)&vector_25 ^ *(uint128 *)(arg_3 + value_3 + 48);
        value_5 -= 64;
        value_4 -= 64;
        LOW32(result) = value_7 + 1;
        AT(uint128, arg_3, value_3) ^= *(uint128 *)&vector_22;
        *(uint128 *)(arg_3 + value_3 + 16) = wide_1;
        *(uint128 *)(arg_3 + value_3 + 32) = wide_2;
        *(uint128 *)(arg_3 + value_3 + 48) = wide_3;
        value_3 += 64;
        if (arg_4 == value_3)
            return (uint32)(value_6 + 4);
    }
    buffer_1[0] = AS(uint128, vector_22);
    buffer_1[1] = AS(uint128, vector_23);
    buffer_1[2] = AS(uint128, vector_24);
    buffer_1[3] = AS(uint128, vector_25);
    if (value_8 < 8 || (uint32)arg_4 + ~(uint32)value_3 == -1 || (uint64)(arg_4 + ~value_3) >> 32 != 0) {
        value_9 = 0;
        value_10 = 0;
        goto LABEL_17;
    }
    value_12 = 0;
    value_9 = value_8 & 0x38;
    value_10 = value_8 & 0x38;
    do {
        value_13 = *(uint64 *)((char *)buffer_1 + value_12);
        value_14 = arg_3 + value_12;
        value_12 += 8;
        AT(uint64, value_3, value_14) ^= value_13;
    } while (value_9 != value_12);
    if (value_8 != value_9) {
    LABEL_17:
        value_11 = value_10 + 1;
        do {
            *(uint8 *)(value_3 + arg_3 + value_9) ^= *((uint8 *)buffer_1 + value_9);
            value_9 = value_11++;
        } while (value_8 > value_9);
    }
    return (value_5 >> 4) + value_6;
}

// Returns the AES-NI CTR with CBC-MAC class if supported.
void *br_aes_x86ni_ctrcbc_get_vtable(int64 arg_1) {
    if ((uint32)br_aes_x86ni_supported(arg_1))
        return &online_crypto_data_a3afb0;
    else
        return 0;
}

// Sets up the AES-NI combined code.
int64 br_aes_x86ni_ctrcbc_init(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result;

    *(uint64 *)arg_1 = &online_crypto_data_a3afb0;
    result = ((int64 (*)())br_aes_x86ni_keysched_enc)((void *)(arg_1 + 8));
    AT(uint32, arg_1, 248) = result;
    return result;
}

// CTR encryption with AES-NI.
uint64 br_aes_x86ni_ctrcbc_ctr(int64 arg_1, Vec128 *pointer_1, uint128 *pointer_2, uint64 arg_2) {
    uint64 result, value_1;
    int64 value_2, value_6;
    Vec128 vector_1, vector_10, vector_11, vector_12, vector_13, vector_14, vector_15, vector_16, vector_17, vector_22, vector_23,
        vector_24, vector_25, vector_35;
    Vec128 vector_36, vector_37, vector_38, vector_39, vector_40, vector_41;
    Vec128 vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_18, vector_19, vector_20, vector_21,
        vector_26, vector_27;
    Vec128 vector_28, vector_29, vector_30, vector_31, vector_32, vector_33, vector_34, vector_42, vector_43, vector_44, vector_45,
        vector_46, vector_47;
    int128 wide_1, wide_2, wide_3, wide_4;
    bool value_3;
    int value_4;
    uint32 value_5;
    uint128 buffer_1[4];
    uint128 buffer_2[15];

    result = AT(uint32, arg_1, 248);
    value_1 = 0;
    value_2 = 16LL * ((uint32)((uint32)result == -1) + AT(uint32, arg_1, 248) + 1);
    do {
        buffer_2[value_1 / 0x10] = *(uint128 *)(arg_1 + ((uint32)value_1 & 0xFFFFFFF0) + 8);
        value_1 += 16LL;
    } while (value_2 != value_1);
    vector_1 = v_pshufb(*pointer_1, (Vec128)block_ab8d60);
    if (!arg_2)
        goto LABEL_27;
    vector_2 = (Vec128)buffer_2[3];
    vector_3 = (Vec128)buffer_2[4];
    vector_4 = (Vec128)buffer_2[5];
    vector_5 = (Vec128)buffer_2[6];
    vector_6 = (Vec128)buffer_2[7];
    vector_7 = (Vec128)buffer_2[8];
    vector_8 = (Vec128)buffer_2[9];
    vector_9 = (Vec128)buffer_2[10];
    vector_10 = v_paddq(vector_1, (Vec128)1u);
    vector_47 = (Vec128)buffer_2[1];
    vector_11 = v_paddq(v_pslldq(v_psrlq(v_pcmpeqq(vector_10, (Vec128)0), 63), 8), vector_10);
    vector_12 = v_paddq(vector_11, (Vec128)1u);
    vector_43 = (Vec128)buffer_2[11];
    vector_13 = v_paddq(v_pslldq(v_psrlq(v_pcmpeqq(vector_12, (Vec128)0), 63), 8), vector_12);
    vector_14 = v_paddq(vector_13, (Vec128)1u);
    vector_15 = vector_13;
    vector_16 = v_paddq(v_pslldq(v_psrlq(v_pcmpeqq(vector_14, (Vec128)0), 63), 8), vector_14);
    vector_17 = vector_11;
    vector_45 = (Vec128)buffer_2[13];
    wide_4 = buffer_2[0];
    vector_46 = (Vec128)buffer_2[2];
    vector_42 = (Vec128)buffer_2[12];
    vector_44 = (Vec128)buffer_2[14];
    while (1) {
        vector_41 = vector_1;
        vector_38 = vector_16;
        vector_40 = vector_17;
        vector_39 = vector_15;
        vector_26 = v_aesenc(
            v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(wide_4 ^ *(uint128 *)&PUT_DOWN(v_pshufb(
                                                                                                          vector_1, (Vec128)block_ab8d60))),
                                                                                    vector_47),
                                                                           vector_46),
                                                                  vector_2),
                                                         vector_3),
                                                vector_4),
                                       vector_5),
                              vector_6),
                     vector_7),
            vector_8);
        vector_27 = v_aesenc(
            v_aesenc(
                v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(wide_4 ^ *(uint128 *)&PUT_DOWN(v_pshufb(
                                                                                                     vector_17, (Vec128)block_ab8d60))),
                                                                               vector_47),
                                                                      vector_46),
                                                             vector_2),
                                                    vector_3),
                                           vector_4),
                                  vector_5),
                         vector_6),
                vector_7),
            vector_8);
        vector_28 = v_aesenc(
            v_aesenc(
                v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(wide_4 ^ *(uint128 *)&PUT_DOWN(v_pshufb(
                                                                                                     vector_15, (Vec128)block_ab8d60))),
                                                                               vector_47),
                                                                      vector_46),
                                                             vector_2),
                                                    vector_3),
                                           vector_4),
                                  vector_5),
                         vector_6),
                vector_7),
            vector_8);
        vector_29 = v_aesenc(
            v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(*(uint128 *)&PUT_DOWN(v_pshufb(
                                                                                                 vector_16, (Vec128)block_ab8d60)) ^
                                                                                             wide_4),
                                                                                    vector_47),
                                                                           vector_46),
                                                                  vector_2),
                                                         vector_3),
                                                vector_4),
                                       vector_5),
                              vector_6),
                     vector_7),
            vector_8);
        if ((uint32)result == 12)
            break;
        if ((uint32)result != 10) {
            vector_30 = v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_26, vector_9), vector_43), vector_42), vector_45);
            vector_31 = v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_27, vector_9), vector_43), vector_42), vector_45);
            vector_32 = v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_28, vector_9), vector_43), vector_42), vector_45);
            vector_33 = v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_29, vector_9), vector_43), vector_42), vector_45);
            vector_34 = vector_44;
            goto LABEL_11;
        }
        vector_18 = v_aesenclast(vector_26, vector_9);
        vector_19 = v_aesenclast(vector_27, vector_9);
        vector_20 = v_aesenclast(vector_28, vector_9);
        vector_21 = v_aesenclast(vector_29, vector_9);
        if (arg_2 <= 0x3F)
            goto LABEL_12;
    LABEL_6:
        wide_1 = *(uint128 *)&vector_19 ^ pointer_2[1];
        wide_2 = *(uint128 *)&vector_20 ^ pointer_2[2];
        wide_3 = *(uint128 *)&vector_21 ^ pointer_2[3];
        *pointer_2 ^= *(uint128 *)&vector_18;
        pointer_2[1] = wide_1;
        pointer_2[2] = wide_2;
        pointer_2[3] = wide_3;
        pointer_2 += 4;
        value_3 = arg_2 == 64;
        arg_2 -= 64LL;
        vector_22 = v_paddq((Vec128)4u, vector_41);
        vector_23 = v_paddq((Vec128)4u, vector_40);
        vector_24 = v_paddq((Vec128)4u, vector_39);
        vector_25 = v_paddq((Vec128)4u, vector_38);
        vector_1 = v_paddq(v_pslldq(v_pandn(v_pcmpgtq((Vec128)(*(uint128 *)&vector_22 ^ block_ab8b60), (Vec128)online_crypto_block_ab63d0),
                                            (Vec128)online_crypto_block_ab8fe0),
                                    8),
                           vector_22);
        vector_17 = v_paddq(v_pslldq(v_pandn(v_pcmpgtq((Vec128)(*(uint128 *)&vector_23 ^ block_ab8b60), (Vec128)online_crypto_block_ab63d0),
                                             (Vec128)online_crypto_block_ab8fe0),
                                     8),
                            vector_23);
        vector_15 = v_paddq(v_pslldq(v_pandn(v_pcmpgtq((Vec128)(*(uint128 *)&vector_24 ^ block_ab8b60), (Vec128)online_crypto_block_ab63d0),
                                             (Vec128)online_crypto_block_ab8fe0),
                                     8),
                            vector_24);
        vector_16 = v_paddq(v_pslldq(v_pandn(v_pcmpgtq((Vec128)(*(uint128 *)&vector_25 ^ block_ab8b60), (Vec128)online_crypto_block_ab63d0),
                                             (Vec128)online_crypto_block_ab8fe0),
                                     8),
                            vector_25);
        if (value_3)
            goto LABEL_27;
    }
    vector_30 = v_aesenc(v_aesenc(vector_26, vector_9), vector_43);
    vector_31 = v_aesenc(v_aesenc(vector_27, vector_9), vector_43);
    vector_32 = v_aesenc(v_aesenc(vector_28, vector_9), vector_43);
    vector_33 = v_aesenc(v_aesenc(vector_29, vector_9), vector_43);
    vector_34 = vector_42;
LABEL_11:
    vector_18 = v_aesenclast(vector_30, vector_34);
    vector_19 = v_aesenclast(vector_31, vector_34);
    vector_20 = v_aesenclast(vector_32, vector_34);
    vector_21 = v_aesenclast(vector_33, vector_34);
    if (arg_2 > 0x3F)
        goto LABEL_6;
LABEL_12:
    buffer_1[0] = AS(uint128, vector_18);
    buffer_1[1] = AS(uint128, vector_19);
    buffer_1[2] = AS(uint128, vector_20);
    buffer_1[3] = AS(uint128, vector_21);
    if (arg_2 < 8) {
        vector_35 = vector_41;
        vector_36 = vector_40;
        vector_1 = vector_39;
        vector_37 = vector_38;
        goto LABEL_15;
    }
    vector_35 = vector_41;
    vector_36 = vector_40;
    vector_1 = vector_39;
    vector_37 = vector_38;
    if ((uint32)arg_2 == 0 || (arg_2 - 1) >> 32 != 0) {
    LABEL_15:
        result = 0;
        value_4 = 0;
        goto LABEL_16;
    }
    value_6 = 0;
    result = arg_2 & 0x38;
    value_4 = arg_2 & 0x38;
    do {
        *(uint64 *)((char *)pointer_2 + value_6) ^= *(uint64 *)((char *)buffer_1 + value_6);
        value_6 += 8;
    } while (result != value_6);
    if (arg_2 != result) {
    LABEL_16:
        value_5 = value_4 + 1;
        do {
            *((uint8 *)pointer_2 + result) ^= *((uint8 *)buffer_1 + result);
            result = value_5++;
        } while (arg_2 > result);
    }
    if (arg_2 == 48) {
        vector_1 = vector_37;
    } else if (arg_2 != 32) {
        vector_1 = vector_35;
        if (arg_2 == 16)
            vector_1 = vector_36;
    }
LABEL_27:
    *pointer_1 = v_pshufb(vector_1, (Vec128)block_ab8d60);
    return result;
}

// CBC-MAC with AES-NI.
int64 br_aes_x86ni_ctrcbc_mac(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 result, value_2, i;
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7;
    uint64 value_1;
    uint128 buffer_1[10];

    result = *((uint32 *)pointer_1 + 62);
    vector_1 = *(Vec128 *)arg_1;
    value_1 = 0;
    value_2 = 16LL * ((uint32)((uint32)result == -1) + *((uint32 *)pointer_1 + 62) + 1);
    do {
        buffer_1[value_1 / 0x10] = *(uint128 *)((char *)pointer_1 + ((uint32)value_1 & 0xFFFFFFF0) + 8);
        value_1 += 16LL;
    } while (value_2 != value_1);
    if (arg_3) {
        for (i = 0; i != arg_3; i += 16) {
            vector_2 = v_aesenc(
                v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(*(uint128 *)&vector_1 ^
                                                                                                 AT(uint128, arg_2, i) ^ buffer_1[0]),
                                                                                        (Vec128)buffer_1[1]),
                                                                               (Vec128)buffer_1[2]),
                                                                      (Vec128)buffer_1[3]),
                                                             (Vec128)buffer_1[4]),
                                                    (Vec128)buffer_1[5]),
                                           (Vec128)buffer_1[6]),
                                  (Vec128)buffer_1[7]),
                         (Vec128)buffer_1[8]),
                (Vec128)buffer_1[9]);
            if ((uint32)result == 12) {
                vector_1 = v_aesenclast(v_aesenc(v_aesenc(vector_2, vector_3), vector_4), vector_5);
            } else if ((uint32)result == 10) {
                vector_1 = v_aesenclast(vector_2, vector_3);
            } else {
                vector_1 = v_aesenclast(v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_2, vector_3), vector_4), vector_5), vector_6), vector_7);
            }
        }
    }
    *(Vec128 *)arg_1 = vector_1;
    return result;
}

// Encrypts and updates the CBC-MAC with AES-NI.
int64 br_aes_x86ni_ctrcbc_encrypt(int64 arg_1, Vec128 *pointer_1, Vec128 *pointer_2, int128 *pointer_3, int64 arg_2) {
    int64 result, value_1, value_2;
    Vec128 vector_1, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12, vector_13,
        vector_14, vector_15;
    Vec128 vector_16, vector_18, vector_19, vector_21, vector_22, vector_23, vector_24, vector_25, vector_26, vector_27, vector_28,
        vector_29, vector_30, vector_31;
    Vec128 vector_32, vector_33, vector_34, vector_35, vector_36, vector_37, vector_38, vector_39, vector_40, vector_41, vector_42,
        vector_43, vector_44, vector_45;
    Vec128 vector_2, vector_17, vector_20;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6;
    uint64 value_3;

    result = AT(uint32, arg_1, 248);
    value_1 = 0;
    value_2 = 16LL * ((uint32)((uint32)result == -1) + AT(uint32, arg_1, 248) + 1);
    do {
        *(int128 *)((char *)&wide_6 + value_1) = *(uint128 *)(arg_1 + ((uint32)value_1 & 0xFFFFFFF0) + 8);
        value_1 += 16;
    } while (value_2 != value_1);
    vector_1 = *pointer_2;
    vector_2 = v_pshufb(*pointer_1, (Vec128)block_ab8d60);
    if (arg_2) {
        wide_1 = wide_6;
        vector_3 = vector_32;
        vector_4 = vector_33;
        vector_5 = vector_34;
        vector_6 = vector_35;
        vector_7 = vector_36;
        vector_8 = vector_37;
        vector_9 = vector_38;
        vector_10 = vector_39;
        vector_11 = vector_40;
        vector_12 = vector_41;
        vector_13 = vector_42;
        vector_28 = vector_43;
        vector_30 = vector_44;
        vector_29 = vector_45;
        wide_5 = *pointer_3;
        vector_14 = v_aesenc(
            v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(wide_6 ^ *(uint128 *)pointer_1), vector_32),
                                                                           vector_33),
                                                                  vector_34),
                                                         vector_35),
                                                vector_36),
                                       vector_37),
                              vector_38),
                     vector_39),
            vector_40);
        if ((uint32)result == 10) {
            vector_15 = v_aesenclast(vector_14, vector_41);
        } else {
            vector_16 = v_aesenc(v_aesenc(vector_14, vector_41), vector_42);
            if ((uint32)result == 12)
                vector_15 = v_aesenclast(vector_16, vector_43);
            else
                vector_15 = v_aesenclast(v_aesenc(v_aesenc(vector_16, vector_43), vector_44), vector_45);
        }
        wide_2 = *(uint128 *)&vector_15 ^ wide_5;
        vector_17 = v_paddq(vector_2, (Vec128)block_ab7ce0);
        wide_3 = *(uint128 *)pointer_2 ^ *(uint128 *)&vector_15 ^ wide_5;
        *pointer_3 = wide_2;
        vector_2 = v_paddq(v_pslldq(v_psrlq(v_pcmpeqq(vector_17, (Vec128)0), 63), 8), vector_17);
        if (arg_2 != 16) {
            value_3 = 16;
            vector_31 = vector_11;
            do {
                vector_21 = (Vec128)(wide_1 ^ wide_3);
                vector_22 = v_aesenc(
                    v_aesenc(
                        v_aesenc(
                            v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(wide_1 ^ *(uint128 *)&PUT_DOWN(v_pshufb(
                                                                                                        vector_2, (Vec128)block_ab8d60))),
                                                                                  vector_3),
                                                                         vector_4),
                                                                vector_5),
                                                       vector_6),
                                              vector_7),
                                     vector_8),
                            vector_9),
                        vector_10),
                    vector_11);
                vector_23 = v_aesenc(
                    v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_21, vector_3), vector_4), vector_5),
                                                                 vector_6),
                                                        vector_7),
                                               vector_8),
                                      vector_9),
                             vector_10),
                    vector_11);
                if ((uint32)result == 10) {
                    vector_18 = v_aesenclast(vector_22, vector_12);
                    vector_19 = v_aesenclast(vector_23, vector_12);
                } else {
                    vector_24 = v_aesenc(v_aesenc(vector_22, vector_12), vector_13);
                    vector_25 = v_aesenc(v_aesenc(vector_23, vector_12), vector_13);
                    if ((uint32)result == 12) {
                        vector_18 = v_aesenclast(vector_24, vector_28);
                        vector_19 = v_aesenclast(vector_25, vector_28);
                    } else {
                        vector_18 = v_aesenclast(v_aesenc(v_aesenc(vector_24, vector_28), vector_30), vector_29);
                        vector_19 = v_aesenclast(v_aesenc(v_aesenc(vector_25, vector_28), vector_30), vector_29);
                        vector_11 = vector_31;
                    }
                }
                wide_4 = *(uint128 *)&vector_18 ^ pointer_3[value_3 / 0x10];
                vector_20 = v_paddq(vector_2, (Vec128)block_ab7ce0);
                pointer_3[value_3 / 0x10] = wide_4;
                wide_3 = *(uint128 *)&vector_19 ^ wide_4;
                value_3 += 16LL;
                vector_2 = v_paddq(v_pslldq(v_psrlq(v_pcmpeqq(vector_20, (Vec128)0), 63), 8), vector_20);
            } while (arg_2 != value_3);
        }
        vector_26 = v_aesenc(
            v_aesenc(
                v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(wide_3 ^ wide_1), vector_3), vector_4), vector_5),
                                                    vector_6),
                                           vector_7),
                                  vector_8),
                         vector_9),
                vector_10),
            vector_11);
        if ((uint32)result == 10) {
            vector_1 = v_aesenclast(vector_26, vector_12);
        } else {
            vector_27 = v_aesenc(v_aesenc(vector_26, vector_12), vector_13);
            if ((uint32)result == 12)
                vector_1 = v_aesenclast(vector_27, vector_28);
            else
                vector_1 = v_aesenclast(v_aesenc(v_aesenc(vector_27, vector_28), vector_30), vector_29);
        }
    }
    *pointer_1 = v_pshufb(vector_2, (Vec128)block_ab8d60);
    *pointer_2 = vector_1;
    return result;
}

// Updates the CBC-MAC and decrypts with AES-NI.
int64 br_aes_x86ni_ctrcbc_decrypt(int64 arg_1, Vec128 *pointer_1, Vec128 *pointer_2, int64 arg_2, int64 arg_3) {
    int64 result, value_2, value_3;
    uint64 value_1;
    Vec128 vector_1, vector_3, vector_18;
    Vec128 vector_2, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12, vector_13, vector_14,
        vector_15, vector_16;
    Vec128 vector_17, vector_19, vector_20, vector_21, vector_22, vector_23, vector_24;
    int128 wide_1, wide_2;
    uint128 buffer_1[15];

    result = AT(uint32, arg_1, 248);
    value_1 = 0;
    value_2 = 16LL * ((uint32)((uint32)result == -1) + AT(uint32, arg_1, 248) + 1);
    do {
        buffer_1[value_1 / 0x10] = *(uint128 *)(arg_1 + ((uint32)value_1 & 0xFFFFFFF0) + 8);
        value_1 += 16LL;
    } while (value_2 != value_1);
    vector_1 = *pointer_1;
    vector_2 = *pointer_2;
    if (arg_3) {
        vector_3 = v_pshufb(vector_1, (Vec128)block_ab8d60);
        wide_1 = buffer_1[0];
        vector_4 = (Vec128)buffer_1[1];
        vector_5 = (Vec128)buffer_1[2];
        vector_6 = (Vec128)buffer_1[3];
        vector_7 = (Vec128)buffer_1[4];
        vector_8 = (Vec128)buffer_1[5];
        vector_9 = (Vec128)buffer_1[6];
        vector_10 = (Vec128)buffer_1[7];
        vector_11 = (Vec128)buffer_1[8];
        vector_12 = (Vec128)buffer_1[9];
        vector_13 = (Vec128)buffer_1[10];
        value_3 = 0;
        vector_21 = (Vec128)buffer_1[12];
        vector_22 = (Vec128)buffer_1[11];
        vector_24 = (Vec128)buffer_1[13];
        vector_23 = (Vec128)buffer_1[14];
        while (1) {
            wide_2 = AT(uint128, arg_2, value_3);
            vector_19 = v_aesenc(
                v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(*(uint128 *)&PUT_DOWN(v_pshufb(
                                                                                                     vector_3, (Vec128)block_ab8d60)) ^
                                                                                                 wide_1),
                                                                                        vector_4),
                                                                               vector_5),
                                                                      vector_6),
                                                             vector_7),
                                                    vector_8),
                                           vector_9),
                                  vector_10),
                         vector_11),
                vector_12);
            vector_20 = v_aesenc(
                v_aesenc(
                    v_aesenc(
                        v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc(v_aesenc((Vec128)(wide_2 ^ *(uint128 *)&vector_2 ^ wide_1), vector_4),
                                                                     vector_5),
                                                            vector_6),
                                                   vector_7),
                                          vector_8),
                                 vector_9),
                        vector_10),
                    vector_11),
                vector_12);
            if ((uint32)result == 12) {
                vector_14 = v_aesenc(v_aesenc(vector_19, vector_13), vector_22);
                vector_15 = v_aesenc(v_aesenc(vector_20, vector_13), vector_22);
                vector_16 = vector_21;
            } else {
                if ((uint32)result == 10) {
                    vector_17 = v_aesenclast(vector_19, vector_13);
                    vector_2 = v_aesenclast(vector_20, vector_13);
                    goto LABEL_7;
                }
                vector_14 = v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_19, vector_13), vector_22), vector_21), vector_24);
                vector_15 = v_aesenc(v_aesenc(v_aesenc(v_aesenc(vector_20, vector_13), vector_22), vector_21), vector_24);
                vector_16 = vector_23;
            }
            vector_17 = v_aesenclast(vector_14, vector_16);
            vector_2 = v_aesenclast(vector_15, vector_16);
        LABEL_7:
            vector_18 = v_paddq(vector_3, (Vec128)block_ab7ce0);
            AT(uint128, arg_2, value_3) = *(uint128 *)&vector_17 ^ wide_2;
            value_3 += 16;
            vector_3 = v_paddq(v_pslldq(v_psrlq(v_pcmpeqq(vector_18, (Vec128)0), 63), 8), vector_18);
            if (arg_3 == value_3) {
                vector_1 = v_pshufb(vector_3, (Vec128)block_ab8d60);
                break;
            }
        }
    }
    *pointer_1 = vector_1;
    *pointer_2 = vector_2;
    return result;
}

// Portable ChaCha20.
int64 br_chacha20_ct_run(int128 *pointer_1, int *pointer_2, uint32 arg_1, int64 arg_2, uint64 arg_3) {
    int64 result, value_63, value_64, value_65, value_82, value_92;
    int128 wide_1, wide_2, wide_3, wide_4;
    int value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14;
    int value_15, value_16, value_17, value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27,
        value_28;
    int value_29, value_30, value_31, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40, value_41,
        value_42;
    int value_43, value_44, value_46, value_48, value_49, value_50, value_51, value_52, value_53, value_54, value_55, value_60, value_61,
        value_67;
    int value_68, value_69, value_70, value_71, value_72, value_73, value_74, value_75, value_76, value_77, value_78, value_79, value_80,
        value_81;
    int value_83, value_84, value_85, value_86, value_87, value_88, value_89, value_90, value_91, value_94, value_95, value_96, value_97,
        value_98;
    int value_99, value_100, value_101;
    int32 value_45, value_47, value_56, value_57, value_58, value_59;
    Vec128 vector_1, vector_2, vector_3;
    Vec256 vector_4, vector_5;
    bool value_62;
    uint64 value_66, value_93;
    uint128 wide_5;
    Vec256 vector_6;

    result = arg_1;
    if (arg_3) {
        wide_1 = *pointer_1;
        value_1 = *((uint32 *)pointer_1 + 5);
        value_2 = *((uint32 *)pointer_1 + 4);
        value_3 = *pointer_2;
        value_82 = *((uint64 *)pointer_1 + 3);
        value_81 = pointer_2[1];
        value_80 = pointer_2[2];
        value_89 = value_1;
        value_88 = value_2;
        value_87 = *pointer_2;
        value_86 = *pointer_1;
        value_85 = HIGH32(*(uint64 *)pointer_1);
        value_84 = *((uint64 *)pointer_1 + 1);
        value_83 = HIGH32(*pointer_1);
        do {
            value_92 = arg_2;
            value_4 = value_3;
            value_93 = arg_3;
            value_5 = value_2;
            value_6 = value_86;
            value_7 = value_84;
            value_8 = value_81;
            value_9 = value_82;
            value_10 = 1797285236;
            value_11 = 2036477234;
            value_12 = 857760878;
            value_13 = 1634760805;
            value_14 = value_1;
            value_91 = 10;
            value_90 = result;
            value_67 = result;
            value_75 = value_85;
            value_70 = value_80;
            value_15 = value_83;
            value_16 = HIGH32(value_82);
            do {
                value_73 = value_7;
                value_17 = value_6 + value_13;
                value_18 = value_15 + value_10;
                value_19 = value_7 + value_11;
                value_20 = __ROR4__(value_19 ^ value_8, 16);
                value_21 = value_75 + value_12;
                value_22 = value_20 + value_9;
                value_23 = __ROR4__(value_17 ^ value_67, 16);
                value_24 = __ROR4__(value_21 ^ value_4, 16);
                value_25 = value_23 + value_5;
                value_26 = __ROR4__(value_18 ^ value_70, 16);
                value_68 = value_23;
                value_27 = value_24 + value_14;
                value_77 = value_24;
                value_28 = value_26 + value_16;
                value_79 = value_26;
                value_29 = __ROR4__(value_25 ^ value_6, 20);
                value_30 = __ROR4__(value_27 ^ value_75, 20);
                value_31 = value_29 + value_17;
                value_32 = __ROR4__(value_28 ^ value_15, 20);
                value_33 = value_30 + value_21;
                value_71 = value_30;
                value_34 = value_32 + value_18;
                value_35 = __ROR4__(value_22 ^ value_73, 20);
                value_36 = value_35 + value_19;
                value_37 = __ROR4__(value_31 ^ value_68, 24);
                value_38 = __ROR4__(value_34 ^ value_79, 24);
                value_39 = __ROR4__(value_36 ^ value_20, 24);
                value_69 = __ROR4__(value_33 ^ value_77, 24);
                value_40 = value_69 + value_27;
                value_41 = value_38 + value_28;
                value_42 = value_39 + value_22;
                value_43 = value_37 + value_25;
                value_76 = value_37;
                value_44 = __ROR4__(value_41 ^ value_32, 25);
                value_74 = __ROR4__(value_42 ^ value_35, 25);
                value_45 = value_44 + value_36;
                value_46 = __ROR4__(value_43 ^ value_29, 25);
                value_72 = __ROR4__(value_40 ^ value_71, 25);
                value_47 = value_46 + value_34;
                vector_1.m128i_i32[0] = value_72 + value_31;
                value_48 = __ROR4__(value_47 ^ value_39, 16);
                value_49 = __ROR4__((value_72 + value_31) ^ value_38, 16);
                value_50 = __ROR4__(value_45 ^ value_69, 16);
                value_51 = value_48 + value_40;
                value_52 = value_49 + value_42;
                value_53 = value_50 + value_43;
                value_78 = value_50;
                vector_1.m128i_i32[1] = value_74 + value_33;
                value_54 = __ROR4__((value_74 + value_33) ^ value_76, 16);
                vector_1.m128i_i32[2] = value_45;
                value_55 = value_54 + value_41;
                vector_1.m128i_i32[3] = value_47;
                value_56 = __ROR4__(value_52 ^ value_72, 20);
                vector_2.m128i_i32[0] = value_56;
                value_57 = __ROR4__(value_55 ^ value_74, 20);
                vector_2.m128i_i32[1] = value_57;
                value_58 = __ROR4__(value_53 ^ value_44, 20);
                vector_2.m128i_i32[2] = value_58;
                value_59 = __ROR4__(value_51 ^ value_46, 20);
                vector_2.m128i_i32[3] = value_59;
                vector_3 = v_paddd(vector_2, vector_1);
                *(Vec128 *)vector_4.m256i_i8 = vector_3;
                value_13 = vector_3.m128i_i32[0];
                value_11 = vector_3.m128i_i32[2];
                value_10 = vector_3.m128i_i32[3];
                value_60 = __ROR4__(vector_3.m128i_i32[0] ^ value_49, 24);
                value_9 = value_60 + value_52;
                value_70 = value_60;
                value_12 = vector_3.m128i_i32[1];
                value_75 = __ROR4__(value_9 ^ value_56, 25);
                value_61 = __ROR4__(vector_3.m128i_i32[1] ^ value_54, 24);
                value_16 = value_61 + value_55;
                value_67 = value_61;
                value_7 = __ROR4__(value_16 ^ value_57, 25);
                value_8 = __ROR4__(vector_3.m128i_i32[3] ^ value_48, 24);
                value_4 = __ROR4__(vector_3.m128i_i32[2] ^ value_78, 24);
                value_14 = value_8 + value_51;
                value_5 = value_4 + value_53;
                value_62 = value_91-- == 1;
                value_6 = __ROR4__(value_14 ^ value_59, 25);
                value_15 = __ROR4__(value_5 ^ value_58, 25);
            } while (!value_62);
            LOW32(wide_2) = value_6;
            DWORD1(wide_2) = value_75;
            value_1 = value_89;
            *(uint128 *)&vector_4.m256i_u64[2] = wide_1;
            DWORD2(wide_2) = value_7;
            value_2 = value_88;
            HIGH32(wide_2) = value_15;
            *(uint128 *)vector_5.m256i_i8 = online_crypto_block_ab67d0;
            *(uint128 *)&vector_5.m256i_u64[2] = wide_2;
            vector_6 = (Vec256)v256_paddd(vector_4, vector_5);
            value_94 = value_88 + value_5;
            value_95 = value_89 + value_14;
            value_96 = value_82 + value_9;
            value_97 = HIGH32(value_82) + value_16;
            value_3 = value_87;
            value_98 = value_90 + value_67;
            value_99 = value_87 + value_4;
            value_100 = value_81 + value_8;
            value_63 = 64;
            value_101 = value_80 + value_70;
            if (value_93 < 0x40)
                value_63 = value_93;
            if (value_93 < 0x20) {
                value_64 = value_92;
                value_65 = 0;
                goto LABEL_13;
            }
            value_64 = value_92;
            value_66 = 0;
            value_65 = value_63 & 0x60;
            do {
                wide_3 = AT(uint128, value_92, value_66);
                wide_4 = *(uint128 *)(value_92 + value_66 + 16);
                wide_5 = JOIN128(*((uint64 *)&wide_4 + 1), *(uint64 *)(value_92 + value_66 + 16)) ^
                         *(uint128 *)&vector_6.m256_f32[value_66 / 4 + 4];
                AT(uint128, value_92, value_66) =
                    JOIN128(*((uint64 *)&wide_3 + 1), AT(uint64, value_92, value_66)) ^ *(uint128 *)&vector_6.m256_f32[value_66 / 4];
                *(uint128 *)(value_92 + value_66 + 16) = wide_5;
                value_66 += 32LL;
            } while (value_65 != value_66);
            while (value_63 != value_65) {
            LABEL_13:
                AT(uint8, value_64, value_65) ^= *((uint8 *)vector_6.m256_f32 + value_65);
                ++value_65;
            }
            arg_2 = value_63 + value_64;
            result = (uint32)(value_90 + 1);
            arg_3 = value_93 - value_63;
        } while (value_93 != value_63);
    }
    return result;
}

// Returns the SSE2 ChaCha20 function.
void *br_chacha20_sse2_get() {
    return br_chacha20_sse2_run;
}

// ChaCha20 using SSE2.
int64 br_chacha20_sse2_run(Vec128 *pointer_1, uint64 *pointer_2, int32 arg_1, uint128 *pointer_3, uint64 arg_2) {
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec128 vector_15, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23, vector_24, vector_25,
        vector_26;
    int value_1;
    int128 wide_1, wide_2, wide_3;
    uint64 value_2;
    int64 value_3;
    uint128 buffer_1[4];

    vector_1 = v_pshufd((Vec128)*pointer_2, 80);
    vector_1.m128i_i32[0] = arg_1;
    vector_1.m128i_i32[3] = *((uint32 *)pointer_2 + 2);
    if (arg_2) {
        vector_2 = *pointer_1;
        vector_3 = pointer_1[1];
        while (1) {
            value_1 = 10;
            vector_4 = (Vec128)online_crypto_block_ab67d0;
            vector_5 = vector_1;
            vector_6 = vector_3;
            vector_7 = vector_2;
            do {
                vector_8 = v_paddd(vector_4, vector_7);
                --value_1;
                vector_9 = v_pshufb((Vec128)(*(uint128 *)&vector_8 ^ *(uint128 *)&vector_5), (Vec128)online_crypto_block_ab8bb0);
                vector_10 = v_paddd(vector_9, vector_6);
                vector_11 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslld((Vec128)(*(uint128 *)&vector_10 ^ *(uint128 *)&vector_7), 12)) |
                                     *(uint128 *)&PUT_DOWN(v_psrld((Vec128)(*(uint128 *)&vector_10 ^ *(uint128 *)&vector_7), 20)));
                vector_12 = v_paddd(vector_11, vector_8);
                vector_13 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufb(vector_12, (Vec128)online_crypto_block_ab7700)) ^
                                     *(uint128 *)&PUT_DOWN(v_pshufb(vector_9, (Vec128)online_crypto_block_ab7700)));
                vector_14 = v_paddd(vector_13, vector_10);
                vector_15 =
                    v_pshufd((Vec128)(*(uint128 *)&PUT_DOWN(v_pslld((Vec128)(*(uint128 *)&vector_14 ^ *(uint128 *)&vector_11), 7)) |
                                      *(uint128 *)&PUT_DOWN(v_psrld((Vec128)(*(uint128 *)&vector_14 ^ *(uint128 *)&vector_11), 25))),
                             57);
                vector_16 = v_paddd(vector_15, vector_12);
                vector_17 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufb(vector_16, (Vec128)online_crypto_block_ab8bb0)) ^
                                     *(uint128 *)&PUT_DOWN(v_pshufb(vector_13, (Vec128)online_crypto_block_ab7520)));
                vector_18 = v_paddd(vector_17, v_pshufd(vector_14, 78));
                vector_19 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pslld((Vec128)(*(uint128 *)&vector_18 ^ *(uint128 *)&vector_15), 12)) |
                                     *(uint128 *)&PUT_DOWN(v_psrld((Vec128)(*(uint128 *)&vector_18 ^ *(uint128 *)&vector_15), 20)));
                vector_4 = v_paddd(vector_19, vector_16);
                vector_20 = (Vec128)(*(uint128 *)&PUT_DOWN(v_pshufb(vector_4, (Vec128)online_crypto_block_ab7700)) ^
                                     *(uint128 *)&PUT_DOWN(v_pshufb(vector_17, (Vec128)online_crypto_block_ab7700)));
                vector_21 = v_paddd(vector_20, vector_18);
                vector_5 = v_pshufd(vector_20, 57);
                vector_22 = (Vec128)(*(uint128 *)&vector_21 ^ *(uint128 *)&vector_19);
                vector_6 = v_pshufd(vector_21, 78);
                vector_7 =
                    v_pshufd((Vec128)(*(uint128 *)&PUT_DOWN(v_pslld(vector_22, 7)) | *(uint128 *)&PUT_DOWN(v_psrld(vector_22, 25))), 147);
            } while (value_1);
            vector_23 = v_paddd(vector_4, (Vec128)online_crypto_block_ab67d0);
            vector_24 = v_paddd(vector_5, vector_1);
            vector_25 = v_paddd(vector_7, vector_2);
            vector_26 = v_paddd(vector_6, vector_3);
            vector_1 = v_paddd((Vec128)1u, vector_1);
            if (arg_2 <= 0x3F)
                break;
            wide_1 = *(uint128 *)&vector_25 ^ pointer_3[1];
            wide_2 = *(uint128 *)&vector_26 ^ pointer_3[2];
            wide_3 = *(uint128 *)&vector_24 ^ pointer_3[3];
            *pointer_3 ^= *(uint128 *)&vector_23;
            pointer_3[1] = wide_1;
            pointer_3[2] = wide_2;
            pointer_3[3] = wide_3;
            pointer_3 += 4;
            arg_2 -= 64LL;
            if (!arg_2)
                return vector_1.m128i_u32[0];
        }
        buffer_1[0] = AS(uint128, vector_23);
        buffer_1[1] = AS(uint128, vector_25);
        buffer_1[2] = AS(uint128, vector_26);
        buffer_1[3] = AS(uint128, vector_24);
        if (arg_2 >= 8) {
            value_3 = 0;
            value_2 = arg_2 & 0x38;
            do {
                *(uint64 *)((char *)pointer_3 + value_3) ^= *(uint64 *)((char *)buffer_1 + value_3);
                value_3 += 8;
            } while (value_2 != value_3);
            goto LABEL_12;
        }
        value_2 = 0;
        do {
            *((uint8 *)pointer_3 + value_2) ^= *((uint8 *)buffer_1 + value_2);
            ++value_2;
        LABEL_12:;
        } while (arg_2 != value_2);
    }
    return vector_1.m128i_u32[0];
}

// Sets up DES CBC decryption.
uint32 *br_des_ct_cbcdec_init(int64 arg_1, int64 arg_2, int64 arg_3) {
    uint64 value_1;
    int value_2, value_3;
    uint32 *result;

    *(uint64 *)arg_1 = &online_crypto_data_a3afe8;
    AT(uint32, arg_1, 392) = sub_170020(arg_1 + 8, arg_2);
    if (arg_3 == 8)
        return (uint32 *)library_170f50(arg_1 + 8);
    result = (uint32 *)(arg_1 + 388);
    value_1 = -2;
    do {
        value_2 = *(uint32 *)(arg_1 + 4 * value_1 + 16);
        *(uint32 *)(arg_1 + 4 * value_1 + 16) = *(result - 1);
        *(result - 1) = value_2;
        value_3 = *(uint32 *)(arg_1 + 4 * value_1 + 20);
        *(uint32 *)(arg_1 + 4 * value_1 + 20) = *result;
        *result = value_3;
        value_1 += 2LL;
        result -= 2;
    } while (value_1 < 0x2E);
    return result;
}

// ============================================================================
//  Built Again For Game 1.003.001
// ============================================================================

// Converts a hex string into bytes.
void decode_hex_bytes_9cfc0(void *pointer_1, int64 text) {
    char value_1, value_3, value_4, value_5, value_7;
    int64 value_2;
    bool value_6;

    value_1 = *(uint8 *)text;
    if (*(uint8 *)text) {
        value_2 = 0;
        do {
            value_3 = *(uint8 *)(text + 2 * value_2 + 1);
            if (!value_3)
                break;
            value_4 = value_1 + 9 * (value_1 >= 58);
            value_5 = value_3 - 48;
            value_6 = value_3 < 58;
            value_7 = (value_3 | 0x20) - 87;
            if (value_6)
                value_7 = value_5;
            *((uint8 *)pointer_1 + value_2) = value_7 | (16 * value_4);
            value_1 = *(uint8 *)(text + 2 * value_2++ + 2);
        } while (value_1);
    }
}

// Compares a byte buffer with the value of a hex string.
int64 matches_hex_bytes_9d020(const void *pointer_1, char *text) {
    char value_1, value_2, value_3, value_4, value_6;
    int64 i;
    bool value_5;
    uint8 s2[128];

    value_1 = *text;
    for (i = 0; value_1; value_1 = text[2 * i++ + 2]) {
        value_2 = text[2 * i + 1];
        if (!value_2)
            break;
        value_3 = value_1 + 9 * (value_1 >= 58);
        value_4 = value_2 - 48;
        value_5 = value_2 < 58;
        value_6 = (value_2 | 0x20) - 87;
        if (value_5)
            value_6 = value_4;
        s2[i] = value_6 | (16 * value_3);
    }
    return memcmp(pointer_1, s2, (int)i) == 0;
}

// Computes an X25519 shared secret or public key.
int64 x25519_scalar_multiply_9d0b0(int64 *pointer_1, uint128 *pointer_2, int64 text) {
    int64 value_1, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14, value_15, value_17,
        value_18;
    int64 multiply, value_44, value_52, value_54, value_55, value_56, value_57, value_58, value_59, value_60, value_61, value_62, value_63,
        value_64;
    int64 value_65, value_66, value_68, value_69;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_10, wide_11, wide_12, wide_13, wide_14, wide_15;
    int128 wide_18, wide_19, wide_21, wide_22, wide_24, wide_25, wide_26, wide_27, wide_28, wide_29, wide_30, wide_31, wide_32, wide_33;
    int128 wide_34, wide_37, wide_38, wide_39, wide_40, wide_43, wide_44, wide_45, wide_46, wide_47, wide_49, wide_50, wide_51, wide_52;
    int128 wide_53, wide_54;
    uint64 value_2, value_3, value_19, value_20, value_22, value_24, value_26, value_28, value_30, value_32, value_34, value_35, value_37,
        value_39;
    uint64 value_41, value_43, value_45, value_46, value_48, value_49, value_51, value_67;
    uint32 value_4;
    uint128 wide_9, wide_16, wide_17, wide_20, wide_23, wide_35, wide_36, wide_41, wide_42, wide_48;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13, vector_14;
    Vec256 vector_15, vector_16, vector_17, vector_18, vector_19, vector_20, vector_21, vector_22, vector_23, vector_24, vector_25,
        vector_26;
    double amount_1, amount_2;
    int value_16;
    int64 value_21, value_23, value_25, value_27, value_29, value_31, value_33, value_36, value_38, value_40, value_42, value_47, value_53;
    char value_50;
    int64 *pointer_3;
    uint64 buffer_1[6];
    uint128 buffer_2[2];
    int64 *pointer_4;

    value_54 = 0;
    value_55 = 0;
    value_57 = 0;
    pointer_4 = pointer_1;
    value_1 = 0;
    *(uint128 *)&vector_6.m256_f32[4] = 0u;
    *(uint128 *)&vector_9.m256_f32[4] = 0u;
    *(uint128 *)vector_6.m256_f32 = 1u;
    memset(&vector_7, 0, sizeof(vector_7));
    *(uint128 *)vector_9.m256_f32 = 1u;
    wide_1 = pointer_2[1];
    *(uint128 *)vector_11.m256_f32 = *pointer_2;
    *(uint128 *)&vector_11.m256_f32[4] = wide_1;
    LOW8(vector_11.m256_f32[0]) &= 0xF8u;
    HIGH8(vector_11.m256_f32[7]) = HIGH8(vector_11.m256_f32[7]) & 0x3F | 0x40;
    value_2 = *(uint64 *)text;
    value_3 = AT(uint64, text, 8);
    wide_2 = AT(uint128, text, 16);
    *(uint64 *)&wide_3 = _bzhi_u64(value_2, 51);
    *((uint64 *)&wide_3 + 1) = _bzhi_u64((value_2 >> 51) | (value_3 << 13), 51);
    buffer_2[0] = wide_3;
    *(uint64 *)&wide_4 = _bzhi_u64((value_3 >> 38) | ((uint64)wide_2 << 26), 51);
    value_56 = (*((uint64 *)&wide_2 + 1) >> 12) & 0x7FFFFFFFFFFFFLL;
    *((uint64 *)&wide_4 + 1) = _bzhi_u64(wide_2 >> 25, 51);
    value_4 = 254;
    buffer_2[1] = wide_4;
    value_68 = value_56;
    *(uint128 *)vector_8.m256_f32 = wide_3;
    *(uint128 *)&vector_8.m256_f32[4] = wide_4;
    do {
        LOW32(value_67) = value_4;
        wide_5 = *(uint128 *)vector_8.m256_f32;
        wide_6 = *(uint128 *)&vector_8.m256_f32[4];
        value_5 = value_1;
        wide_7 = *(uint128 *)vector_6.m256_f32;
        wide_8 = *(uint128 *)&vector_6.m256_f32[4];
        value_1 = (*((uint8 *)vector_11.m256_f32 + (value_4 >> 3)) >> (value_4 & 7)) & 1;
        vector_21 = vector_8;
        *(uint64 *)&wide_11 = *(uint64 *)&vector_8.m256_f32[4] ^ *(uint64 *)&vector_6.m256_f32[4];
        *((uint64 *)&wide_11 + 1) = *((uint64 *)&wide_6 + 1) ^ *((uint64 *)&wide_8 + 1);
        wide_9 = JOIN128(*((uint64 *)&wide_5 + 1), *(uint64 *)vector_8.m256_f32) ^
                 JOIN128(*((uint64 *)&wide_7 + 1), *(uint64 *)vector_6.m256_f32);
        wide_10 = wide_11;
        value_6 = -(value_1 ^ value_5);
        value_7 = value_6 & (value_54 ^ value_56);
        value_8 = value_7 ^ value_54;
        value_9 = value_56 ^ value_7;
        value_10 = value_6 & (value_55 ^ value_57);
        value_11 = value_10 ^ value_55;
        value_12 = value_57 ^ value_10;
        *(uint64 *)&wide_14 = wide_9 & value_6;
        *((uint64 *)&wide_14 + 1) = *((uint64 *)&wide_9 + 1) & value_6;
        *(uint64 *)&wide_15 = (*(uint64 *)&vector_8.m256_f32[4] ^ *(uint64 *)&vector_6.m256_f32[4]) & value_6;
        *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_10 + 1) & value_6;
        wide_12 = wide_14;
        wide_13 = wide_15;
        buffer_1[4] = value_11 + value_8;
        wide_17 = JOIN128(*((uint64 *)&wide_13 + 1), wide_15) ^ JOIN128(*((uint64 *)&wide_8 + 1), *(uint64 *)&vector_6.m256_f32[4]);
        wide_16 = JOIN128(*((uint64 *)&wide_12 + 1), wide_14) ^ JOIN128(*((uint64 *)&wide_7 + 1), *(uint64 *)vector_6.m256_f32);
        *(uint128 *)vector_20.m256_f32 = wide_14;
        *(uint128 *)&vector_20.m256_f32[4] = wide_15;
        wide_18 = *(uint128 *)vector_9.m256_f32;
        wide_19 = *(uint128 *)&vector_9.m256_f32[4];
        *(uint128 *)vector_22.m256_f32 = wide_16;
        *(uint128 *)&vector_22.m256_f32[4] = wide_17;
        *(uint128 *)vector_6.m256_f32 = wide_16;
        *(uint128 *)&vector_6.m256_f32[4] = wide_17;
        wide_20 = wide_17;
        wide_21 = *(uint128 *)vector_7.m256_f32;
        wide_22 = *(uint128 *)&vector_7.m256_f32[4];
        vector_23 = vector_9;
        *(uint64 *)&wide_25 = *(uint64 *)&vector_9.m256_f32[4] ^ *(uint64 *)&vector_7.m256_f32[4];
        *((uint64 *)&wide_25 + 1) = *((uint64 *)&wide_19 + 1) ^ *((uint64 *)&wide_22 + 1);
        wide_23 = JOIN128(*((uint64 *)&wide_18 + 1), *(uint64 *)vector_9.m256_f32) ^
                  JOIN128(*((uint64 *)&wide_21 + 1), *(uint64 *)vector_7.m256_f32);
        wide_24 = wide_25;
        *(uint64 *)&wide_28 = wide_23 & value_6;
        *((uint64 *)&wide_28 + 1) = *((uint64 *)&wide_23 + 1) & value_6;
        *(uint64 *)&wide_29 = (*(uint64 *)&vector_9.m256_f32[4] ^ *(uint64 *)&vector_7.m256_f32[4]) & value_6;
        *((uint64 *)&wide_29 + 1) = *((uint64 *)&wide_24 + 1) & value_6;
        wide_26 = wide_28;
        wide_27 = wide_29;
        *(uint64 *)&wide_30 = wide_28 ^ *(uint64 *)vector_7.m256_f32;
        *((uint64 *)&wide_30 + 1) = *((uint64 *)&wide_26 + 1) ^ *((uint64 *)&wide_21 + 1);
        *(uint128 *)vector_26.m256_f32 = wide_28;
        *(uint128 *)&vector_26.m256_f32[4] = wide_29;
        *(uint128 *)vector_25.m256_f32 = wide_30;
        *(uint128 *)vector_7.m256_f32 = wide_30;
        *(uint128 *)&vector_7.m256_f32[4] =
            JOIN128(*((uint64 *)&wide_27 + 1), wide_29) ^ JOIN128(*((uint64 *)&wide_22 + 1), *(uint64 *)&vector_7.m256_f32[4]);
        *(uint128 *)&vector_25.m256_f32[4] = *(uint128 *)&vector_7.m256_f32[4];
        buffer_1[0] = wide_16 + wide_30;
        buffer_1[1] = *((uint64 *)&wide_16 + 1) + (*((uint64 *)&wide_26 + 1) ^ *((uint64 *)&wide_21 + 1));
        buffer_1[2] = wide_20 + *(uint64 *)&vector_7.m256_f32[4];
        buffer_1[3] = *((uint64 *)&wide_20 + 1) + *(uint64 *)&vector_7.m256_f32[6];
        ((int64 (*)())fe25519_multiply_a0760)(&vector_13, buffer_1, *(double *)&vector_7.m256_f32[4], *(double *)&wide_28);
        vector_19 = (Vec256)v256_paddq(v256_psubq((Vec256)vector_22, (Vec256)vector_25), (Vec256)online_crypto_block_aec840);
        value_66 = value_8 + 0x1FFFFFFFFFFFFCLL - value_11;
        ((int64 (*)())fe25519_multiply_a0760)(&vector_12, &vector_19, *(double *)vector_19.m256_f32, 4.450147717014365e-308);
        vector_1 = vector_26;
        value_13 = value_60;
        *(uint128 *)vector_1.m256_f32 =
            JOIN128(*(uint64 *)&vector_1.m256_f32[2], *(uint64 *)vector_26.m256_f32) ^ *(uint128 *)vector_23.m256_f32;
        *(uint128 *)&vector_1.m256_f32[4] =
            JOIN128(*(uint64 *)&vector_1.m256_f32[6], *(uint64 *)&vector_26.m256_f32[4]) ^ *(uint128 *)&vector_23.m256_f32[4];
        vector_22 = vector_13;
        vector_9 = vector_1;
        vector_18 = (Vec256)v256_paddq(v256_psubq((Vec256)vector_13, (Vec256)vector_12), (Vec256)online_crypto_block_aec840);
        vector_2 = vector_20;
        value_65 = value_60 + 0x1FFFFFFFFFFFFCLL - value_59;
        *(uint128 *)vector_2.m256_f32 =
            JOIN128(*(uint64 *)&vector_2.m256_f32[2], *(uint64 *)vector_20.m256_f32) ^ *(uint128 *)vector_21.m256_f32;
        *(uint128 *)&vector_2.m256_f32[4] =
            JOIN128(*(uint64 *)&vector_2.m256_f32[6], *(uint64 *)&vector_20.m256_f32[4]) ^ *(uint128 *)&vector_21.m256_f32[4];
        vector_3 = (Vec256)v256_paddq((Vec256)vector_1, (Vec256)vector_2);
        vector_8 = vector_2;
        vector_4 = (Vec256)v256_paddq(v256_psubq((Vec256)vector_2, (Vec256)vector_1), (Vec256)online_crypto_block_aec840);
        vector_17 = vector_3;
        value_64 = value_12 + value_9;
        vector_16 = vector_4;
        value_63 = value_9 + 0x1FFFFFFFFFFFFCLL - value_12;
        ((int64 (*)())fe25519_multiply_a0760)(&vector_15, &vector_16, *(double *)vector_4.m256_f32, *(double *)vector_1.m256_f32);
        ((int64 (*)())fe25519_multiply_a0760)(&vector_14, &vector_17, *(double *)vector_4.m256_f32, *(double *)vector_1.m256_f32);
        amount_1 = *(double *)vector_15.m256_f32;
        value_14 = value_62;
        value_15 = value_61;
        value_58 = value_61 + value_62;
        vector_21 = vector_14;
        vector_20 = vector_15;
        vector_10 = (Vec256)v256_paddq((Vec256)vector_14, (Vec256)vector_15);
        ((int64 (*)())fe25519_multiply_a0760)(&vector_8, &vector_10, *(double *)vector_10.m256_f32, *(double *)vector_15.m256_f32);
        vector_5 = (Vec256)v256_paddq(v256_psubq((Vec256)vector_20, (Vec256)vector_21), (Vec256)online_crypto_block_aec840);
        vector_10 = vector_5;
        value_58 = value_14 + 0x1FFFFFFFFFFFFCLL - value_15;
        ((int64 (*)())fe25519_multiply_a0760)(&vector_10, &vector_10, *(double *)vector_5.m256_f32, amount_1);
        ((int64 (*)())fe25519_multiply_a0760)(&vector_9, buffer_2, *(double *)vector_5.m256_f32, amount_1);
        ((int64 (*)())fe25519_multiply_a0760)(&vector_6, &vector_13, *(double *)vector_5.m256_f32, amount_1);
        ((int64 (*)())fe25519_multiply_a0760)(&vector_10, &online_crypto_data_b487c0, *(double *)vector_5.m256_f32, amount_1);
        vector_10 = (Vec256)v256_paddq((Vec256)vector_22, (Vec256)vector_10);
        value_58 += value_13;
        ((int64 (*)())fe25519_multiply_a0760)(&vector_7, &vector_18, *(double *)vector_10.m256_f32, amount_1);
        value_4 = value_67 - 1;
    } while ((uint32)value_67);
    wide_31 = *(uint128 *)vector_6.m256_f32;
    wide_32 = *(uint128 *)&vector_6.m256_f32[4];
    wide_33 = *(uint128 *)vector_8.m256_f32;
    wide_34 = *(uint128 *)&vector_8.m256_f32[4];
    value_16 = 253;
    wide_35 =
        JOIN128(*((uint64 *)&wide_33 + 1), *(uint64 *)vector_8.m256_f32) ^ JOIN128(*((uint64 *)&wide_31 + 1), *(uint64 *)vector_6.m256_f32);
    wide_36 = JOIN128(*((uint64 *)&wide_34 + 1), *(uint64 *)&vector_8.m256_f32[4]) ^
              JOIN128(*((uint64 *)&wide_32 + 1), *(uint64 *)&vector_6.m256_f32[4]);
    *(uint64 *)&wide_39 = (*(uint64 *)vector_8.m256_f32 ^ *(uint64 *)vector_6.m256_f32) & -value_1;
    *((uint64 *)&wide_39 + 1) = *((uint64 *)&wide_35 + 1) & -value_1;
    *(uint64 *)&wide_40 = (*(uint64 *)&vector_8.m256_f32[4] ^ *(uint64 *)&vector_6.m256_f32[4]) & -value_1;
    *((uint64 *)&wide_40 + 1) = *((uint64 *)&wide_36 + 1) & -value_1;
    wide_37 = wide_39;
    wide_38 = wide_40;
    *(uint128 *)vector_6.m256_f32 =
        JOIN128(*((uint64 *)&wide_37 + 1), wide_39) ^ JOIN128(*((uint64 *)&wide_31 + 1), *(uint64 *)vector_6.m256_f32);
    *(uint128 *)&vector_6.m256_f32[4] =
        JOIN128(*((uint64 *)&wide_38 + 1), wide_40) ^ JOIN128(*((uint64 *)&wide_32 + 1), *(uint64 *)&vector_6.m256_f32[4]);
    wide_41 = JOIN128(*((uint64 *)&wide_37 + 1), wide_39) ^ JOIN128(*((uint64 *)&wide_33 + 1), *(uint64 *)vector_8.m256_f32);
    wide_42 = JOIN128(*((uint64 *)&wide_38 + 1), wide_40) ^ JOIN128(*((uint64 *)&wide_34 + 1), *(uint64 *)&vector_8.m256_f32[4]);
    wide_43 = *(uint128 *)vector_9.m256_f32;
    wide_44 = *(uint128 *)&vector_9.m256_f32[4];
    amount_2 = *(double *)vector_9.m256_f32;
    *(uint128 *)vector_8.m256_f32 = wide_41;
    *(uint128 *)&vector_8.m256_f32[4] = wide_42;
    wide_45 = *(uint128 *)vector_7.m256_f32;
    wide_46 = *(uint128 *)&vector_7.m256_f32[4];
    value_17 = -value_1 & (value_54 ^ value_56);
    *(uint64 *)&wide_49 = *(uint64 *)vector_9.m256_f32 ^ *(uint64 *)vector_7.m256_f32;
    *((uint64 *)&wide_49 + 1) = *((uint64 *)&wide_43 + 1) ^ *((uint64 *)&wide_45 + 1);
    wide_47 = wide_49;
    wide_48 = JOIN128(*((uint64 *)&wide_44 + 1), *(uint64 *)&vector_9.m256_f32[4]) ^
              JOIN128(*((uint64 *)&wide_46 + 1), *(uint64 *)&vector_7.m256_f32[4]);
    *(uint64 *)&wide_52 = (*(uint64 *)vector_9.m256_f32 ^ *(uint64 *)vector_7.m256_f32) & -value_1;
    *((uint64 *)&wide_52 + 1) = *((uint64 *)&wide_47 + 1) & -value_1;
    *(uint64 *)&wide_53 = (*(uint64 *)&vector_9.m256_f32[4] ^ *(uint64 *)&vector_7.m256_f32[4]) & -value_1;
    *((uint64 *)&wide_53 + 1) = *((uint64 *)&wide_48 + 1) & -value_1;
    wide_50 = wide_52;
    wide_51 = wide_53;
    value_54 ^= value_17;
    value_56 ^= value_17;
    *(uint64 *)&wide_54 = wide_52 ^ *(uint64 *)vector_7.m256_f32;
    *((uint64 *)&wide_54 + 1) = *((uint64 *)&wide_50 + 1) ^ *((uint64 *)&wide_45 + 1);
    *(uint128 *)vector_7.m256_f32 = wide_54;
    *(uint128 *)&vector_7.m256_f32[4] =
        JOIN128(*((uint64 *)&wide_51 + 1), wide_53) ^ JOIN128(*((uint64 *)&wide_46 + 1), *(uint64 *)&vector_7.m256_f32[4]);
    *(uint128 *)vector_9.m256_f32 =
        JOIN128(*((uint64 *)&wide_50 + 1), wide_52) ^ JOIN128(*((uint64 *)&wide_43 + 1), *(uint64 *)vector_9.m256_f32);
    *(uint128 *)&vector_9.m256_f32[4] =
        JOIN128(*((uint64 *)&wide_51 + 1), wide_53) ^ JOIN128(*((uint64 *)&wide_44 + 1), *(uint64 *)&vector_9.m256_f32[4]);
    value_18 = -value_1 & (value_55 ^ value_57);
    value_55 ^= value_18;
    value_57 ^= value_18;
    value_69 = value_55;
    *(uint128 *)vector_24.m256_f32 = wide_54;
    *(uint128 *)&vector_24.m256_f32[4] = *(uint128 *)&vector_7.m256_f32[4];
    do {
        ((int64 (*)())fe25519_multiply_a0760)(&vector_24, &vector_24, *(double *)&wide_54, amount_2);
        if (value_16 != 2 && value_16 != 4)
            ((int64 (*)())fe25519_multiply_a0760)(&vector_24, &vector_24, *(double *)&wide_54, amount_2);
    } while (value_16-- != 0);
    value_55 = value_69;
    vector_7 = vector_24;
    multiply = ((int64 (*)())fe25519_multiply_a0760)(&vector_6, &vector_6, *(double *)vector_24.m256_f32, amount_2);
    LOW8(multiply) = 51;
    value_19 = *(uint64 *)&vector_6.m256_f32[2] + (*(uint64 *)vector_6.m256_f32 >> 51);
    value_20 = *(uint64 *)&vector_6.m256_f32[4] + (value_19 >> 51);
    value_21 = _bzhi_u64(value_20, multiply);
    value_22 = *(uint64 *)&vector_6.m256_f32[6] + (value_20 >> 51);
    value_23 = _bzhi_u64(value_22, multiply);
    value_24 = value_54 + (value_22 >> 51);
    value_25 = _bzhi_u64(value_24, multiply);
    value_26 = _bzhi_u64(*(int64 *)vector_6.m256_f32, multiply) + 19 * (value_24 >> 51);
    value_27 = _bzhi_u64(value_26, multiply);
    value_28 = _bzhi_u64(value_19, multiply) + (value_26 >> 51);
    value_29 = _bzhi_u64(value_28, multiply);
    value_30 = value_21 + (value_28 >> 51);
    value_31 = _bzhi_u64(value_30, multiply);
    value_32 = value_23 + (value_30 >> 51);
    value_33 = _bzhi_u64(value_32, multiply);
    value_34 = value_25 + (value_32 >> 51);
    value_35 = value_27 + 19 * (value_34 >> 51);
    value_36 = _bzhi_u64(value_35, multiply);
    value_37 = value_29 + (value_35 >> 51);
    value_38 = _bzhi_u64(value_37, multiply);
    value_39 = value_31 + (value_37 >> 51);
    value_40 = _bzhi_u64(value_39, multiply);
    value_41 = value_33 + (value_39 >> 51);
    value_42 = _bzhi_u64(value_41, multiply);
    value_43 = _bzhi_u64(value_34, multiply) + (value_41 >> 51);
    *(uint64 *)vector_21.m256_f32 =
        19 * (value_43 >> 51) + value_36 +
        19 * ((_bzhi_u64(value_43, multiply) +
               ((value_42 + ((value_40 + ((value_38 + ((19 * (value_43 >> 51) + value_36 + 19) >> 51)) >> 51)) >> 51)) >> 51)) >>
              51);
    HIGH8(vector_20.m256_f32[0]) = HIGH8(vector_21.m256_f32[0]);
    BYTE1(vector_23.m256_f32[1]) = BYTE1(vector_21.m256_f32[1]);
    value_44 = *(uint64 *)vector_21.m256_f32 >> 16;
    value_45 = value_38 + (*(uint64 *)vector_21.m256_f32 >> 51);
    value_46 = value_40 + (value_45 >> 51);
    value_47 = (value_45 << 51) | _bzhi_u64(*(int64 *)vector_21.m256_f32, multiply);
    value_48 = value_46 << 38;
    value_49 = value_42 + (value_46 >> 51);
    value_50 = LOW8(vector_21.m256_f32[1]);
    value_67 = value_49 >> 39;
    *(uint64 *)vector_22.m256_f32 = value_43 + (value_49 >> 51);
    LOW32(multiply) = LOW32(vector_22.m256_f32[0]) << 12;
    value_51 = (*(uint64 *)vector_22.m256_f32 << 12) & 0x7FFFFFFFFFFFF000LL;
    LOW8(multiply) = 38;
    value_52 = value_51 | (value_49 >> 39) & 0xFFF;
    value_53 = _bzhi_u64(value_45 >> 13, multiply);
    pointer_3 = pointer_4;
    LOW32(value_51) = (value_46 >> 26) | HIGH8(value_51) | LOW32(vector_21.m256_f32[0]) | (value_45 >> 13);
    *pointer_4 = value_47;
    pointer_3[1] = (value_46 << 38) | value_53;
    pointer_3[2] = (value_49 << 25) | (value_46 >> 26) & 0x1FFFFFF;
    pointer_3[3] = value_52;
    return (uint32) -
           (((uint8)(BYTE6(value_47) | value_44 | BYTE1(vector_21.m256_f32[0]) | HIGH8(vector_20.m256_f32[0]) | value_50 |
                     BYTE1(vector_23.m256_f32[1]) | (value_45 << 51 >> 56) | (value_45 >> 21) | (value_45 >> 29) | (value_45 >> 37) |
                     ((value_48 | value_53) >> 32) | BYTE5(value_48) | (value_46 << 38 >> 48) | HIGH8(value_48) | (value_46 >> 34) |
                     (value_46 >> 42) | (((((uint32)value_42 + (value_46 >> 51)) << 25) | (value_46 >> 26) & 0x1FFFFFF) >> 24) |
                     (value_49 >> 7) | ((uint16)(value_49 >> 7) >> 8) | (value_49 << 25 >> 48) | (value_49 << 25 >> 56) | BYTE1(value_52) |
                     (*(uint64 *)vector_22.m256_f32 >> 4) | (*(uint64 *)vector_22.m256_f32 >> 12) | (*(uint64 *)vector_22.m256_f32 >> 20) |
                     (*(uint64 *)vector_22.m256_f32 >> 28) | (*(uint64 *)vector_22.m256_f32 >> 36) | value_51) |
             (uint8)value_67) == 0);
}

// Encrypts a packet body with a counter nonce and appends the authentication tag.
int64 seal_packet_with_counter_9ebd0(int64 arg_1, int64 arg_2, uint32 arg_3) {
    int64 value_1, value_2;
    int value_3;

    value_3 = 0;
    value_2 = 0;
    value_1 = (int)arg_3;
    HIGH32(value_2) = AT(uint32, arg_2, 4);
    chacha20_xor_a0a80(arg_2 + 8, arg_3, arg_1, &value_2);
    poly1305_aead_tag_a0cf0(arg_2 + value_1 + 8, arg_1, &value_2, arg_2, 8, arg_2 + 8, value_1);
    return (uint32)(value_1 + 24);
}

// Checks and decrypts a received packet, returning its plain length.
int64 open_packet_with_counter_9ec50(int arg_1, int64 arg_2, uint32 arg_3) {
    int64 result, value_1;
    int value_2;

    result = 0xFFFFFFFFLL;
    if (arg_3 >= 0x18) {
        value_2 = 0;
        value_1 = 0;
        HIGH32(value_1) = AT(uint32, arg_2, 4);
        return (uint32)chacha20_poly1305_decrypt_a06e0(*(void **)&arg_1, &value_1, arg_2, 8, arg_2 + 8, arg_3 - 24) != 0 ? -1 : arg_3 - 24;
    }
    return result;
}

// Produces one ChaCha20 key stream block from key, counter and nonce.
int64 chacha20_block_9ecc0(int64 arg_1, uint8 *pointer_1, int arg_2, uint8 *text) {
    int16 value_1, value_67, value_68, value_71, value_73, value_74;
    int value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_10, value_11, value_12, value_13, value_14, value_15;
    int value_16, value_17, value_18, value_19, value_20, value_21, value_22, value_23, value_24, value_25, value_26, value_27, value_28,
        value_29;
    int value_30, value_31, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40, value_41, value_42,
        value_43;
    int value_44, value_45, value_46, value_47, value_48, value_49, value_50, value_51, value_52, value_53, value_54, value_55, value_56,
        value_57;
    int value_58, value_59, value_60, value_61, value_62, value_63, value_64, value_65, value_66, value_69, value_70, value_72, value_123,
        value_124;
    int value_125, value_126, value_127, value_128, value_129, value_130, value_131;
    int64 result, value_132;
    char value_75, value_76;
    uint8 value_77, value_78, value_79, value_80, value_81, value_82, value_83, value_84, value_85, value_86, value_87, value_88, value_89,
        value_90;
    uint8 value_91, value_92, value_93, value_94, value_95, value_96, value_97, value_98, value_99, value_100, value_101, value_102,
        value_103, value_104;
    uint8 value_105, value_106, value_107, value_108, value_109, value_110, value_111, value_112, value_113, value_114, value_115,
        value_116, value_117, value_118;
    uint8 value_119, value_120, value_121, value_122;
    uint32 buffer_1[3];

    copy_memory(buffer_1, "key-3daxexpa", sizeof(buffer_1));
    value_132 = arg_1;
    value_78 = *pointer_1;
    value_122 = pointer_1[1];
    value_99 = pointer_1[2];
    value_121 = pointer_1[3];
    value_87 = pointer_1[4];
    value_120 = pointer_1[5];
    value_98 = pointer_1[6];
    value_119 = pointer_1[7];
    value_81 = pointer_1[8];
    value_118 = pointer_1[9];
    value_97 = pointer_1[10];
    value_117 = pointer_1[11];
    value_86 = pointer_1[12];
    value_116 = pointer_1[13];
    value_96 = pointer_1[14];
    value_115 = pointer_1[15];
    value_114 = pointer_1[17];
    value_95 = pointer_1[18];
    value_113 = pointer_1[19];
    value_77 = pointer_1[16];
    value_85 = pointer_1[20];
    value_112 = pointer_1[21];
    value_94 = pointer_1[22];
    value_111 = pointer_1[23];
    value_109 = pointer_1[27];
    value_80 = pointer_1[24];
    value_110 = pointer_1[25];
    value_93 = pointer_1[26];
    value_1 = arg_2;
    value_84 = pointer_1[28];
    value_108 = pointer_1[29];
    value_92 = pointer_1[30];
    value_107 = pointer_1[31];
    value_106 = HIGH8(arg_2);
    value_91 = BYTE2(arg_2);
    value_90 = text[2];
    value_83 = *text;
    value_105 = text[1];
    value_104 = text[3];
    value_102 = text[7];
    value_79 = text[4];
    value_103 = text[5];
    value_89 = text[6];
    value_88 = text[10];
    value_101 = text[9];
    value_100 = text[11];
    value_82 = text[8];
    value_128 = value_77 | (value_113 << 24) | (value_95 << 16) | (value_114 << 8);
    value_2 = (uint8)arg_2 | (HIGH8(arg_2) << 24) | (BYTE2(arg_2) << 16) | (BYTE1(arg_2) << 8);
    value_3 = value_87 | (value_119 << 24) | (value_98 << 16) | (value_120 << 8);
    value_4 = value_79 | (value_102 << 24) | (value_89 << 16) | (value_103 << 8);
    value_125 = 857760878;
    value_5 = *text | (value_104 << 24) | (value_90 << 16) | (value_105 << 8);
    value_6 = value_85 | (value_111 << 24) | (value_94 << 16) | (value_112 << 8);
    value_7 = value_81 | (value_117 << 24) | (value_97 << 16) | (value_118 << 8);
    value_129 = 2036477234;
    value_131 = value_80 | (value_109 << 24) | (value_93 << 16) | (value_110 << 8);
    value_8 = value_86 | (value_115 << 24) | (value_96 << 16) | (value_116 << 8);
    value_9 = 1797285236;
    value_130 = value_82 | (value_100 << 24) | (value_88 << 16) | (value_101 << 8);
    value_10 = value_2;
    value_11 = 10;
    value_124 = value_84 | (value_107 << 24) | (value_92 << 16) | (value_108 << 8);
    value_12 = value_78 | (value_121 << 24) | (value_99 << 16) | (value_122 << 8);
    do {
        value_123 = value_11;
        value_13 = value_8 + value_9;
        value_14 = value_12 + buffer_1[2];
        value_15 = __ROR4__((value_12 + buffer_1[2]) ^ value_10, 16);
        value_16 = __ROR4__((value_15 + value_128) ^ value_12, 20);
        value_17 = value_3;
        value_18 = value_3 + value_125;
        value_19 = value_16 + value_14;
        value_20 = value_6;
        value_21 = value_7;
        value_22 = __ROR4__(value_18 ^ value_5, 16);
        value_23 = value_22 + value_20;
        value_24 = __ROR4__(value_23 ^ value_17, 20);
        value_25 = value_7 + value_129;
        value_26 = __ROR4__(value_19 ^ value_15, 24);
        value_27 = value_24 + value_18;
        value_28 = value_26 + value_15 + value_128;
        value_29 = __ROR4__(value_27 ^ value_22, 24);
        value_30 = __ROR4__(value_25 ^ value_4, 16);
        value_31 = value_29 + value_23;
        value_127 = __ROR4__(value_28 ^ value_16, 25);
        value_32 = __ROR4__(value_31 ^ value_24, 25);
        value_33 = value_32 + value_19;
        value_34 = __ROR4__((value_30 + value_131) ^ value_21, 20);
        value_35 = value_34 + value_25;
        value_36 = __ROR4__(value_35 ^ value_30, 24);
        value_37 = value_36 + value_30 + value_131;
        value_126 = value_36;
        value_38 = __ROR4__(value_37 ^ value_34, 25);
        value_39 = value_38 + value_27;
        value_40 = __ROR4__(value_13 ^ value_130, 16);
        value_41 = value_13;
        value_42 = value_40 + value_124;
        value_43 = __ROR4__((value_40 + value_124) ^ value_8, 20);
        value_44 = value_43 + value_41;
        value_45 = __ROR4__(value_44 ^ value_40, 24);
        value_46 = value_45 + value_42;
        value_47 = __ROR4__(value_33 ^ value_45, 16);
        value_48 = value_47 + value_37;
        value_49 = __ROR4__(value_46 ^ value_43, 25);
        value_50 = value_49 + value_35;
        value_51 = __ROR4__(value_48 ^ value_32, 20);
        value_52 = __ROR4__(value_39 ^ value_26, 16);
        value_53 = value_52 + value_46;
        value_54 = __ROR4__(value_50 ^ value_29, 16);
        buffer_1[2] = value_51 + value_33;
        value_55 = value_54 + value_28;
        value_130 = __ROR4__((value_51 + value_33) ^ value_47, 24);
        value_131 = value_130 + value_48;
        value_56 = (value_130 + value_48) ^ value_51;
        value_57 = __ROR4__(value_53 ^ value_38, 20);
        value_125 = value_57 + value_39;
        value_10 = __ROR4__((value_57 + value_39) ^ value_52, 24);
        value_58 = __ROR4__(value_55 ^ value_49, 20);
        value_124 = value_10 + value_53;
        value_59 = (value_10 + value_53) ^ value_57;
        value_129 = value_58 + value_50;
        value_60 = value_127 + value_44;
        value_5 = __ROR4__((value_58 + value_50) ^ value_54, 24);
        value_7 = __ROR4__(value_59, 25);
        value_128 = value_5 + value_55;
        value_8 = __ROR4__((value_5 + value_55) ^ value_58, 25);
        value_61 = __ROR4__((value_127 + value_44) ^ value_126, 16);
        value_62 = value_61 + value_31;
        value_63 = __ROR4__(value_62 ^ value_127, 20);
        value_9 = value_63 + value_60;
        value_64 = __ROR4__(value_9 ^ value_61, 24);
        value_65 = value_64 + value_62;
        value_4 = value_64;
        value_66 = value_65 ^ value_63;
        value_6 = value_65;
        value_3 = __ROR4__(value_56, 25);
        value_12 = __ROR4__(value_66, 25);
        value_11 = value_123 - 1;
    } while (value_123 != 1);
    value_67 = ((HIGH8(buffer_1[1]) << 8) | 0x65) + (LOW8(buffer_1[2]) | (BYTE1(buffer_1[2]) << 8));
    buffer_1[2] = ((BYTE2(buffer_1[1]) << 24) | 0x700000 | (HIGH8(buffer_1[1]) << 8) | 0x65) +
                  (LOW8(buffer_1[2]) | (HIGH8(buffer_1[2]) << 24) | (BYTE2(buffer_1[2]) << 16) | (BYTE1(buffer_1[2]) << 8));
    value_68 = ((BYTE1(buffer_1[1]) << 8) | 0x6E) + ((uint8)value_125 | (BYTE1(value_125) << 8));
    value_125 = ((LOW8(buffer_1[1]) << 24) | 0x200000 | (BYTE1(buffer_1[1]) << 8) | 0x6E) +
                ((uint8)value_125 | (HIGH8(value_125) << 24) | (BYTE2(value_125) << 16) | (BYTE1(value_125) << 8));
    value_69 = ((LOW8(buffer_1[0]) << 24) | 0x200000 | (BYTE1(buffer_1[0]) << 8) | 0x74) +
               ((uint8)value_9 | (HIGH8(value_9) << 24) | (BYTE2(value_9) << 16) | (BYTE1(value_9) << 8));
    value_70 = (value_81 | (value_117 << 24) | (value_97 << 16) | (value_118 << 8)) +
               ((uint8)value_7 | (HIGH8(value_7) << 24) | (BYTE2(value_7) << 16) | (BYTE1(value_7) << 8));
    value_71 = (value_85 | (value_112 << 8)) + ((uint8)value_6 | (BYTE1(value_6) << 8));
    value_76 = (uint32)((value_85 | (value_111 << 24) | (value_94 << 16) | (value_112 << 8)) +
                        ((uint8)value_6 | (HIGH8(value_6) << 24) | (BYTE2(value_6) << 16) | (BYTE1(value_6) << 8))) >>
               24;
    value_75 = (uint32)((value_85 | (value_111 << 24) | (value_94 << 16) | (value_112 << 8)) +
                        ((uint8)value_6 | (HIGH8(value_6) << 24) | (BYTE2(value_6) << 16) | (BYTE1(value_6) << 8))) >>
               16;
    value_72 = (value_84 | (value_107 << 24) | (value_92 << 16) | (value_108 << 8)) +
               ((uint8)value_124 | (HIGH8(value_124) << 24) | (BYTE2(value_124) << 16) | (BYTE1(value_124) << 8));
    value_73 = (value_84 | (value_108 << 8)) + ((uint8)value_124 | (BYTE1(value_124) << 8));
    value_74 = (value_82 | (value_101 << 8)) + ((uint8)value_130 | (BYTE1(value_130) << 8));
    *(uint16 *)value_132 = value_67;
    AT(uint16, value_132, 2) = HIGH16(buffer_1[2]);
    AT(uint16, value_132, 4) = value_68;
    AT(uint16, value_132, 6) = HIGH16(value_125);
    AT(uint8, value_132, 8) = value_129 + 50;
    AT(uint8, value_132, 9) = (uint16)(((HIGH8(buffer_1[0]) << 8) | 0x32) + ((uint8)value_129 | (BYTE1(value_129) << 8))) >> 8;
    AT(uint8, value_132, 10) =
        (uint32)(((BYTE2(buffer_1[0]) << 24) | 0x620000 | (HIGH8(buffer_1[0]) << 8) | 0x32) +
                 ((uint8)value_129 | (HIGH8(value_129) << 24) | (BYTE2(value_129) << 16) | (BYTE1(value_129) << 8))) >>
        16;
    AT(uint8, value_132, 11) =
        (uint32)(((BYTE2(buffer_1[0]) << 24) | 0x620000 | (HIGH8(buffer_1[0]) << 8) | 0x32) +
                 ((uint8)value_129 | (HIGH8(value_129) << 24) | (BYTE2(value_129) << 16) | (BYTE1(value_129) << 8))) >>
        24;
    AT(uint16, value_132, 12) = value_69;
    AT(uint8, value_132, 14) = BYTE2(value_69);
    AT(uint8, value_132, 15) = HIGH8(value_69);
    AT(uint8, value_132, 16) = value_78 + value_12;
    AT(uint8, value_132, 17) = (uint16)((value_78 | (value_122 << 8)) + ((uint8)value_12 | (BYTE1(value_12) << 8))) >> 8;
    AT(uint8, value_132, 18) = (uint32)((value_78 | (value_121 << 24) | (value_99 << 16) | (value_122 << 8)) +
                                        ((uint8)value_12 | (HIGH8(value_12) << 24) | (BYTE2(value_12) << 16) | (BYTE1(value_12) << 8))) >>
                               16;
    AT(uint8, value_132, 19) = (uint32)((value_78 | (value_121 << 24) | (value_99 << 16) | (value_122 << 8)) +
                                        ((uint8)value_12 | (HIGH8(value_12) << 24) | (BYTE2(value_12) << 16) | (BYTE1(value_12) << 8))) >>
                               24;
    AT(uint8, value_132, 20) = value_87 + value_3;
    AT(uint8, value_132, 21) = (uint16)((value_87 | (value_120 << 8)) + ((uint8)value_3 | (BYTE1(value_3) << 8))) >> 8;
    AT(uint8, value_132, 22) = (uint32)((value_87 | (value_119 << 24) | (value_98 << 16) | (value_120 << 8)) +
                                        ((uint8)value_3 | (HIGH8(value_3) << 24) | (BYTE2(value_3) << 16) | (BYTE1(value_3) << 8))) >>
                               16;
    AT(uint8, value_132, 23) = (uint32)((value_87 | (value_119 << 24) | (value_98 << 16) | (value_120 << 8)) +
                                        ((uint8)value_3 | (HIGH8(value_3) << 24) | (BYTE2(value_3) << 16) | (BYTE1(value_3) << 8))) >>
                               24;
    AT(uint16, value_132, 24) = value_70;
    AT(uint8, value_132, 26) = BYTE2(value_70);
    AT(uint8, value_132, 27) = HIGH8(value_70);
    AT(uint8, value_132, 28) = value_86 + value_8;
    AT(uint8, value_132, 29) = (uint16)((value_86 | (value_116 << 8)) + ((uint8)value_8 | (BYTE1(value_8) << 8))) >> 8;
    AT(uint8, value_132, 30) = (uint32)((value_86 | (value_115 << 24) | (value_96 << 16) | (value_116 << 8)) +
                                        ((uint8)value_8 | (HIGH8(value_8) << 24) | (BYTE2(value_8) << 16) | (BYTE1(value_8) << 8))) >>
                               16;
    AT(uint8, value_132, 31) = (uint32)((value_86 | (value_115 << 24) | (value_96 << 16) | (value_116 << 8)) +
                                        ((uint8)value_8 | (HIGH8(value_8) << 24) | (BYTE2(value_8) << 16) | (BYTE1(value_8) << 8))) >>
                               24;
    AT(uint8, value_132, 32) = value_77 + value_128;
    AT(uint8, value_132, 33) = (uint16)((value_77 | (value_114 << 8)) + ((uint8)value_128 | (BYTE1(value_128) << 8))) >> 8;
    AT(uint8, value_132, 34) =
        (uint32)((value_77 | (value_113 << 24) | (value_95 << 16) | (value_114 << 8)) +
                 ((uint8)value_128 | (HIGH8(value_128) << 24) | (BYTE2(value_128) << 16) | (BYTE1(value_128) << 8))) >>
        16;
    AT(uint8, value_132, 35) =
        (uint32)((value_77 | (value_113 << 24) | (value_95 << 16) | (value_114 << 8)) +
                 ((uint8)value_128 | (HIGH8(value_128) << 24) | (BYTE2(value_128) << 16) | (BYTE1(value_128) << 8))) >>
        24;
    AT(uint16, value_132, 36) = value_71;
    AT(uint8, value_132, 38) = value_75;
    AT(uint8, value_132, 39) = value_76;
    AT(uint8, value_132, 40) = value_80 + value_131;
    AT(uint8, value_132, 41) = (uint16)((value_80 | (value_110 << 8)) + ((uint8)value_131 | (BYTE1(value_131) << 8))) >> 8;
    AT(uint8, value_132, 42) =
        (uint32)((value_80 | (value_109 << 24) | (value_93 << 16) | (value_110 << 8)) +
                 ((uint8)value_131 | (HIGH8(value_131) << 24) | (BYTE2(value_131) << 16) | (BYTE1(value_131) << 8))) >>
        16;
    AT(uint8, value_132, 43) =
        (uint32)((value_80 | (value_109 << 24) | (value_93 << 16) | (value_110 << 8)) +
                 ((uint8)value_131 | (HIGH8(value_131) << 24) | (BYTE2(value_131) << 16) | (BYTE1(value_131) << 8))) >>
        24;
    AT(uint16, value_132, 44) = value_73;
    AT(uint8, value_132, 46) = BYTE2(value_72);
    AT(uint8, value_132, 47) = HIGH8(value_72);
    AT(uint8, value_132, 48) = value_1 + value_10;
    AT(uint8, value_132, 49) = (uint16)(((uint8)value_1 | (HIGH8(value_1) << 8)) + ((uint8)value_10 | (BYTE1(value_10) << 8))) >> 8;
    AT(uint8, value_132, 50) = (uint32)(((uint8)value_1 | (value_106 << 24) | (value_91 << 16) | (HIGH8(value_1) << 8)) +
                                        ((uint8)value_10 | (HIGH8(value_10) << 24) | (BYTE2(value_10) << 16) | (BYTE1(value_10) << 8))) >>
                               16;
    AT(uint8, value_132, 51) = (uint32)(((uint8)value_1 | (value_106 << 24) | (value_91 << 16) | (HIGH8(value_1) << 8)) +
                                        ((uint8)value_10 | (HIGH8(value_10) << 24) | (BYTE2(value_10) << 16) | (BYTE1(value_10) << 8))) >>
                               24;
    AT(uint8, value_132, 52) = value_83 + value_5;
    AT(uint8, value_132, 53) = (uint16)((value_83 | (value_105 << 8)) + ((uint8)value_5 | (BYTE1(value_5) << 8))) >> 8;
    AT(uint8, value_132, 54) = (uint32)((value_83 | (value_104 << 24) | (value_90 << 16) | (value_105 << 8)) +
                                        ((uint8)value_5 | (HIGH8(value_5) << 24) | (BYTE2(value_5) << 16) | (BYTE1(value_5) << 8))) >>
                               16;
    AT(uint8, value_132, 55) = (uint32)((value_83 | (value_104 << 24) | (value_90 << 16) | (value_105 << 8)) +
                                        ((uint8)value_5 | (HIGH8(value_5) << 24) | (BYTE2(value_5) << 16) | (BYTE1(value_5) << 8))) >>
                               24;
    AT(uint8, value_132, 56) = value_79 + value_4;
    AT(uint8, value_132, 57) = (uint16)((value_79 | (value_103 << 8)) + ((uint8)value_4 | (BYTE1(value_4) << 8))) >> 8;
    AT(uint8, value_132, 58) = (uint32)((value_79 | (value_102 << 24) | (value_89 << 16) | (value_103 << 8)) +
                                        ((uint8)value_4 | (HIGH8(value_4) << 24) | (BYTE2(value_4) << 16) | (BYTE1(value_4) << 8))) >>
                               16;
    AT(uint8, value_132, 59) = (uint32)((value_79 | (value_102 << 24) | (value_89 << 16) | (value_103 << 8)) +
                                        ((uint8)value_4 | (HIGH8(value_4) << 24) | (BYTE2(value_4) << 16) | (BYTE1(value_4) << 8))) >>
                               24;
    result = (uint8)(value_82 + value_130);
    AT(uint16, value_132, 60) = value_74;
    AT(uint8, value_132, 62) =
        (uint32)((value_82 | (value_100 << 24) | (value_88 << 16) | (value_101 << 8)) +
                 ((uint8)value_130 | (HIGH8(value_130) << 24) | (BYTE2(value_130) << 16) | (BYTE1(value_130) << 8))) >>
        16;
    AT(uint8, value_132, 63) =
        (uint32)((value_82 | (value_100 << 24) | (value_88 << 16) | (value_101 << 8)) +
                 ((uint8)value_130 | (HIGH8(value_130) << 24) | (BYTE2(value_130) << 16) | (BYTE1(value_130) << 8))) >>
        24;
    return result;
}

// Encrypts data and computes its authentication tag.
int64 chacha20_poly1305_encrypt_a0680(int64 arg_1, int64 arg_2, int64 arg_3, uint32 arg_4, int64 arg_5, uint32 arg_6) {
    int64 value_1;

    chacha20_xor_a0a80(arg_5, arg_6, arg_1, arg_2);
    return poly1305_aead_tag_a0cf0(value_1, arg_1, arg_2, arg_3, arg_4, arg_5, arg_6);
}

// Verifies the tag and then decrypts the data.
int64 chacha20_poly1305_decrypt_a06e0(void *pointer_1, int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    uint32 value_1;
    int64 result;
    uint128 buffer_1[4];
    uint128 *pointer_2;

    value_1 = arg_5;
    poly1305_aead_tag_a0cf0(buffer_1, pointer_1, arg_1, arg_2, (uint32)arg_3, arg_4, arg_5);
    result = 0xFFFFFFFFLL;
    if (v_ptestz((Vec128)(*pointer_2 ^ buffer_1[0]), (Vec128)(*pointer_2 ^ buffer_1[0]))) {
        chacha20_xor_a0a80(arg_4, value_1, pointer_1, arg_1);
        return 0;
    }
    return result;
}

// Multiplies two Curve25519 field elements.
int64 fe25519_multiply_a0760(uint64 *pointer_1, uint64 *pointer_2, uint64 *pointer_3) {
    uint64 value_1, value_3;
    int value_2;
    uint128 wide_1;
    int128 wide_2, wide_3;
    int64 result;

    value_1 = pointer_2[3];
    value_3 = pointer_3[2];
    value_2 = (*(uint64 *)0x10LL) * value_3 + value_1 * *(uint32 *)((char *)&loc_7 + 1);
    wide_1 =
        (uint64)((*(uint64 *)0x10LL) * *(uint64 *)((char *)&loc_7 + 1)) + value_1 * (uint128)*pointer_3 + 0 * (uint128)(19 * pointer_3[4]) +
        ((JOIN128((0 * (uint128)0LL) >> 64,
                  *pointer_2 * value_3 + *(uint64 *)((char *)&loc_7 + 1) * *(uint64 *)((char *)&loc_7 + 1) + value_1 * 19 * pointer_3[4]) +
          ((*pointer_2 * *(uint64 *)((char *)&loc_7 + 1) + *(uint64 *)((char *)&loc_7 + 1) * *pointer_3 +
            value_1 * (uint128)(19 * pointer_3[3]) + 0 * (uint128)(19 * value_3) + 0) >>
           51)) >>
         51);
    LOW8(value_2) = 51;
    wide_2 = JOIN128(((*(uint64 *)0x10LL) * value_3 + value_1 * (uint128) * (uint64 *)((char *)&loc_7 + 1) + 0 * (uint128)0LL) >> 64,
                     (*(uint64 *)0x10LL) * value_3 + value_1 * *(uint64 *)((char *)&loc_7 + 1)) +
             (wide_1 >> 51);
    wide_3 = JOIN128(19LL * (*((uint64 *)&wide_2 + 1) >> 51), _bzhi_u64(0, value_2)) + (uint64)(wide_2 >> 51) * (uint128)0x13uLL;
    result = _bzhi_u64(
        *pointer_2 * *(uint64 *)((char *)&loc_7 + 1) + *(uint64 *)((char *)&loc_7 + 1) * *pointer_3 + value_1 * 19 * pointer_3[3], value_2);
    *pointer_1 = _bzhi_u64(wide_3, value_2);
    pointer_1[1] = result + (wide_3 >> 51);
    pointer_1[2] = _bzhi_u64(0, value_2);
    pointer_1[3] = _bzhi_u64(wide_1, value_2);
    pointer_1[4] = _bzhi_u64(wide_2, value_2);
    return result;
}

// Encrypts or decrypts a buffer with the ChaCha20 key stream.
void chacha20_xor_a0a80(int64 arg_1, uint32 arg_2, int64 arg_3, int64 text) {
    int64 value_1, value_2, value_3, value_7, value_9, value_12, value_13, value_15, value_17, value_18, value_19, value_20;
    uint64 value_4, value_6, value_8, value_10, value_11, value_14;
    bool value_5;
    int128 wide_1, wide_2;
    uint128 wide_3;
    int value_16;
    uint32 value_21;
    Vec256 vector_1;

    if ((int)arg_2 > 0) {
        value_1 = 1;
        value_2 = 0;
        value_3 = 0;
        value_4 = 0;
        value_21 = ((arg_2 - 1) >> 6) + 1;
        do {
            value_6 = arg_2;
            value_18 = value_2;
            value_20 = value_3;
            value_19 = value_1;
            if (value_4 > arg_2)
                value_6 = value_4;
            value_7 = value_6 + value_3;
            if (value_6 + value_3 >= 0x3F)
                value_7 = 63;
            value_8 = value_6 - (value_2 << 6);
            chacha20_block_9ecc0(&vector_1, arg_3, value_1, text);
            if (value_8 >= 0x20) {
                if (value_8 >= 0x3F)
                    value_8 = 63;
                value_11 = value_8 + 1;
                value_12 = value_11 & 0x1F;
                if ((value_11 & 0x1F) == 0)
                    value_12 = 32;
                value_13 = value_7 - value_12;
                value_10 = value_11 - value_12;
                value_14 = 0;
                value_15 = value_13 + 1;
                do {
                    wide_1 = AT(uint128, arg_1, value_14);
                    wide_2 = *(uint128 *)(arg_1 + value_14 + 16);
                    wide_3 = JOIN128(*((uint64 *)&wide_2 + 1), *(uint64 *)(arg_1 + value_14 + 16)) ^
                             *(uint128 *)&vector_1.m256_f32[value_14 / 4 + 4];
                    AT(uint128, arg_1, value_14) =
                        JOIN128(*((uint64 *)&wide_1 + 1), AT(uint64, arg_1, value_14)) ^ *(uint128 *)&vector_1.m256_f32[value_14 / 4];
                    *(uint128 *)(arg_1 + value_14 + 16) = wide_3;
                    value_14 += 32LL;
                } while (value_15 != value_14);
                value_9 = value_18;
            } else {
                value_9 = value_18;
                value_10 = 0;
            }
            value_16 = value_19;
            value_17 = value_20;
            do {
                if (value_4 + value_10 >= arg_2)
                    break;
                AT(uint8, arg_1, value_10) ^= *((uint8 *)vector_1.m256_f32 + value_10);
                ++value_10;
            } while (value_10 != 64);
            value_4 += 64LL;
            value_2 = value_9 + 1;
            arg_1 += 64;
            value_3 = value_17 - 64;
            value_5 = value_16 == value_21;
            value_1 = (uint32)(value_16 + 1);
        } while (!value_5);
    }
}

// Computes the Poly1305 tag over the header and ciphertext.
int64 poly1305_aead_tag_a0cf0(uint64 *pointer_1, int64 arg_1, int64 text, const void *pointer_2, uint32 arg_2, char *text_1, uint32 arg_3) {
    uint32 value_1, value_5, value_7, value_9, value_11, value_13, value_15, value_17, value_19, value_21, value_23, value_63;
    uint64 value_2, value_27, value_28, value_29, value_30;
    int value_3;
    bool value_4;
    int value_6, value_8, value_10, value_12, value_14, value_16, value_18, value_20, value_22, value_24, value_25, value_64, value_65,
        value_66;
    int value_67, value_68;
    int64 value_26, result;
    uint128 wide_1;
    int128 s, wide_2, wide_3, wide_4, wide_5;
    char value_31, value_32, value_33, value_34, value_35, value_36, value_37, value_38, value_39, value_40, value_41, value_42, value_43,
        value_44;
    char value_45, value_46, value_47, value_48, value_49, value_50, value_51, value_52, value_53, value_54, value_55, value_56, value_57,
        value_58;
    char value_59, value_60, value_61, value_62;
    uint64 *pointer_3;
    uint64 buffer_1[3];
    uint64 *pointer_4;

    value_1 = arg_3;
    pointer_4 = pointer_1;
    value_2 = arg_2;
    buffer_1[0] = arg_2;
    buffer_1[1] = (int)arg_3;
    chacha20_block_9ecc0(&wide_2, arg_1, 0, text);
    value_63 = wide_2 & 0x3FFFFFF;
    value_64 = ((int64)wide_2 >> 26) & 0x3FFFF03;
    value_65 = (*(int64 *)((char *)&wide_2 + 4) >> 20) & 0x3FFC0FF;
    value_66 = (*((int64 *)&wide_2 + 1) >> 14) & 0x3F03FFF;
    value_67 = (HIGH32(wide_2) >> 8) & 0xFFFFF;
    wide_4 = 0u;
    value_68 = 0;
    wide_5 = wide_3;
    memset((char *)&s + value_2, 0, 16 - value_2);
    memcpy(&s, pointer_2, value_2);
    poly1305_block_a1230(&value_63, &s);
    if ((int)arg_3 < 16LL) {
        value_3 = arg_3;
        if (!arg_3)
            goto LABEL_5;
        goto LABEL_4;
    }
    do {
        poly1305_block_a1230(&value_63, text_1);
        value_3 = value_1 - 16;
        text_1 += 16;
        value_4 = value_1 <= 0x1F;
        value_1 -= 16;
    } while (!value_4);
    if (value_3) {
    LABEL_4:
        s = 0u;
        memcpy(&s, text_1, value_3);
        poly1305_block_a1230(&value_63, &s);
    }
LABEL_5:
    poly1305_block_a1230(&value_63, buffer_1);
    value_5 = DWORD1(wide_4) + ((uint32)wide_4 >> 26);
    value_6 = value_5 & 0x3FFFFFF;
    value_7 = DWORD2(wide_4) + (value_5 >> 26);
    value_8 = value_7 & 0x3FFFFFF;
    value_9 = HIGH32(wide_4) + (value_7 >> 26);
    value_10 = value_9 & 0x3FFFFFF;
    value_11 = value_68 + (value_9 >> 26);
    value_12 = value_11 & 0x3FFFFFF;
    value_13 = (wide_4 & 0x3FFFFFF) + 5 * (value_11 >> 26);
    value_14 = value_13 & 0x3FFFFFF;
    value_15 = value_6 + (value_13 >> 26);
    value_16 = value_15 & 0x3FFFFFF;
    value_17 = value_8 + (value_15 >> 26);
    value_18 = value_17 & 0x3FFFFFF;
    value_19 = value_10 + (value_17 >> 26);
    value_20 = value_19 & 0x3FFFFFF;
    value_21 = value_12 + (value_19 >> 26);
    value_22 = 5 * (value_21 >> 26) + value_14;
    value_23 = (value_21 & 0x3FFFFFF) + ((value_20 + ((value_18 + ((value_16 + ((uint32)(value_22 + 5) >> 26)) >> 26)) >> 26)) >> 26);
    value_24 = -(value_23 >> 26) & 0x3FFFFFF;
    value_25 = value_24 & (value_22 + 5);
    value_26 = ((value_23 >> 26) - 1) & value_18 | value_24 & (value_18 + ((value_16 + ((uint32)(value_22 + 5) >> 26)) >> 26));
    value_27 = (uint64)(((value_23 >> 26) - 1) & value_16 | value_24 & (value_16 + ((uint32)(value_22 + 5) >> 26))) << 26;
    value_28 = (uint64)(((value_23 >> 26) - 1) & value_20 |
                        (value_20 + ((value_18 + ((value_16 + ((uint32)(value_22 + 5) >> 26)) >> 26)) >> 26)) & value_24)
               << 14;
    value_29 = (uint32)value_26 >> 12;
    value_30 = value_26 << 52;
    pointer_3 = pointer_4;
    wide_1 = JOIN128(value_29, value_30) + value_27 + wide_5 + (((value_23 >> 26) - 1) & value_22 | value_25);
    result = wide_1;
    *pointer_4 = wide_1;
    pointer_3[1] = *((uint64 *)&wide_1 + 1) + value_28 + ((uint64)(value_21 & ((value_23 >> 26) - 1) | value_23 & -(value_23 >> 26)) << 40);
    value_63 = 0;
    value_64 = 0;
    value_65 = 0;
    value_66 = 0;
    value_67 = 0;
    wide_4 = 0u;
    value_68 = 0;
    wide_5 = 0u;
    wide_2 = 0u;
    wide_3 = 0u;
    value_31 = 0;
    value_32 = 0;
    value_33 = 0;
    value_34 = 0;
    value_35 = 0;
    value_36 = 0;
    value_37 = 0;
    value_38 = 0;
    value_39 = 0;
    value_40 = 0;
    value_41 = 0;
    value_42 = 0;
    value_43 = 0;
    value_44 = 0;
    value_45 = 0;
    value_46 = 0;
    value_47 = 0;
    value_48 = 0;
    value_49 = 0;
    value_50 = 0;
    value_51 = 0;
    value_52 = 0;
    value_53 = 0;
    value_54 = 0;
    value_55 = 0;
    value_56 = 0;
    value_57 = 0;
    value_58 = 0;
    value_59 = 0;
    value_60 = 0;
    value_61 = 0;
    value_62 = 0;
    return result;
}

// Adds one 16 byte block into the Poly1305 state.
uint32 *poly1305_block_a1230(uint32 *pointer_1, int64 arg_1) {
    int64 value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_8, value_9, value_11, value_12, value_13, value_14, value_22;
    int64 value_23, value_24, value_25;
    uint64 value_10, value_15, value_17, value_18, value_19, value_21;
    int value_16;
    uint32 value_20;
    int128 wide_1;
    uint32 *result;

    value_1 = pointer_1[2];
    value_23 = pointer_1[3];
    value_24 = *pointer_1;
    value_22 = 5 * pointer_1[3];
    value_2 = pointer_1[1];
    value_3 = pointer_1[7] + ((AT(int64, arg_1, 4) >> 20) & 0x3FFFFFF);
    value_25 = pointer_1[4];
    value_4 = (uint32)(5 * value_25);
    value_5 = pointer_1[5] + (*(uint32 *)arg_1 & 0x3FFFFFF);
    value_6 = pointer_1[6] + ((*(int64 *)arg_1 >> 26) & 0x3FFFFFF);
    value_7 = (uint32)(5 * value_1);
    value_8 = pointer_1[8] + ((AT(int64, arg_1, 8) >> 14) & 0x3FFFFFF);
    value_9 = pointer_1[9] + (AT(uint32, arg_1, 12) >> 8) + 0x1000000;
    value_10 = value_4 * value_6 + value_22 * value_3 + value_5 * value_24 + value_7 * value_8 + value_9 * (uint32)(5 * value_2);
    value_11 = value_2 * value_5 + value_4 * value_3 + value_6 * value_24 + value_22 * value_8 + value_9 * value_7;
    value_12 = value_1 * value_5 + value_2 * value_6 + value_3 * value_24 + value_4 * value_8 + value_9 * value_22;
    value_13 = value_23 * value_5 + value_1 * value_6 + value_2 * value_3 + value_8 * value_24 + value_9 * value_4;
    value_14 = value_25 * value_5 + value_23 * value_6 + value_1 * value_3 + value_2 * value_8 + value_24 * value_9;
    value_15 = value_11 + (value_10 >> 26);
    value_16 = value_15 & 0x3FFFFFF;
    value_17 = value_12 + (value_15 >> 26);
    value_18 = value_13 + (value_17 >> 26);
    value_19 = value_14 + (value_18 >> 26);
    value_20 = value_19 & 0x3FFFFFF;
    value_21 = (value_10 & 0x3FFFFFF) + 5 * (value_19 >> 26);
    LOW32(wide_1) = value_21;
    DWORD1(wide_1) = value_16 + (value_21 >> 26);
    DWORD2(wide_1) = value_17;
    result = pointer_1;
    HIGH32(wide_1) = value_18;
    AT(uint128, pointer_1, 5) = wide_1 & online_crypto_block_ab6100;
    pointer_1[9] = value_20;
    return result;
}
