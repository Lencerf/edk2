/** @file
  Board/VMM-specific platform initialization hooks for OvmfPkg/PlatformInitLib.

  Instances of this library must be BASE-compatible (SEC and PEIM safe) and
  must not depend on PlatformInitLib.

  Copyright (c) 2026, Google LLC. All rights reserved.<BR>
  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#pragma once

#include <Guid/OvmfPlatformInfo.h>

typedef enum {
  //
  // Standard OVMF behavior: honor etc/hardware-info 64-bit PCI MMIO end if
  // present, otherwise compute the minimum needed address width, configure
  // paging level, and clamp to CPUID physical address bits.
  //
  PlatformAddressWidthMinimize = 0,
  //
  // Use CPUID physical address bits directly without configuring a 64-bit
  // PCI MMIO aperture (e.g. Microvm).
  //
  PlatformAddressWidthCpuidOnly,
  //
  // Place PcdPciMmio64Base at FirstNonAddress (above RAM) and expand
  // PcdPciMmio64Size to the full CPUID physical address space (e.g. CloudHv).
  //
  PlatformAddressWidthMaximizePci64,
} PLATFORM_ADDRESS_WIDTH_MODE;

/**
  Detect the platform host bridge / board identity and store it in
  PlatformInfoHob->HostBridgeDevId.

  Called early by PlatformPei and PeilessStartupLib before memory and address
  width initialization. Non-PCI platforms (e.g. Microvm) can set their pseudo
  device ID here without touching legacy PCI config I/O ports.

  @param[in,out] PlatformInfoHob  Platform information HOB to populate.
**/
VOID
EFIAPI
PlatformBoardDetectHostBridge (
  IN OUT EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  );

/**
  Optionally provide a board-specific E820 memory map scan before falling back
  to standard IGVM / PVH / TDX / QEMU fw_cfg ("etc/e820") discovery.

  @param[in]     Callback         Callback invoked for each E820 entry.
  @param[in,out] PlatformInfoHob  Platform information HOB.

  @retval EFI_SUCCESS      The board supplied the memory map.
  @retval EFI_UNSUPPORTED  Use PlatformInitLib's standard memory map scanners.
**/
EFI_STATUS
EFIAPI
PlatformBoardScanE820 (
  IN     E820_SCAN_CALLBACK     Callback,
  IN OUT EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  );

/**
  Return the physical address width sizing policy for this board.

  @param[in] PlatformInfoHob  Platform information HOB.

  @return The PLATFORM_ADDRESS_WIDTH_MODE to apply in
          PlatformAddressWidthInitialization().
**/
PLATFORM_ADDRESS_WIDTH_MODE
EFIAPI
PlatformBoardGetAddressWidthMode (
  IN CONST EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  );

/**
  Initialize PlatformInfoHob->Uc32Base and PlatformInfoHob->Uc32Size.

  PlatformInitLib guarantees PlatformInfoHob->LowMemory has already been
  populated before calling this function. Boards that do not configure a
  32-bit UC MMIO window leave Uc32Base and Uc32Size as 0.

  @param[in,out] PlatformInfoHob  Platform information HOB.
**/
VOID
EFIAPI
PlatformBoardInitUc32Base (
  IN OUT EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  );

/**
  Publish board-specific MMIO, ECAM, and PCI I/O resource descriptor HOBs and
  populate PlatformInfoHob->PcdPciMmio32Base/Size and PcdPciIoBase/Size.

  PlatformInitLib guarantees PlatformInfoHob->LowMemory has already been
  populated before calling this function, and calls PlatformIgvmDataHobs()
  afterward.

  @param[in,out] PlatformInfoHob  Platform information HOB.
**/
VOID
EFIAPI
PlatformBoardInitMemMap (
  IN OUT EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  );

/**
  Perform miscellaneous board/chipset hardware initialization (e.g. A20 gate,
  ACPI PMBA/RCBA/PCIEXBAR setup, or Microvm FDT HOB publication).

  PlatformInitLib builds the CPU HOB unconditionally before calling this hook.

  @param[in,out] PlatformInfoHob  Platform information HOB.
**/
VOID
EFIAPI
PlatformBoardMiscInit (
  IN OUT EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  );

/**
  Return the I/O port base of the QEMU modern CPU hotplug register block, or 0
  if this board does not implement QEMU's CPU hotplug I/O interface.

  @param[in] PlatformInfoHob  Platform information HOB.

  @return Non-zero I/O port base (e.g. ICH9_CPU_HOTPLUG_BASE or
          PIIX4_CPU_HOTPLUG_BASE), or 0 if unsupported.
**/
UINTN
EFIAPI
PlatformBoardGetCpuHotplugBase (
  IN CONST EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  );
