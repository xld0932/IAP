/*
 * QUEUE V0.1.0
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

#ifndef __QUEUE_H__
#define __QUEUE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <string.h>

#define QUEUE_SIZE              (2000)
#define QUEUE_NUMBER            (3)
#define QUEUE_KERMIT_IDX        (0)
#define QUEUE_XMODEM_IDX        (1)
#define QUEUE_YMODEM_IDX        (2)

typedef struct
{
    uint8_t  Data[QUEUE_SIZE];
    uint16_t Head;
    uint16_t Tail;
} QUEUE_TypeDef;

void    QUEUE_Init(uint8_t Index);
uint8_t QUEUE_IsEmpty(uint8_t Index);
uint8_t QUEUE_Read(uint8_t Index);
void    QUEUE_Write(uint8_t Index, uint8_t Data);

#ifdef __cplusplus
}
#endif

#endif

