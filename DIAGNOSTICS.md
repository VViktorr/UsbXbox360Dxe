# Patriot 4.8
RELEASE is Safe. DEBUG adds a read-only USB inventory and bounded synchronous
initialization logging on the image volume (EFI/Xbox360/driver_YYYYMMDD.log,
Patriot-4.8 marker, 96 lines maximum, no flush timer, no interrupt logging).
Both bind only 2dc8:310b interface 0 FF/5D/01. Other interfaces stay with firmware.
D-pad, A/Enter and B/Escape only. No pointer protocol or config.ini loading.
No disconnect or SET_CONFIGURATION. Input translation still uses a keyboard timer.
Look for 06 (snapshot/watch), 10 (candidate), 19 (start), 42 (armed), 50 (ready).
Successful compilation and PE checks do not prove compatibility with firmware.
Each profile requires separate verification and MOK hash enrollment.
Adapted from SkorionOS and jlobue10 UsbXbox360Dxe under BSD-2-Clause-Patent.

07 observes 2DC8:6013 HID standby and 310B every 500 ms for 120 ticks.
6013 is detection only. Do not send vendor commands or interpret it as XInput.
08/09 request targeted connection on an unbound 310B XInput handle.
51/52 sync interrupt IN before/after, 2ms requested timeout, next timer after 20ms.
53 transport failure, 54 valid state, 55 first six button changes, 56 ignored
header, 57/58 stopped, 60 disconnect. No background file writes in Safe.
Firmware can ignore timeouts or fail to expose re-enumerated devices to rEFInd.
