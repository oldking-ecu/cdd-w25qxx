/**
 * @file w25qxx.h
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
 * @timestamp 2026-05-05T17:43:11
 */
#ifndef W25QXX_H__
#define W25QXX_H__
#include "type.h"
#include "code_file_std.h"

/**
 * @brief 最小RAM配置
 *
 */
// #define MINIMUM_RAM__

/**
 * @brief 实例配置参数
 *
 */
typedef struct {
	uint8 MspiInsId;
	uint8 TestLastSector;
} MODULE_INS_CFG_TYPE(W25Qxx);

/**
 * @brief 实例状态变量
 *
 */
typedef struct {
	uint8 InitOk;
	uint8 DevId;
	// uint8 DevName[7];
	uint16 ManufacturedId;
	uint32 Capacity;
} MODULE_INS_INF_TYPE(W25Qxx);

/**
 * @brief 总配置参数
 *
 */
typedef struct {
	const MODULE_INS_CFG_TYPE(W25Qxx) * InsCfgPtr;
	MODULE_INS_INF_TYPE(W25Qxx) * InsInfPtr;
	uint8 InsNum;
} MODULE_CFG_TYPE(W25Qxx);

/**
 * @brief 全部状态
 *
 */
typedef struct {
#ifdef MINIMUM_RAM__
	const MODULE_CFG_TYPE(W25Qxx) * CfgPtr;
#else
	const MODULE_CFG_TYPE(W25Qxx) Config;
#endif
	uint8 Init;
} MODULE_INF_TYPE(W25Qxx);

/**
 * @brief 变量声明
 *
 */
extern MODULE_INF_TYPE(W25Qxx) MODULE_INF(W25Qxx);

/**
 * @brief 对外提供接口
 *
 */
void MODULE_INIT_FUN(W25Qxx)(const MODULE_CFG_TYPE(W25Qxx) * cfgPtr);
MODULE_INS_INF_TYPE(W25Qxx) * MODULE_GET_INSINF_PTR_FUN(W25Qxx)(uint8 ins);
const MODULE_INS_CFG_TYPE(W25Qxx) * MODULE_GET_INSCFG_PTR_FUN(W25Qxx)(uint8 ins);
void MODULE_MAIN_FUN(W25Qxx)(void);
uint8 W25Qxx_Read(uint8 ins, uint32 addr, void *rdData, uint32 size);
uint8 W25Qxx_Write(uint8 ins, uint32 addr, const void *wrData, uint32 size);
uint8 W25Qxx_Erase(uint8 ins, uint32 addr);
#endif    // W25QXX_H__
