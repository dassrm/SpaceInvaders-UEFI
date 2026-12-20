// UEFI adapter. EDK II calls UefiMain after running library constructors.
#include <Uefi.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/GraphicsOutput.h>

typedef EFI_GRAPHICS_OUTPUT_BLT_PIXEL Pixel;
#include "Draw.h"

STATIC_ASSERT(W > 0 && H > 0 && W <= MAX_UINTN / H / sizeof(Pixel),
              "Frame size must fit in UINTN");

static EFI_STATUS RunGame(EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop, EFI_EVENT Timer,
                          UINTN Width, UINTN Height) {
  Pixel Black = {0, 0, 0, 0};
  EFI_STATUS Status = Gop->Blt(Gop, &Black, EfiBltVideoFill, 0, 0, 0, 0,
                               Width, Height, 0);
  key(13);
  mode = MENU;
  while (!EFI_ERROR(Status)) {
    UINTN Index;
    Status = gBS->WaitForEvent(1, &Timer, &Index);
    if (EFI_ERROR(Status))
      return Status;

    // Limit work per tick so auto-repeat cannot stall the simulation.
    for (UINTN i = 0; i < 16; i++) {
      EFI_INPUT_KEY Input;
      Status = gST->ConIn->ReadKeyStroke(gST->ConIn, &Input);
      if (Status == EFI_NOT_READY)
        break;
      if (EFI_ERROR(Status))
        return Status;
      if (Input.ScanCode == SCAN_ESC || Input.UnicodeChar == 27)
        return EFI_SUCCESS;
      key(Input.ScanCode == SCAN_LEFT    ? 'a'
          : Input.ScanCode == SCAN_RIGHT ? 'd'
                                         : Input.UnicodeChar);
    }
    step();
    draw();
    Status = Gop->Blt(Gop, &pixels[0][0], EfiBltBufferToVideo, 0, 0,
                      (Width - W) / 2, (Height - H) / 2, W, H, sizeof(*pixels));
  }
  return Status;
}

EFI_STATUS EFIAPI UefiMain(IN EFI_HANDLE ImageHandle,
                           IN EFI_SYSTEM_TABLE *SystemTable) {
  (VOID)ImageHandle;
  (VOID)SystemTable;
  // UefiBootServicesTableLib has initialized gBS and gST.
  EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop;
  EFI_STATUS Status = gBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid,
                                         NULL, (VOID **)&Gop);
  if (EFI_ERROR(Status))
    return Status;
  if (!Gop->Mode || !Gop->Mode->Info)
    return EFI_UNSUPPORTED;
  UINTN Width = Gop->Mode->Info->HorizontalResolution;
  UINTN Height = Gop->Mode->Info->VerticalResolution;
  if (Width < W || Height < H)
    return EFI_UNSUPPORTED;

  pixels = AllocateZeroPool(H * sizeof(*pixels));
  if (pixels == NULL)
    return EFI_OUT_OF_RESOURCES;
  EFI_EVENT Timer;
  Status = gBS->CreateEvent(EVT_TIMER, TPL_APPLICATION, NULL, NULL, &Timer);
  if (!EFI_ERROR(Status)) {
    Status = gBS->SetTimer(Timer, TimerPeriodic, 333333); // ~30 Hz
    if (!EFI_ERROR(Status)) {
      BOOLEAN Cursor = gST->ConOut->Mode->CursorVisible;
      gST->ConOut->EnableCursor(gST->ConOut, FALSE);
      Status = RunGame(Gop, Timer, Width, Height);
      gBS->SetTimer(Timer, TimerCancel, 0);
      gST->ConOut->ClearScreen(gST->ConOut);
      gST->ConOut->EnableCursor(gST->ConOut, Cursor);
    }
    gBS->CloseEvent(Timer);
  }
  FreePool(pixels);
  pixels = NULL;
  return Status;
}
