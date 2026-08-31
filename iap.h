/*
 * IAP V0.1.0
 * 
 * MIT License
 * 
 * Copyright (c) 2026 xld0932, xld0932@vip.qq.com
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 * https://github.com/xld0932/iap
 * https://gitee.com/xld0932/iap
 * 
 * Change Logs:
 * Date           Author        Notes
 * 2026-08-31     xld0932       V0.1.0
 */

#ifndef __IAP_H__
#define __IAP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "includes.h"

typedef void (*pFunction)(void);

#define BOOT_START_ADDRESS      (0x00000000)
#define BOOT_SIZE               (0x00004000)

#define APPX_VALID_ADDRESS      (0x00003E00)

#define APPX_START_ADDRESS      (0x00004000)
#define APPX_SIZE               (0x00008000)

void IAP_UART_Init(void);
void IAP_UART_DeInit(void);
void IAP_UART_SendData(uint8_t Data);

void IAP_FLASH_EraseSector(uint32_t Address);
void IAP_FLASH_Program(uint32_t Address, uint8_t *Buffer, uint32_t Length);

void IAP_DelayMs(uint32_t Tick);
void IAP_StartApplication(void);

#ifdef __cplusplus
}
#endif

#endif

