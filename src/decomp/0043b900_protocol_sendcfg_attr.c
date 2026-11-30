/* 0043b900 protocol_sendcfg_attr */
/* Renamed: param_1 -> cfg, param_2 -> attr, param_3 -> period_ms, param_4 -> band, param_5 -> flag */

undefined4
protocol_sendcfg_attr(int cfg,undefined1 attr,undefined2 period_ms,byte band,byte flag)

{
  *(byte *)(cfg + 9) = *(byte *)(cfg + 9) & 0x18 | (band & 3) << 5 | flag & 7;
  *(undefined1 *)(cfg + 8) = attr;
  *(undefined2 *)(cfg + 6) = period_ms;
  return 0;
}


