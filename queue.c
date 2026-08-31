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

#include "queue.h"

QUEUE_TypeDef QUEUE[QUEUE_NUMBER];

void QUEUE_Init(uint8_t Index)
{
    QUEUE[Index].Head = 0;
    QUEUE[Index].Tail = 0;

    memset(QUEUE[Index].Data, 0, sizeof(QUEUE[Index].Data));
}

uint8_t QUEUE_IsEmpty(uint8_t Index)
{
    if (QUEUE[Index].Head == QUEUE[Index].Tail)
    {
        return (1);
    }
    else
    {
        return (0);
    }
}

uint8_t QUEUE_Read(uint8_t Index)
{
    uint8_t Data = QUEUE[Index].Data[QUEUE[Index].Head];

    QUEUE[Index].Head += 1;
    QUEUE[Index].Head %= QUEUE_SIZE;

    return Data;
}

void QUEUE_Write(uint8_t Index, uint8_t Data)
{
    QUEUE[Index].Data[QUEUE[Index].Tail] = Data;

    QUEUE[Index].Tail += 1;
    QUEUE[Index].Tail %= QUEUE_SIZE;
}

