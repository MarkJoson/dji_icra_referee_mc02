/* 0041c880 ui_lang_load_dynamicy_str */

#define k_lang_robot_name_len 0x40
#define k_lang_short_name_len 0xc
void ui_lang_load_dynamicy_str(char lang_sel) /* lang_sel: 1 static Chinese, else dynamic strings */

{
  char *__src;
  
  if (dynamic_str_initflag == '\0') {
    ui_lang_init_dynamicy_str();
  }
  if (lang_sel == '\x01') {
    strncpy(LINE_NAME_ROBOT_TYPE_10,&DAT_0048934c,k_lang_robot_name_len);
    strncpy(LINE_NAME_ROBOT_TYPE_11,&DAT_00489364,k_lang_robot_name_len);
    strncpy(LINE_NAME_ROBOT_TYPE_12,&DAT_0048937c,k_lang_robot_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_X,&DAT_0048934c,k_lang_short_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_Y,&DAT_00489364,k_lang_short_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_Z,&DAT_0048937c,k_lang_short_name_len);
    strncpy(COMM_MODULE_EXT_A0,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A0,"0");
    strncpy(COMM_MODULE_EXT_A1,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A1,"1");
    strncpy(COMM_MODULE_EXT_A2,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A2,"2");
    strncpy(COMM_MODULE_EXT_A3,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A3,"3");
    strncpy(COMM_MODULE_EXT_A4,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A4,"4");
    strncpy(COMM_MODULE_EXT_A5,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A5,"5");
    strncpy(COMM_MODULE_EXT_A6,&DAT_00489394,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A6,"6");
    strncpy(COMM_MODULE_EXT_B0,&DAT_004893ac,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B0,"0");
    strncpy(COMM_MODULE_EXT_B1,&DAT_004893ac,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B1,"1");
    strncpy(COMM_MODULE_EXT_B2,&DAT_004893ac,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B2,"2");
    strncpy(COMM_MODULE_EXT_C0,&DAT_004893c4,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_C0,"0");
    strncpy(COMM_MODULE_EXT_C1,&DAT_004893c4,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_C1,"1");
    __src = &DAT_004893c4;
  }
  else {
    strncpy(LINE_NAME_ROBOT_TYPE_10,"Robot  ",k_lang_robot_name_len);
    strncat(LINE_NAME_ROBOT_TYPE_10,dynamic_str,k_lang_robot_name_len);
    strncpy(LINE_NAME_ROBOT_TYPE_11,"Robot  ",k_lang_robot_name_len);
    strncat(LINE_NAME_ROBOT_TYPE_11,s_EquipY_00489358,k_lang_robot_name_len);
    strncpy(LINE_NAME_ROBOT_TYPE_12,"Robot  ",k_lang_robot_name_len);
    strncat(LINE_NAME_ROBOT_TYPE_12,s_EquipZ_00489370,k_lang_robot_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_X,dynamic_str,k_lang_short_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_Y,s_EquipY_00489358,k_lang_short_name_len);
    strncpy(COMM_ROBOT_TYPE_EQUIPMENT_Z,s_EquipZ_00489370,k_lang_short_name_len);
    strncpy(COMM_MODULE_EXT_A0,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A0,"0");
    strncpy(COMM_MODULE_EXT_A1,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A1,"1");
    strncpy(COMM_MODULE_EXT_A2,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A2,"2");
    strncpy(COMM_MODULE_EXT_A3,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A3,"3");
    strncpy(COMM_MODULE_EXT_A4,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A4,"4");
    strncpy(COMM_MODULE_EXT_A5,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A5,"5");
    strncpy(COMM_MODULE_EXT_A6,&DAT_00489388,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_A6,"6");
    strncpy(COMM_MODULE_EXT_B0,&DAT_004893a0,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B0,"0");
    strncpy(COMM_MODULE_EXT_B1,&DAT_004893a0,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B1,"1");
    strncpy(COMM_MODULE_EXT_B2,&DAT_004893a0,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_B2,"2");
    strncpy(COMM_MODULE_EXT_C0,&DAT_004893b8,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_C0,"0");
    strncpy(COMM_MODULE_EXT_C1,&DAT_004893b8,k_lang_short_name_len);
    strcat(COMM_MODULE_EXT_C1,"1");
    __src = &DAT_004893b8;
  }
  strncpy(COMM_MODULE_EXT_C2,__src,k_lang_short_name_len);
  strcat(COMM_MODULE_EXT_C2,"1");
  return;
}


