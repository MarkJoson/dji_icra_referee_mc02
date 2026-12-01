# MC02 AR9342 system QEMU

`run_ar9342.sh` starts the vendor Linux kernel on the local QEMU 8.2.2
`ar9342` machine.  It loads the original 16 MiB SPI image, so the kernel
detects the W25Q128, creates the vendor MTD layout, and mounts `mtdblock3`
as its JFFS2 root filesystem.

```bash
./run_ar9342.sh --timeout 45 init=/bin/sh
```

Use `./measure_userland.sh` to measure the time until the real JFFS2
`/bin/true` has executed.  It stops QEMU at the expected init-exit panic and
is the repeatable performance regression check.  `--tb-size MiB` compares
TCG translation-cache sizes without changing the guest image.

`./smoke_shell.sh` is the UART RX regression check.  It waits until the real
kernel has mounted JFFS2, sends an `echo` to the BusyBox shell, and requires
the marker to return on the same UART.  This exercises host stdin → 16550 RBR
→ MISC UART bit 3 → MIPS IP6 → Linux IRQ 11 → shell output.

`./smoke_wifiapp.sh` starts the unmodified MIPS wifiapp against the real
kernel and JFFS2 rootfs.  It creates the normal volatile `/dev` and `/tmp`
mounts, loads the real RM modules, and requires both a resident
`/usr/bin/wifiapp` process and its GPIO-driven OLED PPM output.  It does not
replace or patch the application.

`./smoke_gpio.sh` is a bare-metal GPIO regression.  It verifies the AR934x
`OE`, `IN`, `OUT`, `SET`, and `CLEAR` registers at `0x18040000` and reports
`gpio_oled=PASS`.  It also sends a real 128-byte OLED page through GPIO0/1/2/
3/17 and validates the exported image.  Inputs default to high (board pull-ups); set `MC02_GPIO_INPUT`
to a bit mask at launch to choose the initial input straps.  For example,
`MC02_GPIO_INPUT=0x7fbfff` holds active-low GPIO14 low during boot.

For the full-system machine, set `MC02_OLED_PPM` to capture the panel after
each complete 128-byte page refresh.  The real `rm_oled_driver.ko` bit-bangs
an SSD1306/SH1106-compatible display (SDI=GPIO0, CLK=1, DC=2, RST=3, CS=17),
which the model passively observes; no guest driver or application is patched.
The reset strap defaults to device mode so this driver is loaded.  Set
`MC02_HOST_MODE=1` to deliberately select the USB-host/ART branch instead.

```bash
MC02_OLED_PPM=/tmp/mc02-oled.ppm ./run_ar9342.sh --timeout 45 init=/bin/sh
```

The resulting file is a 128×64 PPM and can be opened with ImageMagick or
converted to PNG with `convert /tmp/mc02-oled.ppm /tmp/mc02-oled.png`.

The model implements direct-kernel boot, RAM, AR934x SoC/PLL discovery,
reset/MISC interrupt routing, the periodic timer, the 16550 UART RX/TX path,
GPIO data latches and input straps, SPI command bit-banging for flash probe
(RDID/RDSR), a passive GPIO-bit-banged OLED capture, the original NOR contents,
and the vendor image command-line buffer.  The vendor ath79 driver uses the mapped flash window for bulk reads,
so `0x1f000100..0x1fffffff` is direct RAM-backed storage rather than a
per-bit emulation path.  The current kernel reaches JFFS2 root mounting;
remaining user-space startup cost is primarily MIPS TCG execution and the
vendor JFFS2/LZMA decompressor.

Not yet modelled: GPIO edge interrupts and host-time waveform injection,
ChipIdea USB gadget DMA, AR9340 WMAC DMA and RF, and the U-Boot `-bios` boot
path.  Therefore this is not yet a full
hardware replacement for USB/Wi-Fi workflows; use `env/qemu/user/` for
the already validated wifiapp user-space harness.
