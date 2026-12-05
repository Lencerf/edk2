/** @file
  Alioth Platform specific constants.

  Copyright (c) 2024, Google LLC. All rights reserved.

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#ifndef ALIOTH_H_
#define ALIOTH_H_

#define ALIOTH_HOSTBRIDGE_DEVICE_ID        0x1480
#define ALIOTH_ACPI_SHUTDOWN_IO_ADDRESS    0x0600
#define ALIOTH_ACPI_TIMER_IO_ADDRESS       0x0608

#define ALIOTH_PCIE_MMIO_32_PREF_BASE      0x80000000
#define ALIOTH_PCIE_MMIO_32_PREF_SIZE      0x20000000
#define ALIOTH_PCIE_MMIO_32_NON_PREF_BASE  0xA0000000
#define ALIOTH_PCIE_MMIO_32_NON_PREF_SIZE  0x20000000

#define ALIOTH_MMIO_32_BASE                0x80000000
#define ALIOTH_MMIO_32_SIZE                0x70000000

#endif // ALIOTH_H_
