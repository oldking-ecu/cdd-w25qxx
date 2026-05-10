/**
 * @file w25qxx_user.h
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
 * @timestamp 2026-05-05T17:43:43
 */
#ifndef W25QXX_USER_H__
#define W25QXX_USER_H__
#include "w25qxx.h"

/**
 * @brief 枚举定义
 *
 */
typedef enum {
	MODULE_ENUM_NAME(W25Qxx, ONE) = 0,
	MODULE_ENUM_NAME(W25Qxx, TOTAL_NUM)
} MODULE_ENUM_TYPE(W25Qxx);

/**
 * @brief 对外星人提供接口
 *
 */
void MODULE_USERINIT_FUN(W25Qxx)(void);
uint8 User_BkpFlsRead(uint32 addr, void *buff, uint32 size);
uint8 User_BkpFlsWrite(uint32 addr, const void *buff, uint32 size);
uint8 User_BkpFlsErase(uint32 addr);
#endif    // W25QXX_USER_H__
