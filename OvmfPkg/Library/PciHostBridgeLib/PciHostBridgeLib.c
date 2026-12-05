/** @file
  OVMF's instance of the PCI Host Bridge Library.

  Copyright (C) 2016, Red Hat, Inc.
  Copyright (c) 2016, Intel Corporation. All rights reserved.<BR>

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/
#include <IndustryStandard/Alioth.h>                  // ALIOTH_HOSTBRIDGE_D...
#include <IndustryStandard/Pci.h>                     // PCI_MAX_BUS
#include <IndustryStandard/Q35MchIch9.h>              // INTEL_Q35_MCH_DEVIC...
#include <Library/BaseMemoryLib.h>                    // ZeroMem()
#include <Library/PcdLib.h>                           // PcdGet64()
#include <Library/PciHostBridgeLib.h>                 // PCI_ROOT_BRIDGE_APE...
#include <Library/PciHostBridgeUtilityLib.h>          // PciHostBridgeUtilit...
#include <Protocol/PciHostBridgeResourceAllocation.h> // EFI_PCI_HOST_BRIDGE...
#include <Protocol/PciRootBridgeIo.h>                 // EFI_PCI_ATTRIBUTE_I...

STATIC PCI_ROOT_BRIDGE_APERTURE  mNonExistAperture = { MAX_UINT64, 0 };

/**
  Return all the root bridge instances in an array.

  @param Count  Return the count of root bridge instances.

  @return All the root bridge instances in an array.
          The array should be passed into PciHostBridgeFreeRootBridges()
          when it's not used.
**/
PCI_ROOT_BRIDGE *
EFIAPI
PciHostBridgeGetRootBridges (
  UINTN  *Count
  )
{
  UINT16                    HostBridgeDevId;
  UINT64                    Attributes;
  UINT64                    AllocationAttributes;
  UINT64                    Mmio64Base;
  UINT64                    Mmio64Size;
  PCI_ROOT_BRIDGE_APERTURE  Io;
  PCI_ROOT_BRIDGE_APERTURE  Mem;
  PCI_ROOT_BRIDGE_APERTURE  MemAbove4G;
  PCI_ROOT_BRIDGE_APERTURE  PMem;
  PCI_ROOT_BRIDGE_APERTURE  PMemAbove4G;

  ZeroMem (&Io, sizeof (Io));
  ZeroMem (&Mem, sizeof (Mem));
  CopyMem (&MemAbove4G, &mNonExistAperture, sizeof (mNonExistAperture));
  CopyMem (&PMem, &mNonExistAperture, sizeof (mNonExistAperture));
  CopyMem (&PMemAbove4G, &mNonExistAperture, sizeof (mNonExistAperture));

  HostBridgeDevId = PcdGet16 (PcdOvmfHostBridgePciDevId);
  Mmio64Base      = PcdGet64 (PcdPciMmio64Base);
  Mmio64Size      = PcdGet64 (PcdPciMmio64Size);

  Attributes = EFI_PCI_ATTRIBUTE_IDE_PRIMARY_IO |
               EFI_PCI_ATTRIBUTE_IDE_SECONDARY_IO |
               EFI_PCI_ATTRIBUTE_ISA_IO_16 |
               EFI_PCI_ATTRIBUTE_ISA_MOTHERBOARD_IO |
               EFI_PCI_ATTRIBUTE_VGA_MEMORY |
               EFI_PCI_ATTRIBUTE_VGA_IO_16 |
               EFI_PCI_ATTRIBUTE_VGA_PALETTE_IO_16;

  if (HostBridgeDevId == ALIOTH_HOSTBRIDGE_DEVICE_ID) {
    AllocationAttributes = 0;
    PMem.Base            = ALIOTH_PCIE_MMIO_32_PREF_BASE;
    PMem.Limit           = ALIOTH_PCIE_MMIO_32_PREF_BASE +
                           ALIOTH_PCIE_MMIO_32_PREF_SIZE - 1;
    if (Mmio64Size > SIZE_1GB) {
      AllocationAttributes |= EFI_PCI_HOST_BRIDGE_MEM64_DECODE;
      MemAbove4G.Base       = Mmio64Base;
      MemAbove4G.Limit      = Mmio64Base + SIZE_1GB - 1;
      PMemAbove4G.Base      = MemAbove4G.Limit + 1;
      PMemAbove4G.Limit     = Mmio64Base + Mmio64Size - 1;
    } else if (Mmio64Size > 0) {
      AllocationAttributes |= EFI_PCI_HOST_BRIDGE_MEM64_DECODE;
      MemAbove4G.Base       = Mmio64Base;
      MemAbove4G.Limit      = Mmio64Base + Mmio64Size - 1;
    }
  } else {
    AllocationAttributes = EFI_PCI_HOST_BRIDGE_COMBINE_MEM_PMEM;
    if (Mmio64Size > 0) {
      AllocationAttributes |= EFI_PCI_HOST_BRIDGE_MEM64_DECODE;
      MemAbove4G.Base       = Mmio64Base;
      MemAbove4G.Limit      = Mmio64Base + Mmio64Size - 1;
    }
  }

  Io.Base   = PcdGet64 (PcdPciIoBase);
  Io.Limit  = PcdGet64 (PcdPciIoBase) + (PcdGet64 (PcdPciIoSize) - 1);
  Mem.Base  = PcdGet64 (PcdPciMmio32Base);
  Mem.Limit = PcdGet64 (PcdPciMmio32Base) + (PcdGet64 (PcdPciMmio32Size) - 1);

  return PciHostBridgeUtilityGetRootBridges (
           Count,
           Attributes,
           AllocationAttributes,
           FALSE,
           (HostBridgeDevId != INTEL_Q35_MCH_DEVICE_ID) &&
           (HostBridgeDevId != ALIOTH_HOSTBRIDGE_DEVICE_ID),
           0,
           PCI_MAX_BUS,
           &Io,
           &Mem,
           &MemAbove4G,
           &PMem,
           &PMemAbove4G
           );
}

/**
  Free the root bridge instances array returned from
  PciHostBridgeGetRootBridges().

  @param  The root bridge instances array.
  @param  The count of the array.
**/
VOID
EFIAPI
PciHostBridgeFreeRootBridges (
  PCI_ROOT_BRIDGE  *Bridges,
  UINTN            Count
  )
{
  PciHostBridgeUtilityFreeRootBridges (Bridges, Count);
}

/**
  Inform the platform that the resource conflict happens.

  @param HostBridgeHandle Handle of the Host Bridge.
  @param Configuration    Pointer to PCI I/O and PCI memory resource
                          descriptors. The Configuration contains the resources
                          for all the root bridges. The resource for each root
                          bridge is terminated with END descriptor and an
                          additional END is appended indicating the end of the
                          entire resources. The resource descriptor field
                          values follow the description in
                          EFI_PCI_HOST_BRIDGE_RESOURCE_ALLOCATION_PROTOCOL
                          .SubmitResources().
**/
VOID
EFIAPI
PciHostBridgeResourceConflict (
  EFI_HANDLE  HostBridgeHandle,
  VOID        *Configuration
  )
{
  PciHostBridgeUtilityResourceConflict (Configuration);
}
