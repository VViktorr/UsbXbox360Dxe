// SPDX-License-Identifier: BSD-2-Clause-Patent
#include "PatriotProfile.h"
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/UsbIo.h>
#include <Protocol/SimpleTextIn.h>
#include <Guid/ConsoleInDevice.h>
#include "Xbox360Log.h"

#ifdef PATRIOT_DIRECT
STATIC EFI_HANDLE Pad;
STATIC UINT8 Endpoint;
STATIC UINTN Capacity;
STATIC EFI_INPUT_KEY Key;
STATIC BOOLEAN Ready;
STATIC UINT16 Last;
STATIC UINTN Failures;
STATIC EFI_EVENT Tick;

STATIC EFI_STATUS EFIAPI
ResetPad (EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This, BOOLEAN Extended)
{
  Ready = FALSE;
  return EFI_SUCCESS;
}

STATIC EFI_STATUS EFIAPI
ReadPad (EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This, EFI_INPUT_KEY *Out)
{
  EFI_TPL Old;
  EFI_STATUS S = EFI_NOT_READY;
  if (Out == NULL) return EFI_INVALID_PARAMETER;
  Old = gBS->RaiseTPL (TPL_NOTIFY);
  if (Ready) {
    *Out = Key;
    Ready = FALSE;
    S = EFI_SUCCESS;
  }
  gBS->RestoreTPL (Old);
  return S;
}

STATIC EFI_SIMPLE_TEXT_INPUT_PROTOCOL Input = { ResetPad, ReadPad, NULL };

STATIC VOID EFIAPI
PollPad (EFI_EVENT Event, VOID *Context)
{
  EFI_USB_IO_PROTOCOL *Io;
  EFI_USB_DEVICE_DESCRIPTOR D;
  EFI_USB_INTERFACE_DESCRIPTOR I;
  UINT8 Data[64];
  UINTN N = Capacity;
  UINT32 R = 0;
  EFI_STATUS S;
  UINT16 Buttons, Pressed;
  EFI_INPUT_KEY Next = {0, 0};

  // No cached protocol pointer across hot unplug. Stop on removal or ID change.
  if (EFI_ERROR (gBS->HandleProtocol (Pad, &gEfiUsbIoProtocolGuid, (VOID **)&Io)) ||
      EFI_ERROR (Io->UsbGetDeviceDescriptor (Io, &D)) ||
      D.IdVendor != 0x2dc8 || D.IdProduct != 0x310b ||
      EFI_ERROR (Io->UsbGetInterfaceDescriptor (Io, &I)) ||
      I.InterfaceNumber != 0 || I.InterfaceClass != 255 ||
      I.InterfaceSubClass != 0x5d || I.InterfaceProtocol != 1) return;
  S = Io->UsbSyncInterruptTransfer (Io, Endpoint, Data, &N, 2, &R);
  if (S == EFI_TIMEOUT || R == EFI_USB_ERR_NAK || R == EFI_USB_ERR_TIMEOUT) {
    Failures = 0;
  } else if (EFI_ERROR (S) || R != 0) {
    if (++Failures >= 3) return;
  } else {
    Failures = 0;
    if (N >= 20 && N <= Capacity && Data[0] == 0 && Data[1] == 20) {
      Buttons = Data[2] | ((UINT16)Data[3] << 8);
      Pressed = Buttons & ~Last;
      Last = Buttons;
      if (Pressed & 1) Next.ScanCode = SCAN_UP;
      else if (Pressed & 2) Next.ScanCode = SCAN_DOWN;
      else if (Pressed & 4) Next.ScanCode = SCAN_LEFT;
      else if (Pressed & 8) Next.ScanCode = SCAN_RIGHT;
      else if (Pressed & 0x1000) Next.UnicodeChar = CHAR_CARRIAGE_RETURN;
      else if (Pressed & 0x2000) Next.ScanCode = SCAN_ESC;
      if (!Ready && (Next.ScanCode || Next.UnicodeChar)) {
        Key = Next;
        Ready = TRUE;
        gBS->SignalEvent (Input.WaitForKey);
      }
    }
  }
  gBS->SetTimer (Event, TimerRelative, 300000);
}

STATIC EFI_STATUS
StartPad (VOID)
{
  EFI_HANDLE H = NULL;
  EFI_STATUS S;
  S = gBS->CreateEvent (0, TPL_APPLICATION, NULL, NULL, &Input.WaitForKey);
  if (EFI_ERROR (S)) return S;
  S = gBS->CreateEvent (EVT_TIMER | EVT_NOTIFY_SIGNAL, TPL_CALLBACK, PollPad, NULL, &Tick);
  if (!EFI_ERROR (S)) {
    S = gBS->InstallMultipleProtocolInterfaces (&H, &gEfiSimpleTextInProtocolGuid,
           &Input, &gEfiConsoleInDeviceGuid, NULL, NULL);
    if (!EFI_ERROR (S)) {
      LOG_INFO ("22 separate input published; first poll in 5s");
      S = gBS->SetTimer (Tick, TimerRelative, 50000000);
      LOG_INFO ("23 timer=%r", S);
      // Remain resident even on timer failure: firmware may hold Input.
      return EFI_SUCCESS;
    }
    gBS->CloseEvent (Tick);
  }
  gBS->CloseEvent (Input.WaitForKey);
  return S;
}
#endif

EFI_STATUS EFIAPI
PatriotEntry (EFI_HANDLE Image, EFI_SYSTEM_TABLE *SystemTable)
{
#ifndef PATRIOT_MINIMAL
  EFI_HANDLE *List = NULL;
  EFI_USB_IO_PROTOCOL *Io;
  EFI_USB_DEVICE_DESCRIPTOR D;
  EFI_USB_INTERFACE_DESCRIPTOR I;
  EFI_USB_ENDPOINT_DESCRIPTOR E;
  EFI_STATUS S;
  UINTN Count = 0, J;
  UINT8 K;
  PatriotBeginTrace (Image);
  LOG_INFO ("02 one inventory only");
  S = gBS->LocateHandleBuffer (ByProtocol, &gEfiUsbIoProtocolGuid, NULL, &Count, &List);
  LOG_INFO ("03 inventory %r count=%u", S, (UINT32)Count);
  if (!EFI_ERROR (S)) {
    for (J = 0; J < Count; ++J) {
      if (EFI_ERROR (gBS->HandleProtocol (List[J], &gEfiUsbIoProtocolGuid, (VOID **)&Io)) ||
          EFI_ERROR (Io->UsbGetDeviceDescriptor (Io, &D)) || D.IdVendor != 0x2dc8 ||
          (D.IdProduct != 0x6013 && D.IdProduct != 0x310b)) continue;
      LOG_INFO ("04 PID=%04x handle=%p", D.IdProduct, List[J]);
      if (EFI_ERROR (Io->UsbGetInterfaceDescriptor (Io, &I))) continue;
      LOG_INFO ("05 IF=%u %02x/%02x/%02x", I.InterfaceNumber, I.InterfaceClass,
                I.InterfaceSubClass, I.InterfaceProtocol);
      if (D.IdProduct != 0x310b || I.InterfaceNumber || I.InterfaceClass != 255 ||
          I.InterfaceSubClass != 0x5d || I.InterfaceProtocol != 1) continue;
      for (K = 0; K < I.NumEndpoints; ++K) {
        if (EFI_ERROR (Io->UsbGetEndpointDescriptor (Io, K, &E))) continue;
        LOG_INFO ("06 endpoint=%02x attr=%02x capacity=%u interval=%u",
                  E.EndpointAddress, E.Attributes, E.MaxPacketSize, E.Interval);
#ifdef PATRIOT_DIRECT
        if (!Pad && (E.EndpointAddress & 0x80) && (E.EndpointAddress & 15) &&
            (E.Attributes & 3) == 3 && E.MaxPacketSize >= 20 && E.MaxPacketSize <= 64) {
          Pad = List[J];
          Endpoint = E.EndpointAddress;
          Capacity = E.MaxPacketSize;
        }
#endif
      }
    }
    gBS->FreePool (List);
  }
#ifdef PATRIOT_DIRECT
  if (Pad) {
    LOG_INFO ("21 DIRECT preparing separate input");
    S = StartPad ();
    if (EFI_ERROR (S)) LOG_WARN ("24 input setup failed %r", S);
  } else {
    LOG_WARN ("20 no usable 310B at startup; inactive");
  }
#else
  LOG_INFO ("10 DETECT finished, no timer or input");
#endif
#endif
  return EFI_SUCCESS;
}
