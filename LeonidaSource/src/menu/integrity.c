// ============================================================================
//  Integrity
//  Checking the menu's own integrity: seals, SHA-256, protected strings and
//  game state checks.
//
//  In this file:
//    Seal Checks                                  6
//    Hashing And Decoding                         8
//    Game State Checks                            5
// ============================================================================

#include "functions.h"

// ============================================================================
//  Seal Checks
// ============================================================================

// Hashes the protected image a piece per call and reports when done.
#ifdef TO_READ // Not accepted by the compiler yet; the ELF has it from exact/menu/integrity.s.
int64 hash_image_in_steps(int64 arg_1, uint32 arg_2) {
    uint32 value_1, value_4;
    int64 result;
    int value_2;
    uint64 value_3;
    char *text_1;

    value_1 = data_2c90f4[0];
    if (data_2c90f4[0] == 0 || sealed_image_range < 0x222455uLL || data_2c90f4[0] + (uint64)sealed_image_range > 0x31D79C) {
        flag_integrity_failure(8u, sealed_image_range);
        return 0;
    } else {
        text_1 = (char *)memset + sealed_image_range;
        if (AT(uint32, arg_1, 116)) {
            value_2 = AT(uint32, arg_1, 112);
        } else {
            sha256_init(arg_1);
            AT(uint64, arg_1, 112) = 0x100000000LL;
            value_2 = 0;
        }
        value_3 = value_1 - value_2;
        if ((uint32)value_3 >= arg_2)
            value_3 = arg_2;
        sha256_update(arg_1, (int64)&text_1[value_2], value_3);
        value_4 = AT(uint32, arg_1, 112) + value_3;
        result = 0;
        AT(uint32, arg_1, 112) = value_4;
        if (value_4 >= value_1) {
            sha256_final((int64 *)arg_1, arg_1 + 120);
            AT(uint32, arg_1, 116) = 0;
            return 1;
        }
    }
    return result;
}
#endif

// Checks the seal record against the loader's values and flags a mismatch.
char verify_seal_header(int64 arg_1) {
    int64 value_1;
    char result;

    value_1 = 0;
    result = 0;
    while (value_1 != 16) {
        result |= *((uint8 *)&integrity_seal_magic + value_1 + 40);
        ++value_1;
    }
    if (integrity_seal_magic == 1279346003 && integrity_seal_version == 1) {
        if (integrity_check_count) {
            if ((uint32)integrity_check_count <= 8) {
                if (result) {
                    result = 0x80;
                    if ((*(uint64 *)0x9200000180) != 1414743380 || (~(*(uint64 *)0x9200000184) & 3) != 0)
                        return flag_integrity_failure(arg_1, ((uint64)(*(uint64 *)0x9200000180) << 32) | (*(uint64 *)0x9200000184));
                }
            }
        }
    }
    return result;
}

// Logs a seal check state once and marks the menu as failed.
int64 flag_integrity_failure(uint32 arg_1, int64 arg_2) {
    int value_1;
    int64 result;

    value_1 = integrity_int_2d3b88;
    if (!_bittest(&value_1, arg_1)) {
        integrity_int_2d3b88 |= 1 << arg_1;
        write_log_line("st %u %x", arg_1, arg_2);
    }
    result = (uint32)integrity_seal_magic;
    if (integrity_seal_magic == 1279346003) {
        result = (uint32)integrity_seal_version;
        if (integrity_seal_version == 1) {
            if (integrity_check_count) {
                result = (uint32)integrity_check_count;
                if ((uint32)integrity_check_count <= 8 && !integrity_failure_code) {
                    integrity_failure_code = arg_1;
                    if (!integrity_block_frame) {
                        has_integrity_block_override = 1;
                        result = (uint32)(menu_frame_counter + 1);
                        integrity_block_frame = menu_frame_counter + 1;
                    }
                    ++game_native_call_count;
                }
            }
        }
    }
    return result;
}

// Checks a field holds the menu's own address.
int64 is_object_hooked_by_menu(int64 arg_1) {
    return AT(uint64, arg_1, 13200) == 0x9200000DE0LL;
}

// Checks code, data and the option table lie in expected segments.
int64 verify_menu_integrity(void) {
    int64 value_1;
    int value_2;
    int value_3, value_4, value_5, value_6, is_range_in_segment_2;
    int64 result, value_8, value_10, value_12, value_13, value_16, value_17, value_19, value_20, value_21, value_22, value_24;
    uint32 value_7;
    uint64 value_9, value_11, value_14, value_18, value_23;
    char value_15;

    if ((uint64)integrity_long_2cd488 >= 0x31D79C)
        value_1 = integrity_long_2cd488 + 0xFFFFFFFFFFCE2864LL >= 0x4000;
    else
        LOW32(value_1) = 1;
    value_2 = value_1 + 2 * ((uint32)is_range_in_segment(memset, 2237525, 1, 0) == 0);
    value_3 = value_2 + 4 * ((uint32)is_range_in_segment(verify_menu_integrity, 1, 1, 0) == 0);
    value_4 = value_3 + 8 * ((uint32)is_range_in_segment((uint64)memset + sealed_image_range[0], sealed_image_range[1], 0, 1) == 0);
    value_5 = value_4 | (16 * ((uint32)is_range_in_segment(sealed_image_range, 128, 2, 1) == 0));
    value_6 = 32 * ((uint32)is_range_in_segment(&integrity_seal_magic, 488, 2, 1) == 0);
    is_range_in_segment_2 = is_range_in_segment(&pointer_2381d0, 6144, 0, 1) == 0;
    result = 0;
    value_7 = value_5 | value_6 | (is_range_in_segment_2 << 6);
    while (result != 256) {
        value_24 = result;
        value_8 = 24 * result;
        value_9 = *(uint64 *)((char *)&pointer_2381d0 + value_8);
        value_10 = *(uint32 *)((char *)&pointer_2381d0 + value_8 + 8);
        value_11 = *(uint64 *)((char *)&pointer_2381d0 + value_8 + 16);
        if (value_11 && !(uint32)is_range_in_segment(value_11, 1, 0, 1))
            value_7 |= 0x80u;
        if (value_9) {
            if ((uint32)is_range_in_segment(value_9, 48 * value_10, 0, 1)) {
                value_12 = (uint32)value_10 & ~((int)value_10 >> 31);
                value_13 = 0;
                value_22 = value_12;
                value_23 = value_9;
                while (1) {
                    if (value_13 == value_22)
                        goto LABEL_26;
                    value_14 = value_9 + 48 * value_13;
                    value_19 = AT(uint64, value_14, 8);
                    value_15 = *(uint8 *)value_14;
                    if (*(uint8 *)value_14 == 4) {
                        value_20 = AT(uint64, value_14, 40);
                    } else {
                        value_20 = 0;
                        if (value_15 != 3) {
                            value_16 = AT(uint64, value_14, 40);
                            goto LABEL_18;
                        }
                    }
                    value_16 = 0;
                LABEL_18:
                    value_17 = 0;
                    value_21 = value_16;
                    while (value_17 != 3) {
                        value_18 = *(&value_19 + value_17);
                        if (value_18) {
                            if (!(uint32)is_range_in_segment(value_18, 1, 0, 1))
                                value_7 |= 512 << value_17;
                        }
                        ++value_17;
                    }
                    value_9 = value_23;
                    ++value_13;
                }
            }
            value_7 |= 0x100u;
        }
    LABEL_26:
        result = value_24 + 1;
    }
    if (value_7)
        return flag_integrity_failure(2u, value_7);
    return result;
}

// Checks an address range lies in a segment with the right protection.
int64 is_range_in_segment(uint64 arg_1, int64 arg_2, int arg_3, int arg_4) {
    int64 result;
    bool value_1;
    uint64 value_2, i;
    uint64 *pointer_1;
    char *text_1;
    char *text_2;

    result = 0;
    value_1 = __CFADD__(arg_1, arg_2);
    value_2 = arg_1 + arg_2;
    if (!value_1) {
        pointer_1 = &integrity_data_2cd308;
        result = 0;
        for (i = 0; i < (uint32)integrity_check_count && i <= 7; ++i) {
            text_1 = (char *)memset + pointer_1[2];
            text_2 = &text_1[pointer_1[4]];
            if (*(uint32 *)pointer_1 == 1 && (arg_3 & ~*((uint32 *)pointer_1 + 1)) == 0 && (arg_4 & *((uint32 *)pointer_1 + 1)) == 0 &&
                arg_1 >= (uint64)text_1 && value_2 <= (uint64)text_2 && text_2 >= text_1) {
                return 1;
            }
            pointer_1 += 6;
        }
    }
    return result;
}

// ============================================================================
//  Hashing And Decoding
// ============================================================================

// Sets up a new SHA-256 state.
void sha256_init(int64 arg_1) {
    *(uint64 *)arg_1 = 0;
    AT(uint32, arg_1, 104) = 0;
    AT(Vec256, arg_1, 8) = integrity_block_244da0;
}

// Adds bytes to a SHA-256 hash, block by block.
void sha256_update(int64 arg_1, int64 arg_2, uint64 arg_3) {
    uint64 value_1, value_3;
    int64 value_2, i, j, value_5;
    int value_4;
    Vec128 vector_1;
    Vec256 vector_2, vector_3, vector_4;
    int128 wide_1;
    int32 value_6;
    uint32 buffer_1[92];

    *(uint64 *)arg_1 += arg_3;
    value_1 = arg_3;
    while (value_1) {
        value_2 = AT(uint32, arg_1, 104);
        value_3 = (uint32)(64 - value_2);
        if (value_1 < value_3)
            value_3 = value_1;
        memcpy((uint128 *)(arg_1 + 40 + value_2), (char *)arg_2, value_3);
        arg_2 += value_3;
        value_1 -= value_3;
        value_4 = value_3 + AT(uint32, arg_1, 104);
        AT(uint32, arg_1, 104) = value_4;
        if (value_4 == 64) {
            for (i = 0; i != 16; ++i)
                buffer_1[i + 16] = swap_bytes32(*(uint32 *)(arg_1 + 4 * i + 40));
            for (j = 16; j != 64; ++j)
                buffer_1[j + 16] = (__ROR4__(buffer_1[j + 14], 17) ^ __ROR4__(buffer_1[j + 14], 19) ^ (buffer_1[j + 14] >> 10)) +
                                   buffer_1[j + 9] + buffer_1[j] +
                                   (__ROR4__(buffer_1[j + 1], 7) ^ __ROR4__(buffer_1[j + 1], 18) ^ (buffer_1[j + 1] >> 3));
            value_5 = 0;
            vector_2 = AT(Vec256, arg_1, 8);
            vector_1 = *(Vec128 *)vector_2.m256i_i8;
            while (value_5 != 64) {
                wide_1 = *(uint128 *)&vector_2.m256i_u64[2];
                value_6 = buffer_1[value_5 + 16] + *(uint32 *)((char *)&integrity_data_266440 + value_5 * 4) +
                          (__ROR4__(wide_1, 6) ^ __ROR4__(wide_1, 11) ^ __ROR4__(wide_1, 25)) +
                          (wide_1 & DWORD1(wide_1) | DWORD2(wide_1) & ~(uint32)wide_1) + HIGH32(wide_1);
                ++value_5;
                *(uint128 *)vector_3.m256i_i8 =
                    (__ROR4__(vector_1.m128i_i32[0], 2) ^ __ROR4__(vector_1.m128i_i32[0], 13) ^ __ROR4__(vector_1.m128i_i32[0], 22)) +
                    (vector_1.m128i_i32[0] & (vector_1.m128i_i32[2] ^ vector_1.m128i_i32[1]) ^
                     (uint32)(vector_1.m128i_i32[2] & vector_1.m128i_i32[1]));
                vector_4.m256i_i32[0] = value_6;
                vector_4.m256i_i32[1] = value_6;
                vector_4.m256i_i32[2] = value_6;
                vector_4.m256i_i32[3] = value_6;
                vector_4.m256i_i32[4] = value_6;
                vector_4.m256i_i32[5] = value_6;
                vector_4.m256i_i32[6] = value_6;
                vector_4.m256i_i32[7] = value_6;
                *(Vec128 *)&vector_3.m256i_u64[2] = v_pshufd(vector_1, 255);
                vector_2 = v256_pblendd(v256_pshufd(vector_2, 144), v256_paddd(vector_4, vector_3), 17);
                vector_1 = *(Vec128 *)vector_2.m256i_i8;
            }
            AT(Vec256, arg_1, 8) = v256_paddd(vector_2, AT(Vec256, arg_1, 8));
            AT(uint32, arg_1, 104) = 0;
        }
    }
}

// Pads the SHA-256 hash and writes the digest.
int64 sha256_final(int64 *pointer_1, int64 arg_1) {
    int64 value_1, value_3, result;
    uint64 value_2, value_4;
    uint8 *pointer_2;
    uint8 buffer_1[8];
    uint8 buffer_2[41];

    value_1 = *pointer_1;
    buffer_2[0] = 0x80;
    sha256_update(pointer_1, buffer_2, 1u);
    buffer_2[0] = 0;
    while (*((uint32 *)pointer_1 + 26) != 56)
        sha256_update(pointer_1, buffer_2, 1u);
    value_2 = 8 * value_1;
    value_3 = 56;
    pointer_2 = buffer_1;
    while (value_3 != -8) {
        value_4 = value_2 >> value_3;
        value_3 -= 8;
        *pointer_2++ = value_4;
    }
    sha256_update(pointer_1, buffer_1, 8u);
    for (result = 0; result != 8; ++result) {
        *(uint8 *)(arg_1 + 4 * result) = *((uint8 *)pointer_1 + 4 * result + 11);
        *(uint8 *)(arg_1 + 4 * result + 1) = *((uint8 *)pointer_1 + 4 * result + 10);
        *(uint8 *)(arg_1 + 4 * result + 2) = *((uint8 *)pointer_1 + 4 * result + 9);
        *(uint8 *)(arg_1 + 4 * result + 3) = *((uint8 *)pointer_1 + 4 * result + 8);
    }
    return result;
}

// Returns a part of the decrypted text block, or empty when it is wrong.
char *get_protected_string(uint32 arg_1) {
    char *value_1;

    if (protected_block_state != 1)
        return (char *)&data_265828;
    if ((uint32)hash_protected_block(&protected_string_block) == -2024366731)
        return (char *)&protected_string_block + arg_1;
    decrypt_protected_block();
    value_1 = (char *)&protected_string_block + arg_1;
    if (protected_block_state != 1)
        return (char *)&data_265828;
    return value_1;
}

// Computes the FNV hash of the 112-byte text block.
int64 hash_protected_block(int64 arg_1) {
    int64 result, i;
    int value_1;

    result = 2166136261LL;
    for (i = 0; i != 112; ++i) {
        value_1 = AT(uint8, arg_1, i);
        result = 16777619 * (value_1 ^ (uint32)result);
    }
    return result;
}

// Decrypts the built-in text block and verifies its hash.
int64 decrypt_protected_block(void) {
    int64 i, j, k, m, ii, value_3, jj, result;
    uint32 value_1;
    int hash_protected_block_2;
    uint64 n;
    char value_2, value_4;
    char *text_1;
    uint8 buffer_1[32];
    uint8 buffer_2[112];
    uint8 buffer_3[36];

    for (i = 0; i != 112; ++i)
        buffer_2[i] = ((uint8 *)&sealed_image_range)[i + 8];
    for (j = 0; j != 112; ++j) {
        if ((j & 0x1F) == 0) {
            for (k = 0; k != 32; ++k)
                buffer_3[k] = protected_block_key[k];
            text_1 = &value_4;
            for (m = 0; m != 32; m += 8) {
                *(text_1 - 4) = (uint32)j >> 5 >> m;
                value_1 = 0x4C5A4B31u >> m;
                *text_1++ = value_1;
            }
            compute_keyed_digest(buffer_3, 40, buffer_1);
        }
        buffer_2[j] ^= buffer_1[j & 0x1F];
    }
    hash_protected_block_2 = hash_protected_block(buffer_2);
    if (hash_protected_block_2 != -2024366731) {
        for (n = 0; n != 112; ++n) {
            if (n >= 0x29)
                value_2 = buffer_2[n] % 0x5Eu + 33;
            else
                value_2 = 0;
            buffer_2[n] = value_2;
        }
        for (ii = 0; ii != 6; ++ii) {
            value_3 = (uint8)a3gpzI[ii];
            buffer_2[value_3] = 0;
        }
        flag_integrity_failure(5u, 0);
    }
    for (jj = 0; jj != 112; ++jj)
        protected_string_block[jj] = buffer_2[jj];
    result = (uint32)(hash_protected_block_2 != -2024366731) + 1;
    protected_block_state = (hash_protected_block_2 != -2024366731) + 1;
    ++game_native_call_count;
    return result;
}

// Computes a digest of a short input with a fixed initial state.
int64 compute_keyed_digest(int64 arg_1, int64 arg_2, int64 arg_3) {
    int64 value_1;
    Vec256 vector_1;
    int value_2;

    value_1 = 0;
    value_2 = 0;
    vector_1 = integrity_block_244da0;
    sha256_update(&value_1, arg_1, arg_2);
    return sha256_final(&value_1, arg_3);
}

// Decodes a float from two rotated and XORed words.
float decode_obfuscated_float(int64 arg_1, uint32 arg_2, uint32 arg_3, char arg_4, char arg_5) {
    int value_1;
    float result;

    value_1 = __ROR4__(AT(uint32, arg_1, arg_3), arg_4);
    LOW32(result) = ~__ROR4__(__ROL4__(value_1 ^ AT(uint32, arg_1, arg_2), arg_5 + (value_1 & 0xF)), 16);
    return result;
}

// ============================================================================
//  Game State Checks
// ============================================================================

// Probably: checks a game object's state field equals 4.
int64 is_game_state_four(void) {
    uint32 value_1;
    int64 game_global_pointer;

    value_1 = 0;
    if ((*(uint64 *)GAME_B3A9500)) {
        game_global_pointer = read_game_global_pointer(GAME_B3AB5C0);
        if (game_global_pointer)
            return AT(uint32, game_global_pointer, 16) == 4;
    }
    return value_1;
}

// Probably: returns true when flags show the game is paused or unavailable.
int64 is_game_busy_or_paused(uint64 *pointer_1) {
    int64 result;

    result = 1;
    if (*pointer_1 && !integrity_block_frame && !game_blocking_state_flags && !AT(uint8, game_world_state, 10402) && !int_2f1784)
        return int_2f1788 != 0;
    return result;
}

// Checks two game pointers point to the menu's functions.
int64 are_display_hooks_installed(void) {
    int64 result;

    result = 0;
    if ((int64 (*)(int64))(*(uint64 *)GAME_A7D8398) == hook_forced_values_reset)
        return (*(uint64 *)GAME_A7D8428) == (uint64)hook_forced_values_update;
    return result;
}

// Probably: checks two stored settings against the wanted value.
int64 is_display_setting_stale(int64 arg_1, int64 arg_2) {
    int byte;
    int64 result;

    byte = read_byte_or_int_field(arg_1 + 2056, (uint16 *)arg_2);
    result = 0;
    if (byte == AT(uint32, arg_2, 4))
        return (uint32)read_byte_or_int_field(arg_1 + 7144, (uint16 *)arg_2) != byte;
    return result;
}

// Returns a loader capability bit when the option is on and offline.
int64 is_display_feature_allowed(int arg_1) {
    int64 result;

    result = 0;
    if (arg_1) {
        if (!integrity_block_frame)
            return ((*(uint64 *)0x9200000834) >> 7) & 1;
    }
    return result;
}
