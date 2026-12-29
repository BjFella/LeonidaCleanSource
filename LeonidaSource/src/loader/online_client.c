// ============================================================================
//  Online Client
//  The online session: connection, state, menu pages and the data shared with
//  the menu in the game.
//
//  In this file:
//    Connecting                                   8
//    Sessions                                     8
//    Menu Status                                  8
//    Online Menu Pages                            7
//    Menu Box Access                              8
//    Event Queues                                 4
//    Shared Ring                                  7
//    Built Again For Game 1.003.001               52
// ============================================================================

#include "functions.h"

// ============================================================================
//  Connecting
// ============================================================================

// Leaves the online and realtime sessions when the helper stops.
int64 stop_online_services(void) {
    int64 result;

    if (is_online_enabled) {
        leave_realtime_session("helper stops");
        result = shutdown_online_client("helper stops");
        is_online_enabled = 0;
    }
    return result;
}

extern Vec256 ymmword_36C1300;
extern Vec256 ymmword_36C1320;

// Clears the session and reports why the server connection failed.
int64 handle_server_failure(int arg_1, uint32 arg_2) {
    char value_1;
    char *text;

    value_1 = arg_2;
    if ((uint32)arg_1 > 0x17)
        text = "?";
    else
        text = online_client_pointer_a36280[arg_1];
    log_printf("vi2gether: server failed (%s)", text);
    is_online_connected = 0;
    if ((online_session_status & 0xFFFFFFFD) == 1) {
        memset(&session_member_slots, 0, 0x800u);
        session_member_count = 0;
        memset(&session_member_table, 0, 0x810u);
        has_roster_sequence = 0;
        own_session_member_id = 0;
        roster_entry_count = 0;
        session_player_counts = 0;
        session_voice_state = 0;
        online_session_status = 0;
    }
    if ((uint8)session_phase) {
        finish_session_rejoin(-arg_1, value_1);
    } else {
        BYTE2(ymmword_36C1300.m256_f32[5]) = arg_1;
        BYTE2(ymmword_36C1320.m256_f32[5]) = value_1;
    }
    return (int64)close_online_connection();
}

// Probably: resolves the server address and starts the chosen transport to it.
int64 start_server_transport(int arg_1) {
    __int64 _EAX;
    __int64 _AX;
    int value_1, value_2, value_3;
    int64 newthread;
    uint32 *pointer_1;
    uint32 *pointer_2;
    uint64 attr[11];

    if (arg_1 == 2) {
        LOW16(_EAX) = 20227;
        goto LABEL_6;
    }
    if (arg_1 == 1) {
        if (tunnel_server_port) {
            LOW16(_EAX) = __ROL2__(tunnel_server_port, 8);
            goto LABEL_6;
        }
        return 0;
    }
    HIGH32(attr[6]) = 16;
    *(uint128 *)&attr[3] = online_client_block_ab9370;
    if (is_tunnel_thread_started) {
        _EAX = is_tunnel_thread_started;
        if (tunnel_active_generation != tunnel_generation)
            goto LABEL_23;
        if (is_tunnel_thread_started) {
            is_tunnel_thread_started = 0;
            atomic_increment(&tunnel_generation);
        }
    }
    pointer_1 = calloc(1u, 0x146B0u);
    if (!pointer_1)
        return 0;
    pointer_2 = pointer_1;
    pointer_1[3] = -1;
    clock_gettime(4, &attr[1]);
    *((uint64 *)pointer_2 + 5) = 1000LL * attr[1] + attr[2] / 0xF4240uLL + 7000;
    pointer_2[44] = 443;
    strcpy((char *)pointer_2 + 48, "v2g.goodfeelings.cc");
    value_1 = socket(2, 2, 0);
    pointer_2[2] = value_1;
    if (value_1 < 0) {
    LABEL_21:
        free_thunk(pointer_2);
        return 0;
    }
    value_2 = value_1;
    if (bind(value_1, &attr[3], 0x10u) || getsockname(value_2, &attr[3], (char *)&attr[6] + 4)) {
    LABEL_20:
        close(value_2);
        goto LABEL_21;
    }
    *pointer_2 = atomic_increment(&tunnel_generation);
    pthread_attr_init(attr);
    pthread_attr_setdetachstate(attr, 1);
    pthread_attr_setstacksize(attr, 0x40000u);
    value_3 = pthread_create(&newthread, attr, (void *(*)(void *))websocket_tunnel_thread, pointer_2);
    pthread_attr_destroy(attr);
    if (value_3) {
        value_2 = pointer_2[2];
        goto LABEL_20;
    }
    _AX = __builtin_bswap16(*(uint16 *)((char *)&attr + 26));
    _EAX = (uint16)_EAX;
    is_tunnel_thread_started = (uint16)_EAX;
LABEL_23:
    if (_EAX) {
        if (arg_1 == 3) {
            addr = tunnel_server_address;
            *(uint16 *)&online_client_data_36c1532 = __builtin_bswap16(_AX);
            LOW8(online_server_index) = 3;
            online_client_data_36c1534 = 16777343;
            return 1;
        }
    LABEL_6:
        if (is_tunnel_thread_started) {
            is_tunnel_thread_started = 0;
            atomic_increment(&tunnel_generation);
        }
        addr = tunnel_server_address;
        *(uint16 *)&online_client_data_36c1532 = __builtin_bswap16(_AX);
        LOW8(online_server_index) = arg_1;
        return 1;
    }
    return 0;
}

extern Vec256 ymmword_36C15DC;
extern Vec256 ymmword_36C15FC;
extern Vec256 ymmword_36C1300;

// Closes the socket and clears all connection state.
void *close_online_connection(void) {
    int64 value_1;
    void *result;

    if (online_server_socket >= 0)
        close(online_server_socket);
    if (is_tunnel_thread_started) {
        is_tunnel_thread_started = 0;
        atomic_increment(&tunnel_generation);
    }
    value_1 = 0;
    online_server_socket = -1;
    is_online_connected = 0;
    LOW32(online_session_status) = 0;
    LOW32(session_request_state) = 0;
    LOW16(online_session_id) = 0;
    HIGH32(online_session_id) = 0;
    online_ping_ms = -1;
    online_session_private_key = 0;
    online_client_byte_36c155d = 0;
    online_client_byte_36c155e = 0;
    online_client_byte_36c155f = 0;
    online_client_byte_36c1560 = 0;
    online_client_byte_36c1561 = 0;
    online_client_byte_36c1562 = 0;
    online_client_byte_36c1563 = 0;
    online_client_byte_36c1564 = 0;
    online_client_byte_36c1565 = 0;
    online_client_byte_36c1566 = 0;
    online_client_byte_36c1567 = 0;
    online_client_byte_36c1568 = 0;
    online_client_byte_36c1569 = 0;
    online_client_byte_36c156a = 0;
    online_client_byte_36c156b = 0;
    online_client_byte_36c156c = 0;
    online_client_byte_36c156d = 0;
    online_client_byte_36c156e = 0;
    online_client_byte_36c156f = 0;
    online_client_byte_36c1570 = 0;
    online_client_byte_36c1571 = 0;
    online_client_byte_36c1572 = 0;
    online_client_byte_36c1573 = 0;
    online_client_byte_36c1574 = 0;
    online_client_byte_36c1575 = 0;
    online_client_byte_36c1576 = 0;
    online_client_byte_36c1577 = 0;
    online_client_byte_36c1578 = 0;
    online_client_byte_36c1579 = 0;
    online_client_byte_36c157a = 0;
    online_client_byte_36c157b = 0;
    *(uint128 *)ymmword_36C15DC.m256_f32 = 0u;
    *(uint128 *)&ymmword_36C15DC.m256_f32[4] = 0u;
    *(uint128 *)ymmword_36C15FC.m256_f32 = 0u;
    *(uint128 *)&ymmword_36C15FC.m256_f32[4] = 0u;
    do {
        *((uint8 *)&online_box_address + value_1 + 124) = 0;
        ++value_1;
    } while (value_1 != 96);
    online_client_short_36c1678 = 0;
    online_client_short_36c167a = 0;
    online_client_byte_36c167c = 0;
    online_client_byte_36c167d = 0;
    online_client_byte_36c167e = 0;
    online_client_byte_36c167f = 0;
    online_client_byte_36c1680 = 0;
    online_client_byte_36c1681 = 0;
    online_client_byte_36c1682 = 0;
    online_client_byte_36c1683 = 0;
    online_client_byte_36c1684 = 0;
    online_client_byte_36c1685 = 0;
    online_client_byte_36c1686 = 0;
    online_client_byte_36c1687 = 0;
    online_client_byte_36c1688 = 0;
    online_client_byte_36c1689 = 0;
    online_client_byte_36c168a = 0;
    online_client_byte_36c168b = 0;
    online_client_byte_36c168c = 0;
    online_client_byte_36c168d = 0;
    online_client_byte_36c168e = 0;
    online_client_byte_36c168f = 0;
    online_client_byte_36c1690 = 0;
    online_client_byte_36c1691 = 0;
    online_client_byte_36c1692 = 0;
    online_client_byte_36c1693 = 0;
    online_client_byte_36c1694 = 0;
    online_client_byte_36c1695 = 0;
    online_client_byte_36c1696 = 0;
    online_client_byte_36c1697 = 0;
    online_client_byte_36c1698 = 0;
    online_client_byte_36c1699 = 0;
    online_client_byte_36c169a = 0;
    online_client_byte_36c169b = 0;
    online_client_byte_36c169c = 0;
    online_client_byte_36c169d = 0;
    online_client_byte_36c169e = 0;
    online_client_byte_36c169f = 0;
    online_client_byte_36c16a0 = 0;
    online_client_byte_36c16a1 = 0;
    online_client_byte_36c16a2 = 0;
    online_client_byte_36c16a3 = 0;
    online_client_byte_36c16a4 = 0;
    online_client_byte_36c16a5 = 0;
    online_client_byte_36c16a6 = 0;
    online_client_byte_36c16a7 = 0;
    online_client_byte_36c16a8 = 0;
    online_client_byte_36c16a9 = 0;
    online_client_byte_36c16aa = 0;
    online_client_byte_36c16ab = 0;
    memset(&session_member_slots, 0, 0x800u);
    session_member_count = 0;
    result = memset(&session_member_table, 0, 0x810u);
    BYTE2(ymmword_36C1300.m256_f32[1]) &= ~8u;
    *(int64 *)((char *)&online_session_status + 4) = 0;
    own_session_member_id = 0;
    roster_entry_count = 0;
    session_player_counts = 0;
    session_voice_state = 0;
    return result;
}

extern _UNKNOWN _SI;

// Thread that carries the online traffic over a secure web socket.
// clang-format off
void * websocket_tunnel_thread(uint32 *pointer_1)
{
  __int64 _R14;
  __int64 _RCX;
  __int64 _RAX;
  int64 value_1, value_11, value_13, value_14, value_15, value_16, value_19, value_20, value_24, value_28, value_29, value_30, i, value_32;
  int64 value_35, value_36, value_40, value_43, value_44, j;
  int value_2, value_6, value_7, value_8, br_ssl_client_reset_2, value_10, value_12, engine_current_state, value_45;
  uint64 value_3, value_17, value_18, value_21, value_23, value_31, value_33, value_34;
  bool value_4, value_9;
  char value_5, engine_current_state_2, value_26, engine_current_state_3, value_41;
  uint8 value_22;
  int64 value_25;
  uint32 value_27, value_37, value_38, value_39, value_42;
  Vec256 vector_1;
  int128 wide_1;
  uint32 *pointer_2;
  char *text_1;
  void *engine_sendrec_buf;
  void *engine_recvapp_buf;
  uint32 *pointer_3;
  char *text_2;
  char *text_3;
  char *text_4;
  void *engine_sendapp_buf;
  char *text_5;
  char *text_6;
  void *engine_recvrec_buf;
  char *text_7;
  char *text_8;
  char *text;
  char *text_9;
  char s[8];
  void *addr;
  void *buf;
  int64 value_46;
  int optval;
  int value_47;
  int optlen;
  uint32 fds;
  int fds_4;
  void *src;
  void *ptr_;
  void *dest;
  int64 oldlenp;
  uint64 value_48;
  int value_49;
  char *text_10;
  uint8 oldval[32];
  int value_50;
  char value_51;
  char value_52;
  char value_53;
  char value_54;
  char value_55;
  char value_56;
  char value_57;
  char value_58;
  char value_59;
  char value_60;
  char value_61;
  char value_62;
  uint32 *pointer_4;
  bool value_63;

  pointer_2 = pointer_1;
  oldlenp = 48;
  LOW32(value_1) = 0;
  *(uint64 *)vector_1.m256_f32 = 0x2500000001LL;
  value_2 = sysctl(&vector_1, 2u, oldval, &oldlenp, 0, 0);
  value_4 = 1;
  pointer_4 = pointer_1;
  if ( !value_2 && oldlenp == 48 )
  {
    ptr_ = 0;
    optval = 1;
    value_49 = 0;
    value_47 = 0x10000;
    optlen = 4;
    memset(&vector_1, 0, sizeof(vector_1));
    wide_1 = 0u;
    *(uint64 *)&vector_1.m256_f32[1] = 0x100000002LL;
    snprintf(s, 8u, "%d", pointer_1[44]);
    text_10 = (char *)(pointer_1 + 12);
    if ( !(uint32)sys_getaddrinfo(pointer_1 + 12, s, &vector_1, &ptr_) )
    {
      if ( ptr_ )
      {
        value_5 = 0;
        value_6 = socket(2, 1, 0);
        pointer_1[3] = value_6;
        if ( value_6 >= 0 )
        {
          setsockopt(value_6, 6, 1, &optval, 4u);
          setsockopt(pointer_1[3], 0xFFFF, 2048, &optval, 4u);
          setsockopt(pointer_1[3], 0xFFFF, 4097, &value_47, 4u);
          value_7 = pointer_1[3];
          value_5 = 0;
          value_8 = fcntl(value_7, 3, 0, 0.0);
          fcntl(value_7, 4, value_8 | 4u);
          value_4 = 1;
          if ( connect(pointer_1[3], *((void **)ptr_ + 4), *((uint32 *)ptr_ + 4)) )
          {
            if ( *__error() == 36 )
            {
              value_5 = 0;
            }
            else
            {
              value_5 = 1;
              value_49 = 1;
            }
          }
        }
        sys_freeaddrinfo(ptr_);
        value_3 = (uint64)pointer_4;
        value_9 = ((uint8)value_5 | ((pointer_4[3] & 0x80000000) != 0)) == 0;
        pointer_2 = pointer_4;
        if ( value_9 )
        {
          fds = pointer_4[3];
          fds_4 = 4;
          do
          {
            if ( *pointer_4 != tunnel_generation )
              break;
            clock_gettime(4, &oldlenp);
            value_3 = (uint64)pointer_4;
            if ( 1000 * oldlenp + value_48 / 0xF4240 >= *((uint64 *)pointer_4 + 5) )
              break;
          }
          while ( !poll(&fds, 1u, 100) );
          pointer_2 = pointer_4;
          LOW32(value_1) = 0;
          value_4 = 1;
          if ( (fds_4 & 0x40000) != 0 && !getsockopt(pointer_4[3], 0xFFFF, 4103, &value_49, &optlen) && !value_49 )
          {
            pointer_2[1] = value_50 | 1;
            br_ssl_client_init_full((int64)(pointer_2 + 46), (int64)(pointer_2 + 976), 0, 0);
            *((uint64 *)pointer_2 + 885) = &online_client_data_a36240;
            *((uint64 *)pointer_2 + 445) = pointer_2 + 1770;
            br_ssl_engine_set_buffers_bidi((int64)(pointer_2 + 46), (int64)(pointer_2 + 2066), 0x819Au, 1);
            br_ssl_engine_inject_entropy((int64)(pointer_2 + 46), oldval, 32);
            text_1 = text_10;
            br_ssl_client_reset_2 = br_ssl_client_reset(pointer_2 + 46, (int)text_10, 0);
            value_10 = snprintf(
                    (char *)pointer_2 + 41442,
                    0x8000u,
                    "GET /play HTTP/1.1\r\n"
                    "Host: %s\r\n"
                    "Upgrade: websocket\r\n"
                    "Connection: Upgrade\r\n"
                    "Sec-WebSocket-Key: dmkyZ2V0aGVyLWNvbnNvbGU=\r\n"
                    "Sec-WebSocket-Version: 13\r\n"
                    "User-Agent: Leonida\r\n"
                    "\r\n",
                    text_1);
            value_4 = br_ssl_client_reset_2 == 0;
            *((uint64 *)pointer_2 + 10451) = value_10;
          }
        }
      }
    }
  }
  memset(oldval, 0, sizeof(oldval));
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
  if ( value_4 || *pointer_2 != tunnel_generation )
    goto LABEL_115;
  value_11 = (int64)(pointer_2 + 46);
  value_1 = 0;
  value_63 = 0;
  buf = (char *)pointer_2 + 82402;
  dest = (char *)0x121E2LL + (uint64)pointer_2;
  addr = (void *)(pointer_2 + 5);
  text_10 = (char *)(pointer_2 + 46);
  src = (char *)pointer_2 + 41442;
  do
  {
    value_46 = value_1;
    do
    {
      engine_current_state = br_ssl_engine_current_state(value_11);
      if ( engine_current_state == 1 )
        goto LABEL_114;
      engine_current_state_2 = engine_current_state;
      value_12 = 0;
      if ( (engine_current_state & 2) != 0 )
      {
        value_13 = (int64)text_10;
        engine_sendrec_buf = (void *)br_ssl_engine_sendrec_buf(text_10, &vector_1);
        value_14 = send(pointer_2[3], engine_sendrec_buf, *(uint64 *)vector_1.m256_f32, 0);
        if ( value_14 <= 0 )
        {
          if ( *__error() != 35 && *__error() != 35 && *__error() != 4 )
            goto LABEL_114;
        }
        else
        {
          br_ssl_engine_sendrec_ack(value_13, value_14);
          value_12 = 1;
        }
      }
      if ( (engine_current_state_2 & 0x10) == 0 )
        goto LABEL_79;
      value_15 = (int64)text_10;
      engine_recvapp_buf = (void *)br_ssl_engine_recvapp_buf(text_10, &vector_1);
      value_16 = *(uint64 *)((char *)0x146A0LL + (uint64)pointer_2);
      value_17 = 0x2000 - value_16;
      if ( *(uint64 *)vector_1.m256_f32 < (uint64)(0x2000 - value_16) )
        value_17 = *(uint64 *)vector_1.m256_f32;
      *(uint64 *)vector_1.m256_f32 = value_17;
      memcpy((char *)dest + value_16, engine_recvapp_buf, value_17);
      *(uint64 *)((char *)0x146A0LL + (uint64)pointer_2) += value_17;
      br_ssl_engine_recvapp_ack(value_15, value_17);
      value_18 = *(uint64 *)((char *)0x146A0LL + (uint64)pointer_2);
      if ( pointer_2[4] )
      {
        value_19 = 0;
      }
      else
      {
        if ( value_18 - 4 > 0x1FFB )
        {
LABEL_43:
          value_12 = 1;
          if ( value_18 <= 0x1FFF )
            goto LABEL_79;
          goto LABEL_114;
        }
        pointer_3 = dest;
        value_19 = 4;
        value_3 = *(uint64 *)((char *)0x146A0LL + (uint64)pointer_2);
        while ( *pointer_3 != 168626701 )
        {
          pointer_3 = (uint32 *)((char *)pointer_3 + 1);
          --value_3;
          ++value_19;
          if ( value_3 <= 3 )
            goto LABEL_43;
        }
        if ( value_18 < 0xC || (value_3 = *(uint64 *)dest ^ 0x312E312F50545448LL | *((uint32 *)dest + 2) ^ 0x31303120LL) != 0 )
        {
          text_8 = &byte_a816a4;
          if ( value_18 >= 0xC )
            text_8 = (char *)dest;
          log_printf("vi2gether: secure web: the server answered '%.12s'", text_8, value_3);
LABEL_114:
          LOW32(value_1) = value_46;
          value_4 = value_63;
          goto LABEL_115;
        }
        pointer_2[4] = 1;
      }
      value_3 = value_18 - value_19;
      if ( value_18 - value_19 < 2 )
        goto LABEL_78;
      while ( 1 )
      {
        value_20 = 2;
        _R14 = (char *)dest + value_19;
        value_21 = *((uint8 *)dest + value_19 + 1) & 0x7F;
        if ( value_21 == 126 )
        {
          if ( value_3 < 4 )
            goto LABEL_77;
          __asm { movbe   si, [r14+2] }
          if ( _SI > 0x1000u )
            goto LABEL_114;
          value_21 = _SI;
          value_20 = 4;
        }
        if ( *((char *)dest + value_19 + 1) < 0 )
          goto LABEL_114;
        value_22 = *((uint8 *)dest + value_19) & 0xF;
        if ( value_22 == 8 )
          goto LABEL_114;
        value_23 = value_20 + value_21;
        if ( value_3 < value_20 + value_21 )
          break;
        if ( value_22 != 9 )
        {
          if ( value_22 <= 2u )
          {
            if ( value_22 )
            {
              value_29 = 0;
              *(uint64 *)((char *)0x146A8LL + (uint64)pointer_4) = 0;
            }
            else
            {
              value_29 = *(uint64 *)((char *)0x146A8LL + (uint64)pointer_4);
            }
            if ( value_29 + value_21 >= 0x4B1 )
            {
              *(uint64 *)((char *)0x146A8LL + (uint64)pointer_4) = value_29 + value_21;
            }
            else
            {
              memcpy((char *)buf + value_29, &((char *)_R14)[value_20], value_21);
              value_31 = *(uint64 *)((char *)0x146A8LL + (uint64)pointer_4) + value_21;
              *(uint64 *)((char *)0x146A8LL + (uint64)pointer_4) = value_31;
              if ( *(_QWORD *)(_R14) < 0 && value_31 <= 0x4B0 && *((uint16 *)pointer_4 + 11) )
                sendto(pointer_4[2], buf, value_31, 0, addr, 0x10u);
            }
          }
          goto LABEL_46;
        }
        value_24 = *((uint64 *)pointer_4 + 10451);
        value_25 = value_21 >= 0x7E;
        if ( value_24 + value_21 + 2 * value_25 + 6 <= 0x8000 )
        {
          text_2 = (char *)src + value_24;
          value_26 = 126;
          value_27 = pointer_4[1] ^ (pointer_4[1] << 13) ^ ((pointer_4[1] ^ (pointer_4[1] << 13)) >> 17) ^ (32 * (pointer_4[1] ^ (pointer_4[1] << 13) ^ ((pointer_4[1] ^ (pointer_4[1] << 13)) >> 17)));
          if ( value_21 < 0x7E )
            value_26 = value_21;
          pointer_4[1] = value_27;
          LOW32(oldlenp) = value_27;
          *text_2 = -118;
          text_2[1] = value_26 | 0x80;
          if ( value_21 < 0x7E )
          {
            AT(uint32, text_2, 2) = value_27;
            value_28 = 2;
            if ( value_21 )
              goto LABEL_64;
          }
          else
          {
            text_2[2] = BYTE1(value_21);
            text_2[3] = value_21;
            *((uint32 *)text_2 + 1) = value_27;
            value_28 = 4;
LABEL_64:
            value_30 = (int64)&text_2[value_28 + 4];
            text_3 = &((char *)_R14)[value_20];
            for ( i = 0; i != value_21; ++i )
              AT(uint8, value_30, i) = text_3[i] ^ *((uint8 *)&oldlenp + (i & 3));
          }
          *((uint64 *)pointer_4 + 10451) += value_21 + 2 * value_25 + 6;
        }
LABEL_46:
        value_19 += value_23;
        pointer_2 = pointer_4;
        value_18 = *(uint64 *)((char *)0x146A0LL + (uint64)pointer_4);
        value_3 = value_18 - value_19;
        if ( value_18 - value_19 <= 1 )
          goto LABEL_77;
      }
      pointer_2 = pointer_4;
LABEL_77:
      value_3 = value_18 - value_19;
LABEL_78:
      text_4 = (char *)dest;
      *(uint64 *)((char *)0x146A0LL + (uint64)pointer_2) = value_3;
      memmove(text_4, &text_4[value_19], value_3);
      value_12 = 1;
LABEL_79:
      if ( (engine_current_state_2 & 8) != 0 && *((uint64 *)pointer_2 + 10451) )
      {
        value_32 = (int64)text_10;
        engine_sendapp_buf = (void *)br_ssl_engine_sendapp_buf(text_10, &vector_1);
        value_33 = *((uint64 *)pointer_2 + 10451);
        text_5 = (char *)src;
        if ( *(uint64 *)vector_1.m256_f32 < value_33 )
          value_33 = *(uint64 *)vector_1.m256_f32;
        *(uint64 *)vector_1.m256_f32 = value_33;
        memcpy(engine_sendapp_buf, src, value_33);
        br_ssl_engine_sendapp_ack(value_32, *(int64 *)vector_1.m256_f32);
        br_ssl_engine_flush(value_32, 0);
        value_34 = *((uint64 *)pointer_2 + 10451) - *(uint64 *)vector_1.m256_f32;
        text_6 = &text_5[*(uint64 *)vector_1.m256_f32];
        *((uint64 *)pointer_2 + 10451) = value_34;
        memmove(text_5, text_6, value_34);
        value_12 = 1;
      }
      if ( (engine_current_state_2 & 4) != 0 )
      {
        value_35 = (int64)text_10;
        engine_recvrec_buf = (void *)br_ssl_engine_recvrec_buf(text_10, &vector_1);
        value_36 = recv(pointer_2[3], engine_recvrec_buf, *(uint64 *)vector_1.m256_f32, 0);
        if ( value_36 > 0 )
        {
          br_ssl_engine_recvrec_ack(value_35, value_36);
          value_12 = 1;
        }
        else if ( !value_36 || *__error() != 35 && *__error() != 35 && *__error() != 4 )
        {
          goto LABEL_114;
        }
      }
      value_11 = (int64)text_10;
    }
    while ( value_12 );
    text_7 = text_10;
    LOW32(oldlenp) = pointer_2[3];
    engine_current_state_3 = br_ssl_engine_current_state(text_10);
    value_1 = value_46;
    HIGH32(oldlenp) = (uint16)(2 * (engine_current_state_3 & 2) + 1);
    LOW32(value_48) = pointer_2[2];
    HIGH32(value_48) = 1;
    value_37 = pointer_2[4];
    if ( value_37 != 0 && (uint32)value_46 == 0 )
    {
      log_printf("vi2gether: secure web is up");
      value_37 = pointer_2[4];
      value_1 = 1;
    }
    value_4 = value_63;
    value_38 = 2;
    if ( !value_37 )
    {
      clock_gettime(4, &vector_1);
      value_3 = 0x431BDE82D7B634DBLL;
      if ( 1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL >= *((uint64 *)pointer_2 + 5) )
        break;
      value_38 = ((pointer_2[4] | 0x200000000uLL) - 1) >> 32;
    }
    poll(&oldlenp, value_38, 100);
    if ( pointer_2[4] )
    {
      value_39 = 0;
      do
      {
        *(uint32 *)s = 16;
        _RAX = recvfrom(pointer_2[2], &vector_1, 0x4B0u, 128, addr, s);
        if ( (int64)_RAX <= 0 )
          break;
        value_40 = *((uint64 *)pointer_2 + 10451);
        value_3 = _RAX >= 0x7E;
        if ( value_40 + _RAX + 2 * value_3 + 6 <= 0x8000 )
        {
          _RCX = (char *)src + value_40;
          value_41 = 126;
          value_42 = pointer_2[1] ^ (pointer_2[1] << 13) ^ ((pointer_2[1] ^ (pointer_2[1] << 13)) >> 17) ^ (32 * (pointer_2[1] ^ (pointer_2[1] << 13) ^ ((pointer_2[1] ^ (pointer_2[1] << 13)) >> 17)));
          if ( _RAX < 0x7E )
            value_41 = _RAX;
          pointer_2[1] = value_42;
          LOW32(ptr_) = value_42;
          *(_QWORD *)(_RCX) = -126;
          ((char *)_RCX)[1] = value_41 | 0x80;
          value_43 = 2;
          if ( _RAX >= 0x7E )
          {
            value_43 = 4;
            __asm { movbe   [rcx+2], ax }
          }
          *(uint32 *)&((char *)_RCX)[value_43] = value_42;
          value_3 = _RAX + 2 * value_3 + 6;
          value_44 = (int64)&((char *)_RCX)[value_43 + 4];
          for ( j = 0; j != _RAX; ++j )
            AT(uint8, value_44, j) = *((uint8 *)vector_1.m256_f32 + j) ^ *((uint8 *)&ptr_ + (j & 3));
          *((uint64 *)pointer_2 + 10451) += value_3;
        }
        if ( !pointer_2[4] )
          break;
      }
      while ( value_39++ < 0x3F );
    }
    value_11 = (int64)text_7;
  }
  while ( *pointer_2 == tunnel_generation );
LABEL_115:
  if ( *pointer_2 == tunnel_generation )
  {
    text = "did not come up";
    text_9 = "ended";
    tunnel_active_generation = *pointer_2;
    if ( value_4 )
      text = "cannot be reached";
    if ( !(uint32)value_1 )
      text_9 = text;
    log_printf("vi2gether: secure web %s", text_9, value_3, text);
  }
  value_45 = pointer_2[3];
  if ( value_45 >= 0 )
    close(value_45);
  close(pointer_2[2]);
  free_thunk(pointer_2);
  return 0;
}
// clang-format on

extern Vec256 ymmword_36C1300;

// Leaves the session, closes the connection and publishes the final status.
int64 shutdown_online_client(int64 text) {
    int64 result;
    uint64 tp[3];

    clock_gettime(4, tp);
    result = 1000LL * tp[0];
    rejoin_deadline_at = 0;
    BYTE2(ymmword_36C1300.m256_f32[1]) &= ~0x20u;
    if (online_server_socket >= 0) {
        if ((uint32)online_session_status)
            leave_online_session((char *)text, 0, result + tp[1] / 0xF4240uLL);
        close_online_connection();
        finish_session_rejoin(-((uint8)(session_phase - 7) < 0xFEu), 3);
        build_online_status_block();
        return publish_online_status();
    }
    return result;
}

extern Vec256 ymmword_36C15BC;
extern Vec256 ymmword_36C1584;

// Resolves the server, opens the socket and prepares the key exchange.
int64 open_online_connection(int64 arg_1) {
    int value_1, sys_getaddrinfo_2, value_7, value_8, value_9, sys_getaddrinfo_3, optval;
    int64 result, value_3, i;
    bool x25519_scalar_multiply_2, value_6;
    char value_2, value_4, value_5, value_10, value_11, value_12, value_13, value_14, value_15, value_16, value_17, value_18, value_19,
        value_20;
    char value_21, value_22, value_23, value_24, value_25;
    Vec256 vector_1, vector_2, vector_3;
    int128 oldlenp;
    int *pointer_1;
    int *pointer_2;
    char oldval[8];

    if (online_server_socket < 0) {
        *(uint64 *)vector_1.m256_f32 = 0;
        memset(&vector_2, 0, sizeof(vector_2));
        *(uint128 *)vector_3.m256_f32 = 0u;
        *(uint64 *)&vector_2.m256_f32[1] = 0x200000002LL;
        snprintf(oldval, 8u, "%d", 30227);
        value_6 = rejoin_deadline_at != 0 && tunnel_server_port != 0;
        sys_getaddrinfo_2 = 1;
        if (!value_6 && has_server_value_changed == 0)
            sys_getaddrinfo_2 = sys_getaddrinfo("wanda227.mikrus.xyz", oldval, &vector_2, &vector_1);
        if (!value_6) {
            if (*(uint64 *)vector_1.m256_f32 != 0 && sys_getaddrinfo_2 == 0) {
                tunnel_server_address = *(uint128 *)*(uint64 *)(*(uint64 *)vector_1.m256_f32 + 32LL);
                sys_freeaddrinfo(*(uint64 **)vector_1.m256_f32);
                connect_expected_server_value = connect_reply_server_value;
                if (__inet_pton(2, "157.180.59.31", &optval) == 1 && optval != connect_reply_server_value)
                    log_printf("vi2gether: DNS gave another address than the pinned one: that one is tried if it stays silent");
            } else {
                sys_getaddrinfo_3 = sys_getaddrinfo_2;
                tunnel_server_address = 0u;
                online_client_byte_41b4e21 = 2;
                tunnel_server_port = 4982;
                if (__inet_pton(2, "157.180.59.31", &connect_reply_server_value) != 1)
                    return 12;
                connect_expected_server_value = connect_reply_server_value;
                if (!has_server_value_changed && !online_client_int_4408810++)
                    log_printf("vi2gether: DNS failed (%d), using the pinned address", sys_getaddrinfo_3);
            }
        }
        value_7 = socket(2, 2, 0);
        online_server_socket = value_7;
        if (value_7 >= 0) {
            optval = 0x40000;
            setsockopt(value_7, 0xFFFF, 4098, &optval, 4u);
            oldlenp = 0u;
            BYTE1(oldlenp) = 2;
            if (bind(online_server_socket, &oldlenp, 0x10u) ||
                (value_8 = online_server_socket, value_9 = fcntl(online_server_socket, 3, 0), fcntl(value_8, 4, value_9 | 4u))) {
                pointer_1 = __error();
                log_printf("vi2gether: bind / setup failed (errno %d)", *pointer_1);
                close_online_connection();
                return 12;
            }
            goto LABEL_2;
        }
        pointer_2 = __error();
        log_printf("vi2gether: socket failed (errno %d)", *pointer_2);
        return 12;
    }
LABEL_2:
    *(uint64 *)&oldlenp = 32;
    *(uint64 *)vector_2.m256_f32 = 0x2500000001LL;
    value_1 = sysctl(&vector_2, 2u, &online_session_private_key, &oldlenp, 0, 0);
    result = 13;
    if (!value_1 && (uint64)oldlenp == 32) {
        *(uint64 *)vector_2.m256_f32 = 0x2500000001LL;
        *(uint64 *)&oldlenp = 4;
        if (sysctl(&vector_2, 2u, oldval, &oldlenp, 0, 0) || (uint64)oldlenp != 4) {
            return 13;
        } else {
            x25519_scalar_multiply(&vector_1, &online_session_private_key, &data_b02ad0);
            x25519_scalar_multiply_2 = (uint32)x25519_scalar_multiply(&oldlenp, &online_session_private_key, &online_account_key) == 0;
            result = 13;
            if (x25519_scalar_multiply_2) {
                value_2 = 49;
                value_3 = 3;
                for (i = 0; i != 32; ++i) {
                    value_4 = value_3;
                    value_3 += 7;
                    value_5 = online_client_data_aea2a0[value_4 & 0x1F] ^ value_2 ^ online_client_data_aeb820[i];
                    value_2 += 93;
                    *((uint8 *)&oldlenp + i) ^= value_5;
                }
                chacha20_block(&vector_2, &oldlenp, 0, "LO1-srv-chan");
                online_send_key = vector_2;
                online_receive_key = vector_3;
                memset(&vector_2, 0, sizeof(vector_2));
                memset(&vector_3, 0, sizeof(vector_3));
                oldlenp = 0u;
                value_10 = 0;
                value_11 = 0;
                value_12 = 0;
                value_13 = 0;
                value_14 = 0;
                value_15 = 0;
                value_16 = 0;
                value_17 = 0;
                value_18 = 0;
                value_19 = 0;
                value_20 = 0;
                value_21 = 0;
                value_22 = 0;
                value_23 = 0;
                value_24 = 0;
                value_25 = 0;
                online_connect_packet = AS(Vec256, 0u);
                *(uint128 *)ymmword_36C15BC.m256_f32 = 0u;
                *(uint128 *)&ymmword_36C15BC.m256_f32[4] = 0u;
                *(uint128 *)&ymmword_36C1584.m256_f32[6] = 0u;
                *(int128 *)((char *)&online_connect_packet_tail + 8) = 0u;
                online_connect_packet = AS(Vec256, 769);
                online_client_data_36c157e = 1;
                online_client_data_36c1580 = *(uint32 *)oldval;
                online_client_data_36c1584 = vector_1;
                is_online_connected = 1;
                online_receive_window = 0u;
                online_missed_reply_count = 0;
                BYTE1(online_server_index) = 0;
                online_socket_error_count = 0;
                online_session_id = 0;
                x25519_scalar_multiply_2 = (uint32)send_connect_request(arg_1) == 0;
                result = 12;
                if (!x25519_scalar_multiply_2)
                    return 0;
            }
        }
    }
    return result;
}

extern Vec256 ymmword_36C1300;
extern Vec256 ymmword_36C1320;

// Opens the server connection when online is on and reports a failure.
void connect_online_if_needed(int64 arg_1) {
    int online_connection, online_connection_2;

    if (is_online_enabled) {
        if (!is_online_key_missing && !is_online_connected && LOW32(ymmword_36C1300.m256_f32[4]) != 1) {
            online_connection = open_online_connection(arg_1);
            if (online_connection) {
                online_connection_2 = online_connection;
                log_printf("vi2gether: server failed (%s)", online_client_pointer_a36280[online_connection]);
                is_online_connected = 0;
                if ((online_session_status & 0xFFFFFFFD) == 1) {
                    memset(&session_member_slots, 0, 0x800u);
                    session_member_count = 0;
                    memset(&session_member_table, 0, 0x810u);
                    has_roster_sequence = 0;
                    own_session_member_id = 0;
                    roster_entry_count = 0;
                    session_player_counts = 0;
                    session_voice_state = 0;
                    online_session_status = 0;
                }
                if ((uint8)session_phase) {
                    finish_session_rejoin(-online_connection_2, 1);
                } else {
                    BYTE2(ymmword_36C1300.m256_f32[5]) = online_connection_2;
                    BYTE2(ymmword_36C1320.m256_f32[5]) = 1;
                }
                close_online_connection();
            }
        }
    }
}

// ============================================================================
//  Sessions
// ============================================================================

// Handles the menu's online session commands, keyboard input and status.
#ifdef TO_READ // Not accepted by the compiler yet; the ELF has it from exact/loader/online_client.s.
int64 service_online_requests(void *pointer_1, vec_f4 vector_1_in) {
    Vec128 vector_1 = {.f4 = vector_1_in};
    uint64 value_1, value_2, value_8, value_9, value_10, value_20, value_42, value_57, value_70, value_73, value_82, value_86, value_87,
        value_88;
    uint64 value_94, value_95, value_98, value_116, value_120, value_131, value_133, value_137, value_139;
    int value_3, value_5, value_6, online_menu_color, value_14, value_16, value_19, current_is_online_connected, value_21,
        current_account_request_state, online_connection, online_connection_2, value_25, current_online_session_status;
    int online_menu_color_2, current_session_member_count, value_28, value_31, value_35, write_game_memory_2, value_39,
        current_online_session_status_2, value_48, value_51, value_52, value_58, value_59, value_60;
    int value_61, value_65, language_file, value_75, value_77, k, value_80, current_is_voice_option_enabled, game_memory, value_99,
        value_100, value_101, value_109, value_111;
    int value_112, online_menu_color_3, current_online_menu_notice_state, value_114, game_memory_direct, game_memory_2, value_125,
        value_128, value_146, value_149;
    char value_4, value_11, value_12, value_13, value_24, value_26, value_32, value_38, value_41, value_62, value_71, value_78, value_84,
        value_85;
    char value_104, value_110, value_113, value_135, value_141, value_145, value_152;
    int64 value_7, value_15, i, value_17, value_18, value_23, current_social_request_started_at, value_27, current_server_message_stamp, j,
        value_33, value_34, value_36, value_43;
    int64 value_45, value_46, value_50, value_55, value_69, value_72, value_76, value_79, current_voice_talk_record, value_83, value_89,
        value_91, value_93, value_97;
    int64 value_103, value_105, value_106, value_108, current_online_menu_toggle_a, value_118, value_119, current_voice_talk_record_2,
        value_126, value_127, value_129, value_130, value_132, value_134;
    int64 value_136, value_138, value_140, value_144, result, text_16, text_18, current_voice_talk_record_3, value_148, value_151,
        value_153;
    bool value_22, value_37, value_40, value_74, value_81, value_121, value_122, value_123, value_124;
    uint8 value_29, value_49, value_63, value_66, value_117, value_142, value_147;
    int16 value_30, value_44, value_47;
    uint32 value_53, value_54, value_56, value_64, value_67, value_68, value_90, value_92, value_96, value_102, value_115, value_143,
        value_150, online_client_tick_2;
    Vec128 vector_2, vector_3;
    float amount_1;
    int128 wide_1, wide_2, wide_3, wide_4, wide_5, wide_6, wide_7, wide_8, wide_9, wide_10, wide_11, wide_12, wide_13, wide_14;
    int128 wide_15, wide_16, wide_17, wide_18, wide_19, wide_20, wide_21, wide_22, wide_23, wide_24, wide_25, wide_26, wide_27, wide_28;
    int128 wide_29, current_online_menu_title_tail, current_previous_player_title_tail, wide_31, wide_32, wide_33, wide_34, wide_35,
        wide_36, wide_37, wide_38, wide_39, wide_40, wide_41;
    int128 wide_42, wide_43, wide_44, wide_45, wide_46;
    BOOL value_107;
    uint128 wide_30;
    Vec256 vector_4;
    Vec256 vector_5, vector_6, vector_7, vector_8;
    void *pointer_2;
    char *text;
    char *text_2;
    void *pointer_3;
    void *pointer_4;
    char *text_1;
    uint8 *pointer_5;
    uint8 *pointer_6;
    uint64 *current_online_player_data;
    uint16 *pointer_7;
    char *text_3;
    char *text_4;
    uint8 *pointer_8;
    float *pointer_9;
    uint32 *pointer_10;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text_8;
    uint8 *pointer_11;
    void *pointer_12;
    void *pointer_13;
    float *pointer_14;
    float *pointer_15;
    float *pointer_16;
    void *pointer_17;
    void *pointer_18;
    int64 *pointer_19;
    char *text_9;
    char *text_10;
    char *text_11;
    void *pointer_20;
    void *pointer_21;
    char *text_12;
    char *text_13;
    char *text_14;
    uint128 *pointer_22;
    uint128 *pointer_23;
    void *pointer_24;
    void *pointer_25;
    char *text_15;
    uint8 *current_current_notice_text;
    Vec256 *current_current_notice_text_2;
    uint8 *pointer_26;
    char *text_17;
    uint8 buffer_1[12];
    uint8 buffer_2[8];
    uint128 *pointer_27;
    char s[16];
    char *text_19;
    Vec256 ptr_[39];

    pointer_2 = pointer_1;
    online_client_tick_2 = online_client_tick(pointer_1);
    text = "Player";
    if ((uint8)login_file_record)
        text = (char *)&login_file_record;
    if (login_state != 4)
        text = "Player";
    if (login_state == 4 && BYTE2(ymmword_36C1300.m256_f32[5]) == 19) {
        if (is_logged_in)
            remove("/data/leonida/config/vi2gether.login");
        vector_1.m128i_i64[0] = 0;
        account_identity_block = 0u;
        account_request_state = 0;
        is_logged_in = 0;
        LOW8(login_file_record) = 0;
        account_request_length = 0;
        account_avatar_hash = 0;
        account_display_name = 0;
        account_discord_id = 0u;
        request_account_avatar();
        build_login_qr_code(0);
    }
    if (strncmp((char *)&ymmword_36C1320.m256_f32[6], text, 0x18u)) {
        vector_1.m128i_i64[0] = 0;
        *(uint64 *)&ymmword_36C1340.m256_f32[2] = 0;
        *(uint128 *)&ymmword_36C1320.m256_f32[6] = 0u;
        value_1 = strlen(text);
        value_2 = 23;
        if (value_1 < 0x17)
            value_2 = value_1;
        memcpy(&ymmword_36C1320.m256_f32[6], text, value_2);
    }
    value_3 = ((int *)&online_keyboard_purpose)[0];
    if (online_keyboard_target != 0 && ((int *)&online_keyboard_purpose)[0] == 0) {
        if ((uint64)pointer_1 <= online_keyboard_timeout_at) {
            open_online_keyboard(online_keyboard_target, online_keyboard_context, pointer_1);
        } else {
            vector_1.m128i_i64[0] = 0x6279656B20656854LL;
            online_keyboard_target = 0;
            online_status_revision = 0;
            strcpy(online_status_text, "The keyboard is busy, try again");
            log_printf("vi2gether: %s");
            value_4 = 1;
            if (online_menu_revision != -1)
                value_4 = online_menu_revision + 1;
            online_menu_revision = value_4;
            online_status_revision = value_4;
        }
        value_3 = ((int *)&online_keyboard_purpose)[0];
    }
    *(uint32 *)buffer_1 = 1;
    LOW32(text_16) = -1;
    text_17 = (char *)pointer_1;
    if (!value_3)
        goto LABEL_80;
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct(0x9200000048uLL, buffer_1, 4u, 0))
            goto LABEL_80;
    } else if ((uint32)read_game_memory((void *)pid, 0x48u, buffer_1, 4)) {
        goto LABEL_80;
    }
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct(game_image_base + 209147900, &text_16, 4u, 0))
            goto LABEL_80;
    } else if ((uint32)read_game_memory((void *)pid, (int)game_image_base + 209147900, &text_16, 4)) {
        goto LABEL_80;
    }
    if (online_keyboard_state != 1) {
        if (!(uint32)text_16)
            goto LABEL_80;
        value_5 = ((int *)&online_keyboard_purpose)[0];
        value_6 = 0;
        ((int *)&online_keyboard_purpose)[0] = 0;
        if ((uint32)text_16 == 1 && !(uint32)read_menu_memory(game_image_base + 209147920, s, 0x9Fu)) {
            value_152 = 0;
            value_6 = strlen(s);
        }
        if (value_5 == 5) {
            if ((uint32)text_16 == 1) {
                if ((uint32)sanitize_chat_name(ptr_, s, value_6)) {
                    if ((uint32)online_session_status == 2) {
                        online_menu_color = read_online_menu_color();
                        server_member_list = 0;
                        vector_1.m128i_i64[0] = *(uint64 *)ptr_[0].m256_f32;
                        HIGH32(server_member_list) = BYTE2(online_menu_color);
                        BYTE5(server_member_list) = BYTE1(online_menu_color);
                        BYTE6(server_member_list) = online_menu_color;
                        online_client_block_411ef60 = ptr_[1];
                        *(Vec256 *)string = ptr_[0];
                        online_client_block_411ef80 = ptr_[2];
                        online_client_block_411efa0 = ptr_[3];
                        online_client_block_411efc0 = ptr_[4];
                        DWORD2(pending_social_request) = 1;
                    } else {
                        show_online_notice("Join a session first");
                    }
                } else {
                    show_online_notice("Empty message not sent");
                }
            }
        } else {
            if (value_6) {
                value_7 = value_6;
                while (*((uint8 *)&vector_5.m256_f32[7] + value_7 + 3) == 32) {
                    if (!--value_7)
                        goto LABEL_75;
                }
                online_status_text[0] = 0;
                if (value_5 == 1) {
                    if (!(uint32)sanitize_player_name(&sanitized_player_name, s, value_7)) {
                        vector_1.m128i_i64[0] = 0x6820656D616E206ELL;
                        online_status_revision = 0;
                        strcpy(online_status_text, "The session name has no usable characters");
                        log_printf("vi2gether: %s");
                        value_13 = 1;
                        if (online_menu_revision != -1)
                            value_13 = online_menu_revision + 1;
                        online_menu_revision = value_13;
                        online_status_revision = value_13;
                    }
                    goto LABEL_78;
                }
                if (value_5 == 2) {
                    if (value_7 <= 0)
                        goto LABEL_62;
                    value_8 = (uint32)value_7;
                    value_9 = 1;
                    value_10 = 0;
                    do {
                        value_11 = *((uint8 *)&vector_5.m256_f32[7] + value_9 + 3);
                        if ((uint8)(value_11 - 48) > 9u) {
                            if (value_11 != 32)
                                value_10 = 0x10000000000LL;
                        } else {
                            value_10 = (uint8)(value_11 - 48) + 10 * value_10;
                        }
                        if (value_9 >= value_8)
                            break;
                        ++value_9;
                    } while (!HIGH32(value_10));
                    if (value_10 - 0x100000000LL >= 0xFFFFFFFF00000001LL) {
                        online_menu_notice_state = value_10;
                    } else {
                    LABEL_62:
                        vector_1.m128i_i64[0] = 0x6120736920444920LL;
                        online_status_revision = 0;
                        strcpy(online_status_text, "The session ID is a number");
                        log_printf("vi2gether: %s");
                        value_12 = 1;
                        if (online_menu_revision != -1)
                            value_12 = online_menu_revision + 1;
                        online_menu_revision = value_12;
                        online_status_revision = value_12;
                    }
                } else {
                    value_14 = 16;
                    vector_1 = 0u;
                    value_15 = 4 * (uint32)(value_5 != 3);
                    if ((int)value_7 < 16)
                        value_14 = value_7;
                    *(uint128 *)&((int *)&online_keyboard_purpose)[value_15 + 11] = 0u;
                    value_16 = value_14;
                    memcpy(&((int *)&online_keyboard_purpose)[value_15 + 11], s, value_14);
                    ((int *)&online_keyboard_purpose)[(value_5 != 3) + 19] = value_16;
                    pointer_2 = text_17;
                }
            }
        LABEL_75:
            if ((uint32)(value_5 - 3) <= 1 && (uint32)text_16 == 1)
                write_menu_memory(game_image_base + 209147920, &online_client_data_b060e0, 0xA0u);
        }
    LABEL_78:
        for (i = 0; i != 160; ++i)
            s[i] = 0;
        goto LABEL_80;
    }
    if (*(uint32 *)buffer_1) {
        if ((char *)pointer_1 - online_client_long_35e7040 < (uint8 *)&loc_7CD + 4)
            goto LABEL_80;
        ptr_[0].m256_f32[0] = 0.0;
        write_menu_memory(0x9200000048LL, ptr_, 4u);
        text_2 = "The keyboard cannot open here";
        goto LABEL_44;
    }
    if ((uint32)text_16) {
        text_2 = "The keyboard did not open";
    LABEL_44:
        ((int *)&online_keyboard_purpose)[0] = 0;
        set_online_status_text(text_2);
        goto LABEL_80;
    }
    online_keyboard_state = 2;
LABEL_80:
    ptr_[0].m256_f32[0] = 0.0;
    if (!online_box_address)
        goto LABEL_101;
    value_17 = online_box_address + 384;
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct(value_17, ptr_, 4u, 0))
            goto LABEL_89;
    } else if ((uint32)read_game_memory((void *)pid, value_17, ptr_, 4)) {
        goto LABEL_89;
    }
    if (LOW32(ptr_[0].m256_f32[0]) == LOW32(ymmword_36C1300.m256_f32[3])) {
        if (is_direct_memory_access_enabled)
            copy_game_memory_direct(online_box_address + 440, &online_client_data_b06180, 0x10u, 1);
        else
            write_game_memory((void *)pid, online_box_address + 440, &online_client_data_b06180, 16);
    }
LABEL_89:
    text_16 = 0;
    LOW32(text_18) = 0;
    if (!online_box_address)
        goto LABEL_101;
    value_18 = online_box_address + 472;
    value_19 = is_direct_memory_access_enabled ? copy_game_memory_direct(value_18, &text_16, 8u, 0)
                                               : read_game_memory((void *)pid, value_18, &text_16, 8);
    if (value_19 != 0 || text_16 == 0)
        goto LABEL_101;
    if (!is_direct_memory_access_enabled) {
        if (!(uint32)read_game_memory((void *)pid, text_16, buffer_1, 24))
            goto LABEL_98;
    LABEL_101:
        voice_talk_record = 0;
        goto LABEL_102;
    }
    if ((uint32)copy_game_memory_direct(text_16, buffer_1, 0x18u, 0))
        goto LABEL_101;
LABEL_98:
    if (*(uint32 *)buffer_1 != 927806038)
        goto LABEL_101;
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct(text_16 + 48456, &text_18, 4u, 0))
            goto LABEL_101;
    } else if ((uint32)read_game_memory((void *)pid, (int)text_16 + 48456, &text_18, 4)) {
        goto LABEL_101;
    }
    value_72 = text_16;
    LOW8(value_146) = 0;
    if (text_16 != voice_talk_record) {
        *(uint64 *)ptr_[0].m256_f32 = 0;
        *(uint32 *)s = 0;
        if (!notice_display_mode) {
            language_file = load_language_file(0x100000, ptr_, s, *(double *)vector_1.m128i_i64);
            if (language_file == 0 && *(uint32 *)s < 0x100000u) {
                memcpy(notice_record, *(void **)ptr_[0].m256_f32, *(uint32 *)s);
                notice_display_mode = 1;
            }
        }
        memset(&player_list_block, 0, 0x12668u);
        memset(&previous_player_rows, 255, 0x12648u);
        voice_talk_record = text_16;
        menu_request_header = v_pshufd((Vec128) * (uint64 *)&buffer_1[4], 225).m128i_u64[0];
        if ((uint32)(text_18 - 9) <= 0xFFFFFFF8) {
            LOW32(text_18) = 8;
            write_menu_memory(text_16 + 48456, &text_18, 4u);
        }
        log_printf("vi2gether: online menu box at 0x%lx");
        value_72 = text_16;
    }
    value_73 = value_72 + 48735;
    if (is_direct_memory_access_enabled)
        copy_game_memory_direct(value_73, &value_146, 1u, 0);
    else
        read_game_memory((void *)pid, value_73, &value_146, 1);
    if (notice_setting_value != value_147 || (uint8)value_146 != notice_setting_byte) {
        value_99 = text_18;
    LABEL_475:
        player_list_block = 0;
        goto LABEL_476;
    }
    value_99 = text_18;
    if (*(uint32 *)&buffer_1[8] != (uint32)menu_request_header || online_menu_selected_id != (uint32)text_18)
        goto LABEL_475;
LABEL_476:
    value_100 = 8;
    notice_setting_value = value_147;
    notice_setting_byte = value_146;
    if ((uint32)(value_99 - 2) < 7)
        value_100 = value_99;
    online_menu_selected_id = value_100;
    if (value_147) {
        if (!online_client_int_42f61b0++)
            connect_online_if_needed(pointer_2);
    }
    LOW8(value_101) = menu_request_header;
    value_102 = *(uint32 *)&buffer_1[8] - menu_request_header;
    if (*(uint32 *)&buffer_1[8] - (int)menu_request_header > 0) {
        LOW32(wide_4) = 1;
        DWORD1(wide_4) = 1;
        DWORD2(wide_4) = 1;
        HIGH32(wide_4) = 1;
        LOW32(wide_5) = 1;
        DWORD1(wide_5) = 1;
        DWORD2(wide_5) = 1;
        HIGH32(wide_5) = 1;
        *(uint128 *)vector_5.m256_f32 = wide_4;
        *(uint128 *)&vector_5.m256_f32[4] = wide_5;
        do {
            if (value_102 <= 8) {
                value_103 = (uint8)buffer_2[value_101 & 7];
                switch (buffer_2[value_101 & 7]) {
                case 4:
                    online_status_text[0] = 0;
                    post_online_menu_command((char *)0x1LL + 4, 0, 0, 0);
                    break;
                case 8:
                    online_status_text[0] = 0;
                    connect_online_if_needed(text_17);
                    break;
                case 0x13:
                    voice_talk_mode = ((uint8)voice_talk_mode + 1) & 3;
                    voice_mode_bits = voice_talk_mode + 4 * (voice_open_mic_choice != 0);
                    break;
                case 0x14:
                    value_107 = voice_open_mic_choice != 1;
                    voice_open_mic_choice ^= 1u;
                    voice_mode_bits = voice_talk_mode | (4 * value_107);
                    break;
                case 0x15:
                    is_voice_chat_enabled ^= 1u;
                    pointer_17 = fopen("/data/leonida/config/vi2gether.cfg", "wb");
                    LOW8(ptr_[0].m256_f32[0]) = data_356629c;
                    BYTE1(ptr_[0].m256_f32[0]) = (is_voice_chat_enabled == 0) | (2 * (is_voice_option_enabled == 0));
                    if (pointer_17) {
                        pointer_18 = pointer_17;
                        fwrite(ptr_, 1u, 2u, pointer_17);
                        fclose(pointer_18);
                    }
                    log_printf("vi2gether: shared traffic and people %d");
                    break;
                case 0x19:
                    log_printf("vi2gether: snapshot | rv %d as #%u, %d players, rtt %.1f ms, sent %llu, snapshots %llu, rejected %llu | "
                               "local %.2f, %.2f, %.2f");
                    online_status_revision = 0;
                    strcpy(online_status_text, "Written to loader.log");
                    goto LABEL_554;
                default:
                    if ((uint32)value_103 == 24 || (value_103 & 0xFFFFFFFE) == 0x16) {
                        if ((uint8)realtime_session_state) {
                            value_108 = 0;
                            while (LOW8(clock_sample_table[value_108 + 46497]) != (uint8)realtime_session_state) {
                                value_108 += 5;
                                if (value_108 == 320) {
                                    pointer_19 = 0;
                                    goto LABEL_519;
                                }
                            }
                            pointer_19 = &clock_sample_table[value_108 + 46497];
                        } else {
                            pointer_19 = 0;
                        }
                    LABEL_519:
                        if ((uint32)value_103 == 23) {
                            if (pointer_19)
                                value_109 = (uint16)(*((uint8 *)pointer_19 + 2) + 1 -
                                                     5 * ((13108 * ((uint32) * ((uint8 *)pointer_19 + 2) + 1)) >> 16));
                            else
                                value_109 = 1;
                            snprintf(s, 0x20u, "/team %d", value_109);
                        } else if ((uint32)value_103 == 22) {
                            text_9 = "on";
                            if (pointer_19) {
                                text_9 = "on";
                                if (*((uint8 *)pointer_19 + 3)) {
                                    text_9 = "off";
                                    if ((*((uint8 *)pointer_19 + 1) & 2) == 0)
                                        text_9 = "on";
                                }
                            }
                            snprintf(s, 0x20u, "/passive %s", text_9);
                        } else {
                            strcpy(s, "/pvp status");
                        }
                        if ((uint32)online_session_status == 2) {
                            if (DWORD2(pending_social_request) | (uint32)pending_social_request) {
                                strcpy(online_status_text, "Busy, try again");
                                goto LABEL_536;
                            }
                            value_112 = strlen(s);
                            if ((uint32)sanitize_chat_name(ptr_, s, value_112)) {
                                online_menu_color_3 = read_online_menu_color();
                                server_member_list = 0;
                                HIGH32(server_member_list) = BYTE2(online_menu_color_3);
                                BYTE5(server_member_list) = BYTE1(online_menu_color_3);
                                BYTE6(server_member_list) = online_menu_color_3;
                                value_111 = 1;
                                online_client_block_411ef60 = ptr_[1];
                                *(Vec256 *)string = ptr_[0];
                                online_client_block_411ef80 = ptr_[2];
                                online_client_block_411efa0 = ptr_[3];
                                online_client_block_411efc0 = ptr_[4];
                                DWORD2(pending_social_request) = 1;
                            } else {
                                show_online_notice("Empty message not sent");
                                value_111 = DWORD2(pending_social_request);
                            }
                            HIGH32(pending_social_request) = value_111;
                        } else {
                            strcpy(online_status_text, "Join a session first");
                        LABEL_536:
                            online_status_revision = 0;
                            log_printf("vi2gether: %s");
                            value_110 = online_menu_revision + 1;
                            if (online_menu_revision == -1)
                                value_110 = 1;
                            online_menu_revision = value_110;
                            online_status_revision = value_110;
                            value_111 = HIGH32(pending_social_request);
                        }
                        if (value_111) {
                            text_10 = "Sent to the server";
                            if ((uint32)value_103 == 24)
                                text_10 = "Asked the server";
                            snprintf(online_status_text, 0x60u, "%s", text_10);
                            online_status_revision = 0;
                        LABEL_554:
                            log_printf("vi2gether: %s");
                        }
                        break;
                    }
                    if ((uint8)value_103 >= 0x40u) {
                        value_104 = clock_sample_table[5 * (value_103 & 0x3F) + 46497];
                        if (!value_104 || value_104 == (uint8)realtime_session_state) {
                            set_online_status_text("They left");
                            break;
                        }
                        if (online_page_notice_kind) {
                            value_105 = 0;
                            while (LOW8(clock_sample_table[value_105 + 75607]) != value_104) {
                                value_105 += 21;
                                if (21LL * (uint8)online_page_notice_kind == value_105)
                                    goto LABEL_498;
                            }
                            text_11 = "Waypoint set";
                            if ((value_103 & 0xFFFFFFC0) == 0x80) {
                                text_11 = "Into their car...";
                                if (!((char *)0x93AC7LL)[(uint64)&clock_sample_table[value_105]]) {
                                    set_online_status_text("Not in a car");
                                    break;
                                }
                            }
                        } else {
                        LABEL_498:
                            if ((value_103 & 0xFFFFFFC0) == 0x80 || !realtime_marker_count) {
                            LABEL_503:
                                set_online_status_text("Their body is still loading");
                                break;
                            }
                            value_106 = 0;
                            while (LOW8(clock_sample_table[value_106 + 67427]) != value_104) {
                                value_106 += 3;
                                if (3LL * (uint8)realtime_marker_count == value_106)
                                    goto LABEL_503;
                            }
                            text_11 = "Waypoint set";
                        }
                        value_113 = ((uint8)value_103 < 0xC0u) ^ 3;
                        if ((value_103 & 0x80u) == 0LL) {
                            text_11 = "Teleporting...";
                            value_113 = 1;
                        }
                        queue_menu_notice_record(value_113, value_104);
                        set_online_error_text(text_11);
                        break;
                    }
                    switch (buffer_2[value_101 & 7]) {
                    case 0x10:
                        if (data_356629c == 2)
                            show_online_notice("Player list is off (Session Info Menu)");
                        else
                            check_invite_cooldown(text_17, 0);
                        break;
                    case 0x11:
                        data_356629c = data_356629c - 3 * ((data_356629c + 1) / 3) + 1;
                        online_client_data_35662a0 = 0;
                        goto LABEL_545;
                    case 0x12:
                        if (data_356629c <= 1)
                            check_invite_cooldown(text_17, 1);
                        break;
                    case 0x1A:
                        is_voice_option_enabled = is_voice_option_enabled == 0;
                    LABEL_545:
                        load_or_save_online_config(1);
                        break;
                    default:
                        if (is_online_key_missing != 0 || is_online_enabled == 0) {
                            set_online_status_text("VI2GETHER is off in this loader");
                        } else if (((int *)&online_keyboard_purpose)[0]) {
                            set_online_status_text((char *)&online_client_block_aa53aa);
                        } else {
                            online_status_text[0] = 0;
                            switch ((int)value_103) {
                            case 1:
                            case 2:
                            case 3:
                                if (LOW32(ymmword_36C1300.m256_f32[4]) != 1 &&
                                    ((uint32)online_session_status | ((int *)&online_keyboard_purpose)[0]) == 0) {
                                    if (login_state == 4) {
                                        current_online_menu_toggle_a = (uint32)online_menu_toggle_a;
                                        if ((uint32)value_103 == 2 && online_menu_toggle_a == 0)
                                            goto LABEL_577;
                                        current_online_menu_notice_state = online_menu_notice_state;
                                        if (!(online_menu_notice_state | (uint32)value_103 ^ 3))
                                            goto LABEL_578;
                                        if (!(online_menu_toggle_b | (uint32)value_103 ^ 3))
                                            goto LABEL_579;
                                        if (value_103 == 2) {
                                            pointer_20 = 0x1LL + 2;
                                            pointer_21 = &online_client_data_35e7064;
                                            online_client_long_35e710c = online_client_long_35e705c;
                                            confirmed_player_name = sanitized_player_name;
                                            current_online_menu_notice_state = 0;
                                            voice_mode_bits = voice_talk_mode | (4 * (voice_open_mic_choice != 0));
                                        } else if ((uint32)value_103 == 1) {
                                            pointer_20 = 0x7LL;
                                            current_online_menu_notice_state = 0;
                                            pointer_21 = 0;
                                            current_online_menu_toggle_a = 0;
                                        } else {
                                            pointer_20 = 0x1LL + 3;
                                            pointer_21 = &online_client_data_35e7074;
                                            current_online_menu_toggle_a = (uint32)online_menu_toggle_b;
                                        }
                                        post_online_menu_command(pointer_20, current_online_menu_notice_state, pointer_21,
                                                                 current_online_menu_toggle_a);
                                        value_115 = 4 * ((uint32)value_103 == 3);
                                        LOW8(((int *)&online_keyboard_purpose)[value_115 + 11]) = 0;
                                        BYTE1(((int *)&online_keyboard_purpose)[value_115 + 11]) = 0;
                                        BYTE2(((int *)&online_keyboard_purpose)[value_115 + 11]) = 0;
                                        HIGH8(((int *)&online_keyboard_purpose)[value_115 + 11]) = 0;
                                        LOW8(((int *)&online_keyboard_purpose)[value_115 + 12]) = 0;
                                        BYTE1(((int *)&online_keyboard_purpose)[value_115 + 12]) = 0;
                                        BYTE2(((int *)&online_keyboard_purpose)[value_115 + 12]) = 0;
                                        HIGH8(((int *)&online_keyboard_purpose)[value_115 + 12]) = 0;
                                        LOW8(((int *)&online_keyboard_purpose)[value_115 + 13]) = 0;
                                        BYTE1(((int *)&online_keyboard_purpose)[value_115 + 13]) = 0;
                                        BYTE2(((int *)&online_keyboard_purpose)[value_115 + 13]) = 0;
                                        HIGH8(((int *)&online_keyboard_purpose)[value_115 + 13]) = 0;
                                        LOW8(((int *)&online_keyboard_purpose)[value_115 + 14]) = 0;
                                        BYTE1(((int *)&online_keyboard_purpose)[value_115 + 14]) = 0;
                                        BYTE2(((int *)&online_keyboard_purpose)[value_115 + 14]) = 0;
                                        HIGH8(((int *)&online_keyboard_purpose)[value_115 + 14]) = 0;
                                        ((int *)&online_keyboard_purpose)[((uint32)value_103 == 3) + 19] = 0;
                                    } else {
                                        set_online_status_text("Log in with Discord first");
                                    }
                                } else {
                                    text_12 = "Leave the session first";
                                    if (!(uint32)online_session_status)
                                        text_12 = (char *)&online_client_block_aa53aa;
                                    set_online_status_text(text_12);
                                }
                                goto LABEL_484;
                            case 9:
                                if ((uint32)(login_state - 1) >= 3) {
                                    LOW32(account_request_state) = 1;
                                    is_login_file_checked = 0;
                                    build_login_qr_code(1);
                                    if (BYTE2(ymmword_36C1300.m256_f32[5]) == 19) {
                                        BYTE2(ymmword_36C1300.m256_f32[5]) = 0;
                                        BYTE2(ymmword_36C1320.m256_f32[5]) = 0;
                                    }
                                }
                                goto LABEL_484;
                            case 10:
                                if ((uint32)online_session_status) {
                                    set_online_status_text("Leave the session first");
                                } else {
                                    reset_discord_login(0);
                                    if (is_online_connected)
                                        shutdown_online_client("logged out");
                                }
                                goto LABEL_484;
                            case 11:
                                value_114 = 1;
                                text_13 = "Session name";
                                goto LABEL_590;
                            case 12:
                            LABEL_577:
                                value_114 = 3;
                                text_13 = "Session password";
                                goto LABEL_590;
                            case 13:
                            LABEL_578:
                                value_114 = 2;
                                text_13 = "Session ID";
                                goto LABEL_590;
                            case 14:
                            LABEL_579:
                                value_114 = 4;
                                text_13 = "Password";
                                goto LABEL_590;
                            case 15:
                                if ((uint32)online_session_status == 2) {
                                    if (DWORD2(pending_social_request) | (uint32)pending_social_request ||
                                        (uint64)&text_17[-social_request_started_at] <= 0x7CF) {
                                        show_online_notice("Wait a moment between messages");
                                    } else {
                                        value_114 = 5;
                                        text_13 = "Message";
                                    LABEL_590:
                                        open_online_keyboard(value_114, text_13, text_17);
                                    }
                                } else {
                                    show_online_notice("Join a session first");
                                }
                                break;
                            default:
                                goto LABEL_484;
                            }
                        }
                        break;
                    }
                    break;
                }
            }
        LABEL_484:
            value_101 = menu_request_header + 1;
            value_102 = *(uint32 *)&buffer_1[8] - value_101;
            LOW32(menu_request_header) = menu_request_header + 1;
        } while (*(uint32 *)&buffer_1[8] - value_101 > 0);
    }
    if ((uint64)text_17 >= player_list_block) {
        text_14 = text_17 + 100;
        if (!value_147)
            text_14 = text_17 + 500;
        player_list_block = (int64)text_14;
        build_online_menu_page();
        pointer_22 = &online_client_data_42f6204;
        pointer_23 = &online_client_data_44177ac;
        value_116 = 0;
        value_148 = 0;
        do {
            current_voice_talk_record_3 = (int64)pointer_22;
            pointer_27 = pointer_23;
            *(uint64 *)vector_5.m256_f32 = value_116;
            value_117 = *((uint8 *)&player_list_rows + value_116);
            if (value_117) {
                value_118 = (uint32)(56 * value_116 - 504);
                if (value_116 < 9)
                    value_118 = 56 * value_116;
                value_119 = 96 * value_118 + 574236;
                if (value_116 < 9)
                    value_119 = 96 * value_118 + 64;
                value_120 = 0;
                do {
                    if (memcmp(pointer_23, pointer_22, 0x60u)) {
                        if (is_direct_memory_access_enabled) {
                            if ((uint32)copy_game_memory_direct(value_119 + text_16, pointer_23, 0x60u, 1))
                                goto LABEL_102;
                        } else if ((uint32)write_game_memory((void *)pid, (int)value_119 + (int)text_16, pointer_23, 96)) {
                            goto LABEL_102;
                        }
                        wide_7 = pointer_23[1];
                        wide_6 = *pointer_23;
                        wide_9 = pointer_23[3];
                        wide_8 = pointer_23[2];
                        wide_11 = pointer_23[5];
                        wide_10 = pointer_23[4];
                        value_117 = *((uint8 *)&player_list_rows + *(uint64 *)vector_5.m256_f32);
                        value_148 = 1;
                        pointer_22[4] = wide_10;
                        pointer_22[5] = wide_11;
                        pointer_22[2] = wide_8;
                        pointer_22[3] = wide_9;
                        *pointer_22 = wide_6;
                        pointer_22[1] = wide_7;
                    }
                    ++value_120;
                    value_119 += 96;
                    pointer_22 += 6;
                    pointer_23 += 6;
                } while (value_120 < value_117);
            }
            value_116 = *(uint64 *)vector_5.m256_f32 + 1LL;
            pointer_22 = (uint128 *)(current_voice_talk_record_3 + 5376);
            pointer_23 = pointer_27 + 336;
        } while (*(uint64 *)vector_5.m256_f32 != 13);
        if (!(previous_player_rows ^ player_list_rows |
              *(int64 *)((char *)&previous_player_rows + 6) ^ *(int64 *)((char *)&player_list_rows + 6))) {
            wide_28 = *(uint128 *)online_menu_title;
            wide_29 = *(uint128 *)&online_menu_title[16];
            current_online_menu_title_tail = (uint64)online_menu_title_tail;
            current_previous_player_title_tail = (uint64)previous_player_title_tail;
            wide_30 = JOIN128(*((uint64 *)&wide_28 + 1), *(uint64 *)online_menu_title) ^ *(uint128 *)ymmword_42F61CA.m256_f32;
            *(uint64 *)&wide_33 = online_menu_title_tail ^ previous_player_title_tail;
            *((uint64 *)&wide_33 + 1) =
                *((uint64 *)&current_online_menu_title_tail + 1) ^ *((uint64 *)&current_previous_player_title_tail + 1);
            wide_31 = wide_33;
            wide_32 = 0u;
            *(uint64 *)&wide_34 = wide_30 | online_menu_title_tail ^ previous_player_title_tail;
            *((uint64 *)&wide_34 + 1) = *((uint64 *)&wide_30 + 1) | *((uint64 *)&wide_31 + 1);
            *(uint128 *)vector_4.m256i_i8 = wide_34;
            *(uint128 *)&vector_4.m256i_u64[2] =
                JOIN128(*((uint64 *)&wide_29 + 1), *(uint64 *)&online_menu_title[16]) ^ *(uint128 *)&ymmword_42F61CA.m256_f32[4] |
                JOIN128(*((uint64 *)&wide_32 + 1), 0);
            if (v256_ptestz(vector_4, vector_4)) {
                if (v_ptestz((Vec128)(online_menu_subtitle ^ online_client_block_42f61f2),
                             (Vec128)(online_menu_subtitle ^ online_client_block_42f61f2))) {
                    if (!(uint32)value_148)
                        goto LABEL_102;
                LABEL_702:
                    LOW32(ptr_[0].m256_f32[0]) = ++HIGH32(menu_request_header);
                    write_menu_memory(text_16 + 4, ptr_, 4u);
                    goto LABEL_102;
                }
            }
        }
        if (!(uint32)write_menu_memory(text_16 + 24, online_menu_title, 0x28u) &&
            !(uint32)write_menu_memory(text_16 + 48460, &online_menu_subtitle, 0xFu) &&
            !(uint32)write_menu_memory(text_16 + 601116, &has_player_list_header, 5u) &&
            !(uint32)write_menu_memory(text_16 + 48448, (int64)&player_list_rows + 3, 6u) &&
            !(uint32)write_menu_memory(text_16 + 13, &player_list_rows, 3u)) {
            *(int64 *)((char *)&previous_player_rows + 6) = *(int64 *)((char *)&player_list_rows + 6);
            previous_player_rows = player_list_rows;
            previous_player_title = *(Vec256 *)online_menu_title;
            previous_player_title_tail = online_menu_title_tail;
            online_client_block_42f61f2 = online_menu_subtitle;
            goto LABEL_702;
        }
    }
LABEL_102:
    if (!online_client_int_411e5e0) {
        pointer_3 = fopen("/data/leonida/config/vi2gether.login", "rb");
        online_client_int_411e5e0 = 1;
        if (pointer_3) {
            pointer_4 = pointer_3;
            if (fread(ptr_, 1u, 0x28u, pointer_3) == 40 &&
                (uint32)sanitize_player_name(&login_file_record, (int64)&ptr_[0].m256_f32[4], 24)) {
                account_identity_block = *(uint128 *)ptr_[0].m256_f32;
                is_logged_in = 1;
                login_state = 4;
                HIGH32(account_request_state) = 1;
            }
            fclose(pointer_4);
            memset(ptr_, 0, 40);
        }
    }
    current_is_online_connected = is_online_connected;
    if (is_online_connected == 2) {
        value_20 = (uint64)text_17;
        if ((uint16)online_session_id == published_session_id) {
            if (account_request_length && (uint64)text_17 >= account_request_next_at) {
                value_21 = account_request_tries--;
                if (value_21 <= 0) {
                    account_request_length = 0;
                    account_request_payload = 0;
                    account_request_payload_b = 0;
                    account_request_payload_c = 0;
                    account_request_payload_d = 0u;
                    if (login_state != 4) {
                        build_login_qr_code(0);
                        online_status_revision = 0;
                        strcpy(online_status_text, "Server down or blocked by your network");
                        log_printf("vi2gether: %s");
                        value_71 = 1;
                        if (online_menu_revision != -1)
                            value_71 = online_menu_revision + 1;
                        online_menu_revision = value_71;
                        online_status_revision = value_71;
                    }
                } else {
                    account_request_next_at = (int64)(text_17 + 500);
                    send_encrypted_packet((void *)(uint8)account_request_type, (int)&account_request_payload,
                                          (uint32)account_request_length);
                }
            }
        } else {
            published_session_id = online_session_id;
            account_request_length = 0;
            if (is_logged_in)
                HIGH32(account_request_state) = 1;
            if ((login_state & 0xFFFFFFFE) == 2)
                LOW32(account_request_state) = 1;
        }
        if (!account_request_length && !(uint32)session_request_state && !(uint32)pending_social_request) {
            if ((uint32)account_request_state) {
                account_request_state = 0;
                build_login_qr_code(1);
                value_23 = 32;
            LABEL_139:
                send_account_request(value_23, value_20);
                goto LABEL_145;
            }
            if (HIGH32(account_request_state)) {
                HIGH32(account_request_state) = 0;
                value_23 = 34;
                goto LABEL_139;
            }
            if ((login_state & 0xFFFFFFFE) == 2 && value_20 >= login_code_expires_at) {
                build_login_qr_code(0);
                set_online_status_text("The code expired, try again");
                goto LABEL_145;
            }
            if ((login_state & 0xFFFFFFFE) == 2 && value_20 >= account_poll_at) {
                value_23 = 33;
                account_poll_at = value_20 + 2000;
                goto LABEL_139;
            }
        }
    } else {
        account_request_length = 0;
        value_20 = (uint64)text_17;
        if ((login_state & 0xFFFFFFFE) == 2 || (current_account_request_state = account_request_state,
                                                !((uint32)account_request_state | is_online_connected | login_state ^ 1))) {
            build_login_qr_code(0);
            current_account_request_state = account_request_state;
            current_is_online_connected = is_online_connected;
        }
        value_22 = current_account_request_state == 0 || current_is_online_connected != 0;
        if (value_22 || is_login_file_checked || !is_online_enabled || is_online_key_missing) {
            if (value_22)
                goto LABEL_145;
            LOW32(account_request_state) = 0;
            build_login_qr_code(0);
        } else {
            online_connection = open_online_connection(value_20);
            is_login_file_checked = 1;
            if (!online_connection)
                goto LABEL_145;
            online_connection_2 = online_connection;
            LOW32(account_request_state) = 0;
            build_login_qr_code(0);
            log_printf("vi2gether: server failed (%s)");
            is_online_connected = 0;
            if ((online_session_status & 0xFFFFFFFD) == 1) {
                memset(session_member_slots, 0, 0x800u);
                session_member_count = 0;
                memset(&session_member_table, 0, 0x810u);
                has_roster_sequence = 0;
                own_session_member_id = 0;
                roster_entry_count = 0;
                session_player_counts = 0;
                session_voice_state = 0;
                online_session_status = 0;
            }
            if ((uint8)session_phase) {
                finish_session_rejoin(-online_connection_2, 1);
            } else {
                BYTE2(ymmword_36C1300.m256_f32[5]) = online_connection_2;
                BYTE2(ymmword_36C1320.m256_f32[5]) = 1;
            }
            close_online_connection();
        }
        online_status_revision = 0;
        strcpy(online_status_text, "Server down or blocked by your network");
        log_printf("vi2gether: %s");
        value_24 = 1;
        if (online_menu_revision != -1)
            value_24 = online_menu_revision + 1;
        online_menu_revision = value_24;
        online_status_revision = value_24;
    }
LABEL_145:
    if (is_online_connected != 2 || (uint32)online_session_status != 2) {
        if (DWORD2(pending_social_request) | (uint32)pending_social_request) {
            LOW32(pending_social_request) = 0;
            DWORD2(pending_social_request) = 0;
            show_online_notice("Message not sent");
        }
        goto LABEL_160;
    }
    if ((uint32)pending_social_request && value_20 >= social_request_next_at) {
        value_25 = DWORD1(pending_social_request)--;
        if (value_25 <= 0) {
            LOW32(pending_social_request) = 0;
            show_online_notice("Message not sent");
            if (DWORD2(pending_social_request))
                goto LABEL_152;
            goto LABEL_160;
        }
        social_request_next_at = value_20 + 500;
        send_encrypted_packet((char *)&loc_24 + 1, (int)&server_member_list, (uint32)pending_social_request);
    }
    if (DWORD2(pending_social_request)) {
    LABEL_152:
        if (!(uint32)pending_social_request && !account_request_length && !(uint32)session_request_state) {
            social_request_token = ++online_client_short_411eff2 | 0xC000;
            LOW16(server_member_list) = online_client_short_411eff2 | 0xC000;
            social_request_next_at = value_20 + 500;
            current_social_request_started_at = value_20;
            if (HIGH32(pending_social_request))
                current_social_request_started_at = social_request_started_at;
            social_request_started_at = current_social_request_started_at;
            pending_social_request = 0x5000000A8uLL;
            send_encrypted_packet((char *)&loc_24 + 1, (int)&server_member_list, 168);
            strnlen(string, 0xA0u);
            log_printf("vi2gether: chat sent (%d bytes)");
        }
    }
LABEL_160:
    buffer_1[0] = 0;
    current_voice_talk_record_3 = voice_talk_record;
    if (!online_client_data_35662a4) {
        online_client_data_35662a4 = 1;
        load_or_save_online_config(0);
    }
    current_online_session_status = online_session_status;
    if (is_online_connected == 2 && (uint32)online_session_status == 2 && value_20 >= online_client_long_35662d8) {
        *(uint64 *)ptr_[0].m256_f32 = 0;
        online_menu_color_2 = read_online_menu_color();
        if (current_voice_talk_record_3) {
            if (is_direct_memory_access_enabled)
                copy_game_memory_direct(current_voice_talk_record_3 + 48732, buffer_1, 1u, 0);
            else
                read_game_memory((void *)pid, current_voice_talk_record_3 + 48732, buffer_1, 1);
        }
        value_26 = 0;
        if (buffer_1[0] < 7u)
            value_26 = buffer_1[0];
        LOW8(ptr_[0].m256_f32[0]) = value_26;
        BYTE2(ptr_[0].m256_f32[0]) = BYTE2(online_menu_color_2);
        HIGH8(ptr_[0].m256_f32[0]) = BYTE1(online_menu_color_2);
        LOW8(ptr_[0].m256_f32[1]) = online_menu_color_2;
        send_encrypted_packet(&loc_28, (int)ptr_, 8);
        online_client_long_35662d8 = value_20 + 1500;
        current_online_session_status = online_session_status;
    }
    if (current_online_session_status != 2 && received_roster_version) {
        pthread_mutex_lock(&online_state_lock);
        memset(&online_player_data, 0, 0x80800u);
        received_roster_version = 0;
        pthread_mutex_unlock(&online_state_lock);
    }
    if (data_356629c == 1 && online_client_data_35662a0 && value_20 >= online_client_data_35662a8)
        online_client_data_35662a0 = 0;
    if (current_voice_talk_record_3 && current_voice_talk_record_3 != last_menu_request_stamp) {
        *(uint128 *)ymmword_35E6B5C.m256_f32 = 0u;
        *(uint128 *)&ymmword_35E6B5C.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35E6B3C.m256_f32 = 0u;
        *(uint128 *)&ymmword_35E6B3C.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35E6B1C.m256_f32 = 0u;
        *(uint128 *)&ymmword_35E6B1C.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35E6AFC.m256_f32 = 0u;
        *(uint128 *)&ymmword_35E6AFC.m256_f32[4] = 0u;
        memset(&published_member_slots, 255, 0x4B4u);
        published_status_pair = -1;
        last_menu_request_stamp = current_voice_talk_record_3;
    }
    pthread_mutex_lock(&online_state_lock);
    current_session_member_count = session_member_count;
    if ((uint32)online_session_status != 2 || session_member_count <= 0) {
        LOW32(value_148) = 0;
        value_41 = 0;
        goto LABEL_235;
    }
    text_1 = (char *)&online_client_data_42f5189;
    value_27 = 0;
    LOW32(value_148) = 0;
    value_153 = current_voice_talk_record_3 + 49948;
    do {
        value_28 = -2128831035;
        value_29 = ((uint8 *)&session_member_slots)[32 * value_27 + 8];
        if (value_29) {
            pointer_5 = (uint8 *)text_1;
            do {
                value_28 = 16777619 * (value_28 ^ value_29);
                value_29 = *pointer_5++;
            } while (value_29);
        }
        pointer_6 = &((uint8 *)&session_member_slots)[32 * value_27];
        value_30 = *(uint16 *)pointer_6;
        current_server_message_stamp = server_message_stamp;
        value_31 = -1;
        current_online_player_data = &online_player_data;
        for (j = 0; j != 32; ++j) {
            if (*(uint16 *)current_online_player_data == value_30) {
                if (value_30)
                    goto LABEL_207;
            LABEL_204:
                value_32 = 1;
                goto LABEL_228;
            }
            if (*(uint16 *)current_online_player_data) {
                if (value_31 < 0 && (uint64)(server_message_stamp - current_online_player_data[6]) >= 0xBB9)
                    goto LABEL_188;
            } else if (value_31 < 0 || *((uint16 *)&online_state_lock + 8224 * (uint32)value_31 + 48)) {
            LABEL_188:
                value_31 = j;
            }
            current_online_player_data += 2056;
        }
        if (!value_30 || value_31 < 0)
            goto LABEL_204;
        j = (uint32)value_31;
        *(uint64 *)vector_5.m256_f32 = server_message_stamp;
        pointer_27 = (uint128 *)value_27;
        text_19 = text_1;
        pointer_7 = (uint16 *)((char *)&online_state_lock + 16448 * (uint32)value_31 + 96);
        if (*pointer_7 == value_30)
            value_151 = *((uint64 *)&online_state_lock + 2056 * (uint32)value_31 + 19);
        else
            value_151 = 0;
        memset(pointer_7, 0, 0x4040u);
        value_33 = value_151;
        value_34 = *(uint64 *)vector_5.m256_f32;
        value_27 = (int64)pointer_27;
        text_1 = text_19;
        *pointer_7 = value_30;
        *((uint32 *)pointer_7 + 2) = 0xFFFFFF;
        *((uint64 *)pointer_7 + 7) = value_33;
        *((uint64 *)pointer_7 + 6) = value_34;
        current_server_message_stamp = value_34;
    LABEL_207:
        *(uint64 *)vector_5.m256_f32 = current_server_message_stamp;
        value_35 = *((uint32 *)&online_state_lock + 4112 * j + 28);
        if (value_35 && value_35 != value_28 && (pointer_6[4] & 1) == 0) {
            pointer_27 = (uint128 *)value_27;
            text_3 = text_1;
            memset((char *)&online_state_lock + 16448 * j + 96, 0, 0x4040u);
            value_27 = (int64)pointer_27;
            text_1 = text_3;
            *((uint16 *)&online_state_lock + 8224 * j + 48) = value_30;
            *((uint32 *)&online_state_lock + 4112 * j + 26) = 0xFFFFFF;
        }
        value_36 = *(uint64 *)vector_5.m256_f32;
        *((uint32 *)&online_state_lock + 4112 * j + 28) = value_28;
        *((uint64 *)&online_state_lock + 2056 * j + 18) = value_36;
        if (*((uint64 *)&online_state_lock + 2056 * j + 19)) {
            if (!current_voice_talk_record_3)
                goto LABEL_221;
        } else {
            *((uint64 *)&online_state_lock + 2056 * j + 19) = text_17;
            if (!current_voice_talk_record_3)
                goto LABEL_221;
        }
        if (*((uint8 *)&online_state_lock + 16448 * j + 99) != 2 ||
            *((uint32 *)&online_state_lock + 4112 * j + 27) == *((uint32 *)&online_state_lock + j + 131611) ||
            ((text_4 = text_1, !is_direct_memory_access_enabled)
                 ? (write_game_memory_2 = write_game_memory((void *)pid, (int)value_153 + ((uint32)j << 14),
                                                            (int64)&online_state_lock + 16448 * j + 160, 0x4000))
                 : (write_game_memory_2 =
                        copy_game_memory_direct(value_153 + (j << 14), (int64)&online_state_lock + 16448 * j + 160, 0x4000u, 1)),
             text_1 = text_4, write_game_memory_2)) {
        LABEL_221:
            if (*((uint8 *)&online_state_lock + 16448 * j + 99) == 2)
                goto LABEL_222;
        LABEL_223:
            value_37 = *((uint8 *)&online_state_lock + 16448 * j + 101) && !*((uint8 *)&online_state_lock + 16448 * j + 116) ||
                       (uint64)&text_17[-*((uint64 *)&online_state_lock + 2056 * j + 19)] >= 0xFA0;
        } else {
            *((uint32 *)&online_state_lock + j + 131611) = *((uint32 *)&online_state_lock + 4112 * j + 27);
            if (*((uint8 *)&online_state_lock + 16448 * j + 99) != 2)
                goto LABEL_223;
        LABEL_222:
            value_37 = 1;
            if (*((uint32 *)&online_state_lock + 4112 * j + 27) != *((uint32 *)&online_state_lock + j + 131611))
                goto LABEL_223;
        }
        value_38 = *((uint8 *)&online_state_lock + 16448 * j + 102) | value_37;
        value_39 = value_148;
        LOW8(value_39) = value_38 + value_148;
        value_40 = (uint32)online_session_status == 2;
        *((uint8 *)&online_state_lock + 16448 * j + 102) = value_38;
        current_session_member_count = session_member_count;
        LOW32(value_148) = value_39;
        value_32 = value_40;
    LABEL_228:
        ++value_27;
        if (!value_32)
            break;
        text_1 += 32;
    } while (value_27 < current_session_member_count);
    value_20 = (uint64)text_17;
    value_41 = value_27;
LABEL_235:
    pthread_mutex_unlock(&online_state_lock);
    if (current_voice_talk_record_3) {
        if ((uint8)published_status_pair != value_41 || HIGH8(published_status_pair) != (uint8)value_148) {
            LOW8(ptr_[0].m256_f32[0]) = value_41;
            BYTE1(ptr_[0].m256_f32[0]) = value_148;
            if (is_direct_memory_access_enabled) {
                if (!(uint32)copy_game_memory_direct(current_voice_talk_record_3 + 48736, ptr_, 2u, 1))
                    goto LABEL_240;
            } else if (!(uint32)write_game_memory((void *)pid, (int)current_voice_talk_record_3 + 48736, ptr_, 2)) {
            LABEL_240:
                published_status_pair = LOW16(ptr_[0].m256_f32[0]);
            }
        }
        current_online_session_status_2 = online_session_status;
        if (published_member_slots == 0 && (uint32)online_session_status != 2 || value_20 < invite_cooldown_until)
            goto LABEL_346;
        LOW32(value_42) = 0;
        invite_cooldown_until = value_20 + 250;
        memset(ptr_, 0, 0x4B4u);
        pthread_mutex_lock(&online_state_lock);
        if ((uint32)online_session_status != 2)
            goto LABEL_293;
        value_42 = 0;
        value_43 = 0;
    LABEL_245:
        if (value_43 >= session_member_count || value_42 > 0x1F)
            goto LABEL_292;
        pointer_8 = &((uint8 *)&session_member_slots)[32 * value_43++ + 8];
        while (1) {
            value_44 = *((uint16 *)pointer_8 - 4);
            if (value_44)
                break;
            value_45 = value_43 - session_member_count + 1;
            ++value_43;
            pointer_8 += 32;
            if (value_45 == 1)
                goto LABEL_292;
        }
        pointer_9 = &ptr_[1].m256_f32[9 * value_42 + 5];
        pointer_10 = &online_client_data_35662f8;
        value_46 = 0;
        while (1) {
            value_47 = *((uint16 *)pointer_10 - 4);
            if (value_47 == value_44)
                break;
            ++value_46;
            pointer_10 += 4112;
            if (value_46 == 32) {
                value_48 = 0xFFFFFF;
                LOW32(value_46) = 32;
                goto LABEL_256;
            }
        }
        value_48 = *pointer_10;
    LABEL_256:
        value_49 = *(pointer_8 - 4) & 1;
        *(uint32 *)pointer_9 = value_48 | (value_49 << 24);
        *((uint16 *)pointer_9 + 4) = *((uint16 *)pointer_8 - 3);
        if (value_47 == value_44) {
            value_50 = 16448LL * (uint32)value_46;
            value_40 = *((uint8 *)&online_state_lock + value_50 + 99) == 2;
            *((uint8 *)pointer_9 + 10) = *((uint8 *)&online_state_lock + value_50 + 98);
            if (value_40) {
                value_51 = *((uint32 *)&online_state_lock + (uint32)value_46 + 131611);
                if (value_51 != *(uint32 *)((char *)&online_state_lock + value_50 + 108)) {
                    LOW8(value_46) = -1;
                    value_51 = 0;
                }
                goto LABEL_263;
            }
        } else {
            *((uint8 *)pointer_9 + 10) = 0;
        }
        value_51 = 0;
        LOW8(value_46) = -1;
    LABEL_263:
        *((uint8 *)pointer_9 + 11) = value_46;
        *((uint32 *)pointer_9 + 1) = value_51;
        text_5 = pointer_8;
        if (value_49) {
            text_5 = "Player";
            if ((uint8)login_file_record)
                text_5 = (char *)&login_file_record;
            if (login_state != 4)
                text_5 = "Player";
        }
        text_6 = (char *)(pointer_9 + 3);
        snprintf(text_6, 0x18u, "%s", text_5);
        if ((*(pointer_8 - 4) & 1) == 0)
            goto LABEL_291;
        text_7 = "you";
        if (notice_display_mode != 1)
            goto LABEL_281;
        value_52 = ((int *)&notice_record)[0];
        text_7 = "you";
        if ((uint32)(((int *)&notice_record)[0] - 0x20000) < 0xFFFE0001)
            goto LABEL_281;
        value_53 = 0;
        while (1) {
            value_54 = (value_52 + value_53) >> 1;
            value_55 = 2 * value_54;
            value_56 = ((int *)&notice_record)[value_55 + 2];
            if (value_56 <= 0x50B8D09B) {
                value_54 = value_52;
                value_53 = ((value_52 + value_53) >> 1) + 1;
            } else if (value_56 == 1354289308) {
                value_57 = (uint32)((int *)&notice_record)[value_55 + 3];
                text_7 = "you";
                if (value_57 <= 0xFFFFE) {
                    text_7 = (char *)notice_record + value_57;
                    if (!*((uint8 *)notice_record + value_57))
                        text_7 = "you";
                }
            LABEL_281:
                value_58 = snprintf(s, 0x10u, " (%s)", text_7);
                value_59 = strlen(text_6);
                value_60 = 15;
                if (value_58 < 15)
                    value_60 = value_58;
                value_61 = 23 - value_60;
                if (23 - value_60 >= value_59)
                    value_61 = value_59;
                if (value_61 > 0) {
                    while (text_6[value_61] <= -65) {
                        if (value_61-- <= 1) {
                            value_61 = 0;
                            break;
                        }
                    }
                }
                if (value_58 <= 11)
                    snprintf(&text_6[value_61], 24LL - value_61, "%s", s);
            LABEL_291:
                ++value_42;
                if ((uint32)online_session_status != 2) {
                LABEL_292:
                    value_20 = (uint64)text_17;
                LABEL_293:
                    pthread_mutex_unlock(&online_state_lock);
                    value_62 = online_client_data_35662b0;
                    if (online_client_data_35662b0 >= (int)value_42) {
                        value_62 = 0;
                        online_client_data_35662b0 = 0;
                    }
                    LOW8(ptr_[0].m256_f32[0]) = value_42;
                    BYTE1(ptr_[0].m256_f32[0]) = value_62;
                    text_8 = "Private";
                    if (LOW8(ymmword_36C1320.m256_f32[5]) == 1)
                        text_8 = "Public";
                    value_63 = *text_8;
                    if (*text_8) {
                        pointer_11 = (uint8 *)(text_8 + 1);
                        value_64 = -2128831035;
                        do {
                            value_64 = 16777619 * (value_64 ^ value_63);
                            value_63 = *pointer_11++;
                        } while (value_63);
                    } else {
                        value_64 = -2128831035;
                    }
                    if (notice_display_mode == 1) {
                        value_65 = ((int *)&notice_record)[0];
                        if ((uint32)(((int *)&notice_record)[0] - 0x20000) >= 0xFFFE0001) {
                            value_67 = 0;
                            do {
                                value_68 = (value_65 + value_67) >> 1;
                                value_69 = 2 * value_68;
                                if (((int *)&notice_record)[value_69 + 2] < value_64) {
                                    value_68 = value_65;
                                    value_67 = ((value_65 + value_67) >> 1) + 1;
                                } else if (((int *)&notice_record)[value_69 + 2] <= value_64) {
                                    value_70 = (uint32)((int *)&notice_record)[value_69 + 3];
                                    if (value_70 <= 0xFFFFE && *((uint8 *)notice_record + value_70))
                                        text_8 = (char *)notice_record + value_70;
                                    break;
                                }
                                value_65 = value_68;
                            } while (value_67 < value_68);
                        }
                    }
                    value_66 = 32;
                    if (BYTE1(ymmword_36C1320.m256_f32[5]))
                        value_66 = BYTE1(ymmword_36C1320.m256_f32[5]);
                    snprintf((char *)&ptr_[0].m256_f32[1], 0x30u, "%s %d/%d", text_8, value_42, value_66);
                    if (memcmp(ptr_, &published_member_slots, 0x4B4u)) {
                        if (is_direct_memory_access_enabled) {
                            if (!(uint32)copy_game_memory_direct(current_voice_talk_record_3 + 48744, ptr_, 0x4B4u, 1))
                                goto LABEL_325;
                        } else if (!(uint32)write_game_memory((void *)pid, (int)current_voice_talk_record_3 + 48744, ptr_, 1204)) {
                        LABEL_325:
                            *(uint32 *)s = ++online_client_int_35662d0;
                            memcpy(&published_member_slots, ptr_, 0x4B4u);
                            if (is_direct_memory_access_enabled)
                                copy_game_memory_direct(current_voice_talk_record_3 + 48740, s, 4u, 1);
                            else
                                write_game_memory((void *)pid, current_voice_talk_record_3 + 48740, s, 4);
                        }
                    }
                    current_online_session_status_2 = online_session_status;
                LABEL_346:
                    if (current_online_session_status_2 == 2) {
                        if (data_356629c) {
                            if (data_356629c == 1) {
                                if (online_client_data_35662a0) {
                                    value_74 = last_menu_request_stamp == current_voice_talk_record_3;
                                    if (value_20 < online_client_data_35662a8) {
                                    LABEL_354:
                                        LOW8(text_16) = value_74;
                                        if (is_direct_memory_access_enabled)
                                            copy_game_memory_direct(current_voice_talk_record_3 + 48733, &text_16, 1u, 1);
                                        else
                                            write_game_memory((void *)pid, current_voice_talk_record_3 + 48733, &text_16, 1);
                                        goto LABEL_357;
                                    }
                                }
                            }
                        } else {
                            value_74 = last_menu_request_stamp == current_voice_talk_record_3;
                            if (!online_client_data_35662a0)
                                goto LABEL_354;
                        }
                    }
                    value_74 = 0;
                    goto LABEL_354;
                }
                goto LABEL_245;
            }
            value_52 = value_54;
            if (value_53 >= value_54) {
                text_7 = "you";
                goto LABEL_281;
            }
        }
    }
    LOW8(text_16) = 0;
LABEL_357:
    pthread_mutex_lock(&online_state_lock);
    value_75 = 0;
    value_76 = 0;
    value_77 = 0;
    do {
        value_78 = *((uint8 *)&online_state_lock + value_76 + 99);
        LOW32(value_79) = 1;
        if (value_78 != 1) {
            LOW32(value_79) = 0;
            if (*(uint16 *)((char *)&online_state_lock + value_76 + 96)) {
                if (!value_78 && *((uint8 *)&online_state_lock + value_76 + 116))
                    value_79 = value_20 >= *(uint64 *)((char *)&online_state_lock + value_76 + 136);
            }
        }
        value_75 += value_79;
        value_76 += 16448;
        value_77 |= value_78 == 3;
    } while (value_76 != 526336);
    for (k = value_77 + value_75; k > data_3566298; ++data_3566298) {
        if (data_3566298 > 2)
            break;
        pthread_attr_init(s);
        pthread_attr_setdetachstate(s, 1);
        pthread_attr_setstacksize(s, 0x100000u);
        value_80 = pthread_create(ptr_, s, (void *(*)(void *))download_avatars_thread, 0);
        pthread_attr_destroy(s);
        if (value_80)
            break;
    }
    pthread_mutex_unlock(&online_state_lock);
    current_voice_talk_record = voice_talk_record;
    BYTE2(text_16) = 0;
    LOW16(text_16) = 1;
    LOW8(text_18) = 0;
    *(uint32 *)buffer_1 = 0;
    if (!online_client_int_4429edc) {
        online_client_int_4429edc = 1;
        pointer_12 = fopen("/data/leonida/config/vi2gether.acc", "rb");
        if (!pointer_12)
            goto LABEL_385;
        pointer_13 = pointer_12;
        value_81 = 0;
        if (fread(recent_players_header, 1u, 0x108u, pointer_12) == 264 && LOW32(recent_players_header[0].m256_f32[0]) == 826361650)
            value_81 = LOW32(recent_players_header[0].m256_f32[1]) < 9;
        fclose(pointer_13);
        if (value_81 && LOW32(recent_players_header[0].m256_f32[1]) != 0) {
            value_82 = 0;
            value_83 = 32LL * LOW32(recent_players_header[0].m256_f32[1]);
            do {
                value_85 = BYTE1(recent_players_header[value_82 / 0x20 + 1].m256_f32[0]);
                LOW8(recent_players_header[value_82 / 0x20 + 1].m256_f32[0]) =
                    LOW8(recent_players_header[value_82 / 0x20 + 1].m256_f32[0]) == 1;
                if (value_85 != 1)
                    goto LABEL_375;
                vector_2 = (Vec128)LOW32(recent_players_header[value_82 / 0x20].m256_f32[4]);
                if (AS_FLOAT(vector_2.m128_i32[0] & 0x7FFFFFFF) >= 20000.0)
                    goto LABEL_375;
                vector_3 = (Vec128)LOW32(recent_players_header[value_82 / 0x20].m256_f32[5]);
                if (AS_FLOAT(vector_3.m128_i32[0] & 0x7FFFFFFF) >= 20000.0)
                    goto LABEL_375;
                amount_1 = recent_players_header[value_82 / 0x20].m256_f32[6];
                value_84 = 0;
                if (amount_1 <= -100.0 || amount_1 >= 2000.0)
                    goto LABEL_376;
                if (AS_FLOAT(LOW32(recent_players_header[value_82 / 0x20].m256_f32[7]) & 0x7FFFFFFF) < 7.0)
                    value_84 = (v_cmpneqss(vector_2, (Vec128)0LL).m128_u8[0] | v_cmpneqss(vector_3, (Vec128)0LL).m128_u8[0]) & 1;
                else
                LABEL_375:
                    value_84 = 0;
            LABEL_376:
                BYTE1(recent_players_header[value_82 / 0x20 + 1].m256_f32[0]) = value_84;
                value_82 += 32LL;
            } while (value_83 != value_82);
        }
        if (!value_81) {
        LABEL_385:
            online_client_long_4429eb8 = 0;
            *(uint128 *)recent_players_header[0].m256_f32 = 0u;
            *(uint128 *)&recent_players_header[0].m256_f32[4] = 0u;
            *(uint128 *)ymmword_4429E98.m256_f32 = 0u;
            *(uint128 *)&ymmword_4429E98.m256_f32[4] = 0u;
            *(uint128 *)ymmword_4429E78.m256_f32 = 0u;
            *(uint128 *)&ymmword_4429E78.m256_f32[4] = 0u;
            *(uint128 *)ymmword_4429E58.m256_f32 = 0u;
            *(uint128 *)&ymmword_4429E58.m256_f32[4] = 0u;
            *(uint128 *)ymmword_4429E38.m256_f32 = 0u;
            *(uint128 *)&ymmword_4429E38.m256_f32[4] = 0u;
            *(uint128 *)ymmword_4429E18.m256_f32 = 0u;
            *(uint128 *)&ymmword_4429E18.m256_f32[4] = 0u;
            *(uint128 *)ymmword_4429DF8.m256_f32 = 0u;
            *(uint128 *)&ymmword_4429DF8.m256_f32[4] = 0u;
            *(uint128 *)ymmword_4429DD8.m256_f32 = 0u;
            *(uint128 *)&ymmword_4429DD8.m256_f32[4] = 0u;
            recent_players_header[0].m256_f32[0] = 0.0000000028125666;
        }
    }
    if (!(uint64)account_discord_id) {
        value_86 = 1;
        value_89 = 1;
        if (LOW32(recent_players_header[0].m256_f32[1]))
            value_89 = *(uint64 *)&recent_players_header[0].m256_f32[2];
        if (is_logged_in)
            value_86 = value_89;
        if (current_voice_talk_record)
            goto LABEL_396;
        goto LABEL_626;
    }
    value_86 = 2;
    value_87 = 0xBF58476D1CE4E5B9LL * (account_discord_id ^ ((uint64)account_discord_id >> 30));
    value_88 = 0x94D049BB133111EBLL * (value_87 ^ (value_87 >> 27));
    if ((value_88 ^ (value_88 >> 31)) >= 3)
        value_86 =
            value_88 ^ ((0x94D049BB133111EBLL *
                         (value_87 ^ ((0xBF58476D1CE4E5B9LL * ((uint64)account_discord_id ^ ((uint64)account_discord_id >> 30))) >> 27))) >>
                        31);
    if (!current_voice_talk_record)
        goto LABEL_626;
LABEL_396:
    if (value_86 != online_client_long_4429ec0 || current_voice_talk_record != online_client_long_4429ec8) {
        value_92 = LOW32(recent_players_header[0].m256_f32[1]);
        memset(ptr_, 0, 24);
        if (LOW32(recent_players_header[0].m256_f32[1])) {
            pointer_15 = &recent_players_header[0].m256_f32[2];
            value_93 = 0;
            do {
                if (*(uint64 *)pointer_15 == value_86) {
                    wide_1 = AT(uint128, pointer_15, 2);
                    value_94 = *(uint64 *)pointer_15;
                    *(uint64 *)&ptr_[0].m256_f32[4] = *((uint64 *)pointer_15 + 3);
                    value_92 = value_93;
                    *(uint128 *)ptr_[0].m256_f32 = wide_1;
                    goto LABEL_415;
                }
                ++value_93;
                pointer_15 += 8;
            } while (LOW32(recent_players_header[0].m256_f32[1]) != value_93);
            if (LOW32(recent_players_header[0].m256_f32[1]) <= 7)
                goto LABEL_410;
            value_92 = LOW32(recent_players_header[0].m256_f32[1]) - 1;
        } else {
        LABEL_410:
            ++LOW32(recent_players_header[0].m256_f32[1]);
        }
        value_94 = value_86;
    LABEL_415:
        memmove(&ymmword_4429DD8.m256_f32[2], &recent_players_header[0].m256_f32[2], 32LL * value_92);
        *(uint64 *)&recent_players_header[0].m256_f32[2] = value_94;
        *(uint64 *)ymmword_4429DD8.m256_f32 = *(uint64 *)&ptr_[0].m256_f32[4];
        *(uint128 *)&recent_players_header[0].m256_f32[4] = *(uint128 *)ptr_[0].m256_f32;
        BYTE1(text_16) = LOW8(ptr_[0].m256_f32[4]) != 0 && is_voice_option_enabled == 0;
        saved_voice_option = is_voice_option_enabled;
        BYTE2(text_16) = BYTE1(ptr_[0].m256_f32[4]);
        if (is_direct_memory_access_enabled)
            copy_game_memory_direct((uint64)0x92C38LL + current_voice_talk_record, buffer_1, 4u, 0);
        else
            read_game_memory((void *)pid, (uint32)0x92C38LL + current_voice_talk_record, buffer_1, 4);
        if (is_direct_memory_access_enabled)
            copy_game_memory_direct(current_voice_talk_record + 601143, &text_18, 1u, 1);
        else
            write_game_memory((void *)pid, current_voice_talk_record + 601143, &text_18, 1);
        if (is_direct_memory_access_enabled) {
            if ((uint32)copy_game_memory_direct(current_voice_talk_record + 601124, (int64)&recent_players_header[0].m256_f32[4], 0x10u, 1))
                goto LABEL_635;
        } else if ((uint32)write_game_memory((void *)pid, (int)current_voice_talk_record + 601124,
                                             (int64)&recent_players_header[0].m256_f32[4], 16)) {
            goto LABEL_635;
        }
        if (is_direct_memory_access_enabled) {
            if ((uint32)copy_game_memory_direct(current_voice_talk_record + 601140, &text_16, 3u, 1))
                goto LABEL_635;
        } else if ((uint32)write_game_memory((void *)pid, (int)current_voice_talk_record + 601140, &text_16, 3)) {
            goto LABEL_635;
        }
        online_client_long_4429ec0 = value_86;
        online_client_long_4429ec8 = current_voice_talk_record;
        menu_box_last_value = *(uint32 *)buffer_1;
        goto LABEL_635;
    }
    current_is_voice_option_enabled = is_voice_option_enabled;
    if (saved_voice_option != is_voice_option_enabled) {
        value_90 = LOW32(recent_players_header[0].m256_f32[1]);
        memset(ptr_, 0, 24);
        if (LOW32(recent_players_header[0].m256_f32[1])) {
            pointer_14 = &recent_players_header[0].m256_f32[2];
            value_91 = 0;
            do {
                if (*(uint64 *)pointer_14 == value_86) {
                    wide_2 = AT(uint128, pointer_14, 2);
                    value_95 = *(uint64 *)pointer_14;
                    *(uint64 *)&ptr_[0].m256_f32[4] = *((uint64 *)pointer_14 + 3);
                    value_90 = value_91;
                    *(uint128 *)ptr_[0].m256_f32 = wide_2;
                    goto LABEL_432;
                }
                ++value_91;
                pointer_14 += 8;
            } while (LOW32(recent_players_header[0].m256_f32[1]) != value_91);
            if (LOW32(recent_players_header[0].m256_f32[1]) <= 7)
                goto LABEL_404;
            value_90 = LOW32(recent_players_header[0].m256_f32[1]) - 1;
        } else {
        LABEL_404:
            ++LOW32(recent_players_header[0].m256_f32[1]);
        }
        value_95 = value_86;
    LABEL_432:
        memmove(&ymmword_4429DD8.m256_f32[2], &recent_players_header[0].m256_f32[2], 32LL * value_90);
        *(uint64 *)&recent_players_header[0].m256_f32[2] = value_95;
        *(uint64 *)ymmword_4429DD8.m256_f32 = *(uint64 *)&ptr_[0].m256_f32[4];
        *(uint128 *)&recent_players_header[0].m256_f32[4] = *(uint128 *)ptr_[0].m256_f32;
        BYTE1(text_16) = LOW8(ptr_[0].m256_f32[4]) != 0 && current_is_voice_option_enabled == 0;
        if (is_direct_memory_access_enabled) {
            if (!(uint32)copy_game_memory_direct((uint64)0x92C35LL + current_voice_talk_record, (int64)&text_16 + 1, 1u, 1))
                goto LABEL_434;
        } else if (!(uint32)write_game_memory((void *)pid, (uint32)0x92C35LL + current_voice_talk_record, (int64)&text_16 + 1, 1)) {
        LABEL_434:
            saved_voice_option = is_voice_option_enabled;
        }
    }
    if (!is_direct_memory_access_enabled) {
        if (!(uint32)read_game_memory((void *)pid, (int)current_voice_talk_record + 601143, &text_18, 1))
            goto LABEL_439;
    LABEL_454:
        if ((uint32)online_session_status != 2)
            goto LABEL_626;
        goto LABEL_455;
    }
    if ((uint32)copy_game_memory_direct(current_voice_talk_record + 601143, &text_18, 1u, 0))
        goto LABEL_454;
LABEL_439:
    if ((uint8)text_18 != 1)
        goto LABEL_454;
    value_96 = LOW32(recent_players_header[0].m256_f32[1]);
    memset(ptr_, 0, 24);
    if (LOW32(recent_players_header[0].m256_f32[1])) {
        pointer_16 = &recent_players_header[0].m256_f32[2];
        value_97 = 0;
        do {
            if (*(uint64 *)pointer_16 == value_86) {
                wide_3 = AT(uint128, pointer_16, 2);
                value_98 = *(uint64 *)pointer_16;
                *(uint64 *)&ptr_[0].m256_f32[4] = *((uint64 *)pointer_16 + 3);
                value_96 = value_97;
                *(uint128 *)ptr_[0].m256_f32 = wide_3;
                goto LABEL_451;
            }
            ++value_97;
            pointer_16 += 8;
        } while (LOW32(recent_players_header[0].m256_f32[1]) != value_97);
        if (LOW32(recent_players_header[0].m256_f32[1]) <= 7)
            goto LABEL_445;
        value_96 = LOW32(recent_players_header[0].m256_f32[1]) - 1;
    } else {
    LABEL_445:
        ++LOW32(recent_players_header[0].m256_f32[1]);
    }
    value_98 = value_86;
LABEL_451:
    memmove(&ymmword_4429DD8.m256_f32[2], &recent_players_header[0].m256_f32[2], 32LL * value_96);
    *(uint64 *)&recent_players_header[0].m256_f32[2] = value_98;
    LOW8(text_18) = 0;
    *(uint64 *)ymmword_4429DD8.m256_f32 = *(uint64 *)&ptr_[0].m256_f32[4];
    LOW8(value_146) = is_voice_option_enabled == 0;
    *(uint128 *)&recent_players_header[0].m256_f32[4] = *(uint128 *)ptr_[0].m256_f32;
    LOW8(ymmword_4429DD8.m256_f32[0]) = 1;
    has_menu_box_value = 1;
    recent_players_save_at = (int64)text_17;
    if (!is_direct_memory_access_enabled) {
        write_game_memory((void *)pid, (uint32)0x92C35LL + current_voice_talk_record, &value_146, 1);
        if (!is_direct_memory_access_enabled)
            goto LABEL_463;
    LABEL_453:
        copy_game_memory_direct(current_voice_talk_record + 601143, &text_18, 1u, 1);
        goto LABEL_454;
    }
    copy_game_memory_direct((uint64)0x92C35LL + current_voice_talk_record, &value_146, 1u, 1);
    if (is_direct_memory_access_enabled)
        goto LABEL_453;
LABEL_463:
    write_game_memory((void *)pid, current_voice_talk_record + 601143, &text_18, 1);
    if ((uint32)online_session_status != 2)
        goto LABEL_626;
LABEL_455:
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct((uint64)0x92C38LL + current_voice_talk_record, buffer_1, 4u, 0))
            goto LABEL_626;
    } else if ((uint32)read_game_memory((void *)pid, (uint32)0x92C38LL + current_voice_talk_record, buffer_1, 4)) {
        goto LABEL_626;
    }
    if (*(uint32 *)buffer_1 == menu_box_last_value ||
        (!is_direct_memory_access_enabled ? (game_memory = read_game_memory((void *)pid, (int)current_voice_talk_record + 601148, s, 16))
                                          : (game_memory = copy_game_memory_direct(current_voice_talk_record + 601148, s, 0x10u, 0)),
         game_memory || AS_FLOAT(*(uint32 *)s & 0x7FFFFFFF) >= 20000.0 || AS_FLOAT(*(uint32 *)&s[4] & 0x7FFFFFFF) >= 20000.0 ||
             *(float *)&s[8] <= -100.0 || *(float *)&s[8] >= 2000.0 || AS_FLOAT(*(uint32 *)&s[12] & 0x7FFFFFFF) >= 7.0 ||
             *(float *)s == 0.0 && *(float *)&s[4] == 0.0)) {
    LABEL_626:
        if (has_menu_box_value)
            goto LABEL_627;
    } else {
        promote_recent_entry(value_86);
        *(uint128 *)&recent_players_header[0].m256_f32[4] = *(uint128 *)s;
        BYTE1(ymmword_4429DD8.m256_f32[0]) = 1;
        menu_box_last_value = *(uint32 *)buffer_1;
        write_menu_memory(current_voice_talk_record + 601124, s, 0x10u);
        write_menu_memory(current_voice_talk_record + 601142, (int64)ymmword_4429DD8.m256_f32 + 1, 1u);
        if (!has_menu_box_value) {
            has_menu_box_value = 1;
            recent_players_save_at = (int64)(text_17 + 20000);
        }
    LABEL_627:
        if ((uint64)text_17 >= recent_players_save_at || (uint32)online_session_status != 2) {
            has_menu_box_value = 0;
            if (snprintf((char *)ptr_, 0x12Cu, "%s.new", "/data/leonida/config/vi2gether.acc") <= 299) {
                pointer_24 = fopen((char *)ptr_, "wb");
                if (pointer_24) {
                    pointer_25 = pointer_24;
                    value_121 = fwrite(recent_players_header, 1u, 0x108u, pointer_24) != 264;
                    if (!(value_121 | (fclose(pointer_25) != 0)) && !rename((char *)ptr_, "/data/leonida/config/vi2gether.acc"))
                        goto LABEL_635;
                    remove((char *)ptr_);
                }
            }
            log_printf("vi2gether: the account's last place is not saved");
        }
    }
LABEL_635:
    text_15 = text_17;
    value_146 = 1;
    value_145 = 0;
    *(uint64 *)buffer_1 = 0;
    value_122 = notice_hide_at - 1 < (uint64)text_17;
    value_123 = notice_queue_write_count == notice_queue_read_count;
    if ((value_122 || notice_queue_write_count != notice_queue_read_count) && !((int *)&online_keyboard_purpose)[0] &&
        !online_keyboard_target && (uint64)text_17 >= next_notice_at) {
        current_voice_talk_record_2 = voice_talk_record;
        if (is_direct_memory_access_enabled) {
            game_memory_direct = copy_game_memory_direct(0x9200000048uLL, &value_146, 4u, 0);
            if (value_146 | game_memory_direct)
                goto LABEL_712;
        LABEL_643:
            if (is_direct_memory_access_enabled) {
                if (!(uint32)copy_game_memory_direct(game_image_base + 188388608, &value_145, 1u, 0)) {
                LABEL_647:
                    if (is_direct_memory_access_enabled) {
                        if (!(uint32)copy_game_memory_direct(game_image_base + 188422936, buffer_1, 8u, 0)) {
                        LABEL_651:
                            if (*(uint64 *)buffer_1 != 0 && value_145 != 0) {
                                value_124 = value_122 && value_123;
                                if (value_124) {
                                    value_125 = 1;
                                    current_current_notice_text = (uint8 *)&current_notice_text;
                                } else {
                                    value_126 = notice_queue_write_count % 6u;
                                    value_125 = online_notice_queue[value_126 + 1536];
                                    current_current_notice_text = &online_notice_queue[(uint32)value_126 << 8];
                                }
                                value_127 = 0x9200000060LL;
                                value_128 = 0;
                                value_129 = current_voice_talk_record_2 + 48476;
                                text_16 = 0;
                                if (current_voice_talk_record_2) {
                                    value_128 = value_125;
                                    value_127 = current_voice_talk_record_2 + 48476;
                                }
                                wide_46 = 0u;
                                memset(&vector_8, 0, sizeof(vector_8));
                                memset(&vector_7, 0, sizeof(vector_7));
                                memset(&vector_6, 0, sizeof(vector_6));
                                *(uint64 *)s = *(uint64 *)buffer_1;
                                if (value_125 != 2)
                                    value_128 = value_125;
                                *(uint64 *)&s[8] = value_127;
                                if (value_128 == 2) {
                                    wide_12 = *((uint128 *)current_current_notice_text + 2);
                                    wide_13 = *((uint128 *)current_current_notice_text + 3);
                                    memset(ptr_, 0, 80);
                                    ptr_[1].m256_f32[3] = -8.7084682e27;
                                    wide_14 = *(uint128 *)current_current_notice_text;
                                    wide_15 = *((uint128 *)current_current_notice_text + 1);
                                    wide_17 = *((uint128 *)current_current_notice_text + 5);
                                    wide_16 = *((uint128 *)current_current_notice_text + 4);
                                    wide_19 = *((uint128 *)current_current_notice_text + 7);
                                    wide_18 = *((uint128 *)current_current_notice_text + 6);
                                    value_150 = 0x80000000;
                                    value_149 = 1;
                                    *(uint64 *)ptr_[2].m256_f32 = 0x4170000000000004LL;
                                    text_18 = game_image_base + 91300992;
                                    *(uint64 *)&ptr_[2].m256_f32[4] = value_127 + 88;
                                    value_130 = *((uint64 *)current_current_notice_text + 20);
                                    *(uint128 *)&ptr_[3].m256_f32[6] = wide_12;
                                    *(uint128 *)&ptr_[4].m256_f32[2] = wide_13;
                                    wide_21 = *((uint128 *)current_current_notice_text + 9);
                                    wide_20 = *((uint128 *)current_current_notice_text + 8);
                                    *(uint128 *)&ptr_[2].m256_f32[6] = wide_14;
                                    *(uint128 *)&ptr_[3].m256_f32[2] = wide_15;
                                    *(uint128 *)&ptr_[4].m256_f32[6] = wide_16;
                                    *(uint128 *)&ptr_[5].m256_f32[2] = wide_17;
                                    *(uint128 *)&ptr_[5].m256_f32[6] = wide_18;
                                    *(uint128 *)&ptr_[6].m256_f32[2] = wide_19;
                                    *(uint64 *)&ptr_[7].m256_f32[6] = value_130;
                                    *(uint128 *)&ptr_[6].m256_f32[6] = wide_20;
                                    *(uint128 *)&ptr_[7].m256_f32[2] = wide_21;
                                    value_131 = strnlen((char *)&ptr_[2].m256_f32[6], 0xA7u);
                                    value_132 = 88;
                                    if ((int64)(value_131 + 88) < 88)
                                        value_132 = value_131 + 88;
                                    value_133 = value_131 + 89;
                                    while (1) {
                                        value_134 = value_133 - 1;
                                        if ((int64)(value_133 - 1) < 89)
                                            break;
                                        value_135 = *((uint8 *)&text_19 + value_133-- + 6);
                                        if (value_135 >= -64) {
                                            value_132 = value_134 - 1;
                                            if ((uint8)value_135 < 0xC0u)
                                                value_132 = value_134;
                                            break;
                                        }
                                    }
                                    *((uint8 *)ptr_[0].m256_f32 + value_132) = 0;
                                    current_current_notice_text_2 = ptr_;
                                    value_129 = value_127;
                                LABEL_673:
                                    if (!(uint32)write_menu_memory(value_129, current_current_notice_text_2, 0x100u))
                                        goto LABEL_683;
                                } else {
                                    value_136 = 91302784;
                                    value_150 = 0x80000000;
                                    value_149 = 1;
                                    if (!value_128)
                                        value_136 = 91299904;
                                    text_18 = game_image_base + value_136;
                                    if (current_voice_talk_record_2) {
                                        current_current_notice_text_2 = (Vec256 *)current_current_notice_text;
                                        goto LABEL_673;
                                    }
                                    wide_23 = *((uint128 *)current_current_notice_text + 1);
                                    wide_22 = *(uint128 *)current_current_notice_text;
                                    wide_25 = *((uint128 *)current_current_notice_text + 3);
                                    wide_24 = *((uint128 *)current_current_notice_text + 2);
                                    wide_26 = *((uint128 *)current_current_notice_text + 4);
                                    wide_27 = *((uint128 *)current_current_notice_text + 6);
                                    *(uint128 *)vector_8.m256_f32 = *((uint128 *)current_current_notice_text + 5);
                                    *(uint128 *)&vector_8.m256_f32[4] = wide_27;
                                    wide_46 = wide_26;
                                    *(uint128 *)vector_7.m256_f32 = wide_24;
                                    *(uint128 *)&vector_7.m256_f32[4] = wide_25;
                                    *(uint128 *)vector_6.m256_f32 = wide_22;
                                    *(uint128 *)&vector_6.m256_f32[4] = wide_23;
                                    value_137 = strnlen((char *)&vector_6, 0x6Fu);
                                    value_138 = 16;
                                    if ((int64)(value_137 + 16) < 16)
                                        value_138 = value_137 + 16;
                                    value_139 = value_137 + 17;
                                    while (1) {
                                        value_140 = value_139 - 1;
                                        if ((int64)(value_139 - 1) < 17)
                                            break;
                                        value_141 = *((uint8 *)&vector_5.m256_f32[7] + value_139-- + 2);
                                        if (value_141 >= -64) {
                                            value_138 = value_140 - 1;
                                            if ((uint8)value_141 < 0xC0u)
                                                value_138 = value_140;
                                            break;
                                        }
                                    }
                                    s[value_138] = 0;
                                LABEL_683:
                                    if (!(uint32)write_menu_memory(0x9200000050LL, s, 0x80u) &&
                                        !(uint32)write_menu_memory(0x920000004CLL, &value_150, 4u) &&
                                        !(uint32)write_menu_memory(0x92000000F8LL, &text_16, 8u) &&
                                        !(uint32)write_menu_memory(0x9200000040LL, &text_18, 8u) &&
                                        !(uint32)write_menu_memory(0x9200000048LL, &value_149, 4u)) {
                                        if (value_124) {
                                            notice_hide_at = 0;
                                        } else {
                                            if (value_128 == 1) {
                                                value_142 = *current_current_notice_text;
                                                if (*current_current_notice_text) {
                                                    pointer_26 = current_current_notice_text + 1;
                                                    value_143 = 1;
                                                    do {
                                                        value_40 = value_142 == 32;
                                                        value_142 = *pointer_26++;
                                                        value_143 += value_40;
                                                    } while (value_142);
                                                    value_144 = 300LL * value_143;
                                                } else {
                                                    value_144 = 300;
                                                }
                                                wide_35 = *((uint128 *)current_current_notice_text + 15);
                                                *(uint128 *)ymmword_411EF10.m256_f32 = *((uint128 *)current_current_notice_text + 14);
                                                *(uint128 *)&ymmword_411EF10.m256_f32[4] = wide_35;
                                                wide_36 = *((uint128 *)current_current_notice_text + 13);
                                                *(uint128 *)ymmword_411EEF0.m256_f32 = *((uint128 *)current_current_notice_text + 12);
                                                *(uint128 *)&ymmword_411EEF0.m256_f32[4] = wide_36;
                                                wide_37 = *((uint128 *)current_current_notice_text + 11);
                                                *(uint128 *)ymmword_411EED0.m256_f32 = *((uint128 *)current_current_notice_text + 10);
                                                *(uint128 *)&ymmword_411EED0.m256_f32[4] = wide_37;
                                                wide_38 = *((uint128 *)current_current_notice_text + 9);
                                                *(uint128 *)ymmword_411EEB0.m256_f32 = *((uint128 *)current_current_notice_text + 8);
                                                *(uint128 *)&ymmword_411EEB0.m256_f32[4] = wide_38;
                                                wide_40 = *((uint128 *)current_current_notice_text + 1);
                                                wide_39 = *(uint128 *)current_current_notice_text;
                                                wide_42 = *((uint128 *)current_current_notice_text + 3);
                                                wide_41 = *((uint128 *)current_current_notice_text + 2);
                                                wide_44 = *((uint128 *)current_current_notice_text + 5);
                                                wide_43 = *((uint128 *)current_current_notice_text + 4);
                                                wide_45 = *((uint128 *)current_current_notice_text + 7);
                                                *(uint128 *)ymmword_411EE90.m256_f32 = *((uint128 *)current_current_notice_text + 6);
                                                *(uint128 *)&ymmword_411EE90.m256_f32[4] = wide_45;
                                                *(uint128 *)ymmword_411EE70.m256_f32 = wide_43;
                                                *(uint128 *)&ymmword_411EE70.m256_f32[4] = wide_44;
                                                *(uint128 *)ymmword_411EE50.m256_f32 = wide_41;
                                                *(uint128 *)&ymmword_411EE50.m256_f32[4] = wide_42;
                                                *(uint128 *)ymmword_411EE30.m256_f32 = wide_39;
                                                *(uint128 *)&ymmword_411EE30.m256_f32[4] = wide_40;
                                                notice_hide_at = (int64)&text_17[value_144 + 3000];
                                            }
                                            ++notice_queue_write_count;
                                        }
                                        next_notice_at = (int64)(text_17 + 1500);
                                    }
                                }
                            } else {
                                next_notice_at = (int64)(text_15 + 500);
                            }
                        }
                    } else if (!(uint32)read_game_memory((void *)pid, (int)game_image_base + 188422936, buffer_1, 8)) {
                        goto LABEL_651;
                    }
                }
            } else if (!(uint32)read_game_memory((void *)pid, (int)game_image_base + 188388608, &value_145, 1)) {
                goto LABEL_647;
            }
        } else {
            game_memory_2 = read_game_memory((void *)pid, 0x48u, &value_146, 4);
            if (!(value_146 | game_memory_2))
                goto LABEL_643;
        }
    }
LABEL_712:
    if (is_avatar_wanted && !is_avatar_thread_busy)
        start_avatar_thread();
    if (((int *)&online_keyboard_purpose)[0] || notice_queue_write_count != notice_queue_read_count || account_request_length ||
        (uint32)pending_social_request || DWORD2(pending_social_request)) {
        result = 50;
        if (online_client_tick_2 <= 0x32)
            return online_client_tick_2;
    } else {
        result = 50;
        if (online_client_tick_2 >= 0x33 && is_avatar_wanted != 0)
            return result;
        return online_client_tick_2;
    }
    return result;
}
#endif

extern Vec256 ymmword_36C157C;
extern Vec256 ymmword_36C1440;
extern Vec256 ymmword_36C1340;
extern _UNKNOWN loc_1000;
extern Vec256 ymmword_36C1990;
extern Vec256 ymmword_36C1748;
extern Vec256 ymmword_36C1300;
extern Vec256 ymmword_36C1320;

// Receives and sends server packets and runs the online session state.
int64 online_client_tick(uint64 arg_1) {
    int current_online_server_socket;
    int128 wide_1; // rcx OVERLAPPED
    int64 value_1;
    int current_online_receive_buffer;
    uint8 current_online_socket_error_count;
    char value_2;
    int value_3;
    int16 value_4;
    uint32 current_online_packet_session;
    bool value_5;
    uint32 value_6;
    uint32 current_online_packet_status;
    int64 value_7;
    int64 value_8;
    int64 value_9;
    int current_online_server_index;
    uint64 value_10;
    int64 value_11;
    char *text;
    int64 value_12;
    int value_13;
    char value_14;
    int value_15;
    int value_16;
    uint8 value_17;
    char *text_2;
    char *text_3;
    char *text_4;
    int value_18;
    uint64 current_online_box_read_at;
    uint64 value_19;
    uint64 value_20;
    int64 result;
    float amount_1;
    int is_direct_memory_access_enabled_2;
    char value_21;
    char value_22;
    int value_23;
    char value_24;
    int current_online_session_status;
    int64 i;
    int64 j;
    char current_session_phase;
    int value_25;
    int current_is_online_connected;
    uint32 value_26;
    uint32 value_27;
    int online_connection;
    int online_connection_2;
    float *pointer_1;
    int128 wide_2;
    int64 value_28;
    int value_29;
    Vec128 vector_1;
    char current_session_state_code;
    uint64 current_online_next_keepalive_at;
    int16 value_30;
    int64 value_31;
    uint64 value_32;
    uint32 current_online_server_index_2;
    int64 value_33;
    int128 wide_3; // rdx OVERLAPPED
    uint32 value_34;
    int64 current_online_box_address;
    Vec128 vector_2;
    int128 wide_4;
    uint64 current_rejoin_next_try_at;
    int value_35; // ecx OVERLAPPED
    int128 wide_5;
    uint32 value_36;
    uint64 value_37;
    uint64 value_38;
    int value_39;
    uint64 value_40;
    uint32 value_41;
    uint64 value_42;
    uint32 current_online_receive_window;
    int64 value_43;
    Vec128 vector_3;
    uint32 value_44;
    bool value_45;
    int128 wide_6;
    int64 value_46;
    Vec256 vector_4;
    Vec256 vector_5;
    Vec256 vector_6;
    Vec256 vector_7;
    Vec256 dest[77];
    uint32 addr[146];

    if (!is_online_enabled)
        return 250;
    online_status_publish_at = arg_1 + 250;
    current_online_server_socket = online_server_socket;
    if (online_server_socket >= 0) {
        DWORD2(wide_1) = 0;
        while (1) {
            LOW32(vector_4.m256_f32[0]) = 16;
            value_1 = recvfrom(current_online_server_socket, &online_receive_buffer, 0x5DCu, 0, addr, &vector_4);
            if (value_1 < 0)
                break;
            if (LOW32(vector_4.m256_f32[0]) < 0x10 || BYTE1(addr[0]) != 2 || (uint32)(value_1 - 1201) < 0xFFFFFB57)
                goto LABEL_8;
            current_online_receive_buffer = (uint8)online_receive_buffer;
            if (addr[1] == online_client_data_36c1534) {
                current_online_socket_error_count = online_socket_error_count;
                if (online_socket_error_count == 0 || HIGH16(addr[0]) == online_client_data_36c1532) {
                    if (HIGH16(addr[0]) != online_client_data_36c1532)
                        goto LABEL_8;
                    goto LABEL_20;
                }
            } else {
                current_online_socket_error_count = online_socket_error_count;
                if (!online_socket_error_count)
                    goto LABEL_8;
            }
            if (addr[1] != online_client_int_36c1548 || (value_2 = 1, HIGH16(addr[0]) != online_client_short_36c1546)) {
                if (addr[1] != online_client_data_36c1534 || HIGH16(addr[0]) != online_client_data_36c1532)
                    goto LABEL_8;
            LABEL_20:
                value_2 = 0;
            }
            switch (*(unsigned char *)(online_receive_buffer)) {
            case 2:
                if ((uint32)value_1 == 24)
                    goto LABEL_35;
                break;
            case 3:
            case 5:
                if ((uint32)value_1 == 8)
                    goto LABEL_25;
                break;
            case 4:
                if ((uint32)value_1 == 56)
                    goto LABEL_57;
                break;
            case 17:
                if ((uint32)value_1 == 32)
                    goto LABEL_57;
                break;
            case 19:
                if ((value_1 & 0x1F) == 0 && (uint32)(value_1 - 32) < 0x401)
                    goto LABEL_57;
                break;
            case 22:
                if ((uint32)value_1 == 40)
                    goto LABEL_57;
                break;
            case 24:
            case 31:
                if ((uint32)value_1 != 28)
                    break;
            LABEL_25:
                if (online_receive_buffer != 5 && online_receive_buffer != 3)
                    goto LABEL_57;
            LABEL_35:
                if (is_online_connected != 1 || online_packet_session != LOW32(ymmword_36C157C.m256_f32[1]))
                    break;
                if (online_receive_buffer == 5) {
                    if (online_packet_type != 3)
                        break;
                    value_3 = 1;
                    LOW16(ymmword_36C1440.m256_f32[4]) = HIGH8(online_packet_status);
                    if ((uint8)online_packet_status == 18)
                        value_3 = 18;
                    goto LABEL_79;
                }
                if (online_receive_buffer == 3) {
                    value_3 = 2;
                LABEL_79:
                    handle_server_failure(value_3, 2u);
                    break;
                }
                if (online_packet_type == 3) {
                    online_connect_packet_tail = online_packet_header;
                    *((uint64 *)&online_send_sequence + 1) = 1;
                    if (!DWORD1(online_send_sequence))
                        *(uint64 *)&online_send_sequence = 0x100000000LL;
                    online_next_connect_at = arg_1;
                }
                break;
            case 25:
                if ((uint32)(value_1 - 44) > 0x478)
                    break;
                value_4 = (uint16)(value_1 - 44) % 0x1Au;
                goto LABEL_56;
            case 35:
                if ((uint32)value_1 == 108)
                    goto LABEL_57;
                break;
            case 36:
                if ((uint32)value_1 == 160)
                    goto LABEL_57;
                break;
            case 38:
                if ((uint32)value_1 == 28)
                    goto LABEL_57;
                break;
            case 39:
                if ((uint32)value_1 == 220)
                    goto LABEL_57;
                break;
            case 41:
                if ((uint32)(value_1 - 32) > 0x474)
                    break;
                value_4 = (uint16)(value_1 - 32) % 0x14u;
            LABEL_56:
                if (value_4)
                    break;
            LABEL_57:
                if (online_packet_type != 3 || is_online_connected == 0)
                    break;
                current_online_packet_session = online_packet_session;
                if (is_online_connected == 2) {
                    if (online_packet_status != (uint16)online_session_id)
                        break;
                    value_5 = 0;
                } else {
                    value_5 = is_online_connected == 1;
                    if (online_receive_buffer != 4 && is_online_connected == 1)
                        break;
                }
                if (online_packet_session) {
                    value_6 = online_receive_window - online_packet_session;
                    if (((uint32)online_receive_window < online_packet_session ||
                         value_6 <= 0x3F && (*((uint64 *)&online_receive_window + 1) & (1LL << value_6)) == 0) &&
                        (uint32)value_1 >= 0x18) {
                        current_online_receive_window = online_receive_window;
                        dest[0].m256_f32[0] = 0.0;
                        *(uint64 *)&dest[0].m256_f32[1] = (uint32)online_packet_session;
                        value_45 = value_5;
                        value_44 = value_1 - 24;
                        if (!(uint32)chacha20_poly1305_decrypt(&online_receive_key, (int64)dest, (int64)&online_receive_buffer, 8,
                                                               (int64)&online_packet_header, (uint32)(value_1 - 24))) {
                            if (current_online_receive_buffer == 4) {
                                if (value_45 && (uint32)online_packet_header == LOW32(ymmword_36C157C.m256_f32[1])) {
                                    current_online_packet_status = (uint16)online_packet_status;
                                    if (online_packet_status) {
                                        if (current_online_receive_window >= current_online_packet_session) {
                                            value_7 = *((uint64 *)&online_receive_window + 1);
                                            _bittestandset64(&value_7, current_online_receive_window - current_online_packet_session);
                                        } else {
                                            LOW32(online_receive_window) = current_online_packet_session;
                                            value_7 = (*((uint64 *)&online_receive_window + 1)
                                                       << ((uint8)current_online_packet_session - (uint8)current_online_receive_window)) |
                                                      1LL;
                                            if (current_online_packet_session - current_online_receive_window >= 0x40)
                                                value_7 = 1;
                                        }
                                        *((uint64 *)&online_receive_window + 1) = value_7;
                                        is_online_connected = 2;
                                        LOW16(online_session_id) = current_online_packet_status;
                                        LOW8(online_server_flag) = BYTE6(online_packet_header);
                                        current_online_server_index = (uint8)online_server_index;
                                        online_connect_server_index = online_server_index;
                                        has_server_value_changed |=
                                            (uint8)online_server_index != 3 && connect_reply_server_value != connect_expected_server_value;
                                        sanitize_player_name((int64)&ymmword_36C1440.m256_f32[7], (int64)&online_packet_header + 8, 24);
                                        value_10 = arg_1 - online_connect_sent_at;
                                        if (arg_1 - online_connect_sent_at >= 0xFFFE)
                                            value_10 = 65534;
                                        online_ping_ms = value_10;
                                        online_last_receive_at = arg_1;
                                        online_next_keepalive_at = arg_1 + 1000;
                                        HIGH16(ymmword_36C1300.m256_f32[1]) = (HIGH16(ymmword_36C1300.m256_f32[1]) & 0xFFF6) + 1;
                                        log_printf("vi2gether: server ok cid %u rtt %u ms over %s, version %s",
                                                   current_online_packet_status, value_10,
                                                   *(uint64 *)((char *)&pointer_a36200 + (uint32)(16 * current_online_server_index)),
                                                   &ymmword_36C1440.m256_f32[7]);
                                    }
                                }
                            } else {
                                if (current_online_receive_window >= current_online_packet_session) {
                                    value_8 = *((uint64 *)&online_receive_window + 1) |
                                              (1LL << ((uint8)current_online_receive_window - (uint8)current_online_packet_session));
                                } else {
                                    LOW32(online_receive_window) = current_online_packet_session;
                                    value_8 = (*((uint64 *)&online_receive_window + 1)
                                               << ((uint8)current_online_packet_session - (uint8)current_online_receive_window)) |
                                              1LL;
                                    if (current_online_packet_session - current_online_receive_window >= 0x40)
                                        value_8 = 1;
                                }
                                value_9 = value_44;
                                *((uint64 *)&online_receive_window + 1) = value_8;
                                switch (current_online_receive_buffer) {
                                case 17:
                                    if ((uint32)(arg_1 - online_packet_header) <= 0x270F)
                                        online_ping_ms = arg_1 - online_packet_header;
                                    if (value_2) {
                                        log_printf("vi2gether: %s answers again",
                                                   *((char **)&pointer_a36200 + 2 * (uint32)current_online_socket_error_count));
                                        start_server_transport((uint8)online_socket_error_count);
                                    }
                                    if ((uint32)online_session_status == 2)
                                        online_next_keepalive_at = arg_1 + 2000;
                                    BYTE2(ymmword_36C1300.m256_f32[1]) &= ~8u;
                                    online_last_receive_at = arg_1;
                                    online_socket_error_count = 0;
                                    if ((uint32)online_session_status != 2 || BYTE6(online_packet_header)) {
                                        online_missed_reply_count = 0;
                                    } else if (++online_missed_reply_count == 2) {
                                        begin_session_rejoin("the server has us in no session", 0, arg_1);
                                    }
                                    goto LABEL_8;
                                case 19:
                                    if ((uint8)session_phase == 2 && (uint32)session_request_state && session_state_code == 18 &&
                                        (uint16)online_packet_header == WORD1(online_session_id)) {
                                        LOW32(session_request_state) = 0;
                                        handle_rejoin_member_list(value_44);
                                    }
                                    goto LABEL_8;
                                case 22:
                                    if (online_session_status != 1 || !(uint32)session_request_state ||
                                        (uint16)online_packet_header != WORD1(online_session_id))
                                        goto LABEL_8;
                                    LOW32(session_request_state) = 0;
                                    online_client_short_36c1678 = 0;
                                    online_client_short_36c167a = 0;
                                    online_client_byte_36c167c = 0;
                                    online_client_byte_36c167d = 0;
                                    online_client_byte_36c167e = 0;
                                    online_client_byte_36c167f = 0;
                                    online_client_byte_36c1680 = 0;
                                    online_client_byte_36c1681 = 0;
                                    online_client_byte_36c1682 = 0;
                                    online_client_byte_36c1683 = 0;
                                    online_client_byte_36c1684 = 0;
                                    online_client_byte_36c1685 = 0;
                                    online_client_byte_36c1686 = 0;
                                    online_client_byte_36c1687 = 0;
                                    online_client_byte_36c1688 = 0;
                                    online_client_byte_36c1689 = 0;
                                    online_client_byte_36c168a = 0;
                                    online_client_byte_36c168b = 0;
                                    online_client_byte_36c168c = 0;
                                    online_client_byte_36c168d = 0;
                                    online_client_byte_36c168e = 0;
                                    online_client_byte_36c168f = 0;
                                    online_client_byte_36c1690 = 0;
                                    online_client_byte_36c1691 = 0;
                                    online_client_byte_36c1692 = 0;
                                    online_client_byte_36c1693 = 0;
                                    online_client_byte_36c1694 = 0;
                                    online_client_byte_36c1695 = 0;
                                    online_client_byte_36c1696 = 0;
                                    online_client_byte_36c1697 = 0;
                                    online_client_byte_36c1698 = 0;
                                    online_client_byte_36c1699 = 0;
                                    online_client_byte_36c169a = 0;
                                    online_client_byte_36c169b = 0;
                                    online_client_byte_36c169c = 0;
                                    online_client_byte_36c169d = 0;
                                    online_client_byte_36c169e = 0;
                                    online_client_byte_36c169f = 0;
                                    online_client_byte_36c16a0 = 0;
                                    online_client_byte_36c16a1 = 0;
                                    online_client_byte_36c16a2 = 0;
                                    online_client_byte_36c16a3 = 0;
                                    online_client_byte_36c16a4 = 0;
                                    online_client_byte_36c16a5 = 0;
                                    online_client_byte_36c16a6 = 0;
                                    online_client_byte_36c16a7 = 0;
                                    online_client_byte_36c16a8 = 0;
                                    online_client_byte_36c16a9 = 0;
                                    online_client_byte_36c16aa = 0;
                                    online_client_byte_36c16ab = 0;
                                    if (BYTE2(online_packet_header)) {
                                        LOW16(ymmword_36C1440.m256_f32[4]) = WORD4(online_packet_header);
                                        LOW32(value_11) = 13;
                                        if ((BYTE2(online_packet_header) & 0xF8) == 16 || BYTE2(online_packet_header) < 0xEu) {
                                            value_11 = BYTE2(online_packet_header);
                                            text = "?";
                                            if (BYTE2(online_packet_header) > 0x17u)
                                                goto LABEL_156;
                                        }
                                        goto LABEL_155;
                                    }
                                    if (!DWORD1(online_packet_header) || !WORD4(online_packet_header)) {
                                        LOW16(ymmword_36C1440.m256_f32[4]) = 0;
                                        LOW32(value_11) = 13;
                                    LABEL_155:
                                        value_11 = (uint32)value_11;
                                        text = online_client_pointer_a36280[(uint32)value_11];
                                    LABEL_156:
                                        text_4 = &byte_a816a4;
                                        if (BYTE2(online_packet_header) == 17)
                                            text_4 = ", locked";
                                        log_printf("vi2gether: refused (%s%s)", text, text_4, value_11);
                                        memset(&session_member_slots, 0, 0x800u);
                                        session_member_count = 0;
                                        memset(&session_member_table, 0, 0x810u);
                                        has_roster_sequence = 0;
                                        own_session_member_id = 0;
                                        roster_entry_count = 0;
                                        session_player_counts = 0;
                                        session_voice_state = 0;
                                        online_session_status = 0;
                                        if (BYTE2(online_packet_header)) {
                                            value_18 = 13;
                                            if ((BYTE2(online_packet_header) & 0xF8) == 0x10)
                                                value_18 = BYTE2(online_packet_header);
                                            if (BYTE2(online_packet_header) < 0xEu)
                                                value_18 = BYTE2(online_packet_header);
                                        } else {
                                            value_18 = 13;
                                        }
                                        value_13 = -value_18;
                                        goto LABEL_166;
                                    }
                                    value_17 = HIGH8(online_packet_header);
                                    LOW32(own_session_member_id) = DWORD1(online_packet_header);
                                    WORD2(own_session_member_id) = WORD4(online_packet_header);
                                    HIGH32(online_session_status) = 1;
                                    online_client_long_36c16f8 = arg_1;
                                    online_next_keepalive_at = arg_1;
                                    if (HIGH8(online_packet_header) >= 0x41u)
                                        value_17 = 0;
                                    text_2 = "joined";
                                    if ((uint8)session_phase == 3)
                                        text_2 = "created";
                                    LOW8(session_player_counts) = BYTE3(online_packet_header) & 1;
                                    text_3 = ", public";
                                    if ((BYTE3(online_packet_header) & 1) == 0)
                                        text_3 = &byte_a816a4;
                                    *(uint16 *)((char *)&session_player_counts + 3) = WORD6(online_packet_header);
                                    BYTE2(session_player_counts) = BYTE14(online_packet_header);
                                    BYTE1(session_player_counts) = value_17;
                                    log_printf("vi2gether: session %08x %s as m%u, %u/%u%s", DWORD1(online_packet_header), text_2,
                                               WORD4(online_packet_header), BYTE14(online_packet_header), value_17, text_3);
                                    break;
                                case 24:
                                    if (!(uint32)session_request_state || session_state_code != 23 ||
                                        (uint16)online_packet_header != WORD1(online_session_id))
                                        goto LABEL_8;
                                    LOW32(session_request_state) = 0;
                                    if ((uint32)online_session_status == 3)
                                        LOW32(online_session_status) = 0;
                                    if ((uint8)session_phase != 5)
                                        goto LABEL_8;
                                    value_13 = 0;
                                    value_14 = 0;
                                    goto LABEL_167;
                                case 25:
                                    handle_roster_packet(value_44, arg_1);
                                    goto LABEL_8;
                                case 31:
                                    value_15 = 13;
                                    if ((BYTE2(online_packet_header) & 0xF8) == 0x10)
                                        value_15 = BYTE2(online_packet_header);
                                    if ((uint8)(BYTE2(online_packet_header) - 1) < 0xDu)
                                        value_15 = BYTE2(online_packet_header);
                                    if ((online_packet_header & 0x8000u) != 0LL)
                                        goto LABEL_142;
                                    if ((uint16)online_packet_header) {
                                        if ((uint32)session_request_state && (uint16)online_packet_header == WORD1(online_session_id)) {
                                            LOW32(session_request_state) = 0;
                                            online_client_short_36c1678 = 0;
                                            online_client_short_36c167a = 0;
                                            online_client_byte_36c167c = 0;
                                            online_client_byte_36c167d = 0;
                                            online_client_byte_36c167e = 0;
                                            online_client_byte_36c167f = 0;
                                            online_client_byte_36c1680 = 0;
                                            online_client_byte_36c1681 = 0;
                                            online_client_byte_36c1682 = 0;
                                            online_client_byte_36c1683 = 0;
                                            online_client_byte_36c1684 = 0;
                                            online_client_byte_36c1685 = 0;
                                            online_client_byte_36c1686 = 0;
                                            online_client_byte_36c1687 = 0;
                                            online_client_byte_36c1688 = 0;
                                            online_client_byte_36c1689 = 0;
                                            online_client_byte_36c168a = 0;
                                            online_client_byte_36c168b = 0;
                                            online_client_byte_36c168c = 0;
                                            online_client_byte_36c168d = 0;
                                            online_client_byte_36c168e = 0;
                                            online_client_byte_36c168f = 0;
                                            online_client_byte_36c1690 = 0;
                                            online_client_byte_36c1691 = 0;
                                            online_client_byte_36c1692 = 0;
                                            online_client_byte_36c1693 = 0;
                                            online_client_byte_36c1694 = 0;
                                            online_client_byte_36c1695 = 0;
                                            online_client_byte_36c1696 = 0;
                                            online_client_byte_36c1697 = 0;
                                            online_client_byte_36c1698 = 0;
                                            online_client_byte_36c1699 = 0;
                                            online_client_byte_36c169a = 0;
                                            online_client_byte_36c169b = 0;
                                            online_client_byte_36c169c = 0;
                                            online_client_byte_36c169d = 0;
                                            online_client_byte_36c169e = 0;
                                            online_client_byte_36c169f = 0;
                                            online_client_byte_36c16a0 = 0;
                                            online_client_byte_36c16a1 = 0;
                                            online_client_byte_36c16a2 = 0;
                                            online_client_byte_36c16a3 = 0;
                                            online_client_byte_36c16a4 = 0;
                                            online_client_byte_36c16a5 = 0;
                                            online_client_byte_36c16a6 = 0;
                                            online_client_byte_36c16a7 = 0;
                                            online_client_byte_36c16a8 = 0;
                                            online_client_byte_36c16a9 = 0;
                                            online_client_byte_36c16aa = 0;
                                            online_client_byte_36c16ab = 0;
                                            value_16 = value_15;
                                            if ((online_session_status & 0xFFFFFFFD) == 1) {
                                                memset(&session_member_slots, 0, 0x800u);
                                                session_member_count = 0;
                                                memset(&session_member_table, 0, 0x810u);
                                                has_roster_sequence = 0;
                                                own_session_member_id = 0;
                                                roster_entry_count = 0;
                                                session_player_counts = 0;
                                                session_voice_state = 0;
                                                online_session_status = 0;
                                            }
                                            if ((uint8)session_phase != 5)
                                                LOW16(ymmword_36C1440.m256_f32[4]) = BYTE3(online_packet_header);
                                            value_13 = -value_16;
                                            if ((uint8)session_phase == 5)
                                                value_13 = 0;
                                        LABEL_166:
                                            value_14 = 3;
                                        LABEL_167:
                                            finish_session_rejoin(value_13, value_14);
                                        }
                                    } else {
                                        BYTE2(ymmword_36C1300.m256_f32[5]) = value_15;
                                        BYTE2(ymmword_36C1320.m256_f32[5]) = 3;
                                        LOW16(ymmword_36C1440.m256_f32[4]) = BYTE3(online_packet_header);
                                    }
                                    goto LABEL_8;
                                case 35:
                                case 36:
                                case 38:
                                case 39:
                                    goto LABEL_142;
                                case 41:
                                    update_player_pings(value_44);
                                    value_9 = value_44;
                                LABEL_142:
                                    handle_server_message(current_online_receive_buffer, value_9, arg_1);
                                    goto LABEL_8;
                                case 42:
                                    if ((uint32)online_session_status == 2) {
                                        clock_gettime(4, dest);
                                        value_12 = *(uint64 *)&dest[0].m256_f32[2] >> 3;
                                        wide_1 = 0u;
                                        handle_realtime_packet(
                                            value_44, 1000000LL * *(uint64 *)dest[0].m256_f32 +
                                                          ((uint64)((*(int128 *)((char *)&wide_1 - 8) * (uint128)0LL) >> 64) >> 4));
                                    }
                                    goto LABEL_8;
                                default:
                                    goto LABEL_8;
                                }
                            }
                        }
                    }
                }
                break;
            case 42:
                if ((uint32)(value_1 - 44) < 0x481)
                    goto LABEL_57;
                break;
            default:
                break;
            }
        LABEL_8:
            if (DWORD2(wide_1) <= 0x5E) {
                current_online_server_socket = online_server_socket;
                ++DWORD2(wide_1);
                if (online_server_socket >= 0)
                    continue;
            }
            break;
        }
    }
    current_online_box_read_at = online_box_read_at;
    value_19 = arg_1;
    if (arg_1 >= online_box_read_at) {
        value_20 = arg_1 + 16;
        if (!online_client_int_36c1528)
            value_20 = arg_1 + 100;
        online_box_read_at = value_20;
        if (is_direct_memory_access_enabled) {
            if ((uint32)copy_game_memory_direct(online_box_address + 384, &vector_4, 0x80u, 0))
                goto LABEL_225;
        } else if ((uint32)read_game_memory((void *)pid, (int)online_box_address + 384, &vector_4, 128)) {
            goto LABEL_225;
        }
        dest[12] = vector_4;
        dest[15] = vector_7;
        dest[14] = vector_6;
        dest[13] = vector_5;
        amount_1 = vector_4.m256_f32[0];
        online_client_int_36c1528 = BYTE2(vector_4.m256_f32[1]);
        if ((LOW32(vector_4.m256_f32[0]) == LOW32(ymmword_36C1300.m256_f32[3])) | LOW8(vector_4.m256_f32[0]) & 1 ||
            LOW32(ymmword_36C1300.m256_f32[4]) == 1 && (uint8)(LOW8(dest[12].m256_f32[1]) - 7) < 0xFEu) {
            goto LABEL_225;
        }
        is_direct_memory_access_enabled_2 = is_direct_memory_access_enabled
                                                ? copy_game_memory_direct(online_box_address + 384, (int64)&addr[96], 0x80u, 0)
                                                : read_game_memory((void *)pid, (int)online_box_address + 384, (int64)&addr[96], 128);
        if (is_direct_memory_access_enabled_2 || addr[96] != LOW32(amount_1))
            goto LABEL_225;
        memcpy(dest, addr, 0x200u);
        if (LOW32(ymmword_36C1300.m256_f32[4]) == 1)
            finish_session_rejoin(-8, 3);
        if (rejoin_deadline_at) {
            rejoin_deadline_at = 0;
            session_phase = 0;
            LOW32(session_request_state) = 0;
            BYTE2(ymmword_36C1300.m256_f32[1]) &= ~0x20u;
            if ((uint32)online_session_status == 1 && LOW8(dest[12].m256_f32[1]) != 5) {
                memset(&session_member_slots, 0, 0x800u);
                session_member_count = 0;
                memset(&session_member_table, 0, 0x810u);
                has_roster_sequence = 0;
                own_session_member_id = 0;
                roster_entry_count = 0;
                session_player_counts = 0;
                session_voice_state = 0;
                online_session_status = 0;
            }
        }
        LOW32(ymmword_36C1300.m256_f32[4]) = 1;
        BYTE2(ymmword_36C1320.m256_f32[5]) = 0;
        BYTE2(ymmword_36C1300.m256_f32[5]) = 0;
        LOW16(ymmword_36C1440.m256_f32[4]) = 0;
        publish_online_status();
        ymmword_36C1300.m256_f32[3] = dest[12].m256_f32[0];
        if (!(uint32)write_online_box(3, online_box_address + 12, (int64)&ymmword_36C1300.m256_f32[3], 4)) {
            ymmword_36C1748.m256_f32[3] = ymmword_36C1300.m256_f32[3];
            LOW8(session_phase) = LOW8(dest[12].m256_f32[1]);
            switch (LOW8(dest[12].m256_f32[1])) {
            case 1:
                if (!(uint32)sanitize_player_name(&wide_6, (int64)&dest[13], 24))
                    goto LABEL_218;
                *(uint64 *)&ymmword_36C1340.m256_f32[2] = value_46;
                *(uint128 *)&ymmword_36C1320.m256_f32[6] = wide_6;
                log_printf("vi2gether: nick '%s'", (char *)&wide_6);
                goto LABEL_214;
            case 2:
            case 3:
            case 4:
            case 7:
                value_21 = 2;
                session_identifier = *(uint64 *)&dest[12].m256_f32[2];
                if (BYTE1(dest[12].m256_f32[1]) >= 3u)
                    value_21 = BYTE1(dest[12].m256_f32[1]);
                value_22 = 8;
                if ((uint8)value_21 < 8u)
                    value_22 = value_21;
                HIGH8(session_extra_flags) = HIGH8(dest[12].m256_f32[1]) & 1;
                LOW8(session_extra_flags) = value_22;
                session_descriptor = 0u;
                if ((HIGH8(dest[12].m256_f32[1]) & 1) != 0)
                    session_descriptor = *(uint128 *)&dest[13].m256_f32[6];
                session_member_list_address = *(uint64 *)&dest[12].m256_f32[6];
                session_member_capacity = LOW32(dest[12].m256_f32[4]);
                if (is_online_key_missing) {
                    value_23 = -13;
                    value_24 = 1;
                } else {
                    if (LOW8(dest[12].m256_f32[1]) == 2) {
                        value_23 = -13;
                        if ((uint32)(LOW32(dest[12].m256_f32[4]) - 1025) >= 0xFFFFFC1F) {
                            if ((uint32)read_menu_arena_bounds() || menu_arena_size < (uint64)(uint32)session_member_capacity) {
                            LABEL_205:
                                value_23 = -13;
                            } else if (session_member_list_address >= (uint64)menu_arena_start_address) {
                                value_19 = arg_1;
                                value_23 = -13;
                                if (session_member_list_address - menu_arena_start_address <=
                                    menu_arena_size - (uint64)(uint32)session_member_capacity) {
                                LABEL_221:
                                    for (i = 0; i != 512; ++i)
                                        *((uint8 *)dest[0].m256_f32 + i) = 0;
                                    for (j = 0; j != 512; ++j)
                                        *((uint8 *)addr + j) = 0;
                                    goto LABEL_225;
                                }
                            } else {
                                value_19 = arg_1;
                                value_23 = -13;
                            }
                        }
                    } else if (LOW8(ymmword_36C1320.m256_f32[6])) {
                        if (!(uint32)online_session_status)
                            goto LABEL_221;
                        value_23 = -8;
                    } else {
                    LABEL_218:
                        value_23 = -9;
                    }
                    value_24 = 3;
                }
            LABEL_220:
                finish_session_rejoin(value_23, value_24);
                goto LABEL_221;
            case 5:
                LOW32(session_request_state) = 0;
                current_online_session_status = online_session_status;
                if ((uint32)online_session_status && (uint32)online_session_status != 3) {
                    leave_online_session("menu", 0, arg_1);
                    current_online_session_status = online_session_status;
                }
                if (current_online_session_status == 3)
                    goto LABEL_221;
                goto LABEL_214;
            case 6:
                shutdown_online_client("offline, menu");
            LABEL_214:
                value_23 = 0;
                value_24 = 0;
                goto LABEL_220;
            default:
                goto LABEL_205;
            }
        }
        *(uint64 *)&ymmword_36C1300.m256_f32[3] = LOW32(ymmword_36C1748.m256_f32[3]);
    LABEL_225:
        current_online_box_read_at = online_box_read_at;
    }
    if (current_online_box_read_at < online_status_publish_at)
        online_status_publish_at = current_online_box_read_at;
    current_session_phase = session_phase;
    if ((uint8)session_phase > 7u)
        goto LABEL_258;
    value_25 = 156;
    if (!_bittest(&value_25, (uint8)session_phase))
        goto LABEL_258;
    current_is_online_connected = is_online_connected;
    if (HIGH8(session_phase) != 0 || is_online_connected == 1)
        goto LABEL_259;
    if (!is_online_connected || (BYTE2(ymmword_36C1300.m256_f32[1]) & 8) != 0) {
        online_connection = open_online_connection(value_19);
        if (online_connection) {
            online_connection_2 = online_connection;
            log_printf("vi2gether: server failed (%s)", online_client_pointer_a36280[online_connection]);
            is_online_connected = 0;
            if ((online_session_status & 0xFFFFFFFD) == 1) {
                memset(&session_member_slots, 0, 0x800u);
                session_member_count = 0;
                memset(&session_member_table, 0, 0x810u);
                has_roster_sequence = 0;
                own_session_member_id = 0;
                roster_entry_count = 0;
                session_player_counts = 0;
                session_voice_state = 0;
                online_session_status = 0;
            }
            if ((uint8)session_phase) {
                finish_session_rejoin(-online_connection_2, 1);
            } else {
                BYTE2(ymmword_36C1300.m256_f32[5]) = online_connection_2;
                BYTE2(ymmword_36C1320.m256_f32[5]) = 1;
            }
            close_online_connection();
        }
        goto LABEL_258;
    }
    if ((uint8)session_phase == 2) {
        value_26 = 18;
        value_27 = 8;
        memset(dest, 0, 52);
        LOW16(dest[0].m256_f32[0]) = ++WORD1(online_session_id);
        dest[0].m256_f32[1] = *((float *)&session_identifier + 1);
    } else {
        if (is_logged_in && (published_session_id != (uint16)online_session_id || HIGH32(account_request_state) ||
                             account_request_length && account_request_type == 34))
            goto LABEL_258;
        pointer_1 = &dest[0].m256_f32[3];
        memset(dest, 0, 52);
        wide_2 = *(uint128 *)&ymmword_36C1320.m256_f32[6];
        LOW16(dest[0].m256_f32[0]) = ++WORD1(online_session_id);
        if ((uint8)session_phase != 4)
            pointer_1 = &dest[0].m256_f32[2];
        dest[0].m256_f32[((uint8)session_phase == 4) + 1] = *((float *)&session_identifier + 1);
        value_28 = *(uint64 *)&ymmword_36C1340.m256_f32[2];
        *(uint128 *)pointer_1 = wide_2;
        *((uint64 *)pointer_1 + 2) = value_28;
        if (current_session_phase == 7) {
            online_session_status = 1;
            has_roster_sequence = 0;
            memset(&session_member_table, 0, 0x810u);
            value_26 = 28;
            value_27 = 32;
        } else {
            *(uint128 *)&dest[1].m256_f32[current_session_phase == 4] = session_descriptor;
            if (current_session_phase == 3) {
                online_session_status = 1;
                has_roster_sequence = 0;
                HIGH16(dest[0].m256_f32[0]) = session_extra_flags;
                LOW8(dest[1].m256_f32[4]) = voice_mode_bits & 7;
                memset(&session_member_table, 0, 0x810u);
                value_26 = 20;
            } else {
                online_session_status = 1;
                has_roster_sequence = 0;
                if (current_session_phase == 4) {
                    LOW32(dest[0].m256_f32[1]) = session_identifier;
                    memset(&session_member_table, 0, 0x810u);
                    value_26 = 21;
                } else {
                    memset(&session_member_table, 0, 0x810u);
                    value_26 = 28;
                }
            }
            value_27 = 52;
        }
    }
    HIGH8(session_phase) = 1;
    session_state_code = value_26;
    LOW32(session_request_state) = value_27;
    HIGH32(session_request_state) = 5;
    session_retry_at = value_19 + 500;
    memcpy(&online_client_short_36c1678, dest, value_27);
    send_encrypted_packet((void *)value_26, (int)&online_client_short_36c1678, value_27);
    memset(dest, 0, 52);
LABEL_258:
    current_is_online_connected = is_online_connected;
LABEL_259:
    if (current_is_online_connected != 1)
        goto LABEL_292;
    if (value_19 < online_next_connect_at &&
        ((uint8)online_server_index != 3 || !is_tunnel_thread_started || tunnel_active_generation != tunnel_generation))
        goto LABEL_281;
    if ((int)online_send_sequence < *((uint8 *)&pointer_a36200 + 16 * (uint32)(uint8)online_server_index + 8) &&
        ((uint8)online_server_index != 3 || !is_tunnel_thread_started || tunnel_active_generation != tunnel_generation)) {
        if (DWORD2(online_send_sequence) != 0 && HIGH_INT32(online_send_sequence) >= 3) {
            online_connect_packet_tail = 0u;
            DWORD2(online_send_sequence) = 0;
        } else if (DWORD2(online_send_sequence)) {
            value_29 = HIGH32(online_send_sequence) + 1;
            goto LABEL_279;
        }
        value_29 = 0;
    LABEL_279:
        HIGH32(online_send_sequence) = value_29;
        if ((uint8)online_server_index != 3 &&
            (uint64)online_send_sequence == *((uint8 *)&pointer_a36200 + 16 * (uint32)(uint8)online_server_index + 8) >> 1 &&
            __inet_pton(2, "157.180.59.31", dest) == 1 && LOW32(dest[0].m256_f32[0]) != connect_reply_server_value) {
            connect_reply_server_value = LOW32(dest[0].m256_f32[0]);
            start_server_transport((uint8)online_server_index);
            online_connect_sent_at = value_19;
            log_printf("vi2gether: no answer from the DNS address, trying the pinned address");
        }
        LOW32(online_send_sequence) = online_send_sequence + 1;
        online_next_connect_at = value_19 + *((uint16 *)&pointer_a36200 + 8 * (uint32)(uint8)online_server_index + 5);
        sendto(online_server_socket, &online_connect_packet, 0x60u, 0, &addr, 0x10u);
    LABEL_281:
        if (is_online_connected != 1)
            goto LABEL_292;
        goto LABEL_282;
    }
    if ((uint32)send_connect_request(value_19))
        goto LABEL_281;
    log_printf("vi2gether: server failed (%s)", "SERVER");
    is_online_connected = 0;
    if ((online_session_status & 0xFFFFFFFD) == 1) {
        memset(&session_member_slots, 0, 0x800u);
        session_member_count = 0;
        memset(&session_member_table, 0, 0x810u);
        has_roster_sequence = 0;
        own_session_member_id = 0;
        roster_entry_count = 0;
        session_player_counts = 0;
        session_voice_state = 0;
        online_session_status = 0;
    }
    if ((uint8)session_phase) {
        if (rejoin_deadline_at) {
            session_phase = 0;
            clock_gettime(4, dest);
            rejoin_next_try_at = 1000LL * *(uint64 *)dest[0].m256_f32 + *(uint64 *)&dest[0].m256_f32[2] / 0xF4240uLL + 2000;
        } else if (LOW32(ymmword_36C1300.m256_f32[4]) == 1) {
            ymmword_36C1300.m256_f32[4] = NAN;
            BYTE2(ymmword_36C1300.m256_f32[5]) = 1;
            BYTE2(ymmword_36C1320.m256_f32[5]) = 2;
            session_descriptor = 0u;
            session_phase = 0;
        }
    } else {
        BYTE2(ymmword_36C1300.m256_f32[5]) = 1;
        BYTE2(ymmword_36C1320.m256_f32[5]) = 2;
    }
    close_online_connection();
    if (is_online_connected == 1) {
    LABEL_282:
        if (online_next_connect_at < (uint64)online_status_publish_at)
            online_status_publish_at = online_next_connect_at;
    }
LABEL_292:
    vector_1.m128i_i64[1] = (uint32)session_request_state;
    if ((uint32)session_request_state && value_19 >= session_retry_at) {
        if (HIGH_INT32(session_request_state) > 0) {
            --HIGH32(session_request_state);
            session_retry_at = value_19 + 500;
            send_encrypted_packet((void *)(uint8)session_state_code, (int)&online_client_short_36c1678, (uint32)session_request_state);
        LABEL_300:
            vector_1.m128i_i64[1] = (uint32)session_request_state;
            goto LABEL_301;
        }
        current_session_state_code = session_state_code;
        LOW32(session_request_state) = 0;
        online_client_short_36c1678 = 0;
        online_client_short_36c167a = 0;
        online_client_byte_36c167c = 0;
        online_client_byte_36c167d = 0;
        online_client_byte_36c167e = 0;
        online_client_byte_36c167f = 0;
        online_client_byte_36c1680 = 0;
        online_client_byte_36c1681 = 0;
        online_client_byte_36c1682 = 0;
        online_client_byte_36c1683 = 0;
        online_client_byte_36c1684 = 0;
        online_client_byte_36c1685 = 0;
        online_client_byte_36c1686 = 0;
        online_client_byte_36c1687 = 0;
        online_client_byte_36c1688 = 0;
        online_client_byte_36c1689 = 0;
        online_client_byte_36c168a = 0;
        online_client_byte_36c168b = 0;
        online_client_byte_36c168c = 0;
        online_client_byte_36c168d = 0;
        online_client_byte_36c168e = 0;
        online_client_byte_36c168f = 0;
        online_client_byte_36c1690 = 0;
        online_client_byte_36c1691 = 0;
        online_client_byte_36c1692 = 0;
        online_client_byte_36c1693 = 0;
        online_client_byte_36c1694 = 0;
        online_client_byte_36c1695 = 0;
        online_client_byte_36c1696 = 0;
        online_client_byte_36c1697 = 0;
        online_client_byte_36c1698 = 0;
        online_client_byte_36c1699 = 0;
        online_client_byte_36c169a = 0;
        online_client_byte_36c169b = 0;
        online_client_byte_36c169c = 0;
        online_client_byte_36c169d = 0;
        online_client_byte_36c169e = 0;
        online_client_byte_36c169f = 0;
        online_client_byte_36c16a0 = 0;
        online_client_byte_36c16a1 = 0;
        online_client_byte_36c16a2 = 0;
        online_client_byte_36c16a3 = 0;
        online_client_byte_36c16a4 = 0;
        online_client_byte_36c16a5 = 0;
        online_client_byte_36c16a6 = 0;
        online_client_byte_36c16a7 = 0;
        online_client_byte_36c16a8 = 0;
        online_client_byte_36c16a9 = 0;
        online_client_byte_36c16aa = 0;
        online_client_byte_36c16ab = 0;
        if ((online_session_status & 0xFFFFFFFD) == 1) {
            memset(&session_member_slots, 0, 0x800u);
            session_member_count = 0;
            memset(&session_member_table, 0, 0x810u);
            has_roster_sequence = 0;
            own_session_member_id = 0;
            roster_entry_count = 0;
            session_player_counts = 0;
            session_voice_state = 0;
            online_session_status = 0;
            if (session_state_code == 23)
                goto LABEL_298;
        } else if (session_state_code == 23) {
        LABEL_298:
            if (!(uint8)session_phase)
                goto LABEL_300;
        LABEL_299:
            finish_session_rejoin(-(current_session_state_code != 23), 3);
            goto LABEL_300;
        }
        log_printf("vi2gether: server failed (%s)", "SERVER");
        if (!(uint8)session_phase)
            goto LABEL_300;
        goto LABEL_299;
    }
LABEL_301:
    if (vector_1.m128i_i32[2] && session_retry_at < (uint64)online_status_publish_at)
        online_status_publish_at = session_retry_at;
    if ((uint32)online_session_status == 1 && HIGH32(online_session_status) && value_19 - online_client_long_36c16f8 >= 0x1771) {
        if (rejoin_deadline_at && (uint8)session_phase) {
            session_phase = 0;
            clock_gettime(4, dest);
            rejoin_next_try_at = 1000LL * *(uint64 *)dest[0].m256_f32 + *(uint64 *)&dest[0].m256_f32[2] / 0xF4240uLL + 2000;
        } else if (LOW32(ymmword_36C1300.m256_f32[4]) == 1) {
            ymmword_36C1300.m256_f32[4] = NAN;
            BYTE2(ymmword_36C1300.m256_f32[5]) = 1;
            BYTE2(ymmword_36C1320.m256_f32[5]) = 4;
            session_descriptor = 0u;
            session_phase = 0;
        }
        leave_online_session("no roster from the server", 0, value_19);
    }
    if (is_online_connected == 2) {
        current_online_next_keepalive_at = online_next_keepalive_at;
        if (value_19 >= online_next_keepalive_at) {
            HIGH8(dest[0].m256_f32[2]) = 0;
            *(uint16 *)((char *)&dest[0].m256_f32[2] + 1) = 0;
            LOW32(dest[0].m256_f32[0]) = value_19;
            if (has_roster_sequence)
                value_30 = HIGH16(roster_entry_count);
            else
                value_30 = 0;
            LOW16(dest[0].m256_f32[1]) = value_30;
            HIGH16(dest[0].m256_f32[1]) = online_ping_ms;
            LOW8(dest[0].m256_f32[2]) = ((uint32)online_session_status == 2) | (2 * (LOW16(ymmword_36C1320.m256_f32[3]) == 2));
            send_encrypted_packet(0x10LL, (int)dest, 12);
            vector_1.m128i_i64[1] = 2000;
            if (!(uint32)online_session_status)
                vector_1.m128i_i64[1] = 5000;
            value_31 = 500;
            if ((uint32)online_session_status != 2)
                value_31 = vector_1.m128i_i64[1];
            current_online_next_keepalive_at = value_19 + value_31;
            online_next_keepalive_at = current_online_next_keepalive_at;
        }
        if (current_online_next_keepalive_at < online_status_publish_at)
            online_status_publish_at = current_online_next_keepalive_at;
        value_32 = value_19 - online_last_receive_at;
        vector_1.m128i_i8[8] = (uint32)online_session_status == 2 && value_19 - online_last_receive_at >= 0x4E21;
        if (vector_1.m128i_i8[8] == 1) {
            begin_session_rejoin("the connection is lost", 1, value_19);
        } else if ((uint32)online_session_status == 2 && value_32 >= 0x1771 && value_19 >= online_client_long_36c1670) {
            if (!online_socket_error_count) {
                online_client_data_36c1544 = addr;
                online_socket_error_count = online_server_index;
            }
            current_online_server_index_2 = (uint8)online_server_index;
            do
                current_online_server_index_2 = current_online_server_index_2 % 3 + 1;
            while (current_online_server_index_2 != (uint8)online_server_index &&
                   !(uint32)start_server_transport(current_online_server_index_2));
            BYTE2(ymmword_36C1300.m256_f32[1]) |= 8u;
            value_33 = value_19 + 3000;
            if (current_online_server_index_2 == 3)
                value_33 = value_19 + 5000;
            online_client_long_36c1670 = value_33;
            online_next_keepalive_at = value_19;
            wide_3 = value_32 >> 3;
            *(int128 *)((char *)&wide_3 - 8) = 0x20C49BA5E353F7CFuLL;
            log_printf("vi2gether: no answer for %u s, trying %s", (uint64)((wide_3 * (uint128)0x20C49BA5E353F7CFuLL) >> 64) >> 4,
                       *(uint64 *)(16LL * current_online_server_index_2));
        } else if ((uint32)online_session_status == 0 && (uint8)session_phase == 0 && value_32 >= 0x3A99) {
            BYTE2(ymmword_36C1300.m256_f32[5]) = 1;
            BYTE2(ymmword_36C1320.m256_f32[5]) = 2;
            log_printf("vi2gether: server failed (%s)", "SERVER");
            close_online_connection();
        }
    }
    if (rejoin_deadline_at && !(uint8)session_phase) {
        if (value_19 >= rejoin_deadline_at) {
            BYTE2(ymmword_36C1300.m256_f32[1]) &= ~0x20u;
            rejoin_deadline_at = 0;
            session_descriptor = 0u;
            BYTE2(ymmword_36C1300.m256_f32[5]) = 1;
            BYTE2(ymmword_36C1320.m256_f32[5]) = 2;
            log_printf("vi2gether: no way back for %d s: given up", 60);
        } else if (value_19 < rejoin_next_try_at || (uint32)online_session_status == 3) {
            current_rejoin_next_try_at = value_19 + 100;
            if (value_19 <= rejoin_next_try_at)
                current_rejoin_next_try_at = rejoin_next_try_at;
            if (current_rejoin_next_try_at < online_status_publish_at)
                online_status_publish_at = current_rejoin_next_try_at;
        } else {
            session_phase = (uint8)online_client_byte_36c1728;
            if (value_19 < online_status_publish_at)
                online_status_publish_at = value_19;
        }
    }
    value_34 = HIGH8(session_voice_state);
    current_online_box_address = online_box_address;
    vector_1.m128i_i64[0] = HIGH8(session_voice_state) >> 2;
    vector_3 = v_pinsrb(v_pinsrb((Vec128)HIGH8(session_voice_state), vector_1, 1), (Vec128)(uint8)is_voice_chat_enabled, 2);
    clock_gettime(4, dest);
    vector_2.m128i_i64[1] = *(uint64 *)&dest[0].m256_f32[2] >> 3;
    vector_2.m128i_i64[0] = value_34;
    vector_2.m128i_i8[0] = (uint8)value_34 >> 3;
    value_43 = 1000000LL * *(uint64 *)dest[0].m256_f32 + ((uint64)(((*(uint64 *)&dest[0].m256_f32[2] >> 3) * (uint128)0LL) >> 64) >> 4);
    wide_4 = *(uint128 *)&PUT_DOWN(v_pinsrb(vector_3, vector_2, 3)) & online_client_block_ab9580;
    realtime_room_flags = wide_4;
    online_client_byte_411fd41 = (value_34 & 0x10) != 0;
    is_realtime_room_owner = (value_34 & 0x20) != 0;
    if (LOW32(clock_sample_table[0]))
        leave_realtime_session("left the session");
    if ((uint32)locate_realtime_box(current_online_box_address) && online_client_byte_41b2ac8) {
        publish_realtime_room_info(value_43);
        publish_realtime_players();
        online_page_notice_kind = 0;
        if (online_client_int_41b4ce8 &&
            !(uint32)write_menu_versioned_block(&loc_1000, (int64)&ymmword_36C1990.m256_f32[5], (int)&online_client_data_41b37d8, 5392))
            online_client_int_41b4ce8 = online_page_notice_kind != 0;
        flush_events_to_menu(*(double *)&wide_4);
    }
    value_35 = HIGH32(clock_sample_table[0]);
    LOW16(ymmword_36C1320.m256_f32[3]) = WORD2(clock_sample_table[0]);
    HIGH16(ymmword_36C1320.m256_f32[3]) = (uint8)online_page_notice_kind;
    if (is_realtime_room_active) {
        *(uint128 *)(&value_35 - 2) = (uint64)realtime_traffic_totals >> 3;
        wide_5 = 0x20C49BA5E353F7CFuLL;
        value_36 = (uint32)((uint64)(*(uint128 *)(&value_35 - 2) * 0x20C49BA5E353F7CFLL) >> 64) >> 4;
    } else {
        LOW16(value_36) = -1;
    }
    LOW16(ymmword_36C1320.m256_f32[4]) = value_36;
    value_37 = *(uint64 *)realtime_stats + realtime_packets_base_count;
    if (LOW32(clock_sample_table[0]) != 0 && *(uint64 *)realtime_stats + realtime_packets_base_count != 0) {
        value_38 = 1000LL * *(uint64 *)realtime_stats;
        if ((value_37 | (1000LL * *(uint64 *)realtime_stats)) >> 32)
            value_38 /= value_37;
        else
            LOW32(value_38) = (uint32)value_38 / (uint32)value_37;
        HIGH16(ymmword_36C1320.m256_f32[4]) = value_38;
    } else {
        HIGH16(ymmword_36C1320.m256_f32[4]) = 0;
        if (!LOW32(clock_sample_table[0]))
            goto LABEL_383;
    }
    if (arg_1 + 16 < online_status_publish_at)
        online_status_publish_at = arg_1 + 16;
    if (value_35 == 3) {
        value_39 = 11;
        if ((uint8)(HIGH8(realtime_session_state) - 1) <= 3u)
            value_39 = online_client_data_ab65c0[(uint8)(HIGH8(realtime_session_state) - 1)];
        leave_online_session("refused by the world server", value_39, arg_1);
    }
LABEL_383:
    if (arg_1 >= online_slow_task_at) {
        ++LOW32(ymmword_36C1300.m256_f32[2]);
        online_slow_task_at = arg_1 + 500;
        value_40 = online_box_address + 8;
        if (online_box_address + 12 > (uint64)(online_box_address + 384) || online_box_address + 12 < value_40 ||
            online_box_address - 1 >= value_40) {
            if (!online_box_write_count++)
                log_printf("vi2gether: write kind %d at 0x%lx (%u B) refused", 3, online_box_address + 8, 4);
            goto LABEL_394;
        }
        if (is_direct_memory_access_enabled) {
            if (!(uint32)copy_game_memory_direct(online_box_address + 8, (int64)&ymmword_36C1300.m256_f32[2], 4u, 1))
                goto LABEL_393;
        } else if (!(uint32)write_game_memory((void *)pid, (int)online_box_address + 8, (int64)&ymmword_36C1300.m256_f32[2], 4)) {
        LABEL_393:
            ymmword_36C1748.m256_f32[2] = ymmword_36C1300.m256_f32[2];
        }
    }
LABEL_394:
    if (online_slow_task_at < (uint64)online_status_publish_at)
        online_status_publish_at = online_slow_task_at;
    build_online_status_block();
    publish_online_status();
    clock_gettime(4, dest);
    value_41 = 250;
    value_42 = 1000LL * *(uint64 *)dest[0].m256_f32 + *(uint64 *)&dest[0].m256_f32[2] / 0xF4240uLL;
    if (online_status_publish_at - value_42 < 0xFA)
        value_41 = online_status_publish_at - value_42;
    result = 1;
    if (online_status_publish_at > value_42)
        return value_41;
    return result;
}

extern Vec256 ymmword_36C1300;
extern Vec256 ymmword_36C1320;
extern _UNKNOWN locret_17;

// Sends a leave message and clears the session state.
char leave_online_session(const char *text, int arg_1, int64 arg_2) {
    char result;

    result = online_session_status;
    if ((uint32)online_session_status && (uint32)online_session_status != 3) {
        leave_realtime_session(text);
        log_printf("vi2gether: left (%s)", text);
        memset(&session_member_slots, 0, 0x800u);
        session_member_count = 0;
        result = (uint8)memset(&session_member_table, 0, 0x810u);
        *(int64 *)((char *)&online_session_status + 4) = 0;
        own_session_member_id = 0;
        roster_entry_count = 0;
        session_player_counts = 0;
        session_voice_state = 0;
        if (!rejoin_deadline_at)
            session_descriptor = 0u;
        if (arg_1) {
            BYTE2(ymmword_36C1300.m256_f32[5]) = arg_1;
            BYTE2(ymmword_36C1320.m256_f32[5]) = 4;
        }
        online_client_short_36c1678 = 0;
        online_client_short_36c167a = 0;
        online_client_byte_36c167c = 0;
        online_client_byte_36c167d = 0;
        online_client_byte_36c167e = 0;
        online_client_byte_36c167f = 0;
        online_client_byte_36c1680 = 0;
        online_client_byte_36c1681 = 0;
        online_client_byte_36c1682 = 0;
        online_client_byte_36c1683 = 0;
        online_client_byte_36c1684 = 0;
        online_client_byte_36c1685 = 0;
        online_client_byte_36c1686 = 0;
        online_client_byte_36c1687 = 0;
        online_client_byte_36c1688 = 0;
        online_client_byte_36c1689 = 0;
        online_client_byte_36c168a = 0;
        online_client_byte_36c168b = 0;
        online_client_byte_36c168c = 0;
        online_client_byte_36c168d = 0;
        online_client_byte_36c168e = 0;
        online_client_byte_36c168f = 0;
        online_client_byte_36c1690 = 0;
        online_client_byte_36c1691 = 0;
        online_client_byte_36c1692 = 0;
        online_client_byte_36c1693 = 0;
        online_client_byte_36c1694 = 0;
        online_client_byte_36c1695 = 0;
        online_client_byte_36c1696 = 0;
        online_client_byte_36c1697 = 0;
        online_client_byte_36c1698 = 0;
        online_client_byte_36c1699 = 0;
        online_client_byte_36c169a = 0;
        online_client_byte_36c169b = 0;
        online_client_byte_36c169c = 0;
        online_client_byte_36c169d = 0;
        online_client_byte_36c169e = 0;
        online_client_byte_36c169f = 0;
        online_client_byte_36c16a0 = 0;
        online_client_byte_36c16a1 = 0;
        online_client_byte_36c16a2 = 0;
        online_client_byte_36c16a3 = 0;
        online_client_byte_36c16a4 = 0;
        online_client_byte_36c16a5 = 0;
        online_client_byte_36c16a6 = 0;
        online_client_byte_36c16a7 = 0;
        online_client_byte_36c16a8 = 0;
        online_client_byte_36c16a9 = 0;
        online_client_byte_36c16aa = 0;
        online_client_byte_36c16ab = 0;
        LOW32(session_request_state) = 0;
        if (is_online_connected == 2) {
            ++WORD1(online_session_id);
            LOW32(online_session_status) = 3;
            session_state_code = 23;
            session_request_state = 0x200000004LL;
            session_retry_at = arg_2 + 500;
            online_client_short_36c1678 = WORD1(online_session_id);
            online_client_short_36c167a = 0;
            return send_encrypted_packet(&locret_17, (int)&online_client_short_36c1678, 4);
        } else {
            LOW32(online_session_status) = 0;
        }
    }
    return result;
}

extern Vec256 ymmword_36C1300;

// Saves what is needed and resets state to join the session again.
int64 begin_session_rejoin(int64 text, int arg_1, int64 arg_2) {
    char current_session_player_counts;
    int64 result;

    current_session_player_counts = session_player_counts;
    leave_realtime_session(text);
    log_printf("vi2gether: %s, on the way back into the session", (char *)text);
    if (current_session_player_counts != 1)
        LOW32(session_identifier) = own_session_member_id;
    memset(&session_member_slots, 0, 0x800u);
    session_member_count = 0;
    memset(&session_member_table, 0, 0x810u);
    has_roster_sequence = 0;
    own_session_member_id = 0;
    roster_entry_count = 0;
    session_player_counts = 0;
    session_voice_state = 0;
    online_session_status = 0;
    online_client_short_36c1678 = 0;
    online_client_short_36c167a = 0;
    online_client_byte_36c167c = 0;
    online_client_byte_36c167d = 0;
    online_client_byte_36c167e = 0;
    online_client_byte_36c167f = 0;
    online_client_byte_36c1680 = 0;
    online_client_byte_36c1681 = 0;
    online_client_byte_36c1682 = 0;
    online_client_byte_36c1683 = 0;
    online_client_byte_36c1684 = 0;
    online_client_byte_36c1685 = 0;
    online_client_byte_36c1686 = 0;
    online_client_byte_36c1687 = 0;
    online_client_byte_36c1688 = 0;
    online_client_byte_36c1689 = 0;
    online_client_byte_36c168a = 0;
    online_client_byte_36c168b = 0;
    online_client_byte_36c168c = 0;
    online_client_byte_36c168d = 0;
    online_client_byte_36c168e = 0;
    online_client_byte_36c168f = 0;
    online_client_byte_36c1690 = 0;
    online_client_byte_36c1691 = 0;
    online_client_byte_36c1692 = 0;
    online_client_byte_36c1693 = 0;
    online_client_byte_36c1694 = 0;
    online_client_byte_36c1695 = 0;
    online_client_byte_36c1696 = 0;
    online_client_byte_36c1697 = 0;
    online_client_byte_36c1698 = 0;
    online_client_byte_36c1699 = 0;
    online_client_byte_36c169a = 0;
    online_client_byte_36c169b = 0;
    online_client_byte_36c169c = 0;
    online_client_byte_36c169d = 0;
    online_client_byte_36c169e = 0;
    online_client_byte_36c169f = 0;
    online_client_byte_36c16a0 = 0;
    online_client_byte_36c16a1 = 0;
    online_client_byte_36c16a2 = 0;
    online_client_byte_36c16a3 = 0;
    online_client_byte_36c16a4 = 0;
    online_client_byte_36c16a5 = 0;
    online_client_byte_36c16a6 = 0;
    online_client_byte_36c16a7 = 0;
    online_client_byte_36c16a8 = 0;
    online_client_byte_36c16a9 = 0;
    online_client_byte_36c16aa = 0;
    online_client_byte_36c16ab = 0;
    LOW32(session_request_state) = 0;
    if (arg_1)
        close_online_connection();
    BYTE2(ymmword_36C1300.m256_f32[1]) |= 0x20u;
    rejoin_deadline_at = arg_2 + 60000;
    rejoin_next_try_at = arg_2;
    result = 3 * (uint32)(current_session_player_counts == 1) + 4;
    online_client_byte_36c1728 = 3 * (current_session_player_counts == 1) + 4;
    return result;
}

extern Vec256 ymmword_36C1300;
extern Vec256 ymmword_36C1320;

// Ends a rejoin attempt, reporting success or why there is no way back.
char finish_session_rejoin(int arg_1, char arg_2) {
    uint64 value_1, value_5;
    int value_2, value_3;
    int64 value_4;
    char *text;

    LOW8(value_1) = session_phase;
    if (rejoin_deadline_at == 0 || (uint8)session_phase == 0) {
        if (LOW32(ymmword_36C1300.m256_f32[4]) != 1)
            return value_1;
        LOW32(ymmword_36C1300.m256_f32[4]) = arg_1;
        if (arg_1 < 0) {
            BYTE2(ymmword_36C1300.m256_f32[5]) = -(char)arg_1;
            BYTE2(ymmword_36C1320.m256_f32[5]) = arg_2;
        } else {
            LOW8(value_1) = session_phase - 5;
            if ((uint8)(session_phase - 5) > 0xFDu)
                goto LABEL_13;
        }
        session_descriptor = 0u;
    LABEL_13:
        session_phase = 0;
        return value_1;
    }
    session_phase = 0;
    if ((uint32)arg_1 >= 0xFFFFFFEE || arg_1 == 0) {
        value_2 = 164933;
        if (_bittest(&value_2, arg_1 + 18)) {
            clock_gettime(4, &value_4);
            value_1 = 1000 * value_4 + value_5 / 0xF4240 + 2000;
            rejoin_next_try_at = value_1;
            return value_1;
        }
        if (!arg_1) {
            LOW8(value_1) = log_printf("vi2gether: back in the session", arg_2);
            BYTE2(ymmword_36C1300.m256_f32[1]) &= ~0x20u;
            rejoin_deadline_at = 0;
            return value_1;
        }
    }
    value_3 = -arg_1;
    if ((uint32)-arg_1 > 0x17)
        text = "?";
    else
        text = online_client_pointer_a36280[value_3];
    log_printf("vi2gether: no way back (%s)", text);
    BYTE2(ymmword_36C1300.m256_f32[1]) &= ~0x20u;
    LOW8(value_1) = 5;
    rejoin_deadline_at = 0;
    session_descriptor = 0u;
    if (arg_1 == -4)
        LOW8(value_3) = 5;
    BYTE2(ymmword_36C1300.m256_f32[5]) = value_3;
    BYTE2(ymmword_36C1320.m256_f32[5]) = arg_2;
    return value_1;
}

extern Vec256 ymmword_4173C58;
extern Vec256 ymmword_3565FF0;
extern Vec256 ymmword_3566010;
extern Vec256 ymmword_3566030;
extern Vec256 ymmword_3566050;
extern Vec256 ymmword_3566070;
extern Vec256 ymmword_3566090;
extern Vec256 ymmword_35660B0;
extern Vec256 ymmword_35660D0;
extern Vec256 ymmword_35660F0;
extern Vec256 ymmword_3566110;
extern Vec256 ymmword_3566148;
extern Vec256 ymmword_3566188;
extern Vec256 ymmword_35661A8;
extern Vec256 ymmword_35661C8;
extern Vec256 ymmword_35661E8;
extern Vec256 ymmword_3566208;
extern Vec256 ymmword_3566228;
extern Vec256 ymmword_3566248;
extern Vec256 ymmword_3566268;

// Sends a last realtime packet and clears the realtime state.
void leave_realtime_session(int64 text) {
    int realtime_packet;
    int64 value_1;

    if ((uint32)clock_sample_table) {
        if ((uint32)realtime_leave_state <= 1) {
            memset(&keepalive_packet_buffer, 0, 0x3498u);
            LOW8(ymmword_4173C58.m256_f32[3]) = 9;
            if (realtime_leave_state == 1)
                build_keepalive_packet();
            realtime_leave_state = 3;
            realtime_packet = build_realtime_packet(&realtime_send_buffer, 0x494u, &value_1);
            if (realtime_packet < 0) {
                ++realtime_change_count;
            } else if (realtime_send_function) {
                realtime_send_function(realtime_send_context, &realtime_send_buffer, (uint32)realtime_packet);
            }
        }
        log_printf("rv: left (%s)", (char *)text);
        realtime_event_ring_positions = 0;
        LOW32(clock_sample_table) = 0;
        *(uint128 *)ymmword_3565FF0.m256_f32 = 0u;
        *(uint128 *)&ymmword_3565FF0.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3566010.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566010.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3566030.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566030.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3566050.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566050.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3566070.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566070.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3566090.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566090.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35660B0.m256_f32 = 0u;
        *(uint128 *)&ymmword_35660B0.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35660D0.m256_f32 = 0u;
        *(uint128 *)&ymmword_35660D0.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35660F0.m256_f32 = 0u;
        *(uint128 *)&ymmword_35660F0.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3566110.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566110.m256_f32[4] = 0u;
        queue_realtime_state_notice(0, 0);
        HIGH32(clock_sample_table[0]) = 0;
        LOW8(realtime_session_state) = 0;
        memset(&realtime_player_table, 0, 0xA00u);
        online_client_int_41a3e78 = 0;
        menu_event_read_position = 0;
        *(uint128 *)ymmword_3566148.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566148.m256_f32[4] = 0u;
        online_client_data_3566168 = 0u;
        data_3566178 = 0u;
        *(uint128 *)ymmword_3566188.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566188.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35661A8.m256_f32 = 0u;
        *(uint128 *)&ymmword_35661A8.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35661C8.m256_f32 = 0u;
        *(uint128 *)&ymmword_35661C8.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35661E8.m256_f32 = 0u;
        *(uint128 *)&ymmword_35661E8.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3566208.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566208.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3566228.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566228.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3566248.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566248.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3566268.m256_f32 = 0u;
        *(uint128 *)&ymmword_3566268.m256_f32[4] = 0u;
        if (realtime_leave_value) {
            fclose(realtime_leave_value);
            realtime_leave_value = 0;
        }
    }
}

extern Vec256 ymmword_35660F0;

// Sets the realtime connection state and posts a notice to the menu.
uint64 queue_realtime_state_notice(int arg_1, char arg_2) {
    uint64 result, value_2, value_4;
    int64 value_1, value_3, src;
    int16 value_5;
    uint8 buffer_1[2];

    buffer_1[0] = arg_1;
    buffer_1[1] = arg_2;
    value_5 = 0;
    if (!arg_1)
        arg_2 = 0;
    HIGH32(clock_sample_table[0]) = (arg_1 == 0) + 3;
    HIGH8(realtime_session_state) = arg_2;
    LOW8(realtime_session_state) = 0;
    if ((uint8)realtime_local_slot) {
        LOW8(realtime_local_slot) = 0;
        is_realtime_roster_changed = 1;
        realtime_pending_notice_count = 0;
        drain_shared_ring(&realtime_event_ring_head, 13, 0, 0, 0);
        if (realtime_player_count) {
            push_shared_ring_record((char *)&loc_B + 1, (uint8)realtime_local_slot, 0, 0);
            is_realtime_roster_changed = 0;
        }
    }
    drain_shared_ring(&realtime_event_ring_head, 67, 0, 0, 0);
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
    src = 4259852;
    has_realtime_markers |= realtime_marker_count != 0;
    result = (uint32)realtime_event_ring_positions;
    realtime_marker_count = 0;
    online_page_notice_kind = 0;
    if ((uint32)(HIGH32(realtime_event_ring_positions) + realtime_event_ring_head - realtime_event_ring_positions) > 0xF) {
        value_1 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
        value_2 = (uint32)(realtime_event_ring_head - value_1);
        if ((uint32)value_2 >= 8)
            value_2 = 8;
        memcpy((char *)realtime_event_ring_data + value_1, &src, value_2);
        memcpy(realtime_event_ring_data, &buffer_1[value_2 - 8], (uint32)(8 - value_2));
        value_3 = ((uint32)realtime_event_ring_positions + 8) & (uint32)(realtime_event_ring_head - 1);
        value_4 = (uint32)(realtime_event_ring_head - value_3);
        if ((uint32)value_4 >= 4)
            value_4 = 4;
        memcpy((char *)realtime_event_ring_data + value_3, buffer_1, value_4);
        result = (uint64)memcpy(realtime_event_ring_data, &buffer_1[value_4], (uint32)(4 - value_4));
        LOW32(realtime_event_ring_positions) = realtime_event_ring_positions + 16;
        ++LOW32(ymmword_35660F0.m256_f32[1]);
    } else {
        ++realtime_dropped_event_count;
    }
    return result;
}

// Keeps the last eight delay and time offset samples.
void record_clock_sample(uint64 arg_1, int64 arg_2, uint64 arg_3) {
    bool value_1;
    uint64 value_2, value_3;
    char current_clock_sample_count, value_5;
    int64 value_4;
    uint32 value_6;

    value_1 = arg_3 < arg_1;
    value_2 = arg_3 - arg_1;
    if (!value_1) {
        current_clock_sample_count = clock_sample_count;
        value_3 = arg_2 - ((value_2 >> 1) + arg_1);
        if (clock_sample_count == 8) {
            value_4 = 2 * (uint32)(uint8)clock_sample_index;
            value_5 = (clock_sample_index + 1) & 7;
            clock_sample_table[value_4 + 42965] = value_2;
            clock_sample_table[value_4 + 42966] = value_3;
            clock_sample_index = value_5;
        } else {
            ++clock_sample_count;
            value_6 = 2 * ((clock_sample_index + current_clock_sample_count) & 7);
            clock_sample_table[value_6 + 42965] = value_2;
            clock_sample_table[value_6 + 42966] = value_3;
        }
    }
}

// ============================================================================
//  Menu Status
// ============================================================================

// Sets the status message of the online menu and logs it.
int64 set_online_status_text(const char *text) {
    char value_1;
    int64 result;

    snprintf(online_status_text, 0x60u, "%s", text);
    online_status_revision = 0;
    log_printf("vi2gether: %s", text);
    value_1 = 1;
    result = (uint8)(online_menu_revision + 1);
    if (online_menu_revision != -1)
        value_1 = online_menu_revision + 1;
    online_menu_revision = value_1;
    online_status_revision = value_1;
    return result;
}

// Asks the menu to open the on screen keyboard for an online text.
int64 open_online_keyboard(int arg_1, int64 arg_2, uint64 arg_3) {
    int64 result, value_2, value_3;
    int value_1, value_5, value_7;
    Vec256 vector_1, vector_2, vector_3, vector_4;
    uint32 value_4, value_6;
    char value_8;
    uint8 buffer_1[33];

    value_6 = 1;
    value_7 = 0;
    value_8 = 1;
    buffer_1[0] = 1;
    if (is_direct_memory_access_enabled) {
        result = copy_game_memory_direct(0x9200000048uLL, &value_6, 4u, 0);
        if ((uint32)result)
            return result;
    } else {
        result = read_game_memory((void *)pid, 0x48u, &value_6, 4);
        if ((uint32)result)
            return result;
    }
    if (is_direct_memory_access_enabled) {
        result = copy_game_memory_direct(game_image_base + 209147900, &value_7, 4u, 0);
        if ((uint32)result)
            return result;
    } else {
        result = read_game_memory((void *)pid, (int)game_image_base + 209147900, &value_7, 4);
        if ((uint32)result)
            return result;
    }
    if (is_direct_memory_access_enabled) {
        result = copy_game_memory_direct(game_image_base + 209147904, &value_8, 1u, 0);
        if ((uint32)result)
            return result;
    } else {
        result = read_game_memory((void *)pid, (int)game_image_base + 209147904, &value_8, 1);
        if ((uint32)result)
            return result;
    }
    if (is_direct_memory_access_enabled) {
        result = copy_game_memory_direct(game_image_base + 239493064, buffer_1, 1u, 0);
        if ((uint32)result)
            return result;
    } else {
        result = read_game_memory((void *)pid, (int)game_image_base + 239493064, buffer_1, 1);
        if ((uint32)result)
            return result;
    }
    result = value_6;
    if (value_6 && (!online_keyboard_target || arg_3 <= online_keyboard_timeout_at)) {
        if (!online_keyboard_target)
            online_keyboard_timeout_at = arg_3 + 1000;
        online_keyboard_target = arg_1;
        online_keyboard_context = arg_2;
    } else if (value_6 || !value_7 || value_8 || buffer_1[0]) {
        online_keyboard_target = 0;
        return set_online_status_text((char *)&online_client_block_a87dac);
    } else {
        value_1 = 159;
        *(uint128 *)&vector_1.m256_f32[4] = 0u;
        *(uint128 *)vector_1.m256_f32 = 0x9200000060uLL;
        memset(&vector_2, 0, sizeof(vector_2));
        memset(&vector_4, 0, sizeof(vector_4));
        memset(&vector_3, 0, sizeof(vector_3));
        if (arg_1 == 5)
            value_1 = 100;
        vector_1.m256_f32[5] = NAN;
        *(uint64 *)&vector_1.m256_f32[6] = 0x9200000090LL;
        *(uint128 *)vector_2.m256_f32 = 0u;
        LOW32(vector_2.m256_f32[4]) = value_1;
        *(uint64 *)&vector_2.m256_f32[5] = -1;
        LOW32(vector_2.m256_f32[7]) = 2;
        utf8_to_utf16(&vector_3, arg_2);
        value_4 = 0x80000000;
        value_5 = 1;
        value_2 = 0;
        value_3 = game_image_base + 120937760;
        result = write_menu_memory(0x9200000050LL, &vector_1, 0x80u);
        if (!(uint32)result) {
            result = write_menu_memory(0x920000004CLL, &value_4, 4u);
            if (!(uint32)result) {
                result = write_menu_memory(0x92000000F8LL, &value_2, 8u);
                if (!(uint32)result) {
                    result = write_menu_memory(0x9200000040LL, &value_3, 8u);
                    if (!(uint32)result) {
                        result = write_menu_memory(0x9200000048LL, &value_5, 4u);
                        if (!(uint32)result) {
                            online_keyboard_purpose = arg_1;
                            online_keyboard_state = 1;
                            online_client_long_35e7040 = arg_3;
                            online_keyboard_target = 0;
                        }
                    }
                }
            }
        }
    }
    return result;
}

extern Vec256 ymmword_36C1420;
extern Vec256 ymmword_36C1400;
extern Vec256 ymmword_36C13E0;
extern Vec256 ymmword_36C13C0;
extern Vec256 ymmword_36C13A0;
extern Vec256 ymmword_36C1380;
extern Vec256 ymmword_36C1360;
extern Vec256 ymmword_36C1340;
extern Vec256 ymmword_36C1300;
extern Vec256 ymmword_36C1320;
extern Vec256 ymmword_36C1460;
extern Vec256 ymmword_36C1440;

// Fills the status block the menu shows from the session state.
int64 build_online_status_block(void) {
    int current_online_session_status, current_session_member_count;
    bool value_1, value_2, value_16, value_17;
    char value_3, value_4, value_11, value_12, value_13, current_session_member_count_3, current_session_player_counts,
        current_is_online_connected, value_18, current_session_voice_state, current_roster_member_total, current_session_member_count_4;
    int16 value_5, value_6, current_online_ping_ms, value_9, value_14, current_roster_entry_count, value_15;
    int64 value_7, value_8, value_10, current_session_member_count_2, result;
    int128 wide_1;
    float amount_1;

    current_online_session_status = online_session_status;
    value_1 = (uint32)online_session_status == 1;
    value_2 = HIGH32(online_session_status) != 0;
    if (((uint32)online_session_status | 2) == 3) {
        value_3 = 5 * ((uint32)online_session_status == 3) + 3;
    LABEL_3:
        LOW8(ymmword_36C1300.m256_f32[5]) = value_3;
        value_4 = 2 * (value_3 == 3);
        goto LABEL_4;
    }
    if ((uint32)online_session_status == 2) {
        value_3 = (2 * (session_member_count >= 2)) | 4;
        goto LABEL_3;
    }
    if (is_online_connected == 2) {
        LOW8(ymmword_36C1300.m256_f32[5]) = 2;
        value_4 = 1;
        if (LOW32(ymmword_36C1300.m256_f32[4]) == 1)
            goto LABEL_4;
    } else {
        value_4 = 1;
        LOW8(ymmword_36C1300.m256_f32[5]) = is_online_connected == 1;
        if (is_online_connected == 1)
            goto LABEL_4;
    }
    value_4 = 0;
LABEL_4:
    BYTE1(ymmword_36C1300.m256_f32[5]) = value_4;
    BYTE2(ymmword_36C1300.m256_f32[1]) &= 0xF9u;
    current_session_member_count = session_member_count;
    if (session_member_count > 0) {
        value_5 = WORD2(own_session_member_id);
        value_6 = HIGH16(own_session_member_id);
        current_online_ping_ms = online_ping_ms;
        value_7 = 0;
        value_8 = 32LL * session_member_count;
        do {
            value_9 = *(uint16 *)&session_member_slots[value_7];
            session_member_slots[value_7 + 4] = (value_9 == value_5) | (2 * (value_9 == value_6));
            if (value_9 == value_5) {
                wide_1 = *(uint128 *)&ymmword_36C1320.m256_f32[6];
                value_10 = *(uint64 *)&ymmword_36C1340.m256_f32[2];
                *(uint16 *)&session_member_slots[value_7 + 2] = current_online_ping_ms;
                *(uint64 *)&session_member_slots[value_7 + 24] = value_10;
                *(uint128 *)&session_member_slots[value_7 + 8] = wide_1;
            }
            value_7 += 32;
        } while (value_8 != value_7);
    }
    value_11 = value_2 && value_1;
    current_session_member_count_2 = 8;
    if (current_session_member_count < 8)
        current_session_member_count_2 = (uint32)current_session_member_count;
    *(uint128 *)&ymmword_36C1420.m256_f32[4] = 0u;
    *(uint128 *)ymmword_36C1440.m256_f32 = 0u;
    *(uint128 *)&ymmword_36C1400.m256_f32[4] = 0u;
    *(uint128 *)ymmword_36C1420.m256_f32 = 0u;
    *(uint128 *)&ymmword_36C13E0.m256_f32[4] = 0u;
    *(uint128 *)ymmword_36C1400.m256_f32 = 0u;
    *(uint128 *)&ymmword_36C13C0.m256_f32[4] = 0u;
    *(uint128 *)ymmword_36C13E0.m256_f32 = 0u;
    *(uint128 *)&ymmword_36C13A0.m256_f32[4] = 0u;
    *(uint128 *)ymmword_36C13C0.m256_f32 = 0u;
    *(uint128 *)&ymmword_36C1380.m256_f32[4] = 0u;
    *(uint128 *)ymmword_36C13A0.m256_f32 = 0u;
    *(uint128 *)&ymmword_36C1360.m256_f32[4] = 0u;
    *(uint128 *)ymmword_36C1380.m256_f32 = 0u;
    *(uint128 *)&ymmword_36C1340.m256_f32[4] = 0u;
    *(uint128 *)ymmword_36C1360.m256_f32 = 0u;
    memcpy(&ymmword_36C1340.m256_f32[4], session_member_slots, 32 * current_session_member_count_2);
    if (current_online_session_status == 2) {
        value_12 = BYTE1(session_player_counts);
        value_13 = 1;
        current_session_member_count_3 = current_session_member_count;
    } else {
        current_session_member_count_3 = BYTE2(session_player_counts);
        value_12 = BYTE1(session_player_counts);
        value_13 = value_11;
        if (!value_11) {
            current_session_member_count_3 = 0;
            value_12 = 0;
        }
    }
    result = HIGH32(own_session_member_id);
    HIGH8(ymmword_36C1300.m256_f32[5]) = current_session_member_count_3;
    amount_1 = *(float *)&own_session_member_id;
    value_14 = HIGH16(own_session_member_id);
    BYTE1(ymmword_36C1320.m256_f32[5]) = value_12;
    current_roster_entry_count = roster_entry_count;
    value_15 = WORD2(own_session_member_id);
    if (!current_online_session_status) {
        amount_1 = 0.0;
        value_15 = 0;
    }
    ymmword_36C1300.m256_f32[6] = amount_1;
    if (current_online_session_status != 2)
        value_14 = 0;
    LOW16(ymmword_36C1300.m256_f32[7]) = value_15;
    if (current_online_session_status != 2)
        current_roster_entry_count = 0;
    HIGH16(ymmword_36C1300.m256_f32[7]) = value_14;
    LOW16(ymmword_36C1320.m256_f32[0]) = current_roster_entry_count;
    HIGH16(ymmword_36C1320.m256_f32[0]) = online_ping_ms;
    current_session_player_counts = session_player_counts;
    if (current_online_session_status != 2)
        current_session_player_counts = 0;
    LOW8(ymmword_36C1320.m256_f32[5]) = current_session_player_counts;
    current_is_online_connected = is_online_connected;
    HIGH8(ymmword_36C1320.m256_f32[5]) = 3;
    if (is_online_connected == 2) {
        HIGH16(ymmword_36C1440.m256_f32[4]) = 769;
        BYTE2(ymmword_36C1440.m256_f32[6]) = online_server_index;
        if (login_state == 4) {
            if (is_logged_in) {
                value_16 = 0;
                if (published_session_id == (uint16)online_session_id && !HIGH32(account_request_state))
                    value_16 = account_request_length == 0 || account_request_type != 34;
            } else {
                value_16 = 1;
            }
        } else {
            value_16 = 0;
        }
    } else {
        HIGH16(ymmword_36C1440.m256_f32[4]) = is_online_connected == 1 && DWORD1(online_send_sequence) != 0;
        if (is_online_connected)
            current_is_online_connected = online_server_index;
        BYTE2(ymmword_36C1440.m256_f32[6]) = current_is_online_connected;
        *(uint64 *)&ymmword_36C1460.m256_f32[3] = 0;
        value_16 = 0;
        *(uint128 *)&ymmword_36C1440.m256_f32[7] = 0u;
    }
    value_17 = value_13 == 0;
    value_18 = HIGH8(session_player_counts);
    current_session_voice_state = session_voice_state;
    current_roster_member_total = roster_member_total;
    current_session_member_count_4 = byte_42f598b;
    LOW8(ymmword_36C1440.m256_f32[5]) = value_16;
    if (value_17)
        result = 0;
    HIGH8(ymmword_36C1440.m256_f32[5]) = result;
    if (value_17) {
        value_18 = 0;
        current_session_voice_state = 0;
    }
    if (!value_11) {
        current_roster_member_total = 0;
        current_session_member_count_4 = 0;
    }
    BYTE1(ymmword_36C1440.m256_f32[5]) = value_18;
    BYTE2(ymmword_36C1440.m256_f32[5]) = current_session_voice_state;
    if (current_online_session_status == 2) {
        current_roster_member_total = current_session_member_count;
        current_session_member_count_4 = current_session_member_count;
    }
    LOW8(ymmword_36C1440.m256_f32[6]) = current_roster_member_total;
    BYTE1(ymmword_36C1440.m256_f32[6]) = current_session_member_count_4;
    return result;
}

extern Vec256 ymmword_36C1748;
extern Vec256 ymmword_36C1300;

// Writes changed parts of the status block to the menu.
uint64 publish_online_status() {
    uint64 value_1, result;

    if (memcmp(&ymmword_36C1300.m256_f32[5], &ymmword_36C1748.m256_f32[5], 0x16Cu)) {
        if (online_box_address - 1 < (uint64)(online_box_address + 20) && online_box_address + 384 >= (uint64)(online_box_address + 20)) {
            if (is_direct_memory_access_enabled) {
                if ((uint32)copy_game_memory_direct(online_box_address + 20, (int64)&ymmword_36C1300.m256_f32[5], 0x16Cu, 1))
                    goto LABEL_8;
            } else if ((uint32)write_game_memory((void *)pid, (int)online_box_address + 20, (int64)&ymmword_36C1300.m256_f32[5], 364)) {
                goto LABEL_8;
            }
            memcpy(&ymmword_36C1748.m256_f32[5], &ymmword_36C1300.m256_f32[5], 0x16Cu);
            goto LABEL_8;
        }
        if (!online_box_write_count++)
            log_printf("vi2gether: write kind %d at 0x%lx (%u B) refused", 3, online_box_address + 20, 364);
    }
LABEL_8:
    if (HIGH16(ymmword_36C1300.m256_f32[1]) == HIGH16(ymmword_36C1748.m256_f32[1]))
        goto LABEL_21;
    value_1 = online_box_address + 6;
    if (online_box_address + 8 > (uint64)(online_box_address + 384) || online_box_address + 8 < value_1 ||
        online_box_address - 1 >= value_1) {
        if (!online_box_write_count++)
            log_printf("vi2gether: write kind %d at 0x%lx (%u B) refused", 3, online_box_address + 6, 2);
    } else {
        if (is_direct_memory_access_enabled) {
            if ((uint32)copy_game_memory_direct(online_box_address + 6, (int64)&ymmword_36C1300.m256_f32[1] + 2, 2u, 1))
                goto LABEL_21;
        } else if ((uint32)write_game_memory((void *)pid, (int)online_box_address + 6, (int64)&ymmword_36C1300.m256_f32[1] + 2, 2)) {
            goto LABEL_21;
        }
        HIGH16(ymmword_36C1748.m256_f32[1]) = HIGH16(ymmword_36C1300.m256_f32[1]);
    }
LABEL_21:
    result = LOW32(ymmword_36C1300.m256_f32[4]);
    if (LOW32(ymmword_36C1300.m256_f32[4]) == LOW32(ymmword_36C1748.m256_f32[4]))
        return result;
    result = online_box_address + 16;
    if (online_box_address + 20 > (uint64)(online_box_address + 384) || online_box_address + 20 < result ||
        online_box_address - 1 >= result) {
        if (!online_box_write_count++)
            return log_printf("vi2gether: write kind %d at 0x%lx (%u B) refused", 3, online_box_address + 16, 4);
    } else {
        if (is_direct_memory_access_enabled) {
            result = copy_game_memory_direct(online_box_address + 16, (int64)&ymmword_36C1300.m256_f32[4], 4u, 1);
            if ((uint32)result)
                return result;
        LABEL_31:
            result = LOW32(ymmword_36C1300.m256_f32[4]);
            ymmword_36C1748.m256_f32[4] = ymmword_36C1300.m256_f32[4];
            return result;
        }
        result = write_game_memory((void *)pid, (int)online_box_address + 16, (int64)&ymmword_36C1300.m256_f32[4], 4);
        if (!(uint32)result)
            goto LABEL_31;
    }
    return result;
}

// Returns the game color name closest to an RGB value.
char *pick_game_color_name(uint32 arg_1) {
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13;
    int value_1, value_3, value_4, value_6, value_11, value_14;
    uint32 value_2, value_15, value_16;
    uint32 value_5, value_7, value_10, value_17;
    int64 value_8, value_13, value_18, value_20, value_21, value_23, value_25;
    bool value_9, value_12, value_24;
    int32 value_19;
    char value_22;

    vector_1.m128i_i32[0] = arg_1;
    value_1 = (uint8)arg_1;
    value_2 = HIGH16(arg_1);
    value_3 = BYTE1(arg_1);
    value_4 = (uint8)arg_1 - 136;
    vector_1.m128i_i32[1] = arg_1;
    vector_1.m128i_i32[2] = arg_1;
    vector_1.m128i_i32[3] = arg_1;
    vector_2 = v_paddd(v_psrld(vector_1, 16), (Vec128)online_client_block_ab5b60);
    vector_3.m128i_i32[0] = BYTE1(arg_1);
    vector_3.m128i_i32[1] = BYTE1(arg_1);
    vector_3.m128i_i32[2] = BYTE1(arg_1);
    vector_3.m128i_i32[3] = BYTE1(arg_1);
    vector_4 = v_paddd(vector_3, (Vec128)online_client_block_ab8fb0);
    vector_5.m128i_i32[0] = (uint8)arg_1;
    vector_5.m128i_i32[1] = (uint8)arg_1;
    vector_5.m128i_i32[2] = (uint8)arg_1;
    vector_5.m128i_i32[3] = (uint8)arg_1;
    vector_6 = v_paddd(vector_5, (Vec128)online_client_block_ab8040);
    value_5 = 3 * ((uint8)arg_1 - 205) * ((uint8)arg_1 - 205) + 2 * (value_2 - 32) * (value_2 - 32) +
              4 * (BYTE1(arg_1) - 153) * (BYTE1(arg_1) - 153);
    value_6 = BYTE1(arg_1) - 136;
    vector_7 = v_pmulld(vector_2, vector_2);
    value_7 = 3 * (value_1 - 149) * (value_1 - 149) + 2 * (value_2 - 122) * (value_2 - 122) + 4 * (value_3 - 221) * (value_3 - 221);
    value_8 = 0;
    vector_8 = v_pmulld(vector_4, vector_4);
    value_9 = value_7 < value_5;
    if (value_7 < value_5)
        value_5 = 3 * (value_1 - 149) * (value_1 - 149) + 2 * (value_2 - 122) * (value_2 - 122) + 4 * (value_3 - 221) * (value_3 - 221);
    LOW8(value_8) = value_9;
    vector_9 = v_paddd(v_paddd(vector_7, vector_7), v_pslld(vector_8, 2));
    vector_10 = v_pmulld(vector_6, vector_6);
    value_10 = 3 * value_4 * value_4 + 2 * (value_2 - 136) * (value_2 - 136) + 4 * value_6 * value_6;
    value_11 = value_1 - 144;
    value_12 = value_10 < value_5;
    if (value_10 < value_5)
        value_5 = value_10;
    value_13 = 2;
    vector_11 = v_paddd(vector_10, vector_10);
    if (!value_12)
        value_13 = value_8;
    value_14 = (value_3 - 169) * (value_3 - 169);
    vector_12 = v_paddd(v_paddd(vector_10, vector_11), vector_9);
    value_15 = vector_12.m128i_u32[3];
    value_16 = vector_12.m128i_u32[2];
    value_17 = 3 * value_11 * value_11 + 2 * (value_2 - 246) * (value_2 - 246) + 4 * value_14;
    value_18 = 3;
    if (value_17 >= value_5)
        value_18 = value_13;
    else
        value_5 = value_17;
    value_19 = vector_12.m128i_i32[1];
    if (vector_12.m128i_i32[3] >= value_5)
        value_15 = value_5;
    if (vector_12.m128i_i32[2] >= value_15)
        value_16 = value_15;
    if (vector_12.m128i_i32[1] >= value_16)
        value_19 = value_16;
    vector_13.m128i_i32[0] = value_19;
    vector_13.m128i_i32[1] = value_16;
    value_20 = 4;
    vector_13.m128i_i32[2] = value_15;
    vector_13.m128i_i32[3] = value_5;
    value_21 = 5;
    value_22 = mm_movemask_ps((Vec128)v_pcmpeqd(vector_12, v_pmaxud(vector_12, vector_13))) ^ 0xF;
    if ((value_22 & 8) == 0)
        value_20 = value_18;
    if ((value_22 & 4) == 0)
        value_21 = value_20;
    value_23 = 6;
    if ((value_22 & 2) == 0)
        value_23 = value_21;
    value_24 = (value_22 & 1) == 0;
    value_25 = 7;
    if (value_24)
        value_25 = value_23;
    return (char *)&online_client_data_b06080 + 12 * value_25 + 4;
}

// Sets the status text and queues a notification for the menu.
int64 show_online_notice(const char *text) {
    char value_1, value_7, value_10;
    int64 result, value_2, value_3, value_8, value_13;
    int current_notice_queue_read_count, value_6, value_9;
    uint32 value_4, value_11, value_12;
    uint8 value_5;
    uint64 value_14;
    char *text_2;
    char *text_1;
    char *text_3;
    char *text_4;

    text_2 = text;
    snprintf(online_status_text, 0x60u, "%s", text);
    online_status_revision = 0;
    log_printf("vi2gether: %s", text);
    value_1 = 1;
    result = (uint8)(online_menu_revision + 1);
    if (online_menu_revision != -1)
        value_1 = online_menu_revision + 1;
    online_menu_revision = value_1;
    online_status_revision = value_1;
    if (!voice_talk_record || !notice_setting_value) {
        current_notice_queue_read_count = notice_queue_read_count;
        if ((uint32)(notice_queue_read_count - notice_queue_write_count) >= 6)
            ++notice_queue_write_count;
        value_2 = notice_queue_read_count % 6u;
        online_notice_queue[value_2 + 1536] = 0;
        notice_queue_read_count = current_notice_queue_read_count + 1;
        value_3 = (uint32)((uint32)value_2 << 8);
        strcpy(&online_notice_queue[value_3], "VI2GETHER: ");
        value_4 = -2128831035;
        if (text) {
            value_5 = *text;
            if (*text) {
                text_1 = text + 1;
                do {
                    value_4 = 16777619 * (value_4 ^ value_5);
                    value_5 = *text_1++;
                } while (value_5);
            }
        }
        text_3 = &online_notice_queue[value_3];
        if (notice_display_mode == 1) {
            value_6 = ((int *)&notice_record)[0];
            if ((uint32)(((int *)&notice_record)[0] - 0x20000) >= 0xFFFE0001) {
                value_11 = 0;
                do {
                    value_12 = (value_6 + value_11) >> 1;
                    value_13 = 2 * value_12;
                    if (((int *)&notice_record)[value_13 + 2] < value_4) {
                        value_12 = value_6;
                        value_11 = ((value_6 + value_11) >> 1) + 1;
                    } else if (((int *)&notice_record)[value_13 + 2] <= value_4) {
                        value_14 = (uint32)((int *)&notice_record)[value_13 + 3];
                        if (value_14 <= 0xFFFFE && *((uint8 *)notice_record + value_14))
                            text_2 = (char *)notice_record + value_14;
                        break;
                    }
                    value_6 = value_12;
                } while (value_11 < value_12);
            }
        }
        value_7 = *text_2;
        text_4 = (char *)(text_3 + 11);
        if (*text_2) {
            value_8 = 11;
            value_9 = 0;
            do {
                if (value_9 != 0 || value_7 != 37 || text_2[1] != 115) {
                    ++value_8;
                    *text_4 = value_7;
                } else {
                    ++text_2;
                    value_9 = 1;
                }
                value_7 = text_2[1];
                text_4 = (char *)&text_3[value_8];
                if (!value_7)
                    break;
                ++text_2;
            } while (value_8 < 111);
            if ((uint64)value_8 >= 0x6F) {
                while (text_4 > text_3) {
                    value_10 = *--text_4;
                    if (value_10 >= -64) {
                        if ((uint8)value_10 < 0xC0u)
                            ++text_4;
                        break;
                    }
                }
            }
        }
        *text_4 = 0;
        return log_printf("vi2gether: notify '%s'", text_3);
    }
    return result;
}

// Sets the online status text and logs it.
int64 set_online_error_text(const char *text_1) {
    snprintf(online_status_text, 0x60u, "%s", text_1);
    online_status_revision = 0;
    return log_printf("vi2gether: %s", text_1);
}

// Probably: reads a 24 bit value the menu keeps before the online box, defaulting to white.
int64 read_online_menu_color(void) {
    int64 current_online_box_address, result;
    int is_direct_memory_access_enabled_2, game_memory, current_game_memory, value_3;
    bool value_1;
    uint64 value_2;
    uint32 buffer_1[3];

    current_online_box_address = online_box_address;
    result = 0xFFFFFF;
    value_3 = 0;
    buffer_1[0] = 0xFFFFFF;
    if (online_box_address && online_box_address != 64800) {
        is_direct_memory_access_enabled_2 = is_direct_memory_access_enabled
                                                ? copy_game_memory_direct(online_box_address - 3360, &value_3, 4u, 0)
                                                : read_game_memory((void *)pid, (int)online_box_address - 3360, &value_3, 4);
        value_1 = is_direct_memory_access_enabled_2 == 0;
        result = 0xFFFFFF;
        if (value_1 && value_3 == 1296585812) {
            value_2 = current_online_box_address - 3292;
            if (is_direct_memory_access_enabled)
                game_memory = copy_game_memory_direct(value_2, buffer_1, 4u, 0);
            else
                game_memory = read_game_memory((void *)pid, value_2, buffer_1, 4);
            current_game_memory = game_memory;
            result = buffer_1[0] & 0xFFFFFF;
            if (current_game_memory)
                return buffer_1[0];
        }
    }
    return result;
}

// ============================================================================
//  Online Menu Pages
// ============================================================================

extern Vec256 ymmword_36C1320;
extern Vec256 ymmword_41A4840;
extern Vec256 ymmword_36C1440;
extern Vec256 ymmword_36C1300;

// Builds the rows and labels of the online menu for the current state.
int64 build_online_menu_page(void) {
    int value_1, current_online_session_status, current_session_member_count, current_session_member_count_2, value_27, value_28, value_29,
        value_35, current_login_state, value_43, value_44, current_chat_message_count, value_52, value_65;
    int value_79, value_80, current_realtime_session_state_3, current_realtime_session_state_4, current_realtime_session_state_5,
        current_notice_setting_byte, value_112, value_115;
    uint8 value_2, value_11, value_12, value_13, value_18, value_22, value_24, value_41, value_51, value_59, value_63, value_67, value_75,
        value_77;
    uint8 value_94, value_100, value_111, value_113;
    uint32 value_3, value_4, value_6, value_19, value_30, value_31, value_33, value_36, value_37, value_39, value_42, value_53, value_64,
        value_68;
    uint32 value_69, value_76, value_78, value_81, value_82, value_85, value_86, current_realtime_event_stage, value_99, value_101,
        value_114;
    int64 value_5, value_9, value_10, value_14, value_15, value_16, value_20, value_23, value_25, value_26, value_32, value_38, value_45,
        value_46;
    int64 value_47, value_48, value_49, value_50, value_54, value_55, value_56, value_57, value_58, value_70, value_72, value_83, value_87,
        value_89;
    int64 value_91, value_92, value_93, value_95, value_96, value_97, value_98, value_102, current_online_page_notice_kind, value_104,
        value_105, value_106, value_107, value_108;
    int64 value_109, value_110;
    uint64 value_7, value_34, value_40, value_66, value_71, value_84, value_88, value_90;
    bool value_8, value_17;
    char value_21, value_60, value_61, current_realtime_room_flags, value_62, current_realtime_session_state, value_73, value_74,
        current_realtime_session_state_2, value_103;
    int128 wide_1;
    char *text;
    char *current_online_status_text;
    char *text_2;
    char *text_3;
    char *current_online_status_text_2;
    char *text_4;
    char *text_5;
    int128 *current_sanitized_player_name;
    char *text_6;
    char *text_7;
    char *text_8;
    char *text_9;
    char *text_10;
    char *current_online_status_text_3;
    char *text_11;
    char *text_12;
    char *text_13;
    char *current_online_status_text_4;
    char *text_14;
    char *text_15;
    char *text_16;
    char *text_17;
    char *current_online_status_text_5;
    char *text_1;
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
    char *text_30;
    char *current_online_status_text_6;
    char *text_31;
    char *text_32;
    char *text_33;
    char *text_34;
    char *text_35;
    char *text_36;
    char *text_37;
    char *current_online_status_text_7;
    char *text_38;
    char *text_39;
    char *text_40;
    int64 *pointer_1;
    char *text_41;
    char *text_42;
    char *text_43;
    uint8 *pointer_2;
    char *text_44;
    char *current_online_status_text_8;
    char *text_45;
    uint8 *pointer_3;
    char *text_46;
    uint8 *pointer_4;
    char *text_47;
    char *text_48;
    char *text_49;
    char *text_50;
    int64 *pointer_5;
    uint8 *pointer_6;
    char *text_51;
    char *text_52;
    char *text_53;
    char *current_online_status_text_9;
    char *text_54;
    char *text_55;
    uint8 *pointer_7;
    char *text_56;
    char *text_57;
    Vec128 vector_1; // rcx OVERLAPPED
    char *text_58;
    int64 value_116; // r11 OVERLAPPED
    uint8 value_117;
    char *current_online_status_text_10;
    uint32 value_118;
    int value_119;
    uint32 value_120;
    int64 value_121;
    uint64 value_122;
    uint32 value_123;
    uint32 value_124;
    int64 value_125;
    uint32 value_126;
    uint64 value_127;
    uint32 value_128;
    uint32 value_129;
    int64 value_130;
    uint32 value_131;
    uint64 value_132;
    int64 value_133;
    Vec128 vector_2; // rsi OVERLAPPED
    int64 value_134;
    Vec128 vector_3;
    Vec128 vector_4;
    Vec128 vector_5;
    Vec128 vector_6;
    int64 value_135;
    Vec128 vector_7;
    Vec128 vector_8;
    int64 value_136;
    Vec128 vector_9;
    Vec128 vector_10;
    Vec128 vector_11;
    Vec128 vector_12;
    int64 value_137;
    Vec128 vector_13;
    Vec128 vector_14;
    Vec128 vector_15;
    int64 value_138;
    Vec128 vector_16;
    Vec128 vector_17;
    Vec128 vector_18;
    Vec128 vector_19;
    Vec128 vector_20;
    int64 value_139;
    Vec128 vector_21;
    Vec128 vector_22;
    int64 value_140;
    Vec128 vector_23;
    Vec128 vector_24;
    Vec128 vector_25;
    Vec128 vector_26;
    Vec128 vector_27;
    int64 value_141;
    Vec128 vector_28;
    Vec128 vector_29;
    int64 value_142;
    Vec128 vector_30;
    Vec128 vector_31;
    Vec128 vector_32;
    Vec128 vector_33;
    int128 wide_2;
    Vec128 vector_34;
    Vec256 vector_35;
    Vec256 vector_36;
    Vec256 vector_37;
    Vec256 vector_38;
    int128 wide_3;
    int128 wide_4;
    Vec256 vector_39;
    int128 wide_5;
    int128 wide_6;
    int128 wide_7;
    int128 wide_8;
    Vec128 vector_40;
    Vec128 vector_41;
    int64 value_143;
    int128 wide_9;
    int128 wide_10;
    Vec128 vector_42;
    Vec128 vector_43;
    int64 value_144;
    Vec128 vector_44;
    Vec128 vector_45;
    Vec128 vector_46;
    Vec128 vector_47;
    int64 value_145;
    Vec128 vector_48;
    Vec128 vector_49;
    Vec128 vector_50;
    int64 value_146;
    Vec128 vector_51;
    Vec128 vector_52;
    Vec128 vector_53;
    Vec128 vector_54;
    int64 value_147;
    Vec128 vector_55;
    Vec128 vector_56;
    Vec128 vector_57;
    int64 value_148;
    Vec128 vector_58;
    Vec128 vector_59;
    Vec128 vector_60;
    Vec128 vector_61;
    Vec256 vector_62;
    Vec256 vector_63;
    Vec256 vector_64;
    int128 wide_11;
    int128 wide_12;
    int128 wide_13;
    int128 wide_14;
    int128 wide_15;
    int128 wide_16;
    Vec256 vector_65;
    Vec256 vector_66;
    int128 wide_17;
    int128 wide_18;
    Vec256 vector_67;
    Vec128 vector_68;
    Vec128 vector_69;
    char *text_59;
    int value_149;
    int value_150;
    char *text_60;
    int value_151;
    char *text_61;
    char *text_62;
    char *text_63;
    Vec128 vector_70;
    char *text_64;
    char *text_65;
    char *text_66;
    char *text_67;
    uint8 value_152;
    uint8 *pointer_8;
    uint32 value_153;
    uint32 value_154;
    uint32 value_155;
    int64 value_156;
    uint32 value_157;
    uint64 value_158;
    int value_159;
    int current_is_position_display_enabled;
    char current_has_own_position;
    int value_160;
    uint32 value_161;
    uint32 value_162;
    int64 value_163;
    uint32 value_164;
    uint32 value_165;
    int64 value_166;
    uint32 value_167;
    uint64 value_168;
    uint8 value_169;
    uint8 *pointer_9;
    uint32 value_170;
    int value_171;
    int value_172;
    char *text_68;
    uint8 current_online_server_flag;
    int64 current_online_server_index;
    uint32 value_173;
    uint32 value_174;
    int64 value_175;
    uint64 value_176;
    int128 wide_19;
    int64 value_177;
    int64 value_178;
    uint8 buffer_1[48];
    char s[72];
    int64 value_179;
    int64 value_180;

    memset(player_list_rows, 0, 0x12648u);
    text = "Client";
    if (notice_display_mode != 1)
        goto LABEL_3;
    value_1 = notice_record[0];
    if ((uint32)(notice_record[0] - 0x20000) < 0xFFFE0001)
        goto LABEL_3;
    value_3 = 0;
    while (1) {
        value_4 = (value_1 + value_3) >> 1;
        value_5 = 2 * value_4;
        value_6 = notice_record[value_5 + 2];
        if (value_6 > 0xD5A6163D)
            break;
        value_4 = value_1;
        value_3 = ((value_1 + value_3) >> 1) + 1;
    LABEL_8:
        value_1 = value_4;
        if (value_3 >= value_4)
            goto LABEL_3;
    }
    if (value_6 != -710535618)
        goto LABEL_8;
    value_7 = (uint32)notice_record[value_5 + 3];
    if (value_7 <= 0xFFFFE) {
        text = "Client";
        if (*((uint8 *)notice_record + value_7))
            text = (char *)notice_record + value_7;
    }
LABEL_3:
    snprintf(online_menu_title, 0x28u, "%s %s", text, "1.3.7");
    value_2 = BYTE2(ymmword_36C1300.m256_f32[5]);
    if (BYTE2(ymmword_36C1300.m256_f32[5]) | ((char *)&online_status_text)[0]) {
        if (((char *)&online_status_text)[0]) {
            current_online_status_text = online_status_text;
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 11 && BYTE2(ymmword_36C1320.m256_f32[5]) == 3) {
            current_online_status_text = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 3 && last_online_menu_command == 7) {
            current_online_status_text = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_36C1300.m256_f32[5]) - 1) >= 0x17u)
                value_2 = 0;
            current_online_status_text = (&online_client_pointer_a36ec0)[value_2];
        }
        add_online_menu_row(0, 5, 0, 2334953135LL, "Message", current_online_status_text);
        if (((char *)&online_status_text)[0] && LOW8(player_list_rows[0]))
            *((uint8 *)&player_list_rows[12 * (uint32)LOW8(player_list_rows[0]) - 2] - 6) = online_status_revision;
    }
    value_8 = LOW32(ymmword_36C1300.m256_f32[4]) == 1 || is_online_connected == 1;
    if ((uint32)online_session_status || rejoin_deadline_at) {
        if (value_8) {
            if ((uint8)(LOW8(ymmword_36C1300.m256_f32[5]) - 3) >= 6u) {
                if ((BYTE2(ymmword_36C1300.m256_f32[1]) & 0x20) != 0) {
                    text_2 = "Connection lost, coming back...";
                } else {
                    text_4 = "Typing...";
                    text_2 = "Contacting the server...";
                    if (!online_keyboard_purpose)
                        text_4 = "Not connected";
                    if (is_online_connected != 1)
                        text_2 = text_4;
                }
            } else {
                text_2 = online_client_pointer_a36fb0[(uint8)(LOW8(ymmword_36C1300.m256_f32[5]) - 3)];
            }
        } else {
            text_2 = 0;
        }
        text_3 = "Leave session";
        value_9 = 4;
        value_10 = 839449466;
    } else {
        if (value_8) {
            if ((uint8)(LOW8(ymmword_36C1300.m256_f32[5]) - 3) >= 6u) {
                if ((BYTE2(ymmword_36C1300.m256_f32[1]) & 0x20) != 0) {
                    text_2 = "Connection lost, coming back...";
                } else {
                    text_5 = "Typing...";
                    text_2 = "Contacting the server...";
                    if (!online_keyboard_purpose)
                        text_5 = "Not connected";
                    if (is_online_connected != 1)
                        text_2 = text_5;
                }
            } else {
                text_2 = online_client_pointer_a36fb0[(uint8)(LOW8(ymmword_36C1300.m256_f32[5]) - 3)];
            }
        } else {
            text_2 = 0;
            if (login_state != 4)
                text_2 = "Log in first";
        }
        text_3 = "Join public session";
        value_9 = 1;
        value_10 = 3384586826LL;
    }
    add_online_menu_row(0, 0, value_9, value_10, text_3, text_2);
    add_online_menu_row(0, 6, 0, 0, "Privacy", 0);
    add_online_menu_row(0, 5, 0, 2077545428, "Players are strangers", "share no personal info");
    add_online_menu_row(1, 1, 3, 2968454036LL, "Create Session", 0);
    add_online_menu_row(1, 1, 4, 3384586826LL, "Join Session", 0);
    add_online_menu_row(1, 1, 6, 839449466, "Quit Session", 0);
    value_11 = BYTE2(ymmword_36C1300.m256_f32[5]);
    if (BYTE2(ymmword_36C1300.m256_f32[5]) | ((char *)&online_status_text)[0]) {
        if (((char *)&online_status_text)[0]) {
            current_online_status_text_2 = online_status_text;
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 11 && BYTE2(ymmword_36C1320.m256_f32[5]) == 3) {
            current_online_status_text_2 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 3 && last_online_menu_command == 7) {
            current_online_status_text_2 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_36C1300.m256_f32[5]) - 1) >= 0x17u)
                value_11 = 0;
            current_online_status_text_2 = (&online_client_pointer_a36ec0)[value_11];
        }
        add_online_menu_row(1, 5, 0, 2334953135LL, "Message", current_online_status_text_2);
        if (((char *)&online_status_text)[0] && BYTE1(player_list_rows[0]))
            BYTE2(player_list_rows[12 * (uint32)BYTE1(player_list_rows[0]) + 669]) = online_status_revision;
    }
    add_online_menu_row(1, 6, 0, 0, "Privacy", 0);
    add_online_menu_row(1, 5, 0, 320359723, "Sessions are not listed", "ID + password only");
    current_sanitized_player_name = &sanitized_player_name;
    if (!(uint8)sanitized_player_name)
        current_sanitized_player_name = (int128 *)"-";
    add_online_menu_row(3, 0, 11, 2475073858LL, "Session name", current_sanitized_player_name);
    text_6 = "Set";
    text_7 = "Set";
    if (!online_menu_toggle_a)
        text_7 = "-";
    add_online_menu_row(3, 0, 12, 320359723, "Password", text_7);
    add_online_menu_row(3, 3, 0, 3715918249LL, "Max players", 0);
    if ((uint32)voice_talk_mode > 2uLL)
        text_8 = "Teams";
    else
        text_8 = (char *)online_client_data_b07260 + online_client_data_b07260[voice_talk_mode];
    add_online_menu_row(3, 0, 19, 399400416, "PvP", text_8);
    text_9 = "On";
    if (!voice_open_mic_choice)
        text_9 = "Off";
    add_online_menu_row(3, 0, 20, 2475073858LL, "Shared traffic and people", text_9);
    if (login_state == 4) {
        if (last_online_menu_command == 3 && (LOW32(ymmword_36C1300.m256_f32[4]) == 1 || is_online_connected == 1)) {
            if ((uint8)(LOW8(ymmword_36C1300.m256_f32[5]) - 3) >= 6u) {
                if ((BYTE2(ymmword_36C1300.m256_f32[1]) & 0x20) != 0) {
                    text_10 = "Connection lost, coming back...";
                } else {
                    text_11 = "Typing...";
                    text_10 = "Contacting the server...";
                    if (!online_keyboard_purpose)
                        text_11 = "Not connected";
                    if (is_online_connected != 1)
                        text_10 = text_11;
                }
            } else {
                text_10 = online_client_pointer_a36fb0[(uint8)(LOW8(ymmword_36C1300.m256_f32[5]) - 3)];
            }
        } else {
            text_10 = 0;
        }
    } else {
        text_10 = "Log in first";
    }
    add_online_menu_row(3, 0, 2, 2968454036LL, "Create", text_10);
    value_12 = BYTE2(ymmword_36C1300.m256_f32[5]);
    if (BYTE2(ymmword_36C1300.m256_f32[5]) | ((char *)&online_status_text)[0]) {
        if (((char *)&online_status_text)[0]) {
            current_online_status_text_3 = online_status_text;
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 11 && BYTE2(ymmword_36C1320.m256_f32[5]) == 3) {
            current_online_status_text_3 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 3 && last_online_menu_command == 7) {
            current_online_status_text_3 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_36C1300.m256_f32[5]) - 1) >= 0x17u)
                value_12 = 0;
            current_online_status_text_3 = (&online_client_pointer_a36ec0)[value_12];
        }
        add_online_menu_row(3, 5, 0, 2334953135LL, "Message", current_online_status_text_3);
        if (((char *)&online_status_text)[0] && BYTE3(player_list_rows[0]))
            BYTE2(player_list_rows[12 * (uint32)BYTE3(player_list_rows[0]) + 2013]) = online_status_revision;
    }
    text_12 = "-";
    if (online_menu_notice_state) {
        snprintf(s, 0x2Cu, "%u", online_menu_notice_state);
        text_12 = "-";
        if (online_menu_notice_state)
            text_12 = s;
    }
    add_online_menu_row(4, 0, 13, 2077545428, "Session ID", text_12);
    if (!online_menu_toggle_b)
        text_6 = "-";
    add_online_menu_row(4, 0, 14, 320359723, "Password", text_6);
    if (login_state == 4) {
        if (last_online_menu_command == 4 && (LOW32(ymmword_36C1300.m256_f32[4]) == 1 || is_online_connected == 1)) {
            if ((uint8)(LOW8(ymmword_36C1300.m256_f32[5]) - 3) >= 6u) {
                if ((BYTE2(ymmword_36C1300.m256_f32[1]) & 0x20) != 0) {
                    text_13 = "Connection lost, coming back...";
                } else {
                    text_14 = "Typing...";
                    text_13 = "Contacting the server...";
                    if (!online_keyboard_purpose)
                        text_14 = "Not connected";
                    if (is_online_connected != 1)
                        text_13 = text_14;
                }
            } else {
                text_13 = online_client_pointer_a36fb0[(uint8)(LOW8(ymmword_36C1300.m256_f32[5]) - 3)];
            }
        } else {
            text_13 = 0;
        }
    } else {
        text_13 = "Log in first";
    }
    add_online_menu_row(4, 0, 3, 3384586826LL, "Join", text_13);
    value_13 = BYTE2(ymmword_36C1300.m256_f32[5]);
    if (BYTE2(ymmword_36C1300.m256_f32[5]) | ((char *)&online_status_text)[0]) {
        if (((char *)&online_status_text)[0]) {
            current_online_status_text_4 = online_status_text;
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 11 && BYTE2(ymmword_36C1320.m256_f32[5]) == 3) {
            current_online_status_text_4 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 3 && last_online_menu_command == 7) {
            current_online_status_text_4 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_36C1300.m256_f32[5]) - 1) >= 0x17u)
                value_13 = 0;
            current_online_status_text_4 = (&online_client_pointer_a36ec0)[value_13];
        }
        add_online_menu_row(4, 5, 0, 2334953135LL, "Message", current_online_status_text_4);
        if (((char *)&online_status_text)[0] && BYTE4(player_list_rows[0]))
            BYTE2(player_list_rows[12 * (uint32)BYTE4(player_list_rows[0]) + 2685]) = online_status_revision;
    }
    if ((uint32)online_session_status) {
        add_online_menu_row(6, 5, 0, 2334953135LL, "Leave this session?", 0);
        text_15 = "Yes, leave";
        value_14 = 0;
        value_15 = 4;
        value_16 = 839449466;
    } else {
        text_15 = "Not in a session";
        value_14 = 5;
        value_15 = 0;
        value_16 = 2334953135LL;
    }
    add_online_menu_row(6, value_14, value_15, value_16, text_15, 0);
    current_online_session_status = online_session_status;
    LOW8(value_180) = (uint32)online_session_status == 2;
    *(uint128 *)&buffer_1[9] = *(int128 *)((char *)&online_client_block_b061a0 + 9);
    *(uint128 *)buffer_1 = online_client_block_b061a0;
    value_17 = LOW8(ymmword_36C1320.m256_f32[5]) == 1;
    add_online_menu_row(5, 6, 0, 0, "Connection", 0);
    if ((uint8)(LOW8(ymmword_36C1300.m256_f32[5]) - 3) >= 6u) {
        if ((BYTE2(ymmword_36C1300.m256_f32[1]) & 0x20) != 0) {
            text_16 = "Connection lost, coming back...";
        } else {
            text_17 = "Typing...";
            text_16 = "Contacting the server...";
            if (!online_keyboard_purpose)
                text_17 = "Not connected";
            if (is_online_connected != 1)
                text_16 = text_17;
        }
    } else {
        text_16 = online_client_pointer_a36fb0[(uint8)(LOW8(ymmword_36C1300.m256_f32[5]) - 3)];
    }
    add_online_menu_row(5, 5, 0, 1097807148, "Status", text_16);
    value_18 = BYTE2(ymmword_36C1300.m256_f32[5]);
    if (BYTE2(ymmword_36C1300.m256_f32[5]) | ((char *)&online_status_text)[0]) {
        if (((char *)&online_status_text)[0]) {
            current_online_status_text_5 = online_status_text;
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 11 && BYTE2(ymmword_36C1320.m256_f32[5]) == 3) {
            current_online_status_text_5 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 3 && last_online_menu_command == 7) {
            current_online_status_text_5 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_36C1300.m256_f32[5]) - 1) >= 0x17u)
                value_18 = 0;
            current_online_status_text_5 = (&online_client_pointer_a36ec0)[value_18];
        }
        add_online_menu_row(5, 5, 0, 2334953135LL, "Message", current_online_status_text_5);
        if (((char *)&online_status_text)[0] && BYTE5(player_list_rows[0]))
            BYTE2(player_list_rows[12 * (uint32)BYTE5(player_list_rows[0]) + 3357]) = online_status_revision;
    }
    value_19 = 0;
    add_online_menu_row(5, 6, 0, 0, "Session", 0);
    LOW32(value_179) = current_online_session_status;
    if (current_online_session_status == 2) {
        LOW8(value_180) = value_17 & value_180;
        current_session_member_count = session_member_count;
        if (session_member_count > 0) {
            text_1 = (char *)&online_client_data_42f5188;
            value_20 = 0;
            value_19 = 0;
            do {
                if (*((uint16 *)text_1 - 4)) {
                    value_21 = *(text_1 - 4);
                    ++value_19;
                    if ((value_21 & 2) != 0) {
                        text_18 = text_1;
                        if ((value_21 & 1) != 0) {
                            text_18 = "Player";
                            if ((uint8)login_file_record)
                                text_18 = (char *)&login_file_record;
                            if (login_state != 4)
                                text_18 = "Player";
                        }
                        snprintf(buffer_1, 0x19u, "%.24s", text_18);
                        current_session_member_count = session_member_count;
                    }
                }
                ++value_20;
                text_1 += 32;
            } while (value_20 < current_session_member_count);
        }
        value_22 = value_180;
        value_23 = 320359723;
        text_19 = "Private";
        if ((uint8)value_180) {
            text_19 = "Public";
            value_23 = 1097807148;
        }
        add_online_menu_row(5, 5, 0, value_23, "Kind", text_19);
        if (!(value_22 | ((uint8)confirmed_player_name == 0)) && HIGH16(ymmword_36C1300.m256_f32[7]) == LOW16(ymmword_36C1300.m256_f32[7]))
            add_online_menu_row(5, 5, 0, 2475073858LL, "Session name", &confirmed_player_name);
        current_online_session_status = value_179;
        if (!((LOW32(ymmword_36C1300.m256_f32[6]) == 0) | value_22)) {
            snprintf(s, 0x2Cu, "%u", LOW32(ymmword_36C1300.m256_f32[6]));
            add_online_menu_row(5, 5, 0, 320359723, "Session ID (share it)", s);
        }
        value_24 = 8;
        if (BYTE1(ymmword_36C1320.m256_f32[5]))
            value_24 = BYTE1(ymmword_36C1320.m256_f32[5]);
        snprintf(s, 0x2Cu, "%d / %u", value_19, value_24);
        add_online_menu_row(5, 5, 0, 3715918249LL, "Players", s);
        add_online_menu_row(5, 5, 0, 399400416, "Host", buffer_1);
        text_20 = "Player";
        if (HIGH16(ymmword_36C1300.m256_f32[7]) == LOW16(ymmword_36C1300.m256_f32[7]))
            text_20 = "Host";
        add_online_menu_row(5, 5, 0, 3234893237LL, "Your role", text_20);
        add_online_menu_row(5, 1, 10, 3715918249LL, "Players Menu", 0);
        add_online_menu_row(5, 1, 9, 399400416, "PvP Menu", 0);
        add_online_menu_row(5, 1, 12, 2475073858LL, "World Menu", 0);
        add_online_menu_row(5, 1, 13, 2077545428, "Diagnostics Menu", 0);
        LOW8(value_180) = value_19 == 0;
    } else {
        add_online_menu_row(5, 5, 0, 2334953135LL, "Not in a session", 0);
        LOW8(value_180) = 1;
    }
    add_online_menu_row(5, 6, 0, 0, "Options", 0);
    text_21 = "On hotkey";
    text_22 = "Always";
    if (data_356629c != 1)
        text_21 = "Off";
    if (data_356629c)
        text_22 = text_21;
    add_online_menu_row(5, 0, 17, 3715918249LL, "Player list", text_22);
    text_23 = "On";
    if (!is_voice_chat_enabled)
        text_23 = "Off";
    add_online_menu_row(5, 0, 21, 2475073858LL, "Shared traffic and people", text_23);
    text_24 = "On";
    if (!is_voice_option_enabled)
        text_24 = "Off";
    add_online_menu_row(5, 0, 26, 399400416, "Trailer each time", text_24);
    add_online_menu_row(5, 6, 0, 0, "Players", 0);
    current_session_member_count_2 = session_member_count;
    if (current_online_session_status != 2 || session_member_count <= 0)
        goto LABEL_243;
    value_25 = 0;
    while (2) {
        if (!*((uint16 *)&session_member_slots + 16 * value_25))
            goto LABEL_210;
        text_27 = (char *)&session_member_slots + 32 * value_25;
        if ((text_27[4] & 1) == 0) {
            value_27 = *((uint16 *)text_27 + 1);
            if (value_27 == 0xFFFF) {
                value_28 = 0;
                s[0] = 0;
            } else {
                value_28 = snprintf(s, 0x2Cu, "%u ms", value_27);
            }
            goto LABEL_229;
        }
        text_28 = "you";
        if (notice_display_mode != 1)
            goto LABEL_228;
        value_29 = notice_record[0];
        text_28 = "you";
        if ((uint32)(notice_record[0] - 0x20000) < 0xFFFE0001)
            goto LABEL_228;
        value_30 = 0;
        while (2) {
            value_31 = (value_29 + value_30) >> 1;
            value_32 = 2 * value_31;
            value_33 = notice_record[value_32 + 2];
            if (value_33 <= 0x50B8D09B) {
                value_31 = value_29;
                value_30 = ((value_29 + value_30) >> 1) + 1;
                goto LABEL_219;
            }
            if (value_33 != 1354289308) {
            LABEL_219:
                value_29 = value_31;
                if (value_30 >= value_31) {
                    text_28 = "you";
                    goto LABEL_228;
                }
                continue;
            }
            break;
        }
        value_34 = (uint32)notice_record[value_32 + 3];
        text_28 = "you";
        if (value_34 <= 0xFFFFE) {
            text_28 = (char *)notice_record + value_34;
            if (!*((uint8 *)notice_record + value_34))
                text_28 = "you";
        }
    LABEL_228:
        value_28 = snprintf(s, 0x2Cu, "%s", text_28);
    LABEL_229:
        value_26 = 3715918249LL;
        if ((text_27[4] & 2) != 0) {
            text_29 = ", ";
            text_25 = "host";
            if (!value_28)
                text_29 = &byte_a816a4;
            if (notice_display_mode == 1) {
                value_35 = notice_record[0];
                text_25 = "host";
                if ((uint32)(notice_record[0] - 0x20000) >= 0xFFFE0001) {
                    value_36 = 0;
                    while (1) {
                        value_37 = (value_35 + value_36) >> 1;
                        value_38 = 2 * value_37;
                        value_39 = notice_record[value_38 + 2];
                        if (value_39 <= 0xAFFEA56E) {
                            value_37 = value_35;
                            value_36 = ((value_35 + value_36) >> 1) + 1;
                        } else if (value_39 == -1342266001) {
                            value_40 = (uint32)notice_record[value_38 + 3];
                            text_25 = "host";
                            if (value_40 <= 0xFFFFE) {
                                text_25 = (char *)notice_record + value_40;
                                if (!*((uint8 *)notice_record + value_40))
                                    text_25 = "host";
                            }
                            break;
                        }
                        value_35 = value_37;
                        if (value_36 >= value_37) {
                            text_25 = "host";
                            break;
                        }
                    }
                }
            }
            snprintf(&s[value_28], 44LL - value_28, "%s%s", text_29, text_25);
            value_26 = 399400416;
            if ((text_27[4] & 2) == 0)
                value_26 = 3715918249LL;
        }
        wide_1 = AT(uint128, text_27, 8);
        text_26 = (char *)&wide_19;
        value_177 = *((uint64 *)text_27 + 3);
        wide_19 = wide_1;
        LOW8(value_178) = 0;
        if (!(uint8)wide_1)
            text_26 = "?";
        add_online_menu_row(5, 5, 0, value_26, text_26, s);
        current_session_member_count_2 = session_member_count;
    LABEL_210:
        if (++value_25 < current_session_member_count_2)
            continue;
        break;
    }
LABEL_243:
    if ((uint8)value_180) {
        text_30 = "Not in a session";
        if ((uint32)value_179 == 2)
            text_30 = "Waiting for players";
        add_online_menu_row(5, 5, 0, 3715918249LL, text_30, 0);
    }
    add_online_menu_row(5, 6, 0, 0, "Privacy", 0);
    add_online_menu_row(5, 5, 0, 2077545428, "Your IP address", "hidden from other players");
    current_login_state = login_state;
    add_online_menu_row(7, 6, 0, 0, "Discord", 0);
    value_41 = BYTE2(ymmword_36C1300.m256_f32[5]);
    if (BYTE2(ymmword_36C1300.m256_f32[5]) | ((char *)&online_status_text)[0]) {
        if (((char *)&online_status_text)[0]) {
            current_online_status_text_6 = online_status_text;
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 11 && BYTE2(ymmword_36C1320.m256_f32[5]) == 3) {
            current_online_status_text_6 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 3 && last_online_menu_command == 7) {
            current_online_status_text_6 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_36C1300.m256_f32[5]) - 1) >= 0x17u)
                value_41 = 0;
            current_online_status_text_6 = (&online_client_pointer_a36ec0)[value_41];
        }
        add_online_menu_row(7, 5, 0, 2334953135LL, "Message", current_online_status_text_6);
        if (((char *)&online_status_text)[0] && HIGH8(player_list_rows[0]))
            BYTE2(player_list_rows[12 * (uint32)HIGH8(player_list_rows[0]) + 4701]) = online_status_revision;
    }
    value_42 = current_login_state & 0xFFFFFFFE;
    if (login_state == 3) {
        add_online_menu_row(7, 0, 9, 3234893237LL, "Log in with Discord", "Continue on your phone");
        if (value_42 == 2)
            goto LABEL_278;
    } else {
        if (login_state == 4) {
            add_online_menu_row(7, 5, 0, 3234893237LL, "Nickname", &login_file_record);
            if (account_display_name) {
                snprintf(buffer_1, 0x2Cu, "@%s", &account_display_name);
                add_online_menu_row(7, 5, 0, 3234893237LL, "Username", buffer_1);
            }
            if ((uint64)account_discord_id) {
                value_43 = snprintf(buffer_1, 0x2Cu, "%llu", account_discord_id);
                if (value_43 >= 7)
                    memset(&buffer_1[3], 42, (uint32)(value_43 - 6));
                add_online_menu_row(7, 5, 0, 320359723, "Discord ID", buffer_1);
                add_online_menu_row(7, 5, 0, 2077545428, "Discord ID visible to", "you and moderation");
            }
            if (*((uint64 *)&account_discord_id + 1)) {
                *(uint64 *)&wide_19 = *((uint64 *)&account_discord_id + 1);
                localtime_s(&wide_19, s);
                strftime(buffer_1, 0x2Cu, "%Y-%m-%d", s);
                text_31 = "Unknown";
                if (*((uint64 *)&account_discord_id + 1))
                    text_31 = buffer_1;
            } else {
                text_31 = "Unknown";
            }
            add_online_menu_row(7, 5, 0, 4239529510LL, "Logged in until", text_31);
            text_36 = "Log out";
            value_48 = 0;
            value_49 = 10;
            value_50 = 839449466;
            text_37 = 0;
            goto LABEL_288;
        }
        if (value_42 == 2) {
            add_online_menu_row(7, 0, 9, 3234893237LL, "Log in with Discord", "Scan with your phone");
        LABEL_278:
            value_44 = strnlen(login_link_code, 0xBu);
            text_32 = "-";
            text_33 = &login_link_code[5];
            if (value_44 < 6) {
                text_32 = &byte_a816a4;
                text_33 = (char *)&byte_a816a4;
            }
            snprintf(buffer_1, 0x10u, "%.5s%s%.6s", login_link_code, text_32, text_33, wide_19, value_177, value_178);
            text_34 = "Code";
            value_45 = 5;
            value_46 = 0;
            value_47 = 320359723;
            text_35 = buffer_1;
            online_menu_subtitle = *(uint128 *)buffer_1;
            HIGH8(online_menu_subtitle) = 0;
        } else {
            text_35 = 0;
            value_46 = 9;
            value_47 = 3234893237LL;
            if (login_state == 1)
                text_35 = "Please wait...";
            text_34 = "Log in with Discord";
            value_45 = 0;
        }
        add_online_menu_row(7, value_45, value_46, value_47, text_34, text_35);
    }
    text_36 = "Nickname";
    text_37 = "Player";
    value_48 = 5;
    value_49 = 0;
    value_50 = 3234893237LL;
LABEL_288:
    add_online_menu_row(7, value_48, value_49, value_50, text_36, text_37);
    add_online_menu_row(7, 6, 0, 0, "Privacy", 0);
    add_online_menu_row(7, 5, 0, 2077545428, "Your Discord name and ID", "shared for moderation");
    add_online_menu_row(7, 5, 0, 2077545428, "Chat messages", "logged for moderation");
    add_online_menu_row(7, 5, 0, 2077545428, "Discord login needed for", "all sessions");
    add_online_menu_row(8, 5, 0, 4239529510LL, "Hotkey", "Square on Send message");
    value_51 = BYTE2(ymmword_36C1300.m256_f32[5]);
    if (BYTE2(ymmword_36C1300.m256_f32[5]) | ((char *)&online_status_text)[0]) {
        if (((char *)&online_status_text)[0]) {
            current_online_status_text_7 = online_status_text;
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 11 && BYTE2(ymmword_36C1320.m256_f32[5]) == 3) {
            current_online_status_text_7 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 3 && last_online_menu_command == 7) {
            current_online_status_text_7 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_36C1300.m256_f32[5]) - 1) >= 0x17u)
                value_51 = 0;
            current_online_status_text_7 = (&online_client_pointer_a36ec0)[value_51];
        }
        add_online_menu_row(8, 5, 0, 2334953135LL, "Message", current_online_status_text_7);
        if (((char *)&online_status_text)[0] && online_client_byte_441776c)
            BYTE2(player_list_rows[12 * (uint32)(uint8)online_client_byte_441776c + 5373]) = online_status_revision;
    }
    add_online_menu_row(8, 6, 0, 0, "Messages", 0);
    current_chat_message_count = chat_message_count;
    if (chat_message_count) {
        value_52 = -1;
        value_53 = 0;
        do {
            value_54 = 185LL * (value_52 + current_chat_message_count - 10 * ((current_chat_message_count + value_52) / 0xAu));
            text_38 = (char *)&server_member_list + value_54 + 236;
            LOW32(value_55) = strlen(text_38);
            if ((int)value_55 >= 34) {
                LOW32(value_55) = 33;
                if (*((char *)&server_member_list + value_54 + 269) <= -65) {
                    LOW32(value_55) = 32;
                    if (*((char *)&server_member_list + value_54 + 268) <= -65) {
                        LOW32(value_55) = 31;
                        if (*((char *)&server_member_list + value_54 + 267) <= -65) {
                            LOW32(value_55) = 30;
                            if (*((char *)&server_member_list + value_54 + 266) <= -65) {
                                LOW32(value_55) = 29;
                                if (*((char *)&server_member_list + value_54 + 265) <= -65) {
                                    LOW32(value_55) = 28;
                                    if (*((char *)&server_member_list + value_54 + 264) <= -65) {
                                        LOW32(value_55) = 27;
                                        if (*((char *)&server_member_list + value_54 + 263) <= -65) {
                                            LOW32(value_55) = 26;
                                            if (*((char *)&server_member_list + value_54 + 262) <= -65) {
                                                LOW32(value_55) = 25;
                                                if (*((char *)&server_member_list + value_54 + 261) <= -65) {
                                                    LOW32(value_55) = 24;
                                                    if (*((char *)&server_member_list + value_54 + 260) <= -65) {
                                                        LOW32(value_55) = 23;
                                                        if (*((char *)&server_member_list + value_54 + 259) <= -65) {
                                                            LOW32(value_55) = 22;
                                                            if (*((char *)&server_member_list + value_54 + 258) <= -65) {
                                                                LOW32(value_55) = 21;
                                                                if (*((char *)&server_member_list + value_54 + 257) <= -65) {
                                                                    LOW32(value_55) = 20;
                                                                    if (*((char *)&server_member_list + value_54 + 256) <= -65) {
                                                                        LOW32(value_55) = 19;
                                                                        if (*((char *)&server_member_list + value_54 + 255) <= -65) {
                                                                            LOW32(value_55) = 18;
                                                                            if (*((char *)&server_member_list + value_54 + 254) <= -65) {
                                                                                LOW32(value_55) = 17;
                                                                                if (*((char *)&server_member_list + value_54 + 253) <=
                                                                                    -65) {
                                                                                    LOW32(value_55) = 16;
                                                                                    if (*((char *)&server_member_list + value_54 + 252) <=
                                                                                        -65) {
                                                                                        LOW32(value_55) = 15;
                                                                                        if (*((char *)&server_member_list + value_54 +
                                                                                              251) <= -65) {
                                                                                            LOW32(value_55) = 14;
                                                                                            if (*((char *)&server_member_list + value_54 +
                                                                                                  250) <= -65) {
                                                                                                LOW32(value_55) = 13;
                                                                                                if (*((char *)&server_member_list +
                                                                                                      value_54 + 249) <= -65) {
                                                                                                    LOW32(value_55) = 12;
                                                                                                    if (*((char *)&server_member_list +
                                                                                                          value_54 + 248) <= -65) {
                                                                                                        LOW32(value_55) = 11;
                                                                                                        if (*((char *)&server_member_list +
                                                                                                              value_54 + 247) <= -65) {
                                                                                                            LOW32(value_55) = 10;
                                                                                                            if (*((char
                                                                                                                       *)&server_member_list +
                                                                                                                  value_54 + 246) <= -65) {
                                                                                                                LOW32(value_55) = 9;
                                                                                                                if (*((char
                                                                                                                           *)&server_member_list +
                                                                                                                      value_54 + 245) <=
                                                                                                                    -65) {
                                                                                                                    LOW32(value_55) = 8;
                                                                                                                    if (*((char
                                                                                                                               *)&server_member_list +
                                                                                                                          value_54 + 244) <=
                                                                                                                        -65) {
                                                                                                                        LOW32(value_55) = 7;
                                                                                                                        if (*((char
                                                                                                                                   *)&server_member_list +
                                                                                                                              value_54 +
                                                                                                                              243) <= -65) {
                                                                                                                            LOW32(
                                                                                                                                value_55) =
                                                                                                                                6;
                                                                                                                            if (*((char
                                                                                                                                       *)&server_member_list +
                                                                                                                                  value_54 +
                                                                                                                                  242) <=
                                                                                                                                -65) {
                                                                                                                                LOW32(
                                                                                                                                    value_55) =
                                                                                                                                    5;
                                                                                                                                if (*((char
                                                                                                                                           *)&server_member_list +
                                                                                                                                      value_54 +
                                                                                                                                      241) <=
                                                                                                                                    -65) {
                                                                                                                                    LOW32(
                                                                                                                                        value_55) =
                                                                                                                                        4;
                                                                                                                                    if (*((char
                                                                                                                                               *)&server_member_list +
                                                                                                                                          value_54 +
                                                                                                                                          240) <=
                                                                                                                                        -65) {
                                                                                                                                        LOW32(
                                                                                                                                            value_55) =
                                                                                                                                            3;
                                                                                                                                        if (*((char
                                                                                                                                                   *)&server_member_list +
                                                                                                                                              value_54 +
                                                                                                                                              239) <=
                                                                                                                                            -65) {
                                                                                                                                            LOW32(
                                                                                                                                                value_55) =
                                                                                                                                                2;
                                                                                                                                            if (*((char
                                                                                                                                                       *)&server_member_list +
                                                                                                                                                  value_54 +
                                                                                                                                                  238) <=
                                                                                                                                                -65)
                                                                                                                                                value_55 =
                                                                                                                                                    *((uint8
                                                                                                                                                           *)&server_member_list +
                                                                                                                                                      value_54 +
                                                                                                                                                      237) >=
                                                                                                                                                    0xC0;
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
            text_39 = &byte_a816a4;
            if (text_38[(int)value_55])
                text_39 = "...";
            snprintf(s, 0x2Cu, "%.*s%s", value_55, text_38, text_39);
            value_56 = 3049956574LL;
            value_57 = 185LL * (value_52 + chat_message_count - 10 * ((chat_message_count + value_52) / 0xAu));
            if (*((uint8 *)&server_member_list + value_57 + 396))
                value_56 = 2334953135LL;
            add_online_menu_row(8, 5, 0, value_56, (char *)&server_member_list + value_57 + 212, s);
            if (value_53 > 8)
                break;
            current_chat_message_count = chat_message_count;
            ++value_53;
            --value_52;
        } while (value_53 < chat_message_count);
    } else {
        text_40 = "Not in a session";
        if ((uint32)online_session_status == 2)
            text_40 = "No messages yet";
        add_online_menu_row(8, 5, 0, 3049956574LL, text_40, 0);
    }
    pointer_1 = 0;
    if (!(uint8)realtime_session_state)
        goto LABEL_361;
    value_58 = 0;
    while (LOW8(clock_sample_table[value_58 + 46497]) != (uint8)realtime_session_state) {
        value_58 += 5;
        if (value_58 == 320)
            goto LABEL_361;
    }
    pointer_1 = &clock_sample_table[value_58 + 46497];
    if (!BYTE3(clock_sample_table[value_58 + 46497])) {
    LABEL_361:
        if ((uint32)online_session_status == 2 && LOW32(clock_sample_table[0])) {
            current_realtime_room_flags = realtime_room_flags;
            value_60 = 0;
            add_online_menu_row(9, 0, 22, 320359723, "Passive mode", "Off");
            value_59 = current_realtime_room_flags & 3;
            goto LABEL_364;
        }
    LABEL_370:
        add_online_menu_row(9, 5, 0, 2334953135LL, "Not in a session", 0);
        goto LABEL_468;
    }
    if ((uint32)online_session_status != 2 || !LOW32(clock_sample_table[0]))
        goto LABEL_370;
    text_41 = "On";
    value_59 = (BYTE1(clock_sample_table[value_58 + 46497]) >> 4) & 3;
    if ((clock_sample_table[value_58 + 46497] & 0x200) == 0)
        text_41 = "Off";
    add_online_menu_row(9, 0, 22, 320359723, "Passive mode", text_41);
    value_60 = 1;
    if (value_59 == 3) {
        snprintf(s, 0x2Cu, "%u", *((uint8 *)0x5AD0ALL + (uint64)&clock_sample_table[value_58]));
        add_online_menu_row(9, 0, 23, 3715918249LL, "Team", s);
        add_online_menu_row(9, 5, 0, 399400416, "Server rule", "teams");
        value_61 = 1;
        goto LABEL_365;
    }
LABEL_364:
    value_61 = 0;
    add_online_menu_row(9, 5, 0, 3715918249LL, "Team", "No teams here");
    add_online_menu_row(9, 5, 0, 399400416, "Server rule", (char *)online_client_data_b061bc + online_client_data_b061bc[value_59]);
    if (!value_60) {
        text_43 = "Not available yet";
        goto LABEL_385;
    }
LABEL_365:
    value_62 = *((uint8 *)pointer_1 + 1);
    if ((value_62 & 8) != 0) {
        text_42 = "leaving passive";
    } else if ((value_62 & 2) != 0) {
        text_42 = "passive";
    } else {
        text_42 = "PvP on";
        if ((value_62 & 1) == 0)
            text_42 = "PvP off";
    }
    value_63 = *text_42;
    if (*text_42) {
        pointer_2 = (uint8 *)(text_42 + 1);
        value_64 = -2128831035;
        do {
            value_64 = 16777619 * (value_64 ^ value_63);
            value_63 = *pointer_2++;
        } while (value_63);
        if (notice_display_mode != 1)
            goto LABEL_381;
    } else {
        value_64 = -2128831035;
        if (notice_display_mode != 1)
            goto LABEL_381;
    }
    value_65 = notice_record[0];
    if ((uint32)(notice_record[0] - 0x20000) < 0xFFFE0001)
        goto LABEL_381;
    value_68 = 0;
    while (2) {
        value_69 = (value_65 + value_68) >> 1;
        value_70 = 2 * value_69;
        if (notice_record[value_70 + 2] < value_64) {
            value_69 = value_65;
            value_68 = ((value_65 + value_68) >> 1) + 1;
            goto LABEL_393;
        }
        if (notice_record[value_70 + 2] > value_64) {
        LABEL_393:
            value_65 = value_69;
            if (value_68 >= value_69)
                goto LABEL_381;
            continue;
        }
        break;
    }
    value_71 = (uint32)notice_record[value_70 + 3];
    if (value_71 <= 0xFFFFE && *((uint8 *)notice_record + value_71))
        text_42 = (char *)notice_record + value_71;
LABEL_381:
    text_43 = s;
    text_44 = ", locked";
    if ((value_62 & 4) == 0)
        text_44 = &byte_a816a4;
    snprintf(s, 0x2Cu, "%s%s", text_42, text_44);
    if (value_61) {
        value_66 = strlen(s);
        snprintf(&s[value_66], 44 - value_66, ", team %u", *((uint8 *)pointer_1 + 2));
    }
LABEL_385:
    add_online_menu_row(9, 5, 0, 3234893237LL, "My PvP state", text_43);
    add_online_menu_row(9, 0, 24, 1097807148, "Ask the server", 0);
    value_67 = BYTE2(ymmword_36C1300.m256_f32[5]);
    if (BYTE2(ymmword_36C1300.m256_f32[5]) | ((char *)&online_status_text)[0]) {
        if (((char *)&online_status_text)[0]) {
            current_online_status_text_8 = online_status_text;
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 11 && BYTE2(ymmword_36C1320.m256_f32[5]) == 3) {
            current_online_status_text_8 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 3 && last_online_menu_command == 7) {
            current_online_status_text_8 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_36C1300.m256_f32[5]) - 1) >= 0x17u)
                value_67 = 0;
            current_online_status_text_8 = (&online_client_pointer_a36ec0)[value_67];
        }
        add_online_menu_row(9, 5, 0, 2334953135LL, "Message", current_online_status_text_8);
        if (((char *)&online_status_text)[0] && has_player_list_header)
            BYTE2(player_list_rows[12 * (uint32)(uint8)has_player_list_header + 6045]) = online_status_revision;
    }
    add_online_menu_row(9, 6, 0, 0, "Players", 0);
    current_realtime_session_state = realtime_session_state;
    value_72 = 0;
    while (2) {
        value_73 = clock_sample_table[5 * value_72 + 46497];
        if (!value_73 || value_73 == current_realtime_session_state)
            goto LABEL_414;
        snprintf(buffer_1, 0x2Cu, "%s", (char *)&clock_sample_table[5 * value_72 + 46499]);
        if (!BYTE3(clock_sample_table[5 * value_72 + 46497])) {
            strcpy(s, "?");
            goto LABEL_413;
        }
        value_74 = BYTE1(clock_sample_table[5 * value_72 + 46497]);
        if ((~value_74 & 0x30) != 0) {
            text_46 = "leaving passive";
            if ((value_74 & 8) == 0) {
                text_46 = "passive";
                if ((value_74 & 2) == 0) {
                    text_46 = "PvP on";
                    if ((value_74 & 1) == 0)
                        text_46 = "PvP off";
                }
            }
            value_77 = *text_46;
            if (*text_46) {
                pointer_4 = (uint8 *)(text_46 + 1);
                value_78 = -2128831035;
                do {
                    value_78 = 16777619 * (value_78 ^ value_77);
                    value_77 = *pointer_4++;
                } while (value_77);
                if (notice_display_mode != 1)
                    goto LABEL_442;
            } else {
                value_78 = -2128831035;
                if (notice_display_mode != 1)
                    goto LABEL_442;
            }
            value_80 = notice_record[0];
            if ((uint32)(notice_record[0] - 0x20000) >= 0xFFFE0001) {
                value_85 = 0;
                do {
                    value_86 = (value_80 + value_85) >> 1;
                    value_87 = 2 * value_86;
                    if (notice_record[value_87 + 2] < value_78) {
                        value_86 = value_80;
                        value_85 = ((value_80 + value_85) >> 1) + 1;
                    } else if (notice_record[value_87 + 2] <= value_78) {
                        value_88 = (uint32)notice_record[value_87 + 3];
                        if (value_88 <= 0xFFFFE && *((uint8 *)notice_record + value_88))
                            text_46 = (char *)notice_record + value_88;
                        break;
                    }
                    value_80 = value_86;
                } while (value_85 < value_86);
            }
        LABEL_442:
            snprintf(s, 0x2Cu, "%s", text_46);
            goto LABEL_413;
        }
        text_45 = "leaving passive";
        if ((value_74 & 8) == 0) {
            text_45 = "passive";
            if ((value_74 & 2) == 0) {
                text_45 = "PvP on";
                if ((value_74 & 1) == 0)
                    text_45 = "PvP off";
            }
        }
        value_75 = *text_45;
        if (*text_45) {
            pointer_3 = (uint8 *)(text_45 + 1);
            value_76 = -2128831035;
            do {
                value_76 = 16777619 * (value_76 ^ value_75);
                value_75 = *pointer_3++;
            } while (value_75);
            if (notice_display_mode != 1)
                goto LABEL_439;
        } else {
            value_76 = -2128831035;
            if (notice_display_mode != 1)
                goto LABEL_439;
        }
        value_79 = notice_record[0];
        if ((uint32)(notice_record[0] - 0x20000) < 0xFFFE0001)
            goto LABEL_439;
        value_81 = 0;
        while (2) {
            value_82 = (value_79 + value_81) >> 1;
            value_83 = 2 * value_82;
            if (notice_record[value_83 + 2] < value_76) {
                value_82 = value_79;
                value_81 = ((value_79 + value_81) >> 1) + 1;
                goto LABEL_445;
            }
            if (notice_record[value_83 + 2] > value_76) {
            LABEL_445:
                value_79 = value_82;
                if (value_81 >= value_82)
                    goto LABEL_439;
                continue;
            }
            break;
        }
        value_84 = (uint32)notice_record[value_83 + 3];
        if (value_84 <= 0xFFFFE && *((uint8 *)notice_record + value_84))
            text_45 = (char *)notice_record + value_84;
    LABEL_439:
        snprintf(s, 0x2Cu, "%s, team %u", text_45, BYTE2(clock_sample_table[5 * value_72 + 46497]));
    LABEL_413:
        add_online_menu_row(9, 5, 0, 3715918249LL, buffer_1, s);
        current_realtime_session_state = realtime_session_state;
    LABEL_414:
        if (++value_72 != 64)
            continue;
        break;
    }
    add_online_menu_row(9, 6, 0, 0, "Server replies", 0);
    current_realtime_event_stage = 3;
    if (realtime_event_stage >= 4)
        current_realtime_event_stage = realtime_event_stage;
    if ((int)(current_realtime_event_stage - 3) < realtime_event_stage) {
        value_89 = current_realtime_event_stage - 3LL;
        text_47 = (char *)0x924E7LL + (uint64)clock_sample_table + 201 * current_realtime_event_stage;
        do {
            value_90 = strlen(text_47);
            text_48 = &byte_a816a4;
            if (value_90 >= 0x1E)
                text_48 = "...";
            snprintf(buffer_1, 0x2Cu, "%.29s%s", text_47, text_48);
            add_online_menu_row(9, 5, 0, 3049956574LL, buffer_1, 0);
            ++value_89;
            text_47 += 201;
        } while (value_89 < realtime_event_stage);
    }
LABEL_468:
    text_49 = "Off";
    if ((uint32)online_session_status != 2 || !LOW32(clock_sample_table[0]))
        goto LABEL_505;
    current_realtime_session_state_2 = realtime_session_state;
    value_91 = 0;
    value_92 = 0;
    current_realtime_session_state_3 = (uint8)realtime_session_state;
    do {
        value_94 = clock_sample_table[5 * value_92 + 46497];
        if (value_94) {
            current_realtime_session_state_4 = value_94;
            if (value_94 >= (uint8)current_realtime_session_state_3)
                current_realtime_session_state_4 = (uint8)current_realtime_session_state_3;
            current_realtime_session_state_3 = current_realtime_session_state_4;
            if (value_94 != current_realtime_session_state_2) {
                if ((uint32)value_91) {
                    value_95 = (int)value_91;
                    while (1) {
                        value_96 = (uint8)buffer_1[value_95 + 47];
                        if (LOW8(clock_sample_table[5 * value_96 + 46497]) <= value_94)
                            break;
                        s[value_95--] = value_96;
                        if (!value_95) {
                            LOW32(value_95) = 0;
                            break;
                        }
                    }
                    value_93 = (int)value_95;
                } else {
                    value_93 = 0;
                }
                value_91 = (uint32)(value_91 + 1);
                s[value_93] = value_92;
            }
        }
        ++value_92;
    } while (value_92 != 64);
    value_180 = value_91;
    if ((int)value_91 > 0) {
        value_97 = 0;
        value_179 = (uint32)value_180;
        do {
            value_98 = (uint8)s[value_97];
            text_50 = "host";
            current_realtime_session_state_5 = current_realtime_session_state_3;
            value_99 = -579049047;
            value_100 = clock_sample_table[5 * value_98 + 46497];
            if (value_100 == (uint8)current_realtime_session_state_3) {
                value_99 = 399400416;
            } else {
                format_player_distance((void *)value_100, buffer_1);
                text_50 = buffer_1;
            }
            add_online_menu_row(10, 1, 11, value_99, &clock_sample_table[5 * value_98 + 46499], text_50);
            if (online_client_byte_441776e)
                BYTE3(player_list_rows[12 * (uint32)(uint8)online_client_byte_441776e + 6717]) = value_98 + 1;
            ++value_97;
            current_realtime_session_state_3 = current_realtime_session_state_5;
        } while (value_179 != value_97);
    }
    current_notice_setting_byte = (uint8)notice_setting_byte;
    value_101 = (uint8)notice_setting_byte - 1;
    if (value_101 >= 0x40 || (uint32)value_180 == 0) {
        text_49 = "Off";
        if ((uint32)value_180) {
        LABEL_504:
            text_52 = "They left";
            value_107 = 11;
            value_108 = 5;
            value_109 = 0;
            value_110 = 3715918249LL;
            goto LABEL_506;
        }
    LABEL_505:
        add_online_menu_row(11, 5, 0, 3715918249LL, "No other players here yet", 0);
        value_107 = 10;
        value_108 = 5;
        value_109 = 0;
        value_110 = 3715918249LL;
        text_52 = "No other players here yet";
        goto LABEL_506;
    }
    text_49 = "Off";
    value_102 = 5LL * value_101;
    value_103 = clock_sample_table[5 * value_101 + 46497];
    if (!value_103 || value_103 == (uint8)realtime_session_state)
        goto LABEL_504;
    pointer_5 = &clock_sample_table[value_102 + 46497];
    current_online_page_notice_kind = (uint8)online_page_notice_kind;
    if (online_page_notice_kind) {
        pointer_6 = &online_client_data_41b37e8;
        while (*pointer_6 != value_103) {
            pointer_6 += 168;
            if (!--current_online_page_notice_kind)
                goto LABEL_499;
        }
    } else {
    LABEL_499:
        pointer_6 = 0;
    }
    add_online_menu_row(11, 6, 0, 0, pointer_5 + 2, 0);
    format_player_distance((void *)*(uint8 *)pointer_5, buffer_1);
    add_online_menu_row(11, 0, (uint32)(current_notice_setting_byte + 63), 3384586826LL, "Teleport to them", buffer_1);
    if (pointer_6 && pointer_6[15]) {
        value_104 = (uint32)(current_notice_setting_byte + 127);
        value_105 = 0;
        value_106 = 2475073858LL;
        text_51 = 0;
    } else {
        text_51 = "Not in a car";
        value_105 = 5;
        value_104 = 0;
        value_106 = 320359723;
    }
    add_online_menu_row(11, value_105, value_104, value_106, "Get into their car", text_51);
    text_52 = "Set a waypoint to them";
    value_107 = 11;
    value_108 = 0;
    value_110 = 399400416;
    value_109 = (uint32)(current_notice_setting_byte + 191);
LABEL_506:
    add_online_menu_row(value_107, value_108, value_109, value_110, text_52, 0);
    value_111 = BYTE2(ymmword_36C1300.m256_f32[5]);
    text_53 = "On";
    if (BYTE2(ymmword_36C1300.m256_f32[5]) | ((char *)&online_status_text)[0]) {
        if (((char *)&online_status_text)[0]) {
            current_online_status_text_9 = online_status_text;
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 11 && BYTE2(ymmword_36C1320.m256_f32[5]) == 3) {
            current_online_status_text_9 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 3 && last_online_menu_command == 7) {
            current_online_status_text_9 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_36C1300.m256_f32[5]) - 1) >= 0x17u)
                value_111 = 0;
            current_online_status_text_9 = (&online_client_pointer_a36ec0)[value_111];
        }
        add_online_menu_row(11, 5, 0, 2334953135LL, "Message", current_online_status_text_9);
        if (((char *)&online_status_text)[0] && online_client_byte_441776f)
            BYTE2(player_list_rows[12 * (uint32)(uint8)online_client_byte_441776f + 7389]) = online_status_revision;
    }
    add_online_menu_row(10, 5, 0, 320359723, "Spectate", "Admins only");
    if (!realtime_notification_count) {
        text_55 = "Host only";
        goto LABEL_530;
    }
    text_54 = "host only";
    if (notice_display_mode != 1)
        goto LABEL_526;
    value_112 = notice_record[0];
    if ((uint32)(notice_record[0] - 0x20000) < 0xFFFE0001)
        goto LABEL_526;
    value_128 = 0;
    while (2) {
        value_129 = (value_112 + value_128) >> 1;
        value_130 = 2 * value_129;
        value_131 = notice_record[value_130 + 2];
        if (value_131 <= 0x5472810E) {
            value_129 = value_112;
            value_128 = ((value_112 + value_128) >> 1) + 1;
            goto LABEL_572;
        }
        if (value_131 != 1416790287) {
        LABEL_572:
            value_112 = value_129;
            if (value_128 >= value_129)
                goto LABEL_526;
            continue;
        }
        break;
    }
    value_132 = (uint32)notice_record[value_130 + 3];
    if (value_132 <= 0xFFFFE) {
        text_54 = "host only";
        if (*((uint8 *)notice_record + value_132))
            text_54 = (char *)notice_record + value_132;
    }
LABEL_526:
    snprintf(s, 0x2Cu, "%02u:%02u, %s", (uint16)realtime_session_seconds / 0x3Cu, (uint16)realtime_session_seconds % 0x3Cu, text_54);
    text_55 = "Host only";
    if (realtime_notification_count)
        text_55 = s;
LABEL_530:
    add_online_menu_row(12, 5, 0, 4239529510LL, "Time of day", text_55);
    add_online_menu_row(12, 5, 0, 1097807148, "Weather", "Host only");
    add_online_menu_row(12, 5, 0, 4239529510LL, "Freeze time", "Host only");
    if (!BYTE1(realtime_room_flags))
        text_53 = "Off";
    value_113 = *text_53;
    if (*text_53) {
        pointer_7 = (uint8 *)(text_53 + 1);
        value_114 = -2128831035;
        do {
            value_114 = 16777619 * (value_114 ^ value_113);
            value_113 = *pointer_7++;
        } while (value_113);
    } else {
        value_114 = -2128831035;
    }
    text_56 = "host only";
    if (notice_display_mode == 1) {
        value_115 = notice_record[0];
        if ((uint32)(notice_record[0] - 0x20000) >= 0xFFFE0001) {
            value_118 = 0;
            value_119 = notice_record[0];
            while (1) {
                value_120 = (value_119 + value_118) >> 1;
                value_121 = 2 * value_120;
                if (notice_record[value_121 + 2] < value_114) {
                    value_120 = value_119;
                    value_118 = ((value_119 + value_118) >> 1) + 1;
                } else if (notice_record[value_121 + 2] <= value_114) {
                    value_122 = (uint32)notice_record[value_121 + 3];
                    if (value_122 <= 0xFFFFE && *((uint8 *)notice_record + value_122))
                        text_53 = (char *)notice_record + value_122;
                LABEL_558:
                    value_123 = 0;
                    while (1) {
                        value_124 = (value_115 + value_123) >> 1;
                        value_125 = 2 * value_124;
                        value_126 = notice_record[value_125 + 2];
                        if (value_126 <= 0x5472810E) {
                            value_124 = value_115;
                            value_123 = ((value_115 + value_123) >> 1) + 1;
                        } else if (value_126 == 1416790287) {
                            value_127 = (uint32)notice_record[value_125 + 3];
                            if (value_127 <= 0xFFFFE) {
                                text_56 = "host only";
                                if (*((uint8 *)notice_record + value_127))
                                    text_56 = (char *)notice_record + value_127;
                            }
                            goto LABEL_539;
                        }
                        value_115 = value_124;
                        if (value_123 >= value_124)
                            goto LABEL_539;
                    }
                }
                value_119 = value_120;
                if (value_118 >= value_120)
                    goto LABEL_558;
            }
        }
    }
LABEL_539:
    text_57 = s;
    vector_1.m128i_i64[1] = 0;
    snprintf(s, 0x2Cu, "%s, %s", text_53, text_56);
    text_58 = s;
    if (!LOW32(clock_sample_table[0]))
        text_58 = "Host only";
    if ((uint32)online_session_status != 2)
        text_58 = "Host only";
    add_online_menu_row(12, 5, 0, 2475073858LL, "Traffic", text_58);
    if (!LOW32(clock_sample_table[0]))
        text_57 = "Host only";
    if ((uint32)online_session_status != 2)
        text_57 = "Host only";
    add_online_menu_row(12, 5, 0, 3234893237LL, "People on foot", text_57);
    value_117 = BYTE2(ymmword_36C1300.m256_f32[5]);
    if (BYTE2(ymmword_36C1300.m256_f32[5]) | ((char *)&online_status_text)[0]) {
        if (((char *)&online_status_text)[0]) {
            current_online_status_text_10 = online_status_text;
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 11 && BYTE2(ymmword_36C1320.m256_f32[5]) == 3) {
            current_online_status_text_10 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) == 3 && last_online_menu_command == 7) {
            current_online_status_text_10 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_36C1300.m256_f32[5]) - 1) >= 0x17u)
                value_117 = 0;
            current_online_status_text_10 = (&online_client_pointer_a36ec0)[value_117];
        }
        add_online_menu_row(13, 5, 0, 2334953135LL, "Message", current_online_status_text_10);
        if (((char *)&online_status_text)[0] && online_client_byte_4417771)
            BYTE2(player_list_rows[12 * (uint32)(uint8)online_client_byte_4417771 + 8733]) = online_status_revision;
    }
    if ((uint32)online_session_status == 2 && LOW32(clock_sample_table[0])) {
        vector_1.m128i_i64[0] = (uint8)online_client_byte_417aa60;
        value_133 = (uint8)online_client_byte_417aa88;
        vector_2.m128i_i64[0] = (uint8)online_client_byte_417aab0;
        value_134 = (uint8)online_client_byte_417aad8;
        vector_2.m128i_i64[1] = (uint8)online_client_byte_417ab00;
        vector_3.m128i_i64[0] = (uint8)online_client_byte_417ab28;
        vector_3.m128i_i64[1] = (uint8)online_client_byte_417ab50;
        vector_4 = v_pbroadcastb((Vec128)(uint8)realtime_session_state);
        vector_5 = v_pinsrb((Vec128)(uint8)realtime_player_table, vector_1, 1);
        vector_1.m128i_i64[0] = (uint8)online_client_byte_417aba0;
        vector_6 = v_pinsrb(vector_5, *(Vec128 *)((char *)&vector_1 - 8), 2);
        value_135 = (uint8)online_client_byte_417abc8;
        vector_7 = v_pinsrb(vector_6, vector_2, 3);
        vector_2.m128i_i64[0] = (uint8)online_client_byte_417abf0;
        vector_8 = v_pinsrb(vector_7, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_136 = (uint8)online_client_byte_417ac18;
        vector_9 = v_pinsrb(vector_8, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_10 = v_pinsrb((Vec128)(uint8)online_client_byte_417ab78, vector_1, 1);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_417ac40;
        vector_1.m128i_i64[0] = (uint8)online_client_byte_417ace0;
        vector_11 = v_pinsrb(vector_9, vector_3, 6);
        vector_12 = v_pinsrb(vector_10, *(Vec128 *)((char *)&vector_1 - 8), 2);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_417ac68;
        value_137 = (uint8)online_client_byte_417ad08;
        vector_13 = v_pinsrb(vector_12, vector_2, 3);
        vector_14 = v_pinsrb(vector_11, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_417ac90;
        vector_2.m128i_i64[0] = (uint8)online_client_byte_417ad30;
        vector_15 = v_pinsrb(vector_13, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_138 = (uint8)online_client_byte_417ad58;
        vector_16 = v_pinsrb(vector_15, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_417ad80;
        vector_17 = v_pinsrb(vector_16, vector_3, 6);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_417ada8;
        vector_18 = v_pinsrb(vector_17, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_417add0;
        vector_19 = v_pinsrb((Vec128)(uint8)online_client_byte_417acb8, vector_1, 1);
        vector_1.m128i_i64[0] = (uint8)online_client_byte_417ae20;
        vector_20 = v_pinsrb(vector_19, *(Vec128 *)((char *)&vector_1 - 8), 2);
        value_139 = (uint8)online_client_byte_417ae48;
        vector_21 = v_pinsrb(vector_20, vector_2, 3);
        vector_2.m128i_i64[0] = (uint8)online_client_byte_417ae70;
        vector_22 = v_pinsrb(vector_21, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_140 = (uint8)online_client_byte_417ae98;
        vector_23 = v_pinsrb(vector_22, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_417aec0;
        vector_24 = v_pinsrb(vector_23, vector_3, 6);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_417aee8;
        vector_25 = v_pinsrb(vector_24, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_417af10;
        vector_26 = v_pinsrb((Vec128)(uint8)online_client_byte_417adf8, vector_1, 1);
        vector_1.m128i_i64[0] = (uint8)online_client_byte_417af60;
        vector_27 = v_pinsrb(vector_26, *(Vec128 *)((char *)&vector_1 - 8), 2);
        value_141 = (uint8)online_client_byte_417af88;
        vector_28 = v_pinsrb(vector_27, vector_2, 3);
        vector_2.m128i_i64[0] = (uint8)online_client_byte_417afb0;
        vector_29 = v_pinsrb(vector_28, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_142 = (uint8)online_client_byte_417afd8;
        vector_30 = v_pinsrb(vector_29, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_417b000;
        vector_31 = v_pinsrb(vector_30, vector_3, 6);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_417b028;
        vector_32 = v_pinsrb(vector_31, *(Vec128 *)(&value_116 - 1), 7);
        vector_33 = v_pcmpeqb(vector_14, (Vec128)0);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_417b050;
        wide_2 = *(uint128 *)&vector_33 | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_14, vector_4));
        vector_34 = v_pcmpeqd(vector_33, vector_33);
        vector_35 = v256_pmovzxbd((Vec128)(wide_2 ^ *(uint128 *)&vector_34));
        vector_36 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_18, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_18, vector_4))) ^
                     *(uint128 *)&vector_34));
        vector_37 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_25, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_25, vector_4))) ^
                     *(uint128 *)&vector_34));
        *(uint64 *)&wide_3 = vector_36.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_3 + 1) = vector_36.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_4 = vector_36.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_4 + 1) = vector_36.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_38.m256i_i8 = wide_3;
        *(uint128 *)&vector_38.m256i_u64[2] = wide_4;
        vector_39 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_32, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_32, vector_4))) ^
                     *(uint128 *)&vector_34));
        *(uint64 *)&wide_5 = vector_35.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_5 + 1) = vector_35.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_6 = vector_35.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_6 + 1) = vector_35.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_35.m256i_i8 = wide_5;
        *(uint128 *)&vector_35.m256i_u64[2] = wide_6;
        *(uint64 *)&wide_7 = vector_37.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_7 + 1) = vector_37.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_8 = vector_37.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_8 + 1) = vector_37.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_37.m256i_i8 = wide_7;
        *(uint128 *)&vector_37.m256i_u64[2] = wide_8;
        vector_40 = v_pinsrb((Vec128)(uint8)online_client_byte_417af38, vector_1, 1);
        vector_1.m128i_i64[0] = (uint8)online_client_byte_417b0a0;
        vector_41 = v_pinsrb(vector_40, *(Vec128 *)((char *)&vector_1 - 8), 2);
        value_143 = (uint8)online_client_byte_417b0c8;
        *(uint64 *)&wide_9 = vector_39.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_9 + 1) = vector_39.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_10 = vector_39.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_10 + 1) = vector_39.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_39.m256i_i8 = wide_9;
        *(uint128 *)&vector_39.m256i_u64[2] = wide_10;
        vector_42 = v_pinsrb(vector_41, vector_2, 3);
        vector_2.m128i_i64[0] = (uint8)online_client_byte_417b0f0;
        vector_43 = v_pinsrb(vector_42, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_144 = (uint8)online_client_byte_417b118;
        vector_44 = v_pinsrb(vector_43, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_45 = v_pinsrb((Vec128)(uint8)online_client_byte_417b078, vector_1, 1);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_417b140;
        vector_1.m128i_i64[0] = (uint8)online_client_byte_417b1e0;
        vector_46 = v_pinsrb(vector_44, vector_3, 6);
        vector_47 = v_pinsrb(vector_45, *(Vec128 *)((char *)&vector_1 - 8), 2);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_417b168;
        value_145 = (uint8)online_client_byte_417b208;
        vector_48 = v_pinsrb(vector_47, vector_2, 3);
        vector_49 = v_pinsrb(vector_46, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_417b190;
        vector_2.m128i_i64[0] = (uint8)online_client_byte_417b230;
        vector_50 = v_pinsrb(vector_48, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_146 = (uint8)online_client_byte_417b258;
        vector_51 = v_pinsrb(vector_50, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_52 = v_pinsrb((Vec128)(uint8)online_client_byte_417b1b8, vector_1, 1);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_417b280;
        vector_1.m128i_i64[0] = (uint8)online_client_byte_417b320;
        vector_53 = v_pinsrb(vector_51, vector_3, 6);
        vector_54 = v_pinsrb(vector_52, *(Vec128 *)((char *)&vector_1 - 8), 2);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_417b2a8;
        value_147 = (uint8)online_client_byte_417b348;
        vector_55 = v_pinsrb(vector_54, vector_2, 3);
        vector_56 = v_pinsrb(vector_53, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_417b2d0;
        vector_2.m128i_i64[0] = (uint8)online_client_byte_417b370;
        vector_57 = v_pinsrb(vector_55, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_148 = (uint8)online_client_byte_417b398;
        vector_58 = v_pinsrb(vector_57, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_417b3c0;
        vector_59 = v_pinsrb(vector_58, vector_3, 6);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_417b3e8;
        vector_60 = v_pinsrb(vector_59, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_417b410;
        vector_61 = v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint8)online_client_byte_417b2f8, vector_1, 1),
                                                                          *(Vec128 *)((char *)&vector_1 - 8), 2),
                                                                 vector_2, 3),
                                                        *(Vec128 *)((char *)&vector_2 - 8), 4),
                                               *(Vec128 *)((char *)&vector_2 + 8), 5),
                                      vector_3, 6),
                             *(Vec128 *)(&value_116 - 1), 7);
        vector_62 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_49, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_49, vector_4))) ^
                     *(uint128 *)&vector_34));
        vector_63 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_56, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_56, vector_4))) ^
                     *(uint128 *)&vector_34));
        vector_64 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_61, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_61, vector_4))) ^
                     *(uint128 *)&vector_34));
        *(uint64 *)&wide_11 = vector_62.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_11 + 1) = vector_62.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_12 = vector_62.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_12 + 1) = vector_62.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_62.m256i_i8 = wide_11;
        *(uint128 *)&vector_62.m256i_u64[2] = wide_12;
        *(uint64 *)&wide_13 = vector_63.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_13 + 1) = vector_63.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_14 = vector_63.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_14 + 1) = vector_63.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_63.m256i_i8 = wide_13;
        *(uint128 *)&vector_63.m256i_u64[2] = wide_14;
        *(uint64 *)&wide_15 = vector_64.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_15 + 1) = vector_64.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_16 = vector_64.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_16 + 1) = vector_64.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_64.m256i_i8 = wide_15;
        *(uint128 *)&vector_64.m256i_u64[2] = wide_16;
        vector_65 = v256_paddd(v256_paddd(vector_38, vector_63), v256_paddd(vector_35, vector_62));
        vector_66 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_60, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_60, vector_4))) ^
                     *(uint128 *)&vector_34));
        *(uint64 *)&wide_17 = vector_66.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_17 + 1) = vector_66.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_18 = vector_66.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_18 + 1) = vector_66.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_66.m256i_i8 = wide_17;
        *(uint128 *)&vector_66.m256i_u64[2] = wide_18;
        vector_67 = v256_paddd(v256_paddd(vector_39, vector_64), v256_paddd(v256_paddd(vector_37, vector_66), vector_65));
        vector_68 = v_paddd(*(Vec128 *)vector_67.m256i_i8, *(Vec128 *)&vector_67.m256i_u64[2]);
        vector_69 = v_paddd(vector_68, v_pshufd(vector_68, 238));
        vector_1.m128i_i32[2] = v_paddd(vector_69, v_pshufd(vector_69, 85)).m128i_u32[0] + 1;
    }
    text_59 = "players";
    if (notice_display_mode == 1) {
        value_149 = notice_record[0];
        if ((uint32)(notice_record[0] - 0x20000) >= 0xFFFE0001) {
            value_154 = 0;
            do {
                value_155 = (value_149 + value_154) >> 1;
                value_156 = 2 * value_155;
                value_157 = notice_record[value_156 + 2];
                if (value_157 <= 0xA90EAE08) {
                    value_155 = value_149;
                    value_154 = ((value_149 + value_154) >> 1) + 1;
                } else if (value_157 == -1458655735) {
                    value_158 = (uint32)notice_record[value_156 + 3];
                    if (value_158 <= 0xFFFFE) {
                        text_59 = "players";
                        if (*((uint8 *)notice_record + value_158))
                            text_59 = (char *)notice_record + value_158;
                    }
                    break;
                }
                value_149 = value_155;
            } while (value_154 < value_155);
        }
    }
    snprintf(s, 0x2Cu, "%d %s", vector_1.m128i_i32[2], text_59);
    add_online_menu_row(13, 5, 0, 3715918249LL, "Session", s);
    value_150 = HIGH32(clock_sample_table[0]);
    if (HIGH32(clock_sample_table[0]) != 2)
        goto LABEL_597;
    text_60 = "Joined";
    if (notice_display_mode != 1)
        goto LABEL_596;
    value_151 = notice_record[0];
    if ((uint32)(notice_record[0] - 0x20000) < 0xFFFE0001)
        goto LABEL_596;
    value_164 = 0;
    while (2) {
        value_165 = (value_151 + value_164) >> 1;
        value_166 = 2 * value_165;
        value_167 = notice_record[value_166 + 2];
        if (value_167 <= 0xF8F2B66F) {
            value_165 = value_151;
            value_164 = ((value_151 + value_164) >> 1) + 1;
            goto LABEL_648;
        }
        if (value_167 != -118311312) {
        LABEL_648:
            value_151 = value_165;
            if (value_164 >= value_165)
                goto LABEL_596;
            continue;
        }
        break;
    }
    value_168 = (uint32)notice_record[value_166 + 3];
    if (value_168 <= 0xFFFFE) {
        text_60 = "Joined";
        if (*((uint8 *)notice_record + value_168))
            text_60 = (char *)notice_record + value_168;
    }
LABEL_596:
    snprintf(s, 0x2Cu, "%s #%u", text_60, (uint8)realtime_session_state);
    value_150 = HIGH32(clock_sample_table[0]);
    text_61 = s;
    if (HIGH32(clock_sample_table[0]) != 2)
    LABEL_597:
        text_61 = (char *)online_client_data_b061cc + online_client_data_b061cc[value_150 % 5];
    add_online_menu_row(13, 5, 0, 1097807148, "Sync", text_61);
    text_62 = "-";
    text_63 = "-";
    if (is_realtime_room_active) {
        vector_70 =
            v_subpd((Vec128)v_unpcklps((Vec128)(uint64)realtime_traffic_totals, (Vec128)(*(int128 *)0xAB6350LL)), (Vec128)block_ab58e0);
        snprintf(s, 0x2Cu, "%.1f ms", (v_shufpd(vector_70, vector_70, 1).m128d_f64[0] + vector_70.m128d_f64[0]) / 1000.0);
        text_63 = "-";
        if (is_realtime_room_active)
            text_63 = s;
    }
    add_online_menu_row(13, 5, 0, 4239529510LL, "Round trip", text_63);
    text_64 = s;
    snprintf(s, 0x2Cu, "%llu / %llu", realtime_event_totals, *((uint64 *)&realtime_event_totals + 1));
    add_online_menu_row(13, 5, 0, 2077545428, "States sent / snapshots", s);
    snprintf(s, 0x2Cu, "%llu / %llu", menu_event_totals, *((uint64 *)&menu_event_totals + 1));
    add_online_menu_row(13, 5, 0, 2077545428, "Events in / out", s);
    snprintf(s, 0x2Cu, "%llu, %u / %u", *(uint64 *)realtime_stats, realtime_dropped_event_count, online_client_int_3566144);
    add_online_menu_row(13, 5, 0, 2334953135LL, "Rejected, dropped", s);
    snprintf(s, 0x2Cu, "%llu / %llu", *(uint64 *)ymmword_41A4840.m256_f32, online_client_long_41a4860);
    add_online_menu_row(13, 5, 0, 2334953135LL, "Shots / hits dropped", s);
    text_65 = "-";
    if ((uint32)realtime_timing_stats) {
        snprintf(s, 0x2Cu, "%u / %u us, %u over", DWORD1(realtime_timing_stats), DWORD2(realtime_timing_stats),
                 HIGH32(realtime_timing_stats));
        text_65 = "-";
        if ((uint32)realtime_timing_stats)
            text_65 = s;
    }
    add_online_menu_row(13, 5, 0, 4239529510LL, "Tick avg / max", text_65);
    if (has_realtime_warning) {
        text_66 = "Modules";
        text_67 = "%s 0x%02llx";
        if (online_client_long_41b4df8 == 1023) {
            text_66 = "All ok";
            text_67 = "%s";
        }
        value_152 = *text_66;
        if (*text_66) {
            pointer_8 = (uint8 *)(text_66 + 1);
            value_153 = -2128831035;
            do {
                value_153 = 16777619 * (value_153 ^ value_152);
                value_152 = *pointer_8++;
            } while (value_152);
            if (notice_display_mode != 1)
                goto LABEL_623;
        LABEL_622:
            value_159 = notice_record[0];
            if ((uint32)(notice_record[0] - 0x20000) >= 0xFFFE0001) {
                value_161 = 0;
                do {
                    value_162 = (value_159 + value_161) >> 1;
                    value_163 = 2 * value_162;
                    if (notice_record[value_163 + 2] < value_153) {
                        value_162 = value_159;
                        value_161 = ((value_159 + value_161) >> 1) + 1;
                    } else if (notice_record[value_163 + 2] <= value_153) {
                        break;
                    }
                    value_159 = value_162;
                } while (value_161 < value_162);
            }
        } else {
            value_153 = -2128831035;
            if (notice_display_mode == 1)
                goto LABEL_622;
        }
    LABEL_623:
        snprintf(s, 0x2Cu, text_67);
        text_62 = "-";
        if (has_realtime_warning)
            text_62 = s;
    }
    add_online_menu_row(13, 5, 0, 2077545428, "Game checks", text_62);
    current_is_position_display_enabled = is_position_display_enabled;
    current_has_own_position = has_own_position;
    if (is_position_display_enabled != 0 && has_own_position != 0) {
        snprintf(s, 0x2Cu, "%.1f, %.1f, %.1f", *(double *)&own_position_xy, *((double *)&own_position_xy + 1), *(double *)&own_position_z);
        current_is_position_display_enabled = is_position_display_enabled;
        current_has_own_position = has_own_position;
    }
    if (!current_has_own_position)
        text_64 = "-";
    if (!current_is_position_display_enabled)
        text_64 = "-";
    add_online_menu_row(13, 5, 0, 3234893237LL, "Position", text_64);
    add_online_menu_row(13, 0, 25, 2077545428, "Write a log snapshot", 0);
    add_online_menu_row(13, 5, 0, 320359723, "Save this position", "Main menu: Teleport");
    add_online_menu_row(2, 6, 0, 0, "Versions", 0);
    add_online_menu_row(2, 5, 0, 2077545428, "Client version", "1.3.7");
    add_online_menu_row(2, 5, 0, 2077545428, "Protocol", "SERAPH-9");
    add_online_menu_row(2, 5, 0, 2077545428, "Loader version", "2.0");
    read_menu_version_text(buffer_1);
    add_online_menu_row(2, 5, 0, 2077545428, "Leonida menu version", buffer_1);
    add_online_menu_row(2, 6, 0, 0, "Server", 0);
    if (is_online_enabled && !is_online_key_missing) {
        if (is_online_connected == 1) {
            text_49 = "Contacting...";
        } else if (is_online_connected == 2) {
            text_49 = "Online";
        } else if (BYTE2(ymmword_36C1300.m256_f32[5]) <= 0xCu &&
                   (value_160 = 4102, _bittest(&value_160, BYTE2(ymmword_36C1300.m256_f32[5])))) {
            text_49 = "Offline";
        } else {
            text_49 = "Unknown";
        }
    }
    value_169 = *text_49;
    if (*text_49) {
        pointer_9 = (uint8 *)(text_49 + 1);
        value_170 = -2128831035;
        do {
            value_170 = 16777619 * (value_170 ^ value_169);
            value_169 = *pointer_9++;
        } while (value_169);
        if (notice_display_mode != 1)
            goto LABEL_663;
    } else {
        value_170 = -2128831035;
        if (notice_display_mode != 1)
            goto LABEL_663;
    }
    value_171 = notice_record[0];
    if ((uint32)(notice_record[0] - 0x20000) < 0xFFFE0001)
        goto LABEL_663;
    value_173 = 0;
    while (2) {
        value_174 = (value_171 + value_173) >> 1;
        value_175 = 2 * value_174;
        if (notice_record[value_175 + 2] < value_170) {
            value_174 = value_171;
            value_173 = ((value_171 + value_173) >> 1) + 1;
            goto LABEL_678;
        }
        if (notice_record[value_175 + 2] > value_170) {
        LABEL_678:
            value_171 = value_174;
            if (value_173 >= value_174)
                goto LABEL_663;
            continue;
        }
        break;
    }
    value_176 = (uint32)notice_record[value_175 + 3];
    if (value_176 <= 0xFFFFE && *((uint8 *)notice_record + value_176))
        text_49 = (char *)notice_record + value_176;
LABEL_663:
    value_172 = snprintf(s, 0x2Cu, "%s", text_49);
    if (is_online_connected == 2 && (uint16)online_ping_ms < 0xFFFEu)
        snprintf(&s[value_172], 44LL - value_172, ", %u ms", (uint16)online_ping_ms);
    add_online_menu_row(2, 5, 0, 1097807148, "Server", s);
    text_68 = "Unknown";
    if (BYTE2(ymmword_36C1300.m256_f32[5]) == 2)
        text_68 = "Newer than this loader";
    if (LOW8(ymmword_36C1440.m256_f32[7]))
        text_68 = (char *)&ymmword_36C1440.m256_f32[7];
    add_online_menu_row(2, 5, 0, 2077545428, "Server version", text_68);
    current_online_server_flag = 32;
    if ((uint8)online_server_flag)
        current_online_server_flag = online_server_flag;
    snprintf(s, 0x2Cu, "%u", current_online_server_flag);
    add_online_menu_row(2, 5, 0, 3715918249LL, "Max players", s);
    add_online_menu_row(2, 5, 0, 320359723, "Your IP address", "hidden from other players");
    current_online_server_index = (uint8)online_server_index;
    if ((uint8)online_server_index >= 4u)
        current_online_server_index = 0;
    if (is_online_connected != 2)
        current_online_server_index = 0;
    add_online_menu_row(2, 5, 0, 1097807148, "Connection",
                        (char *)online_client_data_b06190 + online_client_data_b06190[current_online_server_index]);
    return add_online_menu_row(2, 0, 8, 4239529510LL, "Check server", 0);
}

// Writes a command such as keyboard input or a notice into the menu's online box.
void post_online_menu_command(void *pointer_1, int arg_1, int64 arg_2, int64 arg_3) {
    int64 value_1, i;
    int value_2, game_memory_direct, game_memory_direct_2, value_6, value_7;
    char current_online_menu_selected_id, value_5;
    uint64 value_3;
    bool value_4;
    Vec256 vector_1, dest;
    uint8 buffer_1[384];
    uint32 buffer_2[9];

    if (!online_box_address)
        return;
    value_1 = online_box_address + 384;
    value_2 = arg_3;
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct(value_1, &value_6, 0x80u, 0))
            return;
    } else if ((uint32)read_game_memory((void *)pid, value_1, &value_6, 128)) {
        return;
    }
    value_7 = 0;
    memset(&vector_1, 0, sizeof(vector_1));
    memset(&dest, 0, sizeof(dest));
    LOW8(vector_1.m256_f32[0]) = (uint8)pointer_1;
    buffer_2[0] = value_6 | 1;
    current_online_menu_selected_id = 8;
    if ((uint32)pointer_1 == 3)
        current_online_menu_selected_id = online_menu_selected_id;
    BYTE1(vector_1.m256_f32[0]) = current_online_menu_selected_id;
    HIGH8(vector_1.m256_f32[0]) = value_2 > 0;
    *(uint64 *)&vector_1.m256_f32[1] = (uint32)arg_1 | 0x3347564C00000000LL;
    if (value_2 > 0) {
        value_3 = 16;
        if ((uint32)value_2 < 0x10)
            value_3 = (uint32)value_2;
        memcpy(&dest.m256_f32[5], (void *)arg_2, value_3);
    }
    if (!is_direct_memory_access_enabled) {
        if ((uint32)write_game_memory((void *)pid, (int)online_box_address + 384, buffer_2, 4))
            goto LABEL_14;
    LABEL_16:
        if (is_direct_memory_access_enabled)
            game_memory_direct = copy_game_memory_direct(online_box_address + 388, &vector_1, 0x44u, 1);
        else
            game_memory_direct = write_game_memory((void *)pid, (int)online_box_address + 388, &vector_1, 68);
        ++buffer_2[0];
        value_4 = 1;
        if (!game_memory_direct) {
            if (is_direct_memory_access_enabled)
                game_memory_direct_2 = copy_game_memory_direct(online_box_address + 384, buffer_2, 4u, 1);
            else
                game_memory_direct_2 = write_game_memory((void *)pid, (int)online_box_address + 384, buffer_2, 4);
            value_4 = game_memory_direct_2 != 0;
        }
        goto LABEL_24;
    }
    if (!(uint32)copy_game_memory_direct(online_box_address + 384, buffer_2, 4u, 1))
        goto LABEL_16;
LABEL_14:
    ++buffer_2[0];
    value_4 = 1;
LABEL_24:
    for (i = 0; i != 512; ++i)
        buffer_1[i] = 0;
    if (value_4) {
        online_status_revision = 0;
        strcpy(online_status_text, "Game memory error, try again");
        log_printf("vi2gether: %s", (char *)&online_client_block_aa9663);
        value_5 = 1;
        if (online_menu_revision != -1)
            value_5 = online_menu_revision + 1;
        online_menu_revision = value_5;
        online_status_revision = value_5;
    } else {
        last_online_menu_command = (int)pointer_1;
        log_printf("vi2gether: command %d (req %x)", (uint32)pointer_1, buffer_2[0]);
    }
}

extern Vec256 ymmword_35660F0;

// Appends a short record to the ring shared with the menu and flushes it. Careful: this C does not know where
// the original gets xmm0_8 from; the ELF uses the exact code.
int64 queue_menu_notice_record(char arg_1, char arg_2) {
    double amount_1;
    int64 value_1, value_3, result, src;
    uint64 value_2, value_4;
    int16 value_5;
    uint8 buffer_1[2];

    // Never set in the original either: leftovers of the registers.
    amount_1 = 0;
    buffer_1[0] = arg_1;
    buffer_1[1] = arg_2;
    value_5 = 0;
    src = 4325388;
    if ((uint32)(HIGH32(realtime_event_ring_positions) + realtime_event_ring_head - realtime_event_ring_positions) > 0xF) {
        value_1 = (uint32)realtime_event_ring_positions & (realtime_event_ring_head - 1);
        value_2 = (uint32)(realtime_event_ring_head - value_1);
        if ((uint32)value_2 >= 8)
            value_2 = 8;
        memcpy((char *)realtime_event_ring_data + value_1, &src, value_2);
        memcpy(realtime_event_ring_data, &buffer_1[value_2 - 8], (uint32)(8 - value_2));
        value_3 = ((uint32)realtime_event_ring_positions + 8) & (uint32)(realtime_event_ring_head - 1);
        value_4 = (uint32)(realtime_event_ring_head - value_3);
        if ((uint32)value_4 >= 4)
            value_4 = 4;
        memcpy((char *)realtime_event_ring_data + value_3, buffer_1, value_4);
        memcpy(realtime_event_ring_data, &buffer_1[value_4], (uint32)(4 - value_4));
        LOW32(realtime_event_ring_positions) = realtime_event_ring_positions + 16;
        ++LOW32(ymmword_35660F0.m256_f32[2]);
    } else {
        ++realtime_dropped_event_count;
    }
    LOW8(result) = flush_events_to_menu(amount_1);
    return result;
}

// Probably: decides from a setting and time limit whether a player request is accepted.
int64 check_invite_cooldown(void *pointer_1, int arg_1) {
    BOOL value_1;
    int64 value_2;
    int64 result;
    uint8 buffer_1[17];

    if ((uint32)online_session_status != 2)
        goto LABEL_6;
    if (data_356629c) {
        if (data_356629c == 1 && online_client_data_35662a0) {
            LOW8(value_1) = (uint64)pointer_1 < online_client_data_35662a8;
            goto LABEL_8;
        }
    LABEL_6:
        LOW8(value_1) = 0;
    LABEL_12:
        invite_cooldown_until = 0;
        result = !value_1;
        goto LABEL_13;
    }
    value_1 = online_client_data_35662a0 == 0;
LABEL_8:
    buffer_1[0] = 0;
    if (!value_1 || arg_1 == 0)
        goto LABEL_12;
    if (voice_talk_record) {
        value_2 = voice_talk_record + 48734;
        if (is_direct_memory_access_enabled)
            copy_game_memory_direct(value_2, buffer_1, 1u, 0);
        else
            read_game_memory((void *)(uint32)pid, value_2, buffer_1, 1);
    }
    result = 0;
    invite_cooldown_until = 0;
    if (buffer_1[0] && online_client_data_35662b0 + buffer_1[0] < session_member_count) {
        online_client_data_35662b0 += buffer_1[0];
        goto LABEL_15;
    }
LABEL_13:
    online_client_data_35662b0 = 0;
    if (data_356629c == 1) {
        online_client_data_35662a0 = result;
    LABEL_15:
        online_client_data_35662a8 = (char *)pointer_1 + 8000;
        return result;
    }
    if (!(arg_1 | data_356629c))
        LOW8(online_client_data_35662a0) = online_client_data_35662a0 ^ 1;
    return result;
}

// Adds one row with label and value text to an online menu page.
int add_online_menu_row(int arg_1, char arg_2, char arg_3, int arg_4, const char *text, const char *text_2) {
    int result, value_6, value_13;
    uint64 value_1, value_12, value_17;
    uint32 value_2, value_8, value_9, value_10, value_14, value_15;
    int64 value_3, value_5, value_11, value_16;
    uint8 value_4, value_7;
    int64 *pointer_1;
    char *text_1;
    char *text_3;
    char *text_4;
    char *text_5;

    result = arg_1;
    value_1 = *((uint8 *)player_list_rows + (uint32)arg_1);
    if (value_1 > 0x37)
        return result;
    *((uint8 *)player_list_rows + (uint32)arg_1) = value_1 + 1;
    value_2 = -2128831035;
    pointer_1 = &player_list_rows[672 * (uint32)arg_1];
    value_3 = (uint32)(96 * value_1);
    *((uint8 *)pointer_1 + value_3 + 72) = arg_2;
    *((uint8 *)pointer_1 + value_3 + 73) = arg_3;
    *(uint32 *)((char *)pointer_1 + value_3 + 76) = arg_4;
    if (text) {
        value_4 = *text;
        if (*text) {
            text_1 = text + 1;
            do {
                value_2 = 16777619 * (value_2 ^ value_4);
                value_4 = *text_1++;
            } while (value_4);
        }
    }
    value_5 = (int64)pointer_1 + value_3 + 72;
    text_3 = (char *)pointer_1 + value_3 + 80;
    if (notice_display_mode == 1) {
        value_6 = notice_record[0];
        if ((uint32)(notice_record[0] - 0x20000) >= 0xFFFE0001) {
            value_9 = 0;
            do {
                value_10 = (value_6 + value_9) >> 1;
                value_11 = 2 * value_10;
                if (notice_record[value_11 + 2] < value_2) {
                    value_10 = value_6;
                    value_9 = ((value_6 + value_9) >> 1) + 1;
                } else if (notice_record[value_11 + 2] <= value_2) {
                    value_12 = (uint32)notice_record[value_11 + 3];
                    if (value_12 <= 0xFFFFE && *((uint8 *)notice_record + value_12))
                        text = (char *)notice_record + value_12;
                    break;
                }
                value_6 = value_10;
            } while (value_9 < value_10);
        }
    }
    snprintf(text_3, 0x2Cu, "%s", text);
    text_4 = (char *)(value_5 + 52);
    if (!text_2) {
        text_2 = &byte_a816a4;
        return snprintf(text_4, 0x2Cu, "%s", text_2);
    }
    value_7 = *text_2;
    if (*text_2) {
        text_5 = text_2 + 1;
        value_8 = -2128831035;
        do {
            value_8 = 16777619 * (value_8 ^ value_7);
            value_7 = *text_5++;
        } while (value_7);
        if (notice_display_mode != 1)
            return snprintf(text_4, 0x2Cu, "%s", text_2);
    } else {
        value_8 = -2128831035;
        if (notice_display_mode != 1)
            return snprintf(text_4, 0x2Cu, "%s", text_2);
    }
    value_13 = notice_record[0];
    if ((uint32)(notice_record[0] - 0x20000) < 0xFFFE0001)
        return snprintf(text_4, 0x2Cu, "%s", text_2);
    value_14 = 0;
    while (1) {
        value_15 = (value_13 + value_14) >> 1;
        value_16 = 2 * value_15;
        if (notice_record[value_16 + 2] >= value_8)
            break;
        value_15 = value_13;
        value_14 = ((value_13 + value_14) >> 1) + 1;
    LABEL_29:
        value_13 = value_15;
        if (value_14 >= value_15)
            return snprintf(text_4, 0x2Cu, "%s", text_2);
    }
    if (notice_record[value_16 + 2] > value_8)
        goto LABEL_29;
    value_17 = (uint32)notice_record[value_16 + 3];
    if (value_17 <= 0xFFFFE) {
        if (*((uint8 *)notice_record + value_17))
            text_2 = (char *)notice_record + value_17;
    }
    return snprintf(text_4, 0x2Cu, "%s", text_2);
}

// Writes the distance to a player in metres or kilometres.
char *format_player_distance(void *pointer_1, int64 text) {
    int64 current_online_page_notice_kind, current_realtime_marker_count;
    char value_1;
    double amount_1, amount_2;
    double *pointer_2;
    float *current_realtime_marker_positions;

    current_online_page_notice_kind = (uint8)online_page_notice_kind;
    if (online_page_notice_kind) {
        pointer_2 = (double *)&online_client_data_41b37e8;
        current_realtime_marker_positions = 0;
        while (*(uint8 *)pointer_2 != (uint8)pointer_1) {
            pointer_2 += 21;
            if (!--current_online_page_notice_kind)
                goto LABEL_5;
        }
        value_1 = 1;
    } else {
    LABEL_5:
        current_realtime_marker_count = (uint8)realtime_marker_count;
        if (realtime_marker_count) {
            current_realtime_marker_positions = (float *)&realtime_marker_positions;
            while (*(uint8 *)current_realtime_marker_positions != (uint8)pointer_1) {
                current_realtime_marker_positions += 6;
                if (!--current_realtime_marker_count)
                    goto LABEL_9;
            }
            value_1 = 0;
            pointer_2 = 0;
        } else {
        LABEL_9:
            value_1 = 0;
            pointer_2 = 0;
            current_realtime_marker_positions = 0;
        }
    }
    *(uint8 *)text = 0;
    if (((current_realtime_marker_positions == 0) & (uint8)~value_1) == 0 && is_position_display_enabled && has_own_position) {
        if (value_1) {
            amount_1 = pointer_2[7];
            amount_2 = (pointer_2[6] - *((double *)&own_position_xy + 1)) * (pointer_2[6] - *((double *)&own_position_xy + 1)) +
                       (pointer_2[5] - *(double *)&own_position_xy) * (pointer_2[5] - *(double *)&own_position_xy) + 0.0;
        } else {
            amount_2 = (current_realtime_marker_positions[3] - *((double *)&own_position_xy + 1)) *
                           (current_realtime_marker_positions[3] - *((double *)&own_position_xy + 1)) +
                       (current_realtime_marker_positions[2] - *(double *)&own_position_xy) *
                           (current_realtime_marker_positions[2] - *(double *)&own_position_xy) +
                       0.0;
            amount_1 = current_realtime_marker_positions[4];
        }
        if (sqrt((amount_1 - *(double *)&own_position_z) * (amount_1 - *(double *)&own_position_z) + amount_2) >= 1000.0)
            snprintf((char *)text, 0x2Cu, "%.1f km");
        else
            snprintf((char *)text, 0x2Cu, "%.0f m");
    }
    return (char *)text;
}

extern Vec256 ymmword_4429DD8;
extern Vec256 ymmword_4429DB8;

// Probably: moves an 8 byte id to the front of a list of eight recent entries.
int64 promote_recent_entry(int64 arg_1) {
    int64 value_1, value_2, result, value_3;
    int128 wide_1;
    float *pointer_1;

    value_1 = arg_1;
    value_3 = 0;
    wide_1 = 0u;
    if (LOW32(ymmword_4429DB8.m256_f32[1])) {
        pointer_1 = &ymmword_4429DB8.m256_f32[2];
        value_2 = 0;
        do {
            if (*(uint64 *)pointer_1 == arg_1) {
                value_1 = *(uint64 *)pointer_1;
                value_3 = *((uint64 *)pointer_1 + 3);
                wide_1 = AT(uint128, pointer_1, 2);
                goto LABEL_10;
            }
            ++value_2;
            pointer_1 += 8;
        } while (LOW32(ymmword_4429DB8.m256_f32[1]) != value_2);
        *(float *)&value_2 = ymmword_4429DB8.m256_f32[1];
        if (LOW32(ymmword_4429DB8.m256_f32[1]) <= 7)
            goto LABEL_8;
        LOW32(value_2) = LOW32(ymmword_4429DB8.m256_f32[1]) - 1;
    } else {
        LOW32(value_2) = 0;
    LABEL_8:
        ++LOW32(ymmword_4429DB8.m256_f32[1]);
    }
LABEL_10:
    memmove(&ymmword_4429DD8.m256_f32[2], &ymmword_4429DB8.m256_f32[2], 32LL * (uint32)value_2);
    result = value_3;
    *(uint64 *)&ymmword_4429DB8.m256_f32[2] = value_1;
    *(uint64 *)ymmword_4429DD8.m256_f32 = value_3;
    *(uint128 *)&ymmword_4429DB8.m256_f32[4] = wide_1;
    return result;
}

// ============================================================================
//  Menu Box Access
// ============================================================================

// Writes to the menu's online data only if the range is allowed for that kind.
int64 write_online_box(int arg_1, uint64 arg_2, int64 text, int64 arg_3) {
    uint64 value_1;
    uint32 value_2;
    int64 value_3;
    int is_realtime_box_write_allowed_2;

    if (arg_1 == 8) {
        value_2 = arg_3;
        value_3 = text;
        is_realtime_box_write_allowed_2 = is_realtime_box_write_allowed(arg_2, (uint32)arg_3);
        text = value_3;
        arg_3 = value_2;
        if (is_realtime_box_write_allowed_2) {
        LABEL_15:
            if (is_direct_memory_access_enabled)
                return copy_game_memory_direct(arg_2, text, arg_3, 1);
            else
                return write_game_memory((void *)pid, arg_2, text, arg_3);
        }
    } else {
        value_1 = arg_2 + (uint32)arg_3;
        if (arg_1 == 6) {
            if ((uint32)session_member_capacity <= 0x400uLL && menu_arena_size >= (uint64)(uint32)session_member_capacity &&
                session_member_list_address >= (uint64)menu_arena_start_address &&
                session_member_list_address - menu_arena_start_address <= menu_arena_size - (uint64)(uint32)session_member_capacity &&
                arg_2 >= session_member_list_address && value_1 >= arg_2 &&
                value_1 <= session_member_list_address + (uint64)(uint32)session_member_capacity) {
                goto LABEL_15;
            }
        } else if (arg_1 == 3 && online_box_address - 1 < arg_2 && value_1 >= arg_2 && value_1 <= online_box_address + 384) {
            goto LABEL_15;
        }
    }
    if (!online_box_write_count++)
        log_printf("vi2gether: write kind %d at 0x%lx (%u B) refused", arg_1, arg_2, arg_3);
    return 0xFFFFFFFFLL;
}

extern Vec256 ymmword_36C1970;

// Checks that a write falls inside an allowed part of the realtime shared box.
int64 is_realtime_box_write_allowed(uint64 arg_1, uint64 arg_2) {
    int64 result;
    uint64 value_1, value_2;

    result = 0;
    if (arg_2 != 0 && *(uint64 *)ymmword_36C1970.m256_f32 - 1LL < arg_1) {
        value_1 = arg_1 - *(uint64 *)ymmword_36C1970.m256_f32;
        if (value_1 < 0x100)
            return 0;
        result = 1;
        if ((value_1 & 0xFFFFFFFFFFFFFF00LL) != 256 || arg_2 > 512 - value_1) {
            if (value_1 < 0x300)
                return 0;
            if (value_1 - 3856 < 0xFFFFFFFFFFFFF3F0LL || arg_2 > 3856 - value_1) {
                if (value_1 < 0x1000)
                    return 0;
                if (value_1 - 9488 < 0xFFFFFFFFFFFFEAF0LL || arg_2 > 9488 - value_1) {
                    if (value_1 < 0x2600)
                        return 0;
                    if (value_1 - 11280 < 0xFFFFFFFFFFFFF9F0LL || arg_2 > 11280 - value_1) {
                        if (value_1 < 0xA600)
                            return 0;
                        value_2 = value_1 & 0xFFFFFFFFFFFFFFFCLL;
                        if (((value_1 & 0xFFFFFFFFFFFFFFFCLL) != 42496 || arg_2 > 42500 - value_1) &&
                            (value_1 < 0xA680 ||
                             (value_1 - 83584 < 0xFFFFFFFFFFFF6000LL || arg_2 > 83584 - value_1) &&
                                 (value_1 < 0x14700 ||
                                  (value_2 != 83712 || arg_2 > 83716 - value_1) &&
                                      (value_1 < 0x14780 ||
                                       (value_1 - 132992 < 0xFFFFFFFFFFFF4000LL || arg_2 > 132992 - value_1) &&
                                           (value_1 < 0x207C0 || (value_2 != 133056 || arg_2 > 133060 - value_1) &&
                                                                     (value_1 < 0x28BD0 || value_1 - 416720 < 0xFFFFFFFFFFFC3000LL ||
                                                                      arg_2 > 416720 - value_1)))))) {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return result;
}

// Reads the menu's arena address and size from its control page.
int64 read_menu_arena_bounds(void) {
    int game_memory;
    int64 value_1, result, value_2;
    uint64 value_3;

    if (is_direct_memory_access_enabled)
        game_memory = copy_game_memory_direct(0x9200000020uLL, &value_2, 0x10u, 0);
    else
        game_memory = read_game_memory((void *)pid, 0x20u, &value_2, 16);
    value_1 = 0;
    if (game_memory) {
        result = 0xFFFFFFFFLL;
    } else {
        value_1 = 0;
        menu_arena_start_address = value_2;
        if (value_3 < 0x1000001)
            value_1 = value_3;
        result = (uint32)(value_3 < 0x1000001) - 1;
    }
    menu_arena_size = value_1;
    return result;
}

extern Vec256 ymmword_36C1990;
extern Vec256 ymmword_36C1970;

// Reads where the menu's realtime shared box is and sets up its rings.
int64 locate_realtime_box(int64 arg_1) {
    int64 value_1, result;
    uint64 value_2, value_9;
    int value_3, value_4, value_5, value_7;
    bool menu_memory;
    float amount_1, amount_2, amount_3, amount_4, amount_5, amount_6;
    int16 value_6;
    uint32 value_8;
    int128 wide_1;
    uint8 buffer_1[64];
    float buffer_2[16];
    uint32 buffer_3[16];

    value_9 = 0;
    if (!arg_1)
        return *(uint64 *)ymmword_36C1970.m256_f32 != 0;
    value_1 = arg_1 + 480;
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct(value_1, &value_9, 8u, 0))
            return *(uint64 *)ymmword_36C1970.m256_f32 != 0;
    } else if ((uint32)read_game_memory((void *)pid, value_1, &value_9, 8)) {
        return *(uint64 *)ymmword_36C1970.m256_f32 != 0;
    }
    value_2 = value_9;
    result = 1;
    if (value_9 != *(uint64 *)ymmword_36C1970.m256_f32 || value_9 == 0) {
        if (*(uint64 *)ymmword_36C1970.m256_f32) {
            log_printf("rv: box 0x%lx gone", *(uint64 *)ymmword_36C1970.m256_f32);
            value_2 = value_9;
        }
        *(uint64 *)ymmword_36C1970.m256_f32 = 0;
        result = 0;
        if ((value_2 - 0x10000) >> 16 < 0x7FFFFFFF && (value_2 & 7) == 0) {
            value_3 = is_direct_memory_access_enabled ? copy_game_memory_direct(value_2, &value_5, 0x100u, 0)
                                                      : read_game_memory((void *)pid, value_2, &value_5, 256);
            menu_memory = value_3 == 0;
            result = 0;
            if (menu_memory && value_5 == 826431058 && value_6 == 4 && value_7 == 418752) {
                value_4 = is_direct_memory_access_enabled ? copy_game_memory_direct(value_9 + 83712, buffer_3, 0x80u, 0)
                                                          : read_game_memory((void *)pid, (int)value_9 + 83712, buffer_3, 128);
                menu_memory = value_4 == 0;
                result = 0;
                if (menu_memory) {
                    if ((uint32)read_menu_memory(value_9 + 132992, buffer_1, 0x80u) ||
                        (uint32)read_menu_memory(value_9 + 42496, buffer_2, 0x80u) ||
                        (uint32)read_menu_memory(value_9 + 256, &wide_1, 4u) ||
                        (uint32)read_menu_memory(value_9 + 768, (int64)&wide_1 + 4, 4u) ||
                        (uint32)read_menu_memory(value_9 + 4096, (int64)&wide_1 + 8, 4u)) {
                        return 0;
                    } else {
                        menu_memory = (uint32)read_menu_memory(value_9 + 9728, (int64)&wide_1 + 12, 4u) == 0;
                        result = 0;
                        if (menu_memory) {
                            realtime_box_sequence = 0;
                            *(uint128 *)ymmword_36C1970.m256_f32 = 0u;
                            *(uint128 *)&ymmword_36C1970.m256_f32[4] = 0u;
                            *(uint128 *)ymmword_36C1990.m256_f32 = 0u;
                            *(uint128 *)&ymmword_36C1990.m256_f32[4] = 0u;
                            ymmword_36C1970.m256_f32[4] = amount_6;
                            if (buffer_3[0] > 0xBFFFu || (buffer_3[0] & 7) != 0) {
                                amount_1 = 0.0;
                                if (LOW32(amount_6) <= 0xBFFF && (LOW8(amount_6) & 7) == 0)
                                    amount_1 = amount_6;
                            } else {
                                amount_1 = *(float *)buffer_3;
                            }
                            ymmword_36C1970.m256_f32[2] = amount_1;
                            amount_2 = NAN;
                            if (LOW32(amount_1) != buffer_3[0])
                                amount_1 = NAN;
                            ymmword_36C1970.m256_f32[3] = amount_1;
                            amount_3 = 0.0;
                            if (value_8 <= 0x7FFF && (value_8 & 7) == 0)
                                amount_3 = *(float *)&value_8;
                            ymmword_36C1970.m256_f32[6] = amount_3;
                            ymmword_36C1970.m256_f32[7] = amount_3;
                            if (LOW32(amount_3) == value_8)
                                amount_2 = amount_3;
                            ymmword_36C1990.m256_f32[0] = amount_2;
                            ymmword_36C1990.m256_f32[1] = buffer_2[0];
                            if ((uint32)(LOW32(buffer_2[0]) - LOW32(amount_5)) < 0x201)
                                amount_4 = amount_5;
                            else
                                amount_4 = buffer_2[0];
                            ymmword_36C1990.m256_f32[2] = amount_4;
                            *(uint128 *)&ymmword_36C1990.m256_f32[3] = wide_1;
                            *(uint64 *)ymmword_36C1970.m256_f32 = value_9;
                            log_printf("rv: box at 0x%lx", value_9);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return result;
}

extern Vec256 ymmword_41B2AC0;
extern _UNKNOWN loc_FF;
extern Vec256 ymmword_36C1990;

// Writes changed realtime room settings into the menu's box.
int64 publish_realtime_room_info(int64 arg_1) {
    char current_realtime_player_count;
    uint64 value_1, value_2, value_3;
    float amount_1;
    int64 current_realtime_traffic_totals, value_4, result;
    Vec256 s1, vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7;

    *(uint128 *)s1.m256_f32 = 0u;
    memset(&vector_7, 0, sizeof(vector_7));
    memset(&vector_6, 0, sizeof(vector_6));
    memset(&vector_5, 0, sizeof(vector_5));
    memset(&vector_4, 0, sizeof(vector_4));
    memset(&vector_3, 0, sizeof(vector_3));
    memset(&vector_2, 0, sizeof(vector_2));
    memset(&vector_1, 0, sizeof(vector_1));
    LOW8(s1.m256_f32[2]) = BYTE4(clock_sample_table);
    BYTE1(s1.m256_f32[2]) = HIGH8(realtime_session_state);
    BYTE2(s1.m256_f32[2]) = realtime_session_state;
    HIGH8(s1.m256_f32[2]) = BYTE1(realtime_room_flags);
    current_realtime_player_count = realtime_player_count;
    if (realtime_player_count)
        current_realtime_player_count = realtime_local_slot;
    LOW8(s1.m256_f32[3]) = current_realtime_player_count;
    value_1 = v_permilps((Vec128)menu_event_totals, 232).m128i_u64[0];
    value_2 = v_permilps((Vec128)realtime_event_totals, 232).m128i_u64[0];
    value_3 = v_permilps(*(Vec128 *)((char *)&online_client_block_41b2420 + 8), 232).m128i_u64[0];
    amount_1 = ymmword_41B2AC0.m256_f32[1];
    BYTE1(s1.m256_f32[3]) = realtime_room_flags;
    BYTE2(s1.m256_f32[3]) = has_realtime_warning != 0;
    BYTE2(s1.m256_f32[4]) = online_client_byte_411fd41;
    current_realtime_traffic_totals = 0;
    HIGH8(s1.m256_f32[4]) = is_realtime_room_owner;
    LOW8(vector_2.m256_f32[6]) = is_realtime_room_locked;
    value_4 = online_client_long_41a3e58;
    HIGH8(s1.m256_f32[3]) = BYTE2(realtime_room_flags);
    LOW16(s1.m256_f32[4]) = realtime_session_seconds;
    LOW32(s1.m256_f32[5]) = realtime_notification_count;
    if (is_realtime_room_active)
        current_realtime_traffic_totals = realtime_traffic_totals;
    else
        value_4 = 0;
    *(uint64 *)&s1.m256_f32[6] = value_4;
    *(uint64 *)vector_1.m256_f32 = current_realtime_traffic_totals;
    *(uint64 *)&vector_1.m256_f32[2] = online_client_long_41b4df8;
    LOW32(vector_2.m256_f32[5]) = int_4120724;
    vector_1.m256_f32[4] = ymmword_36C1990.m256_f32[7];
    *(uint64 *)&vector_1.m256_f32[5] = value_1;
    LOW32(vector_1.m256_f32[7]) = realtime_box_sequence;
    *(uint64 *)vector_2.m256_f32 = value_2;
    vector_2.m256_f32[2] = *(float *)realtime_stats;
    *(uint64 *)&vector_2.m256_f32[3] = value_3;
    if (memcmp(&s1.m256_f32[2], &ymmword_41B2AC0.m256_f32[2], 0xF8u) ||
        (result = arg_1 - room_info_published_at, (uint64)(arg_1 - room_info_published_at) >= 0xF4240)) {
        LOW32(s1.m256_f32[1]) = LOW32(amount_1) + 1;
        result = write_menu_versioned_block((char *)&loc_FF + 1, (int64)&ymmword_36C1990.m256_f32[3], (int)&s1, 256);
        if (!(uint32)result) {
            online_client_block_41b2ba0 = vector_7;
            online_client_block_41b2b80 = vector_6;
            online_client_block_41b2b60 = vector_5;
            online_client_block_41b2b40 = vector_4;
            online_client_block_41b2b20 = vector_3;
            online_client_block_41b2b00 = vector_2;
            online_client_block_41b2ae0 = vector_1;
            published_room_info = s1;
            room_info_published_at = arg_1;
        }
    }
    return result;
}

extern Vec256 ymmword_36C1990;

// Writes the changed list of nearby players into the menu's box.
int publish_realtime_players(void) {
    int64 value_1, value_3, value_5, i, value_8, value_14, value_16;
    uint8 value_2;
    int16 value_4, value_6, value_9;
    int128 wide_1;
    int value_7, value_15, result;
    bool value_10;
    char value_11, value_12, value_13;
    Vec128 vector_1;
    int64 *pointer_1;
    uint32 *pointer_2;
    uint32 *pointer_3;
    uint32 s[772];
    int64 *pointer_4;

    value_1 = 0;
    memset(s, 0, sizeof(s));
    value_2 = 0;
    do {
        if ((uint8)(LOW32(clock_sample_table[value_1 + 46497]) - 1) < (uint8)(value_2 - 1))
            value_2 = clock_sample_table[value_1 + 46497];
        value_1 += 5;
    } while (value_1 != 320);
    value_3 = 0;
    value_16 = 0;
    do {
        value_6 = LOW8(clock_sample_table[5 * value_3 + 46497]);
        if (LOW8(clock_sample_table[5 * value_3 + 46497])) {
            pointer_4 = &clock_sample_table[5 * value_3 + 46497];
            pthread_mutex_lock(&online_state_lock);
            value_7 = 0xFFFFFF;
            for (i = 104; i != 526440; i += 16448) {
                if (*(uint16 *)((char *)&online_state_lock + i - 8) == value_6)
                    value_7 = *(uint32 *)((char *)&online_state_lock + i);
            }
            value_8 = 12 * (uint32)(uint8)value_16;
            pthread_mutex_unlock(&online_state_lock);
            pointer_1 = pointer_4;
            value_9 = *(uint8 *)pointer_4;
            value_10 = (uint8)value_9 == (uint8)realtime_session_state;
            LOW8(s[value_8 + 4]) = value_9;
            value_11 = (2 * value_10) | (4 * ((uint8)value_9 == value_2));
            value_12 = 8 * ((uint8)value_9 == (uint8)realtime_local_slot);
            if (!realtime_player_count)
                value_12 = 0;
            value_10 = *((uint8 *)pointer_1 + 3) == 0;
            BYTE1(s[value_8 + 4]) = value_11 | value_12 | 1;
            if (value_10)
                value_13 = 0;
            else
                value_13 = *((uint8 *)pointer_1 + 1);
            pointer_2 = &s[value_8 + 4];
            vector_1 = (Vec128)(uint64)pointer_1[1];
            *((uint8 *)pointer_2 + 2) = value_13;
            pointer_3 = &s[value_8 + 4];
            *((uint8 *)pointer_2 + 3) = *((uint8 *)pointer_1 + 2);
            *((uint8 *)pointer_2 + 4) = *((uint8 *)pointer_1 + 4);
            *((uint64 *)pointer_2 + 1) = v_shufps(vector_1, vector_1, 225).m128_u64[0];
            *((uint8 *)pointer_2 + 5) = BYTE2(value_7);
            *((uint8 *)pointer_2 + 6) = BYTE1(value_7);
            *((uint8 *)pointer_2 + 7) = value_7;
            value_4 = -1;
            if ((uint8)value_9 != 0 && session_member_count > 0) {
                value_14 = 0;
                while (*(uint16 *)((char *)&session_member_slots + value_14) != value_9) {
                    value_14 += 32;
                    if (32LL * (uint32)session_member_count == value_14)
                        goto LABEL_7;
                }
                value_4 = *(uint16 *)((char *)&session_member_slots + value_14 + 2);
            }
        LABEL_7:
            wide_1 = *((uint128 *)pointer_1 + 1);
            value_5 = value_16;
            *((uint16 *)pointer_3 + 8) = value_4;
            LOW8(value_5) = value_5 + 1;
            AT(uint64, pointer_3, 9) = pointer_1[4];
            value_16 = value_5;
            AT(uint128, pointer_3, 5) = wide_1;
            *((uint8 *)pointer_3 + 43) = 0;
        }
        ++value_3;
    } while (value_3 != 64);
    value_15 = online_client_int_41b2bd0;
    LOW8(s[1]) = value_16;
    s[2] = online_client_int_41b2bd0;
    result = memcmp(&s[1], &online_client_data_41b2bcc, 0xC0Cu);
    if (result) {
        s[2] = value_15 + 1;
        result = write_menu_versioned_block((char *)0x2FELL + 2, (int64)&ymmword_36C1990.m256_f32[4], (int)s, 3088);
        if (!result)
            return (uint32)memcpy(&online_client_data_41b2bc8, s, 0xC10u);
    }
    return result;
}

extern Vec256 ymmword_36C1970;

// Writes a block with an odd and even version number around it.
int64 write_menu_versioned_block(void *pointer_1, int64 arg_1, int arg_2, int64 arg_3) {
    uint32 value_1;
    int value_2, game_memory_direct, value_5, game_memory_direct_2, value_6;
    int64 value_3, text;
    uint64 value_4;
    char *text_1;
    char *text_2;
    char *text_3;
    uint32 buffer_1[11];

    value_1 = -1;
    value_6 = *(uint32 *)arg_1 | 1;
    buffer_1[0] = value_6 + 1;
    if (!*(uint64 *)ymmword_36C1970.m256_f32)
        return value_1;
    text_1 = (char *)pointer_1 + *(uint64 *)ymmword_36C1970.m256_f32;
    value_2 = arg_3;
    value_3 = *(uint64 *)&arg_2;
    if (!(uint32)is_realtime_box_write_allowed((uint64)pointer_1 + *(uint64 *)ymmword_36C1970.m256_f32, 4u)) {
    LABEL_17:
        if (HIGH32(realtime_box_sequence)++)
            return value_1;
        goto LABEL_18;
    }
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct(text_1, &value_6, 4u, 1))
            return value_1;
    } else if ((uint32)write_game_memory((void *)pid, (uint32)text_1, &value_6, 4)) {
        return value_1;
    }
    value_4 = (uint32)(value_2 - 4);
    text_2 = (char *)pointer_1 + *(uint64 *)ymmword_36C1970.m256_f32 + 4;
    if (!(uint32)is_realtime_box_write_allowed(text_2, value_4)) {
        value_5 = HIGH32(realtime_box_sequence);
        value_1 = -1;
        ++HIGH32(realtime_box_sequence);
        if (value_5)
            return value_1;
    LABEL_18:
        log_printf("rv: write refused 0x%lx +%u");
        return value_1;
    }
    text = value_3 + 4;
    if (is_direct_memory_access_enabled)
        game_memory_direct = copy_game_memory_direct(text_2, text, value_4, 1);
    else
        game_memory_direct = write_game_memory((void *)pid, (uint32)text_2, text, (uint32)value_4);
    value_1 = -1;
    if (!game_memory_direct) {
        text_3 = (char *)pointer_1 + *(uint64 *)ymmword_36C1970.m256_f32;
        if ((uint32)is_realtime_box_write_allowed((uint64)pointer_1 + *(uint64 *)ymmword_36C1970.m256_f32, 4u)) {
            if (is_direct_memory_access_enabled)
                game_memory_direct_2 = copy_game_memory_direct(text_3, buffer_1, 4u, 1);
            else
                game_memory_direct_2 = write_game_memory((void *)pid, (uint32)text_3, buffer_1, 4);
            if (!game_memory_direct_2) {
                value_1 = 0;
                *(uint32 *)arg_1 = buffer_1[0];
            }
            return value_1;
        }
        goto LABEL_17;
    }
    return value_1;
}

extern Vec256 ymmword_36C1970;

// Reads a block from the menu's box only if it changed and is complete.
int64 read_menu_versioned_block(void *pointer_1, int arg_1, int64 arg_2) {
    int value_1, game_memory, current_game_memory, value_3;
    int64 result;
    uint32 value_2;
    char *text_1;
    char *text_2;
    uint64 buffer_1[5];

    if (!*(uint64 *)ymmword_36C1970.m256_f32)
        return 0xFFFFFFFFLL;
    buffer_1[0] = *(uint64 *)ymmword_36C1970.m256_f32;
    text_1 = (char *)pointer_1 + *(uint64 *)ymmword_36C1970.m256_f32;
    value_1 = arg_2;
    if (!is_direct_memory_access_enabled) {
        if (!(uint32)read_game_memory((void *)pid, (uint32)text_1, (int64)buffer_1 + 4, 4))
            goto LABEL_7;
        return 0xFFFFFFFFLL;
    }
    if ((uint32)copy_game_memory_direct(text_1, (int64)buffer_1 + 4, 4u, 0))
        return 0xFFFFFFFFLL;
LABEL_7:
    result = 0;
    if ((buffer_1[0] & 0x100000000LL) != 0)
        return result;
    value_2 = value_1 - 4;
    if (is_direct_memory_access_enabled) {
        if ((uint32)copy_game_memory_direct((uint64)pointer_1 + *(uint64 *)ymmword_36C1970.m256_f32 + 4, *(uint64 *)&arg_1 + 4LL, value_2,
                                            0))
            return 0xFFFFFFFFLL;
    } else if ((uint32)read_game_memory((void *)pid, (int)pointer_1 + LOW32(ymmword_36C1970.m256_f32[0]) + 4, *(uint64 *)&arg_1 + 4LL,
                                        value_2)) {
        return 0xFFFFFFFFLL;
    }
    text_2 = (char *)pointer_1 + *(uint64 *)ymmword_36C1970.m256_f32;
    if (is_direct_memory_access_enabled)
        game_memory = copy_game_memory_direct(text_2, buffer_1, 4u, 0);
    else
        game_memory = read_game_memory((void *)pid, (uint32)text_2, buffer_1, 4);
    current_game_memory = game_memory;
    result = 0xFFFFFFFFLL;
    if (!current_game_memory) {
        value_3 = HIGH32(buffer_1[0]);
        **(uint32 **)&arg_1 = HIGH32(buffer_1[0]);
        return value_3 == LOW32(buffer_1[0]);
    }
    return result;
}

// ============================================================================
//  Event Queues
// ============================================================================

// Probably: scans waiting reliable events and counts certain kinds up to a limit.
int64 check_reliable_queue_room(void) {
    int64 result, current_reliable_queue_head_2, value_3, value_6, value_7, value_8;
    int16 value_1, current_reliable_queue_tail;
    uint8 current_reliable_queue_head;
    int value_2;
    uint32 value_4, value_5, value_9;

    result = (uint16)reliable_next_sequence;
    if (!reliable_next_sequence)
        return result;
    value_1 = online_client_short_412070e;
    current_reliable_queue_head = reliable_queue_head;
    value_2 = 3409096;
    while (1) {
        current_reliable_queue_head_2 = current_reliable_queue_head;
        if (((16 * (reliable_queue_extra != 0)) | 8u) <= current_reliable_queue_head ||
            current_reliable_queue_head && (uint16)(value_1 - online_client_short_4121b5a) > 0x17u)
            return result;
        current_reliable_queue_tail = reliable_queue_tail;
        value_3 = 102LL * (uint16)reliable_queue_tail;
        value_4 = LOW8(clock_sample_table[value_3 + 1211]);
        if (value_4 <= 0x18) {
            if (_bittest(&value_2, value_4))
                goto LABEL_4;
            if (value_4 == 24)
                break;
        }
        if ((uint8)current_reliable_queue_head_2)
            goto LABEL_15;
    LABEL_4:
        reliable_next_sequence = result - 1;
        memmove(&reliable_queue_tail, &online_client_data_4121c76, 2 * (uint32)(uint16)(result - 1));
        current_reliable_queue_head = current_reliable_queue_head_2 + 1;
        *((uint16 *)&clock_sample_table[959] + current_reliable_queue_head_2 + 1) = current_reliable_queue_tail;
        *((uint8 *)&clock_sample_table[971] + current_reliable_queue_head_2 + 2) = 0;
        clock_sample_table[current_reliable_queue_head_2 + 975] = 0;
        online_client_short_412070e = value_1 + 1;
        reliable_queue_head = current_reliable_queue_head_2 + 1;
        *((uint16 *)&clock_sample_table[965] + current_reliable_queue_head_2 + 1) = value_1;
        ++online_client_long_4173bb0;
        ++value_1;
        result = (uint16)reliable_next_sequence;
        if (!reliable_next_sequence)
            return result;
    }
    if (!(uint8)current_reliable_queue_head_2 || (clock_sample_table[value_3 + 1212] & 0x8000) != 0)
        goto LABEL_4;
LABEL_15:
    value_5 = 0;
    value_6 = 0;
    while (2) {
        value_8 = 102LL * *((uint16 *)&clock_sample_table[959] + value_6 + 1);
        value_9 = LOW8(clock_sample_table[value_8 + 1211]);
        if (value_9 > 0x18)
            goto LABEL_16;
        LOW32(value_7) = 0;
        if (_bittest(&value_2, value_9))
            goto LABEL_17;
        if (value_9 != 24) {
        LABEL_16:
            LOW32(value_7) = 1;
            goto LABEL_17;
        }
        value_7 = (clock_sample_table[value_8 + 1212] & 0x8000) == 0;
    LABEL_17:
        value_5 += value_7;
        if (current_reliable_queue_head_2 != ++value_6)
            continue;
        break;
    }
    if (value_5 <= 7)
        goto LABEL_4;
    return result;
}

extern Vec256 ymmword_36C1990;
extern Vec256 ymmword_36C1970;

// Copies queued event records into the menu's ring in the game.
char flush_events_to_menu(double amount_1) {
    uint32 value_1, game_memory, value_8, value_11, value_14, value_16, value_19;
    int64 value_2, value_4, value_6, value_7, value_10, value_17, value_18, value_22;
    int value_3, value_9, value_13, value_15, game_memory_direct, value_23, value_24;
    uint64 value_5, current_outgoing_event_header, current_outgoing_event_header_2, value_12, value_20;
    float amount_2, amount_3;
    int16 current_outgoing_event_header_3, current_outgoing_event_header_4;
    char current_outgoing_event_type, value_21;
    char *current_realtime_event_ring_data;
    char dest[808];
    uint16 buffer_1[2];

    value_1 = HIGH32(realtime_event_ring_positions);
    value_2 = *(uint64 *)ymmword_36C1970.m256_f32;
    LOW8(game_memory) = HIGH32(realtime_event_ring_positions) != (uint32)realtime_event_ring_positions;
    if (HIGH32(realtime_event_ring_positions) != (uint32)realtime_event_ring_positions && *(uint64 *)ymmword_36C1970.m256_f32 != 0) {
        do {
            value_3 = ((int *)&realtime_event_ring_head)[0];
            value_22 = value_2;
            current_realtime_event_ring_data = (char *)realtime_event_ring_data;
            value_24 = ((int *)&realtime_event_ring_head)[0] - 1;
            value_4 = value_1 & (((int *)&realtime_event_ring_head)[0] - 1);
            value_5 = (uint32)(((int *)&realtime_event_ring_head)[0] - value_4);
            if ((uint32)value_5 >= 8)
                value_5 = 8;
            memcpy(&outgoing_event_header, (char *)realtime_event_ring_data + value_4, value_5);
            memcpy((char *)&outgoing_event_header + value_5, current_realtime_event_ring_data, (uint32)(8 - value_5));
            value_6 = value_24 & (value_1 + 8);
            current_outgoing_event_header = (uint16)outgoing_event_header;
            value_7 = (uint32)(value_3 - value_6);
            current_outgoing_event_header_4 = outgoing_event_header;
            value_8 = (uint16)outgoing_event_header - 8;
            if ((uint32)value_7 >= value_8)
                value_7 = value_8;
            ((void (*)(void *, char *, int64, double))0x56C4FE8LL)(&online_client_data_4416d38, &current_realtime_event_ring_data[value_6],
                                                                   value_7, amount_1);
            memcpy((char *)&outgoing_event_header + value_7 + 8, current_realtime_event_ring_data, value_8 - (uint32)value_7);
            LOW8(game_memory) = outgoing_event_type;
            value_9 = current_outgoing_event_header + 7;
            if (!outgoing_event_type)
                goto LABEL_50;
            if (value_8 > 0x328)
                goto LABEL_48;
            current_outgoing_event_header_2 = current_outgoing_event_header;
            current_outgoing_event_header_3 = current_outgoing_event_header_4;
            current_outgoing_event_type = outgoing_event_type;
            value_21 = online_client_byte_4416d33;
            amount_3 = ymmword_36C1970.m256_f32[5];
            memcpy(dest, &online_client_data_4416d38, value_8);
            if (!(uint32)is_menu_record_size_valid((uint16 *)&current_outgoing_event_header_3, 1))
                goto LABEL_48;
            amount_2 = ymmword_36C1970.m256_f32[2];
            value_10 = value_22;
            value_11 = value_9 & 0x7F8;
            if (LOW32(ymmword_36C1970.m256_f32[2]) < 0xC000 && LOW32(ymmword_36C1970.m256_f32[4]) < 0xC000 &&
                ((LOW8(ymmword_36C1970.m256_f32[2]) | LOW8(ymmword_36C1970.m256_f32[4])) & 7) == 0) {
                value_15 = LOW32(ymmword_36C1970.m256_f32[4]) - LOW32(ymmword_36C1970.m256_f32[2]) + 49152;
                if (LOW32(ymmword_36C1970.m256_f32[4]) > LOW32(ymmword_36C1970.m256_f32[2]))
                    value_15 = LOW32(ymmword_36C1970.m256_f32[4]) - LOW32(ymmword_36C1970.m256_f32[2]);
                value_16 = value_15 - 8;
                if (49152 - LOW32(ymmword_36C1970.m256_f32[2]) >= value_11) {
                    if (value_11 <= value_16) {
                        value_24 = value_9 & 0x7F8;
                        goto LABEL_41;
                    }
                } else if (value_11 + 49152 - LOW32(ymmword_36C1970.m256_f32[2]) <= value_16) {
                    goto LABEL_27;
                }
            }
            value_12 = value_22 + 83776;
            if (is_direct_memory_access_enabled) {
                game_memory = copy_game_memory_direct(value_12, (int64)&ymmword_36C1970.m256_f32[4], 4u, 0);
                if (game_memory)
                    goto LABEL_48;
            } else {
                game_memory = read_game_memory((void *)pid, value_12, (int64)&ymmword_36C1970.m256_f32[4], 4);
                if (game_memory)
                    goto LABEL_48;
            }
            amount_2 = ymmword_36C1970.m256_f32[2];
            if (LOW32(ymmword_36C1970.m256_f32[2]) > 0xBFFF ||
                (LOW8(game_memory) = LOW8(ymmword_36C1970.m256_f32[4]), LOW32(ymmword_36C1970.m256_f32[4]) > 0xBFFF) ||
                ((LOW8(ymmword_36C1970.m256_f32[2]) | LOW8(ymmword_36C1970.m256_f32[4])) & 7) != 0) {
            LABEL_56:
                ++LOW32(ymmword_36C1990.m256_f32[7]);
                value_2 = *(uint64 *)ymmword_36C1970.m256_f32;
                break;
            }
            value_13 = LOW32(ymmword_36C1970.m256_f32[4]) - LOW32(ymmword_36C1970.m256_f32[2]) + 49152;
            if (LOW32(ymmword_36C1970.m256_f32[4]) > LOW32(ymmword_36C1970.m256_f32[2]))
                value_13 = LOW32(ymmword_36C1970.m256_f32[4]) - LOW32(ymmword_36C1970.m256_f32[2]);
            value_14 = value_13 - 8;
            game_memory = 49152 - LOW32(ymmword_36C1970.m256_f32[2]);
            if (49152 - LOW32(ymmword_36C1970.m256_f32[2]) >= value_11) {
                if (value_11 > value_14)
                    goto LABEL_56;
                value_10 = *(uint64 *)ymmword_36C1970.m256_f32;
                value_24 = value_9 & 0x7F8;
                goto LABEL_41;
            }
            game_memory += value_11;
            if (game_memory > value_14)
                goto LABEL_56;
            value_10 = *(uint64 *)ymmword_36C1970.m256_f32;
        LABEL_27:
            if (amount_2 != 0.0) {
                value_17 = value_10 + LOW32(amount_2) + 83840;
                buffer_1[0] = -16384 - LOW16(amount_2);
                buffer_1[1] = 0;
                value_23 = 0;
                if (!(uint32)is_realtime_box_write_allowed(value_17, 8u)) {
                    if (!HIGH32(realtime_box_sequence)++)
                        log_printf("rv: write refused 0x%lx +%u", LOW32(amount_2) + 83840LL, 8);
                    goto LABEL_48;
                }
                if (is_direct_memory_access_enabled) {
                    if ((uint32)copy_game_memory_direct(value_17, buffer_1, 8u, 1))
                        goto LABEL_48;
                } else if ((uint32)write_game_memory((void *)pid, value_17, buffer_1, 8)) {
                    goto LABEL_48;
                }
                value_10 = *(uint64 *)ymmword_36C1970.m256_f32;
            }
            value_24 = value_9 & 0x7F8;
            amount_2 = 0.0;
        LABEL_41:
            value_18 = value_10 + LOW32(amount_2) + 83840;
            if ((uint32)is_realtime_box_write_allowed(value_18, current_outgoing_event_header_2)) {
                if (is_direct_memory_access_enabled)
                    game_memory_direct =
                        copy_game_memory_direct(value_18, &current_outgoing_event_header_3, current_outgoing_event_header_2, 1);
                else
                    game_memory_direct =
                        write_game_memory((void *)pid, value_18, &current_outgoing_event_header_3, (uint32)current_outgoing_event_header_2);
                if (!game_memory_direct) {
                    value_19 = value_24 + LOW32(amount_2);
                    game_memory = value_19 - 49152;
                    if (value_19 < 0xC000)
                        game_memory = value_19;
                    *(uint64 *)&menu_event_totals = menu_event_totals + 1;
                    LOW32(ymmword_36C1970.m256_f32[2]) = game_memory;
                    LOW8(game_memory) = outgoing_event_type;
                    ++LOW32(ymmword_36C1970.m256_f32[5]);
                    --((int *)&realtime_event_ring_head)[(uint8)outgoing_event_type + 4];
                    goto LABEL_50;
                }
            } else if (!HIGH32(realtime_box_sequence)++) {
                log_printf("rv: write refused 0x%lx +%u", LOW32(amount_2) + 83840LL, (uint32)current_outgoing_event_header_2);
            }
        LABEL_48:
            LOW8(game_memory) = outgoing_event_type;
            if (outgoing_event_type) {
                --((int *)&realtime_event_ring_head)[(uint8)outgoing_event_type + 4];
                ++realtime_dropped_event_count;
            }
        LABEL_50:
            value_1 = HIGH32(realtime_event_ring_positions) + (value_9 & 0xFFFFFFF8);
            value_2 = *(uint64 *)ymmword_36C1970.m256_f32;
            HIGH32(realtime_event_ring_positions) = value_1;
        } while (value_1 != (uint32)realtime_event_ring_positions && *(uint64 *)ymmword_36C1970.m256_f32);
    }
    if (value_2) {
        LOW8(game_memory) = LOW8(ymmword_36C1970.m256_f32[2]);
        if (LOW32(ymmword_36C1970.m256_f32[2]) != LOW32(ymmword_36C1970.m256_f32[3])) {
            value_20 = value_2 + 83712;
            if ((uint32)is_realtime_box_write_allowed(value_20, 4u)) {
                if (is_direct_memory_access_enabled) {
                    game_memory = copy_game_memory_direct(value_20, (int64)&ymmword_36C1970.m256_f32[2], 4u, 1);
                    if (game_memory)
                        return game_memory;
                } else {
                    game_memory = write_game_memory((void *)pid, value_20, (int64)&ymmword_36C1970.m256_f32[2], 4);
                    if (game_memory)
                        return game_memory;
                }
                LOW8(game_memory) = LOW8(ymmword_36C1970.m256_f32[2]);
                ymmword_36C1970.m256_f32[3] = ymmword_36C1970.m256_f32[2];
            } else {
                game_memory = HIGH32(realtime_box_sequence)++;
                if (!game_memory)
                    LOW8(game_memory) = log_printf("rv: write refused 0x%lx +%u", 83712, 4);
            }
        }
    }
    return game_memory;
}

// Takes the menu's outgoing records and handles them by type.
int64 read_menu_event_ring(uint32 arg_1, int arg_2) {
    int current_menu_event_read_position, value_1, value_2, current_menu_event_read_position_2, value_18, value_20;
    int64 result, value_4, current_incoming_event_header, value_14, value_16, current_incoming_event_header_2, value_19;
    uint64 value_3, value_6, value_8, value_10, value_15, value_17;
    uint32 value_5, value_7, value_13, value_21, value_22;
    uint16 value_9;
    uint8 value_11, value_12;
    char *current_menu_event_ring_data;
    char *text_1;
    char *text_2;
    char *current_menu_event_ring_data_2;
    char *text_3;
    char *text_4;
    char *text_5;
    char *current_menu_event_ring_data_3;
    uint64 s[102];
    char *text_6;

    current_menu_event_read_position = menu_event_read_position;
    value_18 = arg_2;
    value_21 = arg_1;
    value_19 = HIGH32(menu_event_read_position);
    if (HIGH32(menu_event_read_position) == (uint32)menu_event_read_position)
        return 0;
    value_16 = value_21;
    result = 0;
    while (1) {
        if (!menu_event_ring_header[value_16 + 4])
            goto LABEL_41;
        current_menu_event_read_position_2 = current_menu_event_read_position;
        value_1 = menu_event_ring_header[0];
        value_2 = value_19;
        value_22 = result;
        current_menu_event_ring_data = (char *)menu_event_ring_data;
        value_20 = menu_event_ring_header[0] - 1;
        text_1 = (char *)((uint32)value_19 & (menu_event_ring_header[0] - 1));
        value_3 = (uint32)(menu_event_ring_header[0] - (uint32)text_1);
        text_6 = text_1;
        if ((uint32)value_3 >= 8)
            value_3 = 8;
        memcpy(&incoming_event_header, &text_1[(uint64)menu_event_ring_data], value_3);
        value_17 = (uint32)(8 - value_3);
        ((void (*)(char *, char *))0x56C4FE8LL)((char *)&incoming_event_header + value_3, current_menu_event_ring_data);
        value_4 = value_20 & (uint32)(value_2 + 8);
        current_incoming_event_header = (uint16)incoming_event_header;
        value_5 = (uint16)incoming_event_header - 8;
        value_6 = (uint32)(value_1 - value_4);
        if ((uint32)value_6 >= value_5)
            value_6 = value_5;
        memcpy(&incoming_event_body, &current_menu_event_ring_data[value_4], value_6);
        value_7 = value_5 - value_6;
        text_2 = (char *)&incoming_event_header + value_6 + 8;
        current_menu_event_ring_data_2 = current_menu_event_ring_data;
        memcpy(text_2, current_menu_event_ring_data, value_7);
        if (online_client_byte_4417432 == (uint8)value_21)
            break;
        result = value_22;
        current_menu_event_read_position = current_menu_event_read_position_2;
    LABEL_37:
        value_19 = (((uint32)current_incoming_event_header + 7) & 0xFFFFFFF8) + (uint32)value_19;
        if ((uint32)value_19 == current_menu_event_read_position || (int)result >= value_18)
            goto LABEL_41;
    }
    memset(s, 0, sizeof(s));
    current_incoming_event_header_2 = current_incoming_event_header;
    switch ((char)value_21) {
    case 13:
        LOW8(s[0]) = 13;
        text_3 = (char *)&s[1] + 4;
        LOW16(s[1]) = incoming_event_body;
        BYTE2(s[1]) = BYTE2(incoming_event_body);
        value_8 = 8 * (uint32)BYTE2(incoming_event_body);
        goto LABEL_27;
    case 14:
        LOW8(s[0]) = 14;
        LOW16(s[1]) = incoming_event_body;
        BYTE2(s[1]) = BYTE2(incoming_event_body);
        goto LABEL_28;
    case 16:
        LOW8(s[0]) = 16;
        *(uint64 *)((char *)&s[1] + 2) = incoming_event_body;
        goto LABEL_28;
    case 17:
        LOW8(s[0]) = 17;
        LOW16(s[1]) = incoming_event_body;
        HIGH32(s[1]) = HIGH32(incoming_event_body);
        LOW16(s[2]) = WORD1(incoming_event_body);
        BYTE2(s[2]) = online_client_int_4417440;
        goto LABEL_28;
    case 19:
        LOW8(s[0]) = 19;
        text_3 = (char *)&s[2];
        WORD1(s[1]) = incoming_event_body;
        value_11 = BYTE2(incoming_event_body);
        if (WORD1(incoming_event_body) >= 0xC9u)
            value_11 = -56;
        BYTE4(s[1]) = value_11;
        value_8 = 4 * (uint32)value_11;
        goto LABEL_27;
    case 20:
        LOW8(s[0]) = 20;
        HIGH32(s[1]) = incoming_event_body;
        LOW32(s[3]) = online_client_int_4417444;
        s[2] = *(int64 *)((char *)&incoming_event_body + 4);
        BYTE4(s[3]) = online_client_byte_4417448;
        goto LABEL_28;
    case 22:
        if (!HIGH8(realtime_room_flags))
            goto LABEL_21;
        LOW8(s[0]) = 22;
        *(uint16 *)((char *)&s[1] + 1) = online_client_int_4417444;
        *(uint64 *)((char *)&s[1] + 4) = incoming_event_body;
        HIGH32(s[2]) = online_client_int_4417440;
        goto LABEL_28;
    case 24:
        if (!is_realtime_room_owner)
            goto LABEL_21;
        LOW8(s[0]) = 24;
        text_3 = (char *)&s[1] + 6;
        *(uint16 *)((char *)&s[1] + 1) = incoming_event_body;
        value_9 = WORD1(incoming_event_body);
        if (WORD1(incoming_event_body) >= 0x1E0u)
            value_9 = 480;
        WORD2(s[1]) = value_9;
        value_8 = value_9;
    LABEL_27:
        memcpy(text_3, (char *)&incoming_event_body + 4, value_8);
    LABEL_28:
        if (!(uint32)queue_reliable_event(s)) {
            current_menu_event_ring_data_2 = (char *)menu_event_ring_data;
            text_4 = (char *)((uint32)value_19 & (menu_event_ring_header[0] - 1));
            value_3 = (uint32)(menu_event_ring_header[0] - (uint32)text_4);
            if ((uint32)value_3 >= 8)
                value_3 = 8;
            value_10 = (uint32)(8 - value_3);
        LABEL_32:
            text_6 = &text_4[(uint64)current_menu_event_ring_data_2];
            memcpy(s, &text_4[(uint64)current_menu_event_ring_data_2], value_3);
            memcpy((char *)s + value_3, current_menu_event_ring_data_2, value_10);
            value_12 = BYTE2(s[0]);
            if (BYTE2(s[0])) {
                text_5 = text_6;
                BYTE2(s[0]) = 0;
                if (value_12 >= 0x50u)
                    value_12 = 0;
                --menu_event_ring_header[value_12 + 4];
                memcpy(text_5, s, value_3);
                memcpy(menu_event_ring_data, (char *)s + value_3, value_10);
            }
            ++*((uint64 *)&menu_event_totals + 1);
            current_menu_event_read_position = menu_event_read_position;
            LOW32(current_incoming_event_header) = current_incoming_event_header_2;
            result = value_22 + 1;
            goto LABEL_37;
        }
        current_menu_event_read_position = menu_event_read_position;
        result = value_22;
    LABEL_41:
        value_13 = HIGH32(menu_event_read_position);
        if (HIGH32(menu_event_read_position) != current_menu_event_read_position) {
            value_22 = result;
            current_menu_event_ring_data_3 = (char *)menu_event_ring_data;
            value_19 = (uint32)menu_event_ring_header[0];
            value_20 = menu_event_ring_header[0] - 1;
            do {
                value_14 = value_20 & value_13;
                value_15 = (uint32)(value_19 - value_14);
                if ((uint32)value_15 >= 8)
                    value_15 = 8;
                memcpy(s, &current_menu_event_ring_data_3[value_14], value_15);
                memcpy((char *)s + value_15, current_menu_event_ring_data_3, (uint32)(8 - value_15));
                if (BYTE2(s[0]))
                    break;
                value_13 += (LOW16(s[0]) + 7) & 0xFFFFFFF8;
                HIGH32(menu_event_read_position) = value_13;
            } while (value_13 != current_menu_event_read_position);
            return value_22;
        }
        return result;
    default:
    LABEL_21:
        text_4 = text_6;
        value_10 = value_17;
        goto LABEL_32;
    }
}

// Stores an event in the queue of events that must arrive.
int64 queue_reliable_event(uint8 *src) {
    int16 current_reliable_queue_free_count, current_reliable_next_sequence;
    int64 value_1, value_3, value_6, value_8, value_9;
    uint32 value_2, value_7;
    int value_4, value_5;
    int128 wide_1;

    current_reliable_queue_free_count = reliable_queue_free_count;
    if (reliable_queue_free_count) {
        --reliable_queue_free_count;
        value_1 = *((uint16 *)&clock_sample_table[1070] + (uint16)(current_reliable_queue_free_count - 1) + 2);
        memcpy(&clock_sample_table[102 * value_1 + 1211], src, 0x330u);
        value_9 = 0;
        wide_1 = 0u;
        encode_realtime_event(&wide_1, src);
        *((uint16 *)&clock_sample_table[1140] + value_1 + 2) = value_9 + 4;
        current_reliable_next_sequence = reliable_next_sequence;
        value_2 = *src;
        LOW32(value_3) = (uint16)reliable_next_sequence;
        if (value_2 <= 0x18) {
            value_4 = 3409096;
            if (_bittest(&value_4, value_2) || (LOW32(value_3) = (uint16)reliable_next_sequence, value_2 == 24) &&
                                                   (LOW32(value_3) = (uint16)reliable_next_sequence, (src[9] & 0x80u) != 0)) {
                if (reliable_next_sequence) {
                    value_3 = 0;
                    value_5 = 3409096;
                    while (1) {
                        value_6 = 102LL * *((uint16 *)&clock_sample_table[1000] + value_3 + 2);
                        value_7 = LOW8(clock_sample_table[value_6 + 1211]);
                        if (value_7 > 0x18 ||
                            !_bittest(&value_5, value_7) && (value_7 != 24 || (clock_sample_table[value_6 + 1212] & 0x8000) == 0))
                            break;
                        if ((uint16)reliable_next_sequence == ++value_3) {
                            LOW32(value_3) = (uint16)reliable_next_sequence;
                            break;
                        }
                    }
                } else {
                    LOW32(value_3) = 0;
                }
            }
        }
        value_8 = (uint32)value_3;
        memmove((char *)&clock_sample_table[1000] + 2 * (uint32)value_3 + 6, (char *)&clock_sample_table[1000] + 2 * (uint32)value_3 + 4,
                2 * ((uint16)reliable_next_sequence - (int64)(int)value_3));
        *((uint16 *)&clock_sample_table[1000] + value_8 + 2) = value_1;
        reliable_next_sequence = current_reliable_next_sequence + 1;
        check_reliable_queue_room();
        return 0;
    } else {
        ++online_client_long_4173bc8;
        return 0xFFFFFFFFLL;
    }
}

// ============================================================================
//  Shared Ring
// ============================================================================

// Reads records of one type from a ring buffer and hands each to a handler.
uint64 drain_shared_ring(void **pointer_1, uint32 arg_1, uint32 (*pointer_2)(int16 *, int64), int64 arg_2, int arg_3) {
    uint64 result, value_3, value_6, value_9, value_12, value_15;
    int value_1, current_drained_record_header, value_7, value_14, value_16, value_17, value_18;
    int64 value_2, value_5, value_8, value_11;
    uint32 value_4, value_10;
    char value_13;
    uint16 dest;
    uint8 value_19;
    void **pointer_3;
    char *text_1;
    char *text_2;
    char *text_3;
    void *src;

    result = *((uint32 *)pointer_1 + 2);
    value_1 = *((uint32 *)pointer_1 + 1);
    value_17 = result;
    if ((uint32)result != value_1) {
        result = arg_1;
        pointer_3 = pointer_1;
        value_15 = arg_1;
        if (*((uint32 *)pointer_1 + arg_1 + 4)) {
            value_14 = 0;
            value_13 = arg_1;
            do {
                value_2 = value_17 & (uint32)(*(uint32 *)pointer_3 - 1);
                value_3 = (uint32)(*(uint32 *)pointer_3 - value_2);
                if ((uint32)value_3 >= 8)
                    value_3 = 8;
                memcpy(&drained_record_header, (char *)pointer_3[42] + value_2, value_3);
                memcpy((char *)&drained_record_header + value_3, pointer_3[42], (uint32)(8 - value_3));
                current_drained_record_header = (uint16)drained_record_header;
                value_4 = (uint16)drained_record_header - 8;
                value_5 = (value_17 + 8) & (uint32)(*(uint32 *)pointer_3 - 1);
                value_6 = (uint32)(*(uint32 *)pointer_3 - value_5);
                if ((uint32)value_6 >= value_4)
                    value_6 = value_4;
                memcpy(&online_client_data_42b4e58, (char *)pointer_3[42] + value_5, value_6);
                memcpy((char *)&drained_record_header + value_6 + 8, pointer_3[42], value_4 - (uint32)value_6);
                if (online_client_byte_42b4e52 == value_13 && (!pointer_2 || pointer_2(&drained_record_header, arg_2))) {
                    value_7 = *(uint32 *)pointer_3;
                    text_1 = (char *)pointer_3[42];
                    value_8 = value_17 & (uint32)(*(uint32 *)pointer_3 - 1);
                    src = text_1;
                    value_9 = (uint32)(value_7 - value_8);
                    if ((uint32)value_9 >= 8)
                        value_9 = 8;
                    text_2 = &text_1[value_8];
                    memcpy(&dest, text_2, value_9);
                    memcpy((char *)&dest + value_9, src, (uint32)(8 - value_9));
                    result = value_19;
                    if (value_19) {
                        if (value_19 >= 0x50u)
                            LOW8(result) = 0;
                        --*((uint32 *)pointer_1 + (uint8)result + 4);
                        value_19 = 0;
                        memcpy(text_2, &dest, value_9);
                        result = (uint64)memcpy(pointer_1[42], (char *)&dest + value_9, (uint32)(8 - value_9));
                    }
                    if (arg_3) {
                        pointer_3 = pointer_1;
                        value_1 = *((uint32 *)pointer_1 + 1);
                        break;
                    }
                    ++value_14;
                    pointer_3 = pointer_1;
                }
                result = ((current_drained_record_header + 7) & 0xFFFFFFF8) + value_17;
                value_1 = *((uint32 *)pointer_3 + 1);
                value_17 = result;
                if ((uint32)result == value_1) {
                    value_1 = result;
                    break;
                }
                result = value_15;
            } while (*((uint32 *)pointer_3 + value_15 + 4));
        }
        value_10 = *((uint32 *)pointer_3 + 2);
        if (value_10 != value_1) {
            text_3 = (char *)pointer_3[42];
            value_16 = *(uint32 *)pointer_3;
            value_18 = *(uint32 *)pointer_3 - 1;
            do {
                value_11 = value_18 & value_10;
                value_12 = (uint32)(value_16 - value_11);
                if ((uint32)value_12 >= 8)
                    value_12 = 8;
                memcpy(&dest, &text_3[value_11], value_12);
                result = (uint64)memcpy((char *)&dest + value_12, text_3, (uint32)(8 - value_12));
                if (value_19)
                    break;
                result = (dest + 7) & 0xFFFFFFF8;
                value_10 += result;
                *((uint32 *)pointer_1 + 2) = value_10;
            } while (value_10 != value_1);
        }
    }
    return result;
}

// Appends a typed record to the ring shared with the menu.
uint64 push_shared_ring_record(void *pointer_1, uint32 arg_1, int64 arg_2, int64 arg_3) {
    char value_1, value_4, value_8, value_14, value_15;
    uint32 value_2, value_5, value_9;
    uint8 value_3;
    int64 value_6, value_7, value_10, value_12;
    uint64 result, value_11, value_13;
    int16 src;
    int value_16;
    int64 (*current_match_record_type_and_slot)(void *, int64);
    uint8 *pointer_2;
    char *text_1;
    void *pointer_3;
    uint8 buffer_1[3];
    uint8 buffer_2[2];
    uint8 buffer_3[2];
    char buffer_4[41];

    value_1 = arg_1;
    value_2 = arg_3;
    value_3 = (uint8)pointer_1;
    pointer_3 = (void *)arg_2;
    buffer_4[0] = arg_1;
    value_4 = 1;
    switch ((int)pointer_1) {
    case 6:
    case 7:
    case 14:
    case 18:
        value_5 = 64;
        goto LABEL_14;
    case 9:
    case 12:
    case 15:
        value_6 = (uint8)pointer_1;
        current_match_record_type_and_slot = 0;
        pointer_2 = 0;
        value_7 = 0;
        goto LABEL_18;
    case 10:
    case 21:
        drain_shared_ring(realtime_event_ring_head, (uint8)pointer_1, match_record_type, buffer_4, 1);
        value_1 = buffer_4[0];
        goto LABEL_19;
    case 13:
        drain_shared_ring(realtime_event_ring_head, 13, match_record_key, pointer_3, 1);
        value_5 = 128;
        goto LABEL_10;
    case 16:
    case 17:
        goto LABEL_13;
    case 19:
        buffer_1[0] = arg_1;
        buffer_1[1] = *(uint8 *)pointer_3;
        buffer_1[2] = *((uint8 *)pointer_3 + 1);
        drain_shared_ring(realtime_event_ring_head, 19, match_record_type_and_key, buffer_1, 1);
    LABEL_13:
        value_5 = 256;
        goto LABEL_14;
    case 20:
        value_5 = 2048;
        goto LABEL_14;
    case 22:
        buffer_2[0] = arg_1;
        current_match_record_type_and_slot = match_record_type_and_slot;
        pointer_2 = buffer_2;
        value_6 = 22;
        buffer_2[1] = *((uint8 *)pointer_3 + 12);
        goto LABEL_17;
    case 24:
        value_5 = 1024;
        value_8 = *(uint8 *)pointer_3;
        if (*(char *)pointer_3 >= 0) {
            buffer_3[0] = arg_1;
            buffer_3[1] = value_8;
            drain_shared_ring(realtime_event_ring_head, 24, match_record_type_and_index, buffer_3, 1);
        }
        goto LABEL_10;
    case 67:
        value_5 = 16;
    LABEL_10:
        value_4 = 0;
    LABEL_14:
        value_6 = (uint8)pointer_1;
        result = (uint64)realtime_event_ring_head;
        if (((int *)&realtime_event_ring_head)[(uint8)pointer_1 + 4] < value_5)
            goto LABEL_19;
        if (value_4)
            goto LABEL_21;
        current_match_record_type_and_slot = 0;
        pointer_2 = 0;
    LABEL_17:
        value_7 = 1;
    LABEL_18:
        drain_shared_ring(realtime_event_ring_head, value_6, current_match_record_type_and_slot, pointer_2, value_7);
    LABEL_19:
        result = value_2 + 8;
        src = value_2 + 8;
        value_14 = (char)pointer_1;
        value_15 = value_1;
        value_16 = 0;
        if (value_2 > 0x328 ||
            (result = (uint32)realtime_event_ring_positions, value_9 = (value_2 + 15) & 0xFFFF8,
             HIGH32(realtime_event_ring_positions) + ((int *)&realtime_event_ring_head)[0] - (int)realtime_event_ring_positions <
                 value_9)) {
        LABEL_21:
            ++realtime_dropped_event_count;
        } else {
            value_10 = (uint32)realtime_event_ring_positions & (((int *)&realtime_event_ring_head)[0] - 1);
            value_11 = (uint32)(((int *)&realtime_event_ring_head)[0] - value_10);
            if ((uint32)value_11 >= 8)
                value_11 = 8;
            memcpy((char *)realtime_event_ring_data + value_10, &src, value_11);
            memcpy(realtime_event_ring_data, (char *)&src + value_11, (uint32)(8 - value_11));
            text_1 = (char *)pointer_3;
            value_12 = ((uint32)realtime_event_ring_positions + 8) & (uint32)(((int *)&realtime_event_ring_head)[0] - 1);
            value_13 = (uint32)(((int *)&realtime_event_ring_head)[0] - value_12);
            if ((uint32)value_13 >= value_2)
                value_13 = value_2;
            memcpy((char *)realtime_event_ring_data + value_12, pointer_3, value_13);
            memcpy(realtime_event_ring_data, &text_1[value_13], value_2 - (uint32)value_13);
            result = value_3;
            LOW32(realtime_event_ring_positions) = value_9 + realtime_event_ring_positions;
            ++((int *)&realtime_event_ring_head)[value_3 + 4];
        }
        return result;
    default:
        goto LABEL_19;
    }
}

// Ring match callback comparing a type byte and a 16 bit key.
int64 match_record_type_and_key(int64 arg_1, int64 arg_2) {
    int64 result;

    result = 0;
    if (AT(uint8, arg_1, 3) == *(uint8 *)arg_2)
        return AT(uint16, arg_2, 1) == AT(uint16, arg_1, 8);
    return result;
}

// Ring match callback comparing a 16 bit key.
int64 match_record_key(void *pointer_1, int64 arg_1) {
    return *((uint16 *)pointer_1 + 4) == *(uint16 *)arg_1;
}

// Ring match callback comparing a type byte.
int64 match_record_type(void *pointer_1, int64 arg_1) {
    return *((uint8 *)pointer_1 + 3) == *(uint8 *)arg_1;
}

// Ring match callback comparing a type byte and the byte at offset 20.
int64 match_record_type_and_slot(void *pointer_1, int64 arg_1) {
    int64 result;

    result = 0;
    if (*((uint8 *)pointer_1 + 3) == *(uint8 *)arg_1)
        return *((uint8 *)pointer_1 + 20) == AT(uint8, arg_1, 1);
    return result;
}

// Ring match callback comparing a type byte and the byte at offset 8.
int64 match_record_type_and_index(void *pointer_1, int64 arg_1) {
    int64 result;

    result = 0;
    if (*((uint8 *)pointer_1 + 3) == *(uint8 *)arg_1)
        return *((uint8 *)pointer_1 + 8) == AT(uint8, arg_1, 1);
    return result;
}

// ============================================================================
//  Built Again For Game 1.003.001
// ============================================================================

// Handles the menu's online session commands, keyboard input and status.
#ifdef TO_READ // Not accepted by the compiler yet; the ELF has it from exact/loader/online_client.s.
int64 service_online_requests_89b50(void *pointer_1, vec_f4 vector_1_in) {
    Vec128 vector_1 = {.f4 = vector_1_in};
    uint64 value_1, value_2, value_7, value_8, value_9, value_15, value_38, value_53, value_66, value_76, value_80, value_81, value_82,
        value_88;
    uint64 value_89, value_92;
    int value_3, value_5, online_menu_color_d2ee0, value_13, is_direct_memory_access_enabled_v1003_2, current_is_online_connected_v1003,
        value_16, current_account_request_state_v1003, online_connection, online_connection_2, value_20, value_21,
        current_online_session_status_v1003, online_menu_color;
    int current_session_member_count_v1003, value_24, value_27, value_31, write_game_memory_2, value_35,
        current_online_session_status_v1003_2, value_44, value_47, value_48, value_54, value_55, value_56, value_57;
    int value_61, language_file_a1ac0, value_69, value_71, k, value_74, current_is_voice_option_enabled_v1003, game_memory_81670, value_93,
        value_94, value_95;
    char value_4, value_10, value_11, value_12, value_19, value_22, value_28, value_34, value_37, value_58, value_67, value_72, value_78,
        value_79;
    Vec128 vector_2, vector_5;
    int64 value_6, value_14, i, value_18, social_request_started_at_v1003_2, value_23, current_server_message_stamp_v1003, j, value_29,
        value_30, value_32, value_39, value_41, value_42;
    int64 value_46, value_51, value_65, value_70, value_73, current_voice_talk_record_v1003, value_77, value_83, value_85, value_87,
        value_91;
    bool value_17, value_33, value_36, value_68, value_75;
    uint8 value_25, value_45, value_59, value_62;
    int16 value_26, value_40, value_43;
    uint32 value_49, value_50, value_52, value_60, value_63, value_64, value_84, value_86, value_90, value_96;
    Vec128 vector_3, vector_4;
    float amount_1;
    int128 wide_1, wide_2, wide_3, wide_4;
    void *pointer_2;
    char *text;
    char *text_2;
    void *pointer_3;
    void *pointer_4;
    void *pointer_5;
    void *pointer_6;
    char *text_1;
    uint8 *pointer_7;
    uint8 *pointer_8;
    uint64 *current_online_player_data_v1003;
    uint16 *pointer_9;
    char *text_3;
    char *text_4;
    uint8 *pointer_10;
    float *pointer_11;
    uint32 *pointer_12;
    char *text_5;
    char *text_6;
    char *text_7;
    char *text_8;
    uint8 *pointer_13;
    char *text_9;
    char *text_10;
    void *pointer_14;
    void *pointer_15;
    void *pointer_16;
    float *pointer_17;
    float *pointer_18;
    float *pointer_19;
    int64 value_97;  // r12 OVERLAPPED
    Vec128 vector_6; // rsi OVERLAPPED
    int64 value_98;
    Vec128 vector_7; // r9 OVERLAPPED
    int64 value_99;
    Vec128 vector_8;
    Vec128 vector_9;
    Vec128 vector_10;
    Vec128 vector_11;
    int64 value_100;
    Vec128 vector_12;
    Vec128 vector_13;
    Vec128 vector_14;
    Vec128 vector_15;
    Vec128 vector_16;
    Vec128 vector_17;
    Vec128 vector_18;
    int64 value_101;
    int64 value_102;
    Vec128 vector_19;
    Vec128 vector_20;
    Vec128 vector_21;
    Vec128 vector_22;
    Vec128 vector_23;
    Vec128 vector_24;
    Vec128 vector_25;
    int64 value_103;
    int64 value_104;
    Vec128 vector_26;
    Vec128 vector_27;
    Vec128 vector_28;
    Vec128 vector_29;
    int64 value_105;
    Vec128 vector_30;
    Vec128 vector_31;
    Vec128 vector_32;
    int64 value_106;
    Vec128 vector_33;
    Vec128 vector_34;
    Vec128 vector_35;
    Vec128 vector_36;
    int64 value_107;
    int128 wide_5;
    int128 wide_6;
    int128 wide_7;
    int128 wide_8;
    int128 wide_9;
    int128 wide_10;
    Vec128 vector_37;
    Vec128 vector_38;
    Vec128 vector_39;
    int64 value_108;
    Vec128 vector_40;
    Vec128 vector_41;
    Vec128 vector_42;
    Vec128 vector_43;
    Vec128 vector_44;
    Vec128 vector_45;
    Vec128 vector_46;
    Vec128 vector_47;
    int64 value_109;
    int64 value_110;
    Vec128 vector_48;
    Vec128 vector_49;
    int128 wide_11;
    Vec128 vector_50;
    Vec128 vector_51;
    Vec128 vector_52;
    Vec128 vector_53;
    int64 value_111;
    int64 value_112;
    Vec128 vector_54;
    Vec128 vector_55;
    int128 wide_12;
    Vec128 vector_56;
    Vec128 vector_57;
    int64 value_113;
    int128 wide_13;
    Vec128 vector_58;
    Vec128 vector_59;
    Vec128 vector_60;
    Vec128 vector_61;
    Vec256 vector_62;
    Vec256 vector_63;
    Vec256 vector_64;
    Vec256 vector_65;
    Vec256 vector_66;
    Vec256 vector_67;
    int128 wide_14;
    int128 wide_15;
    int128 wide_16;
    int128 wide_17;
    int128 wide_18;
    int128 wide_19;
    int128 wide_20;
    int128 wide_21;
    int128 wide_22;
    int128 wide_23;
    int128 wide_24;
    int128 wide_25;
    Vec256 vector_68;
    Vec256 vector_69;
    int128 wide_26;
    int128 wide_27;
    Vec256 vector_70;
    Vec256 vector_71;
    int128 wide_28;
    int128 wide_29;
    Vec256 vector_72;
    Vec128 vector_73;
    uint32 value_114;
    Vec128 vector_74;
    uint32 value_115;
    char value_116;
    int64 value_117;
    BOOL value_118;
    void *pointer_20;
    int64 value_119;
    int64 *pointer_21;
    char *text_11;
    int value_120;
    char *text_12;
    char value_121;
    int value_122;
    int value_123;
    int online_menu_color_2;
    int64 current_online_menu_toggle_a_v1003;
    int online_menu_notice_state_v1003_2;
    void *current_loc_7;
    void *pointer_22;
    char *text_13;
    int value_124;
    char *text_14;
    uint32 value_125;
    char *text_15;
    Vec128 *pointer_23;
    uint128 *pointer_24;
    uint64 value_126;
    uint8 value_127;
    int64 value_128;
    int64 value_129;
    uint64 value_130;
    Vec128 vector_75;
    Vec128 vector_76;
    Vec128 vector_77;
    Vec128 vector_78;
    Vec128 vector_79;
    void *pointer_25;
    void *pointer_26;
    bool value_131;
    char *text_16;
    bool value_132;
    bool value_133;
    int64 current_voice_talk_record_v1003_2;
    int game_memory_direct;
    int game_memory;
    bool value_134;
    int value_135;
    uint8 *current_current_notice_text_v1003;
    int64 value_136;
    int64 value_137;
    int value_138;
    int64 value_139;
    int128 wide_30;
    int128 wide_31;
    int128 wide_32;
    int128 wide_33;
    int128 wide_34;
    int128 wide_35;
    int128 wide_36;
    int128 wide_37;
    int64 value_140;
    int128 wide_38;
    int128 wide_39;
    uint64 value_141;
    int64 value_142;
    uint64 value_143;
    int64 value_144;
    char value_145;
    Vec256 *current_current_notice_text_v1003_2;
    int64 value_146;
    int128 wide_40;
    int128 wide_41;
    int128 wide_42;
    int128 wide_43;
    int128 wide_44;
    int128 wide_45;
    uint64 value_147;
    int64 value_148;
    uint64 value_149;
    int64 value_150;
    char value_151;
    int128 wide_46;
    int128 wide_47;
    int128 current_online_menu_title_tail_v1003;
    int128 previous_player_title_tail_v1003_2;
    uint128 wide_48;
    int128 wide_49;
    int128 wide_50;
    int128 wide_51;
    Vec256 vector_80;
    int128 wide_52;
    uint8 value_152;
    uint8 *pointer_27;
    uint32 value_153;
    int64 value_154;
    int128 wide_53;
    int128 wide_54;
    int128 wide_55;
    int128 wide_56;
    int128 wide_57;
    int128 wide_58;
    int128 wide_59;
    int128 wide_60;
    int128 wide_61;
    int128 wide_62;
    int128 wide_63;
    int64 result;
    char *text_17;
    char value_155;
    char *text_18;
    int value_156;
    int64 text_19;
    int64 current_voice_talk_record_v1003_3;
    uint8 buffer_1[12];
    uint8 value_157;
    uint8 buffer_2[8];
    int64 value_158;
    uint128 *pointer_28;
    int value_159;
    uint32 value_160;
    uint32 online_client_tick_2;
    int64 value_161;
    Vec256 vector_81;
    char s[16];
    Vec256 vector_82;
    Vec256 vector_83;
    int128 wide_64;
    Vec256 vector_84;
    char value_162;
    int64 value_163;
    char *text_20;
    Vec256 ptr_[39];

    pointer_2 = pointer_1;
    online_client_tick_2 = online_client_tick_ba280(pointer_1);
    text = "Player";
    if ((uint8)login_file_record_v1003)
        text = (char *)&login_file_record_v1003;
    if (login_state_v1003 != 4)
        text = "Player";
    if (login_state_v1003 == 4 && BYTE2(ymmword_4497820.m256_f32[5]) == 19) {
        if (is_logged_in_v1003)
            remove("/data/leonida/config/vi2gether.login");
        vector_1.m128i_i64[0] = 0;
        account_identity_block_v1003 = 0u;
        account_request_state_v1003 = 0;
        is_logged_in_v1003 = 0;
        LOW8(login_file_record_v1003) = 0;
        account_request_length_v1003 = 0;
        account_avatar_hash_v1003 = 0;
        account_display_name_v1003 = 0;
        account_discord_id_v1003 = 0u;
        request_account_avatar_cdb80();
        build_login_qr_code_cd780(0);
    }
    if (strncmp((char *)&ymmword_4497840.m256_f32[6], text, 0x18u)) {
        vector_1.m128i_i64[0] = 0;
        *(uint64 *)&ymmword_4497860.m256_f32[2] = 0;
        *(uint128 *)&ymmword_4497840.m256_f32[6] = 0u;
        value_1 = strlen(text);
        value_2 = 23;
        if (value_1 < 0x17)
            value_2 = value_1;
        memcpy(&ymmword_4497840.m256_f32[6], text, value_2);
    }
    value_3 = ((int *)&online_keyboard_purpose_v1003)[0];
    if (online_keyboard_target_v1003 != 0 && ((int *)&online_keyboard_purpose_v1003)[0] == 0) {
        if ((uint64)pointer_1 <= online_keyboard_timeout_at_v1003) {
            open_online_keyboard_c0bc0(online_keyboard_target_v1003, online_keyboard_context_v1003, pointer_1);
        } else {
            vector_1.m128i_i64[0] = 0x6279656B20656854LL;
            online_keyboard_target_v1003 = 0;
            online_status_revision_v1003 = 0;
            strcpy(online_status_text_v1003, "The keyboard is busy, try again");
            log_printf_7eef0("vi2gether: %s", (char *)&online_client_block_a87dac);
            value_4 = 1;
            if (online_menu_revision_v1003 != -1)
                value_4 = online_menu_revision_v1003 + 1;
            online_menu_revision_v1003 = value_4;
            online_status_revision_v1003 = value_4;
        }
        value_3 = ((int *)&online_keyboard_purpose_v1003)[0];
    }
    vector_2.m128i_i64[1] = 0x9200000048LL;
    *(uint32 *)buffer_1 = 1;
    LOW32(text_17) = -1;
    text_18 = (char *)pointer_1;
    if (!value_3)
        goto LABEL_80;
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0((void *)0x9200000048LL, (uint32)buffer_1, 4, 0))
            goto LABEL_80;
    } else if ((uint32)read_game_memory_81670((void *)game_process_pid_v1003, 0x48u, buffer_1, 4)) {
        goto LABEL_80;
    }
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0((void *)(game_image_base_v1003 + 208508444), (uint32)&text_17, 4, 0))
            goto LABEL_80;
    } else if ((uint32)read_game_memory_81670((void *)game_process_pid_v1003, (int)game_image_base_v1003 + 208508444, &text_17, 4)) {
        goto LABEL_80;
    }
    if (online_keyboard_state_v1003 != 1) {
        if (!(uint32)text_17)
            goto LABEL_80;
        value_5 = ((int *)&online_keyboard_purpose_v1003)[0];
        vector_2.m128i_i64[1] = 0;
        ((int *)&online_keyboard_purpose_v1003)[0] = 0;
        if ((uint32)text_17 == 1 && !(uint32)read_menu_memory_908c0(game_image_base_v1003 + 208508464, s, 0x9Fu)) {
            value_162 = 0;
            vector_2.m128i_i64[1] = strlen(s);
        }
        if (value_5 == 5) {
            if ((uint32)text_17 == 1) {
                if ((uint32)sanitize_chat_name_cdd90(ptr_, s, vector_2.m128i_i32[2])) {
                    if ((uint32)online_session_status_v1003 == 2) {
                        online_menu_color_d2ee0 = read_online_menu_color_d2ee0();
                        server_member_list_v1003 = 0;
                        vector_1.m128i_i64[0] = *(uint64 *)ptr_[0].m256_f32;
                        HIGH32(server_member_list_v1003) = BYTE2(online_menu_color_d2ee0);
                        BYTE5(server_member_list_v1003) = BYTE1(online_menu_color_d2ee0);
                        BYTE6(server_member_list_v1003) = online_menu_color_d2ee0;
                        online_client_block_4ef5480 = ptr_[1];
                        *(Vec256 *)menu_request_copy_v1003 = ptr_[0];
                        online_client_block_4ef54a0 = ptr_[2];
                        online_client_block_4ef54c0 = ptr_[3];
                        online_client_block_4ef54e0 = ptr_[4];
                        DWORD2(pending_social_request_v1003) = 1;
                    } else {
                        show_online_notice_ce190("Join a session first");
                    }
                } else {
                    show_online_notice_ce190("Empty message not sent");
                }
            }
        } else {
            if (vector_2.m128i_i32[2]) {
                value_6 = vector_2.m128i_i32[2];
                while (*((uint8 *)&vector_81.m256_f32[7] + value_6 + 3) == 32) {
                    if (!--value_6)
                        goto LABEL_75;
                }
                online_status_text_v1003[0] = 0;
                if (value_5 == 1) {
                    if (!(uint32)sanitize_player_name_c1a70(&sanitized_player_name_v1003, s, value_6)) {
                        vector_1.m128i_i64[0] = 0x6820656D616E206ELL;
                        online_status_revision_v1003 = 0;
                        strcpy(online_status_text_v1003, "The session name has no usable characters");
                        log_printf_7eef0("vi2gether: %s", (char *)&online_client_block_aa0f6a);
                        value_12 = 1;
                        if (online_menu_revision_v1003 != -1)
                            value_12 = online_menu_revision_v1003 + 1;
                        online_menu_revision_v1003 = value_12;
                        online_status_revision_v1003 = value_12;
                    }
                    goto LABEL_78;
                }
                if (value_5 == 2) {
                    if (value_6 <= 0)
                        goto LABEL_62;
                    value_7 = (uint32)value_6;
                    value_8 = 1;
                    value_9 = 0;
                    do {
                        value_10 = *((uint8 *)&vector_81.m256_f32[7] + value_8 + 3);
                        if ((uint8)(value_10 - 48) > 9u) {
                            if (value_10 != 32)
                                value_9 = 0x10000000000LL;
                        } else {
                            value_9 = (uint8)(value_10 - 48) + 10 * value_9;
                        }
                        if (value_8 >= value_7)
                            break;
                        ++value_8;
                    } while (!HIGH32(value_9));
                    if (value_9 - 0x100000000LL >= 0xFFFFFFFF00000001LL) {
                        online_menu_notice_state_v1003 = value_9;
                    } else {
                    LABEL_62:
                        vector_1.m128i_i64[0] = 0x6120736920444920LL;
                        online_status_revision_v1003 = 0;
                        strcpy(online_status_text_v1003, "The session ID is a number");
                        log_printf_7eef0("vi2gether: %s", (char *)&online_client_block_a7d742);
                        value_11 = 1;
                        if (online_menu_revision_v1003 != -1)
                            value_11 = online_menu_revision_v1003 + 1;
                        online_menu_revision_v1003 = value_11;
                        online_status_revision_v1003 = value_11;
                    }
                } else {
                    value_13 = 16;
                    vector_1 = 0u;
                    value_14 = 4 * (uint32)(value_5 != 3);
                    if ((int)value_6 < 16)
                        value_13 = value_6;
                    *(uint128 *)&((int *)&online_keyboard_purpose_v1003)[value_14 + 11] = 0u;
                    vector_2.m128i_i64[1] = value_13;
                    memcpy(&((int *)&online_keyboard_purpose_v1003)[value_14 + 11], s, value_13);
                    ((int *)&online_keyboard_purpose_v1003)[(value_5 != 3) + 19] = vector_2.m128i_i32[2];
                    pointer_2 = text_18;
                }
            }
        LABEL_75:
            if ((uint32)(value_5 - 3) <= 1 && (uint32)text_17 == 1)
                write_menu_memory_947c0(game_image_base_v1003 + 208508464, &online_client_data_b4bd80, 0xA0u);
        }
    LABEL_78:
        for (i = 0; i != 160; ++i)
            s[i] = 0;
        goto LABEL_80;
    }
    if (*(uint32 *)buffer_1) {
        if ((char *)pointer_1 - online_client_long_367a3f0 < (uint8 *)&loc_7CD + 4)
            goto LABEL_80;
        ptr_[0].m256_f32[0] = 0.0;
        write_menu_memory_947c0(0x9200000048LL, ptr_, 4u);
        text_2 = "The keyboard cannot open here";
        goto LABEL_44;
    }
    if ((uint32)text_17) {
        text_2 = "The keyboard did not open";
    LABEL_44:
        ((int *)&online_keyboard_purpose_v1003)[0] = 0;
        set_online_status_text_c0b50(text_2);
        goto LABEL_80;
    }
    online_keyboard_state_v1003 = 2;
LABEL_80:
    ptr_[0].m256_f32[0] = 0.0;
    if (!online_box_address_v1003)
        goto LABEL_101;
    pointer_3 = (void *)(online_box_address_v1003 + 384);
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0(pointer_3, (uint32)ptr_, 4, 0))
            goto LABEL_89;
    } else if ((uint32)read_game_memory_81670((void *)game_process_pid_v1003, (uint32)pointer_3, ptr_, 4)) {
        goto LABEL_89;
    }
    if (LOW32(ptr_[0].m256_f32[0]) == LOW32(ymmword_4497820.m256_f32[3])) {
        if (is_direct_memory_access_enabled_v1003)
            copy_game_memory_direct_944a0((void *)(online_box_address_v1003 + 440), (uint32)&online_client_data_b4be20, 16, 1);
        else
            write_game_memory_83b50((void *)game_process_pid_v1003, online_box_address_v1003 + 440, &online_client_data_b4be20, 16);
    }
LABEL_89:
    text_17 = 0;
    LOW32(text_19) = 0;
    if (!online_box_address_v1003)
        goto LABEL_101;
    pointer_4 = (void *)(online_box_address_v1003 + 472);
    is_direct_memory_access_enabled_v1003_2 = is_direct_memory_access_enabled_v1003
                                                  ? copy_game_memory_direct_944a0(pointer_4, (uint32)&text_17, 8, 0)
                                                  : read_game_memory_81670((void *)game_process_pid_v1003, (uint32)pointer_4, &text_17, 8);
    if (is_direct_memory_access_enabled_v1003_2 != 0 || text_17 == 0)
        goto LABEL_101;
    if (!is_direct_memory_access_enabled_v1003) {
        if (!(uint32)read_game_memory_81670((void *)game_process_pid_v1003, (uint32)text_17, buffer_1, 24))
            goto LABEL_98;
    LABEL_101:
        voice_talk_record_v1003 = 0;
        goto LABEL_102;
    }
    if ((uint32)copy_game_memory_direct_944a0(text_17, (uint32)buffer_1, 24, 0))
        goto LABEL_101;
LABEL_98:
    if (*(uint32 *)buffer_1 != 927806038)
        goto LABEL_101;
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0(text_17 + 48456, (uint32)&text_19, 4, 0))
            goto LABEL_101;
    } else if ((uint32)read_game_memory_81670((void *)game_process_pid_v1003, (int)text_17 + 48456, &text_19, 4)) {
        goto LABEL_101;
    }
    text_9 = text_17;
    LOW8(value_156) = 0;
    if (text_17 != (char *)voice_talk_record_v1003) {
        *(uint64 *)ptr_[0].m256_f32 = 0;
        *(uint32 *)s = 0;
        if (!notice_display_mode_v1003) {
            language_file_a1ac0 = load_language_file_a1ac0(0x100000, ptr_, s, *(double *)vector_1.m128i_i64);
            if (language_file_a1ac0 == 0 && *(uint32 *)s < 0x100000u) {
                memcpy(notice_record_v1003, *(void **)ptr_[0].m256_f32, *(uint32 *)s);
                notice_display_mode_v1003 = 1;
            }
        }
        vector_2.m128i_i64[1] = (int64)0x56C4FD8LL;
        memset(&player_list_block_v1003, 0, 0x12668u);
        memset(&previous_player_rows_v1003, 255, 0x12648u);
        text_10 = text_17;
        voice_talk_record_v1003 = (int64)text_17;
        vector_1.m128i_i64[0] = v_pshufd((Vec128) * (uint64 *)&buffer_1[4], 225).m128i_u64[0];
        menu_request_header_v1003 = vector_1.m128i_i64[0];
        if ((uint32)(text_19 - 9) <= 0xFFFFFFF8) {
            LOW32(text_19) = 8;
            write_menu_memory_947c0((int64)(text_17 + 48456), &text_19, 4u);
            text_10 = text_17;
        }
        log_printf_7eef0("vi2gether: online menu box at 0x%lx", text_10);
        text_9 = text_17;
    }
    pointer_14 = text_9 + 48735;
    if (is_direct_memory_access_enabled_v1003)
        copy_game_memory_direct_944a0(pointer_14, (uint32)&value_156, 1, 0);
    else
        read_game_memory_81670((void *)game_process_pid_v1003, (uint32)pointer_14, &value_156, 1);
    if (notice_setting_value_v1003 != value_157 || (uint8)value_156 != notice_setting_byte_v1003) {
        value_93 = text_19;
    LABEL_475:
        player_list_block_v1003 = 0;
        goto LABEL_476;
    }
    value_93 = text_19;
    if (*(uint32 *)&buffer_1[8] != (uint32)menu_request_header_v1003 || online_menu_selected_id_v1003 != (uint32)text_19)
        goto LABEL_475;
LABEL_476:
    value_94 = 8;
    notice_setting_value_v1003 = value_157;
    notice_setting_byte_v1003 = value_156;
    if ((uint32)(value_93 - 2) < 7)
        value_94 = value_93;
    online_menu_selected_id_v1003 = value_94;
    if (value_157) {
        if (!online_client_int_50cc6d0++)
            connect_online_if_needed_d2fc0(pointer_2);
    }
    LOW8(value_95) = menu_request_header_v1003;
    value_96 = *(uint32 *)&buffer_1[8] - menu_request_header_v1003;
    if (*(uint32 *)&buffer_1[8] - (int)menu_request_header_v1003 > 0) {
        vector_5.m128i_i32[0] = 1;
        vector_5.m128i_i32[1] = 1;
        vector_5.m128i_i32[2] = 1;
        vector_5.m128i_i32[3] = 1;
        LOW32(wide_4) = 1;
        DWORD1(wide_4) = 1;
        DWORD2(wide_4) = 1;
        HIGH32(wide_4) = 1;
        vector_1 = vector_5;
        *(Vec128 *)vector_81.m256_f32 = vector_5;
        *(uint128 *)&vector_81.m256_f32[4] = wide_4;
        do {
            if (value_96 <= 8) {
                value_97 = (uint8)buffer_2[value_95 & 7];
                switch (buffer_2[value_95 & 7]) {
                case 4:
                    online_status_text_v1003[0] = 0;
                    handle_vi2gether_command((char *)0x1LL + 4, 0, 0, 0);
                    break;
                case 8:
                    online_status_text_v1003[0] = 0;
                    connect_online_if_needed_d2fc0(text_18);
                    break;
                case 0x13:
                    voice_talk_mode_v1003 = ((uint8)voice_talk_mode_v1003 + 1) & 3;
                    voice_mode_bits_v1003 = voice_talk_mode_v1003 + 4 * (voice_open_mic_choice_v1003 != 0);
                    break;
                case 0x14:
                    value_118 = voice_open_mic_choice_v1003 != 1;
                    voice_open_mic_choice_v1003 ^= 1u;
                    voice_mode_bits_v1003 = voice_talk_mode_v1003 | (4 * value_118);
                    break;
                case 0x15:
                    is_voice_chat_enabled_v1003 ^= 1u;
                    pointer_20 = fopen("/data/leonida/config/vi2gether.cfg", "wb");
                    LOW8(ptr_[0].m256_f32[0]) = data_35f964c;
                    vector_2.m128i_i8[0] = is_voice_chat_enabled_v1003;
                    BYTE1(ptr_[0].m256_f32[0]) = (is_voice_chat_enabled_v1003 == 0) | (2 * (is_voice_option_enabled_v1003 == 0));
                    if (pointer_20) {
                        vector_2.m128i_i64[1] = (int64)pointer_20;
                        fwrite(ptr_, 1u, 2u, pointer_20);
                        fclose((void *)vector_2.m128i_i64[1]);
                        vector_2.m128i_i8[0] = is_voice_chat_enabled_v1003;
                    }
                    log_printf_7eef0("vi2gether: shared traffic and people %d", vector_2.m128i_u8[0]);
                    break;
                case 0x19:
                    vector_2.m128i_i64[0] = (uint8)online_client_byte_4f50f80;
                    vector_6.m128i_i64[0] = (uint8)online_client_byte_4f50fa8;
                    value_98 = (uint8)online_client_byte_4f50fd0;
                    vector_6.m128i_i64[1] = (uint8)online_client_byte_4f50ff8;
                    vector_7.m128i_i64[0] = (uint8)online_client_byte_4f51020;
                    vector_7.m128i_i64[1] = (uint8)online_client_byte_4f51048;
                    value_99 = (uint8)online_client_byte_4f51070;
                    vector_45.m128i_i64[1] = (uint8)realtime_session_state_v1003;
                    vector_8 = v_pinsrb((Vec128)(uint8)realtime_player_table_v1003, vector_2, 1);
                    vector_2.m128i_i64[0] = (uint8)online_client_byte_4f510c0;
                    vector_9 = v_pbroadcastb((Vec128)(uint8)realtime_session_state_v1003);
                    vector_10 = v_pinsrb(vector_8, vector_6, 2);
                    vector_6.m128i_i64[0] = (uint8)online_client_byte_4f510e8;
                    vector_11 = v_pinsrb(vector_10, *(Vec128 *)((char *)&vector_6 - 8), 3);
                    value_100 = (uint8)online_client_byte_4f51110;
                    vector_12 = v_pinsrb(vector_11, *(Vec128 *)((char *)&vector_6 + 8), 4);
                    vector_6.m128i_i64[1] = (uint8)online_client_byte_4f51138;
                    vector_13 = v_pinsrb(vector_12, vector_7, 5);
                    vector_14 = v_pinsrb((Vec128)(uint8)online_client_byte_4f51098, vector_2, 1);
                    vector_7.m128i_i64[0] = (uint8)online_client_byte_4f51160;
                    vector_2.m128i_i64[0] = (uint8)online_client_byte_4f51200;
                    vector_15 = v_pinsrb(vector_13, *(Vec128 *)((char *)&vector_7 + 8), 6);
                    vector_16 = v_pinsrb(vector_14, vector_6, 2);
                    vector_7.m128i_i64[1] = (uint8)online_client_byte_4f51188;
                    vector_6.m128i_i64[0] = (uint8)online_client_byte_4f51228;
                    vector_17 = v_pinsrb(vector_16, *(Vec128 *)((char *)&vector_6 - 8), 3);
                    vector_18 = v_pinsrb(vector_15, *(Vec128 *)(&value_97 - 1), 7);
                    value_101 = (uint8)online_client_byte_4f511b0;
                    value_102 = (uint8)online_client_byte_4f51250;
                    vector_19 = v_pinsrb(vector_17, *(Vec128 *)((char *)&vector_6 + 8), 4);
                    vector_6.m128i_i64[1] = (uint8)online_client_byte_4f51278;
                    vector_20 = v_pinsrb(vector_19, vector_7, 5);
                    vector_21 = v_pinsrb((Vec128)(uint8)online_client_byte_4f511d8, vector_2, 1);
                    vector_7.m128i_i64[0] = (uint8)online_client_byte_4f512a0;
                    vector_2.m128i_i64[0] = (uint8)online_client_byte_4f51340;
                    vector_22 = v_pinsrb(vector_20, *(Vec128 *)((char *)&vector_7 + 8), 6);
                    vector_23 = v_pinsrb(vector_21, vector_6, 2);
                    vector_7.m128i_i64[1] = (uint8)online_client_byte_4f512c8;
                    vector_6.m128i_i64[0] = (uint8)online_client_byte_4f51368;
                    vector_24 = v_pinsrb(vector_23, *(Vec128 *)((char *)&vector_6 - 8), 3);
                    vector_25 = v_pinsrb(vector_22, *(Vec128 *)(&value_97 - 1), 7);
                    value_103 = (uint8)online_client_byte_4f512f0;
                    value_104 = (uint8)online_client_byte_4f51390;
                    vector_26 = v_pinsrb(vector_24, *(Vec128 *)((char *)&vector_6 + 8), 4);
                    vector_6.m128i_i64[1] = (uint8)online_client_byte_4f513b8;
                    vector_27 = v_pinsrb(vector_26, vector_7, 5);
                    vector_7.m128i_i64[0] = (uint8)online_client_byte_4f513e0;
                    vector_28 = v_pinsrb(vector_27, *(Vec128 *)((char *)&vector_7 + 8), 6);
                    vector_7.m128i_i64[1] = (uint8)online_client_byte_4f51408;
                    vector_29 = v_pinsrb(vector_28, *(Vec128 *)(&value_97 - 1), 7);
                    value_105 = (uint8)online_client_byte_4f51430;
                    vector_30 = v_pinsrb((Vec128)(uint8)online_client_byte_4f51318, vector_2, 1);
                    vector_2.m128i_i64[0] = (uint8)online_client_byte_4f51480;
                    vector_31 = v_pinsrb(vector_30, vector_6, 2);
                    vector_6.m128i_i64[0] = (uint8)online_client_byte_4f514a8;
                    vector_32 = v_pinsrb(vector_31, *(Vec128 *)((char *)&vector_6 - 8), 3);
                    value_106 = (uint8)online_client_byte_4f514d0;
                    vector_33 = v_pinsrb(vector_32, *(Vec128 *)((char *)&vector_6 + 8), 4);
                    vector_6.m128i_i64[1] = (uint8)online_client_byte_4f514f8;
                    vector_34 = v_pinsrb(vector_33, vector_7, 5);
                    vector_7.m128i_i64[0] = (uint8)online_client_byte_4f51520;
                    vector_35 = v_pinsrb(vector_34, *(Vec128 *)((char *)&vector_7 + 8), 6);
                    vector_7.m128i_i64[1] = (uint8)online_client_byte_4f51548;
                    vector_36 = v_pinsrb(vector_35, *(Vec128 *)(&value_97 - 1), 7);
                    value_107 = (uint8)online_client_byte_4f51570;
                    wide_5 = *(uint128 *)&PUT_DOWN(v_pcmpeqb((Vec128)0, vector_18)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_18, vector_9));
                    wide_6 = *(uint128 *)&PUT_DOWN(v_pcmpeqb((Vec128)0, vector_25)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_25, vector_9));
                    wide_7 = *(uint128 *)&PUT_DOWN(v_pcmpeqb((Vec128)0, vector_29)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_29, vector_9));
                    wide_8 = *(uint128 *)&PUT_DOWN(v_pcmpeqb((Vec128)0, vector_36)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_36, vector_9));
                    wide_9 = *(uint128 *)vector_81.m256_f32;
                    wide_10 = *(uint128 *)&vector_81.m256_f32[4];
                    vector_37 = v_pinsrb((Vec128)(uint8)online_client_byte_4f51458, vector_2, 1);
                    vector_2.m128i_i64[0] = (uint8)online_client_byte_4f515c0;
                    vector_38 = v_pinsrb(vector_37, vector_6, 2);
                    vector_6.m128i_i64[0] = (uint8)online_client_byte_4f515e8;
                    vector_39 = v_pinsrb(vector_38, *(Vec128 *)((char *)&vector_6 - 8), 3);
                    value_108 = (uint8)online_client_byte_4f51610;
                    vector_40 = v_pinsrb(vector_39, *(Vec128 *)((char *)&vector_6 + 8), 4);
                    vector_6.m128i_i64[1] = (uint8)online_client_byte_4f51638;
                    vector_41 = v_pinsrb(vector_40, vector_7, 5);
                    vector_42 = v_pinsrb((Vec128)(uint8)online_client_byte_4f51598, vector_2, 1);
                    vector_7.m128i_i64[0] = (uint8)online_client_byte_4f51660;
                    vector_2.m128i_i64[0] = (uint8)online_client_byte_4f51700;
                    vector_43 = v_pinsrb(vector_41, *(Vec128 *)((char *)&vector_7 + 8), 6);
                    vector_44 = v_pinsrb(vector_42, vector_6, 2);
                    vector_7.m128i_i64[1] = (uint8)online_client_byte_4f51688;
                    vector_6.m128i_i64[0] = (uint8)online_client_byte_4f51728;
                    vector_45.m128i_i64[0] = (uint8)online_client_byte_4f51840;
                    vector_46 = v_pinsrb(vector_44, *(Vec128 *)((char *)&vector_6 - 8), 3);
                    vector_47 = v_pinsrb(vector_43, *(Vec128 *)(&value_97 - 1), 7);
                    value_109 = (uint8)online_client_byte_4f516b0;
                    value_110 = (uint8)online_client_byte_4f51750;
                    vector_48 = v_pinsrb(vector_46, *(Vec128 *)((char *)&vector_6 + 8), 4);
                    vector_6.m128i_i64[1] = (uint8)online_client_byte_4f51778;
                    vector_49 = v_pinsrb(vector_48, vector_7, 5);
                    vector_7.m128i_i64[0] = (uint8)online_client_byte_4f517a0;
                    wide_11 =
                        *(uint128 *)&PUT_DOWN(v_pcmpeqb((Vec128)0, vector_47)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_47, vector_9));
                    vector_50 = v_pinsrb(vector_49, *(Vec128 *)((char *)&vector_7 + 8), 6);
                    vector_51 = v_pinsrb(v_pinsrb((Vec128)(uint8)online_client_byte_4f516d8, vector_2, 1), vector_6, 2);
                    vector_7.m128i_i64[1] = (uint8)online_client_byte_4f517c8;
                    vector_6.m128i_i64[0] = (uint8)online_client_byte_4f51868;
                    vector_52 = v_pinsrb(vector_51, *(Vec128 *)((char *)&vector_6 - 8), 3);
                    vector_53 = v_pinsrb(vector_50, *(Vec128 *)(&value_97 - 1), 7);
                    value_111 = (uint8)online_client_byte_4f517f0;
                    value_112 = (uint8)online_client_byte_4f51890;
                    vector_54 = v_pinsrb(vector_52, *(Vec128 *)((char *)&vector_6 + 8), 4);
                    vector_6.m128i_i64[1] = (uint8)online_client_byte_4f518b8;
                    vector_55 = v_pinsrb(vector_54, vector_7, 5);
                    wide_12 =
                        *(uint128 *)&PUT_DOWN(v_pcmpeqb((Vec128)0, vector_53)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_53, vector_9));
                    vector_7.m128i_i64[0] = (uint8)online_client_byte_4f518e0;
                    vector_56 = v_pinsrb(vector_55, *(Vec128 *)((char *)&vector_7 + 8), 6);
                    vector_7.m128i_i64[1] = (uint8)online_client_byte_4f51908;
                    vector_57 = v_pinsrb(vector_56, *(Vec128 *)(&value_97 - 1), 7);
                    value_113 = (uint8)online_client_byte_4f51930;
                    wide_13 =
                        *(uint128 *)&PUT_DOWN(v_pcmpeqb((Vec128)0, vector_57)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_57, vector_9));
                    vector_58 = v_pinsrb(
                        v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint8)online_client_byte_4f51818, vector_45, 1),
                                                                     vector_6, 2),
                                                            *(Vec128 *)((char *)&vector_6 - 8), 3),
                                                   *(Vec128 *)((char *)&vector_6 + 8), 4),
                                          vector_7, 5),
                                 *(Vec128 *)((char *)&vector_7 + 8), 6),
                        *(Vec128 *)(&value_97 - 1), 7);
                    vector_59 = v_pcmpeqb(vector_58, vector_9);
                    vector_60 = v_pcmpeqb(vector_58, (Vec128)0);
                    vector_61 = v_pcmpeqd(vector_60, vector_60);
                    vector_62 = v256_pmovzxbd((Vec128)(*(uint128 *)&vector_61 ^ wide_5));
                    vector_63 = v256_pmovzxbd((Vec128)(*(uint128 *)&vector_61 ^ wide_11));
                    vector_64 = v256_pmovzxbd((Vec128)(*(uint128 *)&vector_61 ^ wide_6));
                    vector_65 = v256_pmovzxbd((Vec128)(*(uint128 *)&vector_61 ^ wide_7));
                    vector_66 = v256_pmovzxbd((Vec128)(*(uint128 *)&vector_61 ^ wide_8));
                    vector_67 = v256_pmovzxbd((Vec128)(*(uint128 *)&vector_61 ^ (*(uint128 *)&vector_60 | *(uint128 *)&vector_59)));
                    *(uint64 *)&wide_14 = *(uint64 *)vector_81.m256_f32 & vector_62.m256i_i64[0];
                    *((uint64 *)&wide_14 + 1) = *((uint64 *)&wide_9 + 1) & vector_62.m256i_i64[1];
                    *(uint64 *)&wide_15 = *(uint64 *)&vector_81.m256_f32[4] & vector_62.m256i_i64[2];
                    *((uint64 *)&wide_15 + 1) = *((uint64 *)&wide_10 + 1) & vector_62.m256i_i64[3];
                    *(uint128 *)vector_62.m256i_i8 = wide_14;
                    *(uint128 *)&vector_62.m256i_u64[2] = wide_15;
                    *(uint64 *)&wide_16 = *(uint64 *)vector_81.m256_f32 & vector_63.m256i_i64[0];
                    *((uint64 *)&wide_16 + 1) = *((uint64 *)&wide_9 + 1) & vector_63.m256i_i64[1];
                    *(uint64 *)&wide_17 = *(uint64 *)&vector_81.m256_f32[4] & vector_63.m256i_i64[2];
                    *((uint64 *)&wide_17 + 1) = *((uint64 *)&wide_10 + 1) & vector_63.m256i_i64[3];
                    *(uint128 *)vector_63.m256i_i8 = wide_16;
                    *(uint128 *)&vector_63.m256i_u64[2] = wide_17;
                    *(uint64 *)&wide_18 = *(uint64 *)vector_81.m256_f32 & vector_64.m256i_i64[0];
                    *((uint64 *)&wide_18 + 1) = *((uint64 *)&wide_9 + 1) & vector_64.m256i_i64[1];
                    *(uint64 *)&wide_19 = *(uint64 *)&vector_81.m256_f32[4] & vector_64.m256i_i64[2];
                    *((uint64 *)&wide_19 + 1) = *((uint64 *)&wide_10 + 1) & vector_64.m256i_i64[3];
                    *(uint128 *)vector_64.m256i_i8 = wide_18;
                    *(uint128 *)&vector_64.m256i_u64[2] = wide_19;
                    *(uint64 *)&wide_20 = *(uint64 *)vector_81.m256_f32 & vector_65.m256i_i64[0];
                    *((uint64 *)&wide_20 + 1) = *((uint64 *)&wide_9 + 1) & vector_65.m256i_i64[1];
                    *(uint64 *)&wide_21 = *(uint64 *)&vector_81.m256_f32[4] & vector_65.m256i_i64[2];
                    *((uint64 *)&wide_21 + 1) = *((uint64 *)&wide_10 + 1) & vector_65.m256i_i64[3];
                    *(uint128 *)vector_65.m256i_i8 = wide_20;
                    *(uint128 *)&vector_65.m256i_u64[2] = wide_21;
                    *(uint64 *)&wide_22 = *(uint64 *)vector_81.m256_f32 & vector_66.m256i_i64[0];
                    *((uint64 *)&wide_22 + 1) = *((uint64 *)&wide_9 + 1) & vector_66.m256i_i64[1];
                    *(uint64 *)&wide_23 = *(uint64 *)&vector_81.m256_f32[4] & vector_66.m256i_i64[2];
                    *((uint64 *)&wide_23 + 1) = *((uint64 *)&wide_10 + 1) & vector_66.m256i_i64[3];
                    *(uint128 *)vector_66.m256i_i8 = wide_22;
                    *(uint128 *)&vector_66.m256i_u64[2] = wide_23;
                    *(uint64 *)&wide_24 = *(uint64 *)vector_81.m256_f32 & vector_67.m256i_i64[0];
                    *((uint64 *)&wide_24 + 1) = *((uint64 *)&wide_9 + 1) & vector_67.m256i_i64[1];
                    *(uint64 *)&wide_25 = *(uint64 *)&vector_81.m256_f32[4] & vector_67.m256i_i64[2];
                    *((uint64 *)&wide_25 + 1) = *((uint64 *)&wide_10 + 1) & vector_67.m256i_i64[3];
                    *(uint128 *)vector_67.m256i_i8 = wide_24;
                    *(uint128 *)&vector_67.m256i_u64[2] = wide_25;
                    vector_68 = v256_paddd(vector_62, vector_63);
                    vector_69 = v256_pmovzxbd((Vec128)(*(uint128 *)&vector_61 ^ wide_12));
                    *(uint64 *)&wide_26 = *(uint64 *)vector_81.m256_f32 & vector_69.m256i_i64[0];
                    *((uint64 *)&wide_26 + 1) = *((uint64 *)&wide_9 + 1) & vector_69.m256i_i64[1];
                    *(uint64 *)&wide_27 = *(uint64 *)&vector_81.m256_f32[4] & vector_69.m256i_i64[2];
                    *((uint64 *)&wide_27 + 1) = *((uint64 *)&wide_10 + 1) & vector_69.m256i_i64[3];
                    *(uint128 *)vector_69.m256i_i8 = wide_26;
                    *(uint128 *)&vector_69.m256i_u64[2] = wide_27;
                    vector_70 = v256_paddd(v256_paddd(vector_64, vector_69), vector_68);
                    vector_71 = v256_pmovzxbd((Vec128)(*(uint128 *)&vector_61 ^ wide_13));
                    *(uint64 *)&wide_28 = *(uint64 *)vector_81.m256_f32 & vector_71.m256i_i64[0];
                    *((uint64 *)&wide_28 + 1) = *((uint64 *)&wide_9 + 1) & vector_71.m256i_i64[1];
                    *(uint64 *)&wide_29 = *(uint64 *)&vector_81.m256_f32[4] & vector_71.m256i_i64[2];
                    *((uint64 *)&wide_29 + 1) = *((uint64 *)&wide_10 + 1) & vector_71.m256i_i64[3];
                    *(uint128 *)vector_71.m256i_i8 = wide_28;
                    *(uint128 *)&vector_71.m256i_u64[2] = wide_29;
                    vector_72 = v256_paddd(v256_paddd(vector_66, vector_67), v256_paddd(v256_paddd(vector_65, vector_71), vector_70));
                    vector_73 = v_paddd(*(Vec128 *)vector_72.m256i_i8, *(Vec128 *)&vector_72.m256i_u64[2]);
                    vector_1 = v_paddd(vector_73, v_pshufd(vector_73, 238));
                    value_114 = v_paddd(vector_1, v_pshufd(vector_1, 85)).m128i_u32[0];
                    vector_74 = v_subpd((Vec128)v_unpcklps((Vec128)(uint64)realtime_traffic_totals_v1003, (Vec128)(*(int128 *)0xAB6350LL)),
                                        (Vec128)block_ab58e0);
                    vector_1.m128i_i64[0] = 0xBFF0000000000000LL;
                    value_115 = value_114 + 1;
                    if (is_realtime_room_active_v1003)
                        *(double *)vector_1.m128i_i64 = (v_shufpd(vector_74, vector_74, 1).m128d_f64[0] + vector_74.m128d_f64[0]) / 1000.0;
                    log_printf_7eef0("vi2gether: snapshot | rv %d as #%u, %d players, rtt %.1f ms, sent %llu, snapshots %llu, rejected "
                                     "%llu | local %.2f, %.2f, %.2f",
                                     HIGH32(clock_sample_table_v1003[0]), vector_45.m128i_i32[2], value_115, *(double *)vector_1.m128i_i64,
                                     (uint64)realtime_event_totals_v1003, *((uint64 *)&realtime_event_totals_v1003 + 1),
                                     *(uint64 *)realtime_stats_v1003, *(double *)&own_position_xy_v1003,
                                     *((double *)&own_position_xy_v1003 + 1), *(double *)&own_position_z_v1003);
                    vector_1.m128i_i64[0] = 0x206E657474697257LL;
                    online_status_revision_v1003 = 0;
                    strcpy(online_status_text_v1003, "Written to loader.log");
                    log_printf_7eef0("vi2gether: %s", &online_client_block_a7fa32);
                    break;
                default:
                    if ((uint32)value_97 == 24 || (value_97 & 0xFFFFFFFE) == 0x16) {
                        if ((uint8)realtime_session_state_v1003) {
                            value_119 = 0;
                            while (LOW8(clock_sample_table_v1003[value_119 + 46497]) != (uint8)realtime_session_state_v1003) {
                                value_119 += 5;
                                if (value_119 == 320) {
                                    pointer_21 = 0;
                                    goto LABEL_521;
                                }
                            }
                            pointer_21 = &clock_sample_table_v1003[value_119 + 46497];
                        } else {
                            pointer_21 = 0;
                        }
                    LABEL_521:
                        if ((uint32)value_97 == 23) {
                            if (pointer_21)
                                value_120 = (uint16)(*((uint8 *)pointer_21 + 2) + 1 -
                                                     5 * ((13108 * ((uint32) * ((uint8 *)pointer_21 + 2) + 1)) >> 16));
                            else
                                value_120 = 1;
                            snprintf(s, 0x20u, "/team %d", value_120);
                        } else if ((uint32)value_97 == 22) {
                            text_11 = "on";
                            if (pointer_21) {
                                text_11 = "on";
                                if (*((uint8 *)pointer_21 + 3)) {
                                    text_11 = "off";
                                    if ((*((uint8 *)pointer_21 + 1) & 2) == 0)
                                        text_11 = "on";
                                }
                            }
                            snprintf(s, 0x20u, "/passive %s", text_11);
                        } else {
                            strcpy(s, "/pvp status");
                        }
                        if ((uint32)online_session_status_v1003 == 2) {
                            if (DWORD2(pending_social_request_v1003) | (uint32)pending_social_request_v1003) {
                                vector_1.m128i_i64[0] = 0x7274202C79737542LL;
                                text_12 = (char *)&online_client_block_aa53aa;
                                strcpy(online_status_text_v1003, "Busy, try again");
                                goto LABEL_538;
                            }
                            vector_2.m128i_i64[1] = (int64)s;
                            value_123 = strlen(s);
                            if ((uint32)sanitize_chat_name_cdd90(ptr_, s, value_123)) {
                                online_menu_color_2 = read_online_menu_color_d2ee0();
                                server_member_list_v1003 = 0;
                                vector_1.m128i_i64[0] = *(uint64 *)ptr_[0].m256_f32;
                                HIGH32(server_member_list_v1003) = BYTE2(online_menu_color_2);
                                BYTE5(server_member_list_v1003) = BYTE1(online_menu_color_2);
                                BYTE6(server_member_list_v1003) = online_menu_color_2;
                                value_122 = 1;
                                online_client_block_4ef5480 = ptr_[1];
                                *(Vec256 *)menu_request_copy_v1003 = ptr_[0];
                                online_client_block_4ef54a0 = ptr_[2];
                                online_client_block_4ef54c0 = ptr_[3];
                                online_client_block_4ef54e0 = ptr_[4];
                                DWORD2(pending_social_request_v1003) = 1;
                            } else {
                                show_online_notice_ce190("Empty message not sent");
                                value_122 = DWORD2(pending_social_request_v1003);
                            }
                            HIGH32(pending_social_request_v1003) = value_122;
                        } else {
                            vector_1.m128i_i64[0] = *(uint64 *)"Join a session first";
                            text_12 = "Join a session first";
                            strcpy(online_status_text_v1003, "Join a session first");
                        LABEL_538:
                            online_status_revision_v1003 = 0;
                            log_printf_7eef0("vi2gether: %s", text_12);
                            value_121 = online_menu_revision_v1003 + 1;
                            if (online_menu_revision_v1003 == -1)
                                value_121 = 1;
                            online_menu_revision_v1003 = value_121;
                            online_status_revision_v1003 = value_121;
                            value_122 = HIGH32(pending_social_request_v1003);
                        }
                        if (value_122) {
                            vector_2.m128i_i64[1] = "Sent to the server";
                            if ((uint32)value_97 == 24)
                                vector_2.m128i_i64[1] = "Asked the server";
                            snprintf(online_status_text_v1003, 0x60u, "%s", vector_2.m128i_i64[1]);
                            online_status_revision_v1003 = 0;
                            log_printf_7eef0("vi2gether: %s", vector_2.m128i_i64[1]);
                        }
                        break;
                    }
                    if ((uint8)value_97 < 0x40u) {
                        switch (buffer_2[value_95 & 7]) {
                        case 0x10:
                            if (data_35f964c == 2)
                                show_online_notice_ce190("Player list is off (Session Info Menu)");
                            else
                                update_voice_talk_state(text_18, 0);
                            break;
                        case 0x11:
                            data_35f964c = data_35f964c - 3 * ((data_35f964c + 1) / 3) + 1;
                            online_client_data_35f9650 = 0;
                            goto LABEL_547;
                        case 0x12:
                            if (data_35f964c <= 1)
                                update_voice_talk_state(text_18, 1);
                            break;
                        case 0x1A:
                            is_voice_option_enabled_v1003 = is_voice_option_enabled_v1003 == 0;
                        LABEL_547:
                            load_or_save_voice_config(1);
                            break;
                        default:
                            if (is_online_key_missing_v1003 != 0 || is_online_enabled_v1003 == 0) {
                                set_online_status_text_c0b50("VI2GETHER is off in this loader");
                            } else if (((int *)&online_keyboard_purpose_v1003)[0]) {
                                set_online_status_text_c0b50((char *)&online_client_block_aa53aa);
                            } else {
                                online_status_text_v1003[0] = 0;
                                switch ((int)value_97) {
                                case 1:
                                case 2:
                                case 3:
                                    if (LOW32(ymmword_4497820.m256_f32[4]) != 1 &&
                                        ((uint32)online_session_status_v1003 | ((int *)&online_keyboard_purpose_v1003)[0]) == 0) {
                                        if (login_state_v1003 == 4) {
                                            current_online_menu_toggle_a_v1003 = (uint32)online_menu_toggle_a_v1003;
                                            if ((uint32)value_97 == 2 && online_menu_toggle_a_v1003 == 0)
                                                goto LABEL_578;
                                            online_menu_notice_state_v1003_2 = online_menu_notice_state_v1003;
                                            if (!(online_menu_notice_state_v1003 | (uint32)value_97 ^ 3))
                                                goto LABEL_579;
                                            if (!(online_menu_toggle_b_v1003 | (uint32)value_97 ^ 3))
                                                goto LABEL_580;
                                            if (value_97 == 2) {
                                                current_loc_7 = 0x1LL + 2;
                                                pointer_22 = &online_client_data_367a414;
                                                online_client_long_367a4bc = online_client_long_367a40c;
                                                vector_1.m128i_i64[0] = sanitized_player_name_v1003;
                                                confirmed_player_name_v1003 = sanitized_player_name_v1003;
                                                online_menu_notice_state_v1003_2 = 0;
                                                voice_mode_bits_v1003 = voice_talk_mode_v1003 | (4 * (voice_open_mic_choice_v1003 != 0));
                                            } else if ((uint32)value_97 == 1) {
                                                current_loc_7 = &loc_7;
                                                online_menu_notice_state_v1003_2 = 0;
                                                pointer_22 = 0;
                                                current_online_menu_toggle_a_v1003 = 0;
                                            } else {
                                                current_loc_7 = 0x1LL + 3;
                                                pointer_22 = &online_client_data_367a424;
                                                current_online_menu_toggle_a_v1003 = (uint32)online_menu_toggle_b_v1003;
                                            }
                                            handle_vi2gether_command(current_loc_7, online_menu_notice_state_v1003_2, pointer_22,
                                                                     current_online_menu_toggle_a_v1003);
                                            value_125 = 4 * ((uint32)value_97 == 3);
                                            LOW8(((int *)&online_keyboard_purpose_v1003)[value_125 + 11]) = 0;
                                            BYTE1(((int *)&online_keyboard_purpose_v1003)[value_125 + 11]) = 0;
                                            BYTE2(((int *)&online_keyboard_purpose_v1003)[value_125 + 11]) = 0;
                                            HIGH8(((int *)&online_keyboard_purpose_v1003)[value_125 + 11]) = 0;
                                            LOW8(((int *)&online_keyboard_purpose_v1003)[value_125 + 12]) = 0;
                                            BYTE1(((int *)&online_keyboard_purpose_v1003)[value_125 + 12]) = 0;
                                            BYTE2(((int *)&online_keyboard_purpose_v1003)[value_125 + 12]) = 0;
                                            HIGH8(((int *)&online_keyboard_purpose_v1003)[value_125 + 12]) = 0;
                                            LOW8(((int *)&online_keyboard_purpose_v1003)[value_125 + 13]) = 0;
                                            BYTE1(((int *)&online_keyboard_purpose_v1003)[value_125 + 13]) = 0;
                                            BYTE2(((int *)&online_keyboard_purpose_v1003)[value_125 + 13]) = 0;
                                            HIGH8(((int *)&online_keyboard_purpose_v1003)[value_125 + 13]) = 0;
                                            LOW8(((int *)&online_keyboard_purpose_v1003)[value_125 + 14]) = 0;
                                            BYTE1(((int *)&online_keyboard_purpose_v1003)[value_125 + 14]) = 0;
                                            BYTE2(((int *)&online_keyboard_purpose_v1003)[value_125 + 14]) = 0;
                                            HIGH8(((int *)&online_keyboard_purpose_v1003)[value_125 + 14]) = 0;
                                            ((int *)&online_keyboard_purpose_v1003)[((uint32)value_97 == 3) + 19] = 0;
                                        } else {
                                            set_online_status_text_c0b50("Log in with Discord first");
                                        }
                                    } else {
                                        text_13 = "Leave the session first";
                                        if (!(uint32)online_session_status_v1003)
                                            text_13 = (char *)&online_client_block_aa53aa;
                                        set_online_status_text_c0b50(text_13);
                                    }
                                    goto LABEL_484;
                                case 9:
                                    if ((uint32)(login_state_v1003 - 1) >= 3) {
                                        LOW32(account_request_state_v1003) = 1;
                                        is_login_file_checked_v1003 = 0;
                                        build_login_qr_code_cd780(1);
                                        if (BYTE2(ymmword_4497820.m256_f32[5]) == 19) {
                                            BYTE2(ymmword_4497820.m256_f32[5]) = 0;
                                            BYTE2(ymmword_4497840.m256_f32[5]) = 0;
                                        }
                                    }
                                    goto LABEL_484;
                                case 10:
                                    if ((uint32)online_session_status_v1003) {
                                        set_online_status_text_c0b50("Leave the session first");
                                    } else {
                                        reset_discord_login_c0a10(0);
                                        if (is_online_connected_v1003)
                                            shutdown_online_client_ce3d0("logged out");
                                    }
                                    goto LABEL_484;
                                case 11:
                                    value_124 = 1;
                                    text_14 = "Session name";
                                    goto LABEL_591;
                                case 12:
                                LABEL_578:
                                    value_124 = 3;
                                    text_14 = "Session password";
                                    goto LABEL_591;
                                case 13:
                                LABEL_579:
                                    value_124 = 2;
                                    text_14 = "Session ID";
                                    goto LABEL_591;
                                case 14:
                                LABEL_580:
                                    value_124 = 4;
                                    text_14 = "Password";
                                    goto LABEL_591;
                                case 15:
                                    if ((uint32)online_session_status_v1003 == 2) {
                                        if (DWORD2(pending_social_request_v1003) | (uint32)pending_social_request_v1003 ||
                                            (uint64)&text_18[-social_request_started_at_v1003] <= 0x7CF) {
                                            show_online_notice_ce190("Wait a moment between messages");
                                        } else {
                                            value_124 = 5;
                                            text_14 = "Message";
                                        LABEL_591:
                                            open_online_keyboard_c0bc0(value_124, text_14, text_18);
                                        }
                                    } else {
                                        show_online_notice_ce190("Join a session first");
                                    }
                                    break;
                                default:
                                    goto LABEL_484;
                                }
                            }
                            break;
                        }
                        break;
                    }
                    value_116 = clock_sample_table_v1003[5 * (value_97 & 0x3F) + 46497];
                    if (!value_116 || value_116 == (uint8)realtime_session_state_v1003) {
                        set_online_status_text_c0b50("They left");
                    } else if (online_page_notice_kind_v1003) {
                        vector_2.m128i_i64[0] = 0;
                        while (*((uint8 *)&clock_sample_table_v1003[75607] + vector_2.m128i_i64[0]) != value_116) {
                            vector_2.m128i_i64[0] += 168;
                            if (168LL * (uint8)online_page_notice_kind_v1003 == vector_2.m128i_i64[0])
                                goto LABEL_500;
                        }
                        vector_2.m128i_i64[1] = "Waypoint set";
                        if ((value_97 & 0xFFFFFFC0) != 0x80)
                            goto LABEL_563;
                        vector_2.m128i_i64[1] = "Into their car...";
                        if (((char *)0x93AC7LL)[(uint64)clock_sample_table_v1003 + vector_2.m128i_i64[0]])
                            goto LABEL_563;
                        set_online_status_text_c0b50("Not in a car");
                    } else {
                    LABEL_500:
                        if ((value_97 & 0xFFFFFFC0) != 0x80 && realtime_marker_count_v1003) {
                            value_117 = 0;
                            while (LOW8(clock_sample_table_v1003[value_117 + 67427]) != value_116) {
                                value_117 += 3;
                                if (3LL * (uint8)realtime_marker_count_v1003 == value_117)
                                    goto LABEL_505;
                            }
                            vector_2.m128i_i64[1] = "Waypoint set";
                        LABEL_563:
                            vector_2.m128i_i8[0] = ((uint8)value_97 < 0xC0u) ^ 3;
                            if ((value_97 & 0x80u) == 0LL) {
                                vector_2.m128i_i64[1] = "Teleporting...";
                                vector_2.m128i_i8[0] = 1;
                            }
                            queue_vi2gether_event(vector_2.m128i_i8[0], value_116);
                            set_online_error_text_d2dc0((char *)vector_2.m128i_i64[1]);
                            break;
                        }
                    LABEL_505:
                        set_online_status_text_c0b50("Their body is still loading");
                    }
                    break;
                }
            }
        LABEL_484:
            value_95 = menu_request_header_v1003 + 1;
            value_96 = *(uint32 *)&buffer_1[8] - value_95;
            LOW32(menu_request_header_v1003) = menu_request_header_v1003 + 1;
        } while (*(uint32 *)&buffer_1[8] - value_95 > 0);
    }
    if ((uint64)text_18 < player_list_block_v1003)
        goto LABEL_102;
    text_15 = text_18 + 100;
    if (!value_157)
        text_15 = text_18 + 500;
    player_list_block_v1003 = (int64)text_15;
    build_online_menu_page_d30f0();
    pointer_23 = (Vec128 *)&online_client_data_50cc724;
    pointer_24 = &online_client_data_51edccc;
    value_126 = 0;
    value_158 = 0;
    do {
        current_voice_talk_record_v1003_3 = (int64)pointer_23;
        pointer_28 = pointer_24;
        *(uint64 *)vector_81.m256_f32 = value_126;
        value_127 = *((uint8 *)&player_list_rows_v1003 + value_126);
        if (value_127) {
            value_128 = (uint32)(56 * value_126 - 504);
            if (value_126 < 9)
                value_128 = 56 * value_126;
            value_129 = 96 * value_128 + 574236;
            if (value_126 < 9)
                value_129 = 96 * value_128 + 64;
            value_130 = 0;
            do {
                if (memcmp(pointer_24, pointer_23, 0x60u)) {
                    if (is_direct_memory_access_enabled_v1003) {
                        if ((uint32)copy_game_memory_direct_944a0(&text_17[value_129], (uint32)pointer_24, 96, 1))
                            goto LABEL_102;
                    } else if ((uint32)write_game_memory_83b50((void *)game_process_pid_v1003, (int)value_129 + (int)text_17, pointer_24,
                                                               96)) {
                        goto LABEL_102;
                    }
                    vector_75 = *((Vec128 *)pointer_24 + 1);
                    vector_1 = *(Vec128 *)pointer_24;
                    vector_77 = *((Vec128 *)pointer_24 + 3);
                    vector_76 = *((Vec128 *)pointer_24 + 2);
                    vector_79 = *((Vec128 *)pointer_24 + 5);
                    vector_78 = *((Vec128 *)pointer_24 + 4);
                    value_127 = *((uint8 *)&player_list_rows_v1003 + *(uint64 *)vector_81.m256_f32);
                    value_158 = 1;
                    pointer_23[4] = vector_78;
                    pointer_23[5] = vector_79;
                    pointer_23[2] = vector_76;
                    pointer_23[3] = vector_77;
                    *pointer_23 = vector_1;
                    pointer_23[1] = vector_75;
                }
                ++value_130;
                value_129 += 96;
                pointer_23 += 6;
                pointer_24 += 6;
            } while (value_130 < value_127);
        }
        value_126 = *(uint64 *)vector_81.m256_f32 + 1LL;
        pointer_23 = (Vec128 *)(current_voice_talk_record_v1003_3 + 5376);
        pointer_24 = pointer_28 + 336;
    } while (*(uint64 *)vector_81.m256_f32 != 13);
    if (!(previous_player_rows_v1003 ^ player_list_rows_v1003 |
          *(int64 *)((char *)&previous_player_rows_v1003 + 6) ^ *(int64 *)((char *)&player_list_rows_v1003 + 6))) {
        wide_46 = *(uint128 *)online_menu_title_v1003;
        wide_47 = *(uint128 *)&online_menu_title_v1003[16];
        current_online_menu_title_tail_v1003 = (uint64)online_menu_title_tail_v1003;
        previous_player_title_tail_v1003_2 = (uint64)previous_player_title_tail_v1003;
        wide_48 = JOIN128(*((uint64 *)&wide_46 + 1), *(uint64 *)online_menu_title_v1003) ^ *(uint128 *)ymmword_50CC6EA.m256_f32;
        *(uint64 *)&wide_51 = online_menu_title_tail_v1003 ^ previous_player_title_tail_v1003;
        *((uint64 *)&wide_51 + 1) =
            *((uint64 *)&current_online_menu_title_tail_v1003 + 1) ^ *((uint64 *)&previous_player_title_tail_v1003_2 + 1);
        wide_49 = wide_51;
        wide_50 = 0u;
        *(uint64 *)&wide_52 = wide_48 | online_menu_title_tail_v1003 ^ previous_player_title_tail_v1003;
        *((uint64 *)&wide_52 + 1) = *((uint64 *)&wide_48 + 1) | *((uint64 *)&wide_49 + 1);
        *(uint128 *)vector_80.m256i_i8 = wide_52;
        *(uint128 *)&vector_80.m256i_u64[2] =
            JOIN128(*((uint64 *)&wide_47 + 1), *(uint64 *)&online_menu_title_v1003[16]) ^ *(uint128 *)&ymmword_50CC6EA.m256_f32[4] |
            JOIN128(*((uint64 *)&wide_50 + 1), 0);
        vector_1.m128i_i64[0] = wide_52;
        if (v256_ptestz(vector_80, vector_80)) {
            vector_1 = (Vec128)(online_menu_subtitle_v1003 ^ online_client_block_50cc712);
            if (v_ptestz(vector_1, vector_1)) {
                if (!(uint32)value_158)
                    goto LABEL_102;
            LABEL_703:
                LOW32(ptr_[0].m256_f32[0]) = ++HIGH32(menu_request_header_v1003);
                write_menu_memory_947c0((int64)(text_17 + 4), ptr_, 4u);
                goto LABEL_102;
            }
        }
    }
    if (!(uint32)write_menu_memory_947c0((int64)(text_17 + 24), online_menu_title_v1003, 0x28u) &&
        !(uint32)write_menu_memory_947c0((int64)(text_17 + 48460), &online_menu_subtitle_v1003, 0xFu) &&
        !(uint32)write_menu_memory_947c0((int64)(text_17 + 601116), &has_player_list_header_v1003, 5u) &&
        !(uint32)write_menu_memory_947c0((int64)(text_17 + 48448), (int64)&player_list_rows_v1003 + 3, 6u) &&
        !(uint32)write_menu_memory_947c0((int64)(text_17 + 13), &player_list_rows_v1003, 3u)) {
        vector_1.m128i_i64[0] = *(uint64 *)online_menu_title_v1003;
        *(int64 *)((char *)&previous_player_rows_v1003 + 6) = *(int64 *)((char *)&player_list_rows_v1003 + 6);
        previous_player_rows_v1003 = player_list_rows_v1003;
        previous_player_title_v1003 = *(Vec256 *)online_menu_title_v1003;
        previous_player_title_tail_v1003 = online_menu_title_tail_v1003;
        online_client_block_50cc712 = online_menu_subtitle_v1003;
        goto LABEL_703;
    }
LABEL_102:
    if (!online_client_int_4ef4b00) {
        pointer_5 = fopen("/data/leonida/config/vi2gether.login", "rb");
        online_client_int_4ef4b00 = 1;
        if (pointer_5) {
            pointer_6 = pointer_5;
            if (fread(ptr_, 1u, 0x28u, pointer_5) == 40 &&
                (uint32)sanitize_player_name_c1a70(&login_file_record_v1003, (int64)&ptr_[0].m256_f32[4], 24)) {
                vector_1.m128i_i64[0] = *(uint64 *)ptr_[0].m256_f32;
                account_identity_block_v1003 = *(uint128 *)ptr_[0].m256_f32;
                is_logged_in_v1003 = 1;
                login_state_v1003 = 4;
                HIGH32(account_request_state_v1003) = 1;
            }
            fclose(pointer_6);
            memset(ptr_, 0, 40);
        }
    }
    current_is_online_connected_v1003 = is_online_connected_v1003;
    if (is_online_connected_v1003 == 2) {
        value_15 = (uint64)text_18;
        if ((uint16)online_session_id_v1003 == published_session_id_v1003) {
            if (account_request_length_v1003 && (uint64)text_18 >= account_request_next_at_v1003) {
                value_16 = account_request_tries_v1003--;
                if (value_16 <= 0) {
                    account_request_length_v1003 = 0;
                    account_request_payload_v1003 = 0;
                    account_request_payload_b_v1003 = 0;
                    account_request_payload_c_v1003 = 0;
                    account_request_payload_d_v1003 = 0u;
                    if (login_state_v1003 != 4) {
                        build_login_qr_code_cd780(0);
                        vector_1.m128i_i64[0] = 0x6420726576726553LL;
                        online_status_revision_v1003 = 0;
                        strcpy(online_status_text_v1003, "Server down or blocked by your network");
                        log_printf_7eef0("vi2gether: %s", (char *)&online_client_block_a7d77c);
                        value_67 = 1;
                        if (online_menu_revision_v1003 != -1)
                            value_67 = online_menu_revision_v1003 + 1;
                        online_menu_revision_v1003 = value_67;
                        online_status_revision_v1003 = value_67;
                    }
                } else {
                    account_request_next_at_v1003 = (int64)(text_18 + 500);
                    send_encrypted_packet_cec90((void *)(uint8)account_request_type_v1003, (int)&account_request_payload_v1003,
                                                (uint32)account_request_length_v1003);
                }
            }
        } else {
            published_session_id_v1003 = online_session_id_v1003;
            account_request_length_v1003 = 0;
            if (is_logged_in_v1003)
                HIGH32(account_request_state_v1003) = 1;
            if ((login_state_v1003 & 0xFFFFFFFE) == 2)
                LOW32(account_request_state_v1003) = 1;
        }
        if (!account_request_length_v1003 && !(uint32)session_request_state_v1003 && !(uint32)pending_social_request_v1003) {
            if ((uint32)account_request_state_v1003) {
                account_request_state_v1003 = 0;
                build_login_qr_code_cd780(1);
                value_18 = 32;
            LABEL_139:
                send_vi2gether_packet(value_18, value_15);
                goto LABEL_145;
            }
            if (HIGH32(account_request_state_v1003)) {
                HIGH32(account_request_state_v1003) = 0;
                value_18 = 34;
                goto LABEL_139;
            }
            if ((login_state_v1003 & 0xFFFFFFFE) == 2 && value_15 >= login_code_expires_at_v1003) {
                build_login_qr_code_cd780(0);
                set_online_status_text_c0b50("The code expired, try again");
                goto LABEL_145;
            }
            if ((login_state_v1003 & 0xFFFFFFFE) == 2 && value_15 >= account_poll_at_v1003) {
                value_18 = 33;
                account_poll_at_v1003 = value_15 + 2000;
                goto LABEL_139;
            }
        }
    } else {
        account_request_length_v1003 = 0;
        value_15 = (uint64)text_18;
        if ((login_state_v1003 & 0xFFFFFFFE) == 2 ||
            (current_account_request_state_v1003 = account_request_state_v1003,
             !((uint32)account_request_state_v1003 | is_online_connected_v1003 | login_state_v1003 ^ 1))) {
            build_login_qr_code_cd780(0);
            current_account_request_state_v1003 = account_request_state_v1003;
            current_is_online_connected_v1003 = is_online_connected_v1003;
        }
        value_17 = current_account_request_state_v1003 == 0 || current_is_online_connected_v1003 != 0;
        if (value_17 || is_login_file_checked_v1003 || !is_online_enabled_v1003 || is_online_key_missing_v1003) {
            if (value_17)
                goto LABEL_145;
            LOW32(account_request_state_v1003) = 0;
            build_login_qr_code_cd780(0);
        } else {
            online_connection = open_online_connection_ce470(value_15);
            is_login_file_checked_v1003 = 1;
            if (!online_connection)
                goto LABEL_145;
            online_connection_2 = online_connection;
            LOW32(account_request_state_v1003) = 0;
            build_login_qr_code_cd780(0);
            log_printf_7eef0("vi2gether: server failed (%s)", online_client_pointer_a39750[online_connection_2]);
            is_online_connected_v1003 = 0;
            if ((online_session_status_v1003 & 0xFFFFFFFD) == 1) {
                memset(session_member_slots_v1003, 0, 0x800u);
                session_member_count_v1003 = 0;
                memset(&session_member_table_v1003, 0, 0x810u);
                has_roster_sequence_v1003 = 0;
                own_session_member_id_v1003 = 0;
                roster_entry_count_v1003 = 0;
                session_player_counts_v1003 = 0;
                session_voice_state_v1003 = 0;
                online_session_status_v1003 = 0;
            }
            if ((uint8)session_phase_v1003) {
                finish_session_rejoin_c2420(-online_connection_2, 1);
            } else {
                BYTE2(ymmword_4497820.m256_f32[5]) = online_connection_2;
                BYTE2(ymmword_4497840.m256_f32[5]) = 1;
            }
            close_online_connection_c7dd0();
        }
        vector_1.m128i_i64[0] = 0x6420726576726553LL;
        online_status_revision_v1003 = 0;
        strcpy(online_status_text_v1003, "Server down or blocked by your network");
        log_printf_7eef0("vi2gether: %s", (char *)&online_client_block_a7d77c);
        value_19 = 1;
        if (online_menu_revision_v1003 != -1)
            value_19 = online_menu_revision_v1003 + 1;
        online_menu_revision_v1003 = value_19;
        online_status_revision_v1003 = value_19;
    }
LABEL_145:
    if (is_online_connected_v1003 != 2 || (uint32)online_session_status_v1003 != 2) {
        if (DWORD2(pending_social_request_v1003) | (uint32)pending_social_request_v1003) {
            LOW32(pending_social_request_v1003) = 0;
            DWORD2(pending_social_request_v1003) = 0;
            show_online_notice_ce190("Message not sent");
        }
        goto LABEL_160;
    }
    if ((uint32)pending_social_request_v1003 && value_15 >= social_request_next_at_v1003) {
        value_20 = DWORD1(pending_social_request_v1003)--;
        if (value_20 <= 0) {
            LOW32(pending_social_request_v1003) = 0;
            show_online_notice_ce190("Message not sent");
            if (DWORD2(pending_social_request_v1003))
                goto LABEL_152;
            goto LABEL_160;
        }
        social_request_next_at_v1003 = value_15 + 500;
        send_encrypted_packet_cec90((char *)&loc_24 + 1, (int)&server_member_list_v1003, (uint32)pending_social_request_v1003);
    }
    if (DWORD2(pending_social_request_v1003)) {
    LABEL_152:
        if (!(uint32)pending_social_request_v1003 && !account_request_length_v1003 && !(uint32)session_request_state_v1003) {
            social_request_token_v1003 = ++online_client_short_4ef5512 | 0xC000;
            LOW16(server_member_list_v1003) = online_client_short_4ef5512 | 0xC000;
            social_request_next_at_v1003 = value_15 + 500;
            social_request_started_at_v1003_2 = value_15;
            if (HIGH32(pending_social_request_v1003))
                social_request_started_at_v1003_2 = social_request_started_at_v1003;
            vector_1.m128i_i64[0] = 0x5000000A8LL;
            social_request_started_at_v1003 = social_request_started_at_v1003_2;
            pending_social_request_v1003 = 0x5000000A8uLL;
            send_encrypted_packet_cec90((char *)&loc_24 + 1, (int)&server_member_list_v1003, 168);
            value_21 = strnlen(menu_request_copy_v1003, 0xA0u);
            log_printf_7eef0("vi2gether: chat sent (%d bytes)", value_21);
        }
    }
LABEL_160:
    buffer_1[0] = 0;
    current_voice_talk_record_v1003_3 = voice_talk_record_v1003;
    if (!online_client_data_35f9654) {
        online_client_data_35f9654 = 1;
        load_or_save_voice_config(0);
    }
    current_online_session_status_v1003 = online_session_status_v1003;
    if (is_online_connected_v1003 == 2 && (uint32)online_session_status_v1003 == 2 && value_15 >= online_client_long_35f9688) {
        *(uint64 *)ptr_[0].m256_f32 = 0;
        online_menu_color = read_online_menu_color_d2ee0();
        if (current_voice_talk_record_v1003_3) {
            if (is_direct_memory_access_enabled_v1003)
                copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003_3 + 48732), (uint32)buffer_1, 1, 0);
            else
                read_game_memory_81670((void *)game_process_pid_v1003, current_voice_talk_record_v1003_3 + 48732, buffer_1, 1);
        }
        value_22 = 0;
        if (buffer_1[0] < 7u)
            value_22 = buffer_1[0];
        LOW8(ptr_[0].m256_f32[0]) = value_22;
        BYTE2(ptr_[0].m256_f32[0]) = BYTE2(online_menu_color);
        HIGH8(ptr_[0].m256_f32[0]) = BYTE1(online_menu_color);
        LOW8(ptr_[0].m256_f32[1]) = online_menu_color;
        send_encrypted_packet_cec90(&loc_28, (int)ptr_, 8);
        online_client_long_35f9688 = value_15 + 1500;
        current_online_session_status_v1003 = online_session_status_v1003;
    }
    if (current_online_session_status_v1003 != 2 && received_roster_version_v1003) {
        pthread_mutex_lock(&online_state_lock_v1003);
        memset(&online_player_data_v1003, 0, 0x80800u);
        received_roster_version_v1003 = 0;
        pthread_mutex_unlock(&online_state_lock_v1003);
    }
    if (data_35f964c == 1 && online_client_data_35f9650 && value_15 >= online_client_data_35f9658)
        online_client_data_35f9650 = 0;
    if (current_voice_talk_record_v1003_3 && current_voice_talk_record_v1003_3 != last_menu_request_stamp_v1003) {
        vector_1.m128i_i64[0] = 0;
        *(uint128 *)ymmword_3679F0C.m256_f32 = 0u;
        *(uint128 *)&ymmword_3679F0C.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3679EEC.m256_f32 = 0u;
        *(uint128 *)&ymmword_3679EEC.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3679ECC.m256_f32 = 0u;
        *(uint128 *)&ymmword_3679ECC.m256_f32[4] = 0u;
        *(uint128 *)ymmword_3679EAC.m256_f32 = 0u;
        *(uint128 *)&ymmword_3679EAC.m256_f32[4] = 0u;
        memset(&published_member_slots_v1003, 255, 0x4B4u);
        published_status_pair_v1003 = -1;
        last_menu_request_stamp_v1003 = current_voice_talk_record_v1003_3;
    }
    pthread_mutex_lock(&online_state_lock_v1003);
    current_session_member_count_v1003 = session_member_count_v1003;
    if ((uint32)online_session_status_v1003 != 2 || session_member_count_v1003 <= 0) {
        LOW32(value_158) = 0;
        value_37 = 0;
        goto LABEL_235;
    }
    text_1 = (char *)&online_client_data_50cb6a9;
    value_23 = 0;
    LOW32(value_158) = 0;
    value_163 = current_voice_talk_record_v1003_3 + 49948;
    do {
        value_24 = -2128831035;
        value_25 = ((uint8 *)&session_member_slots_v1003)[32 * value_23 + 8];
        if (value_25) {
            pointer_7 = (uint8 *)text_1;
            do {
                value_24 = 16777619 * (value_24 ^ value_25);
                value_25 = *pointer_7++;
            } while (value_25);
        }
        pointer_8 = &((uint8 *)&session_member_slots_v1003)[32 * value_23];
        value_26 = *(uint16 *)pointer_8;
        current_server_message_stamp_v1003 = server_message_stamp_v1003;
        value_27 = -1;
        current_online_player_data_v1003 = &online_player_data_v1003;
        for (j = 0; j != 32; ++j) {
            if (*(uint16 *)current_online_player_data_v1003 == value_26) {
                if (value_26)
                    goto LABEL_207;
            LABEL_204:
                value_28 = 1;
                goto LABEL_228;
            }
            if (*(uint16 *)current_online_player_data_v1003) {
                if (value_27 < 0 && (uint64)(server_message_stamp_v1003 - current_online_player_data_v1003[6]) >= 0xBB9)
                    goto LABEL_188;
            } else if (value_27 < 0 || *((uint16 *)&online_state_lock_v1003 + 8224 * (uint32)value_27 + 48)) {
            LABEL_188:
                value_27 = j;
            }
            current_online_player_data_v1003 += 2056;
        }
        if (!value_26 || value_27 < 0)
            goto LABEL_204;
        j = (uint32)value_27;
        *(uint64 *)vector_81.m256_f32 = server_message_stamp_v1003;
        pointer_28 = (uint128 *)value_23;
        text_20 = text_1;
        pointer_9 = (uint16 *)((char *)&online_state_lock_v1003 + 16448 * (uint32)value_27 + 96);
        if (*pointer_9 == value_26)
            value_161 = *((uint64 *)&online_state_lock_v1003 + 2056 * (uint32)value_27 + 19);
        else
            value_161 = 0;
        memset(pointer_9, 0, 0x4040u);
        value_29 = value_161;
        value_30 = *(uint64 *)vector_81.m256_f32;
        value_23 = (int64)pointer_28;
        text_1 = text_20;
        *pointer_9 = value_26;
        *((uint32 *)pointer_9 + 2) = 0xFFFFFF;
        *((uint64 *)pointer_9 + 7) = value_29;
        *((uint64 *)pointer_9 + 6) = value_30;
        current_server_message_stamp_v1003 = value_30;
    LABEL_207:
        *(uint64 *)vector_81.m256_f32 = current_server_message_stamp_v1003;
        value_31 = *((uint32 *)&online_state_lock_v1003 + 4112 * j + 28);
        if (value_31 && value_31 != value_24 && (pointer_8[4] & 1) == 0) {
            pointer_28 = (uint128 *)value_23;
            text_3 = text_1;
            memset((char *)&online_state_lock_v1003 + 16448 * j + 96, 0, 0x4040u);
            value_23 = (int64)pointer_28;
            text_1 = text_3;
            *((uint16 *)&online_state_lock_v1003 + 8224 * j + 48) = value_26;
            *((uint32 *)&online_state_lock_v1003 + 4112 * j + 26) = 0xFFFFFF;
        }
        value_32 = *(uint64 *)vector_81.m256_f32;
        *((uint32 *)&online_state_lock_v1003 + 4112 * j + 28) = value_24;
        *((uint64 *)&online_state_lock_v1003 + 2056 * j + 18) = value_32;
        if (*((uint64 *)&online_state_lock_v1003 + 2056 * j + 19)) {
            if (!current_voice_talk_record_v1003_3)
                goto LABEL_221;
        } else {
            *((uint64 *)&online_state_lock_v1003 + 2056 * j + 19) = text_18;
            if (!current_voice_talk_record_v1003_3)
                goto LABEL_221;
        }
        if (*((uint8 *)&online_state_lock_v1003 + 16448 * j + 99) != 2 ||
            *((uint32 *)&online_state_lock_v1003 + 4112 * j + 27) == *((uint32 *)&online_state_lock_v1003 + j + 131611) ||
            ((text_4 = text_1, !is_direct_memory_access_enabled_v1003)
                 ? (write_game_memory_2 = write_game_memory_83b50((void *)game_process_pid_v1003, (int)value_163 + ((uint32)j << 14),
                                                                  (int64)&online_state_lock_v1003 + 16448 * j + 160, 0x4000))
                 : (write_game_memory_2 = copy_game_memory_direct_944a0(
                        (void *)(value_163 + (j << 14)), (uint32)((uint32)&online_state_lock_v1003 + 16448 * j) + 160, 0x4000, 1)),
             text_1 = text_4, write_game_memory_2)) {
        LABEL_221:
            if (*((uint8 *)&online_state_lock_v1003 + 16448 * j + 99) == 2)
                goto LABEL_222;
        LABEL_223:
            value_33 = *((uint8 *)&online_state_lock_v1003 + 16448 * j + 101) && !*((uint8 *)&online_state_lock_v1003 + 16448 * j + 116) ||
                       (uint64)&text_18[-*((uint64 *)&online_state_lock_v1003 + 2056 * j + 19)] >= 0xFA0;
        } else {
            *((uint32 *)&online_state_lock_v1003 + j + 131611) = *((uint32 *)&online_state_lock_v1003 + 4112 * j + 27);
            if (*((uint8 *)&online_state_lock_v1003 + 16448 * j + 99) != 2)
                goto LABEL_223;
        LABEL_222:
            value_33 = 1;
            if (*((uint32 *)&online_state_lock_v1003 + 4112 * j + 27) != *((uint32 *)&online_state_lock_v1003 + j + 131611))
                goto LABEL_223;
        }
        value_34 = *((uint8 *)&online_state_lock_v1003 + 16448 * j + 102) | value_33;
        value_35 = value_158;
        LOW8(value_35) = value_34 + value_158;
        value_36 = (uint32)online_session_status_v1003 == 2;
        *((uint8 *)&online_state_lock_v1003 + 16448 * j + 102) = value_34;
        current_session_member_count_v1003 = session_member_count_v1003;
        LOW32(value_158) = value_35;
        value_28 = value_36;
    LABEL_228:
        ++value_23;
        if (!value_28)
            break;
        text_1 += 32;
    } while (value_23 < current_session_member_count_v1003);
    value_15 = (uint64)text_18;
    value_37 = value_23;
LABEL_235:
    pthread_mutex_unlock(&online_state_lock_v1003);
    if (current_voice_talk_record_v1003_3) {
        if ((uint8)published_status_pair_v1003 != value_37 || HIGH8(published_status_pair_v1003) != (uint8)value_158) {
            LOW8(ptr_[0].m256_f32[0]) = value_37;
            BYTE1(ptr_[0].m256_f32[0]) = value_158;
            if (is_direct_memory_access_enabled_v1003) {
                if (!(uint32)copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003_3 + 48736), (uint32)ptr_, 2, 1))
                    goto LABEL_240;
            } else if (!(uint32)write_game_memory_83b50((void *)game_process_pid_v1003, (int)current_voice_talk_record_v1003_3 + 48736,
                                                        ptr_, 2)) {
            LABEL_240:
                published_status_pair_v1003 = LOW16(ptr_[0].m256_f32[0]);
            }
        }
        current_online_session_status_v1003_2 = online_session_status_v1003;
        if (published_member_slots_v1003 == 0 && (uint32)online_session_status_v1003 != 2 || value_15 < invite_cooldown_until_v1003)
            goto LABEL_346;
        LOW32(value_38) = 0;
        invite_cooldown_until_v1003 = value_15 + 250;
        memset(ptr_, 0, 0x4B4u);
        pthread_mutex_lock(&online_state_lock_v1003);
        if ((uint32)online_session_status_v1003 != 2)
            goto LABEL_293;
        value_38 = 0;
        value_39 = 0;
    LABEL_245:
        if (value_39 >= session_member_count_v1003 || value_38 > 0x1F)
            goto LABEL_292;
        pointer_10 = &((uint8 *)&session_member_slots_v1003)[32 * value_39++ + 8];
        while (1) {
            value_40 = *((uint16 *)pointer_10 - 4);
            if (value_40)
                break;
            value_41 = value_39 - session_member_count_v1003 + 1;
            ++value_39;
            pointer_10 += 32;
            if (value_41 == 1)
                goto LABEL_292;
        }
        pointer_11 = &ptr_[1].m256_f32[9 * value_38 + 5];
        pointer_12 = &online_client_data_35f96a8;
        value_42 = 0;
        while (1) {
            value_43 = *((uint16 *)pointer_12 - 4);
            if (value_43 == value_40)
                break;
            ++value_42;
            pointer_12 += 4112;
            if (value_42 == 32) {
                value_44 = 0xFFFFFF;
                LOW32(value_42) = 32;
                goto LABEL_256;
            }
        }
        value_44 = *pointer_12;
    LABEL_256:
        value_45 = *(pointer_10 - 4) & 1;
        *(uint32 *)pointer_11 = value_44 | (value_45 << 24);
        *((uint16 *)pointer_11 + 4) = *((uint16 *)pointer_10 - 3);
        if (value_43 == value_40) {
            value_46 = 16448LL * (uint32)value_42;
            value_36 = *((uint8 *)&online_state_lock_v1003 + value_46 + 99) == 2;
            *((uint8 *)pointer_11 + 10) = *((uint8 *)&online_state_lock_v1003 + value_46 + 98);
            if (value_36) {
                value_47 = *((uint32 *)&online_state_lock_v1003 + (uint32)value_42 + 131611);
                if (value_47 != *(uint32 *)((char *)&online_state_lock_v1003 + value_46 + 108)) {
                    LOW8(value_42) = -1;
                    value_47 = 0;
                }
                goto LABEL_263;
            }
        } else {
            *((uint8 *)pointer_11 + 10) = 0;
        }
        value_47 = 0;
        LOW8(value_42) = -1;
    LABEL_263:
        *((uint8 *)pointer_11 + 11) = value_42;
        *((uint32 *)pointer_11 + 1) = value_47;
        text_5 = pointer_10;
        if (value_45) {
            text_5 = "Player";
            if ((uint8)login_file_record_v1003)
                text_5 = (char *)&login_file_record_v1003;
            if (login_state_v1003 != 4)
                text_5 = "Player";
        }
        text_6 = (char *)(pointer_11 + 3);
        snprintf(text_6, 0x18u, "%s", text_5);
        if ((*(pointer_10 - 4) & 1) == 0)
            goto LABEL_291;
        text_7 = "you";
        if (notice_display_mode_v1003 != 1)
            goto LABEL_281;
        value_48 = ((int *)&notice_record_v1003)[0];
        text_7 = "you";
        if ((uint32)(((int *)&notice_record_v1003)[0] - 0x20000) < 0xFFFE0001)
            goto LABEL_281;
        value_49 = 0;
        while (1) {
            value_50 = (value_48 + value_49) >> 1;
            value_51 = 2 * value_50;
            value_52 = ((int *)&notice_record_v1003)[value_51 + 2];
            if (value_52 <= 0x50B8D09B) {
                value_50 = value_48;
                value_49 = ((value_48 + value_49) >> 1) + 1;
            } else if (value_52 == 1354289308) {
                value_53 = (uint32)((int *)&notice_record_v1003)[value_51 + 3];
                text_7 = "you";
                if (value_53 <= 0xFFFFE) {
                    text_7 = (char *)notice_record_v1003 + value_53;
                    if (!*((uint8 *)notice_record_v1003 + value_53))
                        text_7 = "you";
                }
            LABEL_281:
                value_54 = snprintf(s, 0x10u, " (%s)", text_7);
                value_55 = strlen(text_6);
                value_56 = 15;
                if (value_54 < 15)
                    value_56 = value_54;
                value_57 = 23 - value_56;
                if (23 - value_56 >= value_55)
                    value_57 = value_55;
                if (value_57 > 0) {
                    while (text_6[value_57] <= -65) {
                        if (value_57-- <= 1) {
                            value_57 = 0;
                            break;
                        }
                    }
                }
                if (value_54 <= 11)
                    snprintf(&text_6[value_57], 24LL - value_57, "%s", s);
            LABEL_291:
                ++value_38;
                if ((uint32)online_session_status_v1003 != 2) {
                LABEL_292:
                    value_15 = (uint64)text_18;
                LABEL_293:
                    pthread_mutex_unlock(&online_state_lock_v1003);
                    value_58 = online_client_data_35f9660;
                    if (online_client_data_35f9660 >= (int)value_38) {
                        value_58 = 0;
                        online_client_data_35f9660 = 0;
                    }
                    LOW8(ptr_[0].m256_f32[0]) = value_38;
                    BYTE1(ptr_[0].m256_f32[0]) = value_58;
                    text_8 = "Private";
                    if (LOW8(ymmword_4497840.m256_f32[5]) == 1)
                        text_8 = "Public";
                    value_59 = *text_8;
                    if (*text_8) {
                        pointer_13 = (uint8 *)(text_8 + 1);
                        value_60 = -2128831035;
                        do {
                            value_60 = 16777619 * (value_60 ^ value_59);
                            value_59 = *pointer_13++;
                        } while (value_59);
                    } else {
                        value_60 = -2128831035;
                    }
                    if (notice_display_mode_v1003 == 1) {
                        value_61 = ((int *)&notice_record_v1003)[0];
                        if ((uint32)(((int *)&notice_record_v1003)[0] - 0x20000) >= 0xFFFE0001) {
                            value_63 = 0;
                            do {
                                value_64 = (value_61 + value_63) >> 1;
                                value_65 = 2 * value_64;
                                if (((int *)&notice_record_v1003)[value_65 + 2] < value_60) {
                                    value_64 = value_61;
                                    value_63 = ((value_61 + value_63) >> 1) + 1;
                                } else if (((int *)&notice_record_v1003)[value_65 + 2] <= value_60) {
                                    value_66 = (uint32)((int *)&notice_record_v1003)[value_65 + 3];
                                    if (value_66 <= 0xFFFFE && *((uint8 *)notice_record_v1003 + value_66))
                                        text_8 = (char *)notice_record_v1003 + value_66;
                                    break;
                                }
                                value_61 = value_64;
                            } while (value_63 < value_64);
                        }
                    }
                    value_62 = 32;
                    if (BYTE1(ymmword_4497840.m256_f32[5]))
                        value_62 = BYTE1(ymmword_4497840.m256_f32[5]);
                    snprintf((char *)&ptr_[0].m256_f32[1], 0x30u, "%s %d/%d", text_8, value_38, value_62);
                    if (memcmp(ptr_, &published_member_slots_v1003, 0x4B4u)) {
                        if (is_direct_memory_access_enabled_v1003) {
                            if (!(uint32)copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003_3 + 48744), (uint32)ptr_,
                                                                       1204, 1))
                                goto LABEL_325;
                        } else if (!(uint32)write_game_memory_83b50((void *)game_process_pid_v1003,
                                                                    (int)current_voice_talk_record_v1003_3 + 48744, ptr_, 1204)) {
                        LABEL_325:
                            *(uint32 *)s = ++online_client_int_35f9680;
                            memcpy(&published_member_slots_v1003, ptr_, 0x4B4u);
                            if (is_direct_memory_access_enabled_v1003)
                                copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003_3 + 48740), (uint32)s, 4, 1);
                            else
                                write_game_memory_83b50((void *)game_process_pid_v1003, current_voice_talk_record_v1003_3 + 48740, s, 4);
                        }
                    }
                    current_online_session_status_v1003_2 = online_session_status_v1003;
                LABEL_346:
                    if (current_online_session_status_v1003_2 == 2) {
                        if (data_35f964c) {
                            if (data_35f964c == 1) {
                                if (online_client_data_35f9650) {
                                    value_68 = last_menu_request_stamp_v1003 == current_voice_talk_record_v1003_3;
                                    if (value_15 < online_client_data_35f9658) {
                                    LABEL_354:
                                        LOW8(text_17) = value_68;
                                        if (is_direct_memory_access_enabled_v1003)
                                            copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003_3 + 48733),
                                                                          (uint32)&text_17, 1, 1);
                                        else
                                            write_game_memory_83b50((void *)game_process_pid_v1003,
                                                                    current_voice_talk_record_v1003_3 + 48733, &text_17, 1);
                                        goto LABEL_357;
                                    }
                                }
                            }
                        } else {
                            value_68 = last_menu_request_stamp_v1003 == current_voice_talk_record_v1003_3;
                            if (!online_client_data_35f9650)
                                goto LABEL_354;
                        }
                    }
                    value_68 = 0;
                    goto LABEL_354;
                }
                goto LABEL_245;
            }
            value_48 = value_50;
            if (value_49 >= value_50) {
                text_7 = "you";
                goto LABEL_281;
            }
        }
    }
    LOW8(text_17) = 0;
LABEL_357:
    pthread_mutex_lock(&online_state_lock_v1003);
    value_69 = 0;
    value_70 = 0;
    value_71 = 0;
    do {
        value_72 = *((uint8 *)&online_state_lock_v1003 + value_70 + 99);
        LOW32(value_73) = 1;
        if (value_72 != 1) {
            LOW32(value_73) = 0;
            if (*(uint16 *)((char *)&online_state_lock_v1003 + value_70 + 96)) {
                if (!value_72 && *((uint8 *)&online_state_lock_v1003 + value_70 + 116))
                    value_73 = value_15 >= *(uint64 *)((char *)&online_state_lock_v1003 + value_70 + 136);
            }
        }
        value_69 += value_73;
        value_70 += 16448;
        value_71 |= value_72 == 3;
    } while (value_70 != 526336);
    for (k = value_71 + value_69; k > online_client_data_35f9648; ++online_client_data_35f9648) {
        if (online_client_data_35f9648 > 2)
            break;
        pthread_attr_init(s);
        pthread_attr_setdetachstate(s, 1);
        pthread_attr_setstacksize(s, 0x100000u);
        value_74 = pthread_create(ptr_, s, (void *(*)(void *))fetch_player_avatars_thread, 0);
        pthread_attr_destroy(s);
        if (value_74)
            break;
    }
    pthread_mutex_unlock(&online_state_lock_v1003);
    current_voice_talk_record_v1003 = voice_talk_record_v1003;
    BYTE2(text_17) = 0;
    LOW16(text_17) = 1;
    LOW8(text_19) = 0;
    *(uint32 *)buffer_1 = 0;
    if (!online_client_int_52003fc) {
        online_client_int_52003fc = 1;
        pointer_15 = fopen("/data/leonida/config/vi2gether.acc", "rb");
        if (!pointer_15)
            goto LABEL_385;
        pointer_16 = pointer_15;
        value_75 = 0;
        if (fread(recent_players_header_v1003, 1u, 0x108u, pointer_15) == 264 &&
            LOW32(recent_players_header_v1003[0].m256_f32[0]) == 826361650)
            value_75 = LOW32(recent_players_header_v1003[0].m256_f32[1]) < 9;
        fclose(pointer_16);
        if (value_75 && LOW32(recent_players_header_v1003[0].m256_f32[1]) != 0) {
            vector_1.m128i_i32[0] = 0x7FFFFFFF;
            vector_1.m128i_i32[1] = 0x7FFFFFFF;
            value_76 = 0;
            value_77 = 32LL * LOW32(recent_players_header_v1003[0].m256_f32[1]);
            do {
                value_79 = BYTE1(recent_players_header_v1003[value_76 / 0x20 + 1].m256_f32[0]);
                LOW8(recent_players_header_v1003[value_76 / 0x20 + 1].m256_f32[0]) =
                    LOW8(recent_players_header_v1003[value_76 / 0x20 + 1].m256_f32[0]) == 1;
                if (value_79 != 1)
                    goto LABEL_375;
                vector_3 = (Vec128)LOW32(recent_players_header_v1003[value_76 / 0x20].m256_f32[4]);
                if (AS_FLOAT(vector_3.m128_i32[0] & 0x7FFFFFFF) >= 20000.0)
                    goto LABEL_375;
                vector_4 = (Vec128)LOW32(recent_players_header_v1003[value_76 / 0x20].m256_f32[5]);
                if (AS_FLOAT(vector_4.m128_i32[0] & 0x7FFFFFFF) >= 20000.0)
                    goto LABEL_375;
                amount_1 = recent_players_header_v1003[value_76 / 0x20].m256_f32[6];
                value_78 = 0;
                if (amount_1 <= -100.0 || amount_1 >= 2000.0)
                    goto LABEL_376;
                if (AS_FLOAT(LOW32(recent_players_header_v1003[value_76 / 0x20].m256_f32[7]) & 0x7FFFFFFF) < 7.0)
                    value_78 = (v_cmpneqss(vector_3, (Vec128)0LL).m128_u8[0] | v_cmpneqss(vector_4, (Vec128)0LL).m128_u8[0]) & 1;
                else
                LABEL_375:
                    value_78 = 0;
            LABEL_376:
                BYTE1(recent_players_header_v1003[value_76 / 0x20 + 1].m256_f32[0]) = value_78;
                value_76 += 32LL;
            } while (value_77 != value_76);
        }
        if (!value_75) {
        LABEL_385:
            vector_1.m128i_i64[0] = 0;
            online_client_long_52003d8 = 0;
            *(uint128 *)recent_players_header_v1003[0].m256_f32 = 0u;
            *(uint128 *)&recent_players_header_v1003[0].m256_f32[4] = 0u;
            *(uint128 *)ymmword_52003B8.m256_f32 = 0u;
            *(uint128 *)&ymmword_52003B8.m256_f32[4] = 0u;
            *(uint128 *)ymmword_5200398.m256_f32 = 0u;
            *(uint128 *)&ymmword_5200398.m256_f32[4] = 0u;
            *(uint128 *)ymmword_5200378.m256_f32 = 0u;
            *(uint128 *)&ymmword_5200378.m256_f32[4] = 0u;
            *(uint128 *)ymmword_5200358.m256_f32 = 0u;
            *(uint128 *)&ymmword_5200358.m256_f32[4] = 0u;
            *(uint128 *)ymmword_5200338.m256_f32 = 0u;
            *(uint128 *)&ymmword_5200338.m256_f32[4] = 0u;
            *(uint128 *)ymmword_5200318.m256_f32 = 0u;
            *(uint128 *)&ymmword_5200318.m256_f32[4] = 0u;
            *(uint128 *)ymmword_52002F8.m256_f32 = 0u;
            *(uint128 *)&ymmword_52002F8.m256_f32[4] = 0u;
            recent_players_header_v1003[0].m256_f32[0] = 0.0000000028125666;
        }
    }
    if (!(uint64)account_discord_id_v1003) {
        value_80 = 1;
        value_83 = 1;
        if (LOW32(recent_players_header_v1003[0].m256_f32[1]))
            value_83 = *(uint64 *)&recent_players_header_v1003[0].m256_f32[2];
        if (is_logged_in_v1003)
            value_80 = value_83;
        if (current_voice_talk_record_v1003)
            goto LABEL_396;
        goto LABEL_627;
    }
    value_80 = 2;
    value_81 = 0xBF58476D1CE4E5B9LL * (account_discord_id_v1003 ^ ((uint64)account_discord_id_v1003 >> 30));
    value_82 = 0x94D049BB133111EBLL * (value_81 ^ (value_81 >> 27));
    if ((value_82 ^ (value_82 >> 31)) >= 3)
        value_80 = value_82 ^
                   ((0x94D049BB133111EBLL *
                     (value_81 ^
                      ((0xBF58476D1CE4E5B9LL * ((uint64)account_discord_id_v1003 ^ ((uint64)account_discord_id_v1003 >> 30))) >> 27))) >>
                    31);
    if (!current_voice_talk_record_v1003)
        goto LABEL_627;
LABEL_396:
    if (value_80 != online_client_long_52003e0 || current_voice_talk_record_v1003 != online_client_long_52003e8) {
        value_86 = LOW32(recent_players_header_v1003[0].m256_f32[1]);
        memset(ptr_, 0, 24);
        if (LOW32(recent_players_header_v1003[0].m256_f32[1])) {
            pointer_18 = &recent_players_header_v1003[0].m256_f32[2];
            value_87 = 0;
            do {
                if (*(uint64 *)pointer_18 == value_80) {
                    wide_1 = AT(uint128, pointer_18, 2);
                    value_88 = *(uint64 *)pointer_18;
                    *(uint64 *)&ptr_[0].m256_f32[4] = *((uint64 *)pointer_18 + 3);
                    value_86 = value_87;
                    *(uint128 *)ptr_[0].m256_f32 = wide_1;
                    goto LABEL_415;
                }
                ++value_87;
                pointer_18 += 8;
            } while (LOW32(recent_players_header_v1003[0].m256_f32[1]) != value_87);
            if (LOW32(recent_players_header_v1003[0].m256_f32[1]) <= 7)
                goto LABEL_410;
            value_86 = LOW32(recent_players_header_v1003[0].m256_f32[1]) - 1;
        } else {
        LABEL_410:
            ++LOW32(recent_players_header_v1003[0].m256_f32[1]);
        }
        value_88 = value_80;
    LABEL_415:
        memmove(&ymmword_52002F8.m256_f32[2], &recent_players_header_v1003[0].m256_f32[2], 32LL * value_86);
        *(uint64 *)&recent_players_header_v1003[0].m256_f32[2] = value_88;
        *(uint64 *)ymmword_52002F8.m256_f32 = *(uint64 *)&ptr_[0].m256_f32[4];
        *(uint128 *)&recent_players_header_v1003[0].m256_f32[4] = *(uint128 *)ptr_[0].m256_f32;
        BYTE1(text_17) = LOW8(ptr_[0].m256_f32[4]) != 0 && is_voice_option_enabled_v1003 == 0;
        saved_voice_option_v1003 = is_voice_option_enabled_v1003;
        BYTE2(text_17) = BYTE1(ptr_[0].m256_f32[4]);
        if (is_direct_memory_access_enabled_v1003)
            copy_game_memory_direct_944a0((char *)0x92C38LL + current_voice_talk_record_v1003, (uint32)buffer_1, 4, 0);
        else
            read_game_memory_81670((void *)game_process_pid_v1003, (uint32)0x92C38LL + current_voice_talk_record_v1003, buffer_1, 4);
        if (is_direct_memory_access_enabled_v1003)
            copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003 + 601143), (uint32)&text_19, 1, 1);
        else
            write_game_memory_83b50((void *)game_process_pid_v1003, current_voice_talk_record_v1003 + 601143, &text_19, 1);
        if (is_direct_memory_access_enabled_v1003) {
            if ((uint32)copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003 + 601124),
                                                      (uint32)&recent_players_header_v1003[0].m256_f32[4], 16, 1))
                goto LABEL_636;
        } else if ((uint32)write_game_memory_83b50((void *)game_process_pid_v1003, (int)current_voice_talk_record_v1003 + 601124,
                                                   (int64)&recent_players_header_v1003[0].m256_f32[4], 16)) {
            goto LABEL_636;
        }
        if (is_direct_memory_access_enabled_v1003) {
            if ((uint32)copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003 + 601140), (uint32)&text_17, 3, 1))
                goto LABEL_636;
        } else if ((uint32)write_game_memory_83b50((void *)game_process_pid_v1003, (int)current_voice_talk_record_v1003 + 601140, &text_17,
                                                   3)) {
            goto LABEL_636;
        }
        online_client_long_52003e0 = value_80;
        online_client_long_52003e8 = current_voice_talk_record_v1003;
        menu_box_last_value_v1003 = *(uint32 *)buffer_1;
        goto LABEL_636;
    }
    current_is_voice_option_enabled_v1003 = is_voice_option_enabled_v1003;
    if (saved_voice_option_v1003 != is_voice_option_enabled_v1003) {
        value_84 = LOW32(recent_players_header_v1003[0].m256_f32[1]);
        memset(ptr_, 0, 24);
        if (LOW32(recent_players_header_v1003[0].m256_f32[1])) {
            pointer_17 = &recent_players_header_v1003[0].m256_f32[2];
            value_85 = 0;
            do {
                if (*(uint64 *)pointer_17 == value_80) {
                    wide_2 = AT(uint128, pointer_17, 2);
                    value_89 = *(uint64 *)pointer_17;
                    *(uint64 *)&ptr_[0].m256_f32[4] = *((uint64 *)pointer_17 + 3);
                    value_84 = value_85;
                    *(uint128 *)ptr_[0].m256_f32 = wide_2;
                    goto LABEL_432;
                }
                ++value_85;
                pointer_17 += 8;
            } while (LOW32(recent_players_header_v1003[0].m256_f32[1]) != value_85);
            if (LOW32(recent_players_header_v1003[0].m256_f32[1]) <= 7)
                goto LABEL_404;
            value_84 = LOW32(recent_players_header_v1003[0].m256_f32[1]) - 1;
        } else {
        LABEL_404:
            ++LOW32(recent_players_header_v1003[0].m256_f32[1]);
        }
        value_89 = value_80;
    LABEL_432:
        memmove(&ymmword_52002F8.m256_f32[2], &recent_players_header_v1003[0].m256_f32[2], 32LL * value_84);
        vector_1.m128i_i64[0] = *(uint64 *)ptr_[0].m256_f32;
        *(uint64 *)&recent_players_header_v1003[0].m256_f32[2] = value_89;
        *(uint64 *)ymmword_52002F8.m256_f32 = *(uint64 *)&ptr_[0].m256_f32[4];
        *(uint128 *)&recent_players_header_v1003[0].m256_f32[4] = *(uint128 *)ptr_[0].m256_f32;
        BYTE1(text_17) = LOW8(ptr_[0].m256_f32[4]) != 0 && current_is_voice_option_enabled_v1003 == 0;
        if (is_direct_memory_access_enabled_v1003) {
            if (!(uint32)copy_game_memory_direct_944a0((char *)0x92C35LL + current_voice_talk_record_v1003, (uint32)&text_17 + 1, 1, 1))
                goto LABEL_434;
        } else if (!(uint32)write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)0x92C35LL + current_voice_talk_record_v1003,
                                                    (int64)&text_17 + 1, 1)) {
        LABEL_434:
            saved_voice_option_v1003 = is_voice_option_enabled_v1003;
        }
    }
    if (!is_direct_memory_access_enabled_v1003) {
        if (!(uint32)read_game_memory_81670((void *)game_process_pid_v1003, (int)current_voice_talk_record_v1003 + 601143, &text_19, 1))
            goto LABEL_439;
    LABEL_454:
        if ((uint32)online_session_status_v1003 != 2)
            goto LABEL_627;
        goto LABEL_455;
    }
    if ((uint32)copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003 + 601143), (uint32)&text_19, 1, 0))
        goto LABEL_454;
LABEL_439:
    if ((uint8)text_19 != 1)
        goto LABEL_454;
    value_90 = LOW32(recent_players_header_v1003[0].m256_f32[1]);
    memset(ptr_, 0, 24);
    if (LOW32(recent_players_header_v1003[0].m256_f32[1])) {
        pointer_19 = &recent_players_header_v1003[0].m256_f32[2];
        value_91 = 0;
        do {
            if (*(uint64 *)pointer_19 == value_80) {
                wide_3 = AT(uint128, pointer_19, 2);
                value_92 = *(uint64 *)pointer_19;
                *(uint64 *)&ptr_[0].m256_f32[4] = *((uint64 *)pointer_19 + 3);
                value_90 = value_91;
                *(uint128 *)ptr_[0].m256_f32 = wide_3;
                goto LABEL_451;
            }
            ++value_91;
            pointer_19 += 8;
        } while (LOW32(recent_players_header_v1003[0].m256_f32[1]) != value_91);
        if (LOW32(recent_players_header_v1003[0].m256_f32[1]) <= 7)
            goto LABEL_445;
        value_90 = LOW32(recent_players_header_v1003[0].m256_f32[1]) - 1;
    } else {
    LABEL_445:
        ++LOW32(recent_players_header_v1003[0].m256_f32[1]);
    }
    value_92 = value_80;
LABEL_451:
    memmove(&ymmword_52002F8.m256_f32[2], &recent_players_header_v1003[0].m256_f32[2], 32LL * value_90);
    vector_1.m128i_i64[0] = *(uint64 *)ptr_[0].m256_f32;
    *(uint64 *)&recent_players_header_v1003[0].m256_f32[2] = value_92;
    LOW8(text_19) = 0;
    *(uint64 *)ymmword_52002F8.m256_f32 = *(uint64 *)&ptr_[0].m256_f32[4];
    LOW8(value_156) = is_voice_option_enabled_v1003 == 0;
    *(uint128 *)&recent_players_header_v1003[0].m256_f32[4] = *(uint128 *)ptr_[0].m256_f32;
    LOW8(ymmword_52002F8.m256_f32[0]) = 1;
    has_menu_box_value_v1003 = 1;
    recent_players_save_at_v1003 = (int64)text_18;
    if (!is_direct_memory_access_enabled_v1003) {
        write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)0x92C35LL + current_voice_talk_record_v1003, &value_156, 1);
        if (!is_direct_memory_access_enabled_v1003)
            goto LABEL_463;
    LABEL_453:
        copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003 + 601143), (uint32)&text_19, 1, 1);
        goto LABEL_454;
    }
    copy_game_memory_direct_944a0((char *)0x92C35LL + current_voice_talk_record_v1003, (uint32)&value_156, 1, 1);
    if (is_direct_memory_access_enabled_v1003)
        goto LABEL_453;
LABEL_463:
    write_game_memory_83b50((void *)game_process_pid_v1003, current_voice_talk_record_v1003 + 601143, &text_19, 1);
    if ((uint32)online_session_status_v1003 != 2)
        goto LABEL_627;
LABEL_455:
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0((char *)0x92C38LL + current_voice_talk_record_v1003, (uint32)buffer_1, 4, 0))
            goto LABEL_627;
    } else if ((uint32)read_game_memory_81670((void *)game_process_pid_v1003, (uint32)0x92C38LL + current_voice_talk_record_v1003, buffer_1,
                                              4)) {
        goto LABEL_627;
    }
    if (*(uint32 *)buffer_1 == menu_box_last_value_v1003 ||
        (!is_direct_memory_access_enabled_v1003
             ? (game_memory_81670 =
                    read_game_memory_81670((void *)game_process_pid_v1003, (int)current_voice_talk_record_v1003 + 601148, s, 16))
             : (game_memory_81670 = copy_game_memory_direct_944a0((void *)(current_voice_talk_record_v1003 + 601148), (uint32)s, 16, 0)),
         game_memory_81670 || (vector_1.m128i_i64[0] = *(uint32 *)s, AS_FLOAT(*(uint32 *)s & 0x7FFFFFFF) >= 20000.0) ||
             AS_FLOAT(*(uint32 *)&s[4] & 0x7FFFFFFF) >= 20000.0 || *(float *)&s[8] <= -100.0 || *(float *)&s[8] >= 2000.0 ||
             AS_FLOAT(*(uint32 *)&s[12] & 0x7FFFFFFF) >= 7.0 || *(float *)s == 0.0 && *(float *)&s[4] == 0.0)) {
    LABEL_627:
        if (has_menu_box_value_v1003)
            goto LABEL_628;
    } else {
        touch_recent_player_record(value_80);
        vector_1.m128i_i64[0] = *(uint64 *)s;
        *(uint128 *)&recent_players_header_v1003[0].m256_f32[4] = *(uint128 *)s;
        BYTE1(ymmword_52002F8.m256_f32[0]) = 1;
        menu_box_last_value_v1003 = *(uint32 *)buffer_1;
        write_menu_memory_947c0(current_voice_talk_record_v1003 + 601124, s, 0x10u);
        write_menu_memory_947c0(current_voice_talk_record_v1003 + 601142, (int64)ymmword_52002F8.m256_f32 + 1, 1u);
        if (!has_menu_box_value_v1003) {
            has_menu_box_value_v1003 = 1;
            recent_players_save_at_v1003 = (int64)(text_18 + 20000);
        }
    LABEL_628:
        if ((uint64)text_18 >= recent_players_save_at_v1003 || (uint32)online_session_status_v1003 != 2) {
            has_menu_box_value_v1003 = 0;
            if (snprintf((char *)ptr_, 0x12Cu, "%s.new", "/data/leonida/config/vi2gether.acc") <= 299) {
                pointer_25 = fopen((char *)ptr_, "wb");
                if (pointer_25) {
                    pointer_26 = pointer_25;
                    value_131 = fwrite(recent_players_header_v1003, 1u, 0x108u, pointer_25) != 264;
                    if (!(value_131 | (fclose(pointer_26) != 0)) && !rename((char *)ptr_, "/data/leonida/config/vi2gether.acc"))
                        goto LABEL_636;
                    remove((char *)ptr_);
                }
            }
            log_printf_7eef0("vi2gether: the account's last place is not saved", *(double *)vector_1.m128i_i64);
        }
    }
LABEL_636:
    text_16 = text_18;
    value_156 = 1;
    value_155 = 0;
    *(uint64 *)buffer_1 = 0;
    value_132 = notice_hide_at_v1003 - 1 < (uint64)text_18;
    value_133 = notice_queue_write_count_v1003 == notice_queue_read_count_v1003;
    if ((value_132 || notice_queue_write_count_v1003 != notice_queue_read_count_v1003) && !((int *)&online_keyboard_purpose_v1003)[0] &&
        !online_keyboard_target_v1003 && (uint64)text_18 >= next_notice_at_v1003) {
        current_voice_talk_record_v1003_2 = voice_talk_record_v1003;
        if (is_direct_memory_access_enabled_v1003) {
            game_memory_direct = copy_game_memory_direct_944a0((void *)0x9200000048LL, (uint32)&value_156, 4, 0);
            if (value_156 | game_memory_direct)
                goto LABEL_713;
        LABEL_644:
            if (is_direct_memory_access_enabled_v1003) {
                if (!(uint32)copy_game_memory_direct_944a0((void *)(game_image_base_v1003 + 187707072), (uint32)&value_155, 1, 0)) {
                LABEL_648:
                    if (is_direct_memory_access_enabled_v1003) {
                        if (!(uint32)copy_game_memory_direct_944a0((void *)(game_image_base_v1003 + 187742312), (uint32)buffer_1, 8, 0)) {
                        LABEL_652:
                            if (*(uint64 *)buffer_1 != 0 && value_155 != 0) {
                                value_134 = value_132 && value_133;
                                if (value_134) {
                                    value_135 = 1;
                                    current_current_notice_text_v1003 = (uint8 *)&current_notice_text_v1003;
                                } else {
                                    value_136 = notice_queue_write_count_v1003 % 6u;
                                    value_135 = online_notice_queue_v1003[value_136 + 1536];
                                    current_current_notice_text_v1003 = &online_notice_queue_v1003[(uint32)value_136 << 8];
                                }
                                value_137 = 0x9200000060LL;
                                value_138 = 0;
                                value_139 = current_voice_talk_record_v1003_2 + 48476;
                                text_17 = 0;
                                if (current_voice_talk_record_v1003_2) {
                                    value_138 = value_135;
                                    value_137 = current_voice_talk_record_v1003_2 + 48476;
                                }
                                wide_64 = 0u;
                                memset(&vector_84, 0, sizeof(vector_84));
                                memset(&vector_83, 0, sizeof(vector_83));
                                memset(&vector_82, 0, sizeof(vector_82));
                                *(uint64 *)s = *(uint64 *)buffer_1;
                                if (value_135 != 2)
                                    value_138 = value_135;
                                *(uint64 *)&s[8] = value_137;
                                if (value_138 == 2) {
                                    wide_30 = *((uint128 *)current_current_notice_text_v1003 + 2);
                                    wide_31 = *((uint128 *)current_current_notice_text_v1003 + 3);
                                    memset(ptr_, 0, 80);
                                    ptr_[1].m256_f32[3] = -8.7084682e27;
                                    wide_32 = *(uint128 *)current_current_notice_text_v1003;
                                    wide_33 = *((uint128 *)current_current_notice_text_v1003 + 1);
                                    wide_35 = *((uint128 *)current_current_notice_text_v1003 + 5);
                                    wide_34 = *((uint128 *)current_current_notice_text_v1003 + 4);
                                    wide_37 = *((uint128 *)current_current_notice_text_v1003 + 7);
                                    wide_36 = *((uint128 *)current_current_notice_text_v1003 + 6);
                                    value_160 = 0x80000000;
                                    value_159 = 1;
                                    *(uint64 *)ptr_[2].m256_f32 = 0x4170000000000004LL;
                                    text_19 = game_image_base_v1003 + 90117264;
                                    *(uint64 *)&ptr_[2].m256_f32[4] = value_137 + 88;
                                    value_140 = *((uint64 *)current_current_notice_text_v1003 + 20);
                                    *(uint128 *)&ptr_[3].m256_f32[6] = wide_30;
                                    *(uint128 *)&ptr_[4].m256_f32[2] = wide_31;
                                    wide_39 = *((uint128 *)current_current_notice_text_v1003 + 9);
                                    wide_38 = *((uint128 *)current_current_notice_text_v1003 + 8);
                                    *(uint128 *)&ptr_[2].m256_f32[6] = wide_32;
                                    *(uint128 *)&ptr_[3].m256_f32[2] = wide_33;
                                    *(uint128 *)&ptr_[4].m256_f32[6] = wide_34;
                                    *(uint128 *)&ptr_[5].m256_f32[2] = wide_35;
                                    *(uint128 *)&ptr_[5].m256_f32[6] = wide_36;
                                    *(uint128 *)&ptr_[6].m256_f32[2] = wide_37;
                                    *(uint64 *)&ptr_[7].m256_f32[6] = value_140;
                                    *(uint128 *)&ptr_[6].m256_f32[6] = wide_38;
                                    *(uint128 *)&ptr_[7].m256_f32[2] = wide_39;
                                    value_141 = strnlen((char *)&ptr_[2].m256_f32[6], 0xA7u);
                                    value_142 = 88;
                                    if ((int64)(value_141 + 88) < 88)
                                        value_142 = value_141 + 88;
                                    value_143 = value_141 + 89;
                                    while (1) {
                                        value_144 = value_143 - 1;
                                        if ((int64)(value_143 - 1) < 89)
                                            break;
                                        value_145 = *((uint8 *)&text_20 + value_143-- + 6);
                                        if (value_145 >= -64) {
                                            value_142 = value_144 - 1;
                                            if ((uint8)value_145 < 0xC0u)
                                                value_142 = value_144;
                                            break;
                                        }
                                    }
                                    *((uint8 *)ptr_[0].m256_f32 + value_142) = 0;
                                    current_current_notice_text_v1003_2 = ptr_;
                                    value_139 = value_137;
                                LABEL_674:
                                    if (!(uint32)write_menu_memory_947c0(value_139, current_current_notice_text_v1003_2, 0x100u))
                                        goto LABEL_684;
                                } else {
                                    value_146 = 90119056;
                                    value_160 = 0x80000000;
                                    value_159 = 1;
                                    if (!value_138)
                                        value_146 = 90116176;
                                    text_19 = game_image_base_v1003 + value_146;
                                    if (current_voice_talk_record_v1003_2) {
                                        current_current_notice_text_v1003_2 = (Vec256 *)current_current_notice_text_v1003;
                                        goto LABEL_674;
                                    }
                                    wide_41 = *((uint128 *)current_current_notice_text_v1003 + 1);
                                    wide_40 = *(uint128 *)current_current_notice_text_v1003;
                                    wide_43 = *((uint128 *)current_current_notice_text_v1003 + 3);
                                    wide_42 = *((uint128 *)current_current_notice_text_v1003 + 2);
                                    wide_44 = *((uint128 *)current_current_notice_text_v1003 + 4);
                                    wide_45 = *((uint128 *)current_current_notice_text_v1003 + 6);
                                    *(uint128 *)vector_84.m256_f32 = *((uint128 *)current_current_notice_text_v1003 + 5);
                                    *(uint128 *)&vector_84.m256_f32[4] = wide_45;
                                    wide_64 = wide_44;
                                    *(uint128 *)vector_83.m256_f32 = wide_42;
                                    *(uint128 *)&vector_83.m256_f32[4] = wide_43;
                                    *(uint128 *)vector_82.m256_f32 = wide_40;
                                    *(uint128 *)&vector_82.m256_f32[4] = wide_41;
                                    value_147 = strnlen((char *)&vector_82, 0x6Fu);
                                    value_148 = 16;
                                    if ((int64)(value_147 + 16) < 16)
                                        value_148 = value_147 + 16;
                                    value_149 = value_147 + 17;
                                    while (1) {
                                        value_150 = value_149 - 1;
                                        if ((int64)(value_149 - 1) < 17)
                                            break;
                                        value_151 = *((uint8 *)&vector_81.m256_f32[7] + value_149-- + 2);
                                        if (value_151 >= -64) {
                                            value_148 = value_150 - 1;
                                            if ((uint8)value_151 < 0xC0u)
                                                value_148 = value_150;
                                            break;
                                        }
                                    }
                                    s[value_148] = 0;
                                LABEL_684:
                                    if (!(uint32)write_menu_memory_947c0(0x9200000050LL, s, 0x80u) &&
                                        !(uint32)write_menu_memory_947c0(0x920000004CLL, &value_160, 4u) &&
                                        !(uint32)write_menu_memory_947c0(0x92000000F8LL, &text_17, 8u) &&
                                        !(uint32)write_menu_memory_947c0(0x9200000040LL, &text_19, 8u) &&
                                        !(uint32)write_menu_memory_947c0(0x9200000048LL, &value_159, 4u)) {
                                        if (value_134) {
                                            notice_hide_at_v1003 = 0;
                                        } else {
                                            if (value_138 == 1) {
                                                value_152 = *current_current_notice_text_v1003;
                                                if (*current_current_notice_text_v1003) {
                                                    pointer_27 = current_current_notice_text_v1003 + 1;
                                                    value_153 = 1;
                                                    do {
                                                        value_36 = value_152 == 32;
                                                        value_152 = *pointer_27++;
                                                        value_153 += value_36;
                                                    } while (value_152);
                                                    value_154 = 300LL * value_153;
                                                } else {
                                                    value_154 = 300;
                                                }
                                                wide_53 = *((uint128 *)current_current_notice_text_v1003 + 15);
                                                *(uint128 *)ymmword_4EF5430.m256_f32 = *((uint128 *)current_current_notice_text_v1003 + 14);
                                                *(uint128 *)&ymmword_4EF5430.m256_f32[4] = wide_53;
                                                wide_54 = *((uint128 *)current_current_notice_text_v1003 + 13);
                                                *(uint128 *)ymmword_4EF5410.m256_f32 = *((uint128 *)current_current_notice_text_v1003 + 12);
                                                *(uint128 *)&ymmword_4EF5410.m256_f32[4] = wide_54;
                                                wide_55 = *((uint128 *)current_current_notice_text_v1003 + 11);
                                                *(uint128 *)ymmword_4EF53F0.m256_f32 = *((uint128 *)current_current_notice_text_v1003 + 10);
                                                *(uint128 *)&ymmword_4EF53F0.m256_f32[4] = wide_55;
                                                wide_56 = *((uint128 *)current_current_notice_text_v1003 + 9);
                                                *(uint128 *)ymmword_4EF53D0.m256_f32 = *((uint128 *)current_current_notice_text_v1003 + 8);
                                                *(uint128 *)&ymmword_4EF53D0.m256_f32[4] = wide_56;
                                                wide_58 = *((uint128 *)current_current_notice_text_v1003 + 1);
                                                wide_57 = *(uint128 *)current_current_notice_text_v1003;
                                                wide_60 = *((uint128 *)current_current_notice_text_v1003 + 3);
                                                wide_59 = *((uint128 *)current_current_notice_text_v1003 + 2);
                                                wide_62 = *((uint128 *)current_current_notice_text_v1003 + 5);
                                                wide_61 = *((uint128 *)current_current_notice_text_v1003 + 4);
                                                wide_63 = *((uint128 *)current_current_notice_text_v1003 + 7);
                                                *(uint128 *)ymmword_4EF53B0.m256_f32 = *((uint128 *)current_current_notice_text_v1003 + 6);
                                                *(uint128 *)&ymmword_4EF53B0.m256_f32[4] = wide_63;
                                                *(uint128 *)ymmword_4EF5390.m256_f32 = wide_61;
                                                *(uint128 *)&ymmword_4EF5390.m256_f32[4] = wide_62;
                                                *(uint128 *)ymmword_4EF5370.m256_f32 = wide_59;
                                                *(uint128 *)&ymmword_4EF5370.m256_f32[4] = wide_60;
                                                *(uint128 *)ymmword_4EF5350.m256_f32 = wide_57;
                                                *(uint128 *)&ymmword_4EF5350.m256_f32[4] = wide_58;
                                                notice_hide_at_v1003 = (int64)&text_18[value_154 + 3000];
                                            }
                                            ++notice_queue_write_count_v1003;
                                        }
                                        next_notice_at_v1003 = (int64)(text_18 + 1500);
                                    }
                                }
                            } else {
                                next_notice_at_v1003 = (int64)(text_16 + 500);
                            }
                        }
                    } else if (!(uint32)read_game_memory_81670((void *)game_process_pid_v1003, (int)game_image_base_v1003 + 187742312,
                                                               buffer_1, 8)) {
                        goto LABEL_652;
                    }
                }
            } else if (!(uint32)read_game_memory_81670((void *)game_process_pid_v1003, (int)game_image_base_v1003 + 187707072, &value_155,
                                                       1)) {
                goto LABEL_648;
            }
        } else {
            game_memory = read_game_memory_81670((void *)game_process_pid_v1003, 0x48u, &value_156, 4);
            if (!(value_156 | game_memory))
                goto LABEL_644;
        }
    }
LABEL_713:
    if (is_avatar_wanted_v1003 && !is_avatar_thread_busy_v1003)
        start_avatar_thread_c0f20();
    if (((int *)&online_keyboard_purpose_v1003)[0] || notice_queue_write_count_v1003 != notice_queue_read_count_v1003 ||
        account_request_length_v1003 || (uint32)pending_social_request_v1003 || DWORD2(pending_social_request_v1003)) {
        result = 50;
        if (online_client_tick_2 <= 0x32)
            return online_client_tick_2;
    } else {
        result = 50;
        if (online_client_tick_2 >= 0x33 && is_avatar_wanted_v1003 != 0)
            return result;
        return online_client_tick_2;
    }
    return result;
}
#endif

// Leaves the online and realtime sessions when the helper stops.
int64 stop_online_services_92460(void) {
    int64 result;

    if (is_online_enabled_v1003) {
        leave_realtime_session_c9080("helper stops");
        result = shutdown_online_client_ce3d0("helper stops");
        is_online_enabled_v1003 = 0;
    }
    return result;
}

// Writes to the menu's online data only if the range is allowed for that kind.
int64 write_online_box_9ce80(int arg_1, uint64 arg_2, int64 text, int64 arg_3) {
    uint64 value_1;
    uint32 value_2;
    int64 value_3;
    int is_realtime_box_write_allowed_2;

    if (arg_1 == 8) {
        value_2 = arg_3;
        value_3 = text;
        is_realtime_box_write_allowed_2 = is_realtime_box_write_allowed_a1450(arg_2, (uint32)arg_3);
        text = value_3;
        arg_3 = value_2;
        if (is_realtime_box_write_allowed_2) {
        LABEL_15:
            if (is_direct_memory_access_enabled_v1003)
                return copy_game_memory_direct_944a0((void *)arg_2, text, arg_3, 1);
            else
                return write_game_memory_83b50((void *)game_process_pid_v1003, arg_2, text, arg_3);
        }
    } else {
        value_1 = arg_2 + (uint32)arg_3;
        if (arg_1 == 6) {
            if ((uint32)session_member_capacity_v1003 <= 0x400uLL &&
                menu_arena_size_v1003 >= (uint64)(uint32)session_member_capacity_v1003 &&
                session_member_list_address_v1003 >= (uint64)menu_arena_start_address_v1003 &&
                session_member_list_address_v1003 - menu_arena_start_address_v1003 <=
                    menu_arena_size_v1003 - (uint64)(uint32)session_member_capacity_v1003 &&
                arg_2 >= session_member_list_address_v1003 && value_1 >= arg_2 &&
                value_1 <= session_member_list_address_v1003 + (uint64)(uint32)session_member_capacity_v1003) {
                goto LABEL_15;
            }
        } else if (arg_1 == 3 && online_box_address_v1003 - 1 < arg_2 && value_1 >= arg_2 && value_1 <= online_box_address_v1003 + 384) {
            goto LABEL_15;
        }
    }
    if (!online_box_write_count_v1003++)
        log_printf_7eef0("vi2gether: write kind %d at 0x%lx (%u B) refused", arg_1, arg_2, arg_3);
    return 0xFFFFFFFFLL;
}

extern Vec256 ymmword_4497E90;

// Checks that a write falls inside an allowed part of the realtime shared box.
int64 is_realtime_box_write_allowed_a1450(uint64 arg_1, uint64 arg_2) {
    int64 result;
    uint64 value_1, value_2;

    result = 0;
    if (arg_2 != 0 && *(uint64 *)ymmword_4497E90.m256_f32 - 1LL < arg_1) {
        value_1 = arg_1 - *(uint64 *)ymmword_4497E90.m256_f32;
        if (value_1 < 0x100)
            return 0;
        result = 1;
        if ((value_1 & 0xFFFFFFFFFFFFFF00LL) != 256 || arg_2 > 512 - value_1) {
            if (value_1 < 0x300)
                return 0;
            if (value_1 - 3856 < 0xFFFFFFFFFFFFF3F0LL || arg_2 > 3856 - value_1) {
                if (value_1 < 0x1000)
                    return 0;
                if (value_1 - 9488 < 0xFFFFFFFFFFFFEAF0LL || arg_2 > 9488 - value_1) {
                    if (value_1 < 0x2600)
                        return 0;
                    if (value_1 - 11280 < 0xFFFFFFFFFFFFF9F0LL || arg_2 > 11280 - value_1) {
                        if (value_1 < 0xA600)
                            return 0;
                        value_2 = value_1 & 0xFFFFFFFFFFFFFFFCLL;
                        if (((value_1 & 0xFFFFFFFFFFFFFFFCLL) != 42496 || arg_2 > 42500 - value_1) &&
                            (value_1 < 0xA680 ||
                             (value_1 - 83584 < 0xFFFFFFFFFFFF6000LL || arg_2 > 83584 - value_1) &&
                                 (value_1 < 0x14700 ||
                                  (value_2 != 83712 || arg_2 > 83716 - value_1) &&
                                      (value_1 < 0x14780 ||
                                       (value_1 - 132992 < 0xFFFFFFFFFFFF4000LL || arg_2 > 132992 - value_1) &&
                                           (value_1 < 0x207C0 || (value_2 != 133056 || arg_2 > 133060 - value_1) &&
                                                                     (value_1 < 0x28BD0 || value_1 - 416720 < 0xFFFFFFFFFFFC3000LL ||
                                                                      arg_2 > 416720 - value_1)))))) {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return result;
}

extern Vec256 ymmword_4497A9C;
extern Vec256 ymmword_4497960;
extern Vec256 ymmword_4497860;
extern _UNKNOWN loc_1000;
extern Vec256 ymmword_4497EB0;
extern Vec256 ymmword_4497C68;
extern Vec256 ymmword_4497820;
extern Vec256 ymmword_4497840;

// Receives and sends server packets and runs the online session state.
int64 online_client_tick_ba280(uint64 arg_1) {
    int current_online_server_socket_v1003;
    int128 wide_1; // rcx OVERLAPPED
    int64 value_1;
    int current_online_receive_buffer_v1003;
    uint8 online_socket_error_count_v1003_2;
    char value_2;
    int value_3;
    int16 value_4;
    uint32 current_online_packet_session_v1003;
    bool value_5;
    uint32 value_6;
    uint32 current_online_packet_status_v1003;
    int64 value_7;
    int64 value_8;
    int64 value_9;
    int current_online_server_index_v1003;
    uint64 value_10;
    int64 value_11;
    char *text;
    int64 value_12;
    int value_13;
    char value_14;
    int value_15;
    int value_16;
    uint8 value_17;
    char *text_2;
    char *text_3;
    char *text_4;
    int value_18;
    uint64 current_online_box_read_at_v1003;
    uint64 value_19;
    uint64 value_20;
    int64 result;
    float amount_1;
    int is_direct_memory_access_enabled_v1003_2;
    char value_21;
    char value_22;
    int value_23;
    char value_24;
    int current_online_session_status_v1003;
    int64 i;
    int64 j;
    char current_session_phase_v1003;
    int value_25;
    int current_is_online_connected_v1003;
    uint32 value_26;
    uint32 value_27;
    int online_connection;
    int online_connection_2;
    float *pointer_1;
    int128 wide_2;
    int64 value_28;
    int value_29;
    Vec128 vector_1;
    char current_session_state_code_v1003;
    uint64 online_next_keepalive_at_v1003_2;
    int16 value_30;
    int64 value_31;
    uint64 value_32;
    uint32 current_online_server_index_v1003_2;
    int64 value_33;
    int128 wide_3; // rdx OVERLAPPED
    uint32 value_34;
    int64 current_online_box_address_v1003;
    Vec128 vector_2;
    uint64 current_rejoin_next_try_at_v1003;
    int value_35; // ecx OVERLAPPED
    int128 wide_4;
    uint32 value_36;
    uint64 value_37;
    uint64 value_38;
    int value_39;
    uint64 value_40;
    uint32 value_41;
    uint64 value_42;
    uint32 current_online_receive_window_v1003;
    int64 value_43;
    Vec128 vector_3;
    uint32 value_44;
    bool value_45;
    int128 wide_5;
    int64 value_46;
    Vec256 vector_4;
    Vec256 vector_5;
    Vec256 vector_6;
    Vec256 vector_7;
    Vec256 dest[77];
    uint32 addr[146];

    if (!is_online_enabled_v1003)
        return 250;
    online_status_publish_at_v1003 = arg_1 + 250;
    current_online_server_socket_v1003 = online_server_socket_v1003;
    if (online_server_socket_v1003 >= 0) {
        DWORD2(wide_1) = 0;
        while (1) {
            LOW32(vector_4.m256_f32[0]) = 16;
            value_1 = recvfrom(current_online_server_socket_v1003, &online_receive_buffer_v1003, 0x5DCu, 0, addr, &vector_4);
            if (value_1 < 0)
                break;
            if (LOW32(vector_4.m256_f32[0]) < 0x10 || BYTE1(addr[0]) != 2 || (uint32)(value_1 - 1201) < 0xFFFFFB57)
                goto LABEL_8;
            current_online_receive_buffer_v1003 = (uint8)online_receive_buffer_v1003;
            if (addr[1] == online_client_data_4497a54) {
                online_socket_error_count_v1003_2 = online_socket_error_count_v1003;
                if (online_socket_error_count_v1003 == 0 || HIGH16(addr[0]) == online_client_data_4497a52) {
                    if (HIGH16(addr[0]) != online_client_data_4497a52)
                        goto LABEL_8;
                    goto LABEL_20;
                }
            } else {
                online_socket_error_count_v1003_2 = online_socket_error_count_v1003;
                if (!online_socket_error_count_v1003)
                    goto LABEL_8;
            }
            if (addr[1] != online_client_int_4497a68 || (value_2 = 1, HIGH16(addr[0]) != online_client_short_4497a66)) {
                if (addr[1] != online_client_data_4497a54 || HIGH16(addr[0]) != online_client_data_4497a52)
                    goto LABEL_8;
            LABEL_20:
                value_2 = 0;
            }
            switch (*(unsigned char *)(online_receive_buffer_v1003)) {
            case 2:
                if ((uint32)value_1 == 24)
                    goto LABEL_35;
                break;
            case 3:
            case 5:
                if ((uint32)value_1 == 8)
                    goto LABEL_25;
                break;
            case 4:
                if ((uint32)value_1 == 56)
                    goto LABEL_57;
                break;
            case 17:
                if ((uint32)value_1 == 32)
                    goto LABEL_57;
                break;
            case 19:
                if ((value_1 & 0x1F) == 0 && (uint32)(value_1 - 32) < 0x401)
                    goto LABEL_57;
                break;
            case 22:
                if ((uint32)value_1 == 40)
                    goto LABEL_57;
                break;
            case 24:
            case 31:
                if ((uint32)value_1 != 28)
                    break;
            LABEL_25:
                if (online_receive_buffer_v1003 != 5 && online_receive_buffer_v1003 != 3)
                    goto LABEL_57;
            LABEL_35:
                if (is_online_connected_v1003 != 1 || online_packet_session_v1003 != LOW32(ymmword_4497A9C.m256_f32[1]))
                    break;
                if (online_receive_buffer_v1003 == 5) {
                    if (online_packet_type_v1003 != 3)
                        break;
                    value_3 = 1;
                    LOW16(ymmword_4497960.m256_f32[4]) = HIGH8(online_packet_status_v1003);
                    if ((uint8)online_packet_status_v1003 == 18)
                        value_3 = 18;
                    goto LABEL_79;
                }
                if (online_receive_buffer_v1003 == 3) {
                    value_3 = 2;
                LABEL_79:
                    handle_server_failure_c1970(value_3, 2u);
                    break;
                }
                if (online_packet_type_v1003 == 3) {
                    online_connect_packet_tail_v1003 = online_packet_header_v1003;
                    *((uint64 *)&online_send_sequence_v1003 + 1) = 1;
                    if (!DWORD1(online_send_sequence_v1003))
                        *(uint64 *)&online_send_sequence_v1003 = 0x100000000LL;
                    online_next_connect_at_v1003 = arg_1;
                }
                break;
            case 25:
                if ((uint32)(value_1 - 44) > 0x478)
                    break;
                value_4 = (uint16)(value_1 - 44) % 0x1Au;
                goto LABEL_56;
            case 35:
                if ((uint32)value_1 == 108)
                    goto LABEL_57;
                break;
            case 36:
                if ((uint32)value_1 == 160)
                    goto LABEL_57;
                break;
            case 38:
                if ((uint32)value_1 == 28)
                    goto LABEL_57;
                break;
            case 39:
                if ((uint32)value_1 == 220)
                    goto LABEL_57;
                break;
            case 41:
                if ((uint32)(value_1 - 32) > 0x474)
                    break;
                value_4 = (uint16)(value_1 - 32) % 0x14u;
            LABEL_56:
                if (value_4)
                    break;
            LABEL_57:
                if (online_packet_type_v1003 != 3 || is_online_connected_v1003 == 0)
                    break;
                current_online_packet_session_v1003 = online_packet_session_v1003;
                if (is_online_connected_v1003 == 2) {
                    if (online_packet_status_v1003 != (uint16)online_session_id_v1003)
                        break;
                    value_5 = 0;
                } else {
                    value_5 = is_online_connected_v1003 == 1;
                    if (online_receive_buffer_v1003 != 4 && is_online_connected_v1003 == 1)
                        break;
                }
                if (online_packet_session_v1003) {
                    value_6 = online_receive_window_v1003 - online_packet_session_v1003;
                    if (((uint32)online_receive_window_v1003 < online_packet_session_v1003 ||
                         value_6 <= 0x3F && (*((uint64 *)&online_receive_window_v1003 + 1) & (1LL << value_6)) == 0) &&
                        (uint32)value_1 >= 0x18) {
                        current_online_receive_window_v1003 = online_receive_window_v1003;
                        dest[0].m256_f32[0] = 0.0;
                        *(uint64 *)&dest[0].m256_f32[1] = (uint32)online_packet_session_v1003;
                        value_45 = value_5;
                        value_44 = value_1 - 24;
                        if (!(uint32)chacha20_poly1305_decrypt_a06e0(&online_receive_key_v1003, (int64)dest,
                                                                     (int64)&online_receive_buffer_v1003, 8,
                                                                     (int64)&online_packet_header_v1003, (uint32)(value_1 - 24))) {
                            if (current_online_receive_buffer_v1003 == 4) {
                                if (value_45 && (uint32)online_packet_header_v1003 == LOW32(ymmword_4497A9C.m256_f32[1])) {
                                    current_online_packet_status_v1003 = (uint16)online_packet_status_v1003;
                                    if (online_packet_status_v1003) {
                                        if (current_online_receive_window_v1003 >= current_online_packet_session_v1003) {
                                            value_7 = *((uint64 *)&online_receive_window_v1003 + 1);
                                            _bittestandset64(&value_7,
                                                             current_online_receive_window_v1003 - current_online_packet_session_v1003);
                                        } else {
                                            LOW32(online_receive_window_v1003) = current_online_packet_session_v1003;
                                            value_7 = (*((uint64 *)&online_receive_window_v1003 + 1)
                                                       << ((uint8)current_online_packet_session_v1003 -
                                                           (uint8)current_online_receive_window_v1003)) |
                                                      1LL;
                                            if (current_online_packet_session_v1003 - current_online_receive_window_v1003 >= 0x40)
                                                value_7 = 1;
                                        }
                                        *((uint64 *)&online_receive_window_v1003 + 1) = value_7;
                                        is_online_connected_v1003 = 2;
                                        LOW16(online_session_id_v1003) = current_online_packet_status_v1003;
                                        LOW8(online_server_flag_v1003) = BYTE6(online_packet_header_v1003);
                                        current_online_server_index_v1003 = (uint8)online_server_index_v1003;
                                        online_connect_server_index_v1003 = online_server_index_v1003;
                                        has_server_value_changed_v1003 |=
                                            (uint8)online_server_index_v1003 != 3 &&
                                            connect_reply_server_value_v1003 != connect_expected_server_value_v1003;
                                        sanitize_player_name_c1a70((int64)&ymmword_4497960.m256_f32[7],
                                                                   (int64)&online_packet_header_v1003 + 8, 24);
                                        value_10 = arg_1 - online_connect_sent_at_v1003;
                                        if (arg_1 - online_connect_sent_at_v1003 >= 0xFFFE)
                                            value_10 = 65534;
                                        online_ping_ms_v1003 = value_10;
                                        online_last_receive_at_v1003 = arg_1;
                                        online_next_keepalive_at_v1003 = arg_1 + 1000;
                                        HIGH16(ymmword_4497820.m256_f32[1]) = (HIGH16(ymmword_4497820.m256_f32[1]) & 0xFFF6) + 1;
                                        log_printf_7eef0(
                                            "vi2gether: server ok cid %u rtt %u ms over %s, version %s", current_online_packet_status_v1003,
                                            value_10,
                                            *(uint64 *)((char *)&pointer_a396d0 + (uint32)(16 * current_online_server_index_v1003)),
                                            &ymmword_4497960.m256_f32[7]);
                                    }
                                }
                            } else {
                                if (current_online_receive_window_v1003 >= current_online_packet_session_v1003) {
                                    value_8 =
                                        *((uint64 *)&online_receive_window_v1003 + 1) |
                                        (1LL << ((uint8)current_online_receive_window_v1003 - (uint8)current_online_packet_session_v1003));
                                } else {
                                    LOW32(online_receive_window_v1003) = current_online_packet_session_v1003;
                                    value_8 =
                                        (*((uint64 *)&online_receive_window_v1003 + 1)
                                         << ((uint8)current_online_packet_session_v1003 - (uint8)current_online_receive_window_v1003)) |
                                        1LL;
                                    if (current_online_packet_session_v1003 - current_online_receive_window_v1003 >= 0x40)
                                        value_8 = 1;
                                }
                                value_9 = value_44;
                                *((uint64 *)&online_receive_window_v1003 + 1) = value_8;
                                switch (current_online_receive_buffer_v1003) {
                                case 17:
                                    if ((uint32)(arg_1 - online_packet_header_v1003) <= 0x270F)
                                        online_ping_ms_v1003 = arg_1 - online_packet_header_v1003;
                                    if (value_2) {
                                        log_printf_7eef0("vi2gether: %s answers again",
                                                         *((char **)&pointer_a396d0 + 2 * (uint32)online_socket_error_count_v1003_2));
                                        start_server_transport_c1cc0((uint8)online_socket_error_count_v1003);
                                    }
                                    if ((uint32)online_session_status_v1003 == 2)
                                        online_next_keepalive_at_v1003 = arg_1 + 2000;
                                    BYTE2(ymmword_4497820.m256_f32[1]) &= ~8u;
                                    online_last_receive_at_v1003 = arg_1;
                                    online_socket_error_count_v1003 = 0;
                                    if ((uint32)online_session_status_v1003 != 2 || BYTE6(online_packet_header_v1003)) {
                                        online_missed_reply_count_v1003 = 0;
                                    } else if (++online_missed_reply_count_v1003 == 2) {
                                        begin_session_rejoin_c1f30("the server has us in no session", 0, arg_1);
                                    }
                                    goto LABEL_8;
                                case 19:
                                    if ((uint8)session_phase_v1003 == 2 && (uint32)session_request_state_v1003 &&
                                        session_state_code_v1003 == 18 &&
                                        (uint16)online_packet_header_v1003 == WORD1(online_session_id_v1003)) {
                                        LOW32(session_request_state_v1003) = 0;
                                        handle_rejoin_member_list_c21a0(value_44);
                                    }
                                    goto LABEL_8;
                                case 22:
                                    if (online_session_status_v1003 != 1 || !(uint32)session_request_state_v1003 ||
                                        (uint16)online_packet_header_v1003 != WORD1(online_session_id_v1003))
                                        goto LABEL_8;
                                    LOW32(session_request_state_v1003) = 0;
                                    online_client_short_4497b98 = 0;
                                    online_client_short_4497b9a = 0;
                                    online_client_byte_4497b9c = 0;
                                    online_client_byte_4497b9d = 0;
                                    online_client_byte_4497b9e = 0;
                                    online_client_byte_4497b9f = 0;
                                    online_client_byte_4497ba0 = 0;
                                    online_client_byte_4497ba1 = 0;
                                    online_client_byte_4497ba2 = 0;
                                    online_client_byte_4497ba3 = 0;
                                    online_client_byte_4497ba4 = 0;
                                    online_client_byte_4497ba5 = 0;
                                    online_client_byte_4497ba6 = 0;
                                    online_client_byte_4497ba7 = 0;
                                    online_client_byte_4497ba8 = 0;
                                    online_client_byte_4497ba9 = 0;
                                    online_client_byte_4497baa = 0;
                                    online_client_byte_4497bab = 0;
                                    online_client_byte_4497bac = 0;
                                    online_client_byte_4497bad = 0;
                                    online_client_byte_4497bae = 0;
                                    online_client_byte_4497baf = 0;
                                    online_client_byte_4497bb0 = 0;
                                    online_client_byte_4497bb1 = 0;
                                    online_client_byte_4497bb2 = 0;
                                    online_client_byte_4497bb3 = 0;
                                    online_client_byte_4497bb4 = 0;
                                    online_client_byte_4497bb5 = 0;
                                    online_client_byte_4497bb6 = 0;
                                    online_client_byte_4497bb7 = 0;
                                    online_client_byte_4497bb8 = 0;
                                    online_client_byte_4497bb9 = 0;
                                    online_client_byte_4497bba = 0;
                                    online_client_byte_4497bbb = 0;
                                    online_client_byte_4497bbc = 0;
                                    online_client_byte_4497bbd = 0;
                                    online_client_byte_4497bbe = 0;
                                    online_client_byte_4497bbf = 0;
                                    online_client_byte_4497bc0 = 0;
                                    online_client_byte_4497bc1 = 0;
                                    online_client_byte_4497bc2 = 0;
                                    online_client_byte_4497bc3 = 0;
                                    online_client_byte_4497bc4 = 0;
                                    online_client_byte_4497bc5 = 0;
                                    online_client_byte_4497bc6 = 0;
                                    online_client_byte_4497bc7 = 0;
                                    online_client_byte_4497bc8 = 0;
                                    online_client_byte_4497bc9 = 0;
                                    online_client_byte_4497bca = 0;
                                    online_client_byte_4497bcb = 0;
                                    if (BYTE2(online_packet_header_v1003)) {
                                        LOW16(ymmword_4497960.m256_f32[4]) = WORD4(online_packet_header_v1003);
                                        LOW32(value_11) = 13;
                                        if ((BYTE2(online_packet_header_v1003) & 0xF8) == 16 || BYTE2(online_packet_header_v1003) < 0xEu) {
                                            value_11 = BYTE2(online_packet_header_v1003);
                                            text = "?";
                                            if (BYTE2(online_packet_header_v1003) > 0x17u)
                                                goto LABEL_156;
                                        }
                                        goto LABEL_155;
                                    }
                                    if (!DWORD1(online_packet_header_v1003) || !WORD4(online_packet_header_v1003)) {
                                        LOW16(ymmword_4497960.m256_f32[4]) = 0;
                                        LOW32(value_11) = 13;
                                    LABEL_155:
                                        value_11 = (uint32)value_11;
                                        text = online_client_pointer_a39750[(uint32)value_11];
                                    LABEL_156:
                                        text_4 = &byte_a816a4;
                                        if (BYTE2(online_packet_header_v1003) == 17)
                                            text_4 = ", locked";
                                        log_printf_7eef0("vi2gether: refused (%s%s)", text, text_4, value_11);
                                        memset(&session_member_slots_v1003, 0, 0x800u);
                                        session_member_count_v1003 = 0;
                                        memset(&session_member_table_v1003, 0, 0x810u);
                                        has_roster_sequence_v1003 = 0;
                                        own_session_member_id_v1003 = 0;
                                        roster_entry_count_v1003 = 0;
                                        session_player_counts_v1003 = 0;
                                        session_voice_state_v1003 = 0;
                                        online_session_status_v1003 = 0;
                                        if (BYTE2(online_packet_header_v1003)) {
                                            value_18 = 13;
                                            if ((BYTE2(online_packet_header_v1003) & 0xF8) == 0x10)
                                                value_18 = BYTE2(online_packet_header_v1003);
                                            if (BYTE2(online_packet_header_v1003) < 0xEu)
                                                value_18 = BYTE2(online_packet_header_v1003);
                                        } else {
                                            value_18 = 13;
                                        }
                                        value_13 = -value_18;
                                        goto LABEL_166;
                                    }
                                    value_17 = HIGH8(online_packet_header_v1003);
                                    LOW32(own_session_member_id_v1003) = DWORD1(online_packet_header_v1003);
                                    WORD2(own_session_member_id_v1003) = WORD4(online_packet_header_v1003);
                                    HIGH32(online_session_status_v1003) = 1;
                                    online_client_long_4497c18 = arg_1;
                                    online_next_keepalive_at_v1003 = arg_1;
                                    if (HIGH8(online_packet_header_v1003) >= 0x41u)
                                        value_17 = 0;
                                    text_2 = "joined";
                                    if ((uint8)session_phase_v1003 == 3)
                                        text_2 = "created";
                                    LOW8(session_player_counts_v1003) = BYTE3(online_packet_header_v1003) & 1;
                                    text_3 = ", public";
                                    if ((BYTE3(online_packet_header_v1003) & 1) == 0)
                                        text_3 = &byte_a816a4;
                                    *(uint16 *)((char *)&session_player_counts_v1003 + 3) = WORD6(online_packet_header_v1003);
                                    BYTE2(session_player_counts_v1003) = BYTE14(online_packet_header_v1003);
                                    BYTE1(session_player_counts_v1003) = value_17;
                                    log_printf_7eef0("vi2gether: session %08x %s as m%u, %u/%u%s", DWORD1(online_packet_header_v1003),
                                                     text_2, WORD4(online_packet_header_v1003), BYTE14(online_packet_header_v1003),
                                                     value_17, text_3);
                                    break;
                                case 24:
                                    if (!(uint32)session_request_state_v1003 || session_state_code_v1003 != 23 ||
                                        (uint16)online_packet_header_v1003 != WORD1(online_session_id_v1003))
                                        goto LABEL_8;
                                    LOW32(session_request_state_v1003) = 0;
                                    if ((uint32)online_session_status_v1003 == 3)
                                        LOW32(online_session_status_v1003) = 0;
                                    if ((uint8)session_phase_v1003 != 5)
                                        goto LABEL_8;
                                    value_13 = 0;
                                    value_14 = 0;
                                    goto LABEL_167;
                                case 25:
                                    handle_roster_packet_c2660(value_44, arg_1);
                                    goto LABEL_8;
                                case 31:
                                    value_15 = 13;
                                    if ((BYTE2(online_packet_header_v1003) & 0xF8) == 0x10)
                                        value_15 = BYTE2(online_packet_header_v1003);
                                    if ((uint8)(BYTE2(online_packet_header_v1003) - 1) < 0xDu)
                                        value_15 = BYTE2(online_packet_header_v1003);
                                    if ((online_packet_header_v1003 & 0x8000u) != 0LL)
                                        goto LABEL_142;
                                    if ((uint16)online_packet_header_v1003) {
                                        if ((uint32)session_request_state_v1003 &&
                                            (uint16)online_packet_header_v1003 == WORD1(online_session_id_v1003)) {
                                            LOW32(session_request_state_v1003) = 0;
                                            online_client_short_4497b98 = 0;
                                            online_client_short_4497b9a = 0;
                                            online_client_byte_4497b9c = 0;
                                            online_client_byte_4497b9d = 0;
                                            online_client_byte_4497b9e = 0;
                                            online_client_byte_4497b9f = 0;
                                            online_client_byte_4497ba0 = 0;
                                            online_client_byte_4497ba1 = 0;
                                            online_client_byte_4497ba2 = 0;
                                            online_client_byte_4497ba3 = 0;
                                            online_client_byte_4497ba4 = 0;
                                            online_client_byte_4497ba5 = 0;
                                            online_client_byte_4497ba6 = 0;
                                            online_client_byte_4497ba7 = 0;
                                            online_client_byte_4497ba8 = 0;
                                            online_client_byte_4497ba9 = 0;
                                            online_client_byte_4497baa = 0;
                                            online_client_byte_4497bab = 0;
                                            online_client_byte_4497bac = 0;
                                            online_client_byte_4497bad = 0;
                                            online_client_byte_4497bae = 0;
                                            online_client_byte_4497baf = 0;
                                            online_client_byte_4497bb0 = 0;
                                            online_client_byte_4497bb1 = 0;
                                            online_client_byte_4497bb2 = 0;
                                            online_client_byte_4497bb3 = 0;
                                            online_client_byte_4497bb4 = 0;
                                            online_client_byte_4497bb5 = 0;
                                            online_client_byte_4497bb6 = 0;
                                            online_client_byte_4497bb7 = 0;
                                            online_client_byte_4497bb8 = 0;
                                            online_client_byte_4497bb9 = 0;
                                            online_client_byte_4497bba = 0;
                                            online_client_byte_4497bbb = 0;
                                            online_client_byte_4497bbc = 0;
                                            online_client_byte_4497bbd = 0;
                                            online_client_byte_4497bbe = 0;
                                            online_client_byte_4497bbf = 0;
                                            online_client_byte_4497bc0 = 0;
                                            online_client_byte_4497bc1 = 0;
                                            online_client_byte_4497bc2 = 0;
                                            online_client_byte_4497bc3 = 0;
                                            online_client_byte_4497bc4 = 0;
                                            online_client_byte_4497bc5 = 0;
                                            online_client_byte_4497bc6 = 0;
                                            online_client_byte_4497bc7 = 0;
                                            online_client_byte_4497bc8 = 0;
                                            online_client_byte_4497bc9 = 0;
                                            online_client_byte_4497bca = 0;
                                            online_client_byte_4497bcb = 0;
                                            value_16 = value_15;
                                            if ((online_session_status_v1003 & 0xFFFFFFFD) == 1) {
                                                memset(&session_member_slots_v1003, 0, 0x800u);
                                                session_member_count_v1003 = 0;
                                                memset(&session_member_table_v1003, 0, 0x810u);
                                                has_roster_sequence_v1003 = 0;
                                                own_session_member_id_v1003 = 0;
                                                roster_entry_count_v1003 = 0;
                                                session_player_counts_v1003 = 0;
                                                session_voice_state_v1003 = 0;
                                                online_session_status_v1003 = 0;
                                            }
                                            if ((uint8)session_phase_v1003 != 5)
                                                LOW16(ymmword_4497960.m256_f32[4]) = BYTE3(online_packet_header_v1003);
                                            value_13 = -value_16;
                                            if ((uint8)session_phase_v1003 == 5)
                                                value_13 = 0;
                                        LABEL_166:
                                            value_14 = 3;
                                        LABEL_167:
                                            finish_session_rejoin_c2420(value_13, value_14);
                                        }
                                    } else {
                                        BYTE2(ymmword_4497820.m256_f32[5]) = value_15;
                                        BYTE2(ymmword_4497840.m256_f32[5]) = 3;
                                        LOW16(ymmword_4497960.m256_f32[4]) = BYTE3(online_packet_header_v1003);
                                    }
                                    goto LABEL_8;
                                case 35:
                                case 36:
                                case 38:
                                case 39:
                                    goto LABEL_142;
                                case 41:
                                    update_player_pings_c6c30(value_44);
                                    value_9 = value_44;
                                LABEL_142:
                                    handle_server_message_c6d20(current_online_receive_buffer_v1003, value_9, arg_1);
                                    goto LABEL_8;
                                case 42:
                                    if ((uint32)online_session_status_v1003 == 2) {
                                        clock_gettime(4, dest);
                                        value_12 = *(uint64 *)&dest[0].m256_f32[2] >> 3;
                                        wide_1 = 0u;
                                        handle_realtime_packet_c2dd0(
                                            value_44, 1000000LL * *(uint64 *)dest[0].m256_f32 +
                                                          ((uint64)((*(int128 *)((char *)&wide_1 - 8) * (uint128)0LL) >> 64) >> 4));
                                    }
                                    goto LABEL_8;
                                default:
                                    goto LABEL_8;
                                }
                            }
                        }
                    }
                }
                break;
            case 42:
                if ((uint32)(value_1 - 44) < 0x481)
                    goto LABEL_57;
                break;
            default:
                break;
            }
        LABEL_8:
            if (DWORD2(wide_1) <= 0x5E) {
                current_online_server_socket_v1003 = online_server_socket_v1003;
                ++DWORD2(wide_1);
                if (online_server_socket_v1003 >= 0)
                    continue;
            }
            break;
        }
    }
    current_online_box_read_at_v1003 = online_box_read_at_v1003;
    value_19 = arg_1;
    if (arg_1 >= online_box_read_at_v1003) {
        value_20 = arg_1 + 16;
        if (!online_client_int_4497a48)
            value_20 = arg_1 + 100;
        online_box_read_at_v1003 = value_20;
        if (is_direct_memory_access_enabled_v1003) {
            if ((uint32)copy_game_memory_direct_944a0((void *)(online_box_address_v1003 + 384), (uint32)&vector_4, 128, 0))
                goto LABEL_225;
        } else if ((uint32)read_game_memory_81670((void *)game_process_pid_v1003, (int)online_box_address_v1003 + 384, &vector_4, 128)) {
            goto LABEL_225;
        }
        dest[12] = vector_4;
        dest[15] = vector_7;
        dest[14] = vector_6;
        dest[13] = vector_5;
        amount_1 = vector_4.m256_f32[0];
        online_client_int_4497a48 = BYTE2(vector_4.m256_f32[1]);
        if ((LOW32(vector_4.m256_f32[0]) == LOW32(ymmword_4497820.m256_f32[3])) | LOW8(vector_4.m256_f32[0]) & 1 ||
            LOW32(ymmword_4497820.m256_f32[4]) == 1 && (uint8)(LOW8(dest[12].m256_f32[1]) - 7) < 0xFEu) {
            goto LABEL_225;
        }
        is_direct_memory_access_enabled_v1003_2 =
            is_direct_memory_access_enabled_v1003
                ? copy_game_memory_direct_944a0((void *)(online_box_address_v1003 + 384), (uint32)&addr[96], 128, 0)
                : read_game_memory_81670((void *)game_process_pid_v1003, (int)online_box_address_v1003 + 384, (int64)&addr[96], 128);
        if (is_direct_memory_access_enabled_v1003_2 || addr[96] != LOW32(amount_1))
            goto LABEL_225;
        memcpy(dest, addr, 0x200u);
        if (LOW32(ymmword_4497820.m256_f32[4]) == 1)
            finish_session_rejoin_c2420(-8, 3);
        if (rejoin_deadline_at_v1003) {
            rejoin_deadline_at_v1003 = 0;
            session_phase_v1003 = 0;
            LOW32(session_request_state_v1003) = 0;
            BYTE2(ymmword_4497820.m256_f32[1]) &= ~0x20u;
            if ((uint32)online_session_status_v1003 == 1 && LOW8(dest[12].m256_f32[1]) != 5) {
                memset(&session_member_slots_v1003, 0, 0x800u);
                session_member_count_v1003 = 0;
                memset(&session_member_table_v1003, 0, 0x810u);
                has_roster_sequence_v1003 = 0;
                own_session_member_id_v1003 = 0;
                roster_entry_count_v1003 = 0;
                session_player_counts_v1003 = 0;
                session_voice_state_v1003 = 0;
                online_session_status_v1003 = 0;
            }
        }
        LOW32(ymmword_4497820.m256_f32[4]) = 1;
        BYTE2(ymmword_4497840.m256_f32[5]) = 0;
        BYTE2(ymmword_4497820.m256_f32[5]) = 0;
        LOW16(ymmword_4497960.m256_f32[4]) = 0;
        publish_online_status_c1700();
        ymmword_4497820.m256_f32[3] = dest[12].m256_f32[0];
        if (!(uint32)write_online_box_9ce80(3, online_box_address_v1003 + 12, (int64)&ymmword_4497820.m256_f32[3], 4)) {
            ymmword_4497C68.m256_f32[3] = ymmword_4497820.m256_f32[3];
            LOW8(session_phase_v1003) = LOW8(dest[12].m256_f32[1]);
            switch (LOW8(dest[12].m256_f32[1])) {
            case 1:
                if (!(uint32)sanitize_player_name_c1a70(&wide_5, (int64)&dest[13], 24))
                    goto LABEL_218;
                *(uint64 *)&ymmword_4497860.m256_f32[2] = value_46;
                *(uint128 *)&ymmword_4497840.m256_f32[6] = wide_5;
                log_printf_7eef0("vi2gether: nick '%s'", (char *)&wide_5);
                goto LABEL_214;
            case 2:
            case 3:
            case 4:
            case 7:
                value_21 = 2;
                session_identifier_v1003 = *(uint64 *)&dest[12].m256_f32[2];
                if (BYTE1(dest[12].m256_f32[1]) >= 3u)
                    value_21 = BYTE1(dest[12].m256_f32[1]);
                value_22 = 8;
                if ((uint8)value_21 < 8u)
                    value_22 = value_21;
                HIGH8(session_extra_flags_v1003) = HIGH8(dest[12].m256_f32[1]) & 1;
                LOW8(session_extra_flags_v1003) = value_22;
                session_descriptor_v1003 = 0u;
                if ((HIGH8(dest[12].m256_f32[1]) & 1) != 0)
                    session_descriptor_v1003 = *(uint128 *)&dest[13].m256_f32[6];
                session_member_list_address_v1003 = *(uint64 *)&dest[12].m256_f32[6];
                session_member_capacity_v1003 = LOW32(dest[12].m256_f32[4]);
                if (is_online_key_missing_v1003) {
                    value_23 = -13;
                    value_24 = 1;
                } else {
                    if (LOW8(dest[12].m256_f32[1]) == 2) {
                        value_23 = -13;
                        if ((uint32)(LOW32(dest[12].m256_f32[4]) - 1025) >= 0xFFFFFC1F) {
                            if ((uint32)read_menu_arena_bounds_cc4c0() ||
                                menu_arena_size_v1003 < (uint64)(uint32)session_member_capacity_v1003) {
                            LABEL_205:
                                value_23 = -13;
                            } else if (session_member_list_address_v1003 >= (uint64)menu_arena_start_address_v1003) {
                                value_19 = arg_1;
                                value_23 = -13;
                                if (session_member_list_address_v1003 - menu_arena_start_address_v1003 <=
                                    menu_arena_size_v1003 - (uint64)(uint32)session_member_capacity_v1003) {
                                LABEL_221:
                                    for (i = 0; i != 512; ++i)
                                        *((uint8 *)dest[0].m256_f32 + i) = 0;
                                    for (j = 0; j != 512; ++j)
                                        *((uint8 *)addr + j) = 0;
                                    goto LABEL_225;
                                }
                            } else {
                                value_19 = arg_1;
                                value_23 = -13;
                            }
                        }
                    } else if (LOW8(ymmword_4497840.m256_f32[6])) {
                        if (!(uint32)online_session_status_v1003)
                            goto LABEL_221;
                        value_23 = -8;
                    } else {
                    LABEL_218:
                        value_23 = -9;
                    }
                    value_24 = 3;
                }
            LABEL_220:
                finish_session_rejoin_c2420(value_23, value_24);
                goto LABEL_221;
            case 5:
                LOW32(session_request_state_v1003) = 0;
                current_online_session_status_v1003 = online_session_status_v1003;
                if ((uint32)online_session_status_v1003 && (uint32)online_session_status_v1003 != 3) {
                    leave_online_session_c1010("menu", 0, arg_1);
                    current_online_session_status_v1003 = online_session_status_v1003;
                }
                if (current_online_session_status_v1003 == 3)
                    goto LABEL_221;
                goto LABEL_214;
            case 6:
                shutdown_online_client_ce3d0("offline, menu");
            LABEL_214:
                value_23 = 0;
                value_24 = 0;
                goto LABEL_220;
            default:
                goto LABEL_205;
            }
        }
        *(uint64 *)&ymmword_4497820.m256_f32[3] = LOW32(ymmword_4497C68.m256_f32[3]);
    LABEL_225:
        current_online_box_read_at_v1003 = online_box_read_at_v1003;
    }
    if (current_online_box_read_at_v1003 < online_status_publish_at_v1003)
        online_status_publish_at_v1003 = current_online_box_read_at_v1003;
    current_session_phase_v1003 = session_phase_v1003;
    if ((uint8)session_phase_v1003 > 7u)
        goto LABEL_258;
    value_25 = 156;
    if (!_bittest(&value_25, (uint8)session_phase_v1003))
        goto LABEL_258;
    current_is_online_connected_v1003 = is_online_connected_v1003;
    if (HIGH8(session_phase_v1003) != 0 || is_online_connected_v1003 == 1)
        goto LABEL_259;
    if (!is_online_connected_v1003 || (BYTE2(ymmword_4497820.m256_f32[1]) & 8) != 0) {
        online_connection = open_online_connection_ce470(value_19);
        if (online_connection) {
            online_connection_2 = online_connection;
            log_printf_7eef0("vi2gether: server failed (%s)", online_client_pointer_a39750[online_connection]);
            is_online_connected_v1003 = 0;
            if ((online_session_status_v1003 & 0xFFFFFFFD) == 1) {
                memset(&session_member_slots_v1003, 0, 0x800u);
                session_member_count_v1003 = 0;
                memset(&session_member_table_v1003, 0, 0x810u);
                has_roster_sequence_v1003 = 0;
                own_session_member_id_v1003 = 0;
                roster_entry_count_v1003 = 0;
                session_player_counts_v1003 = 0;
                session_voice_state_v1003 = 0;
                online_session_status_v1003 = 0;
            }
            if ((uint8)session_phase_v1003) {
                finish_session_rejoin_c2420(-online_connection_2, 1);
            } else {
                BYTE2(ymmword_4497820.m256_f32[5]) = online_connection_2;
                BYTE2(ymmword_4497840.m256_f32[5]) = 1;
            }
            close_online_connection_c7dd0();
        }
        goto LABEL_258;
    }
    if ((uint8)session_phase_v1003 == 2) {
        value_26 = 18;
        value_27 = 8;
        memset(dest, 0, 52);
        LOW16(dest[0].m256_f32[0]) = ++WORD1(online_session_id_v1003);
        dest[0].m256_f32[1] = *((float *)&session_identifier_v1003 + 1);
    } else {
        if (is_logged_in_v1003 && (published_session_id_v1003 != (uint16)online_session_id_v1003 || HIGH32(account_request_state_v1003) ||
                                   account_request_length_v1003 && account_request_type_v1003 == 34))
            goto LABEL_258;
        pointer_1 = &dest[0].m256_f32[3];
        memset(dest, 0, 52);
        wide_2 = *(uint128 *)&ymmword_4497840.m256_f32[6];
        LOW16(dest[0].m256_f32[0]) = ++WORD1(online_session_id_v1003);
        if ((uint8)session_phase_v1003 != 4)
            pointer_1 = &dest[0].m256_f32[2];
        dest[0].m256_f32[((uint8)session_phase_v1003 == 4) + 1] = *((float *)&session_identifier_v1003 + 1);
        value_28 = *(uint64 *)&ymmword_4497860.m256_f32[2];
        *(uint128 *)pointer_1 = wide_2;
        *((uint64 *)pointer_1 + 2) = value_28;
        if (current_session_phase_v1003 == 7) {
            online_session_status_v1003 = 1;
            has_roster_sequence_v1003 = 0;
            memset(&session_member_table_v1003, 0, 0x810u);
            value_26 = 28;
            value_27 = 32;
        } else {
            *(uint128 *)&dest[1].m256_f32[current_session_phase_v1003 == 4] = session_descriptor_v1003;
            if (current_session_phase_v1003 == 3) {
                online_session_status_v1003 = 1;
                has_roster_sequence_v1003 = 0;
                HIGH16(dest[0].m256_f32[0]) = session_extra_flags_v1003;
                LOW8(dest[1].m256_f32[4]) = voice_mode_bits_v1003 & 7;
                memset(&session_member_table_v1003, 0, 0x810u);
                value_26 = 20;
            } else {
                online_session_status_v1003 = 1;
                has_roster_sequence_v1003 = 0;
                if (current_session_phase_v1003 == 4) {
                    LOW32(dest[0].m256_f32[1]) = session_identifier_v1003;
                    memset(&session_member_table_v1003, 0, 0x810u);
                    value_26 = 21;
                } else {
                    memset(&session_member_table_v1003, 0, 0x810u);
                    value_26 = 28;
                }
            }
            value_27 = 52;
        }
    }
    HIGH8(session_phase_v1003) = 1;
    session_state_code_v1003 = value_26;
    LOW32(session_request_state_v1003) = value_27;
    HIGH32(session_request_state_v1003) = 5;
    session_retry_at_v1003 = value_19 + 500;
    memcpy(&online_client_short_4497b98, dest, value_27);
    send_encrypted_packet_cec90((void *)value_26, (int)&online_client_short_4497b98, value_27);
    memset(dest, 0, 52);
LABEL_258:
    current_is_online_connected_v1003 = is_online_connected_v1003;
LABEL_259:
    if (current_is_online_connected_v1003 != 1)
        goto LABEL_292;
    if (value_19 < online_next_connect_at_v1003 && ((uint8)online_server_index_v1003 != 3 || !is_tunnel_thread_started_v1003 ||
                                                    tunnel_active_generation_v1003 != tunnel_generation_v1003))
        goto LABEL_281;
    if ((int)online_send_sequence_v1003 < *((uint8 *)&pointer_a396d0 + 16 * (uint32)(uint8)online_server_index_v1003 + 8) &&
        ((uint8)online_server_index_v1003 != 3 || !is_tunnel_thread_started_v1003 ||
         tunnel_active_generation_v1003 != tunnel_generation_v1003)) {
        if (DWORD2(online_send_sequence_v1003) != 0 && HIGH_INT32(online_send_sequence_v1003) >= 3) {
            online_connect_packet_tail_v1003 = 0u;
            DWORD2(online_send_sequence_v1003) = 0;
        } else if (DWORD2(online_send_sequence_v1003)) {
            value_29 = HIGH32(online_send_sequence_v1003) + 1;
            goto LABEL_279;
        }
        value_29 = 0;
    LABEL_279:
        HIGH32(online_send_sequence_v1003) = value_29;
        if ((uint8)online_server_index_v1003 != 3 &&
            (uint64)online_send_sequence_v1003 == *((uint8 *)&pointer_a396d0 + 16 * (uint32)(uint8)online_server_index_v1003 + 8) >> 1 &&
            __inet_pton(2, "157.180.59.31", dest) == 1 && LOW32(dest[0].m256_f32[0]) != connect_reply_server_value_v1003) {
            connect_reply_server_value_v1003 = LOW32(dest[0].m256_f32[0]);
            start_server_transport_c1cc0((uint8)online_server_index_v1003);
            online_connect_sent_at_v1003 = value_19;
            log_printf_7eef0("vi2gether: no answer from the DNS address, trying the pinned address");
        }
        LOW32(online_send_sequence_v1003) = online_send_sequence_v1003 + 1;
        online_next_connect_at_v1003 = value_19 + *((uint16 *)&pointer_a396d0 + 8 * (uint32)(uint8)online_server_index_v1003 + 5);
        sendto(online_server_socket_v1003, &online_connect_packet_v1003, 0x60u, 0, &online_server_address_v1003, 0x10u);
    LABEL_281:
        if (is_online_connected_v1003 != 1)
            goto LABEL_292;
        goto LABEL_282;
    }
    if ((uint32)send_connect_request_ceaa0(value_19))
        goto LABEL_281;
    log_printf_7eef0("vi2gether: server failed (%s)", "SERVER");
    is_online_connected_v1003 = 0;
    if ((online_session_status_v1003 & 0xFFFFFFFD) == 1) {
        memset(&session_member_slots_v1003, 0, 0x800u);
        session_member_count_v1003 = 0;
        memset(&session_member_table_v1003, 0, 0x810u);
        has_roster_sequence_v1003 = 0;
        own_session_member_id_v1003 = 0;
        roster_entry_count_v1003 = 0;
        session_player_counts_v1003 = 0;
        session_voice_state_v1003 = 0;
        online_session_status_v1003 = 0;
    }
    if ((uint8)session_phase_v1003) {
        if (rejoin_deadline_at_v1003) {
            session_phase_v1003 = 0;
            clock_gettime(4, dest);
            rejoin_next_try_at_v1003 = 1000LL * *(uint64 *)dest[0].m256_f32 + *(uint64 *)&dest[0].m256_f32[2] / 0xF4240uLL + 2000;
        } else if (LOW32(ymmword_4497820.m256_f32[4]) == 1) {
            ymmword_4497820.m256_f32[4] = NAN;
            BYTE2(ymmword_4497820.m256_f32[5]) = 1;
            BYTE2(ymmword_4497840.m256_f32[5]) = 2;
            session_descriptor_v1003 = 0u;
            session_phase_v1003 = 0;
        }
    } else {
        BYTE2(ymmword_4497820.m256_f32[5]) = 1;
        BYTE2(ymmword_4497840.m256_f32[5]) = 2;
    }
    close_online_connection_c7dd0();
    if (is_online_connected_v1003 == 1) {
    LABEL_282:
        if (online_next_connect_at_v1003 < (uint64)online_status_publish_at_v1003)
            online_status_publish_at_v1003 = online_next_connect_at_v1003;
    }
LABEL_292:
    vector_1.m128i_i64[1] = (uint32)session_request_state_v1003;
    if ((uint32)session_request_state_v1003 && value_19 >= session_retry_at_v1003) {
        if (HIGH_INT32(session_request_state_v1003) > 0) {
            --HIGH32(session_request_state_v1003);
            session_retry_at_v1003 = value_19 + 500;
            send_encrypted_packet_cec90((void *)(uint8)session_state_code_v1003, (int)&online_client_short_4497b98,
                                        (uint32)session_request_state_v1003);
        LABEL_300:
            vector_1.m128i_i64[1] = (uint32)session_request_state_v1003;
            goto LABEL_301;
        }
        current_session_state_code_v1003 = session_state_code_v1003;
        LOW32(session_request_state_v1003) = 0;
        online_client_short_4497b98 = 0;
        online_client_short_4497b9a = 0;
        online_client_byte_4497b9c = 0;
        online_client_byte_4497b9d = 0;
        online_client_byte_4497b9e = 0;
        online_client_byte_4497b9f = 0;
        online_client_byte_4497ba0 = 0;
        online_client_byte_4497ba1 = 0;
        online_client_byte_4497ba2 = 0;
        online_client_byte_4497ba3 = 0;
        online_client_byte_4497ba4 = 0;
        online_client_byte_4497ba5 = 0;
        online_client_byte_4497ba6 = 0;
        online_client_byte_4497ba7 = 0;
        online_client_byte_4497ba8 = 0;
        online_client_byte_4497ba9 = 0;
        online_client_byte_4497baa = 0;
        online_client_byte_4497bab = 0;
        online_client_byte_4497bac = 0;
        online_client_byte_4497bad = 0;
        online_client_byte_4497bae = 0;
        online_client_byte_4497baf = 0;
        online_client_byte_4497bb0 = 0;
        online_client_byte_4497bb1 = 0;
        online_client_byte_4497bb2 = 0;
        online_client_byte_4497bb3 = 0;
        online_client_byte_4497bb4 = 0;
        online_client_byte_4497bb5 = 0;
        online_client_byte_4497bb6 = 0;
        online_client_byte_4497bb7 = 0;
        online_client_byte_4497bb8 = 0;
        online_client_byte_4497bb9 = 0;
        online_client_byte_4497bba = 0;
        online_client_byte_4497bbb = 0;
        online_client_byte_4497bbc = 0;
        online_client_byte_4497bbd = 0;
        online_client_byte_4497bbe = 0;
        online_client_byte_4497bbf = 0;
        online_client_byte_4497bc0 = 0;
        online_client_byte_4497bc1 = 0;
        online_client_byte_4497bc2 = 0;
        online_client_byte_4497bc3 = 0;
        online_client_byte_4497bc4 = 0;
        online_client_byte_4497bc5 = 0;
        online_client_byte_4497bc6 = 0;
        online_client_byte_4497bc7 = 0;
        online_client_byte_4497bc8 = 0;
        online_client_byte_4497bc9 = 0;
        online_client_byte_4497bca = 0;
        online_client_byte_4497bcb = 0;
        if ((online_session_status_v1003 & 0xFFFFFFFD) == 1) {
            memset(&session_member_slots_v1003, 0, 0x800u);
            session_member_count_v1003 = 0;
            memset(&session_member_table_v1003, 0, 0x810u);
            has_roster_sequence_v1003 = 0;
            own_session_member_id_v1003 = 0;
            roster_entry_count_v1003 = 0;
            session_player_counts_v1003 = 0;
            session_voice_state_v1003 = 0;
            online_session_status_v1003 = 0;
            if (session_state_code_v1003 == 23)
                goto LABEL_298;
        } else if (session_state_code_v1003 == 23) {
        LABEL_298:
            if (!(uint8)session_phase_v1003)
                goto LABEL_300;
        LABEL_299:
            finish_session_rejoin_c2420(-(current_session_state_code_v1003 != 23), 3);
            goto LABEL_300;
        }
        log_printf_7eef0("vi2gether: server failed (%s)", "SERVER");
        if (!(uint8)session_phase_v1003)
            goto LABEL_300;
        goto LABEL_299;
    }
LABEL_301:
    if (vector_1.m128i_i32[2] && session_retry_at_v1003 < (uint64)online_status_publish_at_v1003)
        online_status_publish_at_v1003 = session_retry_at_v1003;
    if ((uint32)online_session_status_v1003 == 1 && HIGH32(online_session_status_v1003) &&
        value_19 - online_client_long_4497c18 >= 0x1771) {
        if (rejoin_deadline_at_v1003 && (uint8)session_phase_v1003) {
            session_phase_v1003 = 0;
            clock_gettime(4, dest);
            rejoin_next_try_at_v1003 = 1000LL * *(uint64 *)dest[0].m256_f32 + *(uint64 *)&dest[0].m256_f32[2] / 0xF4240uLL + 2000;
        } else if (LOW32(ymmword_4497820.m256_f32[4]) == 1) {
            ymmword_4497820.m256_f32[4] = NAN;
            BYTE2(ymmword_4497820.m256_f32[5]) = 1;
            BYTE2(ymmword_4497840.m256_f32[5]) = 4;
            session_descriptor_v1003 = 0u;
            session_phase_v1003 = 0;
        }
        leave_online_session_c1010("no roster from the server", 0, value_19);
    }
    if (is_online_connected_v1003 == 2) {
        online_next_keepalive_at_v1003_2 = online_next_keepalive_at_v1003;
        if (value_19 >= online_next_keepalive_at_v1003) {
            HIGH8(dest[0].m256_f32[2]) = 0;
            *(uint16 *)((char *)&dest[0].m256_f32[2] + 1) = 0;
            LOW32(dest[0].m256_f32[0]) = value_19;
            if (has_roster_sequence_v1003)
                value_30 = HIGH16(roster_entry_count_v1003);
            else
                value_30 = 0;
            LOW16(dest[0].m256_f32[1]) = value_30;
            HIGH16(dest[0].m256_f32[1]) = online_ping_ms_v1003;
            LOW8(dest[0].m256_f32[2]) = ((uint32)online_session_status_v1003 == 2) | (2 * (LOW16(ymmword_4497840.m256_f32[3]) == 2));
            send_encrypted_packet_cec90(0x10LL, (int)dest, 12);
            vector_1.m128i_i64[1] = 2000;
            if (!(uint32)online_session_status_v1003)
                vector_1.m128i_i64[1] = 5000;
            value_31 = 500;
            if ((uint32)online_session_status_v1003 != 2)
                value_31 = vector_1.m128i_i64[1];
            online_next_keepalive_at_v1003_2 = value_19 + value_31;
            online_next_keepalive_at_v1003 = online_next_keepalive_at_v1003_2;
        }
        if (online_next_keepalive_at_v1003_2 < online_status_publish_at_v1003)
            online_status_publish_at_v1003 = online_next_keepalive_at_v1003_2;
        value_32 = value_19 - online_last_receive_at_v1003;
        vector_1.m128i_i8[8] = (uint32)online_session_status_v1003 == 2 && value_19 - online_last_receive_at_v1003 >= 0x4E21;
        if (vector_1.m128i_i8[8] == 1) {
            begin_session_rejoin_c1f30("the connection is lost", 1, value_19);
        } else if ((uint32)online_session_status_v1003 == 2 && value_32 >= 0x1771 && value_19 >= online_client_long_4497b90) {
            if (!online_socket_error_count_v1003) {
                online_client_data_4497a64 = online_server_address_v1003;
                online_socket_error_count_v1003 = online_server_index_v1003;
            }
            current_online_server_index_v1003_2 = (uint8)online_server_index_v1003;
            do
                current_online_server_index_v1003_2 = current_online_server_index_v1003_2 % 3 + 1;
            while (current_online_server_index_v1003_2 != (uint8)online_server_index_v1003 &&
                   !(uint32)start_server_transport_c1cc0(current_online_server_index_v1003_2));
            BYTE2(ymmword_4497820.m256_f32[1]) |= 8u;
            value_33 = value_19 + 3000;
            if (current_online_server_index_v1003_2 == 3)
                value_33 = value_19 + 5000;
            online_client_long_4497b90 = value_33;
            online_next_keepalive_at_v1003 = value_19;
            wide_3 = value_32 >> 3;
            *(int128 *)((char *)&wide_3 - 8) = 0x20C49BA5E353F7CFuLL;
            log_printf_7eef0("vi2gether: no answer for %u s, trying %s", (uint64)((wide_3 * (uint128)0x20C49BA5E353F7CFuLL) >> 64) >> 4,
                             *(uint64 *)(16LL * current_online_server_index_v1003_2));
        } else if ((uint32)online_session_status_v1003 == 0 && (uint8)session_phase_v1003 == 0 && value_32 >= 0x3A99) {
            BYTE2(ymmword_4497820.m256_f32[5]) = 1;
            BYTE2(ymmword_4497840.m256_f32[5]) = 2;
            log_printf_7eef0("vi2gether: server failed (%s)", "SERVER");
            close_online_connection_c7dd0();
        }
    }
    if (rejoin_deadline_at_v1003 && !(uint8)session_phase_v1003) {
        if (value_19 >= rejoin_deadline_at_v1003) {
            BYTE2(ymmword_4497820.m256_f32[1]) &= ~0x20u;
            rejoin_deadline_at_v1003 = 0;
            session_descriptor_v1003 = 0u;
            BYTE2(ymmword_4497820.m256_f32[5]) = 1;
            BYTE2(ymmword_4497840.m256_f32[5]) = 2;
            log_printf_7eef0("vi2gether: no way back for %d s: given up", 60);
        } else if (value_19 < rejoin_next_try_at_v1003 || (uint32)online_session_status_v1003 == 3) {
            current_rejoin_next_try_at_v1003 = value_19 + 100;
            if (value_19 <= rejoin_next_try_at_v1003)
                current_rejoin_next_try_at_v1003 = rejoin_next_try_at_v1003;
            if (current_rejoin_next_try_at_v1003 < online_status_publish_at_v1003)
                online_status_publish_at_v1003 = current_rejoin_next_try_at_v1003;
        } else {
            session_phase_v1003 = (uint8)online_client_byte_4497c48;
            if (value_19 < online_status_publish_at_v1003)
                online_status_publish_at_v1003 = value_19;
        }
    }
    value_34 = HIGH8(session_voice_state_v1003);
    current_online_box_address_v1003 = online_box_address_v1003;
    vector_1.m128i_i64[0] = HIGH8(session_voice_state_v1003) >> 2;
    vector_3 = v_pinsrb(v_pinsrb((Vec128)HIGH8(session_voice_state_v1003), vector_1, 1), (Vec128)(uint8)is_voice_chat_enabled_v1003, 2);
    clock_gettime(4, dest);
    vector_2.m128i_i64[1] = *(uint64 *)&dest[0].m256_f32[2] >> 3;
    vector_2.m128i_i64[0] = value_34;
    vector_2.m128i_i8[0] = (uint8)value_34 >> 3;
    value_43 = 1000000LL * *(uint64 *)dest[0].m256_f32 + ((uint64)(((*(uint64 *)&dest[0].m256_f32[2] >> 3) * (uint128)0LL) >> 64) >> 4);
    realtime_room_flags_v1003 = v_pinsrb(vector_3, vector_2, 3).m128i_u32[0] & 0x1FF0103;
    online_client_byte_4ef6261 = (value_34 & 0x10) != 0;
    is_realtime_room_owner_v1003 = (value_34 & 0x20) != 0;
    if (LOW32(clock_sample_table_v1003[0]))
        leave_realtime_session_c9080("left the session");
    if ((uint32)locate_realtime_box_cedc0(current_online_box_address_v1003) && online_client_byte_4f88fe8) {
        publish_realtime_room_info_cf140(value_43);
        publish_realtime_players_cf3e0();
        online_page_notice_kind_v1003 = 0;
        if (online_client_int_4f8b208 && !(uint32)write_menu_versioned_block_d0110(&loc_1000, (int64)&ymmword_4497EB0.m256_f32[5],
                                                                                   (int)&online_client_data_4f89cf8, 5392))
            online_client_int_4f8b208 = online_page_notice_kind_v1003 != 0;
        flush_events_to_menu_cf680();
    }
    value_35 = HIGH32(clock_sample_table_v1003[0]);
    LOW16(ymmword_4497840.m256_f32[3]) = WORD2(clock_sample_table_v1003[0]);
    HIGH16(ymmword_4497840.m256_f32[3]) = (uint8)online_page_notice_kind_v1003;
    if (is_realtime_room_active_v1003) {
        *(uint128 *)(&value_35 - 2) = (uint64)realtime_traffic_totals_v1003 >> 3;
        wide_4 = 0x20C49BA5E353F7CFuLL;
        value_36 = (uint32)((uint64)(*(uint128 *)(&value_35 - 2) * 0x20C49BA5E353F7CFLL) >> 64) >> 4;
    } else {
        LOW16(value_36) = -1;
    }
    LOW16(ymmword_4497840.m256_f32[4]) = value_36;
    value_37 = *(uint64 *)realtime_stats_v1003 + realtime_packets_base_count_v1003;
    if (LOW32(clock_sample_table_v1003[0]) != 0 && *(uint64 *)realtime_stats_v1003 + realtime_packets_base_count_v1003 != 0) {
        value_38 = 1000LL * *(uint64 *)realtime_stats_v1003;
        if ((value_37 | (1000LL * *(uint64 *)realtime_stats_v1003)) >> 32)
            value_38 /= value_37;
        else
            LOW32(value_38) = (uint32)value_38 / (uint32)value_37;
        HIGH16(ymmword_4497840.m256_f32[4]) = value_38;
    } else {
        HIGH16(ymmword_4497840.m256_f32[4]) = 0;
        if (!LOW32(clock_sample_table_v1003[0]))
            goto LABEL_383;
    }
    if (arg_1 + 16 < online_status_publish_at_v1003)
        online_status_publish_at_v1003 = arg_1 + 16;
    if (value_35 == 3) {
        value_39 = 11;
        if ((uint8)(HIGH8(realtime_session_state_v1003) - 1) <= 3u)
            value_39 = online_client_data_ab65c0[(uint8)(HIGH8(realtime_session_state_v1003) - 1)];
        leave_online_session_c1010("refused by the world server", value_39, arg_1);
    }
LABEL_383:
    if (arg_1 >= online_slow_task_at_v1003) {
        ++LOW32(ymmword_4497820.m256_f32[2]);
        online_slow_task_at_v1003 = arg_1 + 500;
        value_40 = online_box_address_v1003 + 8;
        if (online_box_address_v1003 + 12 > (uint64)(online_box_address_v1003 + 384) || online_box_address_v1003 + 12 < value_40 ||
            online_box_address_v1003 - 1 >= value_40) {
            if (!online_box_write_count_v1003++)
                log_printf_7eef0("vi2gether: write kind %d at 0x%lx (%u B) refused", 3, online_box_address_v1003 + 8, 4);
            goto LABEL_394;
        }
        if (is_direct_memory_access_enabled_v1003) {
            if (!(uint32)copy_game_memory_direct_944a0((void *)(online_box_address_v1003 + 8), (uint32)&ymmword_4497820.m256_f32[2], 4, 1))
                goto LABEL_393;
        } else if (!(uint32)write_game_memory_83b50((void *)game_process_pid_v1003, (int)online_box_address_v1003 + 8,
                                                    (int64)&ymmword_4497820.m256_f32[2], 4)) {
        LABEL_393:
            ymmword_4497C68.m256_f32[2] = ymmword_4497820.m256_f32[2];
        }
    }
LABEL_394:
    if (online_slow_task_at_v1003 < (uint64)online_status_publish_at_v1003)
        online_status_publish_at_v1003 = online_slow_task_at_v1003;
    build_online_status_block_c1350();
    publish_online_status_c1700();
    clock_gettime(4, dest);
    value_41 = 250;
    value_42 = 1000LL * *(uint64 *)dest[0].m256_f32 + *(uint64 *)&dest[0].m256_f32[2] / 0xF4240uLL;
    if (online_status_publish_at_v1003 - value_42 < 0xFA)
        value_41 = online_status_publish_at_v1003 - value_42;
    result = 1;
    if (online_status_publish_at_v1003 > value_42)
        return value_41;
    return result;
}

// Sets the status message of the online menu and logs it.
int64 set_online_status_text_c0b50(const char *text) {
    char value_1;
    int64 result;

    snprintf(online_status_text_v1003, 0x60u, "%s", text);
    online_status_revision_v1003 = 0;
    log_printf_7eef0("vi2gether: %s", text);
    value_1 = 1;
    result = (uint8)(online_menu_revision_v1003 + 1);
    if (online_menu_revision_v1003 != -1)
        value_1 = online_menu_revision_v1003 + 1;
    online_menu_revision_v1003 = value_1;
    online_status_revision_v1003 = value_1;
    return result;
}

// Asks the menu to open the on screen keyboard for an online text.
int64 open_online_keyboard_c0bc0(int arg_1, int64 arg_2, uint64 arg_3) {
    int64 result, value_2, value_3;
    int value_1, value_5, value_7;
    Vec256 vector_1, vector_2, vector_3, vector_4;
    uint32 value_4, value_6;
    char value_8;
    uint8 buffer_1[33];

    value_6 = 1;
    value_7 = 0;
    value_8 = 1;
    buffer_1[0] = 1;
    if (is_direct_memory_access_enabled_v1003) {
        result = copy_game_memory_direct_944a0((void *)0x9200000048LL, (uint32)&value_6, 4, 0);
        if ((uint32)result)
            return result;
    } else {
        result = read_game_memory_81670((void *)game_process_pid_v1003, 0x48u, &value_6, 4);
        if ((uint32)result)
            return result;
    }
    if (is_direct_memory_access_enabled_v1003) {
        result = copy_game_memory_direct_944a0((void *)(game_image_base_v1003 + 208508444), (uint32)&value_7, 4, 0);
        if ((uint32)result)
            return result;
    } else {
        result = read_game_memory_81670((void *)game_process_pid_v1003, (int)game_image_base_v1003 + 208508444, &value_7, 4);
        if ((uint32)result)
            return result;
    }
    if (is_direct_memory_access_enabled_v1003) {
        result = copy_game_memory_direct_944a0((void *)(game_image_base_v1003 + 208508448), (uint32)&value_8, 1, 0);
        if ((uint32)result)
            return result;
    } else {
        result = read_game_memory_81670((void *)game_process_pid_v1003, (int)game_image_base_v1003 + 208508448, &value_8, 1);
        if ((uint32)result)
            return result;
    }
    if (is_direct_memory_access_enabled_v1003) {
        result = copy_game_memory_direct_944a0((void *)(game_image_base_v1003 + 238560840), (uint32)buffer_1, 1, 0);
        if ((uint32)result)
            return result;
    } else {
        result = read_game_memory_81670((void *)game_process_pid_v1003, (int)game_image_base_v1003 + 238560840, buffer_1, 1);
        if ((uint32)result)
            return result;
    }
    result = value_6;
    if (value_6 && (!online_keyboard_target_v1003 || arg_3 <= online_keyboard_timeout_at_v1003)) {
        if (!online_keyboard_target_v1003)
            online_keyboard_timeout_at_v1003 = arg_3 + 1000;
        online_keyboard_target_v1003 = arg_1;
        online_keyboard_context_v1003 = arg_2;
    } else if (value_6 || !value_7 || value_8 || buffer_1[0]) {
        online_keyboard_target_v1003 = 0;
        return set_online_status_text_c0b50((char *)&online_client_block_a87dac);
    } else {
        value_1 = 159;
        *(uint128 *)&vector_1.m256_f32[4] = 0u;
        *(uint128 *)vector_1.m256_f32 = 0x9200000060uLL;
        memset(&vector_2, 0, sizeof(vector_2));
        memset(&vector_4, 0, sizeof(vector_4));
        memset(&vector_3, 0, sizeof(vector_3));
        if (arg_1 == 5)
            value_1 = 100;
        vector_1.m256_f32[5] = NAN;
        *(uint64 *)&vector_1.m256_f32[6] = 0x9200000090LL;
        *(uint128 *)vector_2.m256_f32 = 0u;
        LOW32(vector_2.m256_f32[4]) = value_1;
        *(uint64 *)&vector_2.m256_f32[5] = -1;
        LOW32(vector_2.m256_f32[7]) = 2;
        utf8_to_utf16_d2e10(&vector_3, arg_2);
        value_4 = 0x80000000;
        value_5 = 1;
        value_2 = 0;
        value_3 = game_image_base_v1003 + 119996736;
        result = write_menu_memory_947c0(0x9200000050LL, &vector_1, 0x80u);
        if (!(uint32)result) {
            result = write_menu_memory_947c0(0x920000004CLL, &value_4, 4u);
            if (!(uint32)result) {
                result = write_menu_memory_947c0(0x92000000F8LL, &value_2, 8u);
                if (!(uint32)result) {
                    result = write_menu_memory_947c0(0x9200000040LL, &value_3, 8u);
                    if (!(uint32)result) {
                        result = write_menu_memory_947c0(0x9200000048LL, &value_5, 4u);
                        if (!(uint32)result) {
                            online_keyboard_purpose_v1003 = arg_1;
                            online_keyboard_state_v1003 = 1;
                            online_client_long_367a3f0 = arg_3;
                            online_keyboard_target_v1003 = 0;
                        }
                    }
                }
            }
        }
    }
    return result;
}

extern Vec256 ymmword_4497820;
extern Vec256 ymmword_4497840;
extern _UNKNOWN locret_17;

// Sends a leave message and clears the session state.
char leave_online_session_c1010(const char *text, int arg_1, int64 arg_2) {
    char result;

    result = online_session_status_v1003;
    if ((uint32)online_session_status_v1003 && (uint32)online_session_status_v1003 != 3) {
        leave_realtime_session_c9080(text);
        log_printf_7eef0("vi2gether: left (%s)", text);
        memset(&session_member_slots_v1003, 0, 0x800u);
        session_member_count_v1003 = 0;
        result = (uint8)memset(&session_member_table_v1003, 0, 0x810u);
        *(int64 *)((char *)&online_session_status_v1003 + 4) = 0;
        own_session_member_id_v1003 = 0;
        roster_entry_count_v1003 = 0;
        session_player_counts_v1003 = 0;
        session_voice_state_v1003 = 0;
        if (!rejoin_deadline_at_v1003)
            session_descriptor_v1003 = 0u;
        if (arg_1) {
            BYTE2(ymmword_4497820.m256_f32[5]) = arg_1;
            BYTE2(ymmword_4497840.m256_f32[5]) = 4;
        }
        online_client_short_4497b98 = 0;
        online_client_short_4497b9a = 0;
        online_client_byte_4497b9c = 0;
        online_client_byte_4497b9d = 0;
        online_client_byte_4497b9e = 0;
        online_client_byte_4497b9f = 0;
        online_client_byte_4497ba0 = 0;
        online_client_byte_4497ba1 = 0;
        online_client_byte_4497ba2 = 0;
        online_client_byte_4497ba3 = 0;
        online_client_byte_4497ba4 = 0;
        online_client_byte_4497ba5 = 0;
        online_client_byte_4497ba6 = 0;
        online_client_byte_4497ba7 = 0;
        online_client_byte_4497ba8 = 0;
        online_client_byte_4497ba9 = 0;
        online_client_byte_4497baa = 0;
        online_client_byte_4497bab = 0;
        online_client_byte_4497bac = 0;
        online_client_byte_4497bad = 0;
        online_client_byte_4497bae = 0;
        online_client_byte_4497baf = 0;
        online_client_byte_4497bb0 = 0;
        online_client_byte_4497bb1 = 0;
        online_client_byte_4497bb2 = 0;
        online_client_byte_4497bb3 = 0;
        online_client_byte_4497bb4 = 0;
        online_client_byte_4497bb5 = 0;
        online_client_byte_4497bb6 = 0;
        online_client_byte_4497bb7 = 0;
        online_client_byte_4497bb8 = 0;
        online_client_byte_4497bb9 = 0;
        online_client_byte_4497bba = 0;
        online_client_byte_4497bbb = 0;
        online_client_byte_4497bbc = 0;
        online_client_byte_4497bbd = 0;
        online_client_byte_4497bbe = 0;
        online_client_byte_4497bbf = 0;
        online_client_byte_4497bc0 = 0;
        online_client_byte_4497bc1 = 0;
        online_client_byte_4497bc2 = 0;
        online_client_byte_4497bc3 = 0;
        online_client_byte_4497bc4 = 0;
        online_client_byte_4497bc5 = 0;
        online_client_byte_4497bc6 = 0;
        online_client_byte_4497bc7 = 0;
        online_client_byte_4497bc8 = 0;
        online_client_byte_4497bc9 = 0;
        online_client_byte_4497bca = 0;
        online_client_byte_4497bcb = 0;
        LOW32(session_request_state_v1003) = 0;
        if (is_online_connected_v1003 == 2) {
            ++WORD1(online_session_id_v1003);
            LOW32(online_session_status_v1003) = 3;
            session_state_code_v1003 = 23;
            session_request_state_v1003 = 0x200000004LL;
            session_retry_at_v1003 = arg_2 + 500;
            online_client_short_4497b98 = WORD1(online_session_id_v1003);
            online_client_short_4497b9a = 0;
            return send_encrypted_packet_cec90(&locret_17, (int)&online_client_short_4497b98, 4);
        } else {
            LOW32(online_session_status_v1003) = 0;
        }
    }
    return result;
}

extern Vec256 ymmword_4497940;
extern Vec256 ymmword_4497920;
extern Vec256 ymmword_4497900;
extern Vec256 ymmword_44978E0;
extern Vec256 ymmword_44978C0;
extern Vec256 ymmword_44978A0;
extern Vec256 ymmword_4497880;
extern Vec256 ymmword_4497860;
extern Vec256 ymmword_4497820;
extern Vec256 ymmword_4497840;
extern Vec256 ymmword_4497980;
extern Vec256 ymmword_4497960;

// Fills the status block the menu shows from the session state.
int64 build_online_status_block_c1350(void) {
    int current_online_session_status_v1003, current_session_member_count_v1003;
    bool value_1, value_2, value_16, value_17;
    char value_3, value_4, value_11, value_12, value_13, current_session_member_count_v1003_3, current_session_player_counts_v1003,
        current_is_online_connected_v1003, value_18, current_session_voice_state_v1003, current_roster_member_total_v1003,
        current_session_member_count_v1003_4;
    int16 value_5, value_6, current_online_ping_ms_v1003, value_9, value_14, current_roster_entry_count_v1003, value_15;
    int64 value_7, value_8, value_10, current_session_member_count_v1003_2, result;
    int128 wide_1;
    float amount_1;

    current_online_session_status_v1003 = online_session_status_v1003;
    value_1 = (uint32)online_session_status_v1003 == 1;
    value_2 = HIGH32(online_session_status_v1003) != 0;
    if (((uint32)online_session_status_v1003 | 2) == 3) {
        value_3 = 5 * ((uint32)online_session_status_v1003 == 3) + 3;
    LABEL_3:
        LOW8(ymmword_4497820.m256_f32[5]) = value_3;
        value_4 = 2 * (value_3 == 3);
        goto LABEL_4;
    }
    if ((uint32)online_session_status_v1003 == 2) {
        value_3 = (2 * (session_member_count_v1003 >= 2)) | 4;
        goto LABEL_3;
    }
    if (is_online_connected_v1003 == 2) {
        LOW8(ymmword_4497820.m256_f32[5]) = 2;
        value_4 = 1;
        if (LOW32(ymmword_4497820.m256_f32[4]) == 1)
            goto LABEL_4;
    } else {
        value_4 = 1;
        LOW8(ymmword_4497820.m256_f32[5]) = is_online_connected_v1003 == 1;
        if (is_online_connected_v1003 == 1)
            goto LABEL_4;
    }
    value_4 = 0;
LABEL_4:
    BYTE1(ymmword_4497820.m256_f32[5]) = value_4;
    BYTE2(ymmword_4497820.m256_f32[1]) &= 0xF9u;
    current_session_member_count_v1003 = session_member_count_v1003;
    if (session_member_count_v1003 > 0) {
        value_5 = WORD2(own_session_member_id_v1003);
        value_6 = HIGH16(own_session_member_id_v1003);
        current_online_ping_ms_v1003 = online_ping_ms_v1003;
        value_7 = 0;
        value_8 = 32LL * session_member_count_v1003;
        do {
            value_9 = *(uint16 *)&session_member_slots_v1003[value_7];
            session_member_slots_v1003[value_7 + 4] = (value_9 == value_5) | (2 * (value_9 == value_6));
            if (value_9 == value_5) {
                wide_1 = *(uint128 *)&ymmword_4497840.m256_f32[6];
                value_10 = *(uint64 *)&ymmword_4497860.m256_f32[2];
                *(uint16 *)&session_member_slots_v1003[value_7 + 2] = current_online_ping_ms_v1003;
                *(uint64 *)&session_member_slots_v1003[value_7 + 24] = value_10;
                *(uint128 *)&session_member_slots_v1003[value_7 + 8] = wide_1;
            }
            value_7 += 32;
        } while (value_8 != value_7);
    }
    value_11 = value_2 && value_1;
    current_session_member_count_v1003_2 = 8;
    if (current_session_member_count_v1003 < 8)
        current_session_member_count_v1003_2 = (uint32)current_session_member_count_v1003;
    *(uint128 *)&ymmword_4497940.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4497960.m256_f32 = 0u;
    *(uint128 *)&ymmword_4497920.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4497940.m256_f32 = 0u;
    *(uint128 *)&ymmword_4497900.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4497920.m256_f32 = 0u;
    *(uint128 *)&ymmword_44978E0.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4497900.m256_f32 = 0u;
    *(uint128 *)&ymmword_44978C0.m256_f32[4] = 0u;
    *(uint128 *)ymmword_44978E0.m256_f32 = 0u;
    *(uint128 *)&ymmword_44978A0.m256_f32[4] = 0u;
    *(uint128 *)ymmword_44978C0.m256_f32 = 0u;
    *(uint128 *)&ymmword_4497880.m256_f32[4] = 0u;
    *(uint128 *)ymmword_44978A0.m256_f32 = 0u;
    *(uint128 *)&ymmword_4497860.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4497880.m256_f32 = 0u;
    memcpy(&ymmword_4497860.m256_f32[4], session_member_slots_v1003, 32 * current_session_member_count_v1003_2);
    if (current_online_session_status_v1003 == 2) {
        value_12 = BYTE1(session_player_counts_v1003);
        value_13 = 1;
        current_session_member_count_v1003_3 = current_session_member_count_v1003;
    } else {
        current_session_member_count_v1003_3 = BYTE2(session_player_counts_v1003);
        value_12 = BYTE1(session_player_counts_v1003);
        value_13 = value_11;
        if (!value_11) {
            current_session_member_count_v1003_3 = 0;
            value_12 = 0;
        }
    }
    result = HIGH32(own_session_member_id_v1003);
    HIGH8(ymmword_4497820.m256_f32[5]) = current_session_member_count_v1003_3;
    amount_1 = *(float *)&own_session_member_id_v1003;
    value_14 = HIGH16(own_session_member_id_v1003);
    BYTE1(ymmword_4497840.m256_f32[5]) = value_12;
    current_roster_entry_count_v1003 = roster_entry_count_v1003;
    value_15 = WORD2(own_session_member_id_v1003);
    if (!current_online_session_status_v1003) {
        amount_1 = 0.0;
        value_15 = 0;
    }
    ymmword_4497820.m256_f32[6] = amount_1;
    if (current_online_session_status_v1003 != 2)
        value_14 = 0;
    LOW16(ymmword_4497820.m256_f32[7]) = value_15;
    if (current_online_session_status_v1003 != 2)
        current_roster_entry_count_v1003 = 0;
    HIGH16(ymmword_4497820.m256_f32[7]) = value_14;
    LOW16(ymmword_4497840.m256_f32[0]) = current_roster_entry_count_v1003;
    HIGH16(ymmword_4497840.m256_f32[0]) = online_ping_ms_v1003;
    current_session_player_counts_v1003 = session_player_counts_v1003;
    if (current_online_session_status_v1003 != 2)
        current_session_player_counts_v1003 = 0;
    LOW8(ymmword_4497840.m256_f32[5]) = current_session_player_counts_v1003;
    current_is_online_connected_v1003 = is_online_connected_v1003;
    HIGH8(ymmword_4497840.m256_f32[5]) = 3;
    if (is_online_connected_v1003 == 2) {
        HIGH16(ymmword_4497960.m256_f32[4]) = 769;
        BYTE2(ymmword_4497960.m256_f32[6]) = online_server_index_v1003;
        if (login_state_v1003 == 4) {
            if (is_logged_in_v1003) {
                value_16 = 0;
                if (published_session_id_v1003 == (uint16)online_session_id_v1003 && !HIGH32(account_request_state_v1003))
                    value_16 = account_request_length_v1003 == 0 || account_request_type_v1003 != 34;
            } else {
                value_16 = 1;
            }
        } else {
            value_16 = 0;
        }
    } else {
        HIGH16(ymmword_4497960.m256_f32[4]) = is_online_connected_v1003 == 1 && DWORD1(online_send_sequence_v1003) != 0;
        if (is_online_connected_v1003)
            current_is_online_connected_v1003 = online_server_index_v1003;
        BYTE2(ymmword_4497960.m256_f32[6]) = current_is_online_connected_v1003;
        *(uint64 *)&ymmword_4497980.m256_f32[3] = 0;
        value_16 = 0;
        *(uint128 *)&ymmword_4497960.m256_f32[7] = 0u;
    }
    value_17 = value_13 == 0;
    value_18 = HIGH8(session_player_counts_v1003);
    current_session_voice_state_v1003 = session_voice_state_v1003;
    current_roster_member_total_v1003 = roster_member_total_v1003;
    current_session_member_count_v1003_4 = byte_50cbeab;
    LOW8(ymmword_4497960.m256_f32[5]) = value_16;
    if (value_17)
        result = 0;
    HIGH8(ymmword_4497960.m256_f32[5]) = result;
    if (value_17) {
        value_18 = 0;
        current_session_voice_state_v1003 = 0;
    }
    if (!value_11) {
        current_roster_member_total_v1003 = 0;
        current_session_member_count_v1003_4 = 0;
    }
    BYTE1(ymmword_4497960.m256_f32[5]) = value_18;
    BYTE2(ymmword_4497960.m256_f32[5]) = current_session_voice_state_v1003;
    if (current_online_session_status_v1003 == 2) {
        current_roster_member_total_v1003 = current_session_member_count_v1003;
        current_session_member_count_v1003_4 = current_session_member_count_v1003;
    }
    LOW8(ymmword_4497960.m256_f32[6]) = current_roster_member_total_v1003;
    BYTE1(ymmword_4497960.m256_f32[6]) = current_session_member_count_v1003_4;
    return result;
}

extern Vec256 ymmword_4497C68;
extern Vec256 ymmword_4497820;

// Writes changed parts of the status block to the menu.
uint64 publish_online_status_c1700() {
    uint64 value_1, result;

    if (memcmp(&ymmword_4497820.m256_f32[5], &ymmword_4497C68.m256_f32[5], 0x16Cu)) {
        if (online_box_address_v1003 - 1 < (uint64)(online_box_address_v1003 + 20) &&
            online_box_address_v1003 + 384 >= (uint64)(online_box_address_v1003 + 20)) {
            if (is_direct_memory_access_enabled_v1003) {
                if ((uint32)copy_game_memory_direct_944a0((void *)(online_box_address_v1003 + 20), (uint32)&ymmword_4497820.m256_f32[5],
                                                          364, 1))
                    goto LABEL_8;
            } else if ((uint32)write_game_memory_83b50((void *)(uint32)game_process_pid_v1003, (int)online_box_address_v1003 + 20,
                                                       (int64)&ymmword_4497820.m256_f32[5], 364)) {
                goto LABEL_8;
            }
            memcpy(&ymmword_4497C68.m256_f32[5], &ymmword_4497820.m256_f32[5], 0x16Cu);
            goto LABEL_8;
        }
        if (!online_box_write_count_v1003++)
            log_printf_7eef0("vi2gether: write kind %d at 0x%lx (%u B) refused");
    }
LABEL_8:
    if (HIGH16(ymmword_4497820.m256_f32[1]) == HIGH16(ymmword_4497C68.m256_f32[1]))
        goto LABEL_21;
    value_1 = online_box_address_v1003 + 6;
    if (online_box_address_v1003 + 8 > (uint64)(online_box_address_v1003 + 384) || online_box_address_v1003 + 8 < value_1 ||
        online_box_address_v1003 - 1 >= value_1) {
        if (!online_box_write_count_v1003++)
            log_printf_7eef0("vi2gether: write kind %d at 0x%lx (%u B) refused");
    } else {
        if (is_direct_memory_access_enabled_v1003) {
            if ((uint32)copy_game_memory_direct_944a0((void *)(online_box_address_v1003 + 6), (uint32)&ymmword_4497820.m256_f32[1] + 2, 2,
                                                      1))
                goto LABEL_21;
        } else if ((uint32)write_game_memory_83b50((void *)(uint32)game_process_pid_v1003, (int)online_box_address_v1003 + 6,
                                                   (int64)&ymmword_4497820.m256_f32[1] + 2, 2)) {
            goto LABEL_21;
        }
        HIGH16(ymmword_4497C68.m256_f32[1]) = HIGH16(ymmword_4497820.m256_f32[1]);
    }
LABEL_21:
    result = LOW32(ymmword_4497820.m256_f32[4]);
    if (LOW32(ymmword_4497820.m256_f32[4]) == LOW32(ymmword_4497C68.m256_f32[4]))
        return result;
    result = online_box_address_v1003 + 16;
    if (online_box_address_v1003 + 20 > (uint64)(online_box_address_v1003 + 384) || online_box_address_v1003 + 20 < result ||
        online_box_address_v1003 - 1 >= result) {
        if (!online_box_write_count_v1003++)
            return log_printf_7eef0("vi2gether: write kind %d at 0x%lx (%u B) refused");
    } else {
        if (is_direct_memory_access_enabled_v1003) {
            result = copy_game_memory_direct_944a0((void *)(online_box_address_v1003 + 16), (uint32)&ymmword_4497820.m256_f32[4], 4, 1);
            if ((uint32)result)
                return result;
        LABEL_31:
            result = LOW32(ymmword_4497820.m256_f32[4]);
            ymmword_4497C68.m256_f32[4] = ymmword_4497820.m256_f32[4];
            return result;
        }
        result = write_game_memory_83b50((void *)(uint32)game_process_pid_v1003, (int)online_box_address_v1003 + 16,
                                         (int64)&ymmword_4497820.m256_f32[4], 4);
        if (!(uint32)result)
            goto LABEL_31;
    }
    return result;
}

extern Vec256 ymmword_4497820;
extern Vec256 ymmword_4497840;

// Clears the session and reports why the server connection failed.
int64 handle_server_failure_c1970(int arg_1, uint32 arg_2) {
    char value_1;
    char *text;

    value_1 = arg_2;
    if ((uint32)arg_1 > 0x17)
        text = "?";
    else
        text = online_client_pointer_a39750[arg_1];
    log_printf_7eef0("vi2gether: server failed (%s)", text);
    is_online_connected_v1003 = 0;
    if ((online_session_status_v1003 & 0xFFFFFFFD) == 1) {
        memset(&session_member_slots_v1003, 0, 0x800u);
        session_member_count_v1003 = 0;
        memset(&session_member_table_v1003, 0, 0x810u);
        has_roster_sequence_v1003 = 0;
        own_session_member_id_v1003 = 0;
        roster_entry_count_v1003 = 0;
        session_player_counts_v1003 = 0;
        session_voice_state_v1003 = 0;
        online_session_status_v1003 = 0;
    }
    if ((uint8)session_phase_v1003) {
        finish_session_rejoin_c2420(-arg_1, value_1);
    } else {
        BYTE2(ymmword_4497820.m256_f32[5]) = arg_1;
        BYTE2(ymmword_4497840.m256_f32[5]) = value_1;
    }
    return (int64)close_online_connection_c7dd0();
}

// Probably: resolves the server address and starts the chosen transport to it.
int64 start_server_transport_c1cc0(int arg_1) {
    __int64 _EAX;
    __int64 _AX;
    int value_1, value_2, value_3;
    int64 newthread;
    uint32 *pointer_1;
    uint32 *pointer_2;
    uint64 attr[11];

    if (arg_1 == 2) {
        LOW16(_EAX) = 20227;
        goto LABEL_6;
    }
    if (arg_1 == 1) {
        if (tunnel_server_port_v1003) {
            LOW16(_EAX) = __ROL2__(tunnel_server_port_v1003, 8);
            goto LABEL_6;
        }
        return 0;
    }
    HIGH32(attr[6]) = 16;
    *(uint128 *)&attr[3] = online_client_block_ab9370;
    if (is_tunnel_thread_started_v1003) {
        _EAX = is_tunnel_thread_started_v1003;
        if (tunnel_active_generation_v1003 != tunnel_generation_v1003)
            goto LABEL_23;
        if (is_tunnel_thread_started_v1003) {
            is_tunnel_thread_started_v1003 = 0;
            atomic_increment(&tunnel_generation_v1003);
        }
    }
    pointer_1 = calloc(1u, 0x146B0u);
    if (!pointer_1)
        return 0;
    pointer_2 = pointer_1;
    pointer_1[3] = -1;
    clock_gettime(4, &attr[1]);
    *((uint64 *)pointer_2 + 5) = 1000LL * attr[1] + attr[2] / 0xF4240uLL + 7000;
    pointer_2[44] = 443;
    strcpy((char *)pointer_2 + 48, "v2g.goodfeelings.cc");
    value_1 = socket(2, 2, 0);
    pointer_2[2] = value_1;
    if (value_1 < 0) {
    LABEL_21:
        free_thunk(pointer_2);
        return 0;
    }
    value_2 = value_1;
    if (bind(value_1, &attr[3], 0x10u) || getsockname(value_2, &attr[3], (char *)&attr[6] + 4)) {
    LABEL_20:
        close(value_2);
        goto LABEL_21;
    }
    *pointer_2 = atomic_increment(&tunnel_generation_v1003);
    pthread_attr_init(attr);
    pthread_attr_setdetachstate(attr, 1);
    pthread_attr_setstacksize(attr, 0x40000u);
    value_3 = pthread_create(&newthread, attr, (void *(*)(void *))websocket_tunnel_thread_c82e0, pointer_2);
    pthread_attr_destroy(attr);
    if (value_3) {
        value_2 = pointer_2[2];
        goto LABEL_20;
    }
    _AX = __builtin_bswap16(*(uint16 *)((char *)&attr + 26));
    _EAX = (uint16)_EAX;
    is_tunnel_thread_started_v1003 = (uint16)_EAX;
LABEL_23:
    if (_EAX) {
        if (arg_1 == 3) {
            online_server_address_v1003 = tunnel_server_address_v1003;
            *(uint16 *)&online_client_data_4497a52 = __builtin_bswap16(_AX);
            LOW8(online_server_index_v1003) = 3;
            online_client_data_4497a54 = 16777343;
            return 1;
        }
    LABEL_6:
        if (is_tunnel_thread_started_v1003) {
            is_tunnel_thread_started_v1003 = 0;
            atomic_increment(&tunnel_generation_v1003);
        }
        online_server_address_v1003 = tunnel_server_address_v1003;
        *(uint16 *)&online_client_data_4497a52 = __builtin_bswap16(_AX);
        LOW8(online_server_index_v1003) = arg_1;
        return 1;
    }
    return 0;
}

extern Vec256 ymmword_4497820;

// Saves what is needed and resets state to join the session again.
int64 begin_session_rejoin_c1f30(int64 text, int arg_1, int64 arg_2) {
    char current_session_player_counts_v1003;
    int64 result;

    current_session_player_counts_v1003 = session_player_counts_v1003;
    leave_realtime_session_c9080(text);
    log_printf_7eef0("vi2gether: %s, on the way back into the session", (char *)text);
    if (current_session_player_counts_v1003 != 1)
        LOW32(session_identifier_v1003) = own_session_member_id_v1003;
    memset(&session_member_slots_v1003, 0, 0x800u);
    session_member_count_v1003 = 0;
    memset(&session_member_table_v1003, 0, 0x810u);
    has_roster_sequence_v1003 = 0;
    own_session_member_id_v1003 = 0;
    roster_entry_count_v1003 = 0;
    session_player_counts_v1003 = 0;
    session_voice_state_v1003 = 0;
    online_session_status_v1003 = 0;
    online_client_short_4497b98 = 0;
    online_client_short_4497b9a = 0;
    online_client_byte_4497b9c = 0;
    online_client_byte_4497b9d = 0;
    online_client_byte_4497b9e = 0;
    online_client_byte_4497b9f = 0;
    online_client_byte_4497ba0 = 0;
    online_client_byte_4497ba1 = 0;
    online_client_byte_4497ba2 = 0;
    online_client_byte_4497ba3 = 0;
    online_client_byte_4497ba4 = 0;
    online_client_byte_4497ba5 = 0;
    online_client_byte_4497ba6 = 0;
    online_client_byte_4497ba7 = 0;
    online_client_byte_4497ba8 = 0;
    online_client_byte_4497ba9 = 0;
    online_client_byte_4497baa = 0;
    online_client_byte_4497bab = 0;
    online_client_byte_4497bac = 0;
    online_client_byte_4497bad = 0;
    online_client_byte_4497bae = 0;
    online_client_byte_4497baf = 0;
    online_client_byte_4497bb0 = 0;
    online_client_byte_4497bb1 = 0;
    online_client_byte_4497bb2 = 0;
    online_client_byte_4497bb3 = 0;
    online_client_byte_4497bb4 = 0;
    online_client_byte_4497bb5 = 0;
    online_client_byte_4497bb6 = 0;
    online_client_byte_4497bb7 = 0;
    online_client_byte_4497bb8 = 0;
    online_client_byte_4497bb9 = 0;
    online_client_byte_4497bba = 0;
    online_client_byte_4497bbb = 0;
    online_client_byte_4497bbc = 0;
    online_client_byte_4497bbd = 0;
    online_client_byte_4497bbe = 0;
    online_client_byte_4497bbf = 0;
    online_client_byte_4497bc0 = 0;
    online_client_byte_4497bc1 = 0;
    online_client_byte_4497bc2 = 0;
    online_client_byte_4497bc3 = 0;
    online_client_byte_4497bc4 = 0;
    online_client_byte_4497bc5 = 0;
    online_client_byte_4497bc6 = 0;
    online_client_byte_4497bc7 = 0;
    online_client_byte_4497bc8 = 0;
    online_client_byte_4497bc9 = 0;
    online_client_byte_4497bca = 0;
    online_client_byte_4497bcb = 0;
    LOW32(session_request_state_v1003) = 0;
    if (arg_1)
        close_online_connection_c7dd0();
    BYTE2(ymmword_4497820.m256_f32[1]) |= 0x20u;
    rejoin_deadline_at_v1003 = arg_2 + 60000;
    rejoin_next_try_at_v1003 = arg_2;
    result = 3 * (uint32)(current_session_player_counts_v1003 == 1) + 4;
    online_client_byte_4497c48 = 3 * (current_session_player_counts_v1003 == 1) + 4;
    return result;
}

extern Vec256 ymmword_4497820;
extern Vec256 ymmword_4497840;

// Ends a rejoin attempt, reporting success or why there is no way back.
char finish_session_rejoin_c2420(int arg_1, char arg_2) {
    uint64 value_1, value_5;
    int value_2, value_3;
    int64 value_4;
    char *text;

    LOW8(value_1) = session_phase_v1003;
    if (rejoin_deadline_at_v1003 == 0 || (uint8)session_phase_v1003 == 0) {
        if (LOW32(ymmword_4497820.m256_f32[4]) != 1)
            return value_1;
        LOW32(ymmword_4497820.m256_f32[4]) = arg_1;
        if (arg_1 < 0) {
            BYTE2(ymmword_4497820.m256_f32[5]) = -(char)arg_1;
            BYTE2(ymmword_4497840.m256_f32[5]) = arg_2;
        } else {
            LOW8(value_1) = session_phase_v1003 - 5;
            if ((uint8)(session_phase_v1003 - 5) > 0xFDu)
                goto LABEL_13;
        }
        session_descriptor_v1003 = 0u;
    LABEL_13:
        session_phase_v1003 = 0;
        return value_1;
    }
    session_phase_v1003 = 0;
    if ((uint32)arg_1 >= 0xFFFFFFEE || arg_1 == 0) {
        value_2 = 164933;
        if (_bittest(&value_2, arg_1 + 18)) {
            clock_gettime(4, &value_4);
            value_1 = 1000 * value_4 + value_5 / 0xF4240 + 2000;
            rejoin_next_try_at_v1003 = value_1;
            return value_1;
        }
        if (!arg_1) {
            LOW8(value_1) = log_printf_7eef0("vi2gether: back in the session", arg_2);
            BYTE2(ymmword_4497820.m256_f32[1]) &= ~0x20u;
            rejoin_deadline_at_v1003 = 0;
            return value_1;
        }
    }
    value_3 = -arg_1;
    if ((uint32)-arg_1 > 0x17)
        text = "?";
    else
        text = online_client_pointer_a39750[value_3];
    log_printf_7eef0("vi2gether: no way back (%s)", text);
    BYTE2(ymmword_4497820.m256_f32[1]) &= ~0x20u;
    LOW8(value_1) = 5;
    rejoin_deadline_at_v1003 = 0;
    session_descriptor_v1003 = 0u;
    if (arg_1 == -4)
        LOW8(value_3) = 5;
    BYTE2(ymmword_4497820.m256_f32[5]) = value_3;
    BYTE2(ymmword_4497840.m256_f32[5]) = arg_2;
    return value_1;
}

extern Vec256 ymmword_4497AFC;
extern Vec256 ymmword_4497B1C;
extern Vec256 ymmword_4497820;

// Closes the socket and clears all connection state.
void *close_online_connection_c7dd0(void) {
    int64 value_1;
    void *result;

    if (online_server_socket_v1003 >= 0)
        close(online_server_socket_v1003);
    if (is_tunnel_thread_started_v1003) {
        is_tunnel_thread_started_v1003 = 0;
        atomic_increment(&tunnel_generation_v1003);
    }
    value_1 = 0;
    online_server_socket_v1003 = -1;
    is_online_connected_v1003 = 0;
    LOW32(online_session_status_v1003) = 0;
    LOW32(session_request_state_v1003) = 0;
    LOW16(online_session_id_v1003) = 0;
    HIGH32(online_session_id_v1003) = 0;
    online_ping_ms_v1003 = -1;
    online_session_private_key_v1003 = 0;
    online_client_byte_4497a7d = 0;
    online_client_byte_4497a7e = 0;
    online_client_byte_4497a7f = 0;
    online_client_byte_4497a80 = 0;
    online_client_byte_4497a81 = 0;
    online_client_byte_4497a82 = 0;
    online_client_byte_4497a83 = 0;
    online_client_byte_4497a84 = 0;
    online_client_byte_4497a85 = 0;
    online_client_byte_4497a86 = 0;
    online_client_byte_4497a87 = 0;
    online_client_byte_4497a88 = 0;
    online_client_byte_4497a89 = 0;
    online_client_byte_4497a8a = 0;
    online_client_byte_4497a8b = 0;
    online_client_byte_4497a8c = 0;
    online_client_byte_4497a8d = 0;
    online_client_byte_4497a8e = 0;
    online_client_byte_4497a8f = 0;
    online_client_byte_4497a90 = 0;
    online_client_byte_4497a91 = 0;
    online_client_byte_4497a92 = 0;
    online_client_byte_4497a93 = 0;
    online_client_byte_4497a94 = 0;
    online_client_byte_4497a95 = 0;
    online_client_byte_4497a96 = 0;
    online_client_byte_4497a97 = 0;
    online_client_byte_4497a98 = 0;
    online_client_byte_4497a99 = 0;
    online_client_byte_4497a9a = 0;
    online_client_byte_4497a9b = 0;
    *(uint128 *)ymmword_4497AFC.m256_f32 = 0u;
    *(uint128 *)&ymmword_4497AFC.m256_f32[4] = 0u;
    *(uint128 *)ymmword_4497B1C.m256_f32 = 0u;
    *(uint128 *)&ymmword_4497B1C.m256_f32[4] = 0u;
    do {
        *((uint8 *)&online_box_address_v1003 + value_1 + 124) = 0;
        ++value_1;
    } while (value_1 != 96);
    online_client_short_4497b98 = 0;
    online_client_short_4497b9a = 0;
    online_client_byte_4497b9c = 0;
    online_client_byte_4497b9d = 0;
    online_client_byte_4497b9e = 0;
    online_client_byte_4497b9f = 0;
    online_client_byte_4497ba0 = 0;
    online_client_byte_4497ba1 = 0;
    online_client_byte_4497ba2 = 0;
    online_client_byte_4497ba3 = 0;
    online_client_byte_4497ba4 = 0;
    online_client_byte_4497ba5 = 0;
    online_client_byte_4497ba6 = 0;
    online_client_byte_4497ba7 = 0;
    online_client_byte_4497ba8 = 0;
    online_client_byte_4497ba9 = 0;
    online_client_byte_4497baa = 0;
    online_client_byte_4497bab = 0;
    online_client_byte_4497bac = 0;
    online_client_byte_4497bad = 0;
    online_client_byte_4497bae = 0;
    online_client_byte_4497baf = 0;
    online_client_byte_4497bb0 = 0;
    online_client_byte_4497bb1 = 0;
    online_client_byte_4497bb2 = 0;
    online_client_byte_4497bb3 = 0;
    online_client_byte_4497bb4 = 0;
    online_client_byte_4497bb5 = 0;
    online_client_byte_4497bb6 = 0;
    online_client_byte_4497bb7 = 0;
    online_client_byte_4497bb8 = 0;
    online_client_byte_4497bb9 = 0;
    online_client_byte_4497bba = 0;
    online_client_byte_4497bbb = 0;
    online_client_byte_4497bbc = 0;
    online_client_byte_4497bbd = 0;
    online_client_byte_4497bbe = 0;
    online_client_byte_4497bbf = 0;
    online_client_byte_4497bc0 = 0;
    online_client_byte_4497bc1 = 0;
    online_client_byte_4497bc2 = 0;
    online_client_byte_4497bc3 = 0;
    online_client_byte_4497bc4 = 0;
    online_client_byte_4497bc5 = 0;
    online_client_byte_4497bc6 = 0;
    online_client_byte_4497bc7 = 0;
    online_client_byte_4497bc8 = 0;
    online_client_byte_4497bc9 = 0;
    online_client_byte_4497bca = 0;
    online_client_byte_4497bcb = 0;
    memset(&session_member_slots_v1003, 0, 0x800u);
    session_member_count_v1003 = 0;
    result = memset(&session_member_table_v1003, 0, 0x810u);
    BYTE2(ymmword_4497820.m256_f32[1]) &= ~8u;
    *(int64 *)((char *)&online_session_status_v1003 + 4) = 0;
    own_session_member_id_v1003 = 0;
    roster_entry_count_v1003 = 0;
    session_player_counts_v1003 = 0;
    session_voice_state_v1003 = 0;
    return result;
}

extern _UNKNOWN _SI;

// Thread that carries the online traffic over a secure web socket.
// clang-format off
void * websocket_tunnel_thread_c82e0(uint32 *pointer_1, double amount_1)
{
  __int64 _R14;
  __int64 _RCX;
  __int64 _RAX;
  int64 value_1, value_11, value_13, value_14, value_15, value_16, value_19, value_20, value_24, value_28, value_29, value_30, i, value_32;
  int64 value_35, value_36, value_40, value_43, value_44, j;
  int value_2, value_6, value_7, value_8, br_ssl_client_reset_2, value_10, value_12, engine_current_state, value_37, value_45;
  uint64 value_3, value_17, value_18, value_21, value_23, value_31, value_33, value_34;
  bool value_4, value_9;
  char value_5, engine_current_state_2, value_26, engine_current_state_3, value_41;
  uint8 value_22;
  int64 value_25;
  uint32 value_27, value_38, value_39, value_42;
  Vec256 vector_1;
  int128 wide_1;
  uint32 *pointer_2;
  char *text_1;
  void *engine_sendrec_buf;
  void *engine_recvapp_buf;
  uint32 *pointer_3;
  char *text_2;
  char *text_3;
  char *text_4;
  void *engine_sendapp_buf;
  char *text_5;
  char *text_6;
  void *engine_recvrec_buf;
  char *text_7;
  char *text_8;
  char *text;
  char *text_9;
  char s[8];
  void *addr;
  void *buf;
  int64 value_46;
  int optval;
  int value_47;
  int optlen;
  int fds;
  int fds_4;
  void *src;
  void *ptr_;
  void *dest;
  int64 oldlenp;
  uint64 value_48;
  int value_49;
  char *text_10;
  uint8 oldval[32];
  int value_50;
  char value_51;
  char value_52;
  char value_53;
  char value_54;
  char value_55;
  char value_56;
  char value_57;
  char value_58;
  char value_59;
  char value_60;
  char value_61;
  char value_62;
  uint32 *pointer_4;
  bool value_63;

  pointer_2 = pointer_1;
  oldlenp = 48;
  LOW32(value_1) = 0;
  *(uint64 *)vector_1.m256_f32 = 0x2500000001LL;
  value_2 = sysctl(&vector_1, 2u, oldval, &oldlenp, 0, 0);
  value_4 = 1;
  pointer_4 = pointer_1;
  if ( !value_2 && oldlenp == 48 )
  {
    amount_1 = 0.0;
    ptr_ = 0;
    optval = 1;
    value_49 = 0;
    value_47 = 0x10000;
    optlen = 4;
    memset(&vector_1, 0, sizeof(vector_1));
    wide_1 = 0u;
    *(uint64 *)&vector_1.m256_f32[1] = 0x100000002LL;
    snprintf(s, 8u, "%d", pointer_1[44]);
    text_10 = (char *)(pointer_1 + 12);
    if ( !(uint32)sys_getaddrinfo(pointer_1 + 12, s, &vector_1, &ptr_) )
    {
      if ( ptr_ )
      {
        value_5 = 0;
        value_6 = socket(2, 1, 0);
        pointer_1[3] = value_6;
        if ( value_6 >= 0 )
        {
          setsockopt(value_6, 6, 1, &optval, 4u);
          setsockopt(pointer_1[3], 0xFFFF, 2048, &optval, 4u);
          setsockopt(pointer_1[3], 0xFFFF, 4097, &value_47, 4u);
          value_7 = pointer_1[3];
          value_5 = 0;
          value_8 = fcntl(value_7, 3, 0, 0.0);
          fcntl(value_7, 4, value_8 | 4u);
          value_4 = 1;
          if ( connect(pointer_1[3], *((void **)ptr_ + 4), *((uint32 *)ptr_ + 4)) )
          {
            if ( *__error() == 36 )
            {
              value_5 = 0;
            }
            else
            {
              value_5 = 1;
              value_49 = 1;
            }
          }
        }
        sys_freeaddrinfo(ptr_);
        value_3 = (uint64)pointer_4;
        value_9 = ((uint8)value_5 | ((int)pointer_4[3] < 0)) == 0;
        pointer_2 = pointer_4;
        if ( value_9 )
        {
          fds = pointer_4[3];
          fds_4 = 4;
          do
          {
            if ( *pointer_4 != tunnel_generation_v1003 )
              break;
            clock_gettime(4, &oldlenp);
            value_3 = (uint64)pointer_4;
            if ( 1000 * oldlenp + value_48 / 0xF4240 >= *((uint64 *)pointer_4 + 5) )
              break;
          }
          while ( !poll(&fds, 1u, 100) );
          pointer_2 = pointer_4;
          LOW32(value_1) = 0;
          value_4 = 1;
          if ( (fds_4 & 0x40000) != 0 && !getsockopt(pointer_4[3], 0xFFFF, 4103, &value_49, &optlen) && !value_49 )
          {
            pointer_2[1] = value_50 | 1;
            br_ssl_client_init_full((int64)(pointer_2 + 46), (int64)(pointer_2 + 976), 0, 0);
            *((uint64 *)pointer_2 + 885) = &online_client_data_a39710;
            *((uint64 *)pointer_2 + 445) = pointer_2 + 1770;
            br_ssl_engine_set_buffers_bidi((int64)(pointer_2 + 46), (int64)(pointer_2 + 2066), 0x819Au, 1);
            br_ssl_engine_inject_entropy((int64)(pointer_2 + 46), oldval, 32);
            text_1 = text_10;
            br_ssl_client_reset_2 = br_ssl_client_reset(pointer_2 + 46, (int)text_10, 0);
            value_10 = snprintf(
                    (char *)pointer_2 + 41442,
                    0x8000u,
                    "GET /play HTTP/1.1\r\n"
                    "Host: %s\r\n"
                    "Upgrade: websocket\r\n"
                    "Connection: Upgrade\r\n"
                    "Sec-WebSocket-Key: dmkyZ2V0aGVyLWNvbnNvbGU=\r\n"
                    "Sec-WebSocket-Version: 13\r\n"
                    "User-Agent: Leonida\r\n"
                    "\r\n",
                    text_1);
            value_4 = br_ssl_client_reset_2 == 0;
            *((uint64 *)pointer_2 + 10451) = value_10;
          }
        }
      }
    }
  }
  memset(oldval, 0, sizeof(oldval));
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
  if ( value_4 || *pointer_2 != tunnel_generation_v1003 )
    goto LABEL_115;
  value_11 = (int64)(pointer_2 + 46);
  value_1 = 0;
  value_63 = 0;
  buf = (char *)pointer_2 + 82402;
  dest = (char *)0x121E2LL + (uint64)pointer_2;
  addr = (void *)(pointer_2 + 5);
  text_10 = (char *)(pointer_2 + 46);
  src = (char *)pointer_2 + 41442;
  do
  {
    value_46 = value_1;
    do
    {
      engine_current_state = br_ssl_engine_current_state(value_11);
      if ( engine_current_state == 1 )
        goto LABEL_114;
      engine_current_state_2 = engine_current_state;
      value_12 = 0;
      if ( (engine_current_state & 2) != 0 )
      {
        value_13 = (int64)text_10;
        engine_sendrec_buf = (void *)br_ssl_engine_sendrec_buf(text_10, &vector_1);
        value_14 = send(pointer_2[3], engine_sendrec_buf, *(uint64 *)vector_1.m256_f32, 0);
        if ( value_14 <= 0 )
        {
          if ( *__error() != 35 && *__error() != 35 && *__error() != 4 )
            goto LABEL_114;
        }
        else
        {
          br_ssl_engine_sendrec_ack(value_13, value_14);
          value_12 = 1;
        }
      }
      if ( (engine_current_state_2 & 0x10) == 0 )
        goto LABEL_79;
      value_15 = (int64)text_10;
      engine_recvapp_buf = (void *)br_ssl_engine_recvapp_buf(text_10, &vector_1);
      value_16 = *(uint64 *)((char *)0x146A0LL + (uint64)pointer_2);
      value_17 = 0x2000 - value_16;
      if ( *(uint64 *)vector_1.m256_f32 < (uint64)(0x2000 - value_16) )
        value_17 = *(uint64 *)vector_1.m256_f32;
      *(uint64 *)vector_1.m256_f32 = value_17;
      memcpy((char *)dest + value_16, engine_recvapp_buf, value_17);
      *(uint64 *)((char *)0x146A0LL + (uint64)pointer_2) += value_17;
      br_ssl_engine_recvapp_ack(value_15, value_17);
      value_18 = *(uint64 *)((char *)0x146A0LL + (uint64)pointer_2);
      if ( pointer_2[4] )
      {
        value_19 = 0;
      }
      else
      {
        if ( value_18 - 4 > 0x1FFB )
        {
LABEL_43:
          value_12 = 1;
          if ( value_18 <= 0x1FFF )
            goto LABEL_79;
          goto LABEL_114;
        }
        pointer_3 = dest;
        value_19 = 4;
        value_3 = *(uint64 *)((char *)0x146A0LL + (uint64)pointer_2);
        while ( *pointer_3 != 168626701 )
        {
          pointer_3 = (uint32 *)((char *)pointer_3 + 1);
          --value_3;
          ++value_19;
          if ( value_3 <= 3 )
            goto LABEL_43;
        }
        if ( value_18 < 0xC || (value_3 = *(uint64 *)dest ^ 0x312E312F50545448LL | *((uint32 *)dest + 2) ^ 0x31303120LL) != 0 )
        {
          text_8 = &byte_a816a4;
          if ( value_18 >= 0xC )
            text_8 = (char *)dest;
          log_printf_7eef0("vi2gether: secure web: the server answered '%.12s'", text_8, value_3, amount_1);
LABEL_114:
          LOW32(value_1) = value_46;
          value_4 = value_63;
          goto LABEL_115;
        }
        pointer_2[4] = 1;
      }
      value_3 = value_18 - value_19;
      if ( value_18 - value_19 < 2 )
        goto LABEL_78;
      while ( 1 )
      {
        value_20 = 2;
        _R14 = (char *)dest + value_19;
        value_21 = *((uint8 *)dest + value_19 + 1) & 0x7F;
        if ( value_21 == 126 )
        {
          if ( value_3 < 4 )
            goto LABEL_77;
          __asm { movbe   si, [r14+2] }
          if ( _SI > 0x1000u )
            goto LABEL_114;
          value_21 = _SI;
          value_20 = 4;
        }
        if ( *((char *)dest + value_19 + 1) < 0 )
          goto LABEL_114;
        value_22 = *((uint8 *)dest + value_19) & 0xF;
        if ( value_22 == 8 )
          goto LABEL_114;
        value_23 = value_20 + value_21;
        if ( value_3 < value_20 + value_21 )
          break;
        if ( value_22 != 9 )
        {
          if ( value_22 <= 2u )
          {
            if ( value_22 )
            {
              value_29 = 0;
              *(uint64 *)((char *)0x146A8LL + (uint64)pointer_4) = 0;
            }
            else
            {
              value_29 = *(uint64 *)((char *)0x146A8LL + (uint64)pointer_4);
            }
            if ( value_29 + value_21 >= 0x4B1 )
            {
              *(uint64 *)((char *)0x146A8LL + (uint64)pointer_4) = value_29 + value_21;
            }
            else
            {
              memcpy((char *)buf + value_29, &((char *)_R14)[value_20], value_21);
              value_31 = *(uint64 *)((char *)0x146A8LL + (uint64)pointer_4) + value_21;
              *(uint64 *)((char *)0x146A8LL + (uint64)pointer_4) = value_31;
              if ( *(_QWORD *)(_R14) < 0 && value_31 <= 0x4B0 && *((uint16 *)pointer_4 + 11) )
                sendto(pointer_4[2], buf, value_31, 0, addr, 0x10u);
            }
          }
          goto LABEL_46;
        }
        value_24 = *((uint64 *)pointer_4 + 10451);
        value_25 = value_21 >= 0x7E;
        if ( value_24 + value_21 + 2 * value_25 + 6 <= 0x8000 )
        {
          text_2 = (char *)src + value_24;
          value_26 = 126;
          value_27 = pointer_4[1]
              ^ (pointer_4[1] << 13)
              ^ ((uint32)(pointer_4[1] ^ (pointer_4[1] << 13)) >> 17)
              ^ (32 * (pointer_4[1] ^ (pointer_4[1] << 13) ^ ((uint32)(pointer_4[1] ^ (pointer_4[1] << 13)) >> 17)));
          if ( value_21 < 0x7E )
            value_26 = value_21;
          pointer_4[1] = value_27;
          LOW32(oldlenp) = value_27;
          *text_2 = -118;
          text_2[1] = value_26 | 0x80;
          if ( value_21 < 0x7E )
          {
            AT(uint32, text_2, 2) = value_27;
            value_28 = 2;
            if ( value_21 )
              goto LABEL_64;
          }
          else
          {
            text_2[2] = BYTE1(value_21);
            text_2[3] = value_21;
            *((uint32 *)text_2 + 1) = value_27;
            value_28 = 4;
LABEL_64:
            value_30 = (int64)&text_2[value_28 + 4];
            text_3 = &((char *)_R14)[value_20];
            for ( i = 0; i != value_21; ++i )
              AT(uint8, value_30, i) = text_3[i] ^ *((uint8 *)&oldlenp + (i & 3));
          }
          *((uint64 *)pointer_4 + 10451) += value_21 + 2 * value_25 + 6;
        }
LABEL_46:
        value_19 += value_23;
        pointer_2 = pointer_4;
        value_18 = *(uint64 *)((char *)0x146A0LL + (uint64)pointer_4);
        value_3 = value_18 - value_19;
        if ( value_18 - value_19 <= 1 )
          goto LABEL_77;
      }
      pointer_2 = pointer_4;
LABEL_77:
      value_3 = value_18 - value_19;
LABEL_78:
      text_4 = (char *)dest;
      *(uint64 *)((char *)0x146A0LL + (uint64)pointer_2) = value_3;
      memmove(text_4, &text_4[value_19], value_3);
      value_12 = 1;
LABEL_79:
      if ( (engine_current_state_2 & 8) != 0 && *((uint64 *)pointer_2 + 10451) )
      {
        value_32 = (int64)text_10;
        engine_sendapp_buf = (void *)br_ssl_engine_sendapp_buf(text_10, &vector_1);
        value_33 = *((uint64 *)pointer_2 + 10451);
        text_5 = (char *)src;
        if ( *(uint64 *)vector_1.m256_f32 < value_33 )
          value_33 = *(uint64 *)vector_1.m256_f32;
        *(uint64 *)vector_1.m256_f32 = value_33;
        memcpy(engine_sendapp_buf, src, value_33);
        br_ssl_engine_sendapp_ack(value_32, *(int64 *)vector_1.m256_f32);
        br_ssl_engine_flush(value_32, 0);
        value_34 = *((uint64 *)pointer_2 + 10451) - *(uint64 *)vector_1.m256_f32;
        text_6 = &text_5[*(uint64 *)vector_1.m256_f32];
        *((uint64 *)pointer_2 + 10451) = value_34;
        memmove(text_5, text_6, value_34);
        value_12 = 1;
      }
      if ( (engine_current_state_2 & 4) != 0 )
      {
        value_35 = (int64)text_10;
        engine_recvrec_buf = (void *)br_ssl_engine_recvrec_buf(text_10, &vector_1);
        value_36 = recv(pointer_2[3], engine_recvrec_buf, *(uint64 *)vector_1.m256_f32, 0);
        if ( value_36 > 0 )
        {
          br_ssl_engine_recvrec_ack(value_35, value_36);
          value_12 = 1;
        }
        else if ( !value_36 || *__error() != 35 && *__error() != 35 && *__error() != 4 )
        {
          goto LABEL_114;
        }
      }
      value_11 = (int64)text_10;
    }
    while ( value_12 );
    text_7 = text_10;
    LOW32(oldlenp) = pointer_2[3];
    engine_current_state_3 = br_ssl_engine_current_state(text_10);
    value_1 = value_46;
    HIGH32(oldlenp) = (uint16)(2 * (engine_current_state_3 & 2) + 1);
    LOW32(value_48) = pointer_2[2];
    HIGH32(value_48) = 1;
    value_37 = pointer_2[4];
    if ( value_37 != 0 && (uint32)value_46 == 0 )
    {
      log_printf_7eef0("vi2gether: secure web is up", amount_1);
      value_37 = pointer_2[4];
      value_1 = 1;
    }
    value_4 = value_63;
    value_38 = 2;
    if ( !value_37 )
    {
      clock_gettime(4, &vector_1);
      value_3 = 0x431BDE82D7B634DBLL;
      if ( 1000LL * *(uint64 *)vector_1.m256_f32 + *(uint64 *)&vector_1.m256_f32[2] / 0xF4240uLL >= *((uint64 *)pointer_2 + 5) )
        break;
      value_38 = (((uint32)pointer_2[4] | 0x200000000uLL) - 1) >> 32;
    }
    poll(&oldlenp, value_38, 100);
    if ( pointer_2[4] )
    {
      value_39 = 0;
      do
      {
        *(uint32 *)s = 16;
        _RAX = recvfrom(pointer_2[2], &vector_1, 0x4B0u, 128, addr, s);
        if ( (int64)_RAX <= 0 )
          break;
        value_40 = *((uint64 *)pointer_2 + 10451);
        value_3 = _RAX >= 0x7E;
        if ( value_40 + _RAX + 2 * value_3 + 6 <= 0x8000 )
        {
          _RCX = (char *)src + value_40;
          value_41 = 126;
          value_42 = pointer_2[1]
              ^ (pointer_2[1] << 13)
              ^ ((uint32)(pointer_2[1] ^ (pointer_2[1] << 13)) >> 17)
              ^ (32 * (pointer_2[1] ^ (pointer_2[1] << 13) ^ ((uint32)(pointer_2[1] ^ (pointer_2[1] << 13)) >> 17)));
          if ( _RAX < 0x7E )
            value_41 = _RAX;
          pointer_2[1] = value_42;
          LOW32(ptr_) = value_42;
          *(_QWORD *)(_RCX) = -126;
          ((char *)_RCX)[1] = value_41 | 0x80;
          value_43 = 2;
          if ( _RAX >= 0x7E )
          {
            value_43 = 4;
            __asm { movbe   [rcx+2], ax }
          }
          *(uint32 *)&((char *)_RCX)[value_43] = value_42;
          value_3 = _RAX + 2 * value_3 + 6;
          value_44 = (int64)&((char *)_RCX)[value_43 + 4];
          for ( j = 0; j != _RAX; ++j )
            AT(uint8, value_44, j) = *((uint8 *)vector_1.m256_f32 + j) ^ *((uint8 *)&ptr_ + (j & 3));
          *((uint64 *)pointer_2 + 10451) += value_3;
        }
        if ( !pointer_2[4] )
          break;
      }
      while ( value_39++ < 0x3F );
    }
    value_11 = (int64)text_7;
  }
  while ( *pointer_2 == tunnel_generation_v1003 );
LABEL_115:
  if ( *pointer_2 == tunnel_generation_v1003 )
  {
    text = "did not come up";
    text_9 = "ended";
    tunnel_active_generation_v1003 = *pointer_2;
    if ( value_4 )
      text = "cannot be reached";
    if ( !(uint32)value_1 )
      text_9 = text;
    log_printf_7eef0("vi2gether: secure web %s", text_9, value_3, text, amount_1);
  }
  value_45 = pointer_2[3];
  if ( value_45 >= 0 )
    close(value_45);
  close(pointer_2[2]);
  free_thunk(pointer_2);
  return 0;
}
// clang-format on

extern Vec256 ymmword_4F4A178;
extern Vec256 ymmword_35F93A0;
extern Vec256 ymmword_35F93C0;
extern Vec256 ymmword_35F93E0;
extern Vec256 ymmword_35F9400;
extern Vec256 ymmword_35F9420;
extern Vec256 ymmword_35F9440;
extern Vec256 ymmword_35F9460;
extern Vec256 ymmword_35F9480;
extern Vec256 ymmword_35F94A0;
extern Vec256 ymmword_35F94C0;
extern Vec256 ymmword_35F94F8;
extern Vec256 ymmword_35F9538;
extern Vec256 ymmword_35F9558;
extern Vec256 ymmword_35F9578;
extern Vec256 ymmword_35F9598;
extern Vec256 ymmword_35F95B8;
extern Vec256 ymmword_35F95D8;
extern Vec256 ymmword_35F95F8;
extern Vec256 ymmword_35F9618;

// Sends a last realtime packet and clears the realtime state.
void leave_realtime_session_c9080(int64 text) {
    int realtime_packet;
    int64 value_1;

    if ((uint32)clock_sample_table_v1003) {
        if ((uint32)realtime_leave_state_v1003 <= 1) {
            memset(&keepalive_packet_buffer_v1003, 0, 0x3498u);
            LOW8(ymmword_4F4A178.m256_f32[3]) = 9;
            if (realtime_leave_state_v1003 == 1)
                build_keepalive_packet_c94f0();
            realtime_leave_state_v1003 = 3;
            realtime_packet = build_realtime_packet_c9790(&realtime_send_buffer_v1003, 0x494u, &value_1);
            if (realtime_packet < 0) {
                ++realtime_change_count_v1003;
            } else if (realtime_send_function_v1003) {
                realtime_send_function_v1003(realtime_send_context_v1003, &realtime_send_buffer_v1003, (uint32)realtime_packet);
            }
        }
        log_printf_7eef0("rv: left (%s)", (char *)text);
        realtime_event_ring_positions_v1003 = 0;
        LOW32(clock_sample_table_v1003) = 0;
        *(uint128 *)ymmword_35F93A0.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F93A0.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F93C0.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F93C0.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F93E0.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F93E0.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F9400.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F9400.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F9420.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F9420.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F9440.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F9440.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F9460.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F9460.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F9480.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F9480.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F94A0.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F94A0.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F94C0.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F94C0.m256_f32[4] = 0u;
        queue_realtime_state_notice_c9260(0, 0);
        HIGH32(clock_sample_table_v1003[0]) = 0;
        LOW8(realtime_session_state_v1003) = 0;
        memset(&realtime_player_table_v1003, 0, 0xA00u);
        online_client_int_4f7a398 = 0;
        menu_event_read_position_v1003 = 0;
        *(uint128 *)ymmword_35F94F8.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F94F8.m256_f32[4] = 0u;
        online_client_data_35f9518 = 0u;
        data_35f9528 = 0u;
        *(uint128 *)ymmword_35F9538.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F9538.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F9558.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F9558.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F9578.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F9578.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F9598.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F9598.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F95B8.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F95B8.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F95D8.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F95D8.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F95F8.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F95F8.m256_f32[4] = 0u;
        *(uint128 *)ymmword_35F9618.m256_f32 = 0u;
        *(uint128 *)&ymmword_35F9618.m256_f32[4] = 0u;
        if (realtime_leave_value_v1003) {
            fclose(realtime_leave_value_v1003);
            realtime_leave_value_v1003 = 0;
        }
    }
}

extern Vec256 ymmword_35F94A0;

// Sets the realtime connection state and posts a notice to the menu.
uint64 queue_realtime_state_notice_c9260(int arg_1, char arg_2) {
    uint64 result, value_2, value_4;
    int64 value_1, value_3, src;
    int16 value_5;
    uint8 buffer_1[2];

    buffer_1[0] = arg_1;
    buffer_1[1] = arg_2;
    value_5 = 0;
    if (!arg_1)
        arg_2 = 0;
    HIGH32(clock_sample_table_v1003[0]) = (arg_1 == 0) + 3;
    HIGH8(realtime_session_state_v1003) = arg_2;
    LOW8(realtime_session_state_v1003) = 0;
    if ((uint8)realtime_local_slot_v1003) {
        LOW8(realtime_local_slot_v1003) = 0;
        is_realtime_roster_changed_v1003 = 1;
        realtime_pending_notice_count_v1003 = 0;
        drain_shared_ring_cbec0(&realtime_event_ring_head_v1003, 13, 0, 0, 0);
        if (realtime_player_count_v1003) {
            push_shared_ring_record_cc190((char *)&loc_B + 1, (uint8)realtime_local_slot_v1003, 0, 0);
            is_realtime_roster_changed_v1003 = 0;
        }
    }
    drain_shared_ring_cbec0(&realtime_event_ring_head_v1003, 67, 0, 0, 0);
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
    src = 4259852;
    has_realtime_markers_v1003 |= realtime_marker_count_v1003 != 0;
    result = (uint32)realtime_event_ring_positions_v1003;
    realtime_marker_count_v1003 = 0;
    online_page_notice_kind_v1003 = 0;
    if ((uint32)(HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 - realtime_event_ring_positions_v1003) >
        0xF) {
        value_1 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
        value_2 = (uint32)(realtime_event_ring_head_v1003 - value_1);
        if ((uint32)value_2 >= 8)
            value_2 = 8;
        memcpy((char *)realtime_event_ring_data_v1003 + value_1, &src, value_2);
        memcpy(realtime_event_ring_data_v1003, &buffer_1[value_2 - 8], (uint32)(8 - value_2));
        value_3 = ((uint32)realtime_event_ring_positions_v1003 + 8) & (uint32)(realtime_event_ring_head_v1003 - 1);
        value_4 = (uint32)(realtime_event_ring_head_v1003 - value_3);
        if ((uint32)value_4 >= 4)
            value_4 = 4;
        memcpy((char *)realtime_event_ring_data_v1003 + value_3, buffer_1, value_4);
        result = (uint64)memcpy(realtime_event_ring_data_v1003, &buffer_1[value_4], (uint32)(4 - value_4));
        LOW32(realtime_event_ring_positions_v1003) = realtime_event_ring_positions_v1003 + 16;
        ++LOW32(ymmword_35F94A0.m256_f32[1]);
    } else {
        ++realtime_dropped_event_count_v1003;
    }
    return result;
}

// Reads records of one type from a ring buffer and hands each to a handler.
uint64 drain_shared_ring_cbec0(void **pointer_1, uint32 arg_1, uint32 (*pointer_2)(int16 *, int64), int64 arg_2, int arg_3) {
    uint64 result, value_3, value_6, value_9, value_12, value_15;
    int value_1, current_drained_record_header_v1003, value_7, value_14, value_16, value_17, value_18;
    int64 value_2, value_5, value_8, value_11;
    uint32 value_4, value_10;
    char value_13;
    uint16 dest;
    uint8 value_19;
    void **pointer_3;
    char *text_1;
    char *text_2;
    char *text_3;
    void *src;

    result = *((uint32 *)pointer_1 + 2);
    value_1 = *((uint32 *)pointer_1 + 1);
    value_17 = result;
    if ((uint32)result != value_1) {
        result = arg_1;
        pointer_3 = pointer_1;
        value_15 = arg_1;
        if (*((uint32 *)pointer_1 + arg_1 + 4)) {
            value_14 = 0;
            value_13 = arg_1;
            do {
                value_2 = value_17 & (uint32)(*(uint32 *)pointer_3 - 1);
                value_3 = (uint32)(*(uint32 *)pointer_3 - value_2);
                if ((uint32)value_3 >= 8)
                    value_3 = 8;
                memcpy(&drained_record_header_v1003, (char *)pointer_3[42] + value_2, value_3);
                memcpy((char *)&drained_record_header_v1003 + value_3, pointer_3[42], (uint32)(8 - value_3));
                current_drained_record_header_v1003 = (uint16)drained_record_header_v1003;
                value_4 = (uint16)drained_record_header_v1003 - 8;
                value_5 = (value_17 + 8) & (uint32)(*(uint32 *)pointer_3 - 1);
                value_6 = (uint32)(*(uint32 *)pointer_3 - value_5);
                if ((uint32)value_6 >= value_4)
                    value_6 = value_4;
                memcpy(&online_client_data_508b378, (char *)pointer_3[42] + value_5, value_6);
                memcpy((char *)&drained_record_header_v1003 + value_6 + 8, pointer_3[42], value_4 - (uint32)value_6);
                if (online_client_byte_508b372 == value_13 && (!pointer_2 || pointer_2(&drained_record_header_v1003, arg_2))) {
                    value_7 = *(uint32 *)pointer_3;
                    text_1 = (char *)pointer_3[42];
                    value_8 = value_17 & (uint32)(*(uint32 *)pointer_3 - 1);
                    src = text_1;
                    value_9 = (uint32)(value_7 - value_8);
                    if ((uint32)value_9 >= 8)
                        value_9 = 8;
                    text_2 = &text_1[value_8];
                    memcpy(&dest, text_2, value_9);
                    memcpy((char *)&dest + value_9, src, (uint32)(8 - value_9));
                    result = value_19;
                    if (value_19) {
                        if (value_19 >= 0x50u)
                            LOW8(result) = 0;
                        --*((uint32 *)pointer_1 + (uint8)result + 4);
                        value_19 = 0;
                        memcpy(text_2, &dest, value_9);
                        result = (uint64)memcpy(pointer_1[42], (char *)&dest + value_9, (uint32)(8 - value_9));
                    }
                    if (arg_3) {
                        pointer_3 = pointer_1;
                        value_1 = *((uint32 *)pointer_1 + 1);
                        break;
                    }
                    ++value_14;
                    pointer_3 = pointer_1;
                }
                result = ((current_drained_record_header_v1003 + 7) & 0xFFFFFFF8) + value_17;
                value_1 = *((uint32 *)pointer_3 + 1);
                value_17 = result;
                if ((uint32)result == value_1) {
                    value_1 = result;
                    break;
                }
                result = value_15;
            } while (*((uint32 *)pointer_3 + value_15 + 4));
        }
        value_10 = *((uint32 *)pointer_3 + 2);
        if (value_10 != value_1) {
            text_3 = (char *)pointer_3[42];
            value_16 = *(uint32 *)pointer_3;
            value_18 = *(uint32 *)pointer_3 - 1;
            do {
                value_11 = value_18 & value_10;
                value_12 = (uint32)(value_16 - value_11);
                if ((uint32)value_12 >= 8)
                    value_12 = 8;
                memcpy(&dest, &text_3[value_11], value_12);
                result = (uint64)memcpy((char *)&dest + value_12, text_3, (uint32)(8 - value_12));
                if (value_19)
                    break;
                result = (dest + 7) & 0xFFFFFFF8;
                value_10 += result;
                *((uint32 *)pointer_1 + 2) = value_10;
            } while (value_10 != value_1);
        }
    }
    return result;
}

// Appends a typed record to the ring shared with the menu.
uint64 push_shared_ring_record_cc190(void *pointer_1, uint32 arg_1, int64 arg_2, int64 arg_3) {
    char value_1, value_4, value_9, value_15, value_16;
    uint32 value_2, value_5, value_10;
    uint8 value_3;
    int64 value_6, value_8, value_11, value_13;
    uint64 result, value_12, value_14;
    int16 src;
    int value_17;
    int64 (*value_7)(void *, int64);
    uint8 *pointer_2;
    char *text_1;
    void *pointer_3;
    uint8 buffer_1[3];
    uint8 buffer_2[2];
    uint8 buffer_3[2];
    char buffer_4[41];

    value_1 = arg_1;
    value_2 = arg_3;
    value_3 = (uint8)pointer_1;
    pointer_3 = (void *)arg_2;
    buffer_4[0] = arg_1;
    value_4 = 1;
    switch ((int)pointer_1) {
    case 6:
    case 7:
    case 14:
    case 18:
        value_5 = 64;
        goto LABEL_14;
    case 9:
    case 12:
    case 15:
        value_6 = (uint8)pointer_1;
        value_7 = 0;
        pointer_2 = 0;
        value_8 = 0;
        goto LABEL_18;
    case 10:
    case 21:
        drain_shared_ring_cbec0(realtime_event_ring_head_v1003, (uint8)pointer_1, match_record_type_cc470, buffer_4, 1);
        value_1 = buffer_4[0];
        goto LABEL_19;
    case 13:
        drain_shared_ring_cbec0(realtime_event_ring_head_v1003, 13, match_record_key_cc460, pointer_3, 1);
        value_5 = 128;
        goto LABEL_10;
    case 16:
    case 17:
        goto LABEL_13;
    case 19:
        buffer_1[0] = arg_1;
        buffer_1[1] = *(uint8 *)pointer_3;
        buffer_1[2] = *((uint8 *)pointer_3 + 1);
        drain_shared_ring_cbec0(realtime_event_ring_head_v1003, 19, match_record_type_and_key_cc440, buffer_1, 1);
    LABEL_13:
        value_5 = 256;
        goto LABEL_14;
    case 20:
        value_5 = 2048;
        goto LABEL_14;
    case 22:
        buffer_2[0] = arg_1;
        value_7 = match_record_type_and_slot_cc480;
        pointer_2 = buffer_2;
        value_6 = 22;
        buffer_2[1] = *((uint8 *)pointer_3 + 12);
        goto LABEL_17;
    case 24:
        value_5 = 1024;
        value_9 = *(uint8 *)pointer_3;
        if (*(char *)pointer_3 >= 0) {
            buffer_3[0] = arg_1;
            buffer_3[1] = value_9;
            drain_shared_ring_cbec0(realtime_event_ring_head_v1003, 24, match_record_type_and_index_cc4a0, buffer_3, 1);
        }
        goto LABEL_10;
    case 67:
        value_5 = 16;
    LABEL_10:
        value_4 = 0;
    LABEL_14:
        value_6 = (uint8)pointer_1;
        result = (uint64)realtime_event_ring_head_v1003;
        if (((int *)&realtime_event_ring_head_v1003)[(uint8)pointer_1 + 4] < value_5)
            goto LABEL_19;
        if (value_4)
            goto LABEL_21;
        value_7 = 0;
        pointer_2 = 0;
    LABEL_17:
        value_8 = 1;
    LABEL_18:
        drain_shared_ring_cbec0(realtime_event_ring_head_v1003, value_6, value_7, pointer_2, value_8);
    LABEL_19:
        result = value_2 + 8;
        src = value_2 + 8;
        value_15 = (char)pointer_1;
        value_16 = value_1;
        value_17 = 0;
        if (value_2 > 0x328 || (result = (uint32)realtime_event_ring_positions_v1003, value_10 = (value_2 + 15) & 0xFFFF8,
                                HIGH32(realtime_event_ring_positions_v1003) + ((int *)&realtime_event_ring_head_v1003)[0] -
                                        (int)realtime_event_ring_positions_v1003 <
                                    value_10)) {
        LABEL_21:
            ++realtime_dropped_event_count_v1003;
        } else {
            value_11 = (uint32)realtime_event_ring_positions_v1003 & (((int *)&realtime_event_ring_head_v1003)[0] - 1);
            value_12 = (uint32)(((int *)&realtime_event_ring_head_v1003)[0] - value_11);
            if ((uint32)value_12 >= 8)
                value_12 = 8;
            memcpy((char *)realtime_event_ring_data_v1003 + value_11, &src, value_12);
            memcpy(realtime_event_ring_data_v1003, (char *)&src + value_12, (uint32)(8 - value_12));
            text_1 = (char *)pointer_3;
            value_13 = ((uint32)realtime_event_ring_positions_v1003 + 8) & (uint32)(((int *)&realtime_event_ring_head_v1003)[0] - 1);
            value_14 = (uint32)(((int *)&realtime_event_ring_head_v1003)[0] - value_13);
            if ((uint32)value_14 >= value_2)
                value_14 = value_2;
            memcpy((char *)realtime_event_ring_data_v1003 + value_13, pointer_3, value_14);
            memcpy(realtime_event_ring_data_v1003, &text_1[value_14], value_2 - (uint32)value_14);
            result = value_3;
            LOW32(realtime_event_ring_positions_v1003) = value_10 + realtime_event_ring_positions_v1003;
            ++((int *)&realtime_event_ring_head_v1003)[value_3 + 4];
        }
        return result;
    default:
        goto LABEL_19;
    }
}

// Ring match callback comparing a type byte and a 16 bit key.
int64 match_record_type_and_key_cc440(int64 arg_1, int64 arg_2) {
    int64 result;

    result = 0;
    if (AT(uint8, arg_1, 3) == *(uint8 *)arg_2)
        return AT(uint16, arg_2, 1) == AT(uint16, arg_1, 8);
    return result;
}

// Ring match callback comparing a 16 bit key.
int64 match_record_key_cc460(void *pointer_1, int64 arg_1) {
    return *((uint16 *)pointer_1 + 4) == *(uint16 *)arg_1;
}

// Ring match callback comparing a type byte.
int64 match_record_type_cc470(void *pointer_1, int64 arg_1) {
    return *((uint8 *)pointer_1 + 3) == *(uint8 *)arg_1;
}

// Ring match callback comparing a type byte and the byte at offset 20.
int64 match_record_type_and_slot_cc480(void *pointer_1, int64 arg_1) {
    int64 result;

    result = 0;
    if (*((uint8 *)pointer_1 + 3) == *(uint8 *)arg_1)
        return *((uint8 *)pointer_1 + 20) == AT(uint8, arg_1, 1);
    return result;
}

// Ring match callback comparing a type byte and the byte at offset 8.
int64 match_record_type_and_index_cc4a0(void *pointer_1, int64 arg_1) {
    int64 result;

    result = 0;
    if (*((uint8 *)pointer_1 + 3) == *(uint8 *)arg_1)
        return *((uint8 *)pointer_1 + 8) == AT(uint8, arg_1, 1);
    return result;
}

// Reads the menu's arena address and size from its control page.
int64 read_menu_arena_bounds_cc4c0(void) {
    int game_memory_81670;
    int64 value_1, result, value_2;
    uint64 value_3;

    if (is_direct_memory_access_enabled_v1003)
        game_memory_81670 = copy_game_memory_direct_944a0((void *)0x9200000020LL, (uint32)&value_2, 16, 0);
    else
        game_memory_81670 = read_game_memory_81670((void *)game_process_pid_v1003, 0x20u, &value_2, 16);
    value_1 = 0;
    if (game_memory_81670) {
        result = 0xFFFFFFFFLL;
    } else {
        value_1 = 0;
        menu_arena_start_address_v1003 = value_2;
        if (value_3 < 0x1000001)
            value_1 = value_3;
        result = (uint32)(value_3 < 0x1000001) - 1;
    }
    menu_arena_size_v1003 = value_1;
    return result;
}

// Keeps the last eight delay and time offset samples.
void record_clock_sample_cd530(uint64 arg_1, int64 arg_2, uint64 arg_3) {
    bool value_1;
    uint64 value_2, value_3;
    char current_clock_sample_count_v1003, value_5;
    int64 value_4;
    uint32 value_6;

    value_1 = arg_3 < arg_1;
    value_2 = arg_3 - arg_1;
    if (!value_1) {
        current_clock_sample_count_v1003 = clock_sample_count_v1003;
        value_3 = arg_2 - ((value_2 >> 1) + arg_1);
        if (clock_sample_count_v1003 == 8) {
            value_4 = 2 * (uint32)(uint8)clock_sample_index_v1003;
            value_5 = (clock_sample_index_v1003 + 1) & 7;
            clock_sample_table_v1003[value_4 + 42965] = value_2;
            clock_sample_table_v1003[value_4 + 42966] = value_3;
            clock_sample_index_v1003 = value_5;
        } else {
            ++clock_sample_count_v1003;
            value_6 = 2 * ((clock_sample_index_v1003 + current_clock_sample_count_v1003) & 7);
            clock_sample_table_v1003[value_6 + 42965] = value_2;
            clock_sample_table_v1003[value_6 + 42966] = value_3;
        }
    }
}

// Probably: scans waiting reliable events and counts certain kinds up to a limit.
int64 check_reliable_queue_room_cd5b0(void) {
    int64 result, current_reliable_queue_head_v1003_2, value_3, value_6, value_7, value_8;
    int16 value_1, current_reliable_queue_tail_v1003;
    uint8 current_reliable_queue_head_v1003;
    int value_2;
    uint32 value_4, value_5, value_9;

    result = (uint16)reliable_next_sequence_v1003;
    if (!reliable_next_sequence_v1003)
        return result;
    value_1 = online_client_short_4ef6c2e;
    current_reliable_queue_head_v1003 = reliable_queue_head_v1003;
    value_2 = 3409096;
    while (1) {
        current_reliable_queue_head_v1003_2 = current_reliable_queue_head_v1003;
        if (((16 * (reliable_queue_extra_v1003 != 0)) | 8u) <= current_reliable_queue_head_v1003 ||
            current_reliable_queue_head_v1003 && (uint16)(value_1 - online_client_short_4ef807a) > 0x17u)
            return result;
        current_reliable_queue_tail_v1003 = reliable_queue_tail_v1003;
        value_3 = 102LL * (uint16)reliable_queue_tail_v1003;
        value_4 = LOW8(clock_sample_table_v1003[value_3 + 1211]);
        if (value_4 <= 0x18) {
            if (_bittest(&value_2, value_4))
                goto LABEL_4;
            if (value_4 == 24)
                break;
        }
        if ((uint8)current_reliable_queue_head_v1003_2)
            goto LABEL_15;
    LABEL_4:
        reliable_next_sequence_v1003 = result - 1;
        memmove(&reliable_queue_tail_v1003, &online_client_data_4ef8196, 2 * (uint32)(uint16)(result - 1));
        current_reliable_queue_head_v1003 = current_reliable_queue_head_v1003_2 + 1;
        *((uint16 *)&clock_sample_table_v1003[959] + current_reliable_queue_head_v1003_2 + 1) = current_reliable_queue_tail_v1003;
        *((uint8 *)&clock_sample_table_v1003[971] + current_reliable_queue_head_v1003_2 + 2) = 0;
        clock_sample_table_v1003[current_reliable_queue_head_v1003_2 + 975] = 0;
        online_client_short_4ef6c2e = value_1 + 1;
        reliable_queue_head_v1003 = current_reliable_queue_head_v1003_2 + 1;
        *((uint16 *)&clock_sample_table_v1003[965] + current_reliable_queue_head_v1003_2 + 1) = value_1;
        ++online_client_long_4f4a0d0;
        ++value_1;
        result = (uint16)reliable_next_sequence_v1003;
        if (!reliable_next_sequence_v1003)
            return result;
    }
    if (!(uint8)current_reliable_queue_head_v1003_2 || (clock_sample_table_v1003[value_3 + 1212] & 0x8000) != 0)
        goto LABEL_4;
LABEL_15:
    value_5 = 0;
    value_6 = 0;
    while (2) {
        value_8 = 102LL * *((uint16 *)&clock_sample_table_v1003[959] + value_6 + 1);
        value_9 = LOW8(clock_sample_table_v1003[value_8 + 1211]);
        if (value_9 > 0x18)
            goto LABEL_16;
        LOW32(value_7) = 0;
        if (_bittest(&value_2, value_9))
            goto LABEL_17;
        if (value_9 != 24) {
        LABEL_16:
            LOW32(value_7) = 1;
            goto LABEL_17;
        }
        value_7 = (clock_sample_table_v1003[value_8 + 1212] & 0x8000) == 0;
    LABEL_17:
        value_5 += value_7;
        if (current_reliable_queue_head_v1003_2 != ++value_6)
            continue;
        break;
    }
    if (value_5 <= 7)
        goto LABEL_4;
    return result;
}

// Returns the game color name closest to an RGB value.
char *pick_game_color_name_cdfd0(uint32 arg_1) {
    Vec128 vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7, vector_8, vector_9, vector_10, vector_11, vector_12,
        vector_13;
    int value_1, value_3, value_4, value_6, value_11, value_14;
    uint32 value_2, value_15, value_16;
    uint32 value_5, value_7, value_10, value_17;
    int64 value_8, value_13, value_18, value_20, value_21, value_23, value_25;
    bool value_9, value_12, value_24;
    int32 value_19;
    char value_22;

    vector_1.m128i_i32[0] = arg_1;
    value_1 = (uint8)arg_1;
    value_2 = HIGH16(arg_1);
    value_3 = BYTE1(arg_1);
    value_4 = (uint8)arg_1 - 136;
    vector_1.m128i_i32[1] = arg_1;
    vector_1.m128i_i32[2] = arg_1;
    vector_1.m128i_i32[3] = arg_1;
    vector_2 = v_paddd(v_psrld(vector_1, 16), (Vec128)online_client_block_ab5b60);
    vector_3.m128i_i32[0] = BYTE1(arg_1);
    vector_3.m128i_i32[1] = BYTE1(arg_1);
    vector_3.m128i_i32[2] = BYTE1(arg_1);
    vector_3.m128i_i32[3] = BYTE1(arg_1);
    vector_4 = v_paddd(vector_3, (Vec128)online_client_block_ab8fb0);
    vector_5.m128i_i32[0] = (uint8)arg_1;
    vector_5.m128i_i32[1] = (uint8)arg_1;
    vector_5.m128i_i32[2] = (uint8)arg_1;
    vector_5.m128i_i32[3] = (uint8)arg_1;
    vector_6 = v_paddd(vector_5, (Vec128)online_client_block_ab8040);
    value_5 = 3 * ((uint8)arg_1 - 205) * ((uint8)arg_1 - 205) + 2 * (value_2 - 32) * (value_2 - 32) +
              4 * (BYTE1(arg_1) - 153) * (BYTE1(arg_1) - 153);
    value_6 = BYTE1(arg_1) - 136;
    vector_7 = v_pmulld(vector_2, vector_2);
    value_7 = 3 * (value_1 - 149) * (value_1 - 149) + 2 * (value_2 - 122) * (value_2 - 122) + 4 * (value_3 - 221) * (value_3 - 221);
    value_8 = 0;
    vector_8 = v_pmulld(vector_4, vector_4);
    value_9 = value_7 < value_5;
    if (value_7 < value_5)
        value_5 = 3 * (value_1 - 149) * (value_1 - 149) + 2 * (value_2 - 122) * (value_2 - 122) + 4 * (value_3 - 221) * (value_3 - 221);
    LOW8(value_8) = value_9;
    vector_9 = v_paddd(v_paddd(vector_7, vector_7), v_pslld(vector_8, 2));
    vector_10 = v_pmulld(vector_6, vector_6);
    value_10 = 3 * value_4 * value_4 + 2 * (value_2 - 136) * (value_2 - 136) + 4 * value_6 * value_6;
    value_11 = value_1 - 144;
    value_12 = value_10 < value_5;
    if (value_10 < value_5)
        value_5 = value_10;
    value_13 = 2;
    vector_11 = v_paddd(vector_10, vector_10);
    if (!value_12)
        value_13 = value_8;
    value_14 = (value_3 - 169) * (value_3 - 169);
    vector_12 = v_paddd(v_paddd(vector_10, vector_11), vector_9);
    value_15 = vector_12.m128i_u32[3];
    value_16 = vector_12.m128i_u32[2];
    value_17 = 3 * value_11 * value_11 + 2 * (value_2 - 246) * (value_2 - 246) + 4 * value_14;
    value_18 = 3;
    if (value_17 >= value_5)
        value_18 = value_13;
    else
        value_5 = value_17;
    value_19 = vector_12.m128i_i32[1];
    if (vector_12.m128i_i32[3] >= value_5)
        value_15 = value_5;
    if (vector_12.m128i_i32[2] >= value_15)
        value_16 = value_15;
    if (vector_12.m128i_i32[1] >= value_16)
        value_19 = value_16;
    vector_13.m128i_i32[0] = value_19;
    vector_13.m128i_i32[1] = value_16;
    value_20 = 4;
    vector_13.m128i_i32[2] = value_15;
    vector_13.m128i_i32[3] = value_5;
    value_21 = 5;
    value_22 = mm_movemask_ps((Vec128)v_pcmpeqd(vector_12, v_pmaxud(vector_12, vector_13))) ^ 0xF;
    if ((value_22 & 8) == 0)
        value_20 = value_18;
    if ((value_22 & 4) == 0)
        value_21 = value_20;
    value_23 = 6;
    if ((value_22 & 2) == 0)
        value_23 = value_21;
    value_24 = (value_22 & 1) == 0;
    value_25 = 7;
    if (value_24)
        value_25 = value_23;
    return (char *)&online_client_data_b4bd20 + 12 * value_25 + 4;
}

// Sets the status text and queues a notification for the menu.
int64 show_online_notice_ce190(const char *text) {
    char value_1, value_7, value_10;
    int64 result, value_2, value_3, value_8, value_13;
    int current_notice_queue_read_count_v1003, value_6, value_9;
    uint32 value_4, value_11, value_12;
    uint8 value_5;
    uint64 value_14;
    char *text_2;
    char *text_1;
    char *text_3;
    char *text_4;

    text_2 = text;
    snprintf(online_status_text_v1003, 0x60u, "%s", text);
    online_status_revision_v1003 = 0;
    log_printf_7eef0("vi2gether: %s", text);
    value_1 = 1;
    result = (uint8)(online_menu_revision_v1003 + 1);
    if (online_menu_revision_v1003 != -1)
        value_1 = online_menu_revision_v1003 + 1;
    online_menu_revision_v1003 = value_1;
    online_status_revision_v1003 = value_1;
    if (!voice_talk_record_v1003 || !notice_setting_value_v1003) {
        current_notice_queue_read_count_v1003 = notice_queue_read_count_v1003;
        if ((uint32)(notice_queue_read_count_v1003 - notice_queue_write_count_v1003) >= 6)
            ++notice_queue_write_count_v1003;
        value_2 = notice_queue_read_count_v1003 % 6u;
        online_notice_queue_v1003[value_2 + 1536] = 0;
        notice_queue_read_count_v1003 = current_notice_queue_read_count_v1003 + 1;
        value_3 = (uint32)((uint32)value_2 << 8);
        strcpy(&online_notice_queue_v1003[value_3], "VI2GETHER: ");
        value_4 = -2128831035;
        if (text) {
            value_5 = *text;
            if (*text) {
                text_1 = text + 1;
                do {
                    value_4 = 16777619 * (value_4 ^ value_5);
                    value_5 = *text_1++;
                } while (value_5);
            }
        }
        text_3 = &online_notice_queue_v1003[value_3];
        if (notice_display_mode_v1003 == 1) {
            value_6 = ((int *)&notice_record_v1003)[0];
            if ((uint32)(((int *)&notice_record_v1003)[0] - 0x20000) >= 0xFFFE0001) {
                value_11 = 0;
                do {
                    value_12 = (value_6 + value_11) >> 1;
                    value_13 = 2 * value_12;
                    if (((int *)&notice_record_v1003)[value_13 + 2] < value_4) {
                        value_12 = value_6;
                        value_11 = ((value_6 + value_11) >> 1) + 1;
                    } else if (((int *)&notice_record_v1003)[value_13 + 2] <= value_4) {
                        value_14 = (uint32)((int *)&notice_record_v1003)[value_13 + 3];
                        if (value_14 <= 0xFFFFE && *((uint8 *)notice_record_v1003 + value_14))
                            text_2 = (char *)notice_record_v1003 + value_14;
                        break;
                    }
                    value_6 = value_12;
                } while (value_11 < value_12);
            }
        }
        value_7 = *text_2;
        text_4 = (char *)(text_3 + 11);
        if (*text_2) {
            value_8 = 11;
            value_9 = 0;
            do {
                if (value_9 != 0 || value_7 != 37 || text_2[1] != 115) {
                    ++value_8;
                    *text_4 = value_7;
                } else {
                    ++text_2;
                    value_9 = 1;
                }
                value_7 = text_2[1];
                text_4 = (char *)&text_3[value_8];
                if (!value_7)
                    break;
                ++text_2;
            } while (value_8 < 111);
            if ((uint64)value_8 >= 0x6F) {
                while (text_4 > text_3) {
                    value_10 = *--text_4;
                    if (value_10 >= -64) {
                        if ((uint8)value_10 < 0xC0u)
                            ++text_4;
                        break;
                    }
                }
            }
        }
        *text_4 = 0;
        return log_printf_7eef0("vi2gether: notify '%s'", text_3);
    }
    return result;
}

extern Vec256 ymmword_4497820;

// Leaves the session, closes the connection and publishes the final status.
int64 shutdown_online_client_ce3d0(int64 text) {
    int64 result;
    uint64 tp[3];

    clock_gettime(4, tp);
    result = 1000LL * tp[0];
    rejoin_deadline_at_v1003 = 0;
    BYTE2(ymmword_4497820.m256_f32[1]) &= ~0x20u;
    if (online_server_socket_v1003 >= 0) {
        if ((uint32)online_session_status_v1003)
            leave_online_session_c1010((char *)text, 0, result + tp[1] / 0xF4240uLL);
        close_online_connection_c7dd0();
        finish_session_rejoin_c2420(-((uint8)(session_phase_v1003 - 7) < 0xFEu), 3);
        build_online_status_block_c1350();
        return publish_online_status_c1700();
    }
    return result;
}

extern Vec256 ymmword_4497ADC;
extern Vec256 ymmword_4497AA4;

// Resolves the server, opens the socket and prepares the key exchange.
int64 open_online_connection_ce470(int64 arg_1) {
    int value_1, sys_getaddrinfo_2, value_7, value_8, value_9, sys_getaddrinfo_3, optval;
    int64 result, value_3, i;
    bool x25519_scalar_multiply_2, value_6;
    char value_2, value_4, value_5, value_10, value_11, value_12, value_13, value_14, value_15, value_16, value_17, value_18, value_19,
        value_20;
    char value_21, value_22, value_23, value_24, value_25;
    Vec256 vector_1, vector_2, vector_3;
    int128 oldlenp;
    int *pointer_1;
    int *pointer_2;
    char oldval[8];

    if (online_server_socket_v1003 < 0) {
        *(uint64 *)vector_1.m256_f32 = 0;
        memset(&vector_2, 0, sizeof(vector_2));
        *(uint128 *)vector_3.m256_f32 = 0u;
        *(uint64 *)&vector_2.m256_f32[1] = 0x200000002LL;
        snprintf(oldval, 8u, "%d", 30227);
        value_6 = rejoin_deadline_at_v1003 != 0 && tunnel_server_port_v1003 != 0;
        sys_getaddrinfo_2 = 1;
        if (!value_6 && has_server_value_changed_v1003 == 0)
            sys_getaddrinfo_2 = sys_getaddrinfo("wanda227.mikrus.xyz", oldval, &vector_2, &vector_1);
        if (!value_6) {
            if (*(uint64 *)vector_1.m256_f32 != 0 && sys_getaddrinfo_2 == 0) {
                tunnel_server_address_v1003 = *(uint128 *)*(uint64 *)(*(uint64 *)vector_1.m256_f32 + 32LL);
                sys_freeaddrinfo(*(uint64 **)vector_1.m256_f32);
                connect_expected_server_value_v1003 = connect_reply_server_value_v1003;
                if (__inet_pton(2, "157.180.59.31", &optval) == 1 && optval != connect_reply_server_value_v1003)
                    log_printf_7eef0("vi2gether: DNS gave another address than the pinned one: that one is tried if it stays silent");
            } else {
                sys_getaddrinfo_3 = sys_getaddrinfo_2;
                tunnel_server_address_v1003 = 0u;
                online_client_byte_4f8b341 = 2;
                tunnel_server_port_v1003 = 4982;
                if (__inet_pton(2, "157.180.59.31", &connect_reply_server_value_v1003) != 1)
                    return 12;
                connect_expected_server_value_v1003 = connect_reply_server_value_v1003;
                if (!has_server_value_changed_v1003 && !online_client_int_51ded30++)
                    log_printf_7eef0("vi2gether: DNS failed (%d), using the pinned address", sys_getaddrinfo_3);
            }
        }
        value_7 = socket(2, 2, 0);
        online_server_socket_v1003 = value_7;
        if (value_7 >= 0) {
            optval = 0x40000;
            setsockopt(value_7, 0xFFFF, 4098, &optval, 4u);
            oldlenp = 0u;
            BYTE1(oldlenp) = 2;
            if (bind(online_server_socket_v1003, &oldlenp, 0x10u) ||
                (value_8 = online_server_socket_v1003, value_9 = fcntl(online_server_socket_v1003, 3, 0),
                 fcntl(value_8, 4, value_9 | 4u))) {
                pointer_1 = __error();
                log_printf_7eef0("vi2gether: bind / setup failed (errno %d)", *pointer_1);
                close_online_connection_c7dd0();
                return 12;
            }
            goto LABEL_2;
        }
        pointer_2 = __error();
        log_printf_7eef0("vi2gether: socket failed (errno %d)", *pointer_2);
        return 12;
    }
LABEL_2:
    *(uint64 *)&oldlenp = 32;
    *(uint64 *)vector_2.m256_f32 = 0x2500000001LL;
    value_1 = sysctl(&vector_2, 2u, &online_session_private_key_v1003, &oldlenp, 0, 0);
    result = 13;
    if (!value_1 && (uint64)oldlenp == 32) {
        *(uint64 *)vector_2.m256_f32 = 0x2500000001LL;
        *(uint64 *)&oldlenp = 4;
        if (sysctl(&vector_2, 2u, oldval, &oldlenp, 0, 0) || (uint64)oldlenp != 4) {
            return 13;
        } else {
            x25519_scalar_multiply_9d0b0(&vector_1, &online_session_private_key_v1003, &data_b487a0);
            x25519_scalar_multiply_2 =
                (uint32)x25519_scalar_multiply_9d0b0(&oldlenp, &online_session_private_key_v1003, &online_account_key_v1003) == 0;
            result = 13;
            if (x25519_scalar_multiply_2) {
                value_2 = 49;
                value_3 = 3;
                for (i = 0; i != 32; ++i) {
                    value_4 = value_3;
                    value_3 += 7;
                    value_5 = online_client_data_aea2a0[value_4 & 0x1F] ^ value_2 ^ online_client_data_aeb820[i];
                    value_2 += 93;
                    *((uint8 *)&oldlenp + i) ^= value_5;
                }
                chacha20_block_9ecc0(&vector_2, &oldlenp, 0, "LO1-srv-chan");
                online_send_key_v1003 = vector_2;
                online_receive_key_v1003 = vector_3;
                memset(&vector_2, 0, sizeof(vector_2));
                memset(&vector_3, 0, sizeof(vector_3));
                oldlenp = 0u;
                value_10 = 0;
                value_11 = 0;
                value_12 = 0;
                value_13 = 0;
                value_14 = 0;
                value_15 = 0;
                value_16 = 0;
                value_17 = 0;
                value_18 = 0;
                value_19 = 0;
                value_20 = 0;
                value_21 = 0;
                value_22 = 0;
                value_23 = 0;
                value_24 = 0;
                value_25 = 0;
                online_connect_packet_v1003 = AS(Vec256, 0u);
                *(uint128 *)ymmword_4497ADC.m256_f32 = 0u;
                *(uint128 *)&ymmword_4497ADC.m256_f32[4] = 0u;
                *(uint128 *)&ymmword_4497AA4.m256_f32[6] = 0u;
                *(int128 *)((char *)&online_connect_packet_tail_v1003 + 8) = 0u;
                online_connect_packet_v1003 = AS(Vec256, 769);
                online_client_data_4497a9e = 1;
                online_client_data_4497aa0 = *(uint32 *)oldval;
                online_client_data_4497aa4 = vector_1;
                is_online_connected_v1003 = 1;
                online_receive_window_v1003 = 0u;
                online_missed_reply_count_v1003 = 0;
                BYTE1(online_server_index_v1003) = 0;
                online_socket_error_count_v1003 = 0;
                online_session_id_v1003 = 0;
                x25519_scalar_multiply_2 = (uint32)send_connect_request_ceaa0(arg_1) == 0;
                result = 12;
                if (!x25519_scalar_multiply_2)
                    return 0;
            }
        }
    }
    return result;
}

extern Vec256 ymmword_4497EB0;
extern Vec256 ymmword_4497E90;

// Reads where the menu's realtime shared box is and sets up its rings.
int64 locate_realtime_box_cedc0(int64 arg_1) {
    int64 result, value_5;
    int is_direct_memory_access_enabled_v1003_2, is_direct_memory_access_enabled_v1003_3, value_1, value_3;
    bool menu_memory;
    float amount_1, amount_2, amount_3, amount_4, amount_5, amount_6;
    int16 value_2;
    uint32 value_4;
    int128 wide_1;
    void *pointer_1;
    void *pointer_2;
    uint8 buffer_1[64];
    float buffer_2[16];
    uint32 buffer_3[16];

    value_5 = 0;
    if (!arg_1)
        return *(uint64 *)ymmword_4497E90.m256_f32 != 0;
    pointer_1 = (void *)(arg_1 + 480);
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0(pointer_1, (uint32)&value_5, 8, 0))
            return *(uint64 *)ymmword_4497E90.m256_f32 != 0;
    } else if ((uint32)read_game_memory_81670((void *)game_process_pid_v1003, (uint32)pointer_1, &value_5, 8)) {
        return *(uint64 *)ymmword_4497E90.m256_f32 != 0;
    }
    pointer_2 = (void *)value_5;
    result = 1;
    if (value_5 != *(uint64 *)ymmword_4497E90.m256_f32 || value_5 == 0) {
        if (*(uint64 *)ymmword_4497E90.m256_f32) {
            log_printf_7eef0("rv: box 0x%lx gone", *(uint64 *)ymmword_4497E90.m256_f32);
            pointer_2 = (void *)value_5;
        }
        *(uint64 *)ymmword_4497E90.m256_f32 = 0;
        result = 0;
        if (((uint64)pointer_2 - 0x10000) >> 16 < 0x7FFFFFFF && ((uint8)pointer_2 & 7) == 0) {
            is_direct_memory_access_enabled_v1003_2 =
                is_direct_memory_access_enabled_v1003
                    ? copy_game_memory_direct_944a0(pointer_2, (uint32)&value_1, 256, 0)
                    : read_game_memory_81670((void *)game_process_pid_v1003, (uint32)pointer_2, &value_1, 256);
            menu_memory = is_direct_memory_access_enabled_v1003_2 == 0;
            result = 0;
            if (menu_memory && value_1 == 826431058 && value_2 == 4 && value_3 == 418752) {
                is_direct_memory_access_enabled_v1003_3 =
                    is_direct_memory_access_enabled_v1003
                        ? copy_game_memory_direct_944a0((void *)(value_5 + 83712), (uint32)buffer_3, 128, 0)
                        : read_game_memory_81670((void *)game_process_pid_v1003, (int)value_5 + 83712, buffer_3, 128);
                menu_memory = is_direct_memory_access_enabled_v1003_3 == 0;
                result = 0;
                if (menu_memory) {
                    if ((uint32)read_menu_memory_908c0(value_5 + 132992, buffer_1, 0x80u) ||
                        (uint32)read_menu_memory_908c0(value_5 + 42496, buffer_2, 0x80u) ||
                        (uint32)read_menu_memory_908c0(value_5 + 256, &wide_1, 4u) ||
                        (uint32)read_menu_memory_908c0(value_5 + 768, (int64)&wide_1 + 4, 4u) ||
                        (uint32)read_menu_memory_908c0(value_5 + 4096, (int64)&wide_1 + 8, 4u)) {
                        return 0;
                    } else {
                        menu_memory = (uint32)read_menu_memory_908c0(value_5 + 9728, (int64)&wide_1 + 12, 4u) == 0;
                        result = 0;
                        if (menu_memory) {
                            realtime_box_sequence_v1003 = 0;
                            *(uint128 *)ymmword_4497E90.m256_f32 = 0u;
                            *(uint128 *)&ymmword_4497E90.m256_f32[4] = 0u;
                            *(uint128 *)ymmword_4497EB0.m256_f32 = 0u;
                            *(uint128 *)&ymmword_4497EB0.m256_f32[4] = 0u;
                            ymmword_4497E90.m256_f32[4] = amount_6;
                            if (buffer_3[0] > 0xBFFFu || (buffer_3[0] & 7) != 0) {
                                amount_1 = 0.0;
                                if (LOW32(amount_6) <= 0xBFFF && (LOW8(amount_6) & 7) == 0)
                                    amount_1 = amount_6;
                            } else {
                                amount_1 = *(float *)buffer_3;
                            }
                            ymmword_4497E90.m256_f32[2] = amount_1;
                            amount_2 = NAN;
                            if (LOW32(amount_1) != buffer_3[0])
                                amount_1 = NAN;
                            ymmword_4497E90.m256_f32[3] = amount_1;
                            amount_3 = 0.0;
                            if (value_4 <= 0x7FFF && (value_4 & 7) == 0)
                                amount_3 = *(float *)&value_4;
                            ymmword_4497E90.m256_f32[6] = amount_3;
                            ymmword_4497E90.m256_f32[7] = amount_3;
                            if (LOW32(amount_3) == value_4)
                                amount_2 = amount_3;
                            ymmword_4497EB0.m256_f32[0] = amount_2;
                            ymmword_4497EB0.m256_f32[1] = buffer_2[0];
                            if ((uint32)(LOW32(buffer_2[0]) - LOW32(amount_5)) < 0x201)
                                amount_4 = amount_5;
                            else
                                amount_4 = buffer_2[0];
                            ymmword_4497EB0.m256_f32[2] = amount_4;
                            *(uint128 *)&ymmword_4497EB0.m256_f32[3] = wide_1;
                            *(uint64 *)ymmword_4497E90.m256_f32 = value_5;
                            log_printf_7eef0("rv: box at 0x%lx", value_5);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return result;
}

extern Vec256 ymmword_4F88FE0;
extern _UNKNOWN loc_FF;
extern Vec256 ymmword_4497EB0;

// Writes changed realtime room settings into the menu's box.
int64 publish_realtime_room_info_cf140(int64 arg_1) {
    char current_realtime_player_count_v1003;
    uint64 value_1, value_2, value_3;
    float amount_1;
    int64 current_realtime_traffic_totals_v1003, value_4, result;
    Vec256 s1, vector_1, vector_2, vector_3, vector_4, vector_5, vector_6, vector_7;

    *(uint128 *)s1.m256_f32 = 0u;
    memset(&vector_7, 0, sizeof(vector_7));
    memset(&vector_6, 0, sizeof(vector_6));
    memset(&vector_5, 0, sizeof(vector_5));
    memset(&vector_4, 0, sizeof(vector_4));
    memset(&vector_3, 0, sizeof(vector_3));
    memset(&vector_2, 0, sizeof(vector_2));
    memset(&vector_1, 0, sizeof(vector_1));
    LOW8(s1.m256_f32[2]) = BYTE4(clock_sample_table_v1003);
    BYTE1(s1.m256_f32[2]) = HIGH8(realtime_session_state_v1003);
    BYTE2(s1.m256_f32[2]) = realtime_session_state_v1003;
    HIGH8(s1.m256_f32[2]) = BYTE1(realtime_room_flags_v1003);
    current_realtime_player_count_v1003 = realtime_player_count_v1003;
    if (realtime_player_count_v1003)
        current_realtime_player_count_v1003 = realtime_local_slot_v1003;
    LOW8(s1.m256_f32[3]) = current_realtime_player_count_v1003;
    value_1 = v_permilps((Vec128)menu_event_totals_v1003, 232).m128i_u64[0];
    value_2 = v_permilps((Vec128)realtime_event_totals_v1003, 232).m128i_u64[0];
    value_3 = v_permilps(*(Vec128 *)((char *)&online_client_block_4f88940 + 8), 232).m128i_u64[0];
    amount_1 = ymmword_4F88FE0.m256_f32[1];
    BYTE1(s1.m256_f32[3]) = realtime_room_flags_v1003;
    BYTE2(s1.m256_f32[3]) = has_realtime_warning_v1003 != 0;
    BYTE2(s1.m256_f32[4]) = online_client_byte_4ef6261;
    current_realtime_traffic_totals_v1003 = 0;
    HIGH8(s1.m256_f32[4]) = is_realtime_room_owner_v1003;
    LOW8(vector_2.m256_f32[6]) = is_realtime_room_locked_v1003;
    value_4 = online_client_long_4f7a378;
    HIGH8(s1.m256_f32[3]) = BYTE2(realtime_room_flags_v1003);
    LOW16(s1.m256_f32[4]) = realtime_session_seconds_v1003;
    LOW32(s1.m256_f32[5]) = realtime_notification_count_v1003;
    if (is_realtime_room_active_v1003)
        current_realtime_traffic_totals_v1003 = realtime_traffic_totals_v1003;
    else
        value_4 = 0;
    *(uint64 *)&s1.m256_f32[6] = value_4;
    *(uint64 *)vector_1.m256_f32 = current_realtime_traffic_totals_v1003;
    *(uint64 *)&vector_1.m256_f32[2] = online_client_long_4f8b318;
    LOW32(vector_2.m256_f32[5]) = int_4ef6c44;
    vector_1.m256_f32[4] = ymmword_4497EB0.m256_f32[7];
    *(uint64 *)&vector_1.m256_f32[5] = value_1;
    LOW32(vector_1.m256_f32[7]) = realtime_box_sequence_v1003;
    *(uint64 *)vector_2.m256_f32 = value_2;
    vector_2.m256_f32[2] = *(float *)realtime_stats_v1003;
    *(uint64 *)&vector_2.m256_f32[3] = value_3;
    if (memcmp(&s1.m256_f32[2], &ymmword_4F88FE0.m256_f32[2], 0xF8u) ||
        (result = arg_1 - room_info_published_at_v1003, (uint64)(arg_1 - room_info_published_at_v1003) >= 0xF4240)) {
        LOW32(s1.m256_f32[1]) = LOW32(amount_1) + 1;
        result = write_menu_versioned_block_d0110((char *)&loc_FF + 1, (int64)&ymmword_4497EB0.m256_f32[3], (int)&s1, 256);
        if (!(uint32)result) {
            online_client_block_4f890c0 = vector_7;
            online_client_block_4f890a0 = vector_6;
            online_client_block_4f89080 = vector_5;
            online_client_block_4f89060 = vector_4;
            online_client_block_4f89040 = vector_3;
            online_client_block_4f89020 = vector_2;
            online_client_block_4f89000 = vector_1;
            published_room_info_v1003 = s1;
            room_info_published_at_v1003 = arg_1;
        }
    }
    return result;
}

extern Vec256 ymmword_4497EB0;

// Writes the changed list of nearby players into the menu's box.
int publish_realtime_players_cf3e0(void) {
    int64 value_1, value_3, value_5, i, value_8, value_14, value_16;
    uint8 value_2;
    int16 value_4, value_6, value_9;
    int128 wide_1;
    int value_7, value_15, result;
    bool value_10;
    char value_11, value_12, value_13;
    Vec128 vector_1;
    int64 *pointer_1;
    uint32 *pointer_2;
    uint32 *pointer_3;
    uint32 s[772];
    int64 *pointer_4;

    value_1 = 0;
    memset(s, 0, sizeof(s));
    value_2 = 0;
    do {
        if ((uint8)(LOW32(clock_sample_table_v1003[value_1 + 46497]) - 1) < (uint8)(value_2 - 1))
            value_2 = clock_sample_table_v1003[value_1 + 46497];
        value_1 += 5;
    } while (value_1 != 320);
    value_3 = 0;
    value_16 = 0;
    do {
        value_6 = LOW8(clock_sample_table_v1003[5 * value_3 + 46497]);
        if (LOW8(clock_sample_table_v1003[5 * value_3 + 46497])) {
            pointer_4 = &clock_sample_table_v1003[5 * value_3 + 46497];
            pthread_mutex_lock(&online_state_lock_v1003);
            value_7 = 0xFFFFFF;
            for (i = 104; i != 526440; i += 16448) {
                if (*(uint16 *)((char *)&online_state_lock_v1003 + i - 8) == value_6)
                    value_7 = *(uint32 *)((char *)&online_state_lock_v1003 + i);
            }
            value_8 = 12 * (uint32)(uint8)value_16;
            pthread_mutex_unlock(&online_state_lock_v1003);
            pointer_1 = pointer_4;
            value_9 = *(uint8 *)pointer_4;
            value_10 = (uint8)value_9 == (uint8)realtime_session_state_v1003;
            LOW8(s[value_8 + 4]) = value_9;
            value_11 = (2 * value_10) | (4 * ((uint8)value_9 == value_2));
            value_12 = 8 * ((uint8)value_9 == (uint8)realtime_local_slot_v1003);
            if (!realtime_player_count_v1003)
                value_12 = 0;
            value_10 = *((uint8 *)pointer_1 + 3) == 0;
            BYTE1(s[value_8 + 4]) = value_11 | value_12 | 1;
            if (value_10)
                value_13 = 0;
            else
                value_13 = *((uint8 *)pointer_1 + 1);
            pointer_2 = &s[value_8 + 4];
            vector_1 = (Vec128)(uint64)pointer_1[1];
            *((uint8 *)pointer_2 + 2) = value_13;
            pointer_3 = &s[value_8 + 4];
            *((uint8 *)pointer_2 + 3) = *((uint8 *)pointer_1 + 2);
            *((uint8 *)pointer_2 + 4) = *((uint8 *)pointer_1 + 4);
            *((uint64 *)pointer_2 + 1) = v_shufps(vector_1, vector_1, 225).m128_u64[0];
            *((uint8 *)pointer_2 + 5) = BYTE2(value_7);
            *((uint8 *)pointer_2 + 6) = BYTE1(value_7);
            *((uint8 *)pointer_2 + 7) = value_7;
            value_4 = -1;
            if ((uint8)value_9 != 0 && session_member_count_v1003 > 0) {
                value_14 = 0;
                while (*(uint16 *)((char *)&session_member_slots_v1003 + value_14) != value_9) {
                    value_14 += 32;
                    if (32LL * (uint32)session_member_count_v1003 == value_14)
                        goto LABEL_7;
                }
                value_4 = *(uint16 *)((char *)&session_member_slots_v1003 + value_14 + 2);
            }
        LABEL_7:
            wide_1 = *((uint128 *)pointer_1 + 1);
            value_5 = value_16;
            *((uint16 *)pointer_3 + 8) = value_4;
            LOW8(value_5) = value_5 + 1;
            AT(uint64, pointer_3, 9) = pointer_1[4];
            value_16 = value_5;
            AT(uint128, pointer_3, 5) = wide_1;
            *((uint8 *)pointer_3 + 43) = 0;
        }
        ++value_3;
    } while (value_3 != 64);
    value_15 = online_client_int_4f890f0;
    LOW8(s[1]) = value_16;
    s[2] = online_client_int_4f890f0;
    result = memcmp(&s[1], &online_client_data_4f890ec, 0xC0Cu);
    if (result) {
        s[2] = value_15 + 1;
        result = write_menu_versioned_block_d0110((char *)0x2FELL + 2, (int64)&ymmword_4497EB0.m256_f32[4], (int)s, 3088);
        if (!result)
            return (uint32)memcpy(&online_client_data_4f890e8, s, 0xC10u);
    }
    return result;
}

extern Vec256 ymmword_4497EB0;
extern Vec256 ymmword_4497E90;

// Copies queued event records into the menu's ring in the game.
char flush_events_to_menu_cf680(void) {
    uint32 value_1, game_memory_81670, value_8, value_11, value_13, value_15, value_16;
    int64 value_2, value_4, value_6, value_10, value_18;
    int value_3, value_9, value_12, value_14, game_memory_direct, value_19, value_20;
    uint64 value_5, current_outgoing_event_header_v1003, value_7, current_outgoing_event_header_v1003_2;
    float amount_1, amount_2;
    int16 current_outgoing_event_header_v1003_3, current_outgoing_event_header_v1003_4;
    char current_outgoing_event_type_v1003, value_17;
    char *realtime_event_ring_data_v1003_2;
    void *pointer_1;
    void *pointer_2;
    void *pointer_3;
    void *pointer_4;
    char dest[808];
    uint16 buffer_1[2];

    value_1 = HIGH32(realtime_event_ring_positions_v1003);
    value_2 = *(uint64 *)ymmword_4497E90.m256_f32;
    LOW8(game_memory_81670) = HIGH32(realtime_event_ring_positions_v1003) != (uint32)realtime_event_ring_positions_v1003;
    if (HIGH32(realtime_event_ring_positions_v1003) != (uint32)realtime_event_ring_positions_v1003 &&
        *(uint64 *)ymmword_4497E90.m256_f32 != 0) {
        do {
            value_3 = ((int *)&realtime_event_ring_head_v1003)[0];
            value_18 = value_2;
            realtime_event_ring_data_v1003_2 = (char *)realtime_event_ring_data_v1003;
            value_20 = ((int *)&realtime_event_ring_head_v1003)[0] - 1;
            value_4 = value_1 & (((int *)&realtime_event_ring_head_v1003)[0] - 1);
            value_5 = (uint32)(((int *)&realtime_event_ring_head_v1003)[0] - value_4);
            if ((uint32)value_5 >= 8)
                value_5 = 8;
            memcpy(&outgoing_event_header_v1003, (char *)realtime_event_ring_data_v1003 + value_4, value_5);
            memcpy((char *)&outgoing_event_header_v1003 + value_5, realtime_event_ring_data_v1003_2, (uint32)(8 - value_5));
            value_6 = value_20 & (value_1 + 8);
            current_outgoing_event_header_v1003 = (uint16)outgoing_event_header_v1003;
            value_7 = (uint32)(value_3 - value_6);
            current_outgoing_event_header_v1003_4 = outgoing_event_header_v1003;
            value_8 = (uint16)outgoing_event_header_v1003 - 8;
            if ((uint32)value_7 >= value_8)
                value_7 = value_8;
            memcpy(&online_client_data_51ed258, &realtime_event_ring_data_v1003_2[value_6], value_7);
            memcpy((char *)&outgoing_event_header_v1003 + value_7 + 8, realtime_event_ring_data_v1003_2, value_8 - (uint32)value_7);
            LOW8(game_memory_81670) = outgoing_event_type_v1003;
            value_9 = current_outgoing_event_header_v1003 + 7;
            if (!outgoing_event_type_v1003)
                goto LABEL_50;
            if (value_8 > 0x328)
                goto LABEL_48;
            current_outgoing_event_header_v1003_2 = current_outgoing_event_header_v1003;
            current_outgoing_event_header_v1003_3 = current_outgoing_event_header_v1003_4;
            current_outgoing_event_type_v1003 = outgoing_event_type_v1003;
            value_17 = online_client_byte_51ed253;
            amount_2 = ymmword_4497E90.m256_f32[5];
            memcpy(dest, &online_client_data_51ed258, value_8);
            if (!(uint32)is_menu_record_size_valid_d02e0((uint16 *)&current_outgoing_event_header_v1003_3, 1))
                goto LABEL_48;
            amount_1 = ymmword_4497E90.m256_f32[2];
            value_10 = value_18;
            value_11 = value_9 & 0x7F8;
            if (LOW32(ymmword_4497E90.m256_f32[2]) < 0xC000 && LOW32(ymmword_4497E90.m256_f32[4]) < 0xC000 &&
                ((LOW8(ymmword_4497E90.m256_f32[2]) | LOW8(ymmword_4497E90.m256_f32[4])) & 7) == 0) {
                value_14 = LOW32(ymmword_4497E90.m256_f32[4]) - LOW32(ymmword_4497E90.m256_f32[2]) + 49152;
                if (LOW32(ymmword_4497E90.m256_f32[4]) > LOW32(ymmword_4497E90.m256_f32[2]))
                    value_14 = LOW32(ymmword_4497E90.m256_f32[4]) - LOW32(ymmword_4497E90.m256_f32[2]);
                value_15 = value_14 - 8;
                if (49152 - LOW32(ymmword_4497E90.m256_f32[2]) >= value_11) {
                    if (value_11 <= value_15) {
                        value_20 = value_9 & 0x7F8;
                        goto LABEL_41;
                    }
                } else if (value_11 + 49152 - LOW32(ymmword_4497E90.m256_f32[2]) <= value_15) {
                    goto LABEL_27;
                }
            }
            pointer_1 = (void *)(value_18 + 83776);
            if (is_direct_memory_access_enabled_v1003) {
                game_memory_81670 = copy_game_memory_direct_944a0(pointer_1, (uint32)&ymmword_4497E90.m256_f32[4], 4, 0);
                if (game_memory_81670)
                    goto LABEL_48;
            } else {
                game_memory_81670 =
                    read_game_memory_81670((void *)game_process_pid_v1003, (uint32)pointer_1, (int64)&ymmword_4497E90.m256_f32[4], 4);
                if (game_memory_81670)
                    goto LABEL_48;
            }
            amount_1 = ymmword_4497E90.m256_f32[2];
            if (LOW32(ymmword_4497E90.m256_f32[2]) > 0xBFFF ||
                (LOW8(game_memory_81670) = LOW8(ymmword_4497E90.m256_f32[4]), LOW32(ymmword_4497E90.m256_f32[4]) > 0xBFFF) ||
                ((LOW8(ymmword_4497E90.m256_f32[2]) | LOW8(ymmword_4497E90.m256_f32[4])) & 7) != 0) {
            LABEL_56:
                ++LOW32(ymmword_4497EB0.m256_f32[7]);
                value_2 = *(uint64 *)ymmword_4497E90.m256_f32;
                break;
            }
            value_12 = LOW32(ymmword_4497E90.m256_f32[4]) - LOW32(ymmword_4497E90.m256_f32[2]) + 49152;
            if (LOW32(ymmword_4497E90.m256_f32[4]) > LOW32(ymmword_4497E90.m256_f32[2]))
                value_12 = LOW32(ymmword_4497E90.m256_f32[4]) - LOW32(ymmword_4497E90.m256_f32[2]);
            value_13 = value_12 - 8;
            game_memory_81670 = 49152 - LOW32(ymmword_4497E90.m256_f32[2]);
            if (49152 - LOW32(ymmword_4497E90.m256_f32[2]) >= value_11) {
                if (value_11 > value_13)
                    goto LABEL_56;
                value_10 = *(uint64 *)ymmword_4497E90.m256_f32;
                value_20 = value_9 & 0x7F8;
                goto LABEL_41;
            }
            game_memory_81670 += value_11;
            if (game_memory_81670 > value_13)
                goto LABEL_56;
            value_10 = *(uint64 *)ymmword_4497E90.m256_f32;
        LABEL_27:
            if (amount_1 != 0.0) {
                pointer_2 = (void *)(value_10 + LOW32(amount_1) + 83840);
                buffer_1[0] = -16384 - LOW16(amount_1);
                buffer_1[1] = 0;
                value_19 = 0;
                if (!(uint32)is_realtime_box_write_allowed_a1450(pointer_2, 8u)) {
                    if (!HIGH32(realtime_box_sequence_v1003)++)
                        log_printf_7eef0("rv: write refused 0x%lx +%u", LOW32(amount_1) + 83840LL, 8);
                    goto LABEL_48;
                }
                if (is_direct_memory_access_enabled_v1003) {
                    if ((uint32)copy_game_memory_direct_944a0(pointer_2, (uint32)buffer_1, 8, 1))
                        goto LABEL_48;
                } else if ((uint32)write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)pointer_2, buffer_1, 8)) {
                    goto LABEL_48;
                }
                value_10 = *(uint64 *)ymmword_4497E90.m256_f32;
            }
            value_20 = value_9 & 0x7F8;
            amount_1 = 0.0;
        LABEL_41:
            pointer_3 = (void *)(value_10 + LOW32(amount_1) + 83840);
            if ((uint32)is_realtime_box_write_allowed_a1450(pointer_3, current_outgoing_event_header_v1003_2)) {
                if (is_direct_memory_access_enabled_v1003)
                    game_memory_direct = copy_game_memory_direct_944a0(pointer_3, (uint32)&current_outgoing_event_header_v1003_3,
                                                                       current_outgoing_event_header_v1003_2, 1);
                else
                    game_memory_direct =
                        write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)pointer_3, &current_outgoing_event_header_v1003_3,
                                                (uint32)current_outgoing_event_header_v1003_2);
                if (!game_memory_direct) {
                    value_16 = value_20 + LOW32(amount_1);
                    game_memory_81670 = value_16 - 49152;
                    if (value_16 < 0xC000)
                        game_memory_81670 = value_16;
                    *(uint64 *)&menu_event_totals_v1003 = menu_event_totals_v1003 + 1;
                    LOW32(ymmword_4497E90.m256_f32[2]) = game_memory_81670;
                    LOW8(game_memory_81670) = outgoing_event_type_v1003;
                    ++LOW32(ymmword_4497E90.m256_f32[5]);
                    --((int *)&realtime_event_ring_head_v1003)[(uint8)outgoing_event_type_v1003 + 4];
                    goto LABEL_50;
                }
            } else if (!HIGH32(realtime_box_sequence_v1003)++) {
                log_printf_7eef0("rv: write refused 0x%lx +%u", LOW32(amount_1) + 83840LL, (uint32)current_outgoing_event_header_v1003_2);
            }
        LABEL_48:
            LOW8(game_memory_81670) = outgoing_event_type_v1003;
            if (outgoing_event_type_v1003) {
                --((int *)&realtime_event_ring_head_v1003)[(uint8)outgoing_event_type_v1003 + 4];
                ++realtime_dropped_event_count_v1003;
            }
        LABEL_50:
            value_1 = HIGH32(realtime_event_ring_positions_v1003) + (value_9 & 0xFFFFFFF8);
            value_2 = *(uint64 *)ymmword_4497E90.m256_f32;
            HIGH32(realtime_event_ring_positions_v1003) = value_1;
        } while (value_1 != (uint32)realtime_event_ring_positions_v1003 && *(uint64 *)ymmword_4497E90.m256_f32);
    }
    if (value_2) {
        LOW8(game_memory_81670) = LOW8(ymmword_4497E90.m256_f32[2]);
        if (LOW32(ymmword_4497E90.m256_f32[2]) != LOW32(ymmword_4497E90.m256_f32[3])) {
            pointer_4 = (void *)(value_2 + 83712);
            if ((uint32)is_realtime_box_write_allowed_a1450(pointer_4, 4u)) {
                if (is_direct_memory_access_enabled_v1003) {
                    game_memory_81670 = copy_game_memory_direct_944a0(pointer_4, (uint32)&ymmword_4497E90.m256_f32[2], 4, 1);
                    if (game_memory_81670)
                        return game_memory_81670;
                } else {
                    game_memory_81670 =
                        write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)pointer_4, (int64)&ymmword_4497E90.m256_f32[2], 4);
                    if (game_memory_81670)
                        return game_memory_81670;
                }
                LOW8(game_memory_81670) = LOW8(ymmword_4497E90.m256_f32[2]);
                ymmword_4497E90.m256_f32[3] = ymmword_4497E90.m256_f32[2];
            } else {
                game_memory_81670 = HIGH32(realtime_box_sequence_v1003)++;
                if (!game_memory_81670)
                    LOW8(game_memory_81670) = log_printf_7eef0("rv: write refused 0x%lx +%u", 83712, 4);
            }
        }
    }
    return game_memory_81670;
}

// Takes the menu's outgoing records and handles them by type.
int64 read_menu_event_ring_cfbf0(uint32 arg_1, int arg_2) {
    int menu_event_read_position_v1003_2, value_1, value_2, menu_event_read_position_v1003_3, value_18, value_20;
    int64 result, value_4, current_incoming_event_header_v1003, value_14, value_16, current_incoming_event_header_v1003_2, value_19;
    uint64 value_3, value_6, value_8, value_10, value_15, value_17;
    uint32 value_5, value_7, value_13, value_21, value_22;
    uint16 value_9;
    uint8 value_11, value_12;
    char *current_menu_event_ring_data_v1003;
    char *text_1;
    char *text_2;
    char *current_menu_event_ring_data_v1003_2;
    char *text_3;
    char *text_4;
    char *text_5;
    char *current_menu_event_ring_data_v1003_3;
    uint64 s[102];
    char *text_6;

    menu_event_read_position_v1003_2 = menu_event_read_position_v1003;
    value_18 = arg_2;
    value_21 = arg_1;
    value_19 = HIGH32(menu_event_read_position_v1003);
    if (HIGH32(menu_event_read_position_v1003) == (uint32)menu_event_read_position_v1003)
        return 0;
    value_16 = value_21;
    result = 0;
    while (1) {
        if (!menu_event_ring_header_v1003[value_16 + 4])
            goto LABEL_41;
        menu_event_read_position_v1003_3 = menu_event_read_position_v1003_2;
        value_1 = menu_event_ring_header_v1003[0];
        value_2 = value_19;
        value_22 = result;
        current_menu_event_ring_data_v1003 = (char *)menu_event_ring_data_v1003;
        value_20 = menu_event_ring_header_v1003[0] - 1;
        text_1 = (char *)((uint32)value_19 & (menu_event_ring_header_v1003[0] - 1));
        value_3 = (uint32)(menu_event_ring_header_v1003[0] - (uint32)text_1);
        text_6 = text_1;
        if ((uint32)value_3 >= 8)
            value_3 = 8;
        memcpy(&incoming_event_header_v1003, &text_1[(uint64)menu_event_ring_data_v1003], value_3);
        value_17 = (uint32)(8 - value_3);
        ((void (*)(char *, char *))0x56C4FE8LL)((char *)&incoming_event_header_v1003 + value_3, current_menu_event_ring_data_v1003);
        value_4 = value_20 & (uint32)(value_2 + 8);
        current_incoming_event_header_v1003 = (uint16)incoming_event_header_v1003;
        value_5 = (uint16)incoming_event_header_v1003 - 8;
        value_6 = (uint32)(value_1 - value_4);
        if ((uint32)value_6 >= value_5)
            value_6 = value_5;
        memcpy(&incoming_event_body_v1003, &current_menu_event_ring_data_v1003[value_4], value_6);
        value_7 = value_5 - value_6;
        text_2 = (char *)&incoming_event_header_v1003 + value_6 + 8;
        current_menu_event_ring_data_v1003_2 = current_menu_event_ring_data_v1003;
        memcpy(text_2, current_menu_event_ring_data_v1003, value_7);
        if (online_client_byte_51ed952 == (uint8)value_21)
            break;
        result = value_22;
        menu_event_read_position_v1003_2 = menu_event_read_position_v1003_3;
    LABEL_37:
        value_19 = (((uint32)current_incoming_event_header_v1003 + 7) & 0xFFFFFFF8) + (uint32)value_19;
        if ((uint32)value_19 == menu_event_read_position_v1003_2 || (int)result >= value_18)
            goto LABEL_41;
    }
    memset(s, 0, sizeof(s));
    current_incoming_event_header_v1003_2 = current_incoming_event_header_v1003;
    switch ((char)value_21) {
    case 13:
        LOW8(s[0]) = 13;
        text_3 = (char *)&s[1] + 4;
        LOW16(s[1]) = incoming_event_body_v1003;
        BYTE2(s[1]) = BYTE2(incoming_event_body_v1003);
        value_8 = 8 * (uint32)BYTE2(incoming_event_body_v1003);
        goto LABEL_27;
    case 14:
        LOW8(s[0]) = 14;
        LOW16(s[1]) = incoming_event_body_v1003;
        BYTE2(s[1]) = BYTE2(incoming_event_body_v1003);
        goto LABEL_28;
    case 16:
        LOW8(s[0]) = 16;
        *(uint64 *)((char *)&s[1] + 2) = incoming_event_body_v1003;
        goto LABEL_28;
    case 17:
        LOW8(s[0]) = 17;
        LOW16(s[1]) = incoming_event_body_v1003;
        HIGH32(s[1]) = HIGH32(incoming_event_body_v1003);
        LOW16(s[2]) = WORD1(incoming_event_body_v1003);
        BYTE2(s[2]) = online_client_int_51ed960;
        goto LABEL_28;
    case 19:
        LOW8(s[0]) = 19;
        text_3 = (char *)&s[2];
        WORD1(s[1]) = incoming_event_body_v1003;
        value_11 = BYTE2(incoming_event_body_v1003);
        if (WORD1(incoming_event_body_v1003) >= 0xC9u)
            value_11 = -56;
        BYTE4(s[1]) = value_11;
        value_8 = 4 * (uint32)value_11;
        goto LABEL_27;
    case 20:
        LOW8(s[0]) = 20;
        HIGH32(s[1]) = incoming_event_body_v1003;
        LOW32(s[3]) = online_client_int_51ed964;
        s[2] = *(int64 *)((char *)&incoming_event_body_v1003 + 4);
        BYTE4(s[3]) = online_client_byte_51ed968;
        goto LABEL_28;
    case 22:
        if (!HIGH8(realtime_room_flags_v1003))
            goto LABEL_21;
        LOW8(s[0]) = 22;
        *(uint16 *)((char *)&s[1] + 1) = online_client_int_51ed964;
        *(uint64 *)((char *)&s[1] + 4) = incoming_event_body_v1003;
        HIGH32(s[2]) = online_client_int_51ed960;
        goto LABEL_28;
    case 24:
        if (!is_realtime_room_owner_v1003)
            goto LABEL_21;
        LOW8(s[0]) = 24;
        text_3 = (char *)&s[1] + 6;
        *(uint16 *)((char *)&s[1] + 1) = incoming_event_body_v1003;
        value_9 = WORD1(incoming_event_body_v1003);
        if (WORD1(incoming_event_body_v1003) >= 0x1E0u)
            value_9 = 480;
        WORD2(s[1]) = value_9;
        value_8 = value_9;
    LABEL_27:
        memcpy(text_3, (char *)&incoming_event_body_v1003 + 4, value_8);
    LABEL_28:
        if (!(uint32)queue_reliable_event_d2b20((uint8 *)s)) {
            current_menu_event_ring_data_v1003_2 = (char *)menu_event_ring_data_v1003;
            text_4 = (char *)((uint32)value_19 & (menu_event_ring_header_v1003[0] - 1));
            value_3 = (uint32)(menu_event_ring_header_v1003[0] - (uint32)text_4);
            if ((uint32)value_3 >= 8)
                value_3 = 8;
            value_10 = (uint32)(8 - value_3);
        LABEL_32:
            text_6 = &text_4[(uint64)current_menu_event_ring_data_v1003_2];
            memcpy(s, &text_4[(uint64)current_menu_event_ring_data_v1003_2], value_3);
            memcpy((char *)s + value_3, current_menu_event_ring_data_v1003_2, value_10);
            value_12 = BYTE2(s[0]);
            if (BYTE2(s[0])) {
                text_5 = text_6;
                BYTE2(s[0]) = 0;
                if (value_12 >= 0x50u)
                    value_12 = 0;
                --menu_event_ring_header_v1003[value_12 + 4];
                memcpy(text_5, s, value_3);
                memcpy(menu_event_ring_data_v1003, (char *)s + value_3, value_10);
            }
            ++*((uint64 *)&menu_event_totals_v1003 + 1);
            menu_event_read_position_v1003_2 = menu_event_read_position_v1003;
            LOW32(current_incoming_event_header_v1003) = current_incoming_event_header_v1003_2;
            result = value_22 + 1;
            goto LABEL_37;
        }
        menu_event_read_position_v1003_2 = menu_event_read_position_v1003;
        result = value_22;
    LABEL_41:
        value_13 = HIGH32(menu_event_read_position_v1003);
        if (HIGH32(menu_event_read_position_v1003) != menu_event_read_position_v1003_2) {
            value_22 = result;
            current_menu_event_ring_data_v1003_3 = (char *)menu_event_ring_data_v1003;
            value_19 = (uint32)menu_event_ring_header_v1003[0];
            value_20 = menu_event_ring_header_v1003[0] - 1;
            do {
                value_14 = value_20 & value_13;
                value_15 = (uint32)(value_19 - value_14);
                if ((uint32)value_15 >= 8)
                    value_15 = 8;
                memcpy(s, &current_menu_event_ring_data_v1003_3[value_14], value_15);
                memcpy((char *)s + value_15, current_menu_event_ring_data_v1003_3, (uint32)(8 - value_15));
                if (BYTE2(s[0]))
                    break;
                value_13 += (LOW16(s[0]) + 7) & 0xFFFFFFF8;
                HIGH32(menu_event_read_position_v1003) = value_13;
            } while (value_13 != menu_event_read_position_v1003_2);
            return value_22;
        }
        return result;
    default:
    LABEL_21:
        text_4 = text_6;
        value_10 = value_17;
        goto LABEL_32;
    }
}

extern Vec256 ymmword_4497E90;

// Writes a block with an odd and even version number around it.
int64 write_menu_versioned_block_d0110(void *pointer_1, int64 arg_1, int arg_2, int64 arg_3) {
    uint32 value_1;
    int value_2, game_memory_direct, value_5, game_memory_direct_2, value_6;
    int64 value_3, text;
    uint64 value_4;
    char *text_1;
    char *text_2;
    char *text_3;
    uint32 buffer_1[11];

    value_1 = -1;
    value_6 = *(uint32 *)arg_1 | 1;
    buffer_1[0] = value_6 + 1;
    if (!*(uint64 *)ymmword_4497E90.m256_f32)
        return value_1;
    text_1 = (char *)pointer_1 + *(uint64 *)ymmword_4497E90.m256_f32;
    value_2 = arg_3;
    value_3 = *(uint64 *)&arg_2;
    if (!(uint32)is_realtime_box_write_allowed_a1450((uint64)pointer_1 + *(uint64 *)ymmword_4497E90.m256_f32, 4u)) {
    LABEL_17:
        if (!HIGH32(realtime_box_sequence_v1003)++)
            log_printf_7eef0("rv: write refused 0x%lx +%u", pointer_1, 4);
        return value_1;
    }
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0(text_1, (uint32)&value_6, 4, 1))
            return value_1;
    } else if ((uint32)write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)text_1, &value_6, 4)) {
        return value_1;
    }
    value_4 = (uint32)(value_2 - 4);
    text_2 = (char *)pointer_1 + *(uint64 *)ymmword_4497E90.m256_f32 + 4;
    if ((uint32)is_realtime_box_write_allowed_a1450(text_2, value_4)) {
        text = value_3 + 4;
        if (is_direct_memory_access_enabled_v1003)
            game_memory_direct = copy_game_memory_direct_944a0(text_2, text, value_4, 1);
        else
            game_memory_direct = write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)text_2, text, (uint32)value_4);
        value_1 = -1;
        if (game_memory_direct)
            return value_1;
        text_3 = (char *)pointer_1 + *(uint64 *)ymmword_4497E90.m256_f32;
        if ((uint32)is_realtime_box_write_allowed_a1450((uint64)pointer_1 + *(uint64 *)ymmword_4497E90.m256_f32, 4u)) {
            if (is_direct_memory_access_enabled_v1003)
                game_memory_direct_2 = copy_game_memory_direct_944a0(text_3, (uint32)buffer_1, 4, 1);
            else
                game_memory_direct_2 = write_game_memory_83b50((void *)game_process_pid_v1003, (uint32)text_3, buffer_1, 4);
            if (!game_memory_direct_2) {
                value_1 = 0;
                *(uint32 *)arg_1 = buffer_1[0];
            }
            return value_1;
        }
        goto LABEL_17;
    }
    value_5 = HIGH32(realtime_box_sequence_v1003);
    value_1 = -1;
    ++HIGH32(realtime_box_sequence_v1003);
    if (!value_5)
        log_printf_7eef0("rv: write refused 0x%lx +%u", (char *)pointer_1 + 4, (uint32)value_4);
    return value_1;
}

// Stores an event in the queue of events that must arrive.
int64 queue_reliable_event_d2b20(uint8 *src) {
    int16 reliable_queue_free_count_v1003_2, current_reliable_next_sequence_v1003;
    int64 value_1, value_3, value_6, value_8, value_9;
    uint32 value_2, value_7;
    int value_4, value_5;
    int128 wide_1;

    reliable_queue_free_count_v1003_2 = reliable_queue_free_count_v1003;
    if (reliable_queue_free_count_v1003) {
        --reliable_queue_free_count_v1003;
        value_1 = *((uint16 *)&clock_sample_table_v1003[1070] + (uint16)(reliable_queue_free_count_v1003_2 - 1) + 2);
        memcpy(&clock_sample_table_v1003[102 * value_1 + 1211], src, 0x330u);
        value_9 = 0;
        wide_1 = 0u;
        encode_realtime_event_cacd0(&wide_1, src);
        *((uint16 *)&clock_sample_table_v1003[1140] + value_1 + 2) = value_9 + 4;
        current_reliable_next_sequence_v1003 = reliable_next_sequence_v1003;
        value_2 = *src;
        LOW32(value_3) = (uint16)reliable_next_sequence_v1003;
        if (value_2 <= 0x18) {
            value_4 = 3409096;
            if (_bittest(&value_4, value_2) || (LOW32(value_3) = (uint16)reliable_next_sequence_v1003, value_2 == 24) &&
                                                   (LOW32(value_3) = (uint16)reliable_next_sequence_v1003, (src[9] & 0x80u) != 0)) {
                if (reliable_next_sequence_v1003) {
                    value_3 = 0;
                    value_5 = 3409096;
                    while (1) {
                        value_6 = 102LL * *((uint16 *)&clock_sample_table_v1003[1000] + value_3 + 2);
                        value_7 = LOW8(clock_sample_table_v1003[value_6 + 1211]);
                        if (value_7 > 0x18 ||
                            !_bittest(&value_5, value_7) && (value_7 != 24 || (clock_sample_table_v1003[value_6 + 1212] & 0x8000) == 0))
                            break;
                        if ((uint16)reliable_next_sequence_v1003 == ++value_3) {
                            LOW32(value_3) = (uint16)reliable_next_sequence_v1003;
                            break;
                        }
                    }
                } else {
                    LOW32(value_3) = 0;
                }
            }
        }
        value_8 = (uint32)value_3;
        memmove((char *)&clock_sample_table_v1003[1000] + 2 * (uint32)value_3 + 6,
                (char *)&clock_sample_table_v1003[1000] + 2 * (uint32)value_3 + 4,
                2 * ((uint16)reliable_next_sequence_v1003 - (int64)(int)value_3));
        *((uint16 *)&clock_sample_table_v1003[1000] + value_8 + 2) = value_1;
        reliable_next_sequence_v1003 = current_reliable_next_sequence_v1003 + 1;
        check_reliable_queue_room_cd5b0();
        return 0;
    } else {
        ++online_client_long_4f4a0e8;
        return 0xFFFFFFFFLL;
    }
}

extern Vec256 ymmword_4497E90;

// Reads a block from the menu's box only if it changed and is complete.
int64 read_menu_versioned_block_d2ca0(void *pointer_1, int arg_1, int64 arg_2) {
    int value_1, game_memory_81670, value_3, value_4;
    int64 result;
    uint32 value_2;
    char *text_1;
    char *text_2;
    uint64 buffer_1[5];

    if (!*(uint64 *)ymmword_4497E90.m256_f32)
        return 0xFFFFFFFFLL;
    buffer_1[0] = *(uint64 *)ymmword_4497E90.m256_f32;
    text_1 = (char *)pointer_1 + *(uint64 *)ymmword_4497E90.m256_f32;
    value_1 = arg_2;
    if (!is_direct_memory_access_enabled_v1003) {
        if (!(uint32)read_game_memory_81670((void *)game_process_pid_v1003, (uint32)text_1, (int64)buffer_1 + 4, 4))
            goto LABEL_7;
        return 0xFFFFFFFFLL;
    }
    if ((uint32)copy_game_memory_direct_944a0(text_1, (uint32)buffer_1 + 4, 4, 0))
        return 0xFFFFFFFFLL;
LABEL_7:
    result = 0;
    if ((buffer_1[0] & 0x100000000LL) != 0)
        return result;
    value_2 = value_1 - 4;
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0((char *)pointer_1 + *(uint64 *)ymmword_4497E90.m256_f32 + 4, arg_1 + 4, value_2, 0))
            return 0xFFFFFFFFLL;
    } else if ((uint32)read_game_memory_81670((void *)game_process_pid_v1003, (int)pointer_1 + LOW32(ymmword_4497E90.m256_f32[0]) + 4,
                                              *(uint64 *)&arg_1 + 4LL, value_2)) {
        return 0xFFFFFFFFLL;
    }
    text_2 = (char *)pointer_1 + *(uint64 *)ymmword_4497E90.m256_f32;
    if (is_direct_memory_access_enabled_v1003)
        game_memory_81670 = copy_game_memory_direct_944a0(text_2, (uint32)buffer_1, 4, 0);
    else
        game_memory_81670 = read_game_memory_81670((void *)game_process_pid_v1003, (uint32)text_2, buffer_1, 4);
    value_3 = game_memory_81670;
    result = 0xFFFFFFFFLL;
    if (!value_3) {
        value_4 = HIGH32(buffer_1[0]);
        **(uint32 **)&arg_1 = HIGH32(buffer_1[0]);
        return value_4 == LOW32(buffer_1[0]);
    }
    return result;
}

// Sets the online status text and logs it.
int64 set_online_error_text_d2dc0(const char *text_1) {
    snprintf(online_status_text_v1003, 0x60u, "%s", text_1);
    online_status_revision_v1003 = 0;
    return log_printf_7eef0("vi2gether: %s", text_1);
}

// Probably: reads a 24 bit value the menu keeps before the online box, defaulting to white.
int64 read_online_menu_color_d2ee0(void) {
    int64 current_online_box_address_v1003, result;
    int is_direct_memory_access_enabled_v1003_2, game_memory_81670, value_2, value_3;
    bool value_1;
    void *pointer_1;
    uint32 buffer_1[3];

    current_online_box_address_v1003 = online_box_address_v1003;
    result = 0xFFFFFF;
    value_3 = 0;
    buffer_1[0] = 0xFFFFFF;
    if (online_box_address_v1003 && online_box_address_v1003 != 64800) {
        is_direct_memory_access_enabled_v1003_2 =
            is_direct_memory_access_enabled_v1003
                ? copy_game_memory_direct_944a0((void *)(online_box_address_v1003 - 3360), (uint32)&value_3, 4, 0)
                : read_game_memory_81670((void *)game_process_pid_v1003, (int)online_box_address_v1003 - 3360, &value_3, 4);
        value_1 = is_direct_memory_access_enabled_v1003_2 == 0;
        result = 0xFFFFFF;
        if (value_1 && value_3 == 1296585812) {
            pointer_1 = (void *)(current_online_box_address_v1003 - 3292);
            if (is_direct_memory_access_enabled_v1003)
                game_memory_81670 = copy_game_memory_direct_944a0(pointer_1, (uint32)buffer_1, 4, 0);
            else
                game_memory_81670 = read_game_memory_81670((void *)game_process_pid_v1003, (uint32)pointer_1, buffer_1, 4);
            value_2 = game_memory_81670;
            result = buffer_1[0] & 0xFFFFFF;
            if (value_2)
                return buffer_1[0];
        }
    }
    return result;
}

extern Vec256 ymmword_4497820;
extern Vec256 ymmword_4497840;

// Opens the server connection when online is on and reports a failure.
void connect_online_if_needed_d2fc0(int64 arg_1) {
    int online_connection, online_connection_2;

    if (is_online_enabled_v1003) {
        if (!is_online_key_missing_v1003 && !is_online_connected_v1003 && LOW32(ymmword_4497820.m256_f32[4]) != 1) {
            online_connection = open_online_connection_ce470(arg_1);
            if (online_connection) {
                online_connection_2 = online_connection;
                log_printf_7eef0("vi2gether: server failed (%s)", online_client_pointer_a39750[online_connection]);
                is_online_connected_v1003 = 0;
                if ((online_session_status_v1003 & 0xFFFFFFFD) == 1) {
                    memset(&session_member_slots_v1003, 0, 0x800u);
                    session_member_count_v1003 = 0;
                    memset(&session_member_table_v1003, 0, 0x810u);
                    has_roster_sequence_v1003 = 0;
                    own_session_member_id_v1003 = 0;
                    roster_entry_count_v1003 = 0;
                    session_player_counts_v1003 = 0;
                    session_voice_state_v1003 = 0;
                    online_session_status_v1003 = 0;
                }
                if ((uint8)session_phase_v1003) {
                    finish_session_rejoin_c2420(-online_connection_2, 1);
                } else {
                    BYTE2(ymmword_4497820.m256_f32[5]) = online_connection_2;
                    BYTE2(ymmword_4497840.m256_f32[5]) = 1;
                }
                close_online_connection_c7dd0();
            }
        }
    }
}

extern Vec256 ymmword_4497840;
extern Vec256 ymmword_4F7AD60;
extern Vec256 ymmword_4497960;
extern Vec256 ymmword_4497820;

// Builds the rows and labels of the online menu for the current state.
int64 build_online_menu_page_d30f0(void) {
    int value_1, current_online_session_status_v1003, current_session_member_count_v1003, current_session_member_count_v1003_2, value_27,
        value_28, value_29, value_35, current_login_state_v1003, value_43, value_44, current_chat_message_count_v1003, value_52, value_65;
    int value_79, value_80, current_realtime_session_state_v1003_3, current_realtime_session_state_v1003_4,
        current_realtime_session_state_v1003_5, current_notice_setting_byte_v1003, value_112, value_115;
    uint8 value_2, value_11, value_12, value_13, value_18, value_22, value_24, value_41, value_51, value_59, value_63, value_67, value_75,
        value_77;
    uint8 value_94, value_100, value_111, value_113;
    uint32 value_3, value_4, value_6, value_19, value_30, value_31, value_33, value_36, value_37, value_39, value_42, value_53, value_64,
        value_68;
    uint32 value_69, value_76, value_78, value_81, value_82, value_85, value_86, current_realtime_event_stage_v1003, value_99, value_101,
        value_114;
    int64 value_5, value_9, value_10, value_14, value_15, value_16, value_20, value_23, value_25, value_26, value_32, value_38, value_45,
        value_46;
    int64 value_47, value_48, value_49, value_50, value_54, value_55, value_56, value_57, value_58, value_70, value_72, value_83, value_87,
        value_89;
    int64 value_91, value_92, value_93, value_95, value_96, value_97, value_98, value_102, current_online_page_notice_kind_v1003, value_104,
        value_105, value_106, value_107, value_108;
    int64 value_109, value_110;
    uint64 value_7, value_34, value_40, value_66, value_71, value_84, value_88, value_90;
    bool value_8, value_17;
    char value_21, value_60, value_61, current_realtime_room_flags_v1003, value_62, current_realtime_session_state_v1003, value_73,
        value_74, current_realtime_session_state_v1003_2, value_103;
    int128 wide_1;
    char *text;
    char *current_online_status_text_v1003;
    char *text_2;
    char *text_3;
    char *current_online_status_text_v1003_2;
    char *text_4;
    char *text_5;
    int128 *current_sanitized_player_name_v1003;
    char *text_6;
    char *text_7;
    char *text_8;
    char *text_9;
    char *text_10;
    char *current_online_status_text_v1003_3;
    char *text_11;
    char *text_12;
    char *text_13;
    char *current_online_status_text_v1003_4;
    char *text_14;
    char *text_15;
    char *text_16;
    char *text_17;
    char *current_online_status_text_v1003_5;
    char *text_1;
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
    char *text_30;
    char *current_online_status_text_v1003_6;
    char *text_31;
    char *text_32;
    char *text_33;
    char *text_34;
    char *text_35;
    char *text_36;
    char *text_37;
    char *current_online_status_text_v1003_7;
    char *text_38;
    char *text_39;
    char *text_40;
    int64 *pointer_1;
    char *text_41;
    char *text_42;
    char *text_43;
    uint8 *pointer_2;
    char *text_44;
    char *current_online_status_text_v1003_8;
    char *text_45;
    uint8 *pointer_3;
    char *text_46;
    uint8 *pointer_4;
    char *text_47;
    char *text_48;
    char *text_49;
    char *text_50;
    int64 *pointer_5;
    uint8 *pointer_6;
    char *text_51;
    char *text_52;
    char *text_53;
    char *current_online_status_text_v1003_9;
    char *text_54;
    char *text_55;
    uint8 *pointer_7;
    char *text_56;
    char *text_57;
    Vec128 vector_1; // rcx OVERLAPPED
    char *text_58;
    int64 value_116; // r11 OVERLAPPED
    uint8 value_117;
    char *current_online_status_text_v1003_10;
    uint32 value_118;
    int value_119;
    uint32 value_120;
    int64 value_121;
    uint64 value_122;
    uint32 value_123;
    uint32 value_124;
    int64 value_125;
    uint32 value_126;
    uint64 value_127;
    uint32 value_128;
    uint32 value_129;
    int64 value_130;
    uint32 value_131;
    uint64 value_132;
    int64 value_133;
    Vec128 vector_2; // rsi OVERLAPPED
    int64 value_134;
    Vec128 vector_3;
    Vec128 vector_4;
    Vec128 vector_5;
    Vec128 vector_6;
    int64 value_135;
    Vec128 vector_7;
    Vec128 vector_8;
    int64 value_136;
    Vec128 vector_9;
    Vec128 vector_10;
    Vec128 vector_11;
    Vec128 vector_12;
    int64 value_137;
    Vec128 vector_13;
    Vec128 vector_14;
    Vec128 vector_15;
    int64 value_138;
    Vec128 vector_16;
    Vec128 vector_17;
    Vec128 vector_18;
    Vec128 vector_19;
    Vec128 vector_20;
    int64 value_139;
    Vec128 vector_21;
    Vec128 vector_22;
    int64 value_140;
    Vec128 vector_23;
    Vec128 vector_24;
    Vec128 vector_25;
    Vec128 vector_26;
    Vec128 vector_27;
    int64 value_141;
    Vec128 vector_28;
    Vec128 vector_29;
    int64 value_142;
    Vec128 vector_30;
    Vec128 vector_31;
    Vec128 vector_32;
    Vec128 vector_33;
    int128 wide_2;
    Vec128 vector_34;
    Vec256 vector_35;
    Vec256 vector_36;
    Vec256 vector_37;
    Vec256 vector_38;
    int128 wide_3;
    int128 wide_4;
    Vec256 vector_39;
    int128 wide_5;
    int128 wide_6;
    int128 wide_7;
    int128 wide_8;
    Vec128 vector_40;
    Vec128 vector_41;
    int64 value_143;
    int128 wide_9;
    int128 wide_10;
    Vec128 vector_42;
    Vec128 vector_43;
    int64 value_144;
    Vec128 vector_44;
    Vec128 vector_45;
    Vec128 vector_46;
    Vec128 vector_47;
    int64 value_145;
    Vec128 vector_48;
    Vec128 vector_49;
    Vec128 vector_50;
    int64 value_146;
    Vec128 vector_51;
    Vec128 vector_52;
    Vec128 vector_53;
    Vec128 vector_54;
    int64 value_147;
    Vec128 vector_55;
    Vec128 vector_56;
    Vec128 vector_57;
    int64 value_148;
    Vec128 vector_58;
    Vec128 vector_59;
    Vec128 vector_60;
    Vec128 vector_61;
    Vec256 vector_62;
    Vec256 vector_63;
    Vec256 vector_64;
    int128 wide_11;
    int128 wide_12;
    int128 wide_13;
    int128 wide_14;
    int128 wide_15;
    int128 wide_16;
    Vec256 vector_65;
    Vec256 vector_66;
    int128 wide_17;
    int128 wide_18;
    Vec256 vector_67;
    Vec128 vector_68;
    Vec128 vector_69;
    char *text_59;
    int value_149;
    int value_150;
    char *text_60;
    int value_151;
    char *text_61;
    char *text_62;
    char *text_63;
    Vec128 vector_70;
    char *text_64;
    char *text_65;
    char *text_66;
    char *text_67;
    uint8 value_152;
    uint8 *pointer_8;
    uint32 value_153;
    uint32 value_154;
    uint32 value_155;
    int64 value_156;
    uint32 value_157;
    uint64 value_158;
    int value_159;
    int is_position_display_enabled_v1003_2;
    char current_has_own_position_v1003;
    int value_160;
    uint32 value_161;
    uint32 value_162;
    int64 value_163;
    uint32 value_164;
    uint32 value_165;
    int64 value_166;
    uint32 value_167;
    uint64 value_168;
    uint8 value_169;
    uint8 *pointer_9;
    uint32 value_170;
    int value_171;
    int value_172;
    char *text_68;
    uint8 current_online_server_flag_v1003;
    int64 current_online_server_index_v1003;
    uint32 value_173;
    uint32 value_174;
    int64 value_175;
    uint64 value_176;
    int128 wide_19;
    int64 value_177;
    int64 value_178;
    uint8 buffer_1[48];
    char s[72];
    int64 value_179;
    int64 value_180;

    memset(player_list_rows_v1003, 0, 0x12648u);
    text = "Client";
    if (notice_display_mode_v1003 != 1)
        goto LABEL_3;
    value_1 = notice_record_v1003[0];
    if ((uint32)(notice_record_v1003[0] - 0x20000) < 0xFFFE0001)
        goto LABEL_3;
    value_3 = 0;
    while (1) {
        value_4 = (value_1 + value_3) >> 1;
        value_5 = 2 * value_4;
        value_6 = notice_record_v1003[value_5 + 2];
        if (value_6 > 0xD5A6163D)
            break;
        value_4 = value_1;
        value_3 = ((value_1 + value_3) >> 1) + 1;
    LABEL_8:
        value_1 = value_4;
        if (value_3 >= value_4)
            goto LABEL_3;
    }
    if (value_6 != -710535618)
        goto LABEL_8;
    value_7 = (uint32)notice_record_v1003[value_5 + 3];
    if (value_7 <= 0xFFFFE) {
        text = "Client";
        if (*((uint8 *)notice_record_v1003 + value_7))
            text = (char *)notice_record_v1003 + value_7;
    }
LABEL_3:
    snprintf(online_menu_title_v1003, 0x28u, "%s %s", text, "1.3.7");
    value_2 = BYTE2(ymmword_4497820.m256_f32[5]);
    if (BYTE2(ymmword_4497820.m256_f32[5]) | ((char *)&online_status_text_v1003)[0]) {
        if (((char *)&online_status_text_v1003)[0]) {
            current_online_status_text_v1003 = online_status_text_v1003;
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 11 && BYTE2(ymmword_4497840.m256_f32[5]) == 3) {
            current_online_status_text_v1003 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 3 && last_online_menu_command_v1003 == 7) {
            current_online_status_text_v1003 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_4497820.m256_f32[5]) - 1) >= 0x17u)
                value_2 = 0;
            current_online_status_text_v1003 = (&online_client_pointer_a3a390)[value_2];
        }
        add_player_list_row(0, 5, 0, 2334953135LL, "Message", current_online_status_text_v1003);
        if (((char *)&online_status_text_v1003)[0] && LOW8(player_list_rows_v1003[0]))
            *((uint8 *)&player_list_rows_v1003[12 * (uint32)LOW8(player_list_rows_v1003[0]) - 2] - 6) = online_status_revision_v1003;
    }
    value_8 = LOW32(ymmword_4497820.m256_f32[4]) == 1 || is_online_connected_v1003 == 1;
    if ((uint32)online_session_status_v1003 || rejoin_deadline_at_v1003) {
        if (value_8) {
            if ((uint8)(LOW8(ymmword_4497820.m256_f32[5]) - 3) >= 6u) {
                if ((BYTE2(ymmword_4497820.m256_f32[1]) & 0x20) != 0) {
                    text_2 = "Connection lost, coming back...";
                } else {
                    text_4 = "Typing...";
                    text_2 = "Contacting the server...";
                    if (!online_keyboard_purpose_v1003)
                        text_4 = "Not connected";
                    if (is_online_connected_v1003 != 1)
                        text_2 = text_4;
                }
            } else {
                text_2 = online_client_pointer_a3a480[(uint8)(LOW8(ymmword_4497820.m256_f32[5]) - 3)];
            }
        } else {
            text_2 = 0;
        }
        text_3 = "Leave session";
        value_9 = 4;
        value_10 = 839449466;
    } else {
        if (value_8) {
            if ((uint8)(LOW8(ymmword_4497820.m256_f32[5]) - 3) >= 6u) {
                if ((BYTE2(ymmword_4497820.m256_f32[1]) & 0x20) != 0) {
                    text_2 = "Connection lost, coming back...";
                } else {
                    text_5 = "Typing...";
                    text_2 = "Contacting the server...";
                    if (!online_keyboard_purpose_v1003)
                        text_5 = "Not connected";
                    if (is_online_connected_v1003 != 1)
                        text_2 = text_5;
                }
            } else {
                text_2 = online_client_pointer_a3a480[(uint8)(LOW8(ymmword_4497820.m256_f32[5]) - 3)];
            }
        } else {
            text_2 = 0;
            if (login_state_v1003 != 4)
                text_2 = "Log in first";
        }
        text_3 = "Join public session";
        value_9 = 1;
        value_10 = 3384586826LL;
    }
    add_player_list_row(0, 0, value_9, value_10, text_3, text_2);
    add_player_list_row(0, 6, 0, 0, "Privacy", 0);
    add_player_list_row(0, 5, 0, 2077545428, "Players are strangers", "share no personal info");
    add_player_list_row(1, 1, 3, 2968454036LL, "Create Session", 0);
    add_player_list_row(1, 1, 4, 3384586826LL, "Join Session", 0);
    add_player_list_row(1, 1, 6, 839449466, "Quit Session", 0);
    value_11 = BYTE2(ymmword_4497820.m256_f32[5]);
    if (BYTE2(ymmword_4497820.m256_f32[5]) | ((char *)&online_status_text_v1003)[0]) {
        if (((char *)&online_status_text_v1003)[0]) {
            current_online_status_text_v1003_2 = online_status_text_v1003;
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 11 && BYTE2(ymmword_4497840.m256_f32[5]) == 3) {
            current_online_status_text_v1003_2 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 3 && last_online_menu_command_v1003 == 7) {
            current_online_status_text_v1003_2 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_4497820.m256_f32[5]) - 1) >= 0x17u)
                value_11 = 0;
            current_online_status_text_v1003_2 = (&online_client_pointer_a3a390)[value_11];
        }
        add_player_list_row(1, 5, 0, 2334953135LL, "Message", current_online_status_text_v1003_2);
        if (((char *)&online_status_text_v1003)[0] && BYTE1(player_list_rows_v1003[0]))
            BYTE2(player_list_rows_v1003[12 * (uint32)BYTE1(player_list_rows_v1003[0]) + 669]) = online_status_revision_v1003;
    }
    add_player_list_row(1, 6, 0, 0, "Privacy", 0);
    add_player_list_row(1, 5, 0, 320359723, "Sessions are not listed", "ID + password only");
    current_sanitized_player_name_v1003 = &sanitized_player_name_v1003;
    if (!(uint8)sanitized_player_name_v1003)
        current_sanitized_player_name_v1003 = (int128 *)"-";
    add_player_list_row(3, 0, 11, 2475073858LL, "Session name", current_sanitized_player_name_v1003);
    text_6 = "Set";
    text_7 = "Set";
    if (!online_menu_toggle_a_v1003)
        text_7 = "-";
    add_player_list_row(3, 0, 12, 320359723, "Password", text_7);
    add_player_list_row(3, 3, 0, 3715918249LL, "Max players", 0);
    if ((uint32)voice_talk_mode_v1003 > 2uLL)
        text_8 = "Teams";
    else
        text_8 = (char *)online_client_data_b4cf00 + online_client_data_b4cf00[voice_talk_mode_v1003];
    add_player_list_row(3, 0, 19, 399400416, "PvP", text_8);
    text_9 = "On";
    if (!voice_open_mic_choice_v1003)
        text_9 = "Off";
    add_player_list_row(3, 0, 20, 2475073858LL, "Shared traffic and people", text_9);
    if (login_state_v1003 == 4) {
        if (last_online_menu_command_v1003 == 3 && (LOW32(ymmword_4497820.m256_f32[4]) == 1 || is_online_connected_v1003 == 1)) {
            if ((uint8)(LOW8(ymmword_4497820.m256_f32[5]) - 3) >= 6u) {
                if ((BYTE2(ymmword_4497820.m256_f32[1]) & 0x20) != 0) {
                    text_10 = "Connection lost, coming back...";
                } else {
                    text_11 = "Typing...";
                    text_10 = "Contacting the server...";
                    if (!online_keyboard_purpose_v1003)
                        text_11 = "Not connected";
                    if (is_online_connected_v1003 != 1)
                        text_10 = text_11;
                }
            } else {
                text_10 = online_client_pointer_a3a480[(uint8)(LOW8(ymmword_4497820.m256_f32[5]) - 3)];
            }
        } else {
            text_10 = 0;
        }
    } else {
        text_10 = "Log in first";
    }
    add_player_list_row(3, 0, 2, 2968454036LL, "Create", text_10);
    value_12 = BYTE2(ymmword_4497820.m256_f32[5]);
    if (BYTE2(ymmword_4497820.m256_f32[5]) | ((char *)&online_status_text_v1003)[0]) {
        if (((char *)&online_status_text_v1003)[0]) {
            current_online_status_text_v1003_3 = online_status_text_v1003;
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 11 && BYTE2(ymmword_4497840.m256_f32[5]) == 3) {
            current_online_status_text_v1003_3 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 3 && last_online_menu_command_v1003 == 7) {
            current_online_status_text_v1003_3 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_4497820.m256_f32[5]) - 1) >= 0x17u)
                value_12 = 0;
            current_online_status_text_v1003_3 = (&online_client_pointer_a3a390)[value_12];
        }
        add_player_list_row(3, 5, 0, 2334953135LL, "Message", current_online_status_text_v1003_3);
        if (((char *)&online_status_text_v1003)[0] && BYTE3(player_list_rows_v1003[0]))
            BYTE2(player_list_rows_v1003[12 * (uint32)BYTE3(player_list_rows_v1003[0]) + 2013]) = online_status_revision_v1003;
    }
    text_12 = "-";
    if (online_menu_notice_state_v1003) {
        snprintf(s, 0x2Cu, "%u", online_menu_notice_state_v1003);
        text_12 = "-";
        if (online_menu_notice_state_v1003)
            text_12 = s;
    }
    add_player_list_row(4, 0, 13, 2077545428, "Session ID", text_12);
    if (!online_menu_toggle_b_v1003)
        text_6 = "-";
    add_player_list_row(4, 0, 14, 320359723, "Password", text_6);
    if (login_state_v1003 == 4) {
        if (last_online_menu_command_v1003 == 4 && (LOW32(ymmword_4497820.m256_f32[4]) == 1 || is_online_connected_v1003 == 1)) {
            if ((uint8)(LOW8(ymmword_4497820.m256_f32[5]) - 3) >= 6u) {
                if ((BYTE2(ymmword_4497820.m256_f32[1]) & 0x20) != 0) {
                    text_13 = "Connection lost, coming back...";
                } else {
                    text_14 = "Typing...";
                    text_13 = "Contacting the server...";
                    if (!online_keyboard_purpose_v1003)
                        text_14 = "Not connected";
                    if (is_online_connected_v1003 != 1)
                        text_13 = text_14;
                }
            } else {
                text_13 = online_client_pointer_a3a480[(uint8)(LOW8(ymmword_4497820.m256_f32[5]) - 3)];
            }
        } else {
            text_13 = 0;
        }
    } else {
        text_13 = "Log in first";
    }
    add_player_list_row(4, 0, 3, 3384586826LL, "Join", text_13);
    value_13 = BYTE2(ymmword_4497820.m256_f32[5]);
    if (BYTE2(ymmword_4497820.m256_f32[5]) | ((char *)&online_status_text_v1003)[0]) {
        if (((char *)&online_status_text_v1003)[0]) {
            current_online_status_text_v1003_4 = online_status_text_v1003;
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 11 && BYTE2(ymmword_4497840.m256_f32[5]) == 3) {
            current_online_status_text_v1003_4 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 3 && last_online_menu_command_v1003 == 7) {
            current_online_status_text_v1003_4 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_4497820.m256_f32[5]) - 1) >= 0x17u)
                value_13 = 0;
            current_online_status_text_v1003_4 = (&online_client_pointer_a3a390)[value_13];
        }
        add_player_list_row(4, 5, 0, 2334953135LL, "Message", current_online_status_text_v1003_4);
        if (((char *)&online_status_text_v1003)[0] && BYTE4(player_list_rows_v1003[0]))
            BYTE2(player_list_rows_v1003[12 * (uint32)BYTE4(player_list_rows_v1003[0]) + 2685]) = online_status_revision_v1003;
    }
    if ((uint32)online_session_status_v1003) {
        add_player_list_row(6, 5, 0, 2334953135LL, "Leave this session?", 0);
        text_15 = "Yes, leave";
        value_14 = 0;
        value_15 = 4;
        value_16 = 839449466;
    } else {
        text_15 = "Not in a session";
        value_14 = 5;
        value_15 = 0;
        value_16 = 2334953135LL;
    }
    add_player_list_row(6, value_14, value_15, value_16, text_15, 0);
    current_online_session_status_v1003 = online_session_status_v1003;
    LOW8(value_180) = (uint32)online_session_status_v1003 == 2;
    *(uint128 *)&buffer_1[9] = *(int128 *)((char *)&online_client_block_b4be40 + 9);
    *(uint128 *)buffer_1 = online_client_block_b4be40;
    value_17 = LOW8(ymmword_4497840.m256_f32[5]) == 1;
    add_player_list_row(5, 6, 0, 0, "Connection", 0);
    if ((uint8)(LOW8(ymmword_4497820.m256_f32[5]) - 3) >= 6u) {
        if ((BYTE2(ymmword_4497820.m256_f32[1]) & 0x20) != 0) {
            text_16 = "Connection lost, coming back...";
        } else {
            text_17 = "Typing...";
            text_16 = "Contacting the server...";
            if (!online_keyboard_purpose_v1003)
                text_17 = "Not connected";
            if (is_online_connected_v1003 != 1)
                text_16 = text_17;
        }
    } else {
        text_16 = online_client_pointer_a3a480[(uint8)(LOW8(ymmword_4497820.m256_f32[5]) - 3)];
    }
    add_player_list_row(5, 5, 0, 1097807148, "Status", text_16);
    value_18 = BYTE2(ymmword_4497820.m256_f32[5]);
    if (BYTE2(ymmword_4497820.m256_f32[5]) | ((char *)&online_status_text_v1003)[0]) {
        if (((char *)&online_status_text_v1003)[0]) {
            current_online_status_text_v1003_5 = online_status_text_v1003;
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 11 && BYTE2(ymmword_4497840.m256_f32[5]) == 3) {
            current_online_status_text_v1003_5 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 3 && last_online_menu_command_v1003 == 7) {
            current_online_status_text_v1003_5 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_4497820.m256_f32[5]) - 1) >= 0x17u)
                value_18 = 0;
            current_online_status_text_v1003_5 = (&online_client_pointer_a3a390)[value_18];
        }
        add_player_list_row(5, 5, 0, 2334953135LL, "Message", current_online_status_text_v1003_5);
        if (((char *)&online_status_text_v1003)[0] && BYTE5(player_list_rows_v1003[0]))
            BYTE2(player_list_rows_v1003[12 * (uint32)BYTE5(player_list_rows_v1003[0]) + 3357]) = online_status_revision_v1003;
    }
    value_19 = 0;
    add_player_list_row(5, 6, 0, 0, "Session", 0);
    LOW32(value_179) = current_online_session_status_v1003;
    if (current_online_session_status_v1003 == 2) {
        LOW8(value_180) = value_17 & value_180;
        current_session_member_count_v1003 = session_member_count_v1003;
        if (session_member_count_v1003 > 0) {
            text_1 = (char *)&online_client_data_50cb6a8;
            value_20 = 0;
            value_19 = 0;
            do {
                if (*((uint16 *)text_1 - 4)) {
                    value_21 = *(text_1 - 4);
                    ++value_19;
                    if ((value_21 & 2) != 0) {
                        text_18 = text_1;
                        if ((value_21 & 1) != 0) {
                            text_18 = "Player";
                            if ((uint8)login_file_record_v1003)
                                text_18 = (char *)&login_file_record_v1003;
                            if (login_state_v1003 != 4)
                                text_18 = "Player";
                        }
                        snprintf(buffer_1, 0x19u, "%.24s", text_18);
                        current_session_member_count_v1003 = session_member_count_v1003;
                    }
                }
                ++value_20;
                text_1 += 32;
            } while (value_20 < current_session_member_count_v1003);
        }
        value_22 = value_180;
        value_23 = 320359723;
        text_19 = "Private";
        if ((uint8)value_180) {
            text_19 = "Public";
            value_23 = 1097807148;
        }
        add_player_list_row(5, 5, 0, value_23, "Kind", text_19);
        if (!(value_22 | ((uint8)confirmed_player_name_v1003 == 0)) &&
            HIGH16(ymmword_4497820.m256_f32[7]) == LOW16(ymmword_4497820.m256_f32[7]))
            add_player_list_row(5, 5, 0, 2475073858LL, "Session name", &confirmed_player_name_v1003);
        current_online_session_status_v1003 = value_179;
        if (!((LOW32(ymmword_4497820.m256_f32[6]) == 0) | value_22)) {
            snprintf(s, 0x2Cu, "%u", LOW32(ymmword_4497820.m256_f32[6]));
            add_player_list_row(5, 5, 0, 320359723, "Session ID (share it)", s);
        }
        value_24 = 8;
        if (BYTE1(ymmword_4497840.m256_f32[5]))
            value_24 = BYTE1(ymmword_4497840.m256_f32[5]);
        snprintf(s, 0x2Cu, "%d / %u", value_19, value_24);
        add_player_list_row(5, 5, 0, 3715918249LL, "Players", s);
        add_player_list_row(5, 5, 0, 399400416, "Host", buffer_1);
        text_20 = "Player";
        if (HIGH16(ymmword_4497820.m256_f32[7]) == LOW16(ymmword_4497820.m256_f32[7]))
            text_20 = "Host";
        add_player_list_row(5, 5, 0, 3234893237LL, "Your role", text_20);
        add_player_list_row(5, 1, 10, 3715918249LL, "Players Menu", 0);
        add_player_list_row(5, 1, 9, 399400416, "PvP Menu", 0);
        add_player_list_row(5, 1, 12, 2475073858LL, "World Menu", 0);
        add_player_list_row(5, 1, 13, 2077545428, "Diagnostics Menu", 0);
        LOW8(value_180) = value_19 == 0;
    } else {
        add_player_list_row(5, 5, 0, 2334953135LL, "Not in a session", 0);
        LOW8(value_180) = 1;
    }
    add_player_list_row(5, 6, 0, 0, "Options", 0);
    text_21 = "On hotkey";
    text_22 = "Always";
    if (data_35f964c != 1)
        text_21 = "Off";
    if (data_35f964c)
        text_22 = text_21;
    add_player_list_row(5, 0, 17, 3715918249LL, "Player list", text_22);
    text_23 = "On";
    if (!is_voice_chat_enabled_v1003)
        text_23 = "Off";
    add_player_list_row(5, 0, 21, 2475073858LL, "Shared traffic and people", text_23);
    text_24 = "On";
    if (!is_voice_option_enabled_v1003)
        text_24 = "Off";
    add_player_list_row(5, 0, 26, 399400416, "Trailer each time", text_24);
    add_player_list_row(5, 6, 0, 0, "Players", 0);
    current_session_member_count_v1003_2 = session_member_count_v1003;
    if (current_online_session_status_v1003 != 2 || session_member_count_v1003 <= 0)
        goto LABEL_243;
    value_25 = 0;
    while (2) {
        if (!*((uint16 *)&session_member_slots_v1003 + 16 * value_25))
            goto LABEL_210;
        text_27 = (char *)&session_member_slots_v1003 + 32 * value_25;
        if ((text_27[4] & 1) == 0) {
            value_27 = *((uint16 *)text_27 + 1);
            if (value_27 == 0xFFFF) {
                value_28 = 0;
                s[0] = 0;
            } else {
                value_28 = snprintf(s, 0x2Cu, "%u ms", value_27);
            }
            goto LABEL_229;
        }
        text_28 = "you";
        if (notice_display_mode_v1003 != 1)
            goto LABEL_228;
        value_29 = notice_record_v1003[0];
        text_28 = "you";
        if ((uint32)(notice_record_v1003[0] - 0x20000) < 0xFFFE0001)
            goto LABEL_228;
        value_30 = 0;
        while (2) {
            value_31 = (value_29 + value_30) >> 1;
            value_32 = 2 * value_31;
            value_33 = notice_record_v1003[value_32 + 2];
            if (value_33 <= 0x50B8D09B) {
                value_31 = value_29;
                value_30 = ((value_29 + value_30) >> 1) + 1;
                goto LABEL_219;
            }
            if (value_33 != 1354289308) {
            LABEL_219:
                value_29 = value_31;
                if (value_30 >= value_31) {
                    text_28 = "you";
                    goto LABEL_228;
                }
                continue;
            }
            break;
        }
        value_34 = (uint32)notice_record_v1003[value_32 + 3];
        text_28 = "you";
        if (value_34 <= 0xFFFFE) {
            text_28 = (char *)notice_record_v1003 + value_34;
            if (!*((uint8 *)notice_record_v1003 + value_34))
                text_28 = "you";
        }
    LABEL_228:
        value_28 = snprintf(s, 0x2Cu, "%s", text_28);
    LABEL_229:
        value_26 = 3715918249LL;
        if ((text_27[4] & 2) != 0) {
            text_29 = ", ";
            text_25 = "host";
            if (!value_28)
                text_29 = &byte_a816a4;
            if (notice_display_mode_v1003 == 1) {
                value_35 = notice_record_v1003[0];
                text_25 = "host";
                if ((uint32)(notice_record_v1003[0] - 0x20000) >= 0xFFFE0001) {
                    value_36 = 0;
                    while (1) {
                        value_37 = (value_35 + value_36) >> 1;
                        value_38 = 2 * value_37;
                        value_39 = notice_record_v1003[value_38 + 2];
                        if (value_39 <= 0xAFFEA56E) {
                            value_37 = value_35;
                            value_36 = ((value_35 + value_36) >> 1) + 1;
                        } else if (value_39 == -1342266001) {
                            value_40 = (uint32)notice_record_v1003[value_38 + 3];
                            text_25 = "host";
                            if (value_40 <= 0xFFFFE) {
                                text_25 = (char *)notice_record_v1003 + value_40;
                                if (!*((uint8 *)notice_record_v1003 + value_40))
                                    text_25 = "host";
                            }
                            break;
                        }
                        value_35 = value_37;
                        if (value_36 >= value_37) {
                            text_25 = "host";
                            break;
                        }
                    }
                }
            }
            snprintf(&s[value_28], 44LL - value_28, "%s%s", text_29, text_25);
            value_26 = 399400416;
            if ((text_27[4] & 2) == 0)
                value_26 = 3715918249LL;
        }
        wide_1 = AT(uint128, text_27, 8);
        text_26 = (char *)&wide_19;
        value_177 = *((uint64 *)text_27 + 3);
        wide_19 = wide_1;
        LOW8(value_178) = 0;
        if (!(uint8)wide_1)
            text_26 = "?";
        add_player_list_row(5, 5, 0, value_26, text_26, s);
        current_session_member_count_v1003_2 = session_member_count_v1003;
    LABEL_210:
        if (++value_25 < current_session_member_count_v1003_2)
            continue;
        break;
    }
LABEL_243:
    if ((uint8)value_180) {
        text_30 = "Not in a session";
        if ((uint32)value_179 == 2)
            text_30 = "Waiting for players";
        add_player_list_row(5, 5, 0, 3715918249LL, text_30, 0);
    }
    add_player_list_row(5, 6, 0, 0, "Privacy", 0);
    add_player_list_row(5, 5, 0, 2077545428, "Your IP address", "hidden from other players");
    current_login_state_v1003 = login_state_v1003;
    add_player_list_row(7, 6, 0, 0, "Discord", 0);
    value_41 = BYTE2(ymmword_4497820.m256_f32[5]);
    if (BYTE2(ymmword_4497820.m256_f32[5]) | ((char *)&online_status_text_v1003)[0]) {
        if (((char *)&online_status_text_v1003)[0]) {
            current_online_status_text_v1003_6 = online_status_text_v1003;
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 11 && BYTE2(ymmword_4497840.m256_f32[5]) == 3) {
            current_online_status_text_v1003_6 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 3 && last_online_menu_command_v1003 == 7) {
            current_online_status_text_v1003_6 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_4497820.m256_f32[5]) - 1) >= 0x17u)
                value_41 = 0;
            current_online_status_text_v1003_6 = (&online_client_pointer_a3a390)[value_41];
        }
        add_player_list_row(7, 5, 0, 2334953135LL, "Message", current_online_status_text_v1003_6);
        if (((char *)&online_status_text_v1003)[0] && HIGH8(player_list_rows_v1003[0]))
            BYTE2(player_list_rows_v1003[12 * (uint32)HIGH8(player_list_rows_v1003[0]) + 4701]) = online_status_revision_v1003;
    }
    value_42 = current_login_state_v1003 & 0xFFFFFFFE;
    if (login_state_v1003 == 3) {
        add_player_list_row(7, 0, 9, 3234893237LL, "Log in with Discord", "Continue on your phone");
        if (value_42 == 2)
            goto LABEL_278;
    } else {
        if (login_state_v1003 == 4) {
            add_player_list_row(7, 5, 0, 3234893237LL, "Nickname", &login_file_record_v1003);
            if (account_display_name_v1003) {
                snprintf(buffer_1, 0x2Cu, "@%s", &account_display_name_v1003);
                add_player_list_row(7, 5, 0, 3234893237LL, "Username", buffer_1);
            }
            if ((uint64)account_discord_id_v1003) {
                value_43 = snprintf(buffer_1, 0x2Cu, "%llu", account_discord_id_v1003);
                if (value_43 >= 7)
                    memset(&buffer_1[3], 42, (uint32)(value_43 - 6));
                add_player_list_row(7, 5, 0, 320359723, "Discord ID", buffer_1);
                add_player_list_row(7, 5, 0, 2077545428, "Discord ID visible to", "you and moderation");
            }
            if (*((uint64 *)&account_discord_id_v1003 + 1)) {
                *(uint64 *)&wide_19 = *((uint64 *)&account_discord_id_v1003 + 1);
                localtime_s(&wide_19, s);
                strftime(buffer_1, 0x2Cu, "%Y-%m-%d", s);
                text_31 = "Unknown";
                if (*((uint64 *)&account_discord_id_v1003 + 1))
                    text_31 = buffer_1;
            } else {
                text_31 = "Unknown";
            }
            add_player_list_row(7, 5, 0, 4239529510LL, "Logged in until", text_31);
            text_36 = "Log out";
            value_48 = 0;
            value_49 = 10;
            value_50 = 839449466;
            text_37 = 0;
            goto LABEL_288;
        }
        if (value_42 == 2) {
            add_player_list_row(7, 0, 9, 3234893237LL, "Log in with Discord", "Scan with your phone");
        LABEL_278:
            value_44 = strnlen(login_link_code_v1003, 0xBu);
            text_32 = "-";
            text_33 = &login_link_code_v1003[5];
            if (value_44 < 6) {
                text_32 = &byte_a816a4;
                text_33 = (char *)&byte_a816a4;
            }
            snprintf(buffer_1, 0x10u, "%.5s%s%.6s", login_link_code_v1003, text_32, text_33, wide_19, value_177, value_178);
            text_34 = "Code";
            value_45 = 5;
            value_46 = 0;
            value_47 = 320359723;
            text_35 = buffer_1;
            online_menu_subtitle_v1003 = *(uint128 *)buffer_1;
            HIGH8(online_menu_subtitle_v1003) = 0;
        } else {
            text_35 = 0;
            value_46 = 9;
            value_47 = 3234893237LL;
            if (login_state_v1003 == 1)
                text_35 = "Please wait...";
            text_34 = "Log in with Discord";
            value_45 = 0;
        }
        add_player_list_row(7, value_45, value_46, value_47, text_34, text_35);
    }
    text_36 = "Nickname";
    text_37 = "Player";
    value_48 = 5;
    value_49 = 0;
    value_50 = 3234893237LL;
LABEL_288:
    add_player_list_row(7, value_48, value_49, value_50, text_36, text_37);
    add_player_list_row(7, 6, 0, 0, "Privacy", 0);
    add_player_list_row(7, 5, 0, 2077545428, "Your Discord name and ID", "shared for moderation");
    add_player_list_row(7, 5, 0, 2077545428, "Chat messages", "logged for moderation");
    add_player_list_row(7, 5, 0, 2077545428, "Discord login needed for", "all sessions");
    add_player_list_row(8, 5, 0, 4239529510LL, "Hotkey", "Square on Send message");
    value_51 = BYTE2(ymmword_4497820.m256_f32[5]);
    if (BYTE2(ymmword_4497820.m256_f32[5]) | ((char *)&online_status_text_v1003)[0]) {
        if (((char *)&online_status_text_v1003)[0]) {
            current_online_status_text_v1003_7 = online_status_text_v1003;
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 11 && BYTE2(ymmword_4497840.m256_f32[5]) == 3) {
            current_online_status_text_v1003_7 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 3 && last_online_menu_command_v1003 == 7) {
            current_online_status_text_v1003_7 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_4497820.m256_f32[5]) - 1) >= 0x17u)
                value_51 = 0;
            current_online_status_text_v1003_7 = (&online_client_pointer_a3a390)[value_51];
        }
        add_player_list_row(8, 5, 0, 2334953135LL, "Message", current_online_status_text_v1003_7);
        if (((char *)&online_status_text_v1003)[0] && online_client_byte_51edc8c)
            BYTE2(player_list_rows_v1003[12 * (uint32)(uint8)online_client_byte_51edc8c + 5373]) = online_status_revision_v1003;
    }
    add_player_list_row(8, 6, 0, 0, "Messages", 0);
    current_chat_message_count_v1003 = chat_message_count_v1003;
    if (chat_message_count_v1003) {
        value_52 = -1;
        value_53 = 0;
        do {
            value_54 = 185LL * (value_52 + current_chat_message_count_v1003 - 10 * ((current_chat_message_count_v1003 + value_52) / 0xAu));
            text_38 = (char *)&server_member_list_v1003 + value_54 + 236;
            LOW32(value_55) = strlen(text_38);
            if ((int)value_55 >= 34) {
                LOW32(value_55) = 33;
                if (*((char *)&server_member_list_v1003 + value_54 + 269) <= -65) {
                    LOW32(value_55) = 32;
                    if (*((char *)&server_member_list_v1003 + value_54 + 268) <= -65) {
                        LOW32(value_55) = 31;
                        if (*((char *)&server_member_list_v1003 + value_54 + 267) <= -65) {
                            LOW32(value_55) = 30;
                            if (*((char *)&server_member_list_v1003 + value_54 + 266) <= -65) {
                                LOW32(value_55) = 29;
                                if (*((char *)&server_member_list_v1003 + value_54 + 265) <= -65) {
                                    LOW32(value_55) = 28;
                                    if (*((char *)&server_member_list_v1003 + value_54 + 264) <= -65) {
                                        LOW32(value_55) = 27;
                                        if (*((char *)&server_member_list_v1003 + value_54 + 263) <= -65) {
                                            LOW32(value_55) = 26;
                                            if (*((char *)&server_member_list_v1003 + value_54 + 262) <= -65) {
                                                LOW32(value_55) = 25;
                                                if (*((char *)&server_member_list_v1003 + value_54 + 261) <= -65) {
                                                    LOW32(value_55) = 24;
                                                    if (*((char *)&server_member_list_v1003 + value_54 + 260) <= -65) {
                                                        LOW32(value_55) = 23;
                                                        if (*((char *)&server_member_list_v1003 + value_54 + 259) <= -65) {
                                                            LOW32(value_55) = 22;
                                                            if (*((char *)&server_member_list_v1003 + value_54 + 258) <= -65) {
                                                                LOW32(value_55) = 21;
                                                                if (*((char *)&server_member_list_v1003 + value_54 + 257) <= -65) {
                                                                    LOW32(value_55) = 20;
                                                                    if (*((char *)&server_member_list_v1003 + value_54 + 256) <= -65) {
                                                                        LOW32(value_55) = 19;
                                                                        if (*((char *)&server_member_list_v1003 + value_54 + 255) <= -65) {
                                                                            LOW32(value_55) = 18;
                                                                            if (*((char *)&server_member_list_v1003 + value_54 + 254) <=
                                                                                -65) {
                                                                                LOW32(value_55) = 17;
                                                                                if (*((char *)&server_member_list_v1003 + value_54 + 253) <=
                                                                                    -65) {
                                                                                    LOW32(value_55) = 16;
                                                                                    if (*((char *)&server_member_list_v1003 + value_54 +
                                                                                          252) <= -65) {
                                                                                        LOW32(value_55) = 15;
                                                                                        if (*((char *)&server_member_list_v1003 + value_54 +
                                                                                              251) <= -65) {
                                                                                            LOW32(value_55) = 14;
                                                                                            if (*((char *)&server_member_list_v1003 +
                                                                                                  value_54 + 250) <= -65) {
                                                                                                LOW32(value_55) = 13;
                                                                                                if (*((char *)&server_member_list_v1003 +
                                                                                                      value_54 + 249) <= -65) {
                                                                                                    LOW32(value_55) = 12;
                                                                                                    if (*((char
                                                                                                               *)&server_member_list_v1003 +
                                                                                                          value_54 + 248) <= -65) {
                                                                                                        LOW32(value_55) = 11;
                                                                                                        if (*((char
                                                                                                                   *)&server_member_list_v1003 +
                                                                                                              value_54 + 247) <= -65) {
                                                                                                            LOW32(value_55) = 10;
                                                                                                            if (*((char
                                                                                                                       *)&server_member_list_v1003 +
                                                                                                                  value_54 + 246) <= -65) {
                                                                                                                LOW32(value_55) = 9;
                                                                                                                if (*((char
                                                                                                                           *)&server_member_list_v1003 +
                                                                                                                      value_54 + 245) <=
                                                                                                                    -65) {
                                                                                                                    LOW32(value_55) = 8;
                                                                                                                    if (*((char
                                                                                                                               *)&server_member_list_v1003 +
                                                                                                                          value_54 + 244) <=
                                                                                                                        -65) {
                                                                                                                        LOW32(value_55) = 7;
                                                                                                                        if (*((char
                                                                                                                                   *)&server_member_list_v1003 +
                                                                                                                              value_54 +
                                                                                                                              243) <= -65) {
                                                                                                                            LOW32(
                                                                                                                                value_55) =
                                                                                                                                6;
                                                                                                                            if (*((char
                                                                                                                                       *)&server_member_list_v1003 +
                                                                                                                                  value_54 +
                                                                                                                                  242) <=
                                                                                                                                -65) {
                                                                                                                                LOW32(
                                                                                                                                    value_55) =
                                                                                                                                    5;
                                                                                                                                if (*((char
                                                                                                                                           *)&server_member_list_v1003 +
                                                                                                                                      value_54 +
                                                                                                                                      241) <=
                                                                                                                                    -65) {
                                                                                                                                    LOW32(
                                                                                                                                        value_55) =
                                                                                                                                        4;
                                                                                                                                    if (*((char
                                                                                                                                               *)&server_member_list_v1003 +
                                                                                                                                          value_54 +
                                                                                                                                          240) <=
                                                                                                                                        -65) {
                                                                                                                                        LOW32(
                                                                                                                                            value_55) =
                                                                                                                                            3;
                                                                                                                                        if (*((char
                                                                                                                                                   *)&server_member_list_v1003 +
                                                                                                                                              value_54 +
                                                                                                                                              239) <=
                                                                                                                                            -65) {
                                                                                                                                            LOW32(
                                                                                                                                                value_55) =
                                                                                                                                                2;
                                                                                                                                            if (*((char
                                                                                                                                                       *)&server_member_list_v1003 +
                                                                                                                                                  value_54 +
                                                                                                                                                  238) <=
                                                                                                                                                -65)
                                                                                                                                                value_55 =
                                                                                                                                                    *((uint8
                                                                                                                                                           *)&server_member_list_v1003 +
                                                                                                                                                      value_54 +
                                                                                                                                                      237) >=
                                                                                                                                                    0xC0;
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
            text_39 = &byte_a816a4;
            if (text_38[(int)value_55])
                text_39 = "...";
            snprintf(s, 0x2Cu, "%.*s%s", value_55, text_38, text_39);
            value_56 = 3049956574LL;
            value_57 = 185LL * (value_52 + chat_message_count_v1003 - 10 * ((chat_message_count_v1003 + value_52) / 0xAu));
            if (*((uint8 *)&server_member_list_v1003 + value_57 + 396))
                value_56 = 2334953135LL;
            add_player_list_row(8, 5, 0, value_56, (char *)&server_member_list_v1003 + value_57 + 212, s);
            if (value_53 > 8)
                break;
            current_chat_message_count_v1003 = chat_message_count_v1003;
            ++value_53;
            --value_52;
        } while (value_53 < chat_message_count_v1003);
    } else {
        text_40 = "Not in a session";
        if ((uint32)online_session_status_v1003 == 2)
            text_40 = "No messages yet";
        add_player_list_row(8, 5, 0, 3049956574LL, text_40, 0);
    }
    pointer_1 = 0;
    if (!(uint8)realtime_session_state_v1003)
        goto LABEL_361;
    value_58 = 0;
    while (LOW8(clock_sample_table_v1003[value_58 + 46497]) != (uint8)realtime_session_state_v1003) {
        value_58 += 5;
        if (value_58 == 320)
            goto LABEL_361;
    }
    pointer_1 = &clock_sample_table_v1003[value_58 + 46497];
    if (!BYTE3(clock_sample_table_v1003[value_58 + 46497])) {
    LABEL_361:
        if ((uint32)online_session_status_v1003 == 2 && LOW32(clock_sample_table_v1003[0])) {
            current_realtime_room_flags_v1003 = realtime_room_flags_v1003;
            value_60 = 0;
            add_player_list_row(9, 0, 22, 320359723, "Passive mode", "Off");
            value_59 = current_realtime_room_flags_v1003 & 3;
            goto LABEL_364;
        }
    LABEL_370:
        add_player_list_row(9, 5, 0, 2334953135LL, "Not in a session", 0);
        goto LABEL_468;
    }
    if ((uint32)online_session_status_v1003 != 2 || !LOW32(clock_sample_table_v1003[0]))
        goto LABEL_370;
    text_41 = "On";
    value_59 = (BYTE1(clock_sample_table_v1003[value_58 + 46497]) >> 4) & 3;
    if ((clock_sample_table_v1003[value_58 + 46497] & 0x200) == 0)
        text_41 = "Off";
    add_player_list_row(9, 0, 22, 320359723, "Passive mode", text_41);
    value_60 = 1;
    if (value_59 == 3) {
        snprintf(s, 0x2Cu, "%u", *((uint8 *)0x5AD0ALL + (uint64)&clock_sample_table_v1003[value_58]));
        add_player_list_row(9, 0, 23, 3715918249LL, "Team", s);
        add_player_list_row(9, 5, 0, 399400416, "Server rule", "teams");
        value_61 = 1;
        goto LABEL_365;
    }
LABEL_364:
    value_61 = 0;
    add_player_list_row(9, 5, 0, 3715918249LL, "Team", "No teams here");
    add_player_list_row(9, 5, 0, 399400416, "Server rule", (char *)online_client_data_b4be5c + online_client_data_b4be5c[value_59]);
    if (!value_60) {
        text_43 = "Not available yet";
        goto LABEL_385;
    }
LABEL_365:
    value_62 = *((uint8 *)pointer_1 + 1);
    if ((value_62 & 8) != 0) {
        text_42 = "leaving passive";
    } else if ((value_62 & 2) != 0) {
        text_42 = "passive";
    } else {
        text_42 = "PvP on";
        if ((value_62 & 1) == 0)
            text_42 = "PvP off";
    }
    value_63 = *text_42;
    if (*text_42) {
        pointer_2 = (uint8 *)(text_42 + 1);
        value_64 = -2128831035;
        do {
            value_64 = 16777619 * (value_64 ^ value_63);
            value_63 = *pointer_2++;
        } while (value_63);
        if (notice_display_mode_v1003 != 1)
            goto LABEL_381;
    } else {
        value_64 = -2128831035;
        if (notice_display_mode_v1003 != 1)
            goto LABEL_381;
    }
    value_65 = notice_record_v1003[0];
    if ((uint32)(notice_record_v1003[0] - 0x20000) < 0xFFFE0001)
        goto LABEL_381;
    value_68 = 0;
    while (2) {
        value_69 = (value_65 + value_68) >> 1;
        value_70 = 2 * value_69;
        if (notice_record_v1003[value_70 + 2] < value_64) {
            value_69 = value_65;
            value_68 = ((value_65 + value_68) >> 1) + 1;
            goto LABEL_393;
        }
        if (notice_record_v1003[value_70 + 2] > value_64) {
        LABEL_393:
            value_65 = value_69;
            if (value_68 >= value_69)
                goto LABEL_381;
            continue;
        }
        break;
    }
    value_71 = (uint32)notice_record_v1003[value_70 + 3];
    if (value_71 <= 0xFFFFE && *((uint8 *)notice_record_v1003 + value_71))
        text_42 = (char *)notice_record_v1003 + value_71;
LABEL_381:
    text_43 = s;
    text_44 = ", locked";
    if ((value_62 & 4) == 0)
        text_44 = &byte_a816a4;
    snprintf(s, 0x2Cu, "%s%s", text_42, text_44);
    if (value_61) {
        value_66 = strlen(s);
        snprintf(&s[value_66], 44 - value_66, ", team %u", *((uint8 *)pointer_1 + 2));
    }
LABEL_385:
    add_player_list_row(9, 5, 0, 3234893237LL, "My PvP state", text_43);
    add_player_list_row(9, 0, 24, 1097807148, "Ask the server", 0);
    value_67 = BYTE2(ymmword_4497820.m256_f32[5]);
    if (BYTE2(ymmword_4497820.m256_f32[5]) | ((char *)&online_status_text_v1003)[0]) {
        if (((char *)&online_status_text_v1003)[0]) {
            current_online_status_text_v1003_8 = online_status_text_v1003;
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 11 && BYTE2(ymmword_4497840.m256_f32[5]) == 3) {
            current_online_status_text_v1003_8 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 3 && last_online_menu_command_v1003 == 7) {
            current_online_status_text_v1003_8 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_4497820.m256_f32[5]) - 1) >= 0x17u)
                value_67 = 0;
            current_online_status_text_v1003_8 = (&online_client_pointer_a3a390)[value_67];
        }
        add_player_list_row(9, 5, 0, 2334953135LL, "Message", current_online_status_text_v1003_8);
        if (((char *)&online_status_text_v1003)[0] && has_player_list_header_v1003)
            BYTE2(player_list_rows_v1003[12 * (uint32)(uint8)has_player_list_header_v1003 + 6045]) = online_status_revision_v1003;
    }
    add_player_list_row(9, 6, 0, 0, "Players", 0);
    current_realtime_session_state_v1003 = realtime_session_state_v1003;
    value_72 = 0;
    while (2) {
        value_73 = clock_sample_table_v1003[5 * value_72 + 46497];
        if (!value_73 || value_73 == current_realtime_session_state_v1003)
            goto LABEL_414;
        snprintf(buffer_1, 0x2Cu, "%s", (char *)&clock_sample_table_v1003[5 * value_72 + 46499]);
        if (!BYTE3(clock_sample_table_v1003[5 * value_72 + 46497])) {
            strcpy(s, "?");
            goto LABEL_413;
        }
        value_74 = BYTE1(clock_sample_table_v1003[5 * value_72 + 46497]);
        if ((~value_74 & 0x30) != 0) {
            text_46 = "leaving passive";
            if ((value_74 & 8) == 0) {
                text_46 = "passive";
                if ((value_74 & 2) == 0) {
                    text_46 = "PvP on";
                    if ((value_74 & 1) == 0)
                        text_46 = "PvP off";
                }
            }
            value_77 = *text_46;
            if (*text_46) {
                pointer_4 = (uint8 *)(text_46 + 1);
                value_78 = -2128831035;
                do {
                    value_78 = 16777619 * (value_78 ^ value_77);
                    value_77 = *pointer_4++;
                } while (value_77);
                if (notice_display_mode_v1003 != 1)
                    goto LABEL_442;
            } else {
                value_78 = -2128831035;
                if (notice_display_mode_v1003 != 1)
                    goto LABEL_442;
            }
            value_80 = notice_record_v1003[0];
            if ((uint32)(notice_record_v1003[0] - 0x20000) >= 0xFFFE0001) {
                value_85 = 0;
                do {
                    value_86 = (value_80 + value_85) >> 1;
                    value_87 = 2 * value_86;
                    if (notice_record_v1003[value_87 + 2] < value_78) {
                        value_86 = value_80;
                        value_85 = ((value_80 + value_85) >> 1) + 1;
                    } else if (notice_record_v1003[value_87 + 2] <= value_78) {
                        value_88 = (uint32)notice_record_v1003[value_87 + 3];
                        if (value_88 <= 0xFFFFE && *((uint8 *)notice_record_v1003 + value_88))
                            text_46 = (char *)notice_record_v1003 + value_88;
                        break;
                    }
                    value_80 = value_86;
                } while (value_85 < value_86);
            }
        LABEL_442:
            snprintf(s, 0x2Cu, "%s", text_46);
            goto LABEL_413;
        }
        text_45 = "leaving passive";
        if ((value_74 & 8) == 0) {
            text_45 = "passive";
            if ((value_74 & 2) == 0) {
                text_45 = "PvP on";
                if ((value_74 & 1) == 0)
                    text_45 = "PvP off";
            }
        }
        value_75 = *text_45;
        if (*text_45) {
            pointer_3 = (uint8 *)(text_45 + 1);
            value_76 = -2128831035;
            do {
                value_76 = 16777619 * (value_76 ^ value_75);
                value_75 = *pointer_3++;
            } while (value_75);
            if (notice_display_mode_v1003 != 1)
                goto LABEL_439;
        } else {
            value_76 = -2128831035;
            if (notice_display_mode_v1003 != 1)
                goto LABEL_439;
        }
        value_79 = notice_record_v1003[0];
        if ((uint32)(notice_record_v1003[0] - 0x20000) < 0xFFFE0001)
            goto LABEL_439;
        value_81 = 0;
        while (2) {
            value_82 = (value_79 + value_81) >> 1;
            value_83 = 2 * value_82;
            if (notice_record_v1003[value_83 + 2] < value_76) {
                value_82 = value_79;
                value_81 = ((value_79 + value_81) >> 1) + 1;
                goto LABEL_445;
            }
            if (notice_record_v1003[value_83 + 2] > value_76) {
            LABEL_445:
                value_79 = value_82;
                if (value_81 >= value_82)
                    goto LABEL_439;
                continue;
            }
            break;
        }
        value_84 = (uint32)notice_record_v1003[value_83 + 3];
        if (value_84 <= 0xFFFFE && *((uint8 *)notice_record_v1003 + value_84))
            text_45 = (char *)notice_record_v1003 + value_84;
    LABEL_439:
        snprintf(s, 0x2Cu, "%s, team %u", text_45, BYTE2(clock_sample_table_v1003[5 * value_72 + 46497]));
    LABEL_413:
        add_player_list_row(9, 5, 0, 3715918249LL, buffer_1, s);
        current_realtime_session_state_v1003 = realtime_session_state_v1003;
    LABEL_414:
        if (++value_72 != 64)
            continue;
        break;
    }
    add_player_list_row(9, 6, 0, 0, "Server replies", 0);
    current_realtime_event_stage_v1003 = 3;
    if (realtime_event_stage_v1003 >= 4)
        current_realtime_event_stage_v1003 = realtime_event_stage_v1003;
    if ((int)(current_realtime_event_stage_v1003 - 3) < realtime_event_stage_v1003) {
        value_89 = current_realtime_event_stage_v1003 - 3LL;
        text_47 = (char *)0x924E7LL + (uint64)clock_sample_table_v1003 + 201 * current_realtime_event_stage_v1003;
        do {
            value_90 = strlen(text_47);
            text_48 = &byte_a816a4;
            if (value_90 >= 0x1E)
                text_48 = "...";
            snprintf(buffer_1, 0x2Cu, "%.29s%s", text_47, text_48);
            add_player_list_row(9, 5, 0, 3049956574LL, buffer_1, 0);
            ++value_89;
            text_47 += 201;
        } while (value_89 < realtime_event_stage_v1003);
    }
LABEL_468:
    text_49 = "Off";
    if ((uint32)online_session_status_v1003 != 2 || !LOW32(clock_sample_table_v1003[0]))
        goto LABEL_505;
    current_realtime_session_state_v1003_2 = realtime_session_state_v1003;
    value_91 = 0;
    value_92 = 0;
    current_realtime_session_state_v1003_3 = (uint8)realtime_session_state_v1003;
    do {
        value_94 = clock_sample_table_v1003[5 * value_92 + 46497];
        if (value_94) {
            current_realtime_session_state_v1003_4 = value_94;
            if (value_94 >= (uint8)current_realtime_session_state_v1003_3)
                current_realtime_session_state_v1003_4 = (uint8)current_realtime_session_state_v1003_3;
            current_realtime_session_state_v1003_3 = current_realtime_session_state_v1003_4;
            if (value_94 != current_realtime_session_state_v1003_2) {
                if ((uint32)value_91) {
                    value_95 = (int)value_91;
                    while (1) {
                        value_96 = (uint8)buffer_1[value_95 + 47];
                        if (LOW8(clock_sample_table_v1003[5 * value_96 + 46497]) <= value_94)
                            break;
                        s[value_95--] = value_96;
                        if (!value_95) {
                            LOW32(value_95) = 0;
                            break;
                        }
                    }
                    value_93 = (int)value_95;
                } else {
                    value_93 = 0;
                }
                value_91 = (uint32)(value_91 + 1);
                s[value_93] = value_92;
            }
        }
        ++value_92;
    } while (value_92 != 64);
    value_180 = value_91;
    if ((int)value_91 > 0) {
        value_97 = 0;
        value_179 = (uint32)value_180;
        do {
            value_98 = (uint8)s[value_97];
            text_50 = "host";
            current_realtime_session_state_v1003_5 = current_realtime_session_state_v1003_3;
            value_99 = -579049047;
            value_100 = clock_sample_table_v1003[5 * value_98 + 46497];
            if (value_100 == (uint8)current_realtime_session_state_v1003_3) {
                value_99 = 399400416;
            } else {
                format_player_distance_d7110((void *)value_100, buffer_1);
                text_50 = buffer_1;
            }
            add_player_list_row(10, 1, 11, value_99, &clock_sample_table_v1003[5 * value_98 + 46499], text_50);
            if (online_client_byte_51edc8e)
                BYTE3(player_list_rows_v1003[12 * (uint32)(uint8)online_client_byte_51edc8e + 6717]) = value_98 + 1;
            ++value_97;
            current_realtime_session_state_v1003_3 = current_realtime_session_state_v1003_5;
        } while (value_179 != value_97);
    }
    current_notice_setting_byte_v1003 = (uint8)notice_setting_byte_v1003;
    value_101 = (uint8)notice_setting_byte_v1003 - 1;
    if (value_101 >= 0x40 || (uint32)value_180 == 0) {
        text_49 = "Off";
        if ((uint32)value_180) {
        LABEL_504:
            text_52 = "They left";
            value_107 = 11;
            value_108 = 5;
            value_109 = 0;
            value_110 = 3715918249LL;
            goto LABEL_506;
        }
    LABEL_505:
        add_player_list_row(11, 5, 0, 3715918249LL, "No other players here yet", 0);
        value_107 = 10;
        value_108 = 5;
        value_109 = 0;
        value_110 = 3715918249LL;
        text_52 = "No other players here yet";
        goto LABEL_506;
    }
    text_49 = "Off";
    value_102 = 5LL * value_101;
    value_103 = clock_sample_table_v1003[5 * value_101 + 46497];
    if (!value_103 || value_103 == (uint8)realtime_session_state_v1003)
        goto LABEL_504;
    pointer_5 = &clock_sample_table_v1003[value_102 + 46497];
    current_online_page_notice_kind_v1003 = (uint8)online_page_notice_kind_v1003;
    if (online_page_notice_kind_v1003) {
        pointer_6 = &online_client_data_4f89d08;
        while (*pointer_6 != value_103) {
            pointer_6 += 168;
            if (!--current_online_page_notice_kind_v1003)
                goto LABEL_499;
        }
    } else {
    LABEL_499:
        pointer_6 = 0;
    }
    add_player_list_row(11, 6, 0, 0, pointer_5 + 2, 0);
    format_player_distance_d7110((void *)*(uint8 *)pointer_5, buffer_1);
    add_player_list_row(11, 0, (uint32)(current_notice_setting_byte_v1003 + 63), 3384586826LL, "Teleport to them", buffer_1);
    if (pointer_6 && pointer_6[15]) {
        value_104 = (uint32)(current_notice_setting_byte_v1003 + 127);
        value_105 = 0;
        value_106 = 2475073858LL;
        text_51 = 0;
    } else {
        text_51 = "Not in a car";
        value_105 = 5;
        value_104 = 0;
        value_106 = 320359723;
    }
    add_player_list_row(11, value_105, value_104, value_106, "Get into their car", text_51);
    text_52 = "Set a waypoint to them";
    value_107 = 11;
    value_108 = 0;
    value_110 = 399400416;
    value_109 = (uint32)(current_notice_setting_byte_v1003 + 191);
LABEL_506:
    add_player_list_row(value_107, value_108, value_109, value_110, text_52, 0);
    value_111 = BYTE2(ymmword_4497820.m256_f32[5]);
    text_53 = "On";
    if (BYTE2(ymmword_4497820.m256_f32[5]) | ((char *)&online_status_text_v1003)[0]) {
        if (((char *)&online_status_text_v1003)[0]) {
            current_online_status_text_v1003_9 = online_status_text_v1003;
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 11 && BYTE2(ymmword_4497840.m256_f32[5]) == 3) {
            current_online_status_text_v1003_9 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 3 && last_online_menu_command_v1003 == 7) {
            current_online_status_text_v1003_9 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_4497820.m256_f32[5]) - 1) >= 0x17u)
                value_111 = 0;
            current_online_status_text_v1003_9 = (&online_client_pointer_a3a390)[value_111];
        }
        add_player_list_row(11, 5, 0, 2334953135LL, "Message", current_online_status_text_v1003_9);
        if (((char *)&online_status_text_v1003)[0] && online_client_byte_51edc8f)
            BYTE2(player_list_rows_v1003[12 * (uint32)(uint8)online_client_byte_51edc8f + 7389]) = online_status_revision_v1003;
    }
    add_player_list_row(10, 5, 0, 320359723, "Spectate", "Admins only");
    if (!realtime_notification_count_v1003) {
        text_55 = "Host only";
        goto LABEL_530;
    }
    text_54 = "host only";
    if (notice_display_mode_v1003 != 1)
        goto LABEL_526;
    value_112 = notice_record_v1003[0];
    if ((uint32)(notice_record_v1003[0] - 0x20000) < 0xFFFE0001)
        goto LABEL_526;
    value_128 = 0;
    while (2) {
        value_129 = (value_112 + value_128) >> 1;
        value_130 = 2 * value_129;
        value_131 = notice_record_v1003[value_130 + 2];
        if (value_131 <= 0x5472810E) {
            value_129 = value_112;
            value_128 = ((value_112 + value_128) >> 1) + 1;
            goto LABEL_572;
        }
        if (value_131 != 1416790287) {
        LABEL_572:
            value_112 = value_129;
            if (value_128 >= value_129)
                goto LABEL_526;
            continue;
        }
        break;
    }
    value_132 = (uint32)notice_record_v1003[value_130 + 3];
    if (value_132 <= 0xFFFFE) {
        text_54 = "host only";
        if (*((uint8 *)notice_record_v1003 + value_132))
            text_54 = (char *)notice_record_v1003 + value_132;
    }
LABEL_526:
    snprintf(s, 0x2Cu, "%02u:%02u, %s", (uint16)realtime_session_seconds_v1003 / 0x3Cu, (uint16)realtime_session_seconds_v1003 % 0x3Cu,
             text_54);
    text_55 = "Host only";
    if (realtime_notification_count_v1003)
        text_55 = s;
LABEL_530:
    add_player_list_row(12, 5, 0, 4239529510LL, "Time of day", text_55);
    add_player_list_row(12, 5, 0, 1097807148, "Weather", "Host only");
    add_player_list_row(12, 5, 0, 4239529510LL, "Freeze time", "Host only");
    if (!BYTE1(realtime_room_flags_v1003))
        text_53 = "Off";
    value_113 = *text_53;
    if (*text_53) {
        pointer_7 = (uint8 *)(text_53 + 1);
        value_114 = -2128831035;
        do {
            value_114 = 16777619 * (value_114 ^ value_113);
            value_113 = *pointer_7++;
        } while (value_113);
    } else {
        value_114 = -2128831035;
    }
    text_56 = "host only";
    if (notice_display_mode_v1003 == 1) {
        value_115 = notice_record_v1003[0];
        if ((uint32)(notice_record_v1003[0] - 0x20000) >= 0xFFFE0001) {
            value_118 = 0;
            value_119 = notice_record_v1003[0];
            while (1) {
                value_120 = (value_119 + value_118) >> 1;
                value_121 = 2 * value_120;
                if (notice_record_v1003[value_121 + 2] < value_114) {
                    value_120 = value_119;
                    value_118 = ((value_119 + value_118) >> 1) + 1;
                } else if (notice_record_v1003[value_121 + 2] <= value_114) {
                    value_122 = (uint32)notice_record_v1003[value_121 + 3];
                    if (value_122 <= 0xFFFFE && *((uint8 *)notice_record_v1003 + value_122))
                        text_53 = (char *)notice_record_v1003 + value_122;
                LABEL_558:
                    value_123 = 0;
                    while (1) {
                        value_124 = (value_115 + value_123) >> 1;
                        value_125 = 2 * value_124;
                        value_126 = notice_record_v1003[value_125 + 2];
                        if (value_126 <= 0x5472810E) {
                            value_124 = value_115;
                            value_123 = ((value_115 + value_123) >> 1) + 1;
                        } else if (value_126 == 1416790287) {
                            value_127 = (uint32)notice_record_v1003[value_125 + 3];
                            if (value_127 <= 0xFFFFE) {
                                text_56 = "host only";
                                if (*((uint8 *)notice_record_v1003 + value_127))
                                    text_56 = (char *)notice_record_v1003 + value_127;
                            }
                            goto LABEL_539;
                        }
                        value_115 = value_124;
                        if (value_123 >= value_124)
                            goto LABEL_539;
                    }
                }
                value_119 = value_120;
                if (value_118 >= value_120)
                    goto LABEL_558;
            }
        }
    }
LABEL_539:
    text_57 = s;
    vector_1.m128i_i64[1] = 0;
    snprintf(s, 0x2Cu, "%s, %s", text_53, text_56);
    text_58 = s;
    if (!LOW32(clock_sample_table_v1003[0]))
        text_58 = "Host only";
    if ((uint32)online_session_status_v1003 != 2)
        text_58 = "Host only";
    add_player_list_row(12, 5, 0, 2475073858LL, "Traffic", text_58);
    if (!LOW32(clock_sample_table_v1003[0]))
        text_57 = "Host only";
    if ((uint32)online_session_status_v1003 != 2)
        text_57 = "Host only";
    add_player_list_row(12, 5, 0, 3234893237LL, "People on foot", text_57);
    value_117 = BYTE2(ymmword_4497820.m256_f32[5]);
    if (BYTE2(ymmword_4497820.m256_f32[5]) | ((char *)&online_status_text_v1003)[0]) {
        if (((char *)&online_status_text_v1003)[0]) {
            current_online_status_text_v1003_10 = online_status_text_v1003;
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 11 && BYTE2(ymmword_4497840.m256_f32[5]) == 3) {
            current_online_status_text_v1003_10 = "Join the GoodFeelings Discord first";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) == 3 && last_online_menu_command_v1003 == 7) {
            current_online_status_text_v1003_10 = "All public sessions are full";
        } else {
            if ((uint8)(BYTE2(ymmword_4497820.m256_f32[5]) - 1) >= 0x17u)
                value_117 = 0;
            current_online_status_text_v1003_10 = (&online_client_pointer_a3a390)[value_117];
        }
        add_player_list_row(13, 5, 0, 2334953135LL, "Message", current_online_status_text_v1003_10);
        if (((char *)&online_status_text_v1003)[0] && online_client_byte_51edc91)
            BYTE2(player_list_rows_v1003[12 * (uint32)(uint8)online_client_byte_51edc91 + 8733]) = online_status_revision_v1003;
    }
    if ((uint32)online_session_status_v1003 == 2 && LOW32(clock_sample_table_v1003[0])) {
        vector_1.m128i_i64[0] = (uint8)online_client_byte_4f50f80;
        value_133 = (uint8)online_client_byte_4f50fa8;
        vector_2.m128i_i64[0] = (uint8)online_client_byte_4f50fd0;
        value_134 = (uint8)online_client_byte_4f50ff8;
        vector_2.m128i_i64[1] = (uint8)online_client_byte_4f51020;
        vector_3.m128i_i64[0] = (uint8)online_client_byte_4f51048;
        vector_3.m128i_i64[1] = (uint8)online_client_byte_4f51070;
        vector_4 = v_pbroadcastb((Vec128)(uint8)realtime_session_state_v1003);
        vector_5 = v_pinsrb((Vec128)(uint8)realtime_player_table_v1003, vector_1, 1);
        vector_1.m128i_i64[0] = (uint8)online_client_byte_4f510c0;
        vector_6 = v_pinsrb(vector_5, *(Vec128 *)((char *)&vector_1 - 8), 2);
        value_135 = (uint8)online_client_byte_4f510e8;
        vector_7 = v_pinsrb(vector_6, vector_2, 3);
        vector_2.m128i_i64[0] = (uint8)online_client_byte_4f51110;
        vector_8 = v_pinsrb(vector_7, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_136 = (uint8)online_client_byte_4f51138;
        vector_9 = v_pinsrb(vector_8, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_10 = v_pinsrb((Vec128)(uint8)online_client_byte_4f51098, vector_1, 1);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_4f51160;
        vector_1.m128i_i64[0] = (uint8)online_client_byte_4f51200;
        vector_11 = v_pinsrb(vector_9, vector_3, 6);
        vector_12 = v_pinsrb(vector_10, *(Vec128 *)((char *)&vector_1 - 8), 2);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_4f51188;
        value_137 = (uint8)online_client_byte_4f51228;
        vector_13 = v_pinsrb(vector_12, vector_2, 3);
        vector_14 = v_pinsrb(vector_11, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_4f511b0;
        vector_2.m128i_i64[0] = (uint8)online_client_byte_4f51250;
        vector_15 = v_pinsrb(vector_13, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_138 = (uint8)online_client_byte_4f51278;
        vector_16 = v_pinsrb(vector_15, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_4f512a0;
        vector_17 = v_pinsrb(vector_16, vector_3, 6);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_4f512c8;
        vector_18 = v_pinsrb(vector_17, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_4f512f0;
        vector_19 = v_pinsrb((Vec128)(uint8)online_client_byte_4f511d8, vector_1, 1);
        vector_1.m128i_i64[0] = (uint8)online_client_byte_4f51340;
        vector_20 = v_pinsrb(vector_19, *(Vec128 *)((char *)&vector_1 - 8), 2);
        value_139 = (uint8)online_client_byte_4f51368;
        vector_21 = v_pinsrb(vector_20, vector_2, 3);
        vector_2.m128i_i64[0] = (uint8)online_client_byte_4f51390;
        vector_22 = v_pinsrb(vector_21, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_140 = (uint8)online_client_byte_4f513b8;
        vector_23 = v_pinsrb(vector_22, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_4f513e0;
        vector_24 = v_pinsrb(vector_23, vector_3, 6);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_4f51408;
        vector_25 = v_pinsrb(vector_24, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_4f51430;
        vector_26 = v_pinsrb((Vec128)(uint8)online_client_byte_4f51318, vector_1, 1);
        vector_1.m128i_i64[0] = (uint8)online_client_byte_4f51480;
        vector_27 = v_pinsrb(vector_26, *(Vec128 *)((char *)&vector_1 - 8), 2);
        value_141 = (uint8)online_client_byte_4f514a8;
        vector_28 = v_pinsrb(vector_27, vector_2, 3);
        vector_2.m128i_i64[0] = (uint8)online_client_byte_4f514d0;
        vector_29 = v_pinsrb(vector_28, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_142 = (uint8)online_client_byte_4f514f8;
        vector_30 = v_pinsrb(vector_29, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_4f51520;
        vector_31 = v_pinsrb(vector_30, vector_3, 6);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_4f51548;
        vector_32 = v_pinsrb(vector_31, *(Vec128 *)(&value_116 - 1), 7);
        vector_33 = v_pcmpeqb(vector_14, (Vec128)0);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_4f51570;
        wide_2 = *(uint128 *)&vector_33 | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_14, vector_4));
        vector_34 = v_pcmpeqd(vector_33, vector_33);
        vector_35 = v256_pmovzxbd((Vec128)(wide_2 ^ *(uint128 *)&vector_34));
        vector_36 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_18, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_18, vector_4))) ^
                     *(uint128 *)&vector_34));
        vector_37 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_25, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_25, vector_4))) ^
                     *(uint128 *)&vector_34));
        *(uint64 *)&wide_3 = vector_36.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_3 + 1) = vector_36.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_4 = vector_36.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_4 + 1) = vector_36.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_38.m256i_i8 = wide_3;
        *(uint128 *)&vector_38.m256i_u64[2] = wide_4;
        vector_39 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_32, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_32, vector_4))) ^
                     *(uint128 *)&vector_34));
        *(uint64 *)&wide_5 = vector_35.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_5 + 1) = vector_35.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_6 = vector_35.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_6 + 1) = vector_35.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_35.m256i_i8 = wide_5;
        *(uint128 *)&vector_35.m256i_u64[2] = wide_6;
        *(uint64 *)&wide_7 = vector_37.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_7 + 1) = vector_37.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_8 = vector_37.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_8 + 1) = vector_37.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_37.m256i_i8 = wide_7;
        *(uint128 *)&vector_37.m256i_u64[2] = wide_8;
        vector_40 = v_pinsrb((Vec128)(uint8)online_client_byte_4f51458, vector_1, 1);
        vector_1.m128i_i64[0] = (uint8)online_client_byte_4f515c0;
        vector_41 = v_pinsrb(vector_40, *(Vec128 *)((char *)&vector_1 - 8), 2);
        value_143 = (uint8)online_client_byte_4f515e8;
        *(uint64 *)&wide_9 = vector_39.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_9 + 1) = vector_39.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_10 = vector_39.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_10 + 1) = vector_39.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_39.m256i_i8 = wide_9;
        *(uint128 *)&vector_39.m256i_u64[2] = wide_10;
        vector_42 = v_pinsrb(vector_41, vector_2, 3);
        vector_2.m128i_i64[0] = (uint8)online_client_byte_4f51610;
        vector_43 = v_pinsrb(vector_42, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_144 = (uint8)online_client_byte_4f51638;
        vector_44 = v_pinsrb(vector_43, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_45 = v_pinsrb((Vec128)(uint8)online_client_byte_4f51598, vector_1, 1);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_4f51660;
        vector_1.m128i_i64[0] = (uint8)online_client_byte_4f51700;
        vector_46 = v_pinsrb(vector_44, vector_3, 6);
        vector_47 = v_pinsrb(vector_45, *(Vec128 *)((char *)&vector_1 - 8), 2);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_4f51688;
        value_145 = (uint8)online_client_byte_4f51728;
        vector_48 = v_pinsrb(vector_47, vector_2, 3);
        vector_49 = v_pinsrb(vector_46, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_4f516b0;
        vector_2.m128i_i64[0] = (uint8)online_client_byte_4f51750;
        vector_50 = v_pinsrb(vector_48, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_146 = (uint8)online_client_byte_4f51778;
        vector_51 = v_pinsrb(vector_50, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_52 = v_pinsrb((Vec128)(uint8)online_client_byte_4f516d8, vector_1, 1);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_4f517a0;
        vector_1.m128i_i64[0] = (uint8)online_client_byte_4f51840;
        vector_53 = v_pinsrb(vector_51, vector_3, 6);
        vector_54 = v_pinsrb(vector_52, *(Vec128 *)((char *)&vector_1 - 8), 2);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_4f517c8;
        value_147 = (uint8)online_client_byte_4f51868;
        vector_55 = v_pinsrb(vector_54, vector_2, 3);
        vector_56 = v_pinsrb(vector_53, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_4f517f0;
        vector_2.m128i_i64[0] = (uint8)online_client_byte_4f51890;
        vector_57 = v_pinsrb(vector_55, *(Vec128 *)((char *)&vector_2 - 8), 4);
        value_148 = (uint8)online_client_byte_4f518b8;
        vector_58 = v_pinsrb(vector_57, *(Vec128 *)((char *)&vector_2 + 8), 5);
        vector_2.m128i_i64[1] = (uint8)online_client_byte_4f518e0;
        vector_59 = v_pinsrb(vector_58, vector_3, 6);
        vector_3.m128i_i64[0] = (uint8)online_client_byte_4f51908;
        vector_60 = v_pinsrb(vector_59, *(Vec128 *)(&value_116 - 1), 7);
        vector_3.m128i_i64[1] = (uint8)online_client_byte_4f51930;
        vector_61 = v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb(v_pinsrb((Vec128)(uint8)online_client_byte_4f51818, vector_1, 1),
                                                                          *(Vec128 *)((char *)&vector_1 - 8), 2),
                                                                 vector_2, 3),
                                                        *(Vec128 *)((char *)&vector_2 - 8), 4),
                                               *(Vec128 *)((char *)&vector_2 + 8), 5),
                                      vector_3, 6),
                             *(Vec128 *)(&value_116 - 1), 7);
        vector_62 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_49, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_49, vector_4))) ^
                     *(uint128 *)&vector_34));
        vector_63 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_56, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_56, vector_4))) ^
                     *(uint128 *)&vector_34));
        vector_64 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_61, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_61, vector_4))) ^
                     *(uint128 *)&vector_34));
        *(uint64 *)&wide_11 = vector_62.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_11 + 1) = vector_62.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_12 = vector_62.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_12 + 1) = vector_62.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_62.m256i_i8 = wide_11;
        *(uint128 *)&vector_62.m256i_u64[2] = wide_12;
        *(uint64 *)&wide_13 = vector_63.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_13 + 1) = vector_63.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_14 = vector_63.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_14 + 1) = vector_63.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_63.m256i_i8 = wide_13;
        *(uint128 *)&vector_63.m256i_u64[2] = wide_14;
        *(uint64 *)&wide_15 = vector_64.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_15 + 1) = vector_64.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_16 = vector_64.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_16 + 1) = vector_64.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_64.m256i_i8 = wide_15;
        *(uint128 *)&vector_64.m256i_u64[2] = wide_16;
        vector_65 = v256_paddd(v256_paddd(vector_38, vector_63), v256_paddd(vector_35, vector_62));
        vector_66 = v256_pmovzxbd(
            (Vec128)((*(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_60, (Vec128)0)) | *(uint128 *)&PUT_DOWN(v_pcmpeqb(vector_60, vector_4))) ^
                     *(uint128 *)&vector_34));
        *(uint64 *)&wide_17 = vector_66.m256i_i64[0] & 0x100000001LL;
        *((uint64 *)&wide_17 + 1) = vector_66.m256i_i64[1] & 0x100000001LL;
        *(uint64 *)&wide_18 = vector_66.m256i_i64[2] & 0x100000001LL;
        *((uint64 *)&wide_18 + 1) = vector_66.m256i_i64[3] & 0x100000001LL;
        *(uint128 *)vector_66.m256i_i8 = wide_17;
        *(uint128 *)&vector_66.m256i_u64[2] = wide_18;
        vector_67 = v256_paddd(v256_paddd(vector_39, vector_64), v256_paddd(v256_paddd(vector_37, vector_66), vector_65));
        vector_68 = v_paddd(*(Vec128 *)vector_67.m256i_i8, *(Vec128 *)&vector_67.m256i_u64[2]);
        vector_69 = v_paddd(vector_68, v_pshufd(vector_68, 238));
        vector_1.m128i_i32[2] = v_paddd(vector_69, v_pshufd(vector_69, 85)).m128i_u32[0] + 1;
    }
    text_59 = "players";
    if (notice_display_mode_v1003 == 1) {
        value_149 = notice_record_v1003[0];
        if ((uint32)(notice_record_v1003[0] - 0x20000) >= 0xFFFE0001) {
            value_154 = 0;
            do {
                value_155 = (value_149 + value_154) >> 1;
                value_156 = 2 * value_155;
                value_157 = notice_record_v1003[value_156 + 2];
                if (value_157 <= 0xA90EAE08) {
                    value_155 = value_149;
                    value_154 = ((value_149 + value_154) >> 1) + 1;
                } else if (value_157 == -1458655735) {
                    value_158 = (uint32)notice_record_v1003[value_156 + 3];
                    if (value_158 <= 0xFFFFE) {
                        text_59 = "players";
                        if (*((uint8 *)notice_record_v1003 + value_158))
                            text_59 = (char *)notice_record_v1003 + value_158;
                    }
                    break;
                }
                value_149 = value_155;
            } while (value_154 < value_155);
        }
    }
    snprintf(s, 0x2Cu, "%d %s", vector_1.m128i_i32[2], text_59);
    add_player_list_row(13, 5, 0, 3715918249LL, "Session", s);
    value_150 = HIGH32(clock_sample_table_v1003[0]);
    if (HIGH32(clock_sample_table_v1003[0]) != 2)
        goto LABEL_597;
    text_60 = "Joined";
    if (notice_display_mode_v1003 != 1)
        goto LABEL_596;
    value_151 = notice_record_v1003[0];
    if ((uint32)(notice_record_v1003[0] - 0x20000) < 0xFFFE0001)
        goto LABEL_596;
    value_164 = 0;
    while (2) {
        value_165 = (value_151 + value_164) >> 1;
        value_166 = 2 * value_165;
        value_167 = notice_record_v1003[value_166 + 2];
        if (value_167 <= 0xF8F2B66F) {
            value_165 = value_151;
            value_164 = ((value_151 + value_164) >> 1) + 1;
            goto LABEL_648;
        }
        if (value_167 != -118311312) {
        LABEL_648:
            value_151 = value_165;
            if (value_164 >= value_165)
                goto LABEL_596;
            continue;
        }
        break;
    }
    value_168 = (uint32)notice_record_v1003[value_166 + 3];
    if (value_168 <= 0xFFFFE) {
        text_60 = "Joined";
        if (*((uint8 *)notice_record_v1003 + value_168))
            text_60 = (char *)notice_record_v1003 + value_168;
    }
LABEL_596:
    snprintf(s, 0x2Cu, "%s #%u", text_60, (uint8)realtime_session_state_v1003);
    value_150 = HIGH32(clock_sample_table_v1003[0]);
    text_61 = s;
    if (HIGH32(clock_sample_table_v1003[0]) != 2)
    LABEL_597:
        text_61 = (char *)online_client_data_b4be6c + online_client_data_b4be6c[value_150 % 5];
    add_player_list_row(13, 5, 0, 1097807148, "Sync", text_61);
    text_62 = "-";
    text_63 = "-";
    if (is_realtime_room_active_v1003) {
        vector_70 = v_subpd((Vec128)v_unpcklps((Vec128)(uint64)realtime_traffic_totals_v1003, (Vec128)(*(int128 *)0xAB6350LL)),
                            (Vec128)block_ab58e0);
        snprintf(s, 0x2Cu, "%.1f ms", (v_shufpd(vector_70, vector_70, 1).m128d_f64[0] + vector_70.m128d_f64[0]) / 1000.0);
        text_63 = "-";
        if (is_realtime_room_active_v1003)
            text_63 = s;
    }
    add_player_list_row(13, 5, 0, 4239529510LL, "Round trip", text_63);
    text_64 = s;
    snprintf(s, 0x2Cu, "%llu / %llu", realtime_event_totals_v1003, *((uint64 *)&realtime_event_totals_v1003 + 1));
    add_player_list_row(13, 5, 0, 2077545428, "States sent / snapshots", s);
    snprintf(s, 0x2Cu, "%llu / %llu", menu_event_totals_v1003, *((uint64 *)&menu_event_totals_v1003 + 1));
    add_player_list_row(13, 5, 0, 2077545428, "Events in / out", s);
    snprintf(s, 0x2Cu, "%llu, %u / %u", *(uint64 *)realtime_stats_v1003, realtime_dropped_event_count_v1003, online_client_int_35f94f4);
    add_player_list_row(13, 5, 0, 2334953135LL, "Rejected, dropped", s);
    snprintf(s, 0x2Cu, "%llu / %llu", *(uint64 *)ymmword_4F7AD60.m256_f32, online_client_long_4f7ad80);
    add_player_list_row(13, 5, 0, 2334953135LL, "Shots / hits dropped", s);
    text_65 = "-";
    if ((uint32)realtime_timing_stats_v1003) {
        snprintf(s, 0x2Cu, "%u / %u us, %u over", DWORD1(realtime_timing_stats_v1003), DWORD2(realtime_timing_stats_v1003),
                 HIGH32(realtime_timing_stats_v1003));
        text_65 = "-";
        if ((uint32)realtime_timing_stats_v1003)
            text_65 = s;
    }
    add_player_list_row(13, 5, 0, 4239529510LL, "Tick avg / max", text_65);
    if (has_realtime_warning_v1003) {
        text_66 = "Modules";
        text_67 = "%s 0x%02llx";
        if (online_client_long_4f8b318 == 1023) {
            text_66 = "All ok";
            text_67 = "%s";
        }
        value_152 = *text_66;
        if (*text_66) {
            pointer_8 = (uint8 *)(text_66 + 1);
            value_153 = -2128831035;
            do {
                value_153 = 16777619 * (value_153 ^ value_152);
                value_152 = *pointer_8++;
            } while (value_152);
            if (notice_display_mode_v1003 != 1)
                goto LABEL_623;
        LABEL_622:
            value_159 = notice_record_v1003[0];
            if ((uint32)(notice_record_v1003[0] - 0x20000) >= 0xFFFE0001) {
                value_161 = 0;
                do {
                    value_162 = (value_159 + value_161) >> 1;
                    value_163 = 2 * value_162;
                    if (notice_record_v1003[value_163 + 2] < value_153) {
                        value_162 = value_159;
                        value_161 = ((value_159 + value_161) >> 1) + 1;
                    } else if (notice_record_v1003[value_163 + 2] <= value_153) {
                        break;
                    }
                    value_159 = value_162;
                } while (value_161 < value_162);
            }
        } else {
            value_153 = -2128831035;
            if (notice_display_mode_v1003 == 1)
                goto LABEL_622;
        }
    LABEL_623:
        snprintf(s, 0x2Cu, text_67);
        text_62 = "-";
        if (has_realtime_warning_v1003)
            text_62 = s;
    }
    add_player_list_row(13, 5, 0, 2077545428, "Game checks", text_62);
    is_position_display_enabled_v1003_2 = is_position_display_enabled_v1003;
    current_has_own_position_v1003 = has_own_position_v1003;
    if (is_position_display_enabled_v1003 != 0 && has_own_position_v1003 != 0) {
        snprintf(s, 0x2Cu, "%.1f, %.1f, %.1f", *(double *)&own_position_xy_v1003, *((double *)&own_position_xy_v1003 + 1),
                 *(double *)&own_position_z_v1003);
        is_position_display_enabled_v1003_2 = is_position_display_enabled_v1003;
        current_has_own_position_v1003 = has_own_position_v1003;
    }
    if (!current_has_own_position_v1003)
        text_64 = "-";
    if (!is_position_display_enabled_v1003_2)
        text_64 = "-";
    add_player_list_row(13, 5, 0, 3234893237LL, "Position", text_64);
    add_player_list_row(13, 0, 25, 2077545428, "Write a log snapshot", 0);
    add_player_list_row(13, 5, 0, 320359723, "Save this position", "Main menu: Teleport");
    add_player_list_row(2, 6, 0, 0, "Versions", 0);
    add_player_list_row(2, 5, 0, 2077545428, "Client version", "1.3.7");
    add_player_list_row(2, 5, 0, 2077545428, "Protocol", "SERAPH-9");
    add_player_list_row(2, 5, 0, 2077545428, "Loader version", "2.0");
    read_menu_version_text_7ecb0(buffer_1);
    add_player_list_row(2, 5, 0, 2077545428, "Leonida menu version", buffer_1);
    add_player_list_row(2, 6, 0, 0, "Server", 0);
    if (is_online_enabled_v1003 && !is_online_key_missing_v1003) {
        if (is_online_connected_v1003 == 1) {
            text_49 = "Contacting...";
        } else if (is_online_connected_v1003 == 2) {
            text_49 = "Online";
        } else if (BYTE2(ymmword_4497820.m256_f32[5]) <= 0xCu &&
                   (value_160 = 4102, _bittest(&value_160, BYTE2(ymmword_4497820.m256_f32[5])))) {
            text_49 = "Offline";
        } else {
            text_49 = "Unknown";
        }
    }
    value_169 = *text_49;
    if (*text_49) {
        pointer_9 = (uint8 *)(text_49 + 1);
        value_170 = -2128831035;
        do {
            value_170 = 16777619 * (value_170 ^ value_169);
            value_169 = *pointer_9++;
        } while (value_169);
        if (notice_display_mode_v1003 != 1)
            goto LABEL_663;
    } else {
        value_170 = -2128831035;
        if (notice_display_mode_v1003 != 1)
            goto LABEL_663;
    }
    value_171 = notice_record_v1003[0];
    if ((uint32)(notice_record_v1003[0] - 0x20000) < 0xFFFE0001)
        goto LABEL_663;
    value_173 = 0;
    while (2) {
        value_174 = (value_171 + value_173) >> 1;
        value_175 = 2 * value_174;
        if (notice_record_v1003[value_175 + 2] < value_170) {
            value_174 = value_171;
            value_173 = ((value_171 + value_173) >> 1) + 1;
            goto LABEL_678;
        }
        if (notice_record_v1003[value_175 + 2] > value_170) {
        LABEL_678:
            value_171 = value_174;
            if (value_173 >= value_174)
                goto LABEL_663;
            continue;
        }
        break;
    }
    value_176 = (uint32)notice_record_v1003[value_175 + 3];
    if (value_176 <= 0xFFFFE && *((uint8 *)notice_record_v1003 + value_176))
        text_49 = (char *)notice_record_v1003 + value_176;
LABEL_663:
    value_172 = snprintf(s, 0x2Cu, "%s", text_49);
    if (is_online_connected_v1003 == 2 && (uint16)online_ping_ms_v1003 < 0xFFFEu)
        snprintf(&s[value_172], 44LL - value_172, ", %u ms", (uint16)online_ping_ms_v1003);
    add_player_list_row(2, 5, 0, 1097807148, "Server", s);
    text_68 = "Unknown";
    if (BYTE2(ymmword_4497820.m256_f32[5]) == 2)
        text_68 = "Newer than this loader";
    if (LOW8(ymmword_4497960.m256_f32[7]))
        text_68 = (char *)&ymmword_4497960.m256_f32[7];
    add_player_list_row(2, 5, 0, 2077545428, "Server version", text_68);
    current_online_server_flag_v1003 = 32;
    if ((uint8)online_server_flag_v1003)
        current_online_server_flag_v1003 = online_server_flag_v1003;
    snprintf(s, 0x2Cu, "%u", current_online_server_flag_v1003);
    add_player_list_row(2, 5, 0, 3715918249LL, "Max players", s);
    add_player_list_row(2, 5, 0, 320359723, "Your IP address", "hidden from other players");
    current_online_server_index_v1003 = (uint8)online_server_index_v1003;
    if ((uint8)online_server_index_v1003 >= 4u)
        current_online_server_index_v1003 = 0;
    if (is_online_connected_v1003 != 2)
        current_online_server_index_v1003 = 0;
    add_player_list_row(2, 5, 0, 1097807148, "Connection",
                        (char *)online_client_data_b4be30 + online_client_data_b4be30[current_online_server_index_v1003]);
    return add_player_list_row(2, 0, 8, 4239529510LL, "Check server", 0);
}

// Acts on a vi2gether command using state read from game memory and logs the outcome.
void handle_vi2gether_command(void *pointer_1, int arg_1, int64 arg_2, int64 arg_3) {
    int value_1, game_memory_direct, game_memory_direct_2, value_5, value_6;
    char current_online_menu_selected_id_v1003, value_4;
    uint64 value_2;
    bool value_3;
    int64 i;
    Vec256 vector_1, dest;
    void *pointer_2;
    uint8 buffer_1[384];
    uint32 buffer_2[9];

    if (!online_box_address_v1003)
        return;
    pointer_2 = (void *)(online_box_address_v1003 + 384);
    value_1 = arg_3;
    if (is_direct_memory_access_enabled_v1003) {
        if ((uint32)copy_game_memory_direct_944a0(pointer_2, (uint32)&value_5, 128, 0))
            return;
    } else if ((uint32)read_game_memory_81670((void *)(uint32)game_process_pid_v1003, (uint32)pointer_2, &value_5, 128)) {
        return;
    }
    value_6 = 0;
    memset(&vector_1, 0, sizeof(vector_1));
    memset(&dest, 0, sizeof(dest));
    LOW8(vector_1.m256_f32[0]) = (uint8)pointer_1;
    buffer_2[0] = value_5 | 1;
    current_online_menu_selected_id_v1003 = 8;
    if ((uint32)pointer_1 == 3)
        current_online_menu_selected_id_v1003 = online_menu_selected_id_v1003;
    BYTE1(vector_1.m256_f32[0]) = current_online_menu_selected_id_v1003;
    HIGH8(vector_1.m256_f32[0]) = value_1 > 0;
    *(uint64 *)&vector_1.m256_f32[1] = (uint32)arg_1 | 0x3347564C00000000LL;
    if (value_1 > 0) {
        value_2 = 16;
        if ((uint32)value_1 < 0x10)
            value_2 = (uint32)value_1;
        memcpy(&dest.m256_f32[5], (void *)arg_2, value_2);
    }
    if (!is_direct_memory_access_enabled_v1003) {
        if ((uint32)write_game_memory_83b50((void *)(uint32)game_process_pid_v1003, (int)online_box_address_v1003 + 384, buffer_2, 4))
            goto LABEL_14;
    LABEL_16:
        if (is_direct_memory_access_enabled_v1003)
            game_memory_direct = copy_game_memory_direct_944a0((void *)(online_box_address_v1003 + 388), (uint32)&vector_1, 68, 1);
        else
            game_memory_direct =
                write_game_memory_83b50((void *)(uint32)game_process_pid_v1003, (int)online_box_address_v1003 + 388, &vector_1, 68);
        ++buffer_2[0];
        value_3 = 1;
        if (!game_memory_direct) {
            if (is_direct_memory_access_enabled_v1003)
                game_memory_direct_2 = copy_game_memory_direct_944a0((void *)(online_box_address_v1003 + 384), (uint32)buffer_2, 4, 1);
            else
                game_memory_direct_2 =
                    write_game_memory_83b50((void *)(uint32)game_process_pid_v1003, (int)online_box_address_v1003 + 384, buffer_2, 4);
            value_3 = game_memory_direct_2 != 0;
        }
        goto LABEL_24;
    }
    if (!(uint32)copy_game_memory_direct_944a0((void *)(online_box_address_v1003 + 384), (uint32)buffer_2, 4, 1))
        goto LABEL_16;
LABEL_14:
    ++buffer_2[0];
    value_3 = 1;
LABEL_24:
    for (i = 0; i != 512; ++i)
        buffer_1[i] = 0;
    if (value_3) {
        online_status_revision_v1003 = 0;
        strcpy(online_status_text_v1003, "Game memory error, try again");
        log_printf_7eef0("vi2gether: %s", (char *)&online_client_block_aa9663);
        value_4 = 1;
        if (online_menu_revision_v1003 != -1)
            value_4 = online_menu_revision_v1003 + 1;
        online_menu_revision_v1003 = value_4;
        online_status_revision_v1003 = value_4;
    } else {
        last_online_menu_command_v1003 = (int)pointer_1;
        log_printf_7eef0("vi2gether: command %d (req %x)", (uint32)pointer_1, buffer_2[0]);
    }
}

extern Vec256 ymmword_35F94A0;

// Appends a two byte event with a header to the outgoing ring buffer and flushes it.
int64 queue_vi2gether_event(char arg_1, char arg_2) {
    int64 value_1, value_3, result, src;
    uint64 value_2, value_4;
    int16 value_5;
    uint8 buffer_1[2];

    buffer_1[0] = arg_1;
    buffer_1[1] = arg_2;
    value_5 = 0;
    src = 4325388;
    if ((uint32)(HIGH32(realtime_event_ring_positions_v1003) + realtime_event_ring_head_v1003 - realtime_event_ring_positions_v1003) >
        0xF) {
        value_1 = (uint32)realtime_event_ring_positions_v1003 & (realtime_event_ring_head_v1003 - 1);
        value_2 = (uint32)(realtime_event_ring_head_v1003 - value_1);
        if ((uint32)value_2 >= 8)
            value_2 = 8;
        memcpy((char *)realtime_event_ring_data_v1003 + value_1, &src, value_2);
        memcpy(realtime_event_ring_data_v1003, &buffer_1[value_2 - 8], (uint32)(8 - value_2));
        value_3 = ((uint32)realtime_event_ring_positions_v1003 + 8) & (uint32)(realtime_event_ring_head_v1003 - 1);
        value_4 = (uint32)(realtime_event_ring_head_v1003 - value_3);
        if ((uint32)value_4 >= 4)
            value_4 = 4;
        memcpy((char *)realtime_event_ring_data_v1003 + value_3, buffer_1, value_4);
        memcpy(realtime_event_ring_data_v1003, &buffer_1[value_4], (uint32)(4 - value_4));
        LOW32(realtime_event_ring_positions_v1003) = realtime_event_ring_positions_v1003 + 16;
        ++LOW32(ymmword_35F94A0.m256_f32[2]);
    } else {
        ++realtime_dropped_event_count_v1003;
    }
    LOW8(result) = flush_events_to_menu_cf680();
    return result;
}

// Probably: decides from mode and key whether talking is on and writes that flag to the game.
int64 update_voice_talk_state(void *pointer_1, int arg_1) {
    BOOL value_1;
    int64 result;
    void *pointer_2;
    uint8 buffer_1[17];

    if ((uint32)online_session_status_v1003 != 2)
        goto LABEL_6;
    if (data_35f964c) {
        if (data_35f964c == 1 && online_client_data_35f9650) {
            LOW8(value_1) = (uint64)pointer_1 < online_client_data_35f9658;
            goto LABEL_8;
        }
    LABEL_6:
        LOW8(value_1) = 0;
    LABEL_12:
        invite_cooldown_until_v1003 = 0;
        result = !value_1;
        goto LABEL_13;
    }
    value_1 = online_client_data_35f9650 == 0;
LABEL_8:
    buffer_1[0] = 0;
    if (!value_1 || arg_1 == 0)
        goto LABEL_12;
    if (voice_talk_record_v1003) {
        pointer_2 = (void *)(voice_talk_record_v1003 + 48734);
        if (is_direct_memory_access_enabled_v1003)
            copy_game_memory_direct_944a0(pointer_2, (uint32)buffer_1, 1, 0);
        else
            read_game_memory_81670((void *)(uint32)game_process_pid_v1003, (uint32)pointer_2, buffer_1, 1);
    }
    result = 0;
    invite_cooldown_until_v1003 = 0;
    if (buffer_1[0] && online_client_data_35f9660 + buffer_1[0] < session_member_count_v1003) {
        online_client_data_35f9660 += buffer_1[0];
        goto LABEL_15;
    }
LABEL_13:
    online_client_data_35f9660 = 0;
    if (data_35f964c == 1) {
        online_client_data_35f9650 = result;
    LABEL_15:
        online_client_data_35f9658 = (char *)pointer_1 + 8000;
        return result;
    }
    if (!(arg_1 | data_35f964c))
        LOW8(online_client_data_35f9650) = online_client_data_35f9650 ^ 1;
    return result;
}

// Adds a row with flags, value, name hash and text to one player's list, at most 56.
int add_player_list_row(int arg_1, char arg_2, char arg_3, int arg_4, const char *text, const char *text_2) {
    int result, value_6, value_13;
    uint64 value_1, value_12, value_17;
    uint32 value_2, value_8, value_9, value_10, value_14, value_15;
    int64 value_3, value_5, value_11, value_16;
    uint8 value_4, value_7;
    int64 *pointer_1;
    char *text_1;
    char *text_3;
    char *text_4;
    char *text_5;

    result = arg_1;
    value_1 = *((uint8 *)player_list_rows_v1003 + (uint32)arg_1);
    if (value_1 > 0x37)
        return result;
    *((uint8 *)player_list_rows_v1003 + (uint32)arg_1) = value_1 + 1;
    value_2 = -2128831035;
    pointer_1 = &player_list_rows_v1003[672 * (uint32)arg_1];
    value_3 = (uint32)(96 * value_1);
    *((uint8 *)pointer_1 + value_3 + 72) = arg_2;
    *((uint8 *)pointer_1 + value_3 + 73) = arg_3;
    *(uint32 *)((char *)pointer_1 + value_3 + 76) = arg_4;
    if (text) {
        value_4 = *text;
        if (*text) {
            text_1 = text + 1;
            do {
                value_2 = 16777619 * (value_2 ^ value_4);
                value_4 = *text_1++;
            } while (value_4);
        }
    }
    value_5 = (int64)pointer_1 + value_3 + 72;
    text_3 = (char *)pointer_1 + value_3 + 80;
    if (notice_display_mode_v1003 == 1) {
        value_6 = notice_record_v1003[0];
        if ((uint32)(notice_record_v1003[0] - 0x20000) >= 0xFFFE0001) {
            value_9 = 0;
            do {
                value_10 = (value_6 + value_9) >> 1;
                value_11 = 2 * value_10;
                if (notice_record_v1003[value_11 + 2] < value_2) {
                    value_10 = value_6;
                    value_9 = ((value_6 + value_9) >> 1) + 1;
                } else if (notice_record_v1003[value_11 + 2] <= value_2) {
                    value_12 = (uint32)notice_record_v1003[value_11 + 3];
                    if (value_12 <= 0xFFFFE && *((uint8 *)notice_record_v1003 + value_12))
                        text = (char *)notice_record_v1003 + value_12;
                    break;
                }
                value_6 = value_10;
            } while (value_9 < value_10);
        }
    }
    snprintf(text_3, 0x2Cu, "%s", text);
    text_4 = (char *)(value_5 + 52);
    if (!text_2) {
        text_2 = &byte_a816a4;
        return snprintf(text_4, 0x2Cu, "%s", text_2);
    }
    value_7 = *text_2;
    if (*text_2) {
        text_5 = text_2 + 1;
        value_8 = -2128831035;
        do {
            value_8 = 16777619 * (value_8 ^ value_7);
            value_7 = *text_5++;
        } while (value_7);
        if (notice_display_mode_v1003 != 1)
            return snprintf(text_4, 0x2Cu, "%s", text_2);
    } else {
        value_8 = -2128831035;
        if (notice_display_mode_v1003 != 1)
            return snprintf(text_4, 0x2Cu, "%s", text_2);
    }
    value_13 = notice_record_v1003[0];
    if ((uint32)(notice_record_v1003[0] - 0x20000) < 0xFFFE0001)
        return snprintf(text_4, 0x2Cu, "%s", text_2);
    value_14 = 0;
    while (1) {
        value_15 = (value_13 + value_14) >> 1;
        value_16 = 2 * value_15;
        if (notice_record_v1003[value_16 + 2] >= value_8)
            break;
        value_15 = value_13;
        value_14 = ((value_13 + value_14) >> 1) + 1;
    LABEL_29:
        value_13 = value_15;
        if (value_14 >= value_15)
            return snprintf(text_4, 0x2Cu, "%s", text_2);
    }
    if (notice_record_v1003[value_16 + 2] > value_8)
        goto LABEL_29;
    value_17 = (uint32)notice_record_v1003[value_16 + 3];
    if (value_17 <= 0xFFFFE) {
        if (*((uint8 *)notice_record_v1003 + value_17))
            text_2 = (char *)notice_record_v1003 + value_17;
    }
    return snprintf(text_4, 0x2Cu, "%s", text_2);
}

// Formats the distance to a player as metres or kilometres.
char *format_player_distance_d7110(void *pointer_1, int64 text) {
    int64 current_online_page_notice_kind_v1003, current_realtime_marker_count_v1003;
    char value_1;
    double amount_1, amount_2;
    double *pointer_2;
    float *realtime_marker_positions_v1003_2;

    current_online_page_notice_kind_v1003 = (uint8)online_page_notice_kind_v1003;
    if (online_page_notice_kind_v1003) {
        pointer_2 = (double *)&online_client_data_4f89d08;
        realtime_marker_positions_v1003_2 = 0;
        while (*(uint8 *)pointer_2 != (uint8)pointer_1) {
            pointer_2 += 21;
            if (!--current_online_page_notice_kind_v1003)
                goto LABEL_5;
        }
        value_1 = 1;
    } else {
    LABEL_5:
        current_realtime_marker_count_v1003 = (uint8)realtime_marker_count_v1003;
        if (realtime_marker_count_v1003) {
            realtime_marker_positions_v1003_2 = (float *)&realtime_marker_positions_v1003;
            while (*(uint8 *)realtime_marker_positions_v1003_2 != (uint8)pointer_1) {
                realtime_marker_positions_v1003_2 += 6;
                if (!--current_realtime_marker_count_v1003)
                    goto LABEL_9;
            }
            value_1 = 0;
            pointer_2 = 0;
        } else {
        LABEL_9:
            value_1 = 0;
            pointer_2 = 0;
            realtime_marker_positions_v1003_2 = 0;
        }
    }
    *(uint8 *)text = 0;
    if (((realtime_marker_positions_v1003_2 == 0) & (uint8)~value_1) == 0 && is_position_display_enabled_v1003 && has_own_position_v1003) {
        if (value_1) {
            amount_1 = pointer_2[7];
            amount_2 = (pointer_2[6] - *((double *)&own_position_xy_v1003 + 1)) * (pointer_2[6] - *((double *)&own_position_xy_v1003 + 1)) +
                       (pointer_2[5] - *(double *)&own_position_xy_v1003) * (pointer_2[5] - *(double *)&own_position_xy_v1003) + 0.0;
        } else {
            amount_2 = (realtime_marker_positions_v1003_2[3] - *((double *)&own_position_xy_v1003 + 1)) *
                           (realtime_marker_positions_v1003_2[3] - *((double *)&own_position_xy_v1003 + 1)) +
                       (realtime_marker_positions_v1003_2[2] - *(double *)&own_position_xy_v1003) *
                           (realtime_marker_positions_v1003_2[2] - *(double *)&own_position_xy_v1003) +
                       0.0;
            amount_1 = realtime_marker_positions_v1003_2[4];
        }
        if (sqrt((amount_1 - *(double *)&own_position_z_v1003) * (amount_1 - *(double *)&own_position_z_v1003) + amount_2) >= 1000.0)
            snprintf((char *)text, 0x2Cu, "%.1f km");
        else
            snprintf((char *)text, 0x2Cu, "%.0f m");
    }
    return (char *)text;
}

// Thread that downloads players' avatar pictures, several per request or one by one.
void *fetch_player_avatars_thread() {
    int64 value_1, value_6, value_8, download_url_body_2, download_url_body_3, decode_picture_file_2, value_12, decode_picture_file_3,
        decode_picture_file_4, value_16;
    uint32 value_2;
    int value_3, value_4, value_5, value_7, value_9, value_10, value_11, value_14;
    bool value_13, value_15;
    char *text;
    char *download_url_body_4;
    char *text_1;
    char value_17; // cl OVERLAPPED
    uint64 value_18;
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
    int value_26;

    value_23 = 0;
    value_24 = 0;
    malloc_thunk_2 = (void *)malloc_thunk(0x4000);
    if (malloc_thunk_2) {
        while (1) {
            clock_gettime(4, tp);
            value_20 = 1000LL * *(uint64 *)tp + *(uint64 *)&tp[8] / 0xF4240uLL;
            pthread_mutex_lock(&online_state_lock_v1003);
            value_1 = 0;
            value_2 = 0;
            do {
                value_3 = 0;
                if (*(uint16 *)((char *)&online_state_lock_v1003 + value_1 + 96) && *((uint8 *)&online_state_lock_v1003 + value_1 + 116) &&
                    !*((uint8 *)&online_state_lock_v1003 + value_1 + 99) &&
                    value_20 >= *(uint64 *)((char *)&online_state_lock_v1003 + value_1 + 136)) {
                    value_3 = *((uint8 *)&online_state_lock_v1003 + value_1 + 100) == 0;
                }
                value_2 += value_3;
                value_1 += 16448;
            } while (value_1 != 526336);
            if (value_2 < 3 || (uint32)avatar_download_hold_v1003)
                break;
            value_4 = 0;
            value_5 = 32;
            value_6 = 0;
            strcpy((char *)buffer_1, "https://v2g.goodfeelings.cc/avs/");
            do {
                if (*(uint16 *)((char *)&online_state_lock_v1003 + value_6 + 96) && *((uint8 *)&online_state_lock_v1003 + value_6 + 116) &&
                    !*((uint8 *)&online_state_lock_v1003 + value_6 + 99) &&
                    value_20 >= *(uint64 *)((char *)&online_state_lock_v1003 + value_6 + 136) &&
                    !*((uint8 *)&online_state_lock_v1003 + value_6 + 100)) {
                    value_7 = value_4 + 1;
                    text = ".";
                    *((uint8 *)&online_state_lock_v1003 + value_6 + 99) = 3;
                    if (!value_4)
                        text = &byte_a816a4;
                    value_5 += snprintf((char *)buffer_1 + value_5, 449LL - value_5, "%s%s", text,
                                        (char *)&online_state_lock_v1003 + value_6 + 116, 2.057594829120962e-81);
                    value_4 = value_7;
                }
                value_6 += 16448;
            } while (value_6 != 526336);
            pthread_mutex_unlock(&online_state_lock_v1003);
            download_url_body_4 = (char *)download_url_body(buffer_1, 0x100000, &value_22, &value_19);
            value_26 = 0;
            ptr_ = download_url_body_4;
            value_25 = value_22;
            if (download_url_body_4 != 0 && value_22 >= 17) {
                value_10 = value_25;
                value_11 = 0;
                value_26 = 0;
                do {
                    value_12 = *(uint32 *)&download_url_body_4[value_11 + 12];
                    *(uint32 *)tp = 0;
                    value_21 = 0;
                    if ((uint32)value_12 > value_10 - 16)
                        break;
                    text_1 = &download_url_body_4[value_11];
                    decode_picture_file_3 = decode_picture_file_9a310(text_1 + 16, value_12, tp, &value_21, buffer_3);
                    decode_picture_file_4 = decode_picture_file_3;
                    if (decode_picture_file_3) {
                        store_player_avatar_d7980(text_1, decode_picture_file_3, *(uint32 *)tp, value_21, malloc_thunk_2);
                        ++value_26;
                    }
                    free_thunk(decode_picture_file_4);
                    download_url_body_4 = (char *)ptr_;
                    value_11 += value_12 + 16;
                    value_10 = value_25 - value_11;
                } while (value_25 - value_11 > 16);
            }
            pthread_mutex_lock(&online_state_lock_v1003);
            if (download_url_body_4 || (uint32)(value_19 - 400) >= 0x64) {
                value_13 = (uint32)avatar_download_hold_v1003 != 0;
            } else {
                value_13 = 1;
                LOW32(avatar_download_hold_v1003) = 1;
            }
            value_14 = HIGH32(avatar_download_hold_v1003) + 1;
            if (value_13)
                value_14 = 0;
            if (download_url_body_4)
                value_14 = 0;
            value_15 = download_url_body_4 != 0;
            value_16 = 0;
            HIGH32(avatar_download_hold_v1003) = value_14;
            do {
                if (*((uint8 *)&online_state_lock_v1003 + value_16 + 99) == 3) {
                    *((uint8 *)&online_state_lock_v1003 + value_16 + 99) = 0;
                    *((uint8 *)&online_state_lock_v1003 + value_16 + 100) = value_15;
                    if (value_14) {
                        clock_gettime(4, tp);
                        *(uint128 *)(&value_17 - 8) = 0x431BDE82D7B634DBuLL;
                        value_14 = HIGH32(avatar_download_hold_v1003);
                        if (HIGH_INT32(avatar_download_hold_v1003) < 6)
                            value_17 = BYTE4(avatar_download_hold_v1003);
                        value_18 = *(uint64 *)&tp[8] / 0xF4240uLL + 1000LL * *(uint64 *)tp + (500LL << value_17);
                    } else {
                        value_14 = 0;
                        value_18 = 0;
                    }
                    *(uint64 *)((char *)&online_state_lock_v1003 + value_16 + 136) = value_18;
                }
                value_16 += 16448;
            } while (value_16 != 526336);
            pthread_mutex_unlock(&online_state_lock_v1003);
            if (HIGH_INT32(avatar_download_hold_v1003) < 4) {
                clock_gettime(4, tp);
                log_printf_7eef0("vi2gether: %d of %d pictures with one request, %d KB in %d ms%s");
            }
            free_thunk(ptr_);
        LABEL_59:
            value_23 = 0;
            value_24 = 0;
        }
        pthread_mutex_unlock(&online_state_lock_v1003);
        pthread_mutex_lock(&online_state_lock_v1003);
        value_8 = 0;
        while (1) {
            clock_gettime(4, buffer_1);
            if (*(uint16 *)((char *)&online_state_lock_v1003 + value_8 + 96)) {
                if (*((uint8 *)&online_state_lock_v1003 + value_8 + 116) && !*((uint8 *)&online_state_lock_v1003 + value_8 + 99) &&
                    1000LL * *(uint64 *)buffer_1[0].m256_f32 + *(uint64 *)&buffer_1[0].m256_f32[2] / 0xF4240uLL >=
                        *(uint64 *)((char *)&online_state_lock_v1003 + value_8 + 136)) {
                    break;
                }
            }
            value_8 += 16448;
            if (value_8 == 526336)
                goto LABEL_61;
        }
        *((uint8 *)&online_state_lock_v1003 + value_8 + 99) = 1;
        snprintf(s, 0x50u, "%s%s.png", "https://v2g.goodfeelings.cc/av/", (char *)&online_state_lock_v1003 + value_8 + 116);
        pthread_mutex_unlock(&online_state_lock_v1003);
        download_url_body_2 = download_url_body(s, 0x80000, buffer_1, tp);
        download_url_body_3 = download_url_body_2;
        if (download_url_body_2) {
            decode_picture_file_2 =
                decode_picture_file_9a310(download_url_body_2, LOW_INT32(buffer_1[0].m256_f32[0]), &value_23, &value_24, &value_22);
            if (decode_picture_file_2) {
            LABEL_32:
                free_thunk(download_url_body_3);
                store_player_avatar_d7980(buffer_2, decode_picture_file_2, value_23, value_24, malloc_thunk_2);
                free_thunk(decode_picture_file_2);
                goto LABEL_59;
            }
            value_9 = online_client_int_52002d4++;
            if (value_9 <= 19)
                log_printf_7eef0("vi2gether: avatar not decoded (%d bytes, error %d)");
        }
        decode_picture_file_2 = 0;
        goto LABEL_32;
    }
    pthread_mutex_lock(&online_state_lock_v1003);
LABEL_61:
    --online_client_data_35f9648;
    pthread_mutex_unlock(&online_state_lock_v1003);
    free_thunk(malloc_thunk_2);
    return 0;
}

extern Vec256 ymmword_52002F8;
extern Vec256 ymmword_52002D8;

// Probably: moves the record with the given key to the front of a short recent list.
int64 touch_recent_player_record(int64 arg_1) {
    int64 value_1, value_2, result, value_3;
    int128 wide_1;
    float *pointer_1;

    value_1 = arg_1;
    value_3 = 0;
    wide_1 = 0u;
    if (LOW32(ymmword_52002D8.m256_f32[1])) {
        pointer_1 = &ymmword_52002D8.m256_f32[2];
        value_2 = 0;
        do {
            if (*(uint64 *)pointer_1 == arg_1) {
                value_1 = *(uint64 *)pointer_1;
                value_3 = *((uint64 *)pointer_1 + 3);
                wide_1 = AT(uint128, pointer_1, 2);
                goto LABEL_10;
            }
            ++value_2;
            pointer_1 += 8;
        } while (LOW32(ymmword_52002D8.m256_f32[1]) != value_2);
        *(float *)&value_2 = ymmword_52002D8.m256_f32[1];
        if (LOW32(ymmword_52002D8.m256_f32[1]) <= 7)
            goto LABEL_8;
        LOW32(value_2) = LOW32(ymmword_52002D8.m256_f32[1]) - 1;
    } else {
        LOW32(value_2) = 0;
    LABEL_8:
        ++LOW32(ymmword_52002D8.m256_f32[1]);
    }
LABEL_10:
    memmove(&ymmword_52002F8.m256_f32[2], &ymmword_52002D8.m256_f32[2], 32LL * (uint32)value_2);
    result = value_3;
    *(uint64 *)&ymmword_52002D8.m256_f32[2] = value_1;
    *(uint64 *)ymmword_52002F8.m256_f32 = value_3;
    *(uint128 *)&ymmword_52002D8.m256_f32[4] = wide_1;
    return result;
}

// Thread that downloads, decodes and publishes one avatar picture.
void *fetch_own_avatar_thread(void *pointer_1) {
    int64 download_url_body_2, download_url_body_3, decode_picture_file_2, value_2, value_4, value_5, value_7, value_9;
    int value_1, value_6, value_11, value_12;
    uint32 value_3, value_8, value_10, value_13;
    char *current_own_avatar_pixels_v1003;
    uint8 buffer_1[4];
    void *pointer_2;
    uint32 buffer_2[11];

    value_13 = 0;
    buffer_2[0] = 0;
    download_url_body_2 = download_url_body(&block_4ef4cb4, 0x80000, &value_11, buffer_1);
    download_url_body_3 = download_url_body_2;
    if (!download_url_body_2)
        goto LABEL_5;
    decode_picture_file_2 = decode_picture_file_9a310(download_url_body_2, value_11, &value_13, buffer_2, &value_12);
    if (decode_picture_file_2)
        goto LABEL_6;
    value_1 = online_client_int_52002d4++;
    if (value_1 <= 19) {
        decode_picture_file_2 = 0;
        log_printf_7eef0("vi2gether: avatar not decoded (%d bytes, error %d)");
    } else {
    LABEL_5:
        decode_picture_file_2 = 0;
    }
LABEL_6:
    free_thunk(download_url_body_3);
    if (decode_picture_file_2 != 0 && (int)value_13 > 0 && (int)buffer_2[0] > 0) {
        value_2 = value_13;
        value_3 = buffer_2[0];
        value_4 = 128;
        current_own_avatar_pixels_v1003 = (char *)&own_avatar_pixels_v1003;
        pointer_2 = pointer_1;
        if (value_13 < buffer_2[0])
            value_3 = value_13;
        if (value_3 < 0x80)
            value_4 = value_3;
        value_5 = 0;
        value_6 = (int)(buffer_2[0] - value_3) / 2;
        value_7 = (int)(value_13 - value_3) / 2;
        do {
            value_8 = 0;
            value_9 = 0;
            do {
                value_10 = value_8;
                value_8 += value_3;
                *(uint32 *)&current_own_avatar_pixels_v1003[4 * value_9++] =
                    *(uint32 *)(decode_picture_file_2 +
                                4 * (value_7 + value_2 * (int)(value_6 + (uint32)value_5 * value_3 / (uint32)value_4) +
                                     value_10 / (uint32)value_4));
            } while (value_4 != value_9);
            ++value_5;
            current_own_avatar_pixels_v1003 += (uint32)(4 * value_4);
        } while (value_5 != value_4);
        round_avatar_corners(&own_avatar_pixels_v1003, value_4);
        pthread_mutex_lock(&avatar_picture_lock_v1003);
        if ((uint32)avatar_request_serial_v1003 == (uint32)pointer_2) {
            memcpy(&account_avatar_pixels_v1003, &own_avatar_pixels_v1003, 4 * value_4 * value_4);
            data_35e86b8 = value_4;
            ++data_35e86b0;
        }
        pthread_mutex_unlock(&avatar_picture_lock_v1003);
        log_printf_7eef0("vi2gether: avatar %dx%d");
    }
    free_thunk(decode_picture_file_2);
    is_avatar_thread_busy_v1003 = 0;
    return 0;
}
