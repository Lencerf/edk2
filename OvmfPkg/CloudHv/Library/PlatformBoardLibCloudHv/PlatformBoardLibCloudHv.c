/** @file
  Cloud Hypervisor implementation of OvmfPlatformBoardLib.

  Copyright (c) 2021 - 2024, Intel Corporation. All rights reserved.<BR>
  Copyright (c) 2026, Google LLC. All rights reserved.<BR>

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#include <PiPei.h>
#include <IndustryStandard/CloudHv.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/OvmfPlatformBoardLib.h>
#include <Library/PcdLib.h>
#include <Library/PciLib.h>
#include <OvmfPlatforms.h>

STATIC
VOID
AddIoMemoryBaseSizeHob (
  IN EFI_PHYSICAL_ADDRESS  MemoryBase,
  IN UINT64                MemorySize
  )
{
  BuildResourceDescriptorHob (
    EFI_RESOURCE_MEMORY_MAPPED_IO,
    EFI_RESOURCE_ATTRIBUTE_PRESENT     |
    EFI_RESOURCE_ATTRIBUTE_INITIALIZED |
    EFI_RESOURCE_ATTRIBUTE_UNCACHEABLE |
    EFI_RESOURCE_ATTRIBUTE_TESTED,
    MemoryBase,
    MemorySize
    );
}

VOID
EFIAPI
PlatformBoardDetectHostBridge (
  IN OUT EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  )
{
  PlatformInfoHob->HostBridgeDevId = PciRead16 (OVMF_HOSTBRIDGE_DID);
}

EFI_STATUS
EFIAPI
PlatformBoardScanE820 (
  IN     E820_SCAN_CALLBACK     Callback,
  IN OUT EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  )
{
  return EFI_UNSUPPORTED;
}

PLATFORM_ADDRESS_WIDTH_MODE
EFIAPI
PlatformBoardGetAddressWidthMode (
  IN CONST EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  )
{
  return PlatformAddressWidthMaximizePci64;
}

VOID
EFIAPI
PlatformBoardInitUc32Base (
  IN OUT EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  )
{
  PlatformInfoHob->Uc32Size = CLOUDHV_MMIO_HOLE_SIZE;
  PlatformInfoHob->Uc32Base = CLOUDHV_MMIO_HOLE_ADDRESS;
}

VOID
EFIAPI
PlatformBoardInitMemMap (
  IN OUT EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  )
{
  UINT64  PciIoBase;
  UINT64  PciIoSize;
  UINT32  PciBase;
  UINT32  PciSize;

  PciIoBase = 0xC000;
  PciIoSize = 0x4000;

  ASSERT (PlatformInfoHob->LowMemory <= PlatformInfoHob->Uc32Base);
  PciBase = PlatformInfoHob->Uc32Base;
  PciSize = 0xFC000000 - PciBase;

  AddIoMemoryBaseSizeHob (PciBase, PciSize);

  PlatformInfoHob->PcdPciMmio32Base = PciBase;
  PlatformInfoHob->PcdPciMmio32Size = PciSize;

  AddIoMemoryBaseSizeHob (0xFEC00000, SIZE_4KB);      // io-apic
  AddIoMemoryBaseSizeHob (0xFED00000, SIZE_4KB);      // hpet
  AddIoMemoryBaseSizeHob (0xFED40000, SIZE_4KB * 16); // tpm
  AddIoMemoryBaseSizeHob (PcdGet32 (PcdCpuLocalApicBaseAddress), SIZE_1MB);

  BuildResourceDescriptorHob (
    EFI_RESOURCE_IO,
    EFI_RESOURCE_ATTRIBUTE_PRESENT     |
    EFI_RESOURCE_ATTRIBUTE_INITIALIZED,
    PciIoBase,
    PciIoSize
    );

  PlatformInfoHob->PcdPciIoBase = PciIoBase;
  PlatformInfoHob->PcdPciIoSize = PciIoSize;
}

VOID
EFIAPI
PlatformBoardMiscInit (
  IN OUT EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  )
{
  DEBUG ((DEBUG_INFO, "%a: Cloud Hypervisor is done.\n", __func__));
}

UINTN
EFIAPI
PlatformBoardGetCpuHotplugBase (
  IN CONST EFI_HOB_PLATFORM_INFO  *PlatformInfoHob
  )
{
  return 0;
}
