# Patriot 4.7
RELEASE is Safe. DEBUG adds a read-only USB inventory and bounded synchronous
initialization logging on the image volume (EFI/Xbox360/driver_YYYYMMDD.log,
Patriot-4.7 marker, 96 lines maximum, no flush timer, no interrupt logging).
Both bind only 2dc8:310b interface 0 FF/5D/01. Other interfaces stay with firmware.
D-pad, A/Enter and B/Escape only. No pointer protocol or config.ini loading.
No disconnect or SET_CONFIGURATION. Input translation still uses a keyboard timer.
Look for 06 (entry returned), 10 (candidate), 19 (start), 42 (transfer), 50 (ready).
Successful compilation and PE checks do not prove compatibility with firmware.
Each profile requires separate verification and MOK hash enrollment.
Adapted from SkorionOS and jlobue10 UsbXbox360Dxe under BSD-2-Clause-Patent.
