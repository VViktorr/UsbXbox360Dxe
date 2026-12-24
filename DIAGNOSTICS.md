# Patriot 4.9
PROBE logs USB I/O protocol notifications without registering a driver binding
or reading input. It will never control the menu. Use the keyboard.
DEBUG also binds 2dc8:310b IF0 FF/5D/01 through normal UEFI discovery.
RELEASE (Safe) has the same transport without file logging. 6013 is detection only.
No periodic bus inventory or forced ConnectController. New devices require firmware
enumeration and, for input, a firmware or loader binding pass. Only after binding:
20 ms relative timer, sync IN with 2 ms requested timeout, D-pad and A/B only.
EFI/Xbox360/driver_YYYYMMDD.log: 04 event, 05 register, 06 signal,
07-09 discovery, 12 setup, 13 probe return or 14/15 binding installation,
10/11 Supported, 19 Start, 23 endpoint, 28 input, 40 timer, 51/52 IN,
54 valid report, 55 buttons, 59/61 dispatch. 96 lines max; last write is not crash proof.
Use a separate MOK hash for each verified image. Firmware compatibility untested.
Based on SkorionOS and jlobue10 UsbXbox360Dxe, BSD-2-Clause-Patent.
