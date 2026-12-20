#include <Uefi.h>
#include <Protocol/GraphicsOutput.h>

#include "Game.h"

#include "Draw.h"

static EFI_GUID GraphicsGuid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
EFI_STATUS EFIAPI UefiMain(EFI_HANDLE image, EFI_SYSTEM_TABLE *st) {
  (void)image;
  EFI_BOOT_SERVICES *bs = st->BootServices;
  EFI_GRAPHICS_OUTPUT_PROTOCOL *gop;
  EFI_EVENT timer;
  EFI_STATUS s = bs->LocateProtocol(&GraphicsGuid, NULL, (VOID **)&gop);
  if (EFI_ERROR(s))
    return s;
  if (!gop->Mode || !gop->Mode->Info)
    return EFI_UNSUPPORTED;
  UINTN w = gop->Mode->Info->HorizontalResolution,
        h = gop->Mode->Info->VerticalResolution;
  if (w < W || h < H)
    return EFI_UNSUPPORTED;
  s = bs->CreateEvent(EVT_TIMER, TPL_APPLICATION, NULL, NULL, &timer);
  if (EFI_ERROR(s))
    return s;
  s = bs->SetTimer(timer, TimerPeriodic, 333333);
  if (EFI_ERROR(s)) {
    bs->CloseEvent(timer);
    return s;
  }
  EFI_GRAPHICS_OUTPUT_BLT_PIXEL black = {0, 0, 0, 0};
  BOOLEAN cursor = st->ConOut->Mode->CursorVisible;
  st->ConOut->EnableCursor(st->ConOut, FALSE);
  s = gop->Blt(gop, &black, EfiBltVideoFill, 0, 0, 0, 0, w, h, 0);
  key(13);
  mode = MENU;
  while (!EFI_ERROR(s)) {
    UINTN index;
    s = bs->WaitForEvent(1, &timer, &index);
    if (EFI_ERROR(s))
      break;
    for (int i = 0; i < 16; i++) {
      EFI_INPUT_KEY in;
      s = st->ConIn->ReadKeyStroke(st->ConIn, &in);
      if (s == EFI_NOT_READY) {
        s = EFI_SUCCESS;
        break;
      }
      if (EFI_ERROR(s))
        goto done;
      if (in.ScanCode == SCAN_ESC || in.UnicodeChar == 27)
        goto done;
      key(in.ScanCode == SCAN_LEFT    ? 'a'
          : in.ScanCode == SCAN_RIGHT ? 'd'
                                      : in.UnicodeChar);
    }
    step();
    draw();
    s = gop->Blt(gop, (EFI_GRAPHICS_OUTPUT_BLT_PIXEL *)pixels,
                 EfiBltBufferToVideo, 0, 0, (w - W) / 2, (h - H) / 2, W, H, 0);
  }
done:
  bs->SetTimer(timer, TimerCancel, 0);
  bs->CloseEvent(timer);
  st->ConOut->ClearScreen(st->ConOut);
  st->ConOut->EnableCursor(st->ConOut, cursor);
  return s;
}
