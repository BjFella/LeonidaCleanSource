// ============================================================================
//  Http
//  Downloads over HTTP and HTTPS with redirects and certificate checks.
//
//  In this file:
//    Setting Up                                   2
//    Downloading                                  3
//    Certificates                                 2
//    Headers And Redirects                        2
//    Built Again For Game 1.003.001               8
// ============================================================================

#include "functions.h"

// ============================================================================
//  Setting Up
// ============================================================================

// Loads the network, SSL and HTTP modules and resolves their functions.
#ifdef TO_READ // Not accepted by the compiler yet; the ELF has it from exact/loader/http.s.
int64 init_web_libraries(void) {
    bool value_1, value_2;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_9, vector_10;
    Vec128 vector_6, vector_7, vector_8, vector_11, vector_12, vector_13;
    int value_3, value_4, value_5, value_6, current_net_memory_pool_id, value_9, value_10, value_14, value_15, value_18, value_19, value_23,
        value_24, value_25;
    int value_26, value_27, value_28, value_29, current_http_context_id, value_31, value_33, value_36;
    float amount_1;
    int64 value_11, dlopen_5, value_20, value_32;
    uint64 value_12, dlopen_9;
    uint32 value_13, value_16, value_17, value_21, value_22, value_34, value_35;
    Vec256 vector_14, vector_15;
    void *dlopen_2;
    void *dlopen_3;
    void *dlopen_4;
    char *text;
    char *text_2;
    int64 (*value_7)(uint64, Vec256 *, double);
    void (*value_8)(uint64, Vec256 *);
    char *text_1;
    uint64 **current_certificate_context;
    uint64 *pointer_1;
    char *text_3;
    char *text_4;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text_8;
    char *text_9;
    void *dlopen_6;
    char *text_10;
    char *text_11;
    void *pointer_2;
    char *text_12;
    char *text_13;
    int64 (*value_30)(uint64, int64);
    char s[96];
    void *dlopen_7;
    void *dlopen_8;

    pthread_mutex_lock(&header_picture_lock);
    if (is_web_library_ready < 0) {
        pthread_mutex_lock(&mutex);
        dlopen_2 = dlopen("libSceNet.sprx", 1);
        pthread_mutex_unlock(&mutex);
        pthread_mutex_lock(&mutex);
        dlopen_3 = dlopen("libSceSsl.sprx", 1);
        pthread_mutex_unlock(&mutex);
        pthread_mutex_lock(&mutex);
        dlopen_4 = dlopen("libSceHttp.sprx", 1);
        pthread_mutex_unlock(&mutex);
        value_1 = dlopen_2 == 0;
        dlopen_9 = (uint64)dlopen_2;
        dlopen_8 = dlopen_3;
        text = "MISSING";
        value_2 = dlopen_2 != 0;
        text_2 = "MISSING";
        if (!value_1)
            text = "ok";
        if (dlopen_3)
            text_2 = "ok";
        log_printf("web: libSceNet %s, libSceSsl %s, libSceHttp %s", text, text_2);
        if (value_2 && dlopen_3 != 0 && dlopen_4 != 0) {
            http_setup_functions = (int64 (*)(void))dlsym((void *)dlopen_9, "sceNetInit");
            *(&http_setup_functions + 1) = (int64 (*)(void))dlsym((void *)dlopen_9, "sceNetPoolCreate");
            *(&http_setup_functions + 2) = (int64 (*)(void))dlsym(dlopen_8, "sceSslInit");
            *(&http_setup_functions + 3) = (int64 (*)(void))dlsym(dlopen_4, "sceHttpInit");
            http_request_functions = (int64 (*)(uint64, uint64, uint64, uint64))dlsym(dlopen_4, "sceHttpCreateTemplate");
            *(&http_request_functions + 1) = (int64 (*)(uint64, uint64, uint64, uint64))dlsym(dlopen_4, "sceHttpCreateConnectionWithURL");
            http_create_request = (int64)dlsym(dlopen_4, "sceHttpCreateRequestWithURL");
            http_option_function_a = (int64)dlsym(dlopen_4, "sceHttpAddRequestHeader");
            http_delete_request = (int64)dlsym(dlopen_4, "sceHttpSetAutoRedirect");
            http_option_function_b = (int64)dlsym(dlopen_4, "sceHttpSetResolveTimeOut");
            http_option_function_c = (int64)dlsym(dlopen_4, "sceHttpSetConnectTimeOut");
            http_option_function_d = (int64)dlsym(dlopen_4, "sceHttpSetSendTimeOut");
            http_option_function_e = (int64)dlsym(dlopen_4, "sceHttpSetRecvTimeOut");
            http_option_function_f = (int64)dlsym(dlopen_4, "sceHttpSetInflateGZIPEnabled");
            http_option_function_g = (int64)dlsym(dlopen_4, "sceHttpSetAcceptEncodingGZIPEnabled");
            http_option_function_h = (int64 (*)(uint64, uint64))dlsym(dlopen_4, "sceHttpSetCookieEnabled");
            http_option_function_i = (int64 (*)(uint64, uint64, uint64))dlsym(dlopen_4, "sceHttpsSetSslCallback");
            http_send_request = (int64)dlsym(dlopen_4, "sceHttpSendRequest");
            http_get_status_code = (int64)dlsym(dlopen_4, "sceHttpGetStatusCode");
            *(uint64 *)ymmword_401A638.m256_f32 = dlsym(dlopen_4, "sceHttpGetAllResponseHeaders");
            *(uint64 *)&ymmword_401A638.m256_f32[2] = dlsym(dlopen_4, "sceHttpReadData");
            *(uint64 *)&ymmword_401A638.m256_f32[4] = dlsym(dlopen_4, "sceHttpAbortRequest");
            *(uint64 *)&ymmword_401A638.m256_f32[6] = dlsym(dlopen_4, "sceHttpDeleteRequest");
            http_delete_connection = (int64)dlsym(dlopen_4, "sceHttpDeleteConnection");
            http_delete_template = (int64 (*)(uint64))dlsym(dlopen_4, "sceHttpTerm");
            http_certificate_hook = (int64)dlsym(dlopen_4, "sceHttpsGetSslError");
            *(uint128 *)vector_1.m256i_i8 = *(uint128 *)&http_request_functions;
            *(Vec128 *)&vector_1.m256i_u64[2] = v_punpcklqdq((Vec128)(uint64)http_create_request, (Vec128)(uint64)http_send_request);
            *(uint128 *)vector_2.m256i_i8 = 0u;
            vector_2.m256i_i64[2] = 0;
            vector_2.m256i_i64[3] = 0;
            vector_3 = v256_pcmpeqq(vector_2, *(Vec256 *)&http_setup_functions);
            vector_4 = v256_packssdw(vector_3, v256_pcmpeqq(vector_1, vector_2));
            vector_5 = v256_pcmpeqd(vector_3, vector_3);
            vector_6.m128i_i64[0] = vector_4.m256i_i64[0] ^ vector_5.m256i_i64[0];
            vector_6.m128i_i64[1] = vector_4.m256i_i64[1] ^ vector_5.m256i_i64[1];
            vector_7.m128i_i64[0] = vector_4.m256i_i64[2] ^ vector_5.m256i_i64[2];
            vector_7.m128i_i64[1] = vector_4.m256i_i64[3] ^ vector_5.m256i_i64[3];
            vector_8 = v_packssdw(vector_6, vector_7);
            *(Vec128 *)vector_9.m256i_i8 =
                v_punpcklqdq((Vec128)(uint64)http_get_status_code, (Vec128) * (uint64 *)&ymmword_401A638.m256_f32[2]);
            *(uint128 *)&vector_9.m256i_u64[2] = (uint128)v256_permq((Vec256)http_response_functions, 236);
            vector_10 = v256_pcmpeqq(vector_9, vector_2);
            vector_11.m128i_i64[0] = vector_10.m256i_i64[0] ^ vector_5.m256i_i64[0];
            vector_11.m128i_i64[1] = vector_10.m256i_i64[1] ^ vector_5.m256i_i64[1];
            vector_12.m128i_i64[0] = vector_10.m256i_i64[2] ^ vector_5.m256i_i64[2];
            vector_12.m128i_i64[1] = vector_10.m256i_i64[3] ^ vector_5.m256i_i64[3];
            vector_13 =
                v_psllw(v_punpcklqdq((Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_8, 232)) &
                                              *(uint128 *)&PUT_DOWN(v_pshufb(v_packssdw(vector_11, vector_12), (Vec128)block_ab88b0))),
                                     v_pshufd(vector_8, 237)),
                        15);
            if (((http_delete_connection != 0) & ((uint8)mm_movemask_epi8(v_packsswb(vector_13, vector_13)) == 0xFF)) == 1 &&
                http_delete_request) {
                value_3 = http_setup_functions();
                value_4 = ((int64 (*)(char *, int64, uint64)) * (&http_setup_functions + 1))("leonida_web", 0x10000, 0);
                value_5 = -1;
                value_6 = -1;
                if (value_4 < 0 || (value_6 = ((int64 (*)(int64)) * (&http_setup_functions + 2))(0x400000), value_6 < 0) &&
                                       (value_6 = ((int64 (*)(int64)) * (&http_setup_functions + 2))(0x100000), value_6 < 0)) {
                    net_memory_pool_id = -1;
                    current_net_memory_pool_id = -1;
                    goto LABEL_70;
                }
                value_35 = value_6;
                current_net_memory_pool_id =
                    ((int64 (*)(uint64, uint64, int64)) * (&http_setup_functions + 3))((uint32)value_4, (uint32)value_6, 0x400000);
                net_memory_pool_id = current_net_memory_pool_id;
                if (current_net_memory_pool_id < 0) {
                    current_net_memory_pool_id =
                        ((int64 (*)(uint64, uint64, int64)) * (&http_setup_functions + 3))((uint32)value_4, value_35, 0x100000);
                    net_memory_pool_id = current_net_memory_pool_id;
                    if (current_net_memory_pool_id < 0) {
                    LABEL_69:
                        value_6 = value_35;
                    LABEL_70:
                        value_29 = value_6;
                        http_context_id = value_5;
                        log_printf("web: sceNetInit 0x%x, pool 0x%x, ssl 0x%x, http 0x%x, template 0x%x", value_3, value_4, value_6,
                                   current_net_memory_pool_id, value_5);
                        current_http_context_id = http_context_id;
                        if (http_context_id < 0) {
                            if (value_4 >= 0) {
                                value_4 = value_29;
                                if (value_29 >= 0) {
                                    if (net_memory_pool_id < 0)
                                        current_http_context_id = net_memory_pool_id;
                                    value_4 = current_http_context_id;
                                }
                            }
                            http_version_setting = value_4;
                            value_10 = 0;
                        } else {
                            if (http_option_function_h)
                                http_option_function_h((uint32)http_context_id, 1);
                            value_30 = (int64 (*)(uint64, int64))dlsym(dlopen_4, "sceHttpSetResponseHeaderMaxSize");
                            if (value_30)
                                value_31 = value_30((uint32)http_context_id, 0x10000);
                            else
                                value_31 = -1;
                            log_printf("web: response header limit 64 KB: 0x%x", value_31);
                            has_certificate_thread_key = pthread_key_create(&key, 0) == 0;
                            pthread_mutex_init(&certificate_lock, 0);
                            value_10 = 1;
                            if (http_option_function_i)
                                http_option_function_i((uint32)http_context_id, record_certificate_status, 0);
                        }
                        goto LABEL_84;
                    }
                }
                LOW32(dlopen_9) = current_net_memory_pool_id;
                value_34 = value_4;
                value_7 = (int64 (*)(uint64, Vec256 *, double))dlsym(dlopen_4, "sceHttpsGetCaList");
                value_8 = (void (*)(uint64, Vec256 *))dlsym(dlopen_4, "sceHttpsFreeCaList");
                dlopen_8 = dlsym(dlopen_4, "sceHttpsLoadCert");
                value_32 = 0;
                dlopen_7 = dlopen_4;
                memset(&vector_14, 0, sizeof(vector_14));
                memset(&vector_15, 0, sizeof(vector_15));
                if (value_7) {
                    value_9 = value_7((uint32)dlopen_9, &vector_14, 0.0);
                    amount_1 = vector_14.m256_f32[2];
                } else {
                    value_9 = -1;
                    amount_1 = 0.0;
                }
                value_36 = value_3;
                log_printf("web: the system CA list: 0x%x, %d (0x80020002 = not found: a jailbroken process has none)", value_9,
                           value_9 != 0 ? -1 : LOW32(amount_1));
                if (value_9 == 0 && value_8 != 0)
                    value_8((uint32)dlopen_9, &vector_14);
                text_1 = aWebHTrustRoots;
                current_certificate_context = (uint64 **)&certificate_context;
                pointer_1 = http_data_4075620;
                value_11 = 0;
                while (1) {
                    text_3 = strstr(text_1, "-----BEGIN CERTIFICATE-----");
                    if (!text_3)
                        break;
                    value_12 = (uint64)text_3;
                    text_4 = strstr(text_3, "-----END CERTIFICATE-----");
                    if (!text_4)
                        break;
                    text_5 = text_4;
                    text_6 = text_4 + 25;
                    text_1 = text_4 + 26;
                    value_1 = text_5[25] == 10;
                    *pointer_1 = value_12;
                    *current_certificate_context = pointer_1;
                    if (!value_1)
                        text_1 = text_6;
                    ++value_11;
                    ++current_certificate_context;
                    pointer_1[1] = (uint64)&text_1[-value_12];
                    pointer_1 += 2;
                    if (value_11 == 256) {
                        LOW32(value_11) = 256;
                        break;
                    }
                }
                dlopen_5 = (uint32)dlopen_9;
                if (dlopen_8 != 0 && (int)value_11 >= 4) {
                    value_13 = value_11;
                    while (1) {
                        value_14 =
                            ((int64 (*)(int64, uint64, void *, uint64, uint64))dlopen_8)(dlopen_5, value_13, &certificate_context, 0, 0);
                        value_15 = value_14;
                        if (value_14 >= 0)
                            break;
                        value_16 = 0;
                        log_printf("web: sceHttpsLoadCert of %d roots: 0x%x", value_13, value_14);
                        dlopen_5 = (uint32)dlopen_9;
                        value_17 = value_13 >> 1;
                        if (value_13 >= 0x21)
                            value_17 = 32;
                        value_13 = value_17;
                        if (value_17 <= 3)
                            goto LABEL_38;
                    }
                    value_16 = value_13;
                } else {
                    value_16 = 0;
                    value_15 = -1;
                }
            LABEL_38:
                text_7 = ", MISSING";
                if (dlopen_8)
                    text_7 = &byte_a816a4;
                if ((uint32)value_11 < 0xD) {
                    dlopen_4 = dlopen_7;
                    value_3 = value_36;
                    text_11 = "-";
                } else {
                    dlopen_4 = dlopen_7;
                    value_3 = value_36;
                    text_8 = (char *)((JOIN128(http_long_40756e0, aWebHTrustRoots) - (uint64)http_long_40756e0) >> 64);
                    value_18 = 0;
                    do {
                        text_9 = text_8;
                        value_19 = value_18;
                        if (text_8 <= aWebHTrustRoots)
                            break;
                        --text_8;
                        --value_18;
                    } while (*(text_9 - 1) != 10);
                    if (*text_9 == 35) {
                        dlopen_6 = dlopen_7;
                        text_10 = text_7;
                        snprintf(s, 0x60u, "%.*s", -(value_19 + (text_9[1] == 32) + 1), &text_9[(text_9[1] == 32) + 1]);
                        text_7 = text_10;
                        dlopen_4 = dlopen_6;
                        value_3 = value_36;
                        text_11 = s;
                    } else {
                        text_11 = s;
                        strcpy(s, "?");
                    }
                }
                log_printf("web: trust roots: %d of %d loaded (sceHttpsLoadCert 0x%x%s); #12 = %s", value_16, value_11, value_15, text_7,
                           text_11);
                LOW32(value_20) = -1;
                if (dlopen_8) {
                    value_4 = value_34;
                    if (http_delete_template) {
                        value_21 = ((int64 (*)(uint64, uint64, int64)) * (&http_setup_functions + 3))(value_34, value_35, 0x40000);
                        value_20 = value_21;
                        value_33 = 0;
                        if ((value_21 & 0x80000000) == 0 && (uint32)value_11 != 0) {
                            pointer_2 = 0;
                            value_33 = 0;
                            dlopen_9 = (uint32)value_11;
                            do {
                                value_22 = value_20;
                                value_23 = ((int64 (*)(int64, int64, char *, uint64, uint64))dlopen_8)(
                                    value_20, 1, (char *)&certificate_context + 8 * (uint64)pointer_2, 0, 0);
                                if (value_23 < 0) {
                                    ++value_33;
                                    value_24 = value_23;
                                    text_12 = (char *)((JOIN128(http_data_4075620[2 * (uint64)pointer_2], aWebHTrustRoots) -
                                                        http_data_4075620[2 * (uint64)pointer_2]) >>
                                                       64);
                                    value_25 = 0;
                                    do {
                                        text_13 = text_12;
                                        value_26 = value_25;
                                        if (text_12 <= aWebHTrustRoots)
                                            break;
                                        --text_12;
                                        --value_25;
                                    } while (*(text_13 - 1) != 10);
                                    if (*text_13 == 35)
                                        snprintf(s, 0x60u, "%.*s", -(value_26 + (text_13[1] == 32) + 1), &text_13[(text_13[1] == 32) + 1]);
                                    else
                                        strcpy(s, "?");
                                    log_printf("web: root #%d %s: REFUSED alone 0x%x", (uint32)pointer_2, s, value_24);
                                }
                                pointer_2 = (char *)pointer_2 + 1;
                                value_20 = value_22;
                            } while (pointer_2 != (void *)dlopen_9);
                        }
                        if ((int)value_20 >= 0) {
                            value_27 = http_delete_template(value_20);
                            log_printf("web: roots tested one by one: %d of %d refused (context 0x%x, sceHttpTerm 0x%x)", value_33,
                                       value_11, value_20, value_27);
                            value_4 = value_34;
                            value_3 = value_36;
                            dlopen_4 = dlopen_7;
                            goto LABEL_66;
                        }
                        value_4 = value_34;
                        value_3 = value_36;
                        dlopen_4 = dlopen_7;
                    }
                } else {
                    value_4 = value_34;
                }
                log_printf("web: roots not tested one by one (context 0x%x)", value_20);
            LABEL_66:
                current_net_memory_pool_id = net_memory_pool_id;
                if (net_memory_pool_id < 0) {
                    value_5 = -1;
                } else {
                    value_28 = http_request_functions((uint32)net_memory_pool_id,
                                                      "Mozilla/5.0 (Linux; Android 15; Pixel 9) AppleWebKit/537.36 (KHTML, like Gecko) "
                                                      "Chrome/140.0.0.0 Mobile Safari/537.36",
                                                      2, 1);
                    current_net_memory_pool_id = net_memory_pool_id;
                    value_5 = value_28;
                }
                goto LABEL_69;
            }
            log_line("web: a needed libSceHttp function is missing");
            http_version_setting = 2;
            value_10 = 0;
        } else {
            http_version_setting = 1;
            value_10 = 0;
        }
    LABEL_84:
        is_web_library_ready = value_10;
    }
    pthread_mutex_unlock(&header_picture_lock);
    return (uint32)is_web_library_ready;
}
#endif

// Resolves a host name with the console's network resolver.
int64 resolve_host_address(int64 arg_1, int64 arg_2) {
    uint64 value_1;
    int value_2, value_3, value_5, value_6;
    uint32 value_4;

    value_1 = (uint64)&byte_a816a4;
    value_2 = sceNetPoolCreate(&byte_a816a4, 0x4000, 0);
    value_3 = value_2;
    if (value_2 < 0) {
        value_6 = -1;
        goto LABEL_7;
    }
    value_1 = (uint64)&byte_a816a4;
    value_4 = 0;
    value_5 = sceNetResolverCreate(&byte_a816a4, (uint32)value_2, 0);
    value_6 = value_5;
    if (value_5 < 0 || (value_1 = (uint32)value_5, (int)sceNetResolverStartNtoa((uint32)value_5, arg_1, arg_2, 0, 0, 0) < 0)) {
    LABEL_7:
        value_4 = *(uint32 *)sceNetErrnoLoc(value_1);
        if (value_6 < 0)
            goto LABEL_11;
        goto LABEL_8;
    }
    if (value_6 < 0)
        goto LABEL_11;
LABEL_8:
    if ((int)sceNetResolverDestroy((uint32)value_6) < 0 && !value_4)
        value_4 = *(uint32 *)sceNetErrnoLoc((uint32)value_6);
LABEL_11:
    if (value_3 >= 0 && (uint32)sceNetPoolDestroy((uint32)value_3) && !value_4)
        return *(uint32 *)sceNetErrnoLoc((uint32)value_3);
    return value_4;
}

// ============================================================================
//  Downloading
// ============================================================================

// Downloads one URL with redirects, headers and certificate checks.
int64 http_fetch_url(const char *text_1, int64 arg_1, uint32 arg_2, uint32 *pointer_1, uint32 *pointer_2, uint8 *pointer_3, uint64 arg_3,
                     char *text_2, uint32 *pointer_4, uint32 *pointer_5, void **pointer_6, int arg_4) {
    int value_1, value_3, sys_getaddrinfo_2, value_9, value_14, value_15, value_16, value_17, value_19;
    uint64 value_2, value_13, value_20, value_22;
    uint8 value_4;
    int64 value_5, value_12, value_18, value_21, result;
    char value_6;
    bool value_7;
    uint32 value_8, value_10, value_11;
    int128 wide_1;
    char *text_3;
    uint8 *pointer_7;
    char *text_4;
    char *p_s;
    void **p_ptr;
    void *pointer_8;
    int128 wide_2; // rax OVERLAPPED
    uint64 value_23;
    char *text_5;
    char *text_6;
    int value_24;
    char *text_7;
    int current_http_certificate_error;
    uint32 value_25;
    uint32 value_26;
    Vec256 *pointer_9;
    int64 value_27;
    int value_28;
    int value_29;
    char buffer_1[2048];
    char buffer_2[3072];
    char s;
    uint8 buffer_3[1023];
    Vec256 vector_1;
    int128 wide_3;
    char buffer_4[264];
    char *text_8;
    int128 wide_4;
    uint8 *pointer_10;
    int64 value_30;
    uint32 *pointer_11;
    uint32 *pointer_12;
    int value_31;
    uint64 value_32;
    int value_33;
    int value_34;
    void *ptr_;
    uint32 value_35;
    uint32 buffer_5[11];

    // Never set in the original either: leftovers of the registers.
    value_18 = 0;
    value_21 = 0;
    value_35 = arg_2;
    value_30 = arg_1;
    snprintf(&s, 0x400u, "%s", text_1);
    snprintf(text_2, 0x400u, "%s", text_1);
    *pointer_1 = 0;
    text_3 = "image/jpeg,image/png;q=0.9,*/*;q=0.1";
    pointer_11 = pointer_1;
    pointer_10 = pointer_3;
    pointer_7 = buffer_3;
    pointer_12 = pointer_2;
    *pointer_4 = 0;
    *pointer_2 = 0;
    *pointer_5 = 0;
    *pointer_3 = 0;
    if (!arg_4)
        text_3 = "text/html,application/xhtml+xml,text/plain;q=0.9,image/jpeg,image/png;q=0.8,*/*;q=0.5";
    value_1 = 0;
    text_8 = text_3;
LABEL_4:
    if (is_web_fetch_cancelled)
        return 4294967196LL;
    value_34 = value_1;
    text_4 = strstr(&s, "://");
    p_s = text_4 + 3;
    if (!text_4)
        p_s = &s;
    value_2 = strcspn(p_s, "/?#:");
    if (value_2 >= 0xFF)
        LOW32(value_2) = 255;
    value_3 = 0;
    snprintf(buffer_4, 0x100u, "%.*s", (uint32)value_2, p_s);
    if (!arg_4) {
        ptr_ = 0;
        wide_3 = 0u;
        memset(&vector_1, 0, sizeof(vector_1));
        *(uint64 *)&vector_1.m256_f32[1] = 0x100000002LL;
        sys_getaddrinfo_2 = sys_getaddrinfo(buffer_4, 0, &vector_1, &ptr_);
        if (ptr_)
            sys_freeaddrinfo(ptr_);
        LOW8(value_3) = sys_getaddrinfo_2 != 0;
        if (sys_getaddrinfo_2)
            log_printf("web: %s: host not found (%d)", buffer_4, sys_getaddrinfo_2);
    }
    value_4 = s;
    value_31 = value_3;
    value_5 = 0;
    if (s) {
        do {
            if ((uint8)(value_4 - 127) < 0xA2u || memchr("\"<>\\^`{|}", value_4, 0xAu)) {
                buffer_2[value_5] = 37;
                value_6 = a0123456789abcd_1[value_4 & 0xF];
                buffer_2[value_5 + 1] = a0123456789abcd_1[value_4 >> 4];
                buffer_2[value_5 + 2] = value_6;
                value_5 += 3;
            } else {
                buffer_2[value_5++] = value_4;
            }
            value_4 = *pointer_7;
            if (!*pointer_7)
                break;
            ++pointer_7;
        } while ((uint64)(value_5 + 4) < 0xC00);
    }
    buffer_2[value_5] = 0;
    value_33 = strncasecmp(&s, "https:", 6u);
    value_7 = value_33 != 0;
    clock_gettime(4, &vector_1);
    HIGH32(web_certificate_state) = 0;
    buffer_5[0] = 0;
    wide_4 = *(uint128 *)vector_1.m256_f32;
    value_8 = (*((int64(**)(uint64, char *, int64)) & http_request_functions + 1))((uint32)http_context_id, buffer_2, 1);
    if ((value_8 & 0x80000000) != 0) {
    LABEL_68:
        *pointer_5 = value_8;
        log_printf("web: request for %s refused 0x%x", buffer_2, value_8);
        return 0xFFFFFFFFLL;
    }
    while (1) {
        value_9 = ((long (*)())http_create_request)(value_8, 0, buffer_2, 0);
        value_10 = value_9;
        if (value_9 < 0) {
            http_delete_connection(value_8);
            value_8 = value_10;
            goto LABEL_68;
        }
        http_delete_request((uint32)value_9, 0);
        clock_gettime(4, &vector_1);
        value_11 = 1000;
        value_12 = 0x431BDE82D7B634DBLL;
        if ((uint64)pointer_6 > 1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL) {
            clock_gettime(4, &vector_1);
            value_12 = 0x431BDE82D7B634DBLL;
            value_13 = (uint64)pointer_6 - *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL + -1000 * *(uint64 *)vector_1.m256_f32;
            if (value_13 >= 0x2710)
                LOW32(value_13) = 10000;
            value_11 = 1000 * value_13;
        }
        if (http_option_function_b)
            ((long (*)())http_option_function_b)(value_10, value_11, 0x431BDE82D7B634DBLL);
        if (http_option_function_c)
            ((long (*)())http_option_function_c)(value_10, value_11, value_12);
        if (http_option_function_d)
            ((long (*)())http_option_function_d)(value_10, value_11, value_12);
        if (http_option_function_e)
            ((long (*)())http_option_function_e)(value_10, value_11, value_12);
        if (http_option_function_f)
            ((long (*)())http_option_function_f)(value_10, 1, value_12);
        if (http_option_function_g)
            ((long (*)())http_option_function_g)(value_10, 1, value_12);
        if (http_option_function_a) {
            http_option_function_a(value_10, "Accept", text_8, 0);
            http_option_function_a(value_10, "Accept-Language", "en-US,en;q=0.9,pl;q=0.8", 0);
        }
        web_fetch_connection_id = value_10;
        http_certificate_error = 0;
        web_redirect_value = -1;
        if (has_certificate_thread_key)
            pthread_setspecific(key, &http_certificate_error);
        if (http_option_function_i) {
            value_14 = http_option_function_i(value_10, record_certificate_status, &http_certificate_error);
            if (is_http_certificate_rejected)
                goto LABEL_47;
        LABEL_46:
            is_http_certificate_rejected = 1;
            log_printf("web: certificate state per request: sceHttpsSetSslCallback(request) 0x%x (else per thread)", value_14);
            goto LABEL_47;
        }
        value_14 = -1;
        if (!is_http_certificate_rejected)
            goto LABEL_46;
    LABEL_47:
        p_ptr = 0;
        value_15 = http_send_request(value_10, 0, 0);
        buffer_5[0] = 0;
        if (!value_15) {
            p_ptr = (void **)buffer_5;
            value_16 = ((long (*)())http_get_status_code)(value_10, buffer_5);
            *pointer_12 = buffer_5[0];
            if (value_16)
                goto LABEL_71;
            ptr_ = 0;
            value_32 = 0;
            value_19 = ((long (*)())AS(long, http_response_functions))(value_10, &ptr_, &value_32);
            pointer_8 = ptr_;
            if (value_19 == 0 && ptr_ != 0) {
                value_20 = value_32;
            } else {
                value_20 = 0;
                value_32 = 0;
            }
            find_header_value(ptr_, value_20, "Content-Type", pointer_10, arg_3);
            if (buffer_5[0] == 304 || (uint32)(buffer_5[0] - 300) >= 0x64) {
                value_25 = value_35;
                value_26 = 0;
                while (1) {
                    pointer_9 = (Vec256 *)(value_30 + value_26);
                    value_28 = ((long (*)())AS(long, (*(&http_response_functions + 1))))(value_10, pointer_9, value_25 - value_26);
                    if (value_28 <= 0)
                        break;
                    value_26 += value_28;
                    if (!arg_4)
                        http_last_status = value_26;
                    if (is_web_fetch_cancelled)
                        break;
                    pointer_9 = &vector_1;
                    clock_gettime(4, &vector_1);
                    value_27 = 0x431BDE82D7B634DBLL;
                    if (1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL > (uint64)pointer_6)
                        break;
                    value_25 = value_35;
                    if (value_26 >= value_35)
                        goto LABEL_122;
                }
                value_25 = value_35;
            LABEL_122:
                if (value_26 >= value_25) {
                    pointer_9 = &vector_1;
                    value_29 = ((long (*)())AS(long, (*(&http_response_functions + 1))))(value_10, &vector_1, 1);
                    value_27 = (int64)pointer_4;
                    *pointer_4 = value_29 > 0;
                }
                web_fetch_connection_id = -1;
                ((long (*)())AS(long, (*(&http_response_functions + 3))))(value_10, pointer_9, value_27);
                http_delete_connection(value_8);
                result = 4294967196LL;
                if (!is_web_fetch_cancelled) {
                    if (value_28 >= 0 || value_26 != 0) {
                        if (value_28 < 0 ||
                            (clock_gettime(4, &vector_1), value_28) &&
                                1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL > (uint64)pointer_6)
                            *pointer_4 = 1;
                        *pointer_11 = value_26;
                        snprintf(text_2, 0x400u, "%s", &s);
                        return 0;
                    } else {
                        *pointer_5 = value_28;
                        clock_gettime(4, &vector_1);
                        return (1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL < (uint64)pointer_6) |
                               0xFFFFFFFC;
                    }
                }
            } else {
                find_header_value(pointer_8, value_20, "Location", &vector_1, 0x800u);
                web_fetch_connection_id = -1;
                ((long (*)())AS(long, (*(&http_response_functions + 3))))(value_10, value_20, value_21);
                http_delete_connection(value_8);
                if (!LOW8(vector_1.m256_f32[0]) || (uint32)((int64 (*)())resolve_link_url)(&s)) {
                    *pointer_5 = buffer_5[0];
                    return 4294967293LL;
                } else {
                    snprintf(&s, 0x400u, "%s", buffer_1);
                    pointer_7 = buffer_3;
                    value_1 = value_34 + 1;
                    if (value_34 != 8)
                        goto LABEL_4;
                    return 4294967290LL;
                }
            }
            return result;
        }
        value_16 = value_15;
        value_17 = 0;
        if (is_web_certificate_unchecked != 0 || value_7 || is_web_fetch_cancelled ||
            value_16 != -2137657332 && http_certificate_error != 32)
            goto LABEL_70;
        p_ptr = pointer_6;
        if (!(uint32)((int64 (*)())verify_server_certificate)(buffer_4))
            break;
        HIGH32(web_certificate_state) = 1;
        web_fetch_connection_id = -1;
        ((long (*)())AS(long, (*(&http_response_functions + 3))))(value_10, pointer_6, value_18);
        http_delete_connection(value_8);
        value_8 = (*((int64(**)(uint64, char *, int64)) & http_request_functions + 1))((uint32)http_context_id, buffer_2, 1);
        value_7 = 1;
        if ((value_8 & 0x80000000) != 0)
            goto LABEL_68;
    }
    value_17 = buffer_5[0];
LABEL_70:
    *pointer_12 = value_17;
LABEL_71:
    wide_1 = *((uint64 *)&wide_4 + 1);
    wide_2 = 0x431BDE82D7B634DBuLL;
    value_22 = (*(int128 *)((char *)&wide_2 + 8) * (uint128)0x431BDE82D7B634DBuLL) >> 64;
    LOW32(ptr_) = 0;
    LOW32(value_32) = 0;
    BYTE8(wide_2) = value_33 != 0 || http_certificate_hook == 0;
    if (!BYTE8(wide_2)) {
        p_ptr = &ptr_;
        if (!(uint32)((long (*)())http_certificate_hook)(value_10, &ptr_, &value_32)) {
            p_ptr = (void **)buffer_2;
            log_printf("web: %s: SSL error 0x%x detail 0x%x, the server sent %d certificates", buffer_2, (uint32)ptr_, value_32,
                       web_redirect_value);
        }
    }
    value_23 = value_22 >> 18;
    web_fetch_connection_id = -1;
    ((long (*)())AS(long, (*(&http_response_functions + 3))))(value_10, p_ptr, *((uint64 *)&wide_2 + 1));
    http_delete_connection(value_8);
    *pointer_5 = value_16;
    if (value_16 > -2143080353) {
        if (value_16 > -2143072160) {
            if (value_16 == -2143072159) {
                text_5 = "HTTPS handshake";
                goto LABEL_95;
            }
            if (value_16 == -2137657332) {
                text_5 = "SSL unknown CA";
                goto LABEL_95;
            }
        } else {
            if (value_16 == -2143080352) {
                text_5 = "invalid URL";
                goto LABEL_95;
            }
            if (value_16 == -2143072160) {
                text_5 = "HTTPS certificate";
                goto LABEL_95;
            }
        }
    LABEL_91:
        text_6 = "?";
        text_5 = "DNS";
        if ((value_16 & 0xFFFF0000) == 0x80950000)
            text_6 = "SSL";
        if ((value_16 & 0xFFFFF000) != 0x80436000)
            text_5 = text_6;
    } else {
        switch (value_16) {
        case -2143088541:
            text_5 = "network";
            break;
        case -2143088540:
            text_5 = "bad response";
            break;
        case -2143088536:
            text_5 = "timeout";
            break;
        case -2143088525:
            text_5 = "response headers too large";
            break;
        case -2143088523:
            text_5 = "SSL";
            break;
        case -2143088512:
            text_5 = "aborted";
            break;
        default:
            goto LABEL_91;
        }
    }
LABEL_95:
    clock_gettime(4, &vector_1);
    if (value_33) {
        value_24 = value_34;
        text_7 = "-";
    } else {
        value_24 = value_34;
        if (http_certificate_error) {
            text_7 = "NOT verified, opened anyway";
            if (!is_web_certificate_unchecked)
                text_7 = "NOT verified";
        } else {
            text_7 = "ok";
        }
    }
    log_printf("web: %s: send 0x%x (%s) after %d ms, hop %d, certificate %s 0x%x", buffer_2, value_16, text_5,
               1000 * (LOW32(vector_1.m256_f32[0]) - (uint32)wide_4) + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL - value_23, value_24,
               text_7, http_certificate_error);
    result = 4294967196LL;
    if (!is_web_fetch_cancelled) {
        if (is_web_certificate_unchecked | value_33)
            goto LABEL_104;
        current_http_certificate_error = http_certificate_error;
        if (http_certificate_error) {
        LABEL_110:
            *pointer_5 = current_http_certificate_error;
            return 4294967291LL;
        }
        if (value_16 == -2137657332 || value_16 == -2143072160) {
            current_http_certificate_error = value_16;
            goto LABEL_110;
        }
    LABEL_104:
        result = 4294967294LL;
        if (!(((value_16 & 0xFFFFF000) == -2143068160) | (uint8)value_31)) {
            clock_gettime(4, &vector_1);
            return (1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL >= (uint64)pointer_6 ||
                    value_16 == -2143088536) ^
                   0xFFFFFFFD;
        }
    }
    return result;
}

extern Vec256 ymmword_401A638;

// Downloads one HTTPS address into a buffer and describes any failure.
void *download_https_file(char *text_1, int arg_1, int *pointer_1, uint32 *pointer_2) {
    int http_request, http_request_2, value_2, value_3, value_8, value_9;
    bool value_1;
    uint32 value_4;
    int value_5;
    char value_6;
    int64 value_7, value_10, value_11;
    uint64 value_12;
    uint32 *malloc_thunk_2;
    void *malloc_thunk_3;
    uint32 *pointer_3;
    int *pointer_4;
    uint32 *pointer_5;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text;
    char *text_5;
    char *text_6;
    void *result;
    char *text_7;
    char *text_8;
    uint64 tp[1025];
    uint64 buffer_1[2];
    char *haystack;
    void *ptr_;

    haystack = text_1;
    clock_gettime(4, tp);
    value_11 = tp[0];
    value_12 = (0x431BDE82D7B634DBLL * (uint128)tp[1]) >> 64;
    malloc_thunk_2 = (uint32 *)malloc_thunk(0xA040u);
    malloc_thunk_3 = malloc_thunk((uint32)arg_1);
    pointer_3 = pointer_2;
    *pointer_1 = 0;
    *pointer_2 = 0;
    if (malloc_thunk_3 == 0 || malloc_thunk_2 == 0)
        goto LABEL_49;
    ptr_ = malloc_thunk_3;
    pointer_4 = pointer_1;
    pointer_5 = pointer_3;
    http_request = open_http_request(malloc_thunk_2, haystack, tp, pointer_3, &http_data_4429dac);
    if (http_request) {
        text_2 = haystack;
        http_request_2 = http_request;
        text_3 = strstr(haystack, "://");
        text_4 = text_3 + 3;
        value_1 = text_3 == 0;
        value_2 = http_int_4429db0;
        if (value_1)
            text_4 = text_2;
        ++http_int_4429db0;
        if (value_2 > 19)
            goto LABEL_48;
        value_3 = strcspn(text_4, "/?");
        if (is_web_library_ready) {
            value_4 = http_request_2 - 2;
            if (value_4 > 2)
                text = "network";
            else
                text = (char *)http_data_b0726c + http_data_b0726c[value_4];
        } else {
            text = "HTTP library not started";
        }
        value_9 = malloc_thunk_2[10254];
        if (value_9 <= -2143080353) {
            switch (value_9) {
            case -2143088541:
                text_6 = "network";
                break;
            case -2143088540:
                text_6 = "bad response";
                break;
            case -2143088536:
                text_6 = "timeout";
                break;
            case -2143088525:
                text_6 = "response headers too large";
                break;
            case -2143088523:
                text_6 = "SSL";
                break;
            case -2143088512:
                text_6 = "aborted";
                break;
            default:
                goto LABEL_41;
            }
            goto LABEL_45;
        }
        if (value_9 > -2143072160) {
            if (value_9 == -2143072159) {
                text_6 = "HTTPS handshake";
                goto LABEL_45;
            }
            if (value_9 == -2137657332) {
                text_6 = "SSL unknown CA";
                goto LABEL_45;
            }
        } else {
            if (value_9 == -2143080352) {
                text_6 = "invalid URL";
                goto LABEL_45;
            }
            if (value_9 == -2143072160) {
                text_6 = "HTTPS certificate";
            LABEL_45:
                text_8 = ", our roots trusted it (retried)";
                if (!malloc_thunk_2[10253])
                    text_8 = &byte_a816a4;
                log_printf("vi2gether: avatar not downloaded from %.*s: %s, system 0x%x (%s), certificate check 0x%x%s, HTTP %d", value_3,
                           text_4, text, value_9, text_6, malloc_thunk_2[10248], text_8, *pointer_5);
            LABEL_48:
                malloc_thunk_3 = ptr_;
            LABEL_49:
                free_thunk(malloc_thunk_3);
                free_thunk(malloc_thunk_2);
                return 0;
            }
        }
    LABEL_41:
        text_7 = "?";
        if ((value_9 & 0xFFFF0000) == 0x80950000)
            text_7 = "SSL";
        text_6 = "DNS";
        if ((value_9 & 0xFFFFF000) != 0x80436000)
            text_6 = text_7;
        goto LABEL_45;
    }
    value_12 >>= 18;
    value_5 = 0;
    while (1) {
        text_5 = (char *)buffer_1;
        clock_gettime(4, buffer_1);
        value_6 = 1;
        value_7 = 0x431BDE82D7B634DBLL;
        if (buffer_1[1] / 0xF4240uLL - value_12 + 1000 * (buffer_1[0] - value_11) > 0x3A97)
            break;
        if ((*malloc_thunk_2 & 0x80000000) != 0) {
            ++malloc_thunk_2[2];
            malloc_thunk_2[4] = -1;
            break;
        }
        text_5 = (char *)ptr_ + (uint32)value_5;
        value_8 = (*(int64(**)(uint64, char *, uint64)) & ymmword_401A638.m256_f32[2])(*malloc_thunk_2, text_5, arg_1 - value_5);
        ++malloc_thunk_2[2];
        malloc_thunk_2[4] = value_8;
        if (value_8 <= 0)
            break;
        malloc_thunk_2[3] += value_8;
        value_5 += value_8;
        if (value_5 >= arg_1) {
            value_6 = 0;
            break;
        }
    }
    value_10 = *malloc_thunk_2;
    *malloc_thunk_2 = -1;
    if ((int)value_10 >= 0) {
        (*(void (**)(int64, char *, int64))&ymmword_401A638.m256_f32[6])(value_10, text_5, value_7);
        http_delete_connection(malloc_thunk_2[1]);
    }
    free_thunk(malloc_thunk_2);
    if (((uint8)value_6 & (value_5 > 0)) != 0) {
        result = ptr_;
        *pointer_4 = value_5;
        return result;
    }
    free_thunk(ptr_);
    return 0;
}

extern _UNKNOWN loc_A032;
extern _UNKNOWN loc_A035;
extern _UNKNOWN loc_A029;

// Opens a GET request, checks the certificate and follows redirects up to a limit.
int64 open_http_request(uint32 *pointer_1, char *text_1, char *text_2, uint32 *pointer_2, uint32 *pointer_3) {
    int value_1, value_2, value_5, value_7, value_10, value_11, value_12, value_14, value_15, value_17, value_20, value_21, value_22,
        value_23;
    int value_24, value_25, value_26, value_27;
    uint8 value_3;
    int64 value_4, value_18, result;
    uint32 value_6, value_8, value_16;
    int128 wide_1;
    uint64 value_9, value_13;
    bool value_19;
    uint32 *pointer_4;
    uint32 *pointer_5;
    uint64 *pointer_6;
    uint8 *pointer_7;
    uint32 *pointer_8;
    uint32 *pointer_9;
    char *text_3;
    void *pointer_10;
    uint8 *pointer_11;
    void *pointer_12;
    char *text;
    char *text_4;
    uint64 tp[33];
    uint32 *pointer_13;
    char *text_5;
    void *src;
    uint32 *pointer_14;
    void *pointer_15;
    void *pointer;
    uint32 *pointer_16;
    char *s;
    uint8 buffer_1[20];
    void *dest;

    pointer_16 = pointer_3;
    *pointer_1 = -1;
    *pointer_2 = 0;
    pointer_1[10254] = 0;
    if (!(uint32)init_web_libraries()) {
        pointer_1[10254] = http_version_setting;
        return 1;
    }
    pointer_14 = pointer_2;
    if (text_2 != text_1)
        snprintf(text_2, 0x2000u, "%s", text_1);
    pointer_4 = pointer_1 + 10248;
    pointer_5 = pointer_1 + 8;
    value_1 = 0;
    pointer_13 = pointer_1;
    dest = text_2;
    text_5 = text_2 + 1;
    pointer_15 = pointer_1 + 8200;
    s = text_2 + 8;
    pointer = pointer_1 + 10248;
    src = pointer_1 + 6152;
    while (2) {
        value_24 = value_1;
        value_2 = strncasecmp(text_2, "https:", 6u);
        value_25 = value_2;
        value_26 = 0;
        *((uint64 *)pointer_4 + 2) = 0;
        LOW8(value_2) = value_2 == 0;
        *(uint128 *)pointer_4 = 0u;
        value_27 = value_2;
        while (1) {
            value_3 = *text_2;
            if (value_3) {
                pointer_7 = (uint8 *)text_5;
                value_4 = 0;
                do {
                    if ((uint8)(value_3 - 127) < 0xA2u || memchr("\"<>\\^`{|}", value_3, 0xAu)) {
                        *((uint8 *)pointer_5 + value_4) = 37;
                        *((uint8 *)pointer_5 + value_4 + 1) = a0123456789abcd_1[value_3 >> 4];
                        *((uint8 *)pointer_5 + value_4 + 2) = a0123456789abcd_1[value_3 & 0xF];
                        value_4 += 3;
                    } else {
                        *((uint8 *)pointer_5 + value_4++) = value_3;
                    }
                    value_3 = *pointer_7;
                    if (!*pointer_7)
                        break;
                    ++pointer_7;
                } while ((uint64)(value_4 + 4) < 0x6000);
            } else {
                value_4 = 0;
            }
            *((uint8 *)pointer_5 + value_4) = 0;
            value_5 = (*((int64(**)(uint64, uint32 *, int64)) & http_request_functions + 1))((uint32)http_context_id, pointer_5, 1);
            pointer_8 = pointer_13;
            value_6 = value_5;
            if (value_5 < 0) {
                value_8 = value_5;
            LABEL_60:
                pointer_8[10254] = value_8;
                return 4;
            }
            value_7 = ((long (*)())http_create_request)((uint32)value_5, 0, pointer_5, 0);
            value_8 = value_7;
            if (value_7 < 0) {
                http_delete_connection(value_6);
                goto LABEL_60;
            }
            http_delete_request((uint32)value_7, 0);
            if (http_option_function_b)
                ((long (*)())http_option_function_b)(value_8, 8000000);
            pointer_9 = pointer;
            if (http_option_function_c)
                ((long (*)())http_option_function_c)(value_8, 8000000);
            if (http_option_function_d)
                ((long (*)())http_option_function_d)(value_8, 8000000);
            if (http_option_function_e)
                ((long (*)())http_option_function_e)(value_8, 8000000);
            if (http_option_function_a)
                http_option_function_a(value_8, "Accept", "*/*", 0);
            pointer_8[1] = value_6;
            *pointer_8 = value_8;
            *((uint64 *)pointer_8 + 1) = 0;
            pointer_8[4] = 0;
            clock_gettime(4, tp);
            *(uint64 *)&wide_1 = tp[1] >> 3;
            *((uint64 *)&wide_1 + 1) = 0;
            *(uint64 *)algn_18 = 1000000LL * tp[0] + ((uint64)((wide_1 * (uint128)0LL) >> 64) >> 4);
            if (has_certificate_thread_key)
                pthread_setspecific(key, pointer_9);
            if (http_option_function_i) {
                http_option_function_i(value_8, record_certificate_status, pointer_9);
                if (is_http_certificate_rejected)
                    goto LABEL_33;
            LABEL_32:
                is_http_certificate_rejected = 1;
                log_printf("web: certificate state per request: sceHttpsSetSslCallback(request) 0x%x (else per thread)");
                goto LABEL_33;
            }
            if (!is_http_certificate_rejected)
                goto LABEL_32;
        LABEL_33:
            value_9 = 0;
            value_10 = http_send_request(value_8, 0, 0);
            value_26 = 0;
            if (!value_10)
                break;
            value_11 = value_10;
            if ((value_27 & 1) == 0 || *pointer_16 || value_10 != -2137657332 && *pointer_9 != 32)
                goto LABEL_62;
            text_3 = s;
            value_27 = value_8;
            value_12 = value_10;
            value_13 = strcspn(s, "/?#:");
            if (value_13 >= 0xFF)
                LOW32(value_13) = 255;
            snprintf((char *)tp, 0x100u, "%.*s", (uint32)value_13, text_3);
            clock_gettime(4, buffer_1);
            value_9 = 1000LL * *(uint64 *)buffer_1 + *(uint64 *)&buffer_1[8] / 0xF4240uLL + 8000;
            if (!(uint32)((int64 (*)())verify_server_certificate)((char *)tp)) {
                value_11 = value_12;
                value_8 = value_27;
                goto LABEL_62;
            }
            *(uint32 *)0x0LL = -1;
            ((void (*)(int64, uint64))AS(long, *(&http_response_functions + 3)))(220563784, value_9);
            http_delete_connection(*(uint32 *)((char *)0x1LL + 3));
            pointer_6 = pointer;
            text_2 = (char *)dest;
            value_27 = 0;
            *(uint128 *)pointer = 0u;
            pointer_6[2] = 0;
            *(uint32 *)((char *)&loc_A032 + 2) = 1;
        }
        value_9 = (uint64)&value_26;
        value_14 = ((long (*)())http_get_status_code)(value_8, &value_26);
        if (value_14) {
            value_11 = value_14;
        LABEL_62:
            if (*pointer_16)
                goto LABEL_63;
            value_22 = 1;
            LOW32(tp[0]) = 0;
            *(uint32 *)buffer_1 = 0;
            if (value_25 == 0 && http_certificate_hook != 0) {
                value_9 = (uint64)tp;
                value_22 = ((long (*)())http_certificate_hook)(value_8, tp, buffer_1);
            }
            *(uint32 *)0x0LL = -1;
            ((void (*)(int64, uint64))AS(long, *(&http_response_functions + 3)))(220563784, value_9);
            http_delete_connection(*(uint32 *)((char *)0x1LL + 3));
            *(uint32 *)((char *)&loc_A035 + 3) = value_11;
            value_23 = strcspn(s, "/?") + 8;
            if (value_11 <= -2143080353) {
                switch (value_11) {
                case -2143088541:
                    text = "network";
                    break;
                case -2143088540:
                    text = "bad response";
                    break;
                case -2143088536:
                    text = "timeout";
                    break;
                case -2143088525:
                    text = "response headers too large";
                    break;
                case -2143088523:
                    text = "SSL";
                    break;
                case -2143088512:
                    text = "aborted";
                    break;
                default:
                    goto LABEL_83;
                }
                goto LABEL_87;
            }
            if (value_11 > -2143072160) {
                if (value_11 == -2143072159) {
                    text = "HTTPS handshake";
                    goto LABEL_87;
                }
                if (value_11 == -2137657332) {
                    text = "SSL unknown CA";
                    goto LABEL_87;
                }
            } else {
                if (value_11 == -2143080352) {
                    text = "invalid URL";
                    goto LABEL_87;
                }
                if (value_11 == -2143072160) {
                    text = "HTTPS certificate";
                LABEL_87:
                    log_tv_message("http: %.*s: 0x%x (%s), SSL error 0x%x detail 0x%x (0x%x), callback saw 0x%x, %d certificates", value_23,
                                   (char *)dest, value_11, text, LOW32(tp[0]), *(uint32 *)buffer_1, value_22, (*(uint32 *)0xA020LL),
                                   *(uint32 *)((char *)&loc_A029 + 3));
                    result = 1;
                    if (!value_25) {
                        result = 3;
                        if ((uint32)(value_11 + 2143072160) >= 2 && value_11 != -2137657332)
                            return 2 * (uint32)((value_11 & 0xFFFF0000) == -2137718784) + 1;
                    }
                    return result;
                }
            }
        LABEL_83:
            text_4 = "?";
            text = "DNS";
            if ((value_11 & 0xFFFF0000) == 0x80950000)
                text_4 = "SSL";
            if ((value_11 & 0xFFFFF000) != 0x80436000)
                text = text_4;
            goto LABEL_87;
        }
        if (*(uint32 *)((char *)((uint32 *)0xA02FLL) + 1)) {
            value_9 = (uint32)strcspn(s, "/?") + 8;
            log_tv_message("http: %.*s: certificate verified by our roots", value_9, (char *)dest);
        }
        pointer_10 = src;
        if (*pointer_16) {
        LABEL_63:
            *(uint32 *)0x0LL = -1;
            ((void (*)(int64, uint64))AS(long, *(&http_response_functions + 3)))(220563784, value_9);
            http_delete_connection(*(uint32 *)((char *)0x1LL + 3));
            return 4294967196LL;
        }
        value_15 = value_26;
        *pointer_14 = value_26;
        value_16 = value_15 - 300;
        if (value_15 == 304 || value_16 > 0x63) {
            result = 0;
            if (value_16 > 0xFFFFFF9B)
                return result;
            *(uint32 *)0x0LL = -1;
            ((void (*)(int64, uint64))AS(long, *(&http_response_functions + 3)))(220563784, value_9);
            http_delete_connection(*(uint32 *)((char *)0x1LL + 3));
            return 2;
        }
        tp[0] = 0;
        *(uint64 *)buffer_1 = 0;
        value_17 = ((long (*)())AS(long, http_response_functions))(value_8, tp, buffer_1);
        if (value_17 == 0 && tp[0] != 0) {
            value_18 = *(uint64 *)buffer_1;
        } else {
            value_18 = 0;
            *(uint64 *)buffer_1 = 0;
        }
        pointer_11 = pointer_15;
        text_2 = (char *)dest;
        find_header_value(tp[0], value_18, "Location", pointer_15, 0x2000);
        *(uint32 *)0x0LL = -1;
        ((void (*)(int64, int64))AS(long, *(&http_response_functions + 3)))(220563784, value_18);
        http_delete_connection(*(uint32 *)((char *)0x1LL + 3));
        value_19 = *pointer_11 == 0;
        pointer_12 = pointer_11;
        value_20 = value_24;
        if (value_19 || (uint32)resolve_redirect_location(text_2, pointer_12, pointer_10))
            return 2;
        memcpy(text_2, pointer_10, 0x2000u);
        value_21 = value_20;
        pointer_4 = pointer;
        result = 2;
        value_1 = value_21 + 1;
        if (value_1 != 7)
            continue;
        return result;
    }
}

// ============================================================================
//  Certificates
// ============================================================================

// Probably: callback that records certificate verification flags.
int64 record_certificate_status(int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    int64 result;
    int value_1;
    bool value_2;
    void *pointer_1;

    if (arg_5 || has_certificate_thread_key &&
                     (value_1 = arg_4, pointer_1 = pthread_getspecific(key), LOW32(arg_4) = value_1, (arg_5 = (int64)pointer_1) != 0)) {
        ++AT(uint32, arg_5, 8);
        result = 0;
        AT(uint32, arg_5, 12) = arg_4;
        if (!(uint32)arg_2)
            return result;
        *(uint32 *)arg_5 |= arg_2;
        if ((uint32)arg_2 == 32 && AT(uint32, arg_5, 20)) {
            AT(uint32, arg_5, 16) = 1;
            return result;
        }
        value_2 = AT(uint32, arg_5, 4) == 0;
    } else {
        value_2 = (uint32)arg_2 != 0;
    }
    return (uint32)-value_2;
}

extern Vec256 ymmword_40A6FA0;

// Verifies a server's certificate chain against built in roots and caches the result.
int64 verify_server_certificate(char *s, char *text_1) {
    __int64 _CX;
    __int64 _AX;
    uint64 current_certificate_cache_count, value_2, value_7, value_8, value_12, value_13, value_15, value_16, value_17;
    int value_1, sys_getaddrinfo_2, value_4, value_5, value_6, value_18;
    int64 value_3, value_9, value_10, value_14, value_19;
    char value_11;
    Vec256 vector_1;
    char *text;
    char *text_2;
    char *current_certificate_cache;
    char *text_3;
    char *text_4;
    int128 wide_1; // rcx OVERLAPPED
    int value_20;
    uint64 value_21;
    uint64 value_22;
    uint64 value_23;
    uint64 value_24;
    uint64 value_25;
    int64 value_26;
    uint64 value_27;
    uint64 value_28;
    uint64 value_29;
    uint64 value_30;
    uint64 value_31;
    int value_32;
    int64 value_33;
    uint64 value_34;
    int64 value_35;
    uint64 value_36;
    uint8 *pointer_1;
    uint8 *pointer_2;
    char *text_5;
    int64 value_37;
    uint64 value_38;
    int64 current_certificate_chain_length;
    int64 value_39;
    int value_40;
    uint64 value_41;
    int64 value_42;
    char *text_6;
    char *text_7;
    char *text_8;
    int current_certificate_chain_count;
    int value_43;
    uint64 value_44;
    uint64 value_45;
    int128 wide_2; // rcx OVERLAPPED
    uint64 value_46;
    uint64 value_47;
    uint64 value_48;
    int64 value_49;
    char *text_9;
    char *text_10;
    int64 value_50;
    uint64 value_51;
    int value_52;
    uint32 value_53;
    char *text_11;
    int value_54;
    int64 value_55;
    char *text_12;
    int64 value_56;
    int value_57;
    void *malloc_thunk_2;
    void *pointer_3;
    int64 value_58;
    int64 value_59;
    int value_60;
    uint64 tp;
    uint64 tp_8;
    void *size;
    void *pointer_4;
    uint64 value_61;
    int16 value_62;
    char value_63;
    int128 wide_3;
    int64 value_64;
    int16 value_65;
    int16 value_66;
    char value_67;
    char value_68;
    char value_69;
    char value_70;
    int16 value_71;
    char value_72;
    uint8 dest[237];
    int value_73;
    int value_74;
    int value_75;
    char value_76;
    char value_77;
    int64 value_78;
    int128 wide_4;
    Vec256 vector_2;
    char sa[8];
    int64 value_79;
    char *text_13;
    uint8 buf[3];
    void *pointer_5;
    int128 optval;
    int64 value_80;
    void *src;
    void *n;
    int fd[2];
    uint64 value_81;
    char *haystack;
    void *ptr_;

    text = s;
    text_2 = text_1;
    pthread_mutex_lock(&certificate_lock);
    current_certificate_cache_count = certificate_cache_count;
    if (certificate_cache_count > 0) {
        haystack = text_1;
        value_1 = -1;
        current_certificate_cache = certificate_cache;
        value_2 = 1;
        do {
            if (!strncmp(current_certificate_cache, s, 0x7Fu))
                value_1 = current_certificate_cache[128];
            if (value_2 >= current_certificate_cache_count)
                break;
            current_certificate_cache += 129;
            ++value_2;
        } while (value_1 < 0);
        text_2 = haystack;
        text = s;
        if (value_1 >= 0)
            goto LABEL_109;
    }
    clock_gettime(4, &tp);
    text_3 = (char *)(1000 * tp + tp_8 / 0xF4240 + 8000);
    if (text_2 < text_3)
        text_3 = text_2;
    haystack = text_3;
    value_3 = time(0);
    pointer_5 = 0;
    wide_4 = 0u;
    memset(&vector_2, 0, sizeof(vector_2));
    *(uint64 *)((char *)&wide_4 + 4) = 0x100000002LL;
    snprintf(sa, 8u, "%d", 443);
    sys_getaddrinfo_2 = sys_getaddrinfo(text, sa, &wide_4, &pointer_5);
    if (pointer_5 == 0 || sys_getaddrinfo_2 != 0) {
        if (pointer_5)
            sys_freeaddrinfo(pointer_5);
        value_1 = -1;
        goto LABEL_107;
    }
    value_4 = socket(*((uint32 *)pointer_5 + 1), *((uint32 *)pointer_5 + 2), *((uint32 *)pointer_5 + 3));
    if (value_4 < 0) {
        value_1 = -1;
        goto LABEL_106;
    }
    value_5 = value_4;
    value_6 = connect(value_4, *((void **)pointer_5 + 4), *((uint32 *)pointer_5 + 4));
    LOW32(ptr_) = -1;
    if (value_6)
        goto LABEL_105;
    value_7 = strlen(text);
    if (value_7 >= 0x100)
        goto LABEL_105;
    value_79 = value_3;
    src = text;
    value_8 = value_7;
    value_9 = 13;
    value_10 = 0;
    *(uint16 *)((char *)&tp_8 + 1) = 771;
    do {
        clock_gettime(4, &optval);
        value_11 = value_9;
        value_9 += 77;
        *((uint8 *)&tp_8 + value_10 + 3) = ((1000LL * (uint64)optval + *((uint64 *)&optval + 1) / 0xF4240uLL) >> (value_10 & 7)) ^ value_11;
        ++value_10;
    } while (value_9 != 2477);
    value_62 = 0;
    value_63 = 24;
    value_64 = 0x35002F009D009C00LL;
    wide_3 = http_block_b05130;
    value_65 = 1;
    value_66 = 0;
    value_67 = (uint16)(value_8 + 5) >> 8;
    value_68 = value_8 + 5;
    value_69 = (uint16)(value_8 + 3) >> 8;
    value_70 = value_8 + 3;
    value_71 = 0;
    value_72 = value_8;
    memcpy(dest, src, value_8);
    *(uint128 *)vector_1.m256i_i8 = http_block_b05150;
    vector_1.m256i_i64[2] = 0;
    vector_1.m256i_i64[3] = 0;
    text_4 = haystack;
    value_12 = 0;
    *(uint64 *)&dest[value_8] = 0x1700060008000A00LL;
    *(uint64 *)&dest[value_8 + 8] = 0x2000B001D001800LL;
    *(uint16 *)&dest[value_8 + 16] = 1;
    *(uint16 *)&dest[value_8 + 34] = 262;
    *(uint128 *)&dest[value_8 + 18] = http_block_b05150;
    _CX = value_8 + 45;
    *(uint16 *)((char *)&value_65 + 2) = __builtin_bswap16(_CX);
    *(uint16 *)((char *)&tp + 5) = 1;
    HIGH8(tp) = (uint16)(value_8 + 110) >> 8;
    LOW8(tp_8) = value_8 + 110;
    LOW16(tp) = 790;
    BYTE2(tp) = 1;
    *(uint64 *)fd = value_8 + 119;
    BYTE3(tp) = (uint16)(value_8 + 114) >> 8;
    BYTE4(tp) = value_8 + 114;
    while (1) {
        value_13 = *(uint64 *)fd - value_12;
        if (*(uint64 *)fd <= value_12)
            break;
        clock_gettime(4, &optval);
        if (1000LL * (uint64)optval + *((uint64 *)&optval + 1) / 0xF4240uLL < (uint64)text_4) {
            *(uint128 *)vector_1.m256i_i8 = block_ab7330;
            vector_1.m256i_i64[2] = 0;
            vector_1.m256i_i64[3] = 0;
            optval = block_ab7330;
            setsockopt(value_5, 0xFFFF, 4101, &optval, 0x10u);
            value_14 = send(value_5, (char *)&tp + value_12, value_13, 0);
            value_12 += value_14;
            if (value_14 > 0)
                continue;
        }
        text = (char *)src;
        goto LABEL_105;
    }
    fd[0] = value_5;
    value_81 = 0;
    LOW32(n) = 0;
    while (1) {
        value_15 = 0;
        while (value_15 <= 4) {
            clock_gettime(4, &tp);
            value_16 = 1000 * tp + tp_8 / 0xF4240;
            value_17 = (uint64)&haystack[-value_16];
            if ((uint64)haystack > value_16) {
                value_18 = fd[0];
                tp = (uint64)(((value_17 >> 3) * (uint128)0LL) >> 64) >> 4;
                tp_8 = 1000 * (value_17 - 1000 * tp);
                setsockopt(fd[0], 0xFFFF, 4102, &tp, 0x10u);
                value_19 = recv(value_18, &buf[value_15], 5 - value_15, 0);
                value_15 += value_19;
                if (value_19 > 0)
                    continue;
            }
            goto LABEL_104;
        }
        _AX = __builtin_bswap16(*(uint16 *)((char *)&buf + 3));
        *((uint64 *)&wide_1 + 1) = _AX;
        if ((uint32)_AX - 20001 < 0xFFFFB1E0)
            goto LABEL_104;
        if (buf[0] == 22)
            break;
        if (buf[0] == 21) {
            value_43 = fd[0];
            value_44 = 2;
            LOW32(optval) = 0;
            if (_AX < 4uLL)
                value_44 = _AX;
            value_45 = 0;
            *((uint64 *)&wide_2 + 1) = &tp;
            do {
                if (value_44 <= value_45)
                    break;
                clock_gettime(4, *((void **)&wide_2 + 1));
                value_46 = 1000 * tp + tp_8 / 0xF4240;
                value_47 = (uint64)&haystack[-value_46];
                if ((uint64)haystack <= value_46)
                    break;
                value_48 = value_47 >> 3;
                wide_2 = 0u;
                tp = (uint64)((*(int128 *)((char *)&wide_2 - 8) * (uint128)0LL) >> 64) >> 4;
                tp_8 = 1000 * (value_47 - 1000 * tp);
                setsockopt(value_43, 0xFFFF, 4102, 0, 0x10u);
                value_49 = recv(value_43, (char *)&optval + value_45, value_44 - value_45, 0);
                value_45 += value_49;
            } while (value_49 > 0);
            goto LABEL_104;
        }
        value_20 = fd[0];
        value_21 = 0;
        while (1) {
            value_22 = *((uint64 *)&wide_1 + 1) - value_21;
            if (*((uint64 *)&wide_1 + 1) <= value_21)
                break;
            clock_gettime(4, &optval);
            value_23 = 1000 * optval + *((uint64 *)&optval + 1) / 0xF4240uLL;
            value_24 = (uint64)&haystack[-value_23];
            if ((uint64)haystack > value_23) {
                value_25 = value_24 >> 3;
                wide_1 = 0u;
                *(uint64 *)&optval = (uint64)((*(int128 *)((char *)&wide_1 - 8) * (uint128)0LL) >> 64) >> 4;
                *((uint64 *)&optval + 1) = 1000 * (value_24 - 1000 * optval);
                setsockopt(value_20, 0xFFFF, 4102, &optval, 0x10u);
                value_26 = recv(value_20, (char *)&tp + value_21, value_22, 0);
                value_21 += value_26;
                if (value_26 > 0)
                    continue;
            }
            goto LABEL_104;
        }
    LABEL_52:
        LOW32(n) = (uint32)n + 1;
        if ((uint32)n == 64)
            goto LABEL_104;
    }
    text_13 = (char *)(_AX + value_81);
    if ((uint64)text_13 > 0x13880)
        goto LABEL_104;
    value_27 = 0;
    value_81 += (uint64)certificate_chain_data;
    while (1) {
        value_28 = *((uint64 *)&wide_1 + 1) - value_27;
        if (*((uint64 *)&wide_1 + 1) <= value_27)
            break;
        clock_gettime(4, &tp);
        value_29 = 1000 * tp + tp_8 / 0xF4240;
        value_30 = (uint64)&haystack[-value_29];
        if ((uint64)haystack > value_29) {
            value_31 = value_30 >> 3;
            wide_1 = 0u;
            value_32 = fd[0];
            tp = (uint64)((*(int128 *)((char *)&wide_1 - 8) * (uint128)0LL) >> 64) >> 4;
            tp_8 = 1000 * (value_30 - 1000 * tp);
            setsockopt(fd[0], 0xFFFF, 4102, &tp, 0x10u);
            value_33 = recv(value_32, (void *)(value_81 + value_27), value_28, 0);
            value_27 += value_33;
            if (value_33 > 0)
                continue;
        }
        goto LABEL_104;
    }
    if ((uint64)text_13 < 4) {
    LABEL_51:
        value_81 = (uint64)text_13;
        goto LABEL_52;
    }
    value_34 = 4;
    value_35 = 0;
    while (1) {
        value_36 = (certificate_chain_data[value_35 + 1] << 16) | (certificate_chain_data[value_35 + 2] << 8) |
                   (uint64)certificate_chain_data[value_35 + 3];
        if (value_36 + value_34 > (uint64)text_13)
            goto LABEL_51;
        pointer_1 = &certificate_chain_data[value_35];
        if (certificate_chain_data[value_35] == 11)
            break;
        value_34 = value_35 + value_36 + 8;
        value_35 += value_36 + 4;
        if (value_34 > (uint64)text_13)
            goto LABEL_51;
    }
    if ((uint32)value_36 < 3)
        goto LABEL_104;
    text_13 = (char *)((pointer_1[4] << 16) | (pointer_1[5] << 8) | (uint64)pointer_1[6]);
    if ((uint64)text_13 < 3)
        goto LABEL_104;
    pointer_2 = pointer_1 + 4;
    text_5 = (uint8 *)(0x1LL + 2);
    value_37 = 6;
    value_38 = 0;
    current_certificate_chain_length = 0;
    value_39 = 0;
    do {
        n = (void *)current_certificate_chain_length;
        value_40 = (uint8)text_5[(uint64)pointer_2 + 1];
        value_81 = value_38;
        value_41 = ((uint8)text_5[(uint64)pointer_2] << 16) | (uint32)(value_40 << 8) | (uint64)(uint8)text_5[(uint64)pointer_2 + 2];
        haystack = (char *)(value_41 + value_37);
        if (value_41 + value_37 > value_36)
            goto LABEL_104;
        value_42 = value_41 + value_39;
        if (value_41 + value_39 > 0x18000)
            goto LABEL_104;
        text_6 = (char *)&http_data_4077e50 + value_39;
        memcpy(text_6, &pointer_2[value_37], value_41);
        current_certificate_chain_length = (int64)n;
        text_5 = haystack;
        *(uint64 *)((char *)&http_data_408fe50 + (uint64)n) = text_6;
        text_7 = (char *)value_81;
        *(uint64 *)((char *)&certificate_name_buffer + current_certificate_chain_length) = value_41;
        text_8 = text_7 + 1;
        if (text_5 > text_13)
            break;
        value_37 = (int64)(text_5 + 3);
        current_certificate_chain_length += 8;
        value_39 = value_42;
        value_38 = (uint64)(text_7 + 1);
    } while ((uint64)text_7 < 0xB);
    current_certificate_chain_count = certificate_chain_count;
    if (certificate_chain_count)
        goto LABEL_99;
    current_certificate_chain_length = (uint32)certificate_chain_length;
    current_certificate_chain_count = 1;
    LOW32(ptr_) = certificate_chain_length;
    if (certificate_chain_length > 159)
        goto LABEL_98;
    haystack = aWebHTrustRoots;
    while (2) {
        text_9 = strstr(haystack, "-----BEGIN CERTIFICATE-----");
        if (text_9) {
            text_10 = text_9;
            haystack = strstr(text_9, "-----END CERTIFICATE-----");
            if (haystack) {
                if (!http_byte_40a70a0) {
                    vector_1 = v256_pcmpeqd(vector_1, vector_1);
                    value_50 = 0;
                    http_block_40a7080 = (Vec256)vector_1;
                    http_block_40a7060 = (Vec256)vector_1;
                    http_block_40a7040 = (Vec256)vector_1;
                    http_block_40a7020 = (Vec256)vector_1;
                    http_block_40a7000 = (Vec256)vector_1;
                    http_block_40a6fe0 = (Vec256)vector_1;
                    http_block_40a6fc0 = (Vec256)vector_1;
                    certificate_byte_table = (Vec256)vector_1;
                    do {
                        current_certificate_chain_length = (uint8)aAbcdefghijklmn_1[value_50];
                        *((uint8 *)ymmword_40A6FA0.m256_f32 + current_certificate_chain_length) = value_50++;
                    } while (value_50 != 64);
                    http_byte_40a70a0 = 1;
                }
                if (haystack != text_10 + 27) {
                    value_51 = 0;
                    current_certificate_chain_length = 27;
                    value_52 = 0;
                    value_53 = 0;
                    text_11 = (char *)(haystack - text_10);
                    do {
                        value_54 = *((char *)ymmword_40A6FA0.m256_f32 + (uint8)text_10[current_certificate_chain_length]);
                        if (value_54 >= 0) {
                            value_53 = value_54 | (value_53 << 6);
                            if (value_52 < 2) {
                                value_52 += 6;
                            } else {
                                if (value_51 > 0xFFF)
                                    goto LABEL_73;
                                value_52 -= 2;
                                http_data_40a5fa0[value_51++] = value_53 >> value_52;
                            }
                        }
                        ++current_certificate_chain_length;
                    } while (text_11 != (char *)current_certificate_chain_length);
                    if (value_51 >= 0x21) {
                        *(uint128 *)vector_1.m256i_i8 = 0u;
                        vector_1.m256i_i64[2] = 0;
                        vector_1.m256i_i64[3] = 0;
                        value_80 = 0;
                        optval = 0u;
                        library_171f30(&tp, append_to_buffer, &optval);
                        ((long (*)())library_1725b0)(&tp, http_data_40a5fa0, value_51);
                        value_55 = optval;
                        if (value_73 != 0 || value_76 == 0 || (uint64)optval == 0)
                            goto LABEL_72;
                        *(uint128 *)vector_1.m256i_i8 = 0u;
                        vector_1.m256i_i64[2] = 0;
                        vector_1.m256i_i64[3] = 0;
                        text_12 = (char *)&http_data_40a3790 + 64 * (int64)(int)ptr_;
                        value_56 = *((uint64 *)&optval + 1);
                        *((uint128 *)text_12 + 2) = 0u;
                        *((uint128 *)text_12 + 3) = *(uint128 *)&vector_1.m256i_u64[2];
                        *((uint128 *)text_12 + 1) = 0u;
                        *((uint128 *)text_12 + 2) = *(uint128 *)&vector_1.m256i_u64[2];
                        *(uint64 *)text_12 = value_55;
                        *((uint64 *)text_12 + 1) = value_56;
                        *((uint32 *)text_12 + 4) = value_77 != 0;
                        value_57 = (uint8)tp;
                        text_12[24] = tp;
                        if (value_57 == 2) {
                            value_81 = (uint64)pointer_4;
                            ptr_ = (void *)malloc_thunk(pointer_4);
                            if (!ptr_)
                                goto LABEL_72;
                            memcpy(ptr_, size, value_81);
                            current_certificate_chain_length = 40;
                            *((uint32 *)text_12 + 8) = tp_8;
                            value_58 = 48;
                        LABEL_96:
                            *(uint64 *)&text_12[current_certificate_chain_length] = ptr_;
                            *(uint64 *)&text_12[value_58] = value_81;
                            LOW32(ptr_) = ++certificate_chain_length;
                        } else {
                            if (value_57 == 1) {
                                n = size;
                                malloc_thunk_2 = (void *)malloc_thunk(size);
                                value_81 = value_61;
                                ptr_ = (void *)malloc_thunk(value_61);
                                if (malloc_thunk_2 != 0 && ptr_ != 0) {
                                    pointer_3 = n;
                                    memcpy(malloc_thunk_2, (void *)tp_8, n);
                                    memcpy(ptr_, pointer_4, value_81);
                                    *((uint64 *)text_12 + 4) = malloc_thunk_2;
                                    *((uint64 *)text_12 + 5) = pointer_3;
                                    value_58 = 56;
                                    current_certificate_chain_length = 48;
                                    goto LABEL_96;
                                }
                                free_thunk(malloc_thunk_2);
                                free_thunk(ptr_);
                            }
                        LABEL_72:
                            free_thunk(value_55);
                            LOW32(ptr_) = certificate_chain_length;
                        }
                    }
                }
            LABEL_73:
                haystack += 25;
                if ((int)ptr_ >= 160)
                    break;
                continue;
            }
        }
        break;
    }
    current_certificate_chain_count = 2 * ((int)ptr_ > 0) - 1;
LABEL_98:
    certificate_chain_count = current_certificate_chain_count;
LABEL_99:
    if (current_certificate_chain_count < 0) {
        LOW32(ptr_) = 0;
    } else {
        sub_173940(&tp, &http_data_40a3790, certificate_chain_length, current_certificate_chain_length);
        value_74 = 719528;
        value_75 = 0;
        value_78 = 0;
        (*(void (**)(uint64 *, void *))(tp + 8))(&tp, src);
        value_59 = 0;
        do {
            (*(void (**)(uint64 *, uint64))(tp + 16))(&tp, *(uint32 *)((char *)&certificate_name_buffer + value_59));
            (*(void (**)(uint64 *, uint64, uint64))(tp + 24))(&tp, *(uint64 *)((char *)&http_data_408fe50 + value_59),
                                                              *(uint64 *)((char *)&certificate_name_buffer + value_59));
            (*(void (**)(uint64 *))(tp + 32))(&tp);
            value_59 += 8;
            --text_8;
        } while (text_8);
        LOW32(ptr_) = (*(int64(**)(uint64 *))(tp + 40))(&tp) == 0;
    }
LABEL_104:
    text = (char *)src;
    value_5 = fd[0];
LABEL_105:
    close(value_5);
    value_1 = (int)ptr_;
LABEL_106:
    sys_freeaddrinfo(pointer_5);
LABEL_107:
    log_printf("web: own TLS verify of %s: %s");
    if (value_1 >= 0 && certificate_cache_count < 32) {
        snprintf(&certificate_cache[128 * (int64)certificate_cache_count + certificate_cache_count], 0x80u, "%s", text);
        value_60 = certificate_cache_count + 1;
        certificate_cache[129 * certificate_cache_count + 128] = value_1;
        certificate_cache_count = value_60;
    }
LABEL_109:
    pthread_mutex_unlock(&certificate_lock);
    return value_1 > 0;
}

// ============================================================================
//  Headers And Redirects
// ============================================================================

// Copies the value of a named line from a header block.
int find_header_value(int64 arg_1, uint64 arg_2, const char *text, uint8 *pointer_1, uint64 arg_3) {
    uint64 value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_10, value_11;
    int value_8, value_9;
    uint8 *dest;

    value_1 = strlen(text);
    dest = pointer_1;
    *pointer_1 = 0;
    if (arg_2) {
        value_2 = 0;
        value_3 = value_1;
        value_4 = 0;
        while (1) {
            value_5 = value_2 + 1;
            if (arg_2 > value_2 + 1)
                value_5 = arg_2;
            while (AT(uint8, arg_1, value_4) != 10) {
                if (value_5 == ++value_4) {
                    value_4 = value_5;
                    break;
                }
            }
            LOW32(value_1) = value_4 - value_2;
            if (value_4 - value_2 > value_3) {
                LOW32(value_1) = strncasecmp((char *)(arg_1 + value_2), text, value_3);
                if (!(uint32)value_1) {
                    value_6 = value_3 + value_2;
                    if (AT(uint8, arg_1, value_6) == 58)
                        break;
                }
            }
            value_2 = ++value_4;
            if (value_4 >= arg_2)
                return value_1;
        }
        value_7 = value_6 + 1;
        if (value_6 + 1 < value_4) {
            value_6 = value_4 - 1;
            do {
                value_8 = AT(uint8, arg_1, value_7);
                if (value_8 != 32 && value_8 != 9) {
                    value_6 = value_7 - 1;
                    goto LABEL_19;
                }
                ++value_7;
            } while (value_7 < value_4);
            value_7 = value_4;
        }
    LABEL_19:
        if (value_4 > value_7) {
            while (1) {
                value_9 = *(uint8 *)(arg_1 + value_4 - 1);
                if (value_9 != 32 && value_9 != 13)
                    break;
                if (--value_4 <= value_7) {
                    value_4 = value_7;
                    break;
                }
            }
        }
        value_10 = arg_3 + value_6;
        if (value_4 - value_7 < arg_3)
            value_10 = value_4;
        value_11 = value_10 - value_7;
        LOW32(value_1) = (uint32)memcpy(dest, (void *)(value_7 + arg_1), value_11);
        dest[value_11] = 0;
    }
    return value_1;
}

// Builds an absolute address from a redirect or relative link.
int64 resolve_redirect_location(char *s1, const char *src, char *dest) {
    int value_1;
    uint64 value_2, value_3, value_4, value_5, value_6, value_8, value_9, value_10, value_12, value_13, value_14, value_15, value_17,
        value_18;
    int64 result;
    bool value_7, value_11;
    int64 value_16;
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
    char *text_12;
    char *text_13;
    char *desta;
    char *text_14;

    while (1) {
        value_1 = *(uint8 *)src;
        if (value_1 != 32 && value_1 != 9)
            break;
        ++src;
    }
    value_2 = strlen(src);
    if (value_2) {
        value_3 = value_2;
        while (src[value_3 - 1] <= 0x20u) {
            if (!--value_3)
                goto LABEL_9;
        }
    } else {
    LABEL_9:
        value_3 = 0;
    }
    if (!strncasecmp(src, "http://", 7u) || !strncasecmp(src, "https://", 8u)) {
        result = 0xFFFFFFFFLL;
        if (value_3 <= 0x1FFF) {
            memcpy(dest, src, value_3);
            dest[value_3] = 0;
            return 0;
        }
    } else {
        text_1 = strstr(s1, "://");
        result = 0xFFFFFFFFLL;
        text_14 = text_1;
        if (text_1) {
            if (strncasecmp(s1, "http://", 7u) && strncasecmp(s1, "https://", 8u))
                return 0xFFFFFFFFLL;
            desta = dest;
            value_4 = strcspn(text_14 + 3, "/?#");
            text_2 = &text_14[value_4 + 3];
            value_17 = value_4;
            value_5 = strcspn(text_2, "?#");
            if (value_1 == 47) {
                result = 0xFFFFFFFFLL;
                text_4 = s1;
                value_7 = 0;
                value_8 = src[1] == 47 ? text_14 - s1 + 1 : text_2 - s1;
            } else {
                value_6 = value_5;
                text_3 = &text_2[value_5];
                result = 0xFFFFFFFFLL;
                if (value_1 == 63) {
                    text_4 = s1;
                    value_7 = 0;
                    value_8 = text_3 - s1;
                } else {
                    value_9 = -3LL - value_6;
                    do {
                        value_10 = value_9;
                        if (text_3 <= text_2)
                            break;
                        value_11 = *--text_3 == 47;
                        ++value_9;
                    } while (!value_11);
                    text_4 = s1;
                    value_8 = &text_14[value_17] - s1 - value_10;
                    if ((value_1 | 0x10) != 0x3F && value_10 == -3) {
                        value_8 = text_2 - s1;
                        value_7 = *text_2 != 47;
                    } else {
                        value_7 = 0;
                    }
                }
            }
            if (value_8 + value_3 + value_7 <= 0x1FFF) {
                memcpy(desta, text_4, value_8);
                if (value_7)
                    desta[value_8++] = 47;
                text_5 = &desta[value_8];
                memcpy(text_5, src, value_3);
                text_5[value_3] = 0;
                text_6 = strstr(desta, "://");
                value_12 = strcspn(text_6 + 3, "/?#");
                result = 0;
                if (text_6[value_12 + 3] == 47) {
                    text_7 = &text_6[value_12 + 3];
                    value_13 = strcspn(text_7, "?#");
                    text_8 = &text_7[value_13];
                    value_14 = value_13;
                    value_15 = strlen(&text_7[value_13]);
                    if (!value_14)
                        goto LABEL_58;
                    text_9 = text_7;
                    text_10 = text_7;
                    value_18 = value_15;
                    while (1) {
                        text_11 = text_9 + 1;
                        text_12 = text_9;
                        text_9 = text_11;
                        if (text_11 < text_8) {
                            text_9 = text_11;
                            do {
                                if (*text_9 == 47)
                                    break;
                                ++text_9;
                            } while (text_9 < text_8);
                        }
                        value_16 = text_9 - text_12;
                        if (text_9 - text_12 == 3) {
                            if (*text_11 == 46 && text_12[2] == 46) {
                                do {
                                    if (text_10 <= text_7) {
                                        text_13 = text_10;
                                        if (text_9 != text_8)
                                            goto LABEL_54;
                                        goto LABEL_56;
                                    }
                                    value_11 = *(text_10 - 1) == 47;
                                    text_13 = --text_10;
                                } while (!value_11);
                                if (text_9 != text_8) {
                                LABEL_54:
                                    text_10 = text_13;
                                    goto LABEL_39;
                                }
                            LABEL_56:
                                *text_13 = 47;
                                text_10 = text_13 + 1;
                                goto LABEL_39;
                            }
                        } else if (value_16 == 2 && *text_11 == 46) {
                            if (text_9 == text_8)
                                *text_10++ = 47;
                            goto LABEL_39;
                        }
                        memmove(text_10, text_12, text_9 - text_12);
                        text_10 += value_16;
                    LABEL_39:
                        if (text_9 >= text_8) {
                            value_15 = value_18;
                            if (text_10 == text_7) {
                            LABEL_58:
                                *text_7 = 47;
                                text_10 = text_7 + 1;
                            }
                            memmove(text_10, text_8, value_15 + 1);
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

// Loads the network, SSL and HTTP modules and resolves their functions.
#ifdef TO_READ // Not accepted by the compiler yet; the ELF has it from exact/loader/http.s.
int64 init_web_libraries_b1990(void) {
    bool value_1, value_2;
    Vec256 vector_1, vector_2, vector_3, vector_4, vector_5, vector_9, vector_10;
    Vec128 vector_6, vector_7, vector_8, vector_11, vector_12, vector_13;
    int value_3, value_4, value_5, value_6, current_net_memory_pool_id_v1003, value_9, value_10, value_14, value_15, value_18, value_19,
        value_23, value_24, value_25;
    int value_26, value_27, value_28, value_29, current_http_context_id_v1003, value_31, value_33, value_36;
    float amount_1;
    int64 value_11, dlopen_5, value_20, value_32;
    uint64 value_12, dlopen_9;
    uint32 value_13, value_16, value_17, value_21, value_22, value_34, value_35;
    Vec256 vector_14, vector_15;
    void *dlopen_2;
    void *dlopen_3;
    void *dlopen_4;
    char *text;
    char *text_2;
    int64 (*value_7)(uint64, Vec256 *, double);
    void (*value_8)(uint64, Vec256 *);
    char *text_1;
    uint64 **current_certificate_context_v1003;
    uint64 *pointer_1;
    char *text_3;
    char *text_4;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text_8;
    char *text_9;
    void *dlopen_6;
    char *text_10;
    char *text_11;
    void *pointer_2;
    char *text_12;
    char *text_13;
    int64 (*value_30)(uint64, int64);
    char s[96];
    void *dlopen_7;
    void *dlopen_8;

    pthread_mutex_lock(&header_picture_lock_v1003);
    if (is_web_library_ready_v1003 < 0) {
        pthread_mutex_lock(&game_memory_lock_v1003);
        dlopen_2 = dlopen("libSceNet.sprx", 1);
        pthread_mutex_unlock(&game_memory_lock_v1003);
        pthread_mutex_lock(&game_memory_lock_v1003);
        dlopen_3 = dlopen("libSceSsl.sprx", 1);
        pthread_mutex_unlock(&game_memory_lock_v1003);
        pthread_mutex_lock(&game_memory_lock_v1003);
        dlopen_4 = dlopen("libSceHttp.sprx", 1);
        pthread_mutex_unlock(&game_memory_lock_v1003);
        value_1 = dlopen_2 == 0;
        dlopen_9 = (uint64)dlopen_2;
        dlopen_8 = dlopen_3;
        text = "MISSING";
        value_2 = dlopen_2 != 0;
        text_2 = "MISSING";
        if (!value_1)
            text = "ok";
        if (dlopen_3)
            text_2 = "ok";
        log_printf_7eef0("web: libSceNet %s, libSceSsl %s, libSceHttp %s", text, text_2);
        if (value_2 && dlopen_3 != 0 && dlopen_4 != 0) {
            http_setup_functions_v1003 = (int64 (*)(void))dlsym((void *)dlopen_9, "sceNetInit");
            *(&http_setup_functions_v1003 + 1) = (int64 (*)(void))dlsym((void *)dlopen_9, "sceNetPoolCreate");
            *(&http_setup_functions_v1003 + 2) = (int64 (*)(void))dlsym(dlopen_8, "sceSslInit");
            *(&http_setup_functions_v1003 + 3) = (int64 (*)(void))dlsym(dlopen_4, "sceHttpInit");
            http_request_functions_v1003 = (int64 (*)(uint64, uint64, uint64, uint64))dlsym(dlopen_4, "sceHttpCreateTemplate");
            *(&http_request_functions_v1003 + 1) =
                (int64 (*)(uint64, uint64, uint64, uint64))dlsym(dlopen_4, "sceHttpCreateConnectionWithURL");
            http_create_request_v1003 = (int64)dlsym(dlopen_4, "sceHttpCreateRequestWithURL");
            http_option_function_a_v1003 = (int64)dlsym(dlopen_4, "sceHttpAddRequestHeader");
            http_delete_request_v1003 = (int64)dlsym(dlopen_4, "sceHttpSetAutoRedirect");
            http_option_function_b_v1003 = (int64)dlsym(dlopen_4, "sceHttpSetResolveTimeOut");
            http_option_function_c_v1003 = (int64)dlsym(dlopen_4, "sceHttpSetConnectTimeOut");
            http_option_function_d_v1003 = (int64)dlsym(dlopen_4, "sceHttpSetSendTimeOut");
            http_option_function_e_v1003 = (int64)dlsym(dlopen_4, "sceHttpSetRecvTimeOut");
            http_option_function_f_v1003 = (int64)dlsym(dlopen_4, "sceHttpSetInflateGZIPEnabled");
            http_option_function_g_v1003 = (int64)dlsym(dlopen_4, "sceHttpSetAcceptEncodingGZIPEnabled");
            http_option_function_h_v1003 = (int64 (*)(uint64, uint64))dlsym(dlopen_4, "sceHttpSetCookieEnabled");
            http_option_function_i_v1003 = (int64 (*)(uint64, uint64, uint64))dlsym(dlopen_4, "sceHttpsSetSslCallback");
            http_send_request_v1003 = (int64)dlsym(dlopen_4, "sceHttpSendRequest");
            http_get_status_code_v1003 = (int64)dlsym(dlopen_4, "sceHttpGetStatusCode");
            *(uint64 *)ymmword_4DF0B58.m256_f32 = dlsym(dlopen_4, "sceHttpGetAllResponseHeaders");
            *(uint64 *)&ymmword_4DF0B58.m256_f32[2] = dlsym(dlopen_4, "sceHttpReadData");
            *(uint64 *)&ymmword_4DF0B58.m256_f32[4] = dlsym(dlopen_4, "sceHttpAbortRequest");
            *(uint64 *)&ymmword_4DF0B58.m256_f32[6] = dlsym(dlopen_4, "sceHttpDeleteRequest");
            http_delete_connection_v1003 = (int64)dlsym(dlopen_4, "sceHttpDeleteConnection");
            http_delete_template_v1003 = (int64 (*)(uint64))dlsym(dlopen_4, "sceHttpTerm");
            http_certificate_hook_v1003 = (int64)dlsym(dlopen_4, "sceHttpsGetSslError");
            *(uint128 *)vector_1.m256i_i8 = *(uint128 *)&http_request_functions_v1003;
            *(Vec128 *)&vector_1.m256i_u64[2] =
                v_punpcklqdq((Vec128)(uint64)http_create_request_v1003, (Vec128)(uint64)http_send_request_v1003);
            *(uint128 *)vector_2.m256i_i8 = 0u;
            vector_2.m256i_i64[2] = 0;
            vector_2.m256i_i64[3] = 0;
            vector_3 = v256_pcmpeqq(vector_2, *(Vec256 *)&http_setup_functions_v1003);
            vector_4 = v256_packssdw(vector_3, v256_pcmpeqq(vector_1, vector_2));
            vector_5 = v256_pcmpeqd(vector_3, vector_3);
            vector_6.m128i_i64[0] = vector_4.m256i_i64[0] ^ vector_5.m256i_i64[0];
            vector_6.m128i_i64[1] = vector_4.m256i_i64[1] ^ vector_5.m256i_i64[1];
            vector_7.m128i_i64[0] = vector_4.m256i_i64[2] ^ vector_5.m256i_i64[2];
            vector_7.m128i_i64[1] = vector_4.m256i_i64[3] ^ vector_5.m256i_i64[3];
            vector_8 = v_packssdw(vector_6, vector_7);
            *(Vec128 *)vector_9.m256i_i8 =
                v_punpcklqdq((Vec128)(uint64)http_get_status_code_v1003, (Vec128) * (uint64 *)&ymmword_4DF0B58.m256_f32[2]);
            *(uint128 *)&vector_9.m256i_u64[2] = (uint128)v256_permq((Vec256)http_response_functions_v1003, 236);
            vector_10 = v256_pcmpeqq(vector_9, vector_2);
            vector_11.m128i_i64[0] = vector_10.m256i_i64[0] ^ vector_5.m256i_i64[0];
            vector_11.m128i_i64[1] = vector_10.m256i_i64[1] ^ vector_5.m256i_i64[1];
            vector_12.m128i_i64[0] = vector_10.m256i_i64[2] ^ vector_5.m256i_i64[2];
            vector_12.m128i_i64[1] = vector_10.m256i_i64[3] ^ vector_5.m256i_i64[3];
            vector_13 =
                v_psllw(v_punpcklqdq((Vec128)(*(uint128 *)&PUT_DOWN(v_pshufd(vector_8, 232)) &
                                              *(uint128 *)&PUT_DOWN(v_pshufb(v_packssdw(vector_11, vector_12), (Vec128)block_ab88b0))),
                                     v_pshufd(vector_8, 237)),
                        15);
            if (((http_delete_connection_v1003 != 0) & ((uint8)mm_movemask_epi8(v_packsswb(vector_13, vector_13)) == 0xFF)) == 1 &&
                http_delete_request_v1003) {
                value_3 = http_setup_functions_v1003();
                value_4 = ((int64 (*)(char *, int64, uint64)) * (&http_setup_functions_v1003 + 1))("leonida_web", 0x10000, 0);
                value_5 = -1;
                value_6 = -1;
                if (value_4 < 0 || (value_6 = ((int64 (*)(int64)) * (&http_setup_functions_v1003 + 2))(0x400000), value_6 < 0) &&
                                       (value_6 = ((int64 (*)(int64)) * (&http_setup_functions_v1003 + 2))(0x100000), value_6 < 0)) {
                    net_memory_pool_id_v1003 = -1;
                    current_net_memory_pool_id_v1003 = -1;
                    goto LABEL_70;
                }
                value_35 = value_6;
                current_net_memory_pool_id_v1003 =
                    ((int64 (*)(uint64, uint64, int64)) * (&http_setup_functions_v1003 + 3))((uint32)value_4, (uint32)value_6, 0x400000);
                net_memory_pool_id_v1003 = current_net_memory_pool_id_v1003;
                if (current_net_memory_pool_id_v1003 < 0) {
                    current_net_memory_pool_id_v1003 =
                        ((int64 (*)(uint64, uint64, int64)) * (&http_setup_functions_v1003 + 3))((uint32)value_4, value_35, 0x100000);
                    net_memory_pool_id_v1003 = current_net_memory_pool_id_v1003;
                    if (current_net_memory_pool_id_v1003 < 0) {
                    LABEL_69:
                        value_6 = value_35;
                    LABEL_70:
                        value_29 = value_6;
                        http_context_id_v1003 = value_5;
                        log_printf_7eef0("web: sceNetInit 0x%x, pool 0x%x, ssl 0x%x, http 0x%x, template 0x%x", value_3, value_4, value_6,
                                         current_net_memory_pool_id_v1003, value_5);
                        current_http_context_id_v1003 = http_context_id_v1003;
                        if (http_context_id_v1003 < 0) {
                            if (value_4 >= 0) {
                                value_4 = value_29;
                                if (value_29 >= 0) {
                                    if (net_memory_pool_id_v1003 < 0)
                                        current_http_context_id_v1003 = net_memory_pool_id_v1003;
                                    value_4 = current_http_context_id_v1003;
                                }
                            }
                            http_version_setting_v1003 = value_4;
                            value_10 = 0;
                        } else {
                            if (http_option_function_h_v1003)
                                http_option_function_h_v1003((uint32)http_context_id_v1003, 1);
                            value_30 = (int64 (*)(uint64, int64))dlsym(dlopen_4, "sceHttpSetResponseHeaderMaxSize");
                            if (value_30)
                                value_31 = value_30((uint32)http_context_id_v1003, 0x10000);
                            else
                                value_31 = -1;
                            log_printf_7eef0("web: response header limit 64 KB: 0x%x", value_31);
                            has_certificate_thread_key_v1003 = pthread_key_create(&certificate_thread_key_v1003, 0) == 0;
                            pthread_mutex_init(&certificate_lock_v1003, 0);
                            value_10 = 1;
                            if (http_option_function_i_v1003)
                                http_option_function_i_v1003((uint32)http_context_id_v1003, record_certificate_status_b73a0, 0);
                        }
                        goto LABEL_84;
                    }
                }
                LOW32(dlopen_9) = current_net_memory_pool_id_v1003;
                value_34 = value_4;
                value_7 = (int64 (*)(uint64, Vec256 *, double))dlsym(dlopen_4, "sceHttpsGetCaList");
                value_8 = (void (*)(uint64, Vec256 *))dlsym(dlopen_4, "sceHttpsFreeCaList");
                dlopen_8 = dlsym(dlopen_4, "sceHttpsLoadCert");
                value_32 = 0;
                dlopen_7 = dlopen_4;
                memset(&vector_14, 0, sizeof(vector_14));
                memset(&vector_15, 0, sizeof(vector_15));
                if (value_7) {
                    value_9 = value_7((uint32)dlopen_9, &vector_14, 0.0);
                    amount_1 = vector_14.m256_f32[2];
                } else {
                    value_9 = -1;
                    amount_1 = 0.0;
                }
                value_36 = value_3;
                log_printf_7eef0("web: the system CA list: 0x%x, %d (0x80020002 = not found: a jailbroken process has none)", value_9,
                                 value_9 != 0 ? -1 : LOW32(amount_1));
                if (value_9 == 0 && value_8 != 0)
                    value_8((uint32)dlopen_9, &vector_14);
                text_1 = aWebHTrustRoots_0;
                current_certificate_context_v1003 = (uint64 **)&certificate_context_v1003;
                pointer_1 = http_data_4e4bb40;
                value_11 = 0;
                while (1) {
                    text_3 = strstr(text_1, "-----BEGIN CERTIFICATE-----");
                    if (!text_3)
                        break;
                    value_12 = (uint64)text_3;
                    text_4 = strstr(text_3, "-----END CERTIFICATE-----");
                    if (!text_4)
                        break;
                    text_5 = text_4;
                    text_6 = text_4 + 25;
                    text_1 = text_4 + 26;
                    value_1 = text_5[25] == 10;
                    *pointer_1 = value_12;
                    *current_certificate_context_v1003 = pointer_1;
                    if (!value_1)
                        text_1 = text_6;
                    ++value_11;
                    ++current_certificate_context_v1003;
                    pointer_1[1] = (uint64)&text_1[-value_12];
                    pointer_1 += 2;
                    if (value_11 == 256) {
                        LOW32(value_11) = 256;
                        break;
                    }
                }
                dlopen_5 = (uint32)dlopen_9;
                if (dlopen_8 != 0 && (int)value_11 >= 4) {
                    value_13 = value_11;
                    while (1) {
                        value_14 = ((int64 (*)(int64, uint64, void *, uint64, uint64))dlopen_8)(dlopen_5, value_13,
                                                                                                &certificate_context_v1003, 0, 0);
                        value_15 = value_14;
                        if (value_14 >= 0)
                            break;
                        value_16 = 0;
                        log_printf_7eef0("web: sceHttpsLoadCert of %d roots: 0x%x", value_13, value_14);
                        dlopen_5 = (uint32)dlopen_9;
                        value_17 = value_13 >> 1;
                        if (value_13 >= 0x21)
                            value_17 = 32;
                        value_13 = value_17;
                        if (value_17 <= 3)
                            goto LABEL_38;
                    }
                    value_16 = value_13;
                } else {
                    value_16 = 0;
                    value_15 = -1;
                }
            LABEL_38:
                text_7 = ", MISSING";
                if (dlopen_8)
                    text_7 = &byte_a816a4;
                if ((uint32)value_11 < 0xD) {
                    dlopen_4 = dlopen_7;
                    value_3 = value_36;
                    text_11 = "-";
                } else {
                    dlopen_4 = dlopen_7;
                    value_3 = value_36;
                    text_8 = (char *)((JOIN128(http_long_4e4bc00, aWebHTrustRoots_0) - (uint64)http_long_4e4bc00) >> 64);
                    value_18 = 0;
                    do {
                        text_9 = text_8;
                        value_19 = value_18;
                        if (text_8 <= aWebHTrustRoots_0)
                            break;
                        --text_8;
                        --value_18;
                    } while (*(text_9 - 1) != 10);
                    if (*text_9 == 35) {
                        dlopen_6 = dlopen_7;
                        text_10 = text_7;
                        snprintf(s, 0x60u, "%.*s", -(value_19 + (text_9[1] == 32) + 1), &text_9[(text_9[1] == 32) + 1]);
                        text_7 = text_10;
                        dlopen_4 = dlopen_6;
                        value_3 = value_36;
                        text_11 = s;
                    } else {
                        text_11 = s;
                        strcpy(s, "?");
                    }
                }
                log_printf_7eef0("web: trust roots: %d of %d loaded (sceHttpsLoadCert 0x%x%s); #12 = %s", value_16, value_11, value_15,
                                 text_7, text_11);
                LOW32(value_20) = -1;
                if (dlopen_8) {
                    value_4 = value_34;
                    if (http_delete_template_v1003) {
                        value_21 = ((int64 (*)(uint64, uint64, int64)) * (&http_setup_functions_v1003 + 3))(value_34, value_35, 0x40000);
                        value_20 = value_21;
                        value_33 = 0;
                        if ((value_21 & 0x80000000) == 0 && (uint32)value_11 != 0) {
                            pointer_2 = 0;
                            value_33 = 0;
                            dlopen_9 = (uint32)value_11;
                            do {
                                value_22 = value_20;
                                value_23 = ((int64 (*)(int64, int64, char *, uint64, uint64))dlopen_8)(
                                    value_20, 1, (char *)&certificate_context_v1003 + 8 * (uint64)pointer_2, 0, 0);
                                if (value_23 < 0) {
                                    ++value_33;
                                    value_24 = value_23;
                                    text_12 = (char *)((JOIN128(http_data_4e4bb40[2 * (uint64)pointer_2], aWebHTrustRoots_0) -
                                                        http_data_4e4bb40[2 * (uint64)pointer_2]) >>
                                                       64);
                                    value_25 = 0;
                                    do {
                                        text_13 = text_12;
                                        value_26 = value_25;
                                        if (text_12 <= aWebHTrustRoots_0)
                                            break;
                                        --text_12;
                                        --value_25;
                                    } while (*(text_13 - 1) != 10);
                                    if (*text_13 == 35)
                                        snprintf(s, 0x60u, "%.*s", -(value_26 + (text_13[1] == 32) + 1), &text_13[(text_13[1] == 32) + 1]);
                                    else
                                        strcpy(s, "?");
                                    log_printf_7eef0("web: root #%d %s: REFUSED alone 0x%x", (uint32)pointer_2, s, value_24);
                                }
                                pointer_2 = (char *)pointer_2 + 1;
                                value_20 = value_22;
                            } while (pointer_2 != (void *)dlopen_9);
                        }
                        if ((int)value_20 >= 0) {
                            value_27 = http_delete_template_v1003(value_20);
                            log_printf_7eef0("web: roots tested one by one: %d of %d refused (context 0x%x, sceHttpTerm 0x%x)", value_33,
                                             value_11, value_20, value_27);
                            value_4 = value_34;
                            value_3 = value_36;
                            dlopen_4 = dlopen_7;
                            goto LABEL_66;
                        }
                        value_4 = value_34;
                        value_3 = value_36;
                        dlopen_4 = dlopen_7;
                    }
                } else {
                    value_4 = value_34;
                }
                log_printf_7eef0("web: roots not tested one by one (context 0x%x)", value_20);
            LABEL_66:
                current_net_memory_pool_id_v1003 = net_memory_pool_id_v1003;
                if (net_memory_pool_id_v1003 < 0) {
                    value_5 = -1;
                } else {
                    value_28 = http_request_functions_v1003((uint32)net_memory_pool_id_v1003,
                                                            "Mozilla/5.0 (Linux; Android 15; Pixel 9) AppleWebKit/537.36 (KHTML, like "
                                                            "Gecko) Chrome/140.0.0.0 Mobile Safari/537.36",
                                                            2, 1);
                    current_net_memory_pool_id_v1003 = net_memory_pool_id_v1003;
                    value_5 = value_28;
                }
                goto LABEL_69;
            }
            log_line_7ede0("web: a needed libSceHttp function is missing");
            http_version_setting_v1003 = 2;
            value_10 = 0;
        } else {
            http_version_setting_v1003 = 1;
            value_10 = 0;
        }
    LABEL_84:
        is_web_library_ready_v1003 = value_10;
    }
    pthread_mutex_unlock(&header_picture_lock_v1003);
    return (uint32)is_web_library_ready_v1003;
}
#endif

// Downloads one URL with redirects, headers and certificate checks.
int64 http_fetch_url_b23f0(const char *text_1, int64 arg_1, uint32 arg_2, uint32 *pointer_1, uint32 *pointer_2, uint8 *pointer_3,
                           uint64 arg_3, char *text_2, uint32 *pointer_4, uint32 *pointer_5, uint32 *pointer_6, int arg_4) {
    int value_1, value_3, sys_getaddrinfo_2, value_9, value_14, value_15, value_16, value_18, current_http_certificate_error_v1003,
        value_24, value_25, value_27, value_29, value_30;
    uint64 value_2, value_13, value_19, value_28;
    uint8 value_4;
    int64 value_5, value_12, value_17, value_20, result, value_23, value_26;
    char value_6, s;
    bool value_7;
    uint32 value_8, value_10, value_11, value_21, value_22, value_31;
    int128 wide_1, wide_2, wide_3;
    Vec256 vector_1;
    char *text_3;
    uint8 *pointer_7;
    char *text_4;
    char *p_s;
    uint32 *p_ptr;
    void *pointer_8;
    Vec256 *pointer_9;
    char buffer_1[2048];
    char buffer_2[3072];
    uint8 buffer_3[1023];
    char buffer_4[264];
    char *text_5;
    uint8 *pointer_10;
    uint32 *pointer_11;
    uint32 *pointer_12;
    void *ptr_;
    uint32 buffer_5[11];

    // Never set in the original either: leftovers of the registers.
    value_17 = 0;
    value_20 = 0;
    value_31 = arg_2;
    value_26 = arg_1;
    snprintf(&s, 0x400u, "%s", text_1);
    snprintf(text_2, 0x400u, "%s", text_1);
    *pointer_1 = 0;
    text_3 = "image/jpeg,image/png;q=0.9,*/*;q=0.1";
    pointer_11 = pointer_1;
    pointer_10 = pointer_3;
    pointer_7 = buffer_3;
    pointer_12 = pointer_2;
    *pointer_4 = 0;
    *pointer_2 = 0;
    *pointer_5 = 0;
    *pointer_3 = 0;
    if (!arg_4)
        text_3 = "text/html,application/xhtml+xml,text/plain;q=0.9,image/jpeg,image/png;q=0.8,*/*;q=0.5";
    value_1 = 0;
    text_5 = text_3;
LABEL_4:
    if (is_web_fetch_cancelled_v1003)
        return 4294967196LL;
    value_30 = value_1;
    text_4 = strstr(&s, "://");
    p_s = text_4 + 3;
    if (!text_4)
        p_s = &s;
    value_2 = strcspn(p_s, "/?#:");
    if (value_2 >= 0xFF)
        LOW32(value_2) = 255;
    value_3 = 0;
    snprintf(buffer_4, 0x100u, "%.*s", (uint32)value_2, p_s);
    if (!arg_4) {
        ptr_ = 0;
        wide_2 = 0u;
        memset(&vector_1, 0, sizeof(vector_1));
        *(uint64 *)&vector_1.m256_f32[1] = 0x100000002LL;
        sys_getaddrinfo_2 = sys_getaddrinfo(buffer_4, 0, &vector_1, &ptr_);
        if (ptr_)
            sys_freeaddrinfo(ptr_);
        LOW8(value_3) = sys_getaddrinfo_2 != 0;
        if (sys_getaddrinfo_2)
            log_printf_7eef0("web: %s: host not found (%d)");
    }
    value_4 = s;
    value_27 = value_3;
    value_5 = 0;
    if (s) {
        do {
            if ((uint8)(value_4 - 127) < 0xA2u || memchr("\"<>\\^`{|}", value_4, 0xAu)) {
                buffer_2[value_5] = 37;
                value_6 = a0123456789abcd_1[value_4 & 0xF];
                buffer_2[value_5 + 1] = a0123456789abcd_1[value_4 >> 4];
                buffer_2[value_5 + 2] = value_6;
                value_5 += 3;
            } else {
                buffer_2[value_5++] = value_4;
            }
            value_4 = *pointer_7;
            if (!*pointer_7)
                break;
            ++pointer_7;
        } while ((uint64)(value_5 + 4) < 0xC00);
    }
    buffer_2[value_5] = 0;
    value_29 = strncasecmp(&s, "https:", 6u);
    value_7 = value_29 != 0;
    clock_gettime(4, &vector_1);
    HIGH32(web_certificate_state_v1003) = 0;
    buffer_5[0] = 0;
    wide_3 = *(uint128 *)vector_1.m256_f32;
    value_8 = (*((int64(**)(uint64, char *, int64)) & http_request_functions_v1003 + 1))((uint32)http_context_id_v1003, buffer_2, 1);
    if ((value_8 & 0x80000000) != 0) {
    LABEL_68:
        *pointer_5 = value_8;
        log_printf_7eef0("web: request for %s refused 0x%x");
        return 0xFFFFFFFFLL;
    }
    while (1) {
        value_9 = ((long (*)())http_create_request_v1003)(value_8, 0, buffer_2, 0);
        value_10 = value_9;
        if (value_9 < 0) {
            http_delete_connection_v1003(value_8);
            value_8 = value_10;
            goto LABEL_68;
        }
        http_delete_request_v1003((uint32)value_9, 0);
        clock_gettime(4, &vector_1);
        value_11 = 1000;
        value_12 = 0x431BDE82D7B634DBLL;
        if ((uint64)pointer_6 > 1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL) {
            clock_gettime(4, &vector_1);
            value_12 = 0x431BDE82D7B634DBLL;
            value_13 = (uint64)pointer_6 - *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL + -1000 * *(uint64 *)vector_1.m256_f32;
            if (value_13 >= 0x2710)
                LOW32(value_13) = 10000;
            value_11 = 1000 * value_13;
        }
        if (http_option_function_b_v1003)
            ((long (*)())http_option_function_b_v1003)(value_10, value_11, 0x431BDE82D7B634DBLL);
        if (http_option_function_c_v1003)
            ((long (*)())http_option_function_c_v1003)(value_10, value_11, value_12);
        if (http_option_function_d_v1003)
            ((long (*)())http_option_function_d_v1003)(value_10, value_11, value_12);
        if (http_option_function_e_v1003)
            ((long (*)())http_option_function_e_v1003)(value_10, value_11, value_12);
        if (http_option_function_f_v1003)
            ((long (*)())http_option_function_f_v1003)(value_10, 1, value_12);
        if (http_option_function_g_v1003)
            ((long (*)())http_option_function_g_v1003)(value_10, 1, value_12);
        if (http_option_function_a_v1003) {
            http_option_function_a_v1003(value_10, "Accept", text_5, 0);
            http_option_function_a_v1003(value_10, "Accept-Language", "en-US,en;q=0.9,pl;q=0.8", 0);
        }
        web_fetch_connection_id_v1003 = value_10;
        http_certificate_error_v1003 = 0;
        web_redirect_value_v1003 = -1;
        if (has_certificate_thread_key_v1003)
            pthread_setspecific(certificate_thread_key_v1003, &http_certificate_error_v1003);
        if (http_option_function_i_v1003) {
            http_option_function_i_v1003(value_10, record_certificate_status_b73a0, &http_certificate_error_v1003);
            if (is_http_certificate_rejected_v1003)
                goto LABEL_47;
        LABEL_46:
            is_http_certificate_rejected_v1003 = 1;
            log_printf_7eef0("web: certificate state per request: sceHttpsSetSslCallback(request) 0x%x (else per thread)");
            goto LABEL_47;
        }
        if (!is_http_certificate_rejected_v1003)
            goto LABEL_46;
    LABEL_47:
        p_ptr = 0;
        value_14 = http_send_request_v1003(value_10, 0, 0);
        buffer_5[0] = 0;
        if (!value_14) {
            p_ptr = buffer_5;
            value_15 = ((long (*)())http_get_status_code_v1003)(value_10, buffer_5);
            *pointer_12 = buffer_5[0];
            if (value_15)
                goto LABEL_71;
            ptr_ = 0;
            value_28 = 0;
            value_18 = ((long (*)())AS(long, http_response_functions_v1003))(value_10, &ptr_, &value_28);
            pointer_8 = ptr_;
            if (value_18 == 0 && ptr_ != 0) {
                value_19 = value_28;
            } else {
                value_19 = 0;
                value_28 = 0;
            }
            find_header_value_b8290(ptr_, value_19, "Content-Type", pointer_10, arg_3);
            if (buffer_5[0] == 304 || (uint32)(buffer_5[0] - 300) >= 0x64) {
                value_21 = value_31;
                value_22 = 0;
                while (1) {
                    pointer_9 = (Vec256 *)(value_26 + value_22);
                    value_24 = ((long (*)())AS(long, (*(&http_response_functions_v1003 + 1))))(value_10, pointer_9, value_21 - value_22);
                    if (value_24 <= 0)
                        break;
                    value_22 += value_24;
                    if (!arg_4)
                        http_last_status_v1003 = value_22;
                    if (is_web_fetch_cancelled_v1003)
                        break;
                    pointer_9 = &vector_1;
                    clock_gettime(4, &vector_1);
                    value_23 = 0x431BDE82D7B634DBLL;
                    if (1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL > (uint64)pointer_6)
                        break;
                    value_21 = value_31;
                    if (value_22 >= value_31)
                        goto LABEL_94;
                }
                value_21 = value_31;
            LABEL_94:
                if (value_22 >= value_21) {
                    pointer_9 = &vector_1;
                    value_25 = ((long (*)())AS(long, (*(&http_response_functions_v1003 + 1))))(value_10, &vector_1, 1);
                    value_23 = (int64)pointer_4;
                    *pointer_4 = value_25 > 0;
                }
                web_fetch_connection_id_v1003 = -1;
                ((long (*)())AS(long, (*(&http_response_functions_v1003 + 3))))(value_10, pointer_9, value_23);
                http_delete_connection_v1003(value_8);
                result = 4294967196LL;
                if (!is_web_fetch_cancelled_v1003) {
                    if (value_24 >= 0 || value_22 != 0) {
                        if (value_24 < 0 ||
                            (clock_gettime(4, &vector_1), value_24) &&
                                1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL > (uint64)pointer_6)
                            *pointer_4 = 1;
                        *pointer_11 = value_22;
                        snprintf(text_2, 0x400u, "%s", &s);
                        return 0;
                    } else {
                        *pointer_5 = value_24;
                        clock_gettime(4, &vector_1);
                        return (1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL < (uint64)pointer_6) |
                               0xFFFFFFFC;
                    }
                }
            } else {
                find_header_value_b8290(pointer_8, value_19, "Location", &vector_1, 0x800u);
                web_fetch_connection_id_v1003 = -1;
                ((long (*)())AS(long, (*(&http_response_functions_v1003 + 3))))(value_10, value_19, value_20);
                http_delete_connection_v1003(value_8);
                if (!LOW8(vector_1.m256_f32[0]) || (uint32)((int64 (*)())resolve_link_url_b83e0)(&s)) {
                    *pointer_5 = buffer_5[0];
                    return 4294967293LL;
                } else {
                    snprintf(&s, 0x400u, "%s", buffer_1);
                    pointer_7 = buffer_3;
                    value_1 = value_30 + 1;
                    if (value_30 != 8)
                        goto LABEL_4;
                    return 4294967290LL;
                }
            }
            return result;
        }
        value_15 = value_14;
        value_16 = 0;
        if (is_web_certificate_unchecked_v1003 != 0 || value_7 || is_web_fetch_cancelled_v1003 ||
            value_15 != -2137657332 && http_certificate_error_v1003 != 32)
            goto LABEL_70;
        p_ptr = pointer_6;
        if (!(uint32)((int64 (*)())verify_server_certificate_b7410)(buffer_4))
            break;
        HIGH32(web_certificate_state_v1003) = 1;
        web_fetch_connection_id_v1003 = -1;
        ((long (*)())AS(long, (*(&http_response_functions_v1003 + 3))))(value_10, pointer_6, value_17);
        http_delete_connection_v1003(value_8);
        value_8 = (*((int64(**)(uint64, char *, int64)) & http_request_functions_v1003 + 1))((uint32)http_context_id_v1003, buffer_2, 1);
        value_7 = 1;
        if ((value_8 & 0x80000000) != 0)
            goto LABEL_68;
    }
    value_16 = buffer_5[0];
LABEL_70:
    *pointer_12 = value_16;
LABEL_71:
    wide_1 = 0x431BDE82D7B634DBuLL;
    LOW32(ptr_) = 0;
    LOW32(value_28) = 0;
    BYTE8(wide_1) = value_29 != 0 || http_certificate_hook_v1003 == 0;
    if (!BYTE8(wide_1)) {
        p_ptr = &ptr_;
        if (!(uint32)((long (*)())http_certificate_hook_v1003)(value_10, &ptr_, &value_28)) {
            p_ptr = buffer_2;
            log_printf_7eef0("web: %s: SSL error 0x%x detail 0x%x, the server sent %d certificates");
        }
    }
    web_fetch_connection_id_v1003 = -1;
    ((long (*)())AS(long, (*(&http_response_functions_v1003 + 3))))(value_10, p_ptr, *((uint64 *)&wide_1 + 1));
    http_delete_connection_v1003(value_8);
    *pointer_5 = value_15;
    clock_gettime(4, &vector_1);
    log_printf_7eef0("web: %s: send 0x%x (%s) after %d ms, hop %d, certificate %s 0x%x");
    result = 4294967196LL;
    if (!is_web_fetch_cancelled_v1003) {
        if (is_web_certificate_unchecked_v1003 | value_29)
            goto LABEL_76;
        current_http_certificate_error_v1003 = http_certificate_error_v1003;
        if (http_certificate_error_v1003) {
        LABEL_82:
            *pointer_5 = current_http_certificate_error_v1003;
            return 4294967291LL;
        }
        if (value_15 == -2137657332 || value_15 == -2143072160) {
            current_http_certificate_error_v1003 = value_15;
            goto LABEL_82;
        }
    LABEL_76:
        result = 4294967294LL;
        if (!(((value_15 & 0xFFFFF000) == -2143068160) | (uint8)value_27)) {
            clock_gettime(4, &vector_1);
            return (1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL >= (uint64)pointer_6 ||
                    value_15 == -2143088536) ^
                   0xFFFFFFFD;
        }
    }
    return result;
}

// Probably: callback that records certificate verification flags.
int64 record_certificate_status_b73a0(int64 arg_1, int64 arg_2, int64 arg_3, int64 arg_4, int64 arg_5) {
    int64 result;
    int value_1;
    bool value_2;
    void *pointer_1;

    if (arg_5 || has_certificate_thread_key_v1003 && (value_1 = arg_4, pointer_1 = pthread_getspecific(certificate_thread_key_v1003),
                                                      LOW32(arg_4) = value_1, (arg_5 = (int64)pointer_1) != 0)) {
        ++AT(uint32, arg_5, 8);
        result = 0;
        AT(uint32, arg_5, 12) = arg_4;
        if (!(uint32)arg_2)
            return result;
        *(uint32 *)arg_5 |= arg_2;
        if ((uint32)arg_2 == 32 && AT(uint32, arg_5, 20)) {
            AT(uint32, arg_5, 16) = 1;
            return result;
        }
        value_2 = AT(uint32, arg_5, 4) == 0;
    } else {
        value_2 = (uint32)arg_2 != 0;
    }
    return (uint32)-value_2;
}

extern Vec256 ymmword_4E7D4C0;

// Verifies a server's certificate chain against built in roots and caches the result.
int64 verify_server_certificate_b7410(char *s, char *text_1) {
    __int64 _CX;
    __int64 _AX;
    uint64 current_certificate_cache_count_v1003, value_2, value_7, value_8, value_12, value_13, value_15, value_16, value_17;
    int value_1, sys_getaddrinfo_2, value_4, value_5, value_6, value_18;
    int64 value_3, value_9, value_10, value_14, value_19;
    char value_11;
    Vec256 vector_1;
    char *text;
    char *text_2;
    char *current_certificate_cache_v1003;
    char *text_3;
    char *text_4;
    int128 wide_1; // rcx OVERLAPPED
    int value_20;
    uint64 value_21;
    uint64 value_22;
    uint64 value_23;
    uint64 value_24;
    uint64 value_25;
    int64 value_26;
    uint64 value_27;
    uint64 value_28;
    uint64 value_29;
    uint64 value_30;
    uint64 value_31;
    int value_32;
    int64 value_33;
    uint64 value_34;
    int64 value_35;
    uint64 value_36;
    uint8 *pointer_1;
    uint8 *pointer_2;
    char *text_5;
    int64 value_37;
    uint64 value_38;
    int64 certificate_chain_length_v1003_2;
    int64 value_39;
    int value_40;
    uint64 value_41;
    int64 value_42;
    char *text_6;
    char *text_7;
    char *text_8;
    int current_certificate_chain_count_v1003;
    int value_43;
    uint64 value_44;
    uint64 value_45;
    int128 wide_2; // rcx OVERLAPPED
    uint64 value_46;
    uint64 value_47;
    uint64 value_48;
    int64 value_49;
    char *text_9;
    char *text_10;
    int64 value_50;
    uint64 value_51;
    int value_52;
    uint32 value_53;
    char *text_11;
    int value_54;
    int64 value_55;
    char *text_12;
    int64 value_56;
    int value_57;
    void *malloc_thunk_2;
    void *pointer_3;
    int64 value_58;
    int64 value_59;
    int value_60;
    uint64 tp;
    uint64 tp_8;
    void *size;
    void *pointer_4;
    uint64 value_61;
    int16 value_62;
    char value_63;
    int128 wide_3;
    int64 value_64;
    int16 value_65;
    int16 value_66;
    char value_67;
    char value_68;
    char value_69;
    char value_70;
    int16 value_71;
    char value_72;
    uint8 dest[237];
    int value_73;
    int value_74;
    int value_75;
    char value_76;
    char value_77;
    int64 value_78;
    int128 wide_4;
    Vec256 vector_2;
    char sa[8];
    int64 value_79;
    char *text_13;
    uint8 buf[3];
    void *pointer_5;
    int128 optval;
    int64 value_80;
    void *src;
    void *n;
    int fd[2];
    uint64 value_81;
    char *haystack;
    void *ptr_;

    text = s;
    text_2 = text_1;
    pthread_mutex_lock(&certificate_lock_v1003);
    current_certificate_cache_count_v1003 = certificate_cache_count_v1003;
    if (certificate_cache_count_v1003 > 0) {
        haystack = text_1;
        value_1 = -1;
        current_certificate_cache_v1003 = certificate_cache_v1003;
        value_2 = 1;
        do {
            if (!strncmp(current_certificate_cache_v1003, s, 0x7Fu))
                value_1 = current_certificate_cache_v1003[128];
            if (value_2 >= current_certificate_cache_count_v1003)
                break;
            current_certificate_cache_v1003 += 129;
            ++value_2;
        } while (value_1 < 0);
        text_2 = haystack;
        text = s;
        if (value_1 >= 0)
            goto LABEL_109;
    }
    clock_gettime(4, &tp);
    text_3 = (char *)(1000 * tp + tp_8 / 0xF4240 + 8000);
    if (text_2 < text_3)
        text_3 = text_2;
    haystack = text_3;
    value_3 = time(0);
    pointer_5 = 0;
    wide_4 = 0u;
    memset(&vector_2, 0, sizeof(vector_2));
    *(uint64 *)((char *)&wide_4 + 4) = 0x100000002LL;
    snprintf(sa, 8u, "%d", 443);
    sys_getaddrinfo_2 = sys_getaddrinfo(text, sa, &wide_4, &pointer_5);
    if (pointer_5 == 0 || sys_getaddrinfo_2 != 0) {
        if (pointer_5)
            sys_freeaddrinfo(pointer_5);
        value_1 = -1;
        goto LABEL_107;
    }
    value_4 = socket(*((uint32 *)pointer_5 + 1), *((uint32 *)pointer_5 + 2), *((uint32 *)pointer_5 + 3));
    if (value_4 < 0) {
        value_1 = -1;
        goto LABEL_106;
    }
    value_5 = value_4;
    value_6 = connect(value_4, *((void **)pointer_5 + 4), *((uint32 *)pointer_5 + 4));
    LOW32(ptr_) = -1;
    if (value_6)
        goto LABEL_105;
    value_7 = strlen(text);
    if (value_7 >= 0x100)
        goto LABEL_105;
    value_79 = value_3;
    src = text;
    value_8 = value_7;
    value_9 = 13;
    value_10 = 0;
    *(uint16 *)((char *)&tp_8 + 1) = 771;
    do {
        clock_gettime(4, &optval);
        value_11 = value_9;
        value_9 += 77;
        *((uint8 *)&tp_8 + value_10 + 3) = ((1000LL * (uint64)optval + *((uint64 *)&optval + 1) / 0xF4240uLL) >> (value_10 & 7)) ^ value_11;
        ++value_10;
    } while (value_9 != 2477);
    value_62 = 0;
    value_63 = 24;
    value_64 = 0x35002F009D009C00LL;
    wide_3 = http_block_b4add0;
    value_65 = 1;
    value_66 = 0;
    value_67 = (uint16)(value_8 + 5) >> 8;
    value_68 = value_8 + 5;
    value_69 = (uint16)(value_8 + 3) >> 8;
    value_70 = value_8 + 3;
    value_71 = 0;
    value_72 = value_8;
    memcpy(dest, src, value_8);
    *(uint128 *)vector_1.m256i_i8 = http_block_b4adf0;
    vector_1.m256i_i64[2] = 0;
    vector_1.m256i_i64[3] = 0;
    text_4 = haystack;
    value_12 = 0;
    *(uint64 *)&dest[value_8] = 0x1700060008000A00LL;
    *(uint64 *)&dest[value_8 + 8] = 0x2000B001D001800LL;
    *(uint16 *)&dest[value_8 + 16] = 1;
    *(uint16 *)&dest[value_8 + 34] = 262;
    *(uint128 *)&dest[value_8 + 18] = http_block_b4adf0;
    _CX = value_8 + 45;
    *(uint16 *)((char *)&value_65 + 2) = __builtin_bswap16(_CX);
    *(uint16 *)((char *)&tp + 5) = 1;
    HIGH8(tp) = (uint16)(value_8 + 110) >> 8;
    LOW8(tp_8) = value_8 + 110;
    LOW16(tp) = 790;
    BYTE2(tp) = 1;
    *(uint64 *)fd = value_8 + 119;
    BYTE3(tp) = (uint16)(value_8 + 114) >> 8;
    BYTE4(tp) = value_8 + 114;
    while (1) {
        value_13 = *(uint64 *)fd - value_12;
        if (*(uint64 *)fd <= value_12)
            break;
        clock_gettime(4, &optval);
        if (1000LL * (uint64)optval + *((uint64 *)&optval + 1) / 0xF4240uLL < (uint64)text_4) {
            *(uint128 *)vector_1.m256i_i8 = block_ab7330;
            vector_1.m256i_i64[2] = 0;
            vector_1.m256i_i64[3] = 0;
            optval = block_ab7330;
            setsockopt(value_5, 0xFFFF, 4101, &optval, 0x10u);
            value_14 = send(value_5, (char *)&tp + value_12, value_13, 0);
            value_12 += value_14;
            if (value_14 > 0)
                continue;
        }
        text = (char *)src;
        goto LABEL_105;
    }
    fd[0] = value_5;
    value_81 = 0;
    LOW32(n) = 0;
    while (1) {
        value_15 = 0;
        while (value_15 <= 4) {
            clock_gettime(4, &tp);
            value_16 = 1000 * tp + tp_8 / 0xF4240;
            value_17 = (uint64)&haystack[-value_16];
            if ((uint64)haystack > value_16) {
                value_18 = fd[0];
                tp = (uint64)(((value_17 >> 3) * (uint128)0LL) >> 64) >> 4;
                tp_8 = 1000 * (value_17 - 1000 * tp);
                setsockopt(fd[0], 0xFFFF, 4102, &tp, 0x10u);
                value_19 = recv(value_18, &buf[value_15], 5 - value_15, 0);
                value_15 += value_19;
                if (value_19 > 0)
                    continue;
            }
            goto LABEL_104;
        }
        _AX = __builtin_bswap16(*(uint16 *)((char *)&buf + 3));
        *((uint64 *)&wide_1 + 1) = _AX;
        if ((uint32)_AX - 20001 < 0xFFFFB1E0)
            goto LABEL_104;
        if (buf[0] == 22)
            break;
        if (buf[0] == 21) {
            value_43 = fd[0];
            value_44 = 2;
            LOW32(optval) = 0;
            if (_AX < 4uLL)
                value_44 = _AX;
            value_45 = 0;
            *((uint64 *)&wide_2 + 1) = &tp;
            do {
                if (value_44 <= value_45)
                    break;
                clock_gettime(4, *((void **)&wide_2 + 1));
                value_46 = 1000 * tp + tp_8 / 0xF4240;
                value_47 = (uint64)&haystack[-value_46];
                if ((uint64)haystack <= value_46)
                    break;
                value_48 = value_47 >> 3;
                wide_2 = 0u;
                tp = (uint64)((*(int128 *)((char *)&wide_2 - 8) * (uint128)0LL) >> 64) >> 4;
                tp_8 = 1000 * (value_47 - 1000 * tp);
                setsockopt(value_43, 0xFFFF, 4102, 0, 0x10u);
                value_49 = recv(value_43, (char *)&optval + value_45, value_44 - value_45, 0);
                value_45 += value_49;
            } while (value_49 > 0);
            goto LABEL_104;
        }
        value_20 = fd[0];
        value_21 = 0;
        while (1) {
            value_22 = *((uint64 *)&wide_1 + 1) - value_21;
            if (*((uint64 *)&wide_1 + 1) <= value_21)
                break;
            clock_gettime(4, &optval);
            value_23 = 1000 * optval + *((uint64 *)&optval + 1) / 0xF4240uLL;
            value_24 = (uint64)&haystack[-value_23];
            if ((uint64)haystack > value_23) {
                value_25 = value_24 >> 3;
                wide_1 = 0u;
                *(uint64 *)&optval = (uint64)((*(int128 *)((char *)&wide_1 - 8) * (uint128)0LL) >> 64) >> 4;
                *((uint64 *)&optval + 1) = 1000 * (value_24 - 1000 * optval);
                setsockopt(value_20, 0xFFFF, 4102, &optval, 0x10u);
                value_26 = recv(value_20, (char *)&tp + value_21, value_22, 0);
                value_21 += value_26;
                if (value_26 > 0)
                    continue;
            }
            goto LABEL_104;
        }
    LABEL_52:
        LOW32(n) = (uint32)n + 1;
        if ((uint32)n == 64)
            goto LABEL_104;
    }
    text_13 = (char *)(_AX + value_81);
    if ((uint64)text_13 > 0x13880)
        goto LABEL_104;
    value_27 = 0;
    value_81 += (uint64)certificate_chain_data_v1003;
    while (1) {
        value_28 = *((uint64 *)&wide_1 + 1) - value_27;
        if (*((uint64 *)&wide_1 + 1) <= value_27)
            break;
        clock_gettime(4, &tp);
        value_29 = 1000 * tp + tp_8 / 0xF4240;
        value_30 = (uint64)&haystack[-value_29];
        if ((uint64)haystack > value_29) {
            value_31 = value_30 >> 3;
            wide_1 = 0u;
            value_32 = fd[0];
            tp = (uint64)((*(int128 *)((char *)&wide_1 - 8) * (uint128)0LL) >> 64) >> 4;
            tp_8 = 1000 * (value_30 - 1000 * tp);
            setsockopt(fd[0], 0xFFFF, 4102, &tp, 0x10u);
            value_33 = recv(value_32, (void *)(value_81 + value_27), value_28, 0);
            value_27 += value_33;
            if (value_33 > 0)
                continue;
        }
        goto LABEL_104;
    }
    if ((uint64)text_13 < 4) {
    LABEL_51:
        value_81 = (uint64)text_13;
        goto LABEL_52;
    }
    value_34 = 4;
    value_35 = 0;
    while (1) {
        value_36 = (certificate_chain_data_v1003[value_35 + 1] << 16) | (certificate_chain_data_v1003[value_35 + 2] << 8) |
                   (uint64)certificate_chain_data_v1003[value_35 + 3];
        if (value_36 + value_34 > (uint64)text_13)
            goto LABEL_51;
        pointer_1 = &certificate_chain_data_v1003[value_35];
        if (certificate_chain_data_v1003[value_35] == 11)
            break;
        value_34 = value_35 + value_36 + 8;
        value_35 += value_36 + 4;
        if (value_34 > (uint64)text_13)
            goto LABEL_51;
    }
    if ((uint32)value_36 < 3)
        goto LABEL_104;
    text_13 = (char *)((pointer_1[4] << 16) | (pointer_1[5] << 8) | (uint64)pointer_1[6]);
    if ((uint64)text_13 < 3)
        goto LABEL_104;
    pointer_2 = pointer_1 + 4;
    text_5 = (uint8 *)(0x1LL + 2);
    value_37 = 6;
    value_38 = 0;
    certificate_chain_length_v1003_2 = 0;
    value_39 = 0;
    do {
        n = (void *)certificate_chain_length_v1003_2;
        value_40 = (uint8)text_5[(uint64)pointer_2 + 1];
        value_81 = value_38;
        value_41 = ((uint8)text_5[(uint64)pointer_2] << 16) | (uint32)(value_40 << 8) | (uint64)(uint8)text_5[(uint64)pointer_2 + 2];
        haystack = (char *)(value_41 + value_37);
        if (value_41 + value_37 > value_36)
            goto LABEL_104;
        value_42 = value_41 + value_39;
        if (value_41 + value_39 > 0x18000)
            goto LABEL_104;
        text_6 = (char *)&http_data_4e4e370 + value_39;
        memcpy(text_6, &pointer_2[value_37], value_41);
        certificate_chain_length_v1003_2 = (int64)n;
        text_5 = haystack;
        *(uint64 *)((char *)&http_data_4e66370 + (uint64)n) = text_6;
        text_7 = (char *)value_81;
        *(uint64 *)((char *)&certificate_name_buffer_v1003 + certificate_chain_length_v1003_2) = value_41;
        text_8 = text_7 + 1;
        if (text_5 > text_13)
            break;
        value_37 = (int64)(text_5 + 3);
        certificate_chain_length_v1003_2 += 8;
        value_39 = value_42;
        value_38 = (uint64)(text_7 + 1);
    } while ((uint64)text_7 < 0xB);
    current_certificate_chain_count_v1003 = certificate_chain_count_v1003;
    if (certificate_chain_count_v1003)
        goto LABEL_99;
    certificate_chain_length_v1003_2 = (uint32)certificate_chain_length_v1003;
    current_certificate_chain_count_v1003 = 1;
    LOW32(ptr_) = certificate_chain_length_v1003;
    if (certificate_chain_length_v1003 > 159)
        goto LABEL_98;
    haystack = aWebHTrustRoots_0;
    while (2) {
        text_9 = strstr(haystack, "-----BEGIN CERTIFICATE-----");
        if (text_9) {
            text_10 = text_9;
            haystack = strstr(text_9, "-----END CERTIFICATE-----");
            if (haystack) {
                if (!http_byte_4e7d5c0) {
                    vector_1 = v256_pcmpeqd(vector_1, vector_1);
                    value_50 = 0;
                    http_block_4e7d5a0 = (Vec256)vector_1;
                    http_block_4e7d580 = (Vec256)vector_1;
                    http_block_4e7d560 = (Vec256)vector_1;
                    http_block_4e7d540 = (Vec256)vector_1;
                    http_block_4e7d520 = (Vec256)vector_1;
                    http_block_4e7d500 = (Vec256)vector_1;
                    http_block_4e7d4e0 = (Vec256)vector_1;
                    certificate_byte_table_v1003 = (Vec256)vector_1;
                    do {
                        certificate_chain_length_v1003_2 = (uint8)aAbcdefghijklmn_1[value_50];
                        *((uint8 *)ymmword_4E7D4C0.m256_f32 + certificate_chain_length_v1003_2) = value_50++;
                    } while (value_50 != 64);
                    http_byte_4e7d5c0 = 1;
                }
                if (haystack != text_10 + 27) {
                    value_51 = 0;
                    certificate_chain_length_v1003_2 = 27;
                    value_52 = 0;
                    value_53 = 0;
                    text_11 = (char *)(haystack - text_10);
                    do {
                        value_54 = *((char *)ymmword_4E7D4C0.m256_f32 + (uint8)text_10[certificate_chain_length_v1003_2]);
                        if (value_54 >= 0) {
                            value_53 = value_54 | (value_53 << 6);
                            if (value_52 < 2) {
                                value_52 += 6;
                            } else {
                                if (value_51 > 0xFFF)
                                    goto LABEL_73;
                                value_52 -= 2;
                                http_data_4e7c4c0[value_51++] = value_53 >> value_52;
                            }
                        }
                        ++certificate_chain_length_v1003_2;
                    } while (text_11 != (char *)certificate_chain_length_v1003_2);
                    if (value_51 >= 0x21) {
                        *(uint128 *)vector_1.m256i_i8 = 0u;
                        vector_1.m256i_i64[2] = 0;
                        vector_1.m256i_i64[3] = 0;
                        value_80 = 0;
                        optval = 0u;
                        library_171f30(&tp, append_to_buffer_b8a10, &optval);
                        ((long (*)())library_1725b0)(&tp, http_data_4e7c4c0, value_51);
                        value_55 = optval;
                        if (value_73 != 0 || value_76 == 0 || (uint64)optval == 0)
                            goto LABEL_72;
                        *(uint128 *)vector_1.m256i_i8 = 0u;
                        vector_1.m256i_i64[2] = 0;
                        vector_1.m256i_i64[3] = 0;
                        text_12 = (char *)&http_data_4e79cb0 + 64 * (int64)(int)ptr_;
                        value_56 = *((uint64 *)&optval + 1);
                        *((uint128 *)text_12 + 2) = 0u;
                        *((uint128 *)text_12 + 3) = *(uint128 *)&vector_1.m256i_u64[2];
                        *((uint128 *)text_12 + 1) = 0u;
                        *((uint128 *)text_12 + 2) = *(uint128 *)&vector_1.m256i_u64[2];
                        *(uint64 *)text_12 = value_55;
                        *((uint64 *)text_12 + 1) = value_56;
                        *((uint32 *)text_12 + 4) = value_77 != 0;
                        value_57 = (uint8)tp;
                        text_12[24] = tp;
                        if (value_57 == 2) {
                            value_81 = (uint64)pointer_4;
                            ptr_ = malloc_thunk(pointer_4);
                            if (!ptr_)
                                goto LABEL_72;
                            memcpy(ptr_, size, value_81);
                            certificate_chain_length_v1003_2 = 40;
                            *((uint32 *)text_12 + 8) = tp_8;
                            value_58 = 48;
                        LABEL_96:
                            *(uint64 *)&text_12[certificate_chain_length_v1003_2] = ptr_;
                            *(uint64 *)&text_12[value_58] = value_81;
                            LOW32(ptr_) = ++certificate_chain_length_v1003;
                        } else {
                            if (value_57 == 1) {
                                n = size;
                                malloc_thunk_2 = malloc_thunk(size);
                                value_81 = value_61;
                                ptr_ = malloc_thunk(value_61);
                                if (malloc_thunk_2 != 0 && ptr_ != 0) {
                                    pointer_3 = n;
                                    memcpy(malloc_thunk_2, (void *)tp_8, n);
                                    memcpy(ptr_, pointer_4, value_81);
                                    *((uint64 *)text_12 + 4) = malloc_thunk_2;
                                    *((uint64 *)text_12 + 5) = pointer_3;
                                    value_58 = 56;
                                    certificate_chain_length_v1003_2 = 48;
                                    goto LABEL_96;
                                }
                                free_thunk(malloc_thunk_2);
                                free_thunk(ptr_);
                            }
                        LABEL_72:
                            free_thunk(value_55);
                            LOW32(ptr_) = certificate_chain_length_v1003;
                        }
                    }
                }
            LABEL_73:
                haystack += 25;
                if ((int)ptr_ >= 160)
                    break;
                continue;
            }
        }
        break;
    }
    current_certificate_chain_count_v1003 = 2 * ((int)ptr_ > 0) - 1;
LABEL_98:
    certificate_chain_count_v1003 = current_certificate_chain_count_v1003;
LABEL_99:
    if (current_certificate_chain_count_v1003 < 0) {
        LOW32(ptr_) = 0;
    } else {
        sub_173940(&tp, &http_data_4e79cb0, certificate_chain_length_v1003, certificate_chain_length_v1003_2);
        value_74 = 719528;
        value_75 = 0;
        value_78 = 0;
        (*(void (**)(uint64 *, void *))(tp + 8))(&tp, src);
        value_59 = 0;
        do {
            (*(void (**)(uint64 *, uint64))(tp + 16))(&tp, *(uint32 *)((char *)&certificate_name_buffer_v1003 + value_59));
            (*(void (**)(uint64 *, uint64, uint64))(tp + 24))(&tp, *(uint64 *)((char *)&http_data_4e66370 + value_59),
                                                              *(uint64 *)((char *)&certificate_name_buffer_v1003 + value_59));
            (*(void (**)(uint64 *))(tp + 32))(&tp);
            value_59 += 8;
            --text_8;
        } while (text_8);
        LOW32(ptr_) = (*(int64(**)(uint64 *))(tp + 40))(&tp) == 0;
    }
LABEL_104:
    text = (char *)src;
    value_5 = fd[0];
LABEL_105:
    close(value_5);
    value_1 = (int)ptr_;
LABEL_106:
    sys_freeaddrinfo(pointer_5);
LABEL_107:
    log_printf_7eef0("web: own TLS verify of %s: %s");
    if (value_1 >= 0 && certificate_cache_count_v1003 < 32) {
        snprintf(&certificate_cache_v1003[128 * (int64)certificate_cache_count_v1003 + certificate_cache_count_v1003], 0x80u, "%s", text);
        value_60 = certificate_cache_count_v1003 + 1;
        certificate_cache_v1003[129 * certificate_cache_count_v1003 + 128] = value_1;
        certificate_cache_count_v1003 = value_60;
    }
LABEL_109:
    pthread_mutex_unlock(&certificate_lock_v1003);
    return value_1 > 0;
}

// Copies the value of a named line from a header block.
int find_header_value_b8290(int64 arg_1, uint64 arg_2, const char *text, uint8 *pointer_1, uint64 arg_3) {
    uint64 value_1, value_2, value_3, value_4, value_5, value_6, value_7, value_10, value_11;
    int value_8, value_9;
    uint8 *dest;

    value_1 = strlen(text);
    dest = pointer_1;
    *pointer_1 = 0;
    if (arg_2) {
        value_2 = 0;
        value_3 = value_1;
        value_4 = 0;
        while (1) {
            value_5 = value_2 + 1;
            if (arg_2 > value_2 + 1)
                value_5 = arg_2;
            while (AT(uint8, arg_1, value_4) != 10) {
                if (value_5 == ++value_4) {
                    value_4 = value_5;
                    break;
                }
            }
            LOW32(value_1) = value_4 - value_2;
            if (value_4 - value_2 > value_3) {
                LOW32(value_1) = strncasecmp((char *)(arg_1 + value_2), text, value_3);
                if (!(uint32)value_1) {
                    value_6 = value_3 + value_2;
                    if (AT(uint8, arg_1, value_6) == 58)
                        break;
                }
            }
            value_2 = ++value_4;
            if (value_4 >= arg_2)
                return value_1;
        }
        value_7 = value_6 + 1;
        if (value_6 + 1 < value_4) {
            value_6 = value_4 - 1;
            do {
                value_8 = AT(uint8, arg_1, value_7);
                if (value_8 != 32 && value_8 != 9) {
                    value_6 = value_7 - 1;
                    goto LABEL_19;
                }
                ++value_7;
            } while (value_7 < value_4);
            value_7 = value_4;
        }
    LABEL_19:
        if (value_4 > value_7) {
            while (1) {
                value_9 = *(uint8 *)(arg_1 + value_4 - 1);
                if (value_9 != 32 && value_9 != 13)
                    break;
                if (--value_4 <= value_7) {
                    value_4 = value_7;
                    break;
                }
            }
        }
        value_10 = arg_3 + value_6;
        if (value_4 - value_7 < arg_3)
            value_10 = value_4;
        value_11 = value_10 - value_7;
        LOW32(value_1) = (uint32)memcpy(dest, (void *)(value_7 + arg_1), value_11);
        dest[value_11] = 0;
    }
    return value_1;
}

extern Vec256 ymmword_4DF0B58;

// Downloads an address over HTTP or HTTPS into a buffer and reports failures.
void *download_url_body(char *text_1, int arg_1, int *pointer_1, uint32 *pointer_2) {
    int http_request, http_request_2, value_2, value_3, value_8, value_9;
    bool value_1;
    uint32 value_4;
    int value_5;
    char value_6;
    int64 value_7, value_10, value_11;
    uint64 value_12;
    uint32 *malloc_thunk_2;
    void *malloc_thunk_3;
    uint32 *pointer_3;
    int *pointer_4;
    uint32 *pointer_5;
    char *text_2;
    char *text_3;
    char *text_4;
    char *text;
    char *text_5;
    char *text_6;
    void *result;
    char *text_7;
    char *text_8;
    uint64 tp[1025];
    uint64 buffer_1[2];
    char *haystack;
    void *ptr_;

    haystack = text_1;
    clock_gettime(4, tp);
    value_11 = tp[0];
    value_12 = (0x431BDE82D7B634DBLL * (uint128)tp[1]) >> 64;
    malloc_thunk_2 = (uint32 *)malloc_thunk(41024);
    malloc_thunk_3 = (void *)malloc_thunk((uint32)arg_1);
    pointer_3 = pointer_2;
    *pointer_1 = 0;
    *pointer_2 = 0;
    if (malloc_thunk_3 == 0 || malloc_thunk_2 == 0)
        goto LABEL_49;
    ptr_ = malloc_thunk_3;
    pointer_4 = pointer_1;
    pointer_5 = pointer_3;
    http_request = open_http_request_d8090(malloc_thunk_2, haystack, tp, pointer_3, &http_data_52002cc);
    if (http_request) {
        text_2 = haystack;
        http_request_2 = http_request;
        text_3 = strstr(haystack, "://");
        text_4 = text_3 + 3;
        value_1 = text_3 == 0;
        value_2 = http_int_52002d0;
        if (value_1)
            text_4 = text_2;
        ++http_int_52002d0;
        if (value_2 > 19)
            goto LABEL_48;
        value_3 = strcspn(text_4, "/?");
        if (is_web_library_ready_v1003) {
            value_4 = http_request_2 - 2;
            if (value_4 > 2)
                text = "network";
            else
                text = (char *)http_data_b4cf0c + http_data_b4cf0c[value_4];
        } else {
            text = "HTTP library not started";
        }
        value_9 = malloc_thunk_2[10254];
        if (value_9 <= -2143080353) {
            switch (value_9) {
            case -2143088541:
                text_6 = "network";
                break;
            case -2143088540:
                text_6 = "bad response";
                break;
            case -2143088536:
                text_6 = "timeout";
                break;
            case -2143088525:
                text_6 = "response headers too large";
                break;
            case -2143088523:
                text_6 = "SSL";
                break;
            case -2143088512:
                text_6 = "aborted";
                break;
            default:
                goto LABEL_41;
            }
            goto LABEL_45;
        }
        if (value_9 > -2143072160) {
            if (value_9 == -2143072159) {
                text_6 = "HTTPS handshake";
                goto LABEL_45;
            }
            if (value_9 == -2137657332) {
                text_6 = "SSL unknown CA";
                goto LABEL_45;
            }
        } else {
            if (value_9 == -2143080352) {
                text_6 = "invalid URL";
                goto LABEL_45;
            }
            if (value_9 == -2143072160) {
                text_6 = "HTTPS certificate";
            LABEL_45:
                text_8 = ", our roots trusted it (retried)";
                if (!malloc_thunk_2[10253])
                    text_8 = &byte_a816a4;
                log_printf_7eef0("vi2gether: avatar not downloaded from %.*s: %s, system 0x%x (%s), certificate check 0x%x%s, HTTP %d",
                                 value_3, text_4, text, value_9, text_6, malloc_thunk_2[10248], text_8, *pointer_5);
            LABEL_48:
                malloc_thunk_3 = ptr_;
            LABEL_49:
                free_thunk(malloc_thunk_3);
                free_thunk(malloc_thunk_2);
                return 0;
            }
        }
    LABEL_41:
        text_7 = "?";
        if ((value_9 & 0xFFFF0000) == 0x80950000)
            text_7 = "SSL";
        text_6 = "DNS";
        if ((value_9 & 0xFFFFF000) != 0x80436000)
            text_6 = text_7;
        goto LABEL_45;
    }
    value_12 >>= 18;
    value_5 = 0;
    while (1) {
        text_5 = (char *)buffer_1;
        clock_gettime(4, buffer_1);
        value_6 = 1;
        value_7 = 0x431BDE82D7B634DBLL;
        if (buffer_1[1] / 0xF4240uLL - value_12 + 1000 * (buffer_1[0] - value_11) > 0x3A97)
            break;
        if ((*malloc_thunk_2 & 0x80000000) != 0) {
            ++malloc_thunk_2[2];
            malloc_thunk_2[4] = -1;
            break;
        }
        text_5 = (char *)ptr_ + (uint32)value_5;
        value_8 = (*(int64(**)(uint64, char *, uint64)) & ymmword_4DF0B58.m256_f32[2])(*malloc_thunk_2, text_5, arg_1 - value_5);
        ++malloc_thunk_2[2];
        malloc_thunk_2[4] = value_8;
        if (value_8 <= 0)
            break;
        malloc_thunk_2[3] += value_8;
        value_5 += value_8;
        if (value_5 >= arg_1) {
            value_6 = 0;
            break;
        }
    }
    value_10 = *malloc_thunk_2;
    *malloc_thunk_2 = -1;
    if ((int)value_10 >= 0) {
        (*(void (**)(int64, char *, int64))&ymmword_4DF0B58.m256_f32[6])(value_10, text_5, value_7);
        http_delete_connection_v1003(malloc_thunk_2[1]);
    }
    free_thunk(malloc_thunk_2);
    if (((uint8)value_6 & (value_5 > 0)) != 0) {
        result = ptr_;
        *pointer_4 = value_5;
        return result;
    }
    free_thunk(ptr_);
    return 0;
}

extern _UNKNOWN loc_A032;
extern _UNKNOWN loc_A035;
extern _UNKNOWN loc_A029;

// Opens a web request with certificate checks and follows redirects.
int64 open_http_request_d8090(uint32 *pointer_1, char *text_1, char *text_2, uint32 *pointer_2, uint32 *pointer_3) {
    int value_1, value_2, value_5, value_7, value_10, value_11, value_12, value_14, value_15, value_17, value_20, value_21, value_22,
        value_23;
    int value_24, value_25, value_26, value_27;
    uint8 value_3;
    int64 value_4, value_18, result;
    uint32 value_6, value_8, value_16;
    int128 wide_1;
    uint64 value_9, value_13;
    bool value_19;
    uint32 *pointer_4;
    uint32 *pointer_5;
    uint64 *pointer_6;
    uint8 *pointer_7;
    uint32 *pointer_8;
    uint32 *pointer_9;
    char *text_3;
    void *pointer_10;
    uint8 *pointer_11;
    void *pointer_12;
    char *text;
    char *text_4;
    uint64 tp[33];
    uint32 *pointer_13;
    char *text_5;
    void *src;
    uint32 *pointer_14;
    void *pointer_15;
    void *pointer;
    uint32 *pointer_16;
    char *s;
    uint8 buffer_1[20];
    void *dest;

    pointer_16 = pointer_3;
    *pointer_1 = -1;
    *pointer_2 = 0;
    pointer_1[10254] = 0;
    if (!(uint32)init_web_libraries_b1990()) {
        pointer_1[10254] = http_version_setting_v1003;
        return 1;
    }
    pointer_14 = pointer_2;
    if (text_2 != text_1)
        snprintf(text_2, 0x2000u, "%s", text_1);
    pointer_4 = pointer_1 + 10248;
    pointer_5 = pointer_1 + 8;
    value_1 = 0;
    pointer_13 = pointer_1;
    dest = text_2;
    text_5 = text_2 + 1;
    pointer_15 = pointer_1 + 8200;
    s = text_2 + 8;
    pointer = pointer_1 + 10248;
    src = pointer_1 + 6152;
    while (2) {
        value_24 = value_1;
        value_2 = strncasecmp(text_2, "https:", 6u);
        value_25 = value_2;
        value_26 = 0;
        *((uint64 *)pointer_4 + 2) = 0;
        LOW8(value_2) = value_2 == 0;
        *(uint128 *)pointer_4 = 0u;
        value_27 = value_2;
        while (1) {
            value_3 = *text_2;
            if (value_3) {
                pointer_7 = (uint8 *)text_5;
                value_4 = 0;
                do {
                    if ((uint8)(value_3 - 127) < 0xA2u || memchr("\"<>\\^`{|}", value_3, 0xAu)) {
                        *((uint8 *)pointer_5 + value_4) = 37;
                        *((uint8 *)pointer_5 + value_4 + 1) = a0123456789abcd_1[value_3 >> 4];
                        *((uint8 *)pointer_5 + value_4 + 2) = a0123456789abcd_1[value_3 & 0xF];
                        value_4 += 3;
                    } else {
                        *((uint8 *)pointer_5 + value_4++) = value_3;
                    }
                    value_3 = *pointer_7;
                    if (!*pointer_7)
                        break;
                    ++pointer_7;
                } while ((uint64)(value_4 + 4) < 0x6000);
            } else {
                value_4 = 0;
            }
            *((uint8 *)pointer_5 + value_4) = 0;
            value_5 =
                (*((int64(**)(uint64, uint32 *, int64)) & http_request_functions_v1003 + 1))((uint32)http_context_id_v1003, pointer_5, 1);
            pointer_8 = pointer_13;
            value_6 = value_5;
            if (value_5 < 0) {
                value_8 = value_5;
            LABEL_60:
                pointer_8[10254] = value_8;
                return 4;
            }
            value_7 = ((long (*)())http_create_request_v1003)((uint32)value_5, 0, pointer_5, 0);
            value_8 = value_7;
            if (value_7 < 0) {
                http_delete_connection_v1003(value_6);
                goto LABEL_60;
            }
            http_delete_request_v1003((uint32)value_7, 0);
            if (http_option_function_b_v1003)
                ((long (*)())http_option_function_b_v1003)(value_8, 8000000);
            pointer_9 = pointer;
            if (http_option_function_c_v1003)
                ((long (*)())http_option_function_c_v1003)(value_8, 8000000);
            if (http_option_function_d_v1003)
                ((long (*)())http_option_function_d_v1003)(value_8, 8000000);
            if (http_option_function_e_v1003)
                ((long (*)())http_option_function_e_v1003)(value_8, 8000000);
            if (http_option_function_a_v1003)
                http_option_function_a_v1003(value_8, "Accept", "*/*", 0);
            pointer_8[1] = value_6;
            *pointer_8 = value_8;
            *((uint64 *)pointer_8 + 1) = 0;
            pointer_8[4] = 0;
            clock_gettime(4, tp);
            *(uint64 *)&wide_1 = tp[1] >> 3;
            *((uint64 *)&wide_1 + 1) = 0;
            *(uint64 *)algn_18 = 1000000LL * tp[0] + ((uint64)((wide_1 * (uint128)0LL) >> 64) >> 4);
            if (has_certificate_thread_key_v1003)
                pthread_setspecific(certificate_thread_key_v1003, pointer_9);
            if (http_option_function_i_v1003) {
                http_option_function_i_v1003(value_8, record_certificate_status_b73a0, pointer_9);
                if (is_http_certificate_rejected_v1003)
                    goto LABEL_33;
            LABEL_32:
                is_http_certificate_rejected_v1003 = 1;
                log_printf_7eef0("web: certificate state per request: sceHttpsSetSslCallback(request) 0x%x (else per thread)");
                goto LABEL_33;
            }
            if (!is_http_certificate_rejected_v1003)
                goto LABEL_32;
        LABEL_33:
            value_9 = 0;
            value_10 = http_send_request_v1003(value_8, 0, 0);
            value_26 = 0;
            if (!value_10)
                break;
            value_11 = value_10;
            if ((value_27 & 1) == 0 || *pointer_16 || value_10 != -2137657332 && *pointer_9 != 32)
                goto LABEL_62;
            text_3 = s;
            value_27 = value_8;
            value_12 = value_10;
            value_13 = strcspn(s, "/?#:");
            if (value_13 >= 0xFF)
                LOW32(value_13) = 255;
            snprintf((char *)tp, 0x100u, "%.*s", (uint32)value_13, text_3);
            clock_gettime(4, buffer_1);
            value_9 = 1000LL * *(uint64 *)buffer_1 + *(uint64 *)&buffer_1[8] / 0xF4240uLL + 8000;
            if (!(uint32)((int64 (*)())verify_server_certificate_b7410)((char *)tp)) {
                value_11 = value_12;
                value_8 = value_27;
                goto LABEL_62;
            }
            *(uint32 *)0x0LL = -1;
            ((void (*)(int64, uint64))AS(long, *(&http_response_functions_v1003 + 3)))(220563784, value_9);
            http_delete_connection_v1003(*(uint32 *)((char *)0x1LL + 3));
            pointer_6 = pointer;
            text_2 = (char *)dest;
            value_27 = 0;
            *(uint128 *)pointer = 0u;
            pointer_6[2] = 0;
            *(uint32 *)((char *)&loc_A032 + 2) = 1;
        }
        value_9 = (uint64)&value_26;
        value_14 = ((long (*)())http_get_status_code_v1003)(value_8, &value_26);
        if (value_14) {
            value_11 = value_14;
        LABEL_62:
            if (*pointer_16)
                goto LABEL_63;
            value_22 = 1;
            LOW32(tp[0]) = 0;
            *(uint32 *)buffer_1 = 0;
            if (value_25 == 0 && http_certificate_hook_v1003 != 0) {
                value_9 = (uint64)tp;
                value_22 = ((long (*)())http_certificate_hook_v1003)(value_8, tp, buffer_1);
            }
            *(uint32 *)0x0LL = -1;
            ((void (*)(int64, uint64))AS(long, *(&http_response_functions_v1003 + 3)))(220563784, value_9);
            http_delete_connection_v1003(*(uint32 *)((char *)0x1LL + 3));
            *(uint32 *)((char *)&loc_A035 + 3) = value_11;
            value_23 = strcspn(s, "/?") + 8;
            if (value_11 <= -2143080353) {
                switch (value_11) {
                case -2143088541:
                    text = "network";
                    break;
                case -2143088540:
                    text = "bad response";
                    break;
                case -2143088536:
                    text = "timeout";
                    break;
                case -2143088525:
                    text = "response headers too large";
                    break;
                case -2143088523:
                    text = "SSL";
                    break;
                case -2143088512:
                    text = "aborted";
                    break;
                default:
                    goto LABEL_83;
                }
                goto LABEL_87;
            }
            if (value_11 > -2143072160) {
                if (value_11 == -2143072159) {
                    text = "HTTPS handshake";
                    goto LABEL_87;
                }
                if (value_11 == -2137657332) {
                    text = "SSL unknown CA";
                    goto LABEL_87;
                }
            } else {
                if (value_11 == -2143080352) {
                    text = "invalid URL";
                    goto LABEL_87;
                }
                if (value_11 == -2143072160) {
                    text = "HTTPS certificate";
                LABEL_87:
                    log_tv_message_947f0("http: %.*s: 0x%x (%s), SSL error 0x%x detail 0x%x (0x%x), callback saw 0x%x, %d certificates",
                                         value_23, (char *)dest, value_11, text, LOW32(tp[0]), *(uint32 *)buffer_1, value_22,
                                         (*(uint32 *)0xA020LL), *(uint32 *)((char *)&loc_A029 + 3));
                    result = 1;
                    if (!value_25) {
                        result = 3;
                        if ((uint32)(value_11 + 2143072160) >= 2 && value_11 != -2137657332)
                            return 2 * (uint32)((value_11 & 0xFFFF0000) == -2137718784) + 1;
                    }
                    return result;
                }
            }
        LABEL_83:
            text_4 = "?";
            text = "DNS";
            if ((value_11 & 0xFFFF0000) == 0x80950000)
                text_4 = "SSL";
            if ((value_11 & 0xFFFFF000) != 0x80436000)
                text = text_4;
            goto LABEL_87;
        }
        if (*(uint32 *)((char *)((uint32 *)0xA02FLL) + 1)) {
            value_9 = (uint32)strcspn(s, "/?") + 8;
            log_tv_message_947f0("http: %.*s: certificate verified by our roots", value_9, (char *)dest);
        }
        pointer_10 = src;
        if (*pointer_16) {
        LABEL_63:
            *(uint32 *)0x0LL = -1;
            ((void (*)(int64, uint64))AS(long, *(&http_response_functions_v1003 + 3)))(220563784, value_9);
            http_delete_connection_v1003(*(uint32 *)((char *)0x1LL + 3));
            return 4294967196LL;
        }
        value_15 = value_26;
        *pointer_14 = value_26;
        value_16 = value_15 - 300;
        if (value_15 == 304 || value_16 > 0x63) {
            result = 0;
            if (value_16 > 0xFFFFFF9B)
                return result;
            *(uint32 *)0x0LL = -1;
            ((void (*)(int64, uint64))AS(long, *(&http_response_functions_v1003 + 3)))(220563784, value_9);
            http_delete_connection_v1003(*(uint32 *)((char *)0x1LL + 3));
            return 2;
        }
        tp[0] = 0;
        *(uint64 *)buffer_1 = 0;
        value_17 = ((long (*)())AS(long, http_response_functions_v1003))(value_8, tp, buffer_1);
        if (value_17 == 0 && tp[0] != 0) {
            value_18 = *(uint64 *)buffer_1;
        } else {
            value_18 = 0;
            *(uint64 *)buffer_1 = 0;
        }
        pointer_11 = pointer_15;
        text_2 = (char *)dest;
        find_header_value_b8290(tp[0], value_18, "Location", pointer_15, 0x2000);
        *(uint32 *)0x0LL = -1;
        ((void (*)(int64, int64))AS(long, *(&http_response_functions_v1003 + 3)))(220563784, value_18);
        http_delete_connection_v1003(*(uint32 *)((char *)0x1LL + 3));
        value_19 = *pointer_11 == 0;
        pointer_12 = pointer_11;
        value_20 = value_24;
        if (value_19 || (uint32)resolve_redirect_url(text_2, pointer_12, pointer_10))
            return 2;
        memcpy(text_2, pointer_10, 0x2000u);
        value_21 = value_20;
        pointer_4 = pointer;
        result = 2;
        value_1 = value_21 + 1;
        if (value_1 != 7)
            continue;
        return result;
    }
}

// Turns a redirect location, absolute or relative, into a full address.
int64 resolve_redirect_url(char *s1, const char *src, char *dest) {
    int value_1;
    uint64 value_2, value_3, value_4, value_5, value_6, value_8, value_9, value_10, value_12, value_13, value_14, value_15, value_17,
        value_18;
    int64 result;
    bool value_7, value_11;
    int64 value_16;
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
    char *text_12;
    char *text_13;
    char *desta;
    char *text_14;

    while (1) {
        value_1 = *(uint8 *)src;
        if (value_1 != 32 && value_1 != 9)
            break;
        ++src;
    }
    value_2 = strlen(src);
    if (value_2) {
        value_3 = value_2;
        while (src[value_3 - 1] <= 0x20u) {
            if (!--value_3)
                goto LABEL_9;
        }
    } else {
    LABEL_9:
        value_3 = 0;
    }
    if (!strncasecmp(src, "http://", 7u) || !strncasecmp(src, "https://", 8u)) {
        result = 0xFFFFFFFFLL;
        if (value_3 <= 0x1FFF) {
            memcpy(dest, src, value_3);
            dest[value_3] = 0;
            return 0;
        }
    } else {
        text_1 = strstr(s1, "://");
        result = 0xFFFFFFFFLL;
        text_14 = text_1;
        if (text_1) {
            if (strncasecmp(s1, "http://", 7u) && strncasecmp(s1, "https://", 8u))
                return 0xFFFFFFFFLL;
            desta = dest;
            value_4 = strcspn(text_14 + 3, "/?#");
            text_2 = &text_14[value_4 + 3];
            value_17 = value_4;
            value_5 = strcspn(text_2, "?#");
            if (value_1 == 47) {
                result = 0xFFFFFFFFLL;
                text_4 = s1;
                value_7 = 0;
                value_8 = src[1] == 47 ? text_14 - s1 + 1 : text_2 - s1;
            } else {
                value_6 = value_5;
                text_3 = &text_2[value_5];
                result = 0xFFFFFFFFLL;
                if (value_1 == 63) {
                    text_4 = s1;
                    value_7 = 0;
                    value_8 = text_3 - s1;
                } else {
                    value_9 = -3LL - value_6;
                    do {
                        value_10 = value_9;
                        if (text_3 <= text_2)
                            break;
                        value_11 = *--text_3 == 47;
                        ++value_9;
                    } while (!value_11);
                    text_4 = s1;
                    value_8 = &text_14[value_17] - s1 - value_10;
                    if ((value_1 | 0x10) != 0x3F && value_10 == -3) {
                        value_8 = text_2 - s1;
                        value_7 = *text_2 != 47;
                    } else {
                        value_7 = 0;
                    }
                }
            }
            if (value_8 + value_3 + value_7 <= 0x1FFF) {
                memcpy(desta, text_4, value_8);
                if (value_7)
                    desta[value_8++] = 47;
                text_5 = &desta[value_8];
                memcpy(text_5, src, value_3);
                text_5[value_3] = 0;
                text_6 = strstr(desta, "://");
                value_12 = strcspn(text_6 + 3, "/?#");
                result = 0;
                if (text_6[value_12 + 3] == 47) {
                    text_7 = &text_6[value_12 + 3];
                    value_13 = strcspn(text_7, "?#");
                    text_8 = &text_7[value_13];
                    value_14 = value_13;
                    value_15 = strlen(&text_7[value_13]);
                    if (!value_14)
                        goto LABEL_58;
                    text_9 = text_7;
                    text_10 = text_7;
                    value_18 = value_15;
                    while (1) {
                        text_11 = text_9 + 1;
                        text_12 = text_9;
                        text_9 = text_11;
                        if (text_11 < text_8) {
                            text_9 = text_11;
                            do {
                                if (*text_9 == 47)
                                    break;
                                ++text_9;
                            } while (text_9 < text_8);
                        }
                        value_16 = text_9 - text_12;
                        if (text_9 - text_12 == 3) {
                            if (*text_11 == 46 && text_12[2] == 46) {
                                do {
                                    if (text_10 <= text_7) {
                                        text_13 = text_10;
                                        if (text_9 != text_8)
                                            goto LABEL_54;
                                        goto LABEL_56;
                                    }
                                    value_11 = *(text_10 - 1) == 47;
                                    text_13 = --text_10;
                                } while (!value_11);
                                if (text_9 != text_8) {
                                LABEL_54:
                                    text_10 = text_13;
                                    goto LABEL_39;
                                }
                            LABEL_56:
                                *text_13 = 47;
                                text_10 = text_13 + 1;
                                goto LABEL_39;
                            }
                        } else if (value_16 == 2 && *text_11 == 46) {
                            if (text_9 == text_8)
                                *text_10++ = 47;
                            goto LABEL_39;
                        }
                        memmove(text_10, text_12, text_9 - text_12);
                        text_10 += value_16;
                    LABEL_39:
                        if (text_9 >= text_8) {
                            value_15 = value_18;
                            if (text_10 == text_7) {
                            LABEL_58:
                                *text_7 = 47;
                                text_10 = text_7 + 1;
                            }
                            memmove(text_10, text_8, value_15 + 1);
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return result;
}
