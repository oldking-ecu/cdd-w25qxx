/**
 * @file w25qxx_user.c
 * @author wwyyy (1046685883@qq.com)
 * @link https://gitee.com/oldking-ecu
 * @brief
 * @version 1.0
 * @date 2026-05-05
 *
 * @copyright Copyright (c) 2015-2026 oldking-ecu, All rights reserved
 *
 * @fileid data
 * @filehash 2.1C451AE417D0C7D94223006B8121CA3E6DF28CA6F672A5F094D25B365637630F
 * @timestamp 2026-05-05T17:43:34
 */
#include "w25qxx_user.h"
#include "public.h"
#include "task.h"

/**
 * @brief 定义实例配置
 *
 */
static const MODULE_INS_CFG_TYPE(W25Qxx) MODULE_INS_CFG(W25Qxx)[MODULE_ENUM_NAME(W25Qxx, TOTAL_NUM)] = {
	{.MspiInsId = 0, .TestLastSector = TRUE},
};

/**
 * @brief 顶益实例状态(开辟RAM)
 *
 */
static MODULE_INS_INF_TYPE(W25Qxx) MODULE_INS_INF(W25Qxx)[MODULE_ENUM_NAME(W25Qxx, TOTAL_NUM)];

uint8 User_BkpFlsRead(uint32 addr, void *buff, uint32 size)
{
	return W25Qxx_Read(MODULE_ENUM_NAME(W25Qxx, ONE), addr, buff, size);
}
uint8 User_BkpFlsWrite(uint32 addr, const void *buff, uint32 size)
{
	return W25Qxx_Write(MODULE_ENUM_NAME(W25Qxx, ONE), addr, buff, size);
}
uint8 User_BkpFlsErase(uint32 addr)
{
	return W25Qxx_Erase(MODULE_ENUM_NAME(W25Qxx, ONE), addr);
}

/**
 * @brief 定义总配置(可以是ram或者flash,不可释放)
 *
 */
MODULE_CFG_TYPE(W25Qxx)
MODULE_CFG(W25Qxx) = {0};

/**
 * @brief
 *
 */
void MODULE_USERINIT_FUN(W25Qxx)(void)
{
	MODULE_CFG(W25Qxx).InsCfgPtr = MODULE_INS_CFG(W25Qxx);
	MODULE_CFG(W25Qxx).InsInfPtr = MODULE_INS_INF(W25Qxx);
	MODULE_CFG(W25Qxx).InsNum = ARRAY_SIZE(MODULE_INS_CFG(W25Qxx));
	MODULE_INIT_FUN(W25Qxx)
	(&MODULE_CFG(W25Qxx));
	// Task_Creat(TASK_NOR, MODULE_MAIN_FUN(W25Qxx), 5);
}
