/* 0041bcf4 developer_option_cmd */

void developer_option_cmd(char param_1)

{
  if (DAT_0048b0fc == '\0') {
    if (param_1 != '\0') {
      DAT_00488209 = 9;
      UiPageRegister(&PTR_s_DeveloperOptionPage_0048570c,"FunctionPage",LINE_NAME_DEVELOPER_OPTION,1
                    );
      return;
    }
    DAT_00488209 = 8;
  }
  return;
}


