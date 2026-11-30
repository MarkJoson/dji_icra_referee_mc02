/* 0041b6c8 UI_Init */

void UI_Init(int param_1)

{ extern void dbgv(const char*,unsigned); unsigned ra_exp;

  undefined4 uVar1;
  int iVar2;
  undefined **ppuVar3;
  char *pcVar4;
  undefined1 *puVar5;
  
  { __asm__ volatile("lw %0,236($30)":"=r"(ra_exp)); }
  DAT_0048b0fc = param_1 != 0;
  uVar1 = sysparam_get_fun_en(2);
  language_update(uVar1);
  if (param_1 == 0) {
    UiPageRegister(&PTR_s_MainPage_00488574,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RealTimeDataPage_004883bc,"MainPage",0,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_FunctionPage_00488204,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_FunctionPage_00488204,"RealTimeDataPage","Line 1",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_FunctionPage_00488204,"RealTimeDataPage","Line 2",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_FunctionPage_00488204,"RealTimeDataPage","Line 3",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RobotIDSetupPage_004468a4_4_004870d4,"FunctionPage",
                   LINE_NAME_ROBOT_ID_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RobotTypeSetupPage_004869f4,"FunctionPage",LINE_NAME_ROBOT_TYPE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_ModuleSetupPage_00486bac,"FunctionPage",LINE_NAME_MODULE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_GameSetupPage_00487e94,"FunctionPage",LINE_NAME_GAME_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_WIFISetupPage_00485dec,"FunctionPage",LINE_NAME_WIFI_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_LanguageSetupPage_004877b4,"FunctionPage",LINE_NAME_LANGUAGE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    iVar2 = sysparam_get_robottype();
    if (iVar2 == 8) {
      DAT_00487b29 = 8;
    }
    iVar2 = sysparam_get_robottype();
    if (iVar2 == 0x80) {
      DAT_00487b29 = 9;
    }
    UiPageRegister(&PTR_s_DebugOptionPage_00487b24,"FunctionPage",LINE_NAME_DEBUG_OPTIONS,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_ReadVersionPage_0048804c,"FunctionPage",LINE_NAME_READ_VERSION,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_DeveloperOptionPage_0048570c,"FunctionPage",LINE_NAME_DEVELOPER_OPTION,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RedRobotIDSetupPage_004875fc,"RobotIDSetupPage",LINE_NAME_ROBOT_RED,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_BlueRobotIDSetupPage_00487444,"RobotIDSetupPage",LINE_NAME_ROBOT_BLUE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_NeutralRobotIDSetupPage_0048728c,"RobotIDSetupPage",
                   LINE_NAME_ROBOT_NEUTRAL,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_ExtModuleSetupPage_0048796c,"DebugOptionPage",LINE_NAME_EXT_MODULE_SETUP,1
                  ); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_InquireExtMonPage_004858c4,"DebugOptionPage",LINE_NAME_EXT_MON_INQUIRE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_DeveloperRFIDWritePage_00485554,"DeveloperOptionPage",
                   LINE_NAME_RFID_WRITE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_DeveloperVTMCode_0048539c,"DeveloperOptionPage",LINE_NAME_VTM_COUNTRY_CODE
                   ,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_DeveloperSepecialModeCode_004851e4,"DeveloperOptionPage",
                   LINE_NAME_SPECIAL_MODE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_DeveloperCoredump_0048502c,"DeveloperOptionPage",LINE_NAME_COREDUMP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_CapMeasurePage_00486d64,"ModuleSetupPage",LINE_NAME_COREDUMP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_ArmorIDSetupPage_0048683c,"ExtModuleSetupPage",LINE_NAME_ARMOR_ID_SETUP,1)
    ;
    UiPageRegister(&PTR_s_ShooterSetupPage_00485fa4,"ExtModuleSetupPage",LINE_NAME_SHOOTER_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RFIDSetupPage_00486684,"ExtModuleSetupPage",LINE_NAME_RFID_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_CapMeasureInfoPage_00486f1c,"CapMeasurePage",
                   LINE_NAME_CAPACITANCE_MEASURE_INFO,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RFIDWriteRedSetupPage_004864cc,"RFIDSetupPage",
                   LINE_NAME_RFID_WRITE_RED_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RFIDWriteBlueSetupPage_00486314,"RFIDSetupPage",
                   LINE_NAME_RFID_WRITE_BLUE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    ppuVar3 = &PTR_s_RFIDWriteICRASetupPage_0048615c;
    pcVar4 = "RFIDSetupPage";
    puVar5 = LINE_NAME_RFID_WRITE_ICRA_SETUP;
  }
  else {
    if (param_1 != 1) {
      DAT_00488209 = 8;
      return;
    }
    UiPageRegister(&PTR_s_MainPage_00488574,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RealTimeDataPage_004883bc,"MainPage",0,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_FunctionPage_00485a7c,"MainPage",0,0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_FunctionPage_00485a7c,"RealTimeDataPage","Line 1",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_FunctionPage_00485a7c,"RealTimeDataPage","Line 2",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_FunctionPage_00485a7c,"RealTimeDataPage","Line 3",0); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RobotIDSetupPage_004468a4_4_004870d4,"FunctionPage",
                   LINE_NAME_ROBOT_ID_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RobotTypeSetupPage_004869f4,"FunctionPage",LINE_NAME_ROBOT_TYPE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_ModuleSetupPage_00486bac,"FunctionPage",LINE_NAME_MODULE_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_WIFISetupPage_00485c34,"FunctionPage",LINE_NAME_WIFI_SETUP,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    iVar2 = sysparam_get_robottype();
    if (iVar2 == 8) {
      DAT_00487b29 = 3;
    }
    iVar2 = sysparam_get_robottype();
    if (iVar2 == 0x80) {
      DAT_00487b29 = 4;
    }
    UiPageRegister(&PTR_s_DebugOptionPage_00487cdc,"FunctionPage",LINE_NAME_DEBUG_OPTIONS,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_ReadVersionPage_0048804c,"FunctionPage",LINE_NAME_READ_VERSION,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_RedRobotIDSetupPage_004875fc,"RobotIDSetupPage",LINE_NAME_ROBOT_RED,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_BlueRobotIDSetupPage_00487444,"RobotIDSetupPage",LINE_NAME_ROBOT_BLUE,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    UiPageRegister(&PTR_s_NeutralRobotIDSetupPage_0048728c,"RobotIDSetupPage",
                   LINE_NAME_ROBOT_NEUTRAL,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
    ppuVar3 = &PTR_s_InquireExtMonPage_004858c4;
    pcVar4 = "DebugOptionPage";
    puVar5 = LINE_NAME_EXT_MON_INQUIRE;
  }
  UiPageRegister(ppuVar3,pcVar4,puVar5,1); { unsigned rr; __asm__ volatile("lw %0,236($30)":"=r"(rr)); if (rr != ra_exp) dbgv("uirchg",rr); }
  DAT_00488209 = 8;
  return;
}


