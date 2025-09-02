/* SPDX-License-Identifier: GPL-2.0-or-later OR BSD-3-Clause */
/*
 * Copyright (C) 2025 bytesatwork AG - https://www.bytesatwork.io
 *
 * Based on stm32mp25_st_common.h and stm32mp25_common.h
 *
 * Copyright (C) 2022, STMicroelectronics - All Rights Reserved
 *
 * Configuration settings for the STMicroelectonics STM32MP25x boards
 */

#ifndef __CONFIG_STM32MP2_BYTEDEVKIT_H
#define __CONFIG_STM32MP2_BYTEDEVKIT_H
#include <linux/sizes.h>
#include <asm/arch/stm32.h>

/*
 * Configuration of the external SRAM memory used by U-Boot
 */
#define CFG_SYS_SDRAM_BASE	STM32_DDR_BASE

#define MMC_BOOT_CMD \
	"mmc_boot=load mmc ${mmc_dev} ${fdt_addr_r} ${dtbfile} || exit; " \
	"load mmc ${mmc_dev} ${kernel_addr_r} ${kernelfile} || exit; " \
	"run mmc_args; " \
	"booti ${kernel_addr_r} - ${fdt_addr_r};\0"

#define CFG_EXTRA_ENV_SETTINGS \
	"mmc_dev=0:7\0" \
	"mmc_root=/dev/mmcblk0p7\0" \
	"kernelfile=/boot/Image\0" \
	"dtbfile=/boot/"  __stringify(CONFIG_DEFAULT_DEVICE_TREE) ".dtb\0" \
	"stdin=serial\0" \
	"stdout=serial\0" \
	"stderr=serial\0" \
	"loadaddr=" __stringify(CONFIG_SYS_LOAD_ADDR) "\0" \
	"kernel_addr_r=0x8a000000\0" \
	"fdt_addr_r=0x90000000\0" \
	"scriptaddr=0x90100000\0" \
	"pxefile_addr_r=0x90200000\0" \
	"ramdisk_addr_r=0x90400000\0" \
	"bootlimit=0\0" \
	"console=ttySTM0,115200\0" \
	"default_args=rootwait rw vt.global_cursor_default=0 consoleblank=0\0" \
	"mmc_args=setenv bootargs ${default_args} console=${console} " \
		"root=${mmc_root} quiet ${bootargs_append}; \0" \
	MMC_BOOT_CMD

#define BAW_CONFIG_BUILTIN_PCB		M10_PCB_REV_0_1
#define BAW_CONFIG_BUILTIN_RAM		M10_RAM_MT53D512M16D1DS_046
#define BAW_CONFIG_BUILTIN_FLASH	EMMC_128GB

#endif
