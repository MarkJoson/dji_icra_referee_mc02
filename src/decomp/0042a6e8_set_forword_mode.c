/* 0042a6e8 set_forword_mode */

void set_forword_mode(byte mode)

{
  g_com_forword_mode = mode & -(mode < 3);
  return;
}


