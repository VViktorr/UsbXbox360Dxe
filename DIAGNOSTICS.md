# X64 Release and Debug builds

The Actions artifact includes the EFI driver, SHA256SUMS and layout.txt.
The layout check requires 4096-byte PE section and file alignment.
Passing this check does not establish compatibility with a specific firmware.

For DEBUG only, read EFI/Xbox360/driver_YYYYMMDD.log on the boot device after testing.
Look for the USB snapshot count and 8BitDo VID, PID, interface class,
subclass, protocol and endpoint count. The snapshot follows driver registration.
A listed device may still be owned by another driver. Compare its handle
with Supported USB open and DriverBindingStart within the same boot.
A successful binding installation alone does not confirm input events.

Test RELEASE first. It omits file logging and the inventory probe.
DEBUG queues high-TPL messages for deferred writing on the driver volume.
Never install both profiles together. Both artifacts use the same filename.
Each binary requires separate trust verification under Secure Boot.
An existing installer pinned to a different hash must not be used.

Logging, one-time example generation, right stick defaults and Ally
polling changes adapted from https://github.com/jlobue10/UsbXbox360Dxe
under BSD-2-Clause-Patent. USB ID 2DC8:6013 is diagnostic only.
