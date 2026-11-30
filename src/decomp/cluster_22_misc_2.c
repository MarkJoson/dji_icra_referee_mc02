/* Cluster: misc_2
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00426960_prepare_work_mode BYTES=2755 SHA256=5bd27ad819251b6b6ac575988491f738ffe03d74e2b082b6b7a5750d03209ec0 ===== */
/* 00426960 prepare_work_mode */

void prepare_work_mode(void)

{
  /* wave 2: work_area is the module count then the area/SSID level used for setup. */
  int scratch_ret;
  undefined4 work_area;
  
  RobotState_SetArea();
  scratch_ret = RobotState_GetArea();
  if (((((scratch_ret != 1) && (scratch_ret = RobotState_GetArea(), scratch_ret != 2)) &&
       (scratch_ret = RobotState_GetArea(), scratch_ret != 3)) &&
      ((scratch_ret = RobotState_GetArea(), scratch_ret != 4 && (scratch_ret = RobotState_GetArea(), scratch_ret != 5)))) &&
     ((scratch_ret = RobotState_GetArea(), scratch_ret != 6 && (scratch_ret = RobotState_GetArea(), scratch_ret != 7))))
  goto LAB_00426bb4;
  scratch_ret = sysparam_get_fun_en(1);
  if ((scratch_ret != 1) || (scratch_ret = sysparam_get_fun_en(0), scratch_ret != 0)) {
    sysparam_set_fun_en(1,1);
    sysparam_set_fun_en(0,0);
    sysparam_save();
  }
  scratch_ret = RobotState_GetArea();
  if (scratch_ret == 1) {
    UI_EnterGameArea();
    sysparam_set_remember_ssid("uNkNoWn1297nxiFwp2Lk");
    sysparam_save();
    work_area = RobotCfgTab_GetModuleNum();
    RobotState_ModuleInUseUpdate(work_area);
    scratch_ret = WIFI_GetSetupSsidType();
    work_area = 1;
    if (scratch_ret != 1) goto LAB_00426b1c;
    goto LAB_00426b9c;
  }
  scratch_ret = RobotState_GetArea();
  if (scratch_ret == 2) {
    scratch_ret = WIFI_GetSetupSsidType();
joined_r0x00426aec:
    work_area = 2;
    if (scratch_ret != 2) {
LAB_00426b1c:
      WIFI_ConnToSsidType(work_area);
    }
  }
  else {
    scratch_ret = RobotState_GetArea();
    if (scratch_ret == 3) {
      scratch_ret = WIFI_GetSetupSsidType();
      goto joined_r0x00426aec;
    }
    scratch_ret = RobotState_GetArea();
    if (scratch_ret == 4) {
      scratch_ret = WIFI_GetSetupSsidType();
      work_area = 3;
      if (scratch_ret == 3) goto LAB_00426b9c;
      goto LAB_00426b1c;
    }
    scratch_ret = RobotState_GetArea();
    if ((scratch_ret == 5) || (scratch_ret = RobotState_GetArea(), scratch_ret == 6)) {
      scratch_ret = WIFI_GetSetupSsidType();
      work_area = 4;
      if (scratch_ret != 4) goto LAB_00426b1c;
    }
    else {
      scratch_ret = RobotState_GetArea();
      if ((scratch_ret == 7) && (scratch_ret = WIFI_GetSetupSsidType(), scratch_ret != 5)) {
        work_area = sysparam_get_remember_ssid();
        WIFI_ConnToCostomerSsid(work_area);
      }
    }
  }
LAB_00426b9c:
  scratch_ret = sysparam_get_fun_en(1);
  if (scratch_ret != 0) {
    camera_update_channel();
  }
LAB_00426bb4:
  scratch_ret = RobotState_GetArea();
  if (scratch_ret == 8) {
    WIFI_ConnToSsidType(0);
    scratch_ret = sysparam_get_fun_en(1);
    if (scratch_ret != 0) {
      camera_update_channel();
      return;
    }
  }
  return;
}



/* ===== UNIT END 00426960_prepare_work_mode ===== */
/* ===== UNIT BEGIN 0042706c_enter_offline_mode BYTES=1167 SHA256=06c7aaa86c1e2959d9b3662222bc7944278c9bee65d20a48dd46d85ad6fb47df ===== */
/* 0042706c enter_offline_mode */

void enter_offline_mode(void)

{
  /* wave 2: p_health_cfg points at the health config; cfg_value holds fetched limits. */
  int area_or_cfg;
  undefined4 cfg_value;
  short_u *p_health_cfg;
  
  area_or_cfg = RobotState_GetArea();
  if (area_or_cfg == 1) {
    return;
  }
  area_or_cfg = WIFI_GetSetupSsidType();
  if (area_or_cfg != 0) {
    WIFI_ConnToSsidType(0);
  }
  cfg_value = sysparam_get_robottype();
  RobotCfgTab_Load(cfg_value);
  cfg_value = RobotCfgTab_GetModuleNum();
  RobotState_ModuleInUseUpdate(cfg_value);
  p_health_cfg = (short_u *)RobotCfgTab_GetHealthCalc();
  GameState_SetCurHP((int)*p_health_cfg);
  area_or_cfg = RobotCfgTab_GetHealthCalc();
  GameState_SetMaxHP((int)*(short_u *)(area_or_cfg + 2));
  area_or_cfg = RobotCfgTab_GetHeatLimit(0);
  cfg_value = __floatunsisf(*(undefined2 *)(area_or_cfg + 0x11));
  GameState_SetShootHeatCD(0,cfg_value);
  area_or_cfg = RobotCfgTab_GetHeatLimit(1);
  cfg_value = __floatunsisf(*(undefined2 *)(area_or_cfg + 0x11));
  GameState_SetShootHeatCD(1,cfg_value);
  GameState_SetLevel(1);
  RobotState_SetArea(0);
  module_mon_apply_work_mode(1);
  return;
}



/* ===== UNIT END 0042706c_enter_offline_mode ===== */
/* ===== UNIT BEGIN 00427d80_enter_kick_out_mode BYTES=394 SHA256=35e8343967d34c8f646f8b46038162d8a6442b702d8ab1a302996f94b71d63a8 ===== */
/* 00427d80 enter_kick_out_mode */

void enter_kick_out_mode(void)

{
  kick_out_mode_stach = RobotState_GetArea();
  module_mon_send_kick_out_state(3);
  if (kick_out_mode_stach != '\x01') {
    event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
    g_kick_out_mode_active = 1;
    event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
  }
  prepare_work_mode(8);
  return;
}



/* ===== UNIT END 00427d80_enter_kick_out_mode ===== */
/* ===== UNIT BEGIN 00427df0_leave_kick_out_mode BYTES=402 SHA256=259b89052cbbc121461282a048b59b126f2ae17bc9d06ccb6b8fb89c8f6eb128 ===== */
/* 00427df0 leave_kick_out_mode */

void leave_kick_out_mode(void)

{
  module_mon_send_kick_out_state(1);
  if (kick_out_mode_stach != '\x01') {
    event_subscribe(&g_module_mon_event_subscriber,0x1600,0x19,1,mon_game_status_cb);
    g_kick_out_mode_active = 0;
    event_subscribe(&g_module_mon_event_subscriber,0x20000003,4,1,ir_cmd_cb);
  }
  prepare_work_mode(kick_out_mode_stach);
  return;
}



/* ===== UNIT END 00427df0_leave_kick_out_mode ===== */
/* ===== UNIT BEGIN 00428ad0_serv_listen BYTES=1155 SHA256=3228214f27e0fbdec5fd705195ae0e0b723b957f67f12530859f8f9cc92ff041 ===== */
/* 00428ad0 serv_listen */
#define k_sockaddr_un_len 0x6e
#define k_sock_path_max 0x6c

int serv_listen(char *sock_path,int backlog)

{
  size_t path_len;
  int_u *p_errno;
  int sock_fd;
  int ret;
  int saved_errno;
  unsigned char __pad16[16]; unsigned char __frame[120];
#define bind_addr (*( sockaddr (*)[7] )( __frame + 0 ))
  path_len = strlen(sock_path);
  if (path_len < k_sock_path_max) {
    sock_fd = socket(1,2,0);
    if (sock_fd < 0) {
      ret = -2;
    }
    else {
      unlink(sock_path);
      memset(bind_addr,0,k_sockaddr_un_len);
      bind_addr[0].sa_family = 1;
      strcpy(bind_addr[0].sa_data,sock_path);
      path_len = strlen(sock_path);
      ret = bind(sock_fd,bind_addr,path_len + 2);
      if (ret < 0) {
        perror("kk");
        ret = -3;
      }
      else {
        ret = listen(sock_fd,backlog);
        if (-1 < ret) {
          return sock_fd;
        }
        ret = -4;
      }
      p_errno = __errno_location();
      saved_errno = *p_errno;
      close(sock_fd);
      *p_errno = saved_errno;
    }
  }
  else {
    p_errno = __errno_location();
    *p_errno = 0x4e;
    ret = -1;
  }
  return ret;
}



/* ===== UNIT END 00428ad0_serv_listen ===== */
/* ===== UNIT BEGIN 00428be8_serv_accept BYTES=1942 SHA256=2d835d605512070c34bcc5f9ee0a7feda45f9a853fb95ac01e64b5d09683643c ===== */
/* 00428be8 serv_accept */
#define k_sock_mode_0700 0x1c0
#define k_sockaddr_un_len 0x6e

int serv_accept(int listen_fd,__gid_t *peer_gid)

{
  char *peer_path;
  int sock_fd;
  int ret;
  time_t now_sec;
  int cutoff_sec;
  int_u *p_errno;
  stat file_stat;
  sockaddr peer_addr [7];
  unsigned char __pad16[16]; unsigned char __frame[16];
/* socklen_t storage for accept(); peer_addr receives the peer sockaddr_un
   and file_stat checks that the socket file is fresh and mode 0700. */
#define addr_len (*( socklen_t (*)[2] )( __frame + 0 ))
  peer_path = (char *)heap_malloc(0x6d);
  if (peer_path == (char *)0x0) {
    ret = -1;
  }
  else {
    addr_len[0] = k_sockaddr_un_len;
    sock_fd = accept(listen_fd,peer_addr,addr_len);
    if (sock_fd < 0) {
      heap_free(peer_path);
      ret = -2;
    }
    else {
      addr_len[0] = addr_len[0] - 2;
      memcpy(peer_path,peer_addr[0].sa_data,addr_len[0]);
      peer_path[addr_len[0]] = '\0';
      ret = stat(peer_path,&file_stat);
      if (ret < 0) {
        ret = -3;
      }
      else {
        ret = -4;
        if (((file_stat.st_nlink & 0xf000) == 0xc000) &&
           (ret = -5, (file_stat.st_nlink & 0x1ff) == k_sock_mode_0700)) {
          now_sec = time((time_t *)0x0);
          cutoff_sec = now_sec + -0x1e;
          if (file_stat.st_atim.tv_nsec < cutoff_sec) {
            ret = -6;
          }
          else {
            ret = -6;
            if ((cutoff_sec <= file_stat.st_ctim.tv_nsec) && (cutoff_sec <= file_stat.st_mtim.tv_nsec)) {
              if (peer_gid != (__gid_t *)0x0) {
                *peer_gid = file_stat.st_gid;
              }
              unlink(peer_path);
              heap_free(peer_path);
              return sock_fd;
            }
          }
        }
      }
      p_errno = __errno_location();
      cutoff_sec = *p_errno;
      close(sock_fd);
      heap_free(peer_path);
      *p_errno = cutoff_sec;
    }
  }
  return ret;
}



/* ===== UNIT END 00428be8_serv_accept ===== */
/* ===== UNIT BEGIN 00428d74_cli_conn BYTES=1907 SHA256=22091e938f9caaab02733c67c7e0dcbeb637a8272f7dfffe7c1df42648a95b4b ===== */
/* 00428d74 cli_conn */
#define k_sock_mode_0700 0x1c0
#define k_sockaddr_un_len 0x6e
#define k_sock_path_max 0x6c

int cli_conn(char *server_path)

{
  bool unlink_on_err;
  size_t path_len;
  int_u *p_errno;
  int sock_fd;
  __pid_t pid;
  int ret;
  int saved_errno;
  unsigned char __pad16[16]; unsigned char __frame[232];
/* bind_addr is the client sockaddr_un passed to bind(); peer_addr is the
   server sockaddr_un passed to connect(). */
#define peer_addr (*( sockaddr (*)[7] )( __frame + 0 ))
#define bind_addr (*( sockaddr (*)[7] )( __frame + 112 ))

  path_len = strlen(server_path);
  if (path_len < k_sock_path_max) {
    sock_fd = socket(1,2,0);
    if (-1 < sock_fd) {
      memset(bind_addr,0,k_sockaddr_un_len);
      bind_addr[0].sa_family = 1;
      pid = getpid();
      sprintf(bind_addr[0].sa_data,"%s%05ld","/tmp/",pid);
      path_len = strlen(bind_addr[0].sa_data);
      unlink(bind_addr[0].sa_data);
      ret = bind(sock_fd,bind_addr,path_len + 2);
      if (ret < 0) {
        unlink_on_err = false;
        ret = -2;
      }
      else {
        ret = chmod(bind_addr[0].sa_data,k_sock_mode_0700);
        if (ret < 0) {
          unlink_on_err = true;
          ret = -3;
        }
        else {
          memset(peer_addr,0,k_sockaddr_un_len);
          peer_addr[0].sa_family = 1;
          strcpy(peer_addr[0].sa_data,server_path);
          path_len = strlen(server_path);
          ret = connect(sock_fd,peer_addr,path_len + 2);
          if (-1 < ret) {
            return sock_fd;
          }
          unlink_on_err = true;
          ret = -4;
        }
      }
      p_errno = __errno_location();
      saved_errno = *p_errno;
      close(sock_fd);
      if (unlink_on_err) {
        unlink(bind_addr[0].sa_data);
      }
      *p_errno = saved_errno;
      return ret;
    }
  }
  else {
    p_errno = __errno_location();
    *p_errno = 0x4e;
  }
  return -1;
}



/* ===== UNIT END 00428d74_cli_conn ===== */
/* ===== UNIT BEGIN 004297f0_dsocket_thread BYTES=2807 SHA256=ca4e8856f29b8ab0c10e710ab71f4fc98cf449dbe63546e39031fccb6a10e6e4 ===== */
/* 004297f0 dsocket_thread */
#define k_fdset_word_count 0x20
#define k_dsocket_rx_chunk 0x200

void dsocket_thread(void)

{
  undefined4 *p_fd_slot;
  uint fd_work;
  ssize_t read_len;
  uint fd;
  int work_i;
  uint *p_client_fd;
  undefined1 rx_buf [512];
  unsigned char __pad16[16]; unsigned char __frame[47];
/* fd_set rebuilt each loop over the listen socket and client fds. */
#define select_fdset (*( fd_set * )( __frame + 0 ))
  p_fd_slot = &g_dsocket_client_fds;
  do {
    *p_fd_slot = 0xffffffff;
    p_fd_slot = p_fd_slot + 1;
  } while (p_fd_slot != &g_dsocket_listen_fd);
  g_dsocket_listen_fd = serv_listen("/tmp/rm_domain_socket",10);
  if ((int)g_dsocket_listen_fd < 0) {
    work_i = 0;
  }
  else {
    fd_work = 0;
LAB_00429934:
    for (; fd_work < k_fdset_word_count; fd_work = fd_work + 1) {
      select_fdset.fds_bits[fd_work] = 0;
    }
    select_fdset.fds_bits[g_dsocket_listen_fd >> 5] =
         select_fdset.fds_bits[g_dsocket_listen_fd >> 5] | 1 << (g_dsocket_listen_fd & 0x1f);
    p_client_fd = (uint *)&g_dsocket_client_fds;
    fd_work = g_dsocket_listen_fd;
    do {
      fd = *p_client_fd;
      if ((fd != 0xffffffff) &&
         (select_fdset.fds_bits[fd >> 5] = select_fdset.fds_bits[fd >> 5] | 1 << (fd & 0x1f),
         (int)fd_work < (int)fd)) {
        fd_work = fd;
      }
      p_client_fd = p_client_fd + 1;
    } while (p_client_fd != &g_dsocket_listen_fd);
    work_i = select(fd_work + 1,&select_fdset,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
    if (work_i != -1) {
      work_i = g_dsocket_client_fds;
      if (((select_fdset.fds_bits[g_dsocket_listen_fd >> 5] >> (g_dsocket_listen_fd & 0x1f) & 1U) != 0) &&
         (work_i = serv_accept(g_dsocket_listen_fd,rx_buf), work_i == -1)) {
        perror("accept fail, error:%s");
        work_i = g_dsocket_client_fds;
      }
      g_dsocket_client_fds = work_i;
      p_client_fd = (uint *)&g_dsocket_client_fds;
      work_i = 0;
      do {
        fd_work = *p_client_fd;
        if ((0 < (int)fd_work) && ((select_fdset.fds_bits[fd_work >> 5] >> (fd_work & 0x1f) & 1U) != 0)) {
          while (read_len = read(*p_client_fd,rx_buf,k_dsocket_rx_chunk), 0 < read_len) {
            if (p_dsocket_rcv_handler != (code *)0x0) {
              (*p_dsocket_rcv_handler)(rx_buf,read_len);
            }
          }
          if (read_len != 0) {
            perror("receive data failed");
            close((&g_dsocket_client_fds)[work_i]);
            fd_work = 0;
            goto LAB_00429934;
          }
        }
        work_i = work_i + 1;
        p_client_fd = p_client_fd + 1;
      } while (work_i != 10);
      fd_work = 0;
      goto LAB_00429934;
    }
    perror("select error:%s.");
    work_i = -1;
  }
                    /* WARNING: Subroutine does not return */
  exit(work_i);
}



/* ===== UNIT END 004297f0_dsocket_thread ===== */
/* ===== UNIT BEGIN 00429a6c_dsocket_to_remote BYTES=135 SHA256=f36687810a63e9d71215d12c322df2beec02813dfb830b542f6a74731e2ceced ===== */
/* 00429a6c dsocket_to_remote */

void dsocket_to_remote(void *buf,size_t len)

{
  write(g_dsocket_client_fds,buf,len);
  return;
}



/* ===== UNIT END 00429a6c_dsocket_to_remote ===== */
/* ===== UNIT BEGIN 00429a84_dsocket_rcv_handler_reg BYTES=141 SHA256=08d8fc2017397a3e329aaaa1d40d9ca203a77c4d4e8e58540f45e504ce44b11f ===== */
/* 00429a84 dsocket_rcv_handler_reg */

void dsocket_rcv_handler_reg(undefined4 handler)

{
  p_dsocket_rcv_handler = handler;
  return;
}



/* ===== UNIT END 00429a84_dsocket_rcv_handler_reg ===== */
/* ===== UNIT BEGIN 00429a90_rcv_unpack_thread BYTES=271 SHA256=b5d8b580d3cd3dfeee8e3114ca5035c030acf46d4234dad5331053f1961221b7 ===== */
/* 00429a90 rcv_unpack_thread */

void rcv_unpack_thread(void)

{
  int mode;
  
  do {
    mode = get_forword_mode();
    if (mode == 0) {
      com_rcv();
      protocol_user_unpack(0);
    }
    else {
      com_forword();
    }
    sleepms(1);
  } while( true );
}



/* ===== UNIT END 00429a90_rcv_unpack_thread ===== */
/* ===== UNIT BEGIN 00429ad8_send_thread BYTES=211 SHA256=795526943b2fdb506fc6359d93cb06b51bf99e0e2f25710b880beee57f4ed0ae ===== */
/* 00429ad8 send_thread */

void send_thread(void)

{
  int mode;
  
  do {
    mode = get_forword_mode();
    if (mode == 0) {
      protocol_user_flush_sendlist();
    }
    sleepms(1);
  } while( true );
}



/* ===== UNIT END 00429ad8_send_thread ===== */
/* ===== UNIT BEGIN 0042a1fc_struct2string BYTES=197 SHA256=233dcb90816bc20e68a24719fce98428673b621884ccae4dadd8d257a94b00b4 ===== */
/* 0042a1fc struct2string */

void struct2string(void *dst,void *src,size_t len)

{
  void *copy_ptr;
  
  copy_ptr = memcpy(dst,src,len);
  *(undefined1 *)((int)copy_ptr + len) = 0;
  return;
}



/* ===== UNIT END 0042a1fc_struct2string ===== */
/* ===== UNIT BEGIN 0042a6e8_set_forword_mode BYTES=126 SHA256=cbc84e54bfffb172a577f1225e62ab09fd2faa19c831cdf2437f9d35c6c42e5f ===== */
/* 0042a6e8 set_forword_mode */

void set_forword_mode(byte mode)

{
  g_com_forword_mode = mode & -(mode < 3);
  return;
}



/* ===== UNIT END 0042a6e8_set_forword_mode ===== */
/* ===== UNIT BEGIN 0042a710_get_forword_mode BYTES=103 SHA256=f5d61706d96e3f5c0cf21d95df9aa9d9682accf9d32d92600147b2311fe2efd1 ===== */
/* 0042a710 get_forword_mode */

undefined1 get_forword_mode(void)

{
  return g_com_forword_mode;
}



/* ===== UNIT END 0042a710_get_forword_mode ===== */
/* ===== UNIT BEGIN 0042a720_ServerTestDownlinkRetryAckCallBack BYTES=114 SHA256=00dce0ec1235e1e054ac3cedd1b6c169b641b136bd8e505d46aa9333e846038b ===== */
/* 0042a720 ServerTestDownlinkRetryAckCallBack */

void ServerTestDownlinkRetryAckCallBack(void)

{
  return;
}



/* ===== UNIT END 0042a720_ServerTestDownlinkRetryAckCallBack ===== */
/* ===== UNIT BEGIN 0042aef8_ServerTestDownlinkRetryHook BYTES=565 SHA256=9afa66e39c36f469153b9d0c0c900c44c1b3e1c0f773215cab0f2b6d2040156f ===== */
/* 0042aef8 ServerTestDownlinkRetryHook */

void ServerTestDownlinkRetryHook(int hook_arg)

{
  byte robot_id;
  byte robot_type;
  int seq;
  int pkt;
  
  pkt = *(int_u *)(hook_arg + 8);
  seq = ((uint)(*(ushort *)(pkt + 0x1b) >> 8) | (uint)*(ushort *)(pkt + 0x1b) << 8) + 1;
  *(char *)(pkt + 0x1c) = (char)((uint)seq >> 8);
  robot_id = *(byte *)(pkt + 1);
  *(char *)(pkt + 0x1b) = (char)((uint)(seq * 0x100) >> 8);
  robot_type = *(byte *)(pkt + 2);
  append_crc8(pkt,4);
  append_crc16(pkt,((ushort)robot_id | (robot_type & 0xf) << 8) + 0x11);
  return;
}



/* ===== UNIT END 0042aef8_ServerTestDownlinkRetryHook ===== */
/* ===== UNIT BEGIN 0042b274_FUN_0042b274 BYTES=10822 SHA256=a1d13d6e28b6eeb8081f480ed30ffa59c14cbac3912f2c10f922e4e622b233c3 ===== */
extern void dbgv(const char*,unsigned);
/* 0042b274 FUN_0042b274 */

void test_thread(void) __asm__("FUN_0042b274");
void test_thread(void)

{
  /* wave 2: p_list_node/p_sort_node walk and sort the module linked list; double_val_a/b average the stats. */
  /* wave 2: stack buffers and split packet fields renamed. */
  bool status_tick_expired;
  undefined **p_sort_node;
  uint interval_max_candidate;
  undefined4 *p_link_tmp;
  undefined **p_sort_prev;
  uint interval_val;
  undefined *p_prev_node;
  undefined *p_node_next;
  undefined **p_walk_node;
  uint delay_max_candidate;
  uint tick_or_delay;
  undefined **p_list_node;
  undefined **p_list_next;
  undefined **p_list_end;
  undefined8 double_val_a;
  undefined8 double_val_b;
  undefined4 dword_scratch;
  undefined4 interval_cfg;
  undefined4 payload_len_cfg;
  undefined1 sendcfg_ctx [24];
  undefined1 evt_subscriber [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define delay_avg_hi (*( undefined4 * )( __frame + 0 ))
#define delay_avg_lo (*( undefined4 * )( __frame + 4 ))

  undefined *recv_cnt_ptr;
  
  signal(1,server_test_signal_exit_cb);
  signal(2,server_test_signal_exit_cb);
  signal(3,server_test_signal_exit_cb);
  p_link_test_module_list_tail = (undefined *)&p_link_test_module_list;
  p_link_test_module_list = (undefined *)&p_link_test_module_list;
  sleep(2);
  event_subscriber_init(evt_subscriber,0);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x91);
  event_subscribe(evt_subscriber,0x91,0x200,0x20,server_test_rx_stats_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x92);
  event_subscribe(evt_subscriber,0x92,0x200,0x10,server_test_lost_report_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x99);
  event_subscribe(evt_subscriber,0x99,0x200,0x10,server_test_config_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x100);
  event_subscribe(evt_subscriber,0x100,0x200,0x200,server_test_stats_record_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x101);
  event_subscribe(evt_subscriber,0x101,0x1f,0x20,server_test_cmd_0x101_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x102);
  event_subscribe(evt_subscriber,0x102,0x15,0x10,server_test_cmd_0x102_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x1414);
  event_subscribe(evt_subscriber,0x1414,0x3d,0x10,server_test_cmd_0x1414_cb);
  memset(&g_link_test_report_pkt,0,0x21c);
  tick_or_delay = 0;
  do {
    tick_or_delay = tick_or_delay + 1;
    protocol_debug_process();
    event_msg_process(evt_subscriber);
    if (g_link_test_report_interval_ms <= tick_or_delay) {
      if (-1 < g_link_test_countdown_ms) {
        if (g_link_test_countdown_ms == 0) {
          status_tick_expired = 500 < g_link_test_status_tick;
          g_link_test_status_tick = g_link_test_status_tick + 1;
          if (status_tick_expired) {
            g_link_test_status_tick = 0;
            g_link_test_countdown_ms = -1;
            p_list_node = (undefined **)p_link_test_module_list;
            p_list_next = *(undefined ***)p_link_test_module_list;
            while (p_list_end = p_list_node + 2, p_list_node != &p_link_test_module_list) {
              if (p_list_end != (undefined **)0x0) {
                if (((undefined **)p_list_node[2] != p_list_end) &&
                   (p_walk_node = p_list_end, *(undefined ***)p_list_node[2] != p_list_end)) {
                  while (p_sort_node = (undefined **)p_list_node[2], p_walk_node != *(undefined ***)p_list_node[2]
                        ) {
                    while (p_sort_prev = (undefined **)*p_sort_node, p_sort_prev != p_walk_node) {
                      if (*(ushort *)(p_sort_prev + 2) < *(ushort *)(p_sort_node + 2)) {
                        p_link_tmp = (undefined4 *)p_sort_node[1];
                        p_node_next = *p_sort_prev;
                        *p_link_tmp = p_sort_prev;
                        p_sort_prev[1] = (undefined *)p_link_tmp;
                        *p_sort_prev = (undefined *)p_sort_node;
                        p_sort_node[1] = (undefined *)p_sort_prev;
                        *p_sort_node = p_node_next;
                        *(undefined ***)(p_node_next + 4) = p_sort_node;
                      }
                      else {
                        p_sort_node = p_sort_prev;
                      }
                    }
                    p_walk_node = p_sort_node;
                  }
                }
                g_link_test_cur_type = *(undefined1 *)(p_list_node + 4);
                tick_or_delay = (uint)p_list_node[4] >> 0x10 & 0x1f;
                g_link_test_cur_id = (byte)tick_or_delay | (byte)((uint)p_list_node[4] >> 0x10) & 0xe0;
                g_link_test_delay_sum_hi = 0;
                g_link_test_delay_sum_lo = 0;
                g_link_test_delay_min = 0xffffffff;
                g_link_test_interval_min = 0xffffffff;
                g_link_test_recv_cnt = p_list_node[5];
                g_link_test_delay_max = 0;
                g_link_test_interval_sum = 0;
                g_link_test_interval_max = 0;
                g_link_test_last_recv_seq = 0;
                dword_scratch = g_link_test_report_cnt;
                p_node_next = g_link_test_recv_cnt;
                interval_cfg = g_link_test_interval_ms;
                payload_len_cfg = g_link_test_payload_len_cfg;
                debug_log(4,
                          "@@ ====================================result:type:%d id:%d send:%d recv:%d interval:%d lenght %d\r\n"
                          ,g_link_test_cur_type,tick_or_delay,g_link_test_report_cnt,g_link_test_recv_cnt,g_link_test_interval_ms,g_link_test_payload_len_cfg);
                p_walk_node = (undefined **)p_list_node[2];
                p_sort_node = *(undefined ***)p_list_node[2];
                while (p_walk_node != p_list_end) {
                  if (p_walk_node != (undefined **)0x0) {
                    tick_or_delay = (uint)*(ushort *)((int)p_walk_node + 10);
                    g_link_test_delay_sum_lo = tick_or_delay + g_link_test_delay_sum_lo;
                    g_link_test_delay_sum_hi = (uint)(g_link_test_delay_sum_lo < tick_or_delay) + g_link_test_delay_sum_hi;
                    interval_val = (uint)*(ushort *)(p_walk_node + 3);
                    g_link_test_interval_sum = interval_val + g_link_test_interval_sum;
                    delay_max_candidate = tick_or_delay;
                    if (tick_or_delay < g_link_test_delay_max) {
                      delay_max_candidate = g_link_test_delay_max;
                    }
                    if (g_link_test_delay_min < tick_or_delay) {
                      tick_or_delay = g_link_test_delay_min;
                    }
                    interval_max_candidate = interval_val;
                    if (interval_val < g_link_test_interval_max) {
                      interval_max_candidate = g_link_test_interval_max;
                    }
                    if (g_link_test_interval_min < interval_val) {
                      interval_val = g_link_test_interval_min;
                    }
                    g_link_test_delay_max = delay_max_candidate;
                    g_link_test_delay_min = tick_or_delay;
                    g_link_test_interval_max = interval_max_candidate;
                    g_link_test_interval_min = interval_val;
                    if (1 < *(ushort *)(p_walk_node + 2) - g_link_test_last_recv_seq) {
                      debug_log(4,"@@ lost %d ~ %d \r\n",g_link_test_last_recv_seq,(uint)*(ushort *)(p_walk_node + 2)
                                ,dword_scratch,p_node_next,interval_cfg,payload_len_cfg);
                    }
                    g_link_test_last_recv_seq = (uint)*(ushort *)(p_walk_node + 2);
                    p_prev_node = *p_walk_node;
                    p_link_tmp = (undefined4 *)p_walk_node[1];
                    *(undefined4 **)(p_prev_node + 4) = p_link_tmp;
                    *p_link_tmp = p_prev_node;
                    heap_free(p_walk_node);
                  }
                  p_walk_node = p_sort_node;
                  p_sort_node = (undefined **)*p_sort_node;
                }
                p_link_tmp = (undefined4 *)p_list_node[1];
                p_node_next = *p_list_node;
                *(undefined4 **)(p_node_next + 4) = p_link_tmp;
                *p_link_tmp = p_node_next;
                heap_free(p_list_node);
                recv_cnt_ptr = g_link_test_recv_cnt;
                double_val_a = __floatunsidf(g_link_test_recv_cnt);
                dword_scratch = (undefined4)((ulonglong)double_val_a >> 0x20);
                double_val_b = __floatundidf(g_link_test_delay_sum_hi,g_link_test_delay_sum_lo);
                double_val_b = __divdf3((int)((ulonglong)double_val_b >> 0x20),(int)double_val_b,dword_scratch,(int)double_val_a);
                g_link_test_delay_avg_hi = (undefined4)((ulonglong)double_val_b >> 0x20);
                g_link_test_delay_avg_lo = (undefined4)double_val_b;
                delay_avg_hi = g_link_test_delay_avg_hi;
                delay_avg_lo = g_link_test_delay_avg_lo;
                double_val_b = __floatunsidf(g_link_test_interval_sum);
                double_val_a = __divdf3((int)((ulonglong)double_val_b >> 0x20),(int)double_val_b,dword_scratch,(int)double_val_a);
                g_link_test_interval_avg_hi = (undefined4)((ulonglong)double_val_a >> 0x20);
                g_link_test_interval_avg_lo = (undefined4)double_val_a;
                debug_log(4,
                          "@@ [MC] lost:%5d  delay:%5.2f max:%5d min:%5d \n[POWER]lost:%5d  delay:%5.2f max:%5d min:%5d\r\n"
                         );
              }
              p_list_node = p_list_next;
              p_list_next = (undefined **)*p_list_next;
            }
          }
        }
        else {
          g_link_test_report_hdr = (ushort)g_link_test_send_len._2_1_ | (ushort)(g_link_test_send_len << 8);
          double_val_a = get_systemtime_64ms(1);
          g_link_test_report_time_hi = (undefined4)((ulonglong)double_val_a >> 0x20);
          g_link_test_report_time_lo = (undefined4)double_val_a;
          g_link_test_report_pad0 = 0;
          g_link_test_report_pad1 = 0;
          g_link_test_report_flag_a = 0xff;
          g_link_test_report_flag_b = 0xff;
          g_link_test_report_flag_c = 0x1f;
          g_link_test_report_zero_a = 0;
          g_link_test_report_zero_b = 0;
          g_link_test_report_zero_c = 0;
          protocol_sendcfg_receiver(sendcfg_ctx,0xf,0,0);
          protocol_send_v0(sendcfg_ctx,0x100,&g_link_test_report_pkt,g_link_test_send_len + 0x1c);
          g_link_test_report_pkt = g_link_test_report_pkt + 1;
          g_link_test_countdown_ms = g_link_test_countdown_ms + -1;
        }
      }
      tick_or_delay = 0;
    }
    sleepms(1);
  } while( true );
}



/* ===== UNIT END 0042b274_FUN_0042b274 ===== */
/* ===== UNIT BEGIN 0042b8a8_print_data_link_bw BYTES=82 SHA256=32696f9023ee30c27fac7dc62a0d25730fc5053229a0aa4aa4db37414be37fc0 ===== */
/* 0042b8a8 print_data_link_bw */

void print_data_link_bw(void)

{
  return;
}



/* ===== UNIT END 0042b8a8_print_data_link_bw ===== */
/* ===== UNIT BEGIN 0042be5c_FUN_0042be5c BYTES=7690 SHA256=6bb176a66d244e53eb85c03d96f3d4e56e4e4126618992f3e68c17382b0bae3b ===== */
/* 0042be5c user_interface_thread (was FUN_0042be5c) */
void user_interface_thread(void) __asm__("FUN_0042be5c");
void user_interface_thread(void)

{
  /* wave 2: info_pkt is the 0x201 status packet; aux_pkt is reused for power/pose/warning messages. */
  /* wave 2: stack buffers and split packet fields renamed. */
  bool poll_toggle;
  bool send_power_flag;
  uint heat_mask_hi;
  undefined4 float_val;
  int int_val;
  undefined2 fix_val16;
  undefined4 threshold_f;
  ushort report_tick;
  ushort offline_tick;
  ushort power_tick;
  undefined8 vital_mask;
  unsigned char __pad16[16]; unsigned char __frame[5904];
#define info_pkt (*( undefined1 * )( __frame + 0 ))
#define info_level (*( undefined1 * )( __frame + 1 ))
#define info_hp_cur_be (*( ushort * )( __frame + 2 ))
#define info_hp_max_be (*( ushort * )( __frame + 4 ))
#define info_heat_cd0_be (*( ushort * )( __frame + 6 ))
#define info_heat_thr0_be (*( undefined4 * )( __frame + 8 ))
#define info_heat_cd2_be (*( ushort * )( __frame + 12 ))
#define info_speed_thr1_hi (*( undefined1 * )( __frame + 23 ))
#define aux_pkt (*( undefined4 * )( __frame + 40 ))
#define aux_pkt_w1 (*( undefined4 * )( __frame + 44 ))
#define aux_pkt_w2 (*( undefined4 * )( __frame + 48 ))
#define aux_pkt_w3 (*( undefined4 * )( __frame + 52 ))
#define heat_mask_lo (*( uint * )( __frame + 56 ))

  undefined1 pkt_heat_thr2_lo;
  undefined1 pkt_heat_thr2_hi;
  ushort pkt_speed2_be;
  undefined1 pkt_heat_cd1_lo;
  undefined1 pkt_heat_cd1_hi;
  ushort pkt_heat_thr1_be;
  undefined1 pkt_speed1_lo;

  ushort pkt_power_thr_be;
  byte pkt_power_flags;

  event_subscriber_init(&g_ui_event_subscriber,0);
  event_subscribe(&g_ui_event_subscriber,0x1200,0x26,2,ui_shoot_data_report_cb);
  event_subscribe(&g_ui_event_subscriber,0x1000,0x1a,6,ui_event_notify_cb);
  event_subscribe(&g_ui_event_subscriber,0x28,0x93,0x10,ui_time_sync_cb);
  event_subscribe(&g_ui_event_subscriber,0x2a,0x93,0x10,ui_time_sync_cb);
  event_subscribe(&g_ui_event_subscriber,0x1800,0x93,0x10,ui_cmd_0x1800_cb);
  event_subscribe(&g_ui_event_subscriber,0x1204,0x1d,2,ui_shoot_data_store_cb);
  event_subscriber_init(&g_ui_info_subscriber,1);
  power_tick = 0;
  event_subscribe(&g_ui_info_subscriber,0x1700,0x25,0,0);
  offline_tick = 0;
  report_tick = 0;
  send_power_flag = false;
  poll_toggle = false;
  event_subscribe(&g_ui_info_subscriber,0x1204,0x1d,0,0);
  do {
    event_msg_process(&g_ui_event_subscriber);
    poll_toggle = !poll_toggle;
    if (!poll_toggle) {
      float_val = GameState_GetShootHeat(0);
      int_val = __fixunssfsi(float_val);
      info_heat_thr0_be = CONCAT22(info_heat_thr0_be._0_2_,(ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8));
      float_val = GameState_GetShootHeat(2);
      int_val = __fixunssfsi(float_val);
      info_heat_cd2_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = GameState_GetShootHeat(1);
      fix_val16 = __fixunssfsi(float_val);
      pkt_heat_thr2_lo = (undefined1)fix_val16;
      pkt_heat_thr2_hi = (undefined1)((ushort)fix_val16 >> 8);
      ui_send_msg_0x1801(0x202,&info_pkt,0x10);
    }
    if (send_power_flag) {
      aux_pkt = 0;
      aux_pkt_w1 = 0;
      aux_pkt_w2 = 0;
      aux_pkt_w3 = 0;
      int_val = event_msg_get_last(&g_ui_info_subscriber,0x1700,&info_pkt,0);
      if (int_val == 0) {
        aux_pkt = CONCAT31(CONCAT12(pkt_heat_thr2_hi,pkt_speed2_be),pkt_heat_cd1_lo);
        aux_pkt_w1 = CONCAT31(CONCAT12(pkt_heat_cd1_hi,pkt_heat_thr1_be),pkt_speed1_lo);
        aux_pkt_w2 = CONCAT31(CONCAT12(info_speed_thr1_hi,pkt_power_thr_be),pkt_power_flags);
      }
      int_val = RobotState_ModuleIsOnLine(0xc);
      if (int_val == 0) {
        aux_pkt_w3 = g_angle_info_angle0_tab;
      }
      else {
        aux_pkt_w3 = g_angle_info_angle0_alt;
      }
      send_power_flag = false;
      ui_send_msg_0x1801(0x203,&aux_pkt,0x10);
    }
    else {
      send_power_flag = true;
    }
    report_tick = report_tick + 1;
    if (9 < report_tick) {
      power_mgr_get_switch_state_current(&aux_pkt);
      report_tick = 0;
      info_pkt = sysparam_get_robotid();
      info_level = GameState_GetLevel();
      int_val = GameState_GetCurHP();
      info_hp_cur_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      int_val = GameState_GetMaxHP();
      info_hp_max_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = GameState_GetShootHeatCD(0);
      int_val = __fixunssfsi(float_val);
      info_heat_cd0_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = GameState_GetShootHeatThreshold(0);
      int_val = __fixunssfsi(float_val);
      info_heat_thr0_be._0_2_ = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = Shooter_GetSpeedThreshold(0);
      int_val = __fixunssfsi(float_val);
      info_heat_thr0_be = CONCAT22(info_heat_thr0_be._0_2_,(ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8));
      float_val = GameState_GetShootHeatCD(2);
      int_val = __fixunssfsi(float_val);
      info_heat_cd2_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = GameState_GetShootHeatThreshold(2);
      fix_val16 = __fixunssfsi(float_val);
      pkt_heat_thr2_lo = (undefined1)fix_val16;
      pkt_heat_thr2_hi = (undefined1)((ushort)fix_val16 >> 8);
      float_val = Shooter_GetSpeedThreshold(2);
      int_val = __fixunssfsi(float_val);
      pkt_speed2_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = GameState_GetShootHeatCD(1);
      fix_val16 = __fixunssfsi(float_val);
      pkt_heat_cd1_lo = (undefined1)fix_val16;
      pkt_heat_cd1_hi = (undefined1)((ushort)fix_val16 >> 8);
      float_val = GameState_GetShootHeatThreshold(1);
      int_val = __fixunssfsi(float_val);
      pkt_heat_thr1_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      float_val = Shooter_GetSpeedThreshold(1);
      fix_val16 = __fixunssfsi(float_val);
      pkt_speed1_lo = (undefined1)fix_val16;
      info_speed_thr1_hi = (undefined1)((ushort)fix_val16 >> 8);
      int_val = Power_GetThreshold();
      pkt_power_thr_be = (ushort)((uint)int_val >> 8) & 0xff | (ushort)(int_val << 8);
      pkt_power_flags = pkt_power_flags & 0xf8 | aux_pkt._1_1_ != '\x01' | (aux_pkt._0_1_ != '\x01') << 1 |
                  (aux_pkt._2_1_ != '\x01') << 2;
      ui_send_msg_0x1801(0x201,&info_pkt,0x1b);
    }
    offline_tick = offline_tick + 1;
    if (99 < offline_tick) {
      RobotState_ModuleGetRealOffline(&info_pkt);
      heat_mask_hi = CONCAT31(CONCAT21(info_heat_cd2_be,pkt_heat_thr2_lo),pkt_heat_thr2_hi);
      heat_mask_lo = info_heat_thr0_be;
      vital_mask = RobotCfgTab_GetVitalModuleMask();
      offline_tick = 0;
      if (((uint)((ulonglong)vital_mask >> 0x20) & heat_mask_lo) != 0 || ((uint)vital_mask & heat_mask_hi) != 0) {
        aux_pkt = CONCAT13(0x10,aux_pkt._1_3_);
        ui_send_msg_0x1801(0x206,&aux_pkt,1);
        offline_tick = 0;
      }
    }
    power_tick = power_tick + 1;
    if (9 < power_tick) {
      int_val = Power_GetThreshold();
      if (0 < int_val) {
        float_val = Power_GetPower();
        threshold_f = Power_GetThreshold();
        threshold_f = __floatsisf(threshold_f);
        int_val = __gtsf2(float_val,threshold_f);
        power_tick = 0;
        if (int_val < 1) goto LAB_0042c3fc;
        float_val = Power_GetPowerBuffer();
        int_val = __lesf2(float_val,0);
        if (int_val < 1) {
          info_pkt = 0x40;
          ui_send_msg_0x1801(0x206,&info_pkt,1);
        }
      }
      power_tick = 0;
    }
LAB_0042c3fc:
    sleepms(10);
  } while( true );
}



/* ===== UNIT END 0042be5c_FUN_0042be5c ===== */
