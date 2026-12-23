# X64 diagnostic build

The Actions artifact includes the EFI driver, SHA256SUMS and layout.txt.
The layout check requires 4096-byte PE section and file alignment.
Passing this check does not establish compatibility with a specific firmware.

Read EFI/Xbox360/driver_YYYYMMDD.log on the boot device after testing.
Look for the USB snapshot count and 8BitDo VID, PID, interface class,
subclass, protocol and endpoint count. This snapshot precedes binding.
A listed device may still be owned by another driver. Compare its handle
with Supported USB open and DriverBindingStart within the same boot.
A successful binding installation alone does not confirm input events.
