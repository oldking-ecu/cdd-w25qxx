/**
 * @file w25qxx.c
 * @author wwyyy (1046685883@qq.com)
 * @link https://gitee.com/oldking-ecu
 * @brief
 * @version 1.0
 * @date 2026-05-05
 *
 * @copyright Copyright (c) 2015-2026 oldking-ecu, All rights reserved
 *
 * @fileid method
 * @filehash 2.1C451AE417D0C7D94223006B8121CA3E6DF28CA6F672A5F094D25B365637630F
 * @timestamp 2026-05-05T17:43:21
 */
#include "w25qxx.h"
#include "string.h"
#include "public.h"
#include "mcu_hal.h"

/*
 * flash define
 */
#define W25Q80           0xEF13
#define W25Q16           0xEF14
#define W25Q32           0xEF15
#define W25Q64           0xEF16
#define W25Q128          0xEF17
#define SPIF_SECTOR_SIZE 4096
#define SPIF_PAGE_SIZE   256

#define SPIF_WRITEENABLE  0x06
#define SPIF_WRITEDISABLE 0x04
/* s7-s0 */
#define SPIF_READSTATUSREG1  0x05
#define SPIF_WRITESTATUSREG1 0x01
/* s15-s8 */
#define SPIF_READSTATUSREG2  0x35
#define SPIF_WRITESTATUSREG2 0x31
/* s23-s16 */
#define SPIF_READSTATUSREG3  0x15
#define SPIF_WRITESTATUSREG3 0x11
#define SPIF_READDATA        0x03
#define SPIF_FASTREADDATA    0x0B
#define SPIF_FASTREADDUAL    0x3B
#define SPIF_PAGEPROGRAM     0x02
/* block size:64kb */
#define SPIF_BLOCKERASE       0xD8
#define SPIF_SECTORERASE      0x20
#define SPIF_CHIPERASE        0xC7
#define SPIF_POWERDOWN        0xB9
#define SPIF_RELEASEPOWERDOWN 0xAB
#define SPIF_DEVICEID         0xAB
#define SPIF_MANUFACTDEVICEID 0x90
#define SPIF_JEDECDEVICEID    0x9F
#define FLASH_SPI_DUMMY_BYTE  0xA5

/**
 * @brief 状态定义(分配RW_MEM
 *
 */
MODULE_INF_TYPE(W25Qxx)
MODULE_INF(W25Qxx);

/**
 * @brief
 *
 */
#ifdef MINIMUM_RAM__
	#define GCFG(Member) (MODULE_INF(W25Qxx).CfgPtr->Member)
#else
	#define GCFG(Member) (MODULE_INF(W25Qxx).Config.Member)
#endif
#define GINF           (MODULE_INF(W25Qxx))
#define INSCFG(Member) ((GCFG(InsCfgPtr) + ins)->Member)
#define INSINF(Member) ((GCFG(InsInfPtr) + ins)->Member)

/**
 * @brief 读取设备ID
 *
 * @param ins:
 * @return uint8:
 */
static uint8 W25Qxx_ReadDevId(uint8 ins)
{
	uint8 id;
	McuMspi_CsEnable(INSCFG(MspiInsId));
	McuMspi_Transmit(INSCFG(MspiInsId), SPIF_RELEASEPOWERDOWN);
	McuMspi_Transmit(INSCFG(MspiInsId), 0x00);
	McuMspi_Transmit(INSCFG(MspiInsId), 0x00);
	McuMspi_Transmit(INSCFG(MspiInsId), 0x00);
	id = McuMspi_Transmit(INSCFG(MspiInsId), 0x00);
	McuMspi_CsDisable(INSCFG(MspiInsId));
	return id;
}

/**
 * @brief
 *
 * @param ins:
 * @return uint16:
 */
static uint16 W25Qxx_ReadManufacturerId(uint8 ins)
{
	uint16 id;
	McuMspi_CsEnable(INSCFG(MspiInsId));
	McuMspi_Transmit(INSCFG(MspiInsId), SPIF_MANUFACTDEVICEID);
	McuMspi_Transmit(INSCFG(MspiInsId), 0x00);
	McuMspi_Transmit(INSCFG(MspiInsId), 0x00);
	McuMspi_Transmit(INSCFG(MspiInsId), 0x00);
	id = McuMspi_Transmit(INSCFG(MspiInsId), 0x00);
	id <<= 8;
	id |= McuMspi_Transmit(INSCFG(MspiInsId), 0x00);
	McuMspi_CsDisable(INSCFG(MspiInsId));
	return id;
}

/**
 * @brief
 *
 * @param ins:
 */
static void W25Qxx_WriteReg(uint8 ins, uint8 cmd)
{
	McuMspi_CsEnable(INSCFG(MspiInsId));
	McuMspi_Transmit(INSCFG(MspiInsId), cmd);
	McuMspi_CsDisable(INSCFG(MspiInsId));
}

/**
 * @brief  read sr1 register
 * @param  none
 * @retval none
 */
static uint8 W25Qxx_ReadReg(uint8 ins, uint8 reg)
{
	uint8 breadbyte;
	McuMspi_CsEnable(INSCFG(MspiInsId));
	McuMspi_Transmit(INSCFG(MspiInsId), reg);
	breadbyte = McuMspi_Transmit(INSCFG(MspiInsId), 0xFF);
	McuMspi_CsDisable(INSCFG(MspiInsId));
	return (breadbyte);
}

/**
 * @brief
 *
 * @param ins:
 * @param pbuffer:
 * @param write_addr:
 * @param length:
 */
static void W25Qxx_WritePage(uint8 ins, uint32 write_addr, uint8 *pbuffer, uint32 length)
{
	W25Qxx_WriteReg(ins, SPIF_WRITEENABLE);
	while (W25Qxx_ReadReg(ins, SPIF_READSTATUSREG1) & 0x01)
		;
	McuMspi_CsEnable(INSCFG(MspiInsId));
	McuMspi_Transmit(INSCFG(MspiInsId), SPIF_PAGEPROGRAM);
	McuMspi_Transmit(INSCFG(MspiInsId), (uint8)((write_addr) >> 16));
	McuMspi_Transmit(INSCFG(MspiInsId), (uint8)((write_addr) >> 8));
	McuMspi_Transmit(INSCFG(MspiInsId), (uint8)write_addr);
	McuMspi_TransmitContinue(INSCFG(MspiInsId), pbuffer, NULL, length);
	McuMspi_CsDisable(INSCFG(MspiInsId));
	while (W25Qxx_ReadReg(ins, SPIF_READSTATUSREG1) & 0x01)
		;
}

/**
 * @brief
 *
 * @param ins:
 * @return uint8:
 */
static uint8 W25Qxx_WriteTest(uint8 ins)
{
	uint8 test = 0;
	W25Qxx_Read(ins, INSINF(Capacity) - 1, &test, 1);
	if (0xA5 == test)
		return 0;
	W25Qxx_Erase(ins, INSINF(Capacity) - SPIF_SECTOR_SIZE);
	test = 0xA5;
	W25Qxx_Write(ins, INSINF(Capacity) - 1, &test, 1);
	test = 0;
	W25Qxx_Read(ins, INSINF(Capacity) - 1, &test, 1);
	return (0xA5 == test ? 0 : 1);
}

/**
 * @brief 初始化
 *
 * @param cfgPtr:
 */
void MODULE_INIT_FUN(W25Qxx)(const MODULE_CFG_TYPE(W25Qxx) * cfgPtr)
{
	uint8 ins;

	memset(&MODULE_INF(W25Qxx), 0, sizeof(MODULE_INF(W25Qxx)));
	if (NULL == cfgPtr)
		return;
#ifdef MINIMUM_RAM__
	MODULE_INF(W25Qxx).CfgPtr = cfgPtr;
#else
	memcpy((void *)&MODULE_INF(W25Qxx).Config, cfgPtr, sizeof(MODULE_CFG_TYPE(W25Qxx)));
#endif
	memset((void *)GCFG(InsInfPtr), 0, sizeof(MODULE_INS_INF_TYPE(W25Qxx)) * GCFG(InsNum));
	for (ins = 0; ins < GCFG(InsNum); ins++) {
		INSINF(DevId) = W25Qxx_ReadDevId(ins);
		INSINF(ManufacturedId) = W25Qxx_ReadManufacturerId(ins);
		if ((W25Q80 & 0xFF) == INSINF(DevId)) {
			INSINF(Capacity) = 1024 * 1024;    // 1MB
		} else if ((W25Q16 & 0xFF) == INSINF(DevId)) {
			INSINF(Capacity) = 2 * 1024 * 1024;    // 2MB
		} else if ((W25Q32 & 0xFF) == INSINF(DevId)) {
			INSINF(Capacity) = 4 * 1024 * 1024;    // 4MB
		} else if ((W25Q64 & 0xFF) == INSINF(DevId)) {
			INSINF(Capacity) = 8 * 1024 * 1024;    // 8MB
		} else if ((W25Q128 & 0xFF) == INSINF(DevId)) {
			INSINF(Capacity) = 16 * 1024 * 1024;    // 16MB
		}
		if (INSCFG(TestLastSector) && W25Qxx_WriteTest(ins))
			continue;
		if (INSINF(Capacity)) {
			INSINF(InitOk) = 1;
		}
	}
}

/**
 * @brief 返回实例的状态指针
 *
 * @param ins:
 * @return W25Qxx_InsInfType*:
 */
MODULE_INS_INF_TYPE(W25Qxx) * MODULE_GET_INSINF_PTR_FUN(W25Qxx)(uint8 ins)
{
	if (NULL == GCFG(InsInfPtr) || ins > GCFG(InsNum))
		return NULL;
	return GCFG(InsInfPtr) + ins;
}

/**
 * @brief 返回模块实例配置指针
 *
 * @param ins:
 * @return const W25Qxx_InsCfgType*:
 */
const MODULE_INS_CFG_TYPE(W25Qxx) * MODULE_GET_INSCFG_PTR_FUN(W25Qxx)(uint8 ins)
{
	if (NULL == GCFG(InsCfgPtr) || ins > GCFG(InsNum))
		return NULL;
	return GCFG(InsCfgPtr) + ins;
}

/**
 * @brief 周期Main函数
 *
 */
void MODULE_MAIN_FUN(W25Qxx)(void)
{
	uint8 ins;
	for (ins = 0; ins < GCFG(InsNum); ins++) {
	}
}

/**
 * @brief
 *
 * @param ins:
 * @param addr:
 * @param rdData:
 * @param size:
 * @return uint8:
 */
uint8 W25Qxx_Read(uint8 ins, uint32 addr, void *rdData, uint32 size)
{
	if (NULL == GCFG(InsCfgPtr) || ins > GCFG(InsNum))
		return 1;
	McuMspi_CsEnable(INSCFG(MspiInsId));
	McuMspi_Transmit(INSCFG(MspiInsId), SPIF_READDATA);         /* send instruction */
	McuMspi_Transmit(INSCFG(MspiInsId), (uint8)((addr) >> 16)); /* send 24-bit address */
	McuMspi_Transmit(INSCFG(MspiInsId), (uint8)((addr) >> 8));
	McuMspi_Transmit(INSCFG(MspiInsId), (uint8)addr);
	McuMspi_TransmitContinue(INSCFG(MspiInsId), NULL, rdData, size); /* read data */
	McuMspi_CsDisable(INSCFG(MspiInsId));
	return 0;
}

/**
 * @brief
 *
 * @param ins:
 * @param addr:
 * @param wrData:
 * @param size:
 * @return uint8:
 */
uint8 W25Qxx_Write(uint8 ins, uint32 addr, const void *wrData, uint32 size)
{
	uint32 writeLen;
	uint8 *pbuffer = (uint8 *)wrData;

	if (NULL == GCFG(InsCfgPtr) || ins > GCFG(InsNum))
		return 1;
	while (size) {
		writeLen = SPIF_PAGE_SIZE - (addr & (SPIF_PAGE_SIZE - 1));
		if (writeLen >= size)
			writeLen = size;
		W25Qxx_WritePage(ins, addr, pbuffer, writeLen);
		pbuffer += writeLen;
		addr += writeLen;
		size -= writeLen;
	}
	return 0;
}

/**
 * @brief
 *
 * @param ins:
 * @param addr:
 * @return uint8:
 */
uint8 W25Qxx_Erase(uint8 ins, uint32 addr)
{
	if (NULL == GCFG(InsCfgPtr) || ins > GCFG(InsNum))
		return 1;
	if (addr % SPIF_SECTOR_SIZE)
		return 1;
	W25Qxx_WriteReg(ins, SPIF_WRITEENABLE);
	while (W25Qxx_ReadReg(ins, SPIF_READSTATUSREG1) & 0x01)
		;
	McuMspi_CsEnable(INSCFG(MspiInsId));
	McuMspi_Transmit(INSCFG(MspiInsId), SPIF_SECTORERASE);
	McuMspi_Transmit(INSCFG(MspiInsId), (uint8)((addr) >> 16));
	McuMspi_Transmit(INSCFG(MspiInsId), (uint8)((addr) >> 8));
	McuMspi_Transmit(INSCFG(MspiInsId), (uint8)addr);
	McuMspi_CsDisable(INSCFG(MspiInsId));
	while (W25Qxx_ReadReg(ins, SPIF_READSTATUSREG1) & 0x01)
		;
	return 0;
}
