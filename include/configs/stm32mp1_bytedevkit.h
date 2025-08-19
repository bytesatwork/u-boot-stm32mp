/* SPDX-License-Identifier: GPL-2.0+ OR BSD-3-Clause */
/*
 * Copyright (C) 2025 bytesatwork AG - https://www.bytesatwork.io
 *
 * based on stm32mp1.h:
 * Copyright (C) 2018, STMicroelectronics - All Rights Reserved
 *
 * Configuration settings for the STM32MP15x CPU
 */

#ifndef __CONFIG_H
#define __CONFIG_H
#include <linux/sizes.h>
#include <asm/arch/stm32.h>

/*
 * Configuration of the external SRAM memory used by U-Boot
 */
#define CFG_SYS_SDRAM_BASE			STM32_DDR_BASE

#define MMC_BOOT_CMD \
	"mmc_boot=load mmc ${mmc_dev} ${fdt_addr_r} ${dtbfile} || exit; " \
	"load mmc ${mmc_dev} ${kernel_addr_r} ${kernelfile} || exit; " \
	"run mmc_args; " \
	"bootm ${kernel_addr_r} - ${fdt_addr_r};\0"

/*
 * memory layout for 32M uncompressed/compressed kernel,
 * 1M fdt, 1M script, 1M pxe and 1M for splashimage
 * and the ramdisk at the end.
 */
#define CFG_EXTRA_ENV_SETTINGS \
	"mmc_dev=0:7\0" \
	"mmc_root=/dev/mmcblk0p7\0" \
	"kernelfile=/boot/uImage\0" \
	"stdin=serial\0" \
	"stdout=serial\0" \
	"stderr=serial\0" \
	"bootdelay=1\0" \
	"tfa_file=tf-a-stm32mp157c-bytedevkit-v1-3-opteemin-nor.stm32\0" \
	"tfa_metadata_file=metadata.bin\0" \
	"fip_file=fip-stm32mp157c-bytedevkit-v1-3-opteemin-nor.bin\0" \
	"tfa_offset=0x40000\0" \
	"meta_offset1=0x80000\0" \
	"meta_offset2=0xc0000\0" \
	"fip_offset1=0x100000\0" \
	"fip_offset2=0x500000\0" \
	"loadaddr=" __stringify(CONFIG_SYS_LOAD_ADDR) "\0" \
	"spl_uboot_size=0x900000\0" \
	"kernel_addr_r=0xc2000000\0" \
	"fdt_addr_r=0xc4000000\0" \
	"scriptaddr=0xc4100000\0" \
	"pxefile_addr_r=0xc4200000\0" \
	"splashimage=0xc4300000\0"  \
	"ramdisk_addr_r=0xc4400000\0" \
	"bootlimit=0\0" \
	"console=ttySTM0,115200\0" \
	"default_args=rootwait rw vt.global_cursor_default=0 consoleblank=0\0" \
	"mmc_args=setenv bootargs ${default_args} console=${console} " \
		"root=${mmc_root} quiet ${bootargs_append}; \0" \
	"select_dtb=if hwid check; " \
		"then " \
			"setenv dtbfile \"" \
			"/boot/stm32mp157c-bytedevkit-" \
			"v${board_major}-${board_minor}.dtb\"; " \
		"else " \
			"setenv dtbfile " \
			"\"/boot/stm32mp157c-bytedevkit-v1-1.dtb\";" \
		"fi;\0" \
	"update_spiflash=echo Updating SPI Flash ...; " \
		"sf probe 0; " \
		"sf erase 0 +${spl_uboot_size}; " \
		"mmc rescan; " \
		"ext4load mmc 0:7 ${loadaddr} ${tfa_file} || exit; "\
		"sf write ${loadaddr} 0 ${filesize}; " \
		"sf write ${loadaddr} ${tfa_offset} ${filesize}; " \
		"ext4load mmc 0:7 ${loadaddr} ${tfa_metadata_file} || exit; "\
		"sf write ${loadaddr} ${meta_offset1} ${filesize}; " \
		"sf write ${loadaddr} ${meta_offset2} ${filesize}; " \
		"ext4load mmc 0:7 ${loadaddr} ${fip_file} || exit; "\
		"sf write ${loadaddr} ${fip_offset1} ${filesize}; " \
		"sf write ${loadaddr} ${fip_offset2} ${filesize};\0" \
	MMC_BOOT_CMD

#define BAW_CONFIG_BUILTIN_PCB    M5_PCB_REV_1_2
#define BAW_CONFIG_BUILTIN_RAM    M5_RAM_K4B4G1646DBIK0
#define BAW_CONFIG_BUILTIN_FLASH  EMMC_8GB

#endif /* __CONFIG_H */
