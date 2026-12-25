# Patriot 5.0
UsbXbox360Dxe.inf now builds Patriot50.c only with the logging helper.
MINIMAL returns success. No USB, file logging, events or installed input.
DETECT logs one descriptor inventory. DIRECT needs 2DC8:310B interface 0 FF/5D/01 at boot.
No driver binding, forced connection, console replacement, USB notification or callback file I/O.
DIRECT publishes a separate Simple Text Input handle. Firmware may ignore it.
Poll after five seconds, then 30ms relative timer, requested 2ms timeout. No hot plug.
Experimental. Use keyboard and keep firmware Windows boot available.
