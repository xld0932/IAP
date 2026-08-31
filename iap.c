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

#include "iap.h"

void IAP_UART_Init(void)
{
    UART_InitTypeDef UART_InitStruct;

    RCC_AHBPeriphClockCmd(RCC, COMM_UART_RX_GPIO_RCC, ENABLE);
    GPIO_PinAFConfig(COMM_UART_RX_GPIO, COMM_UART_RX_PinSource, COMM_UART_RX_PinAF);

    RCC_AHBPeriphClockCmd(RCC, COMM_UART_TX_GPIO_RCC, ENABLE);
    GPIO_PinAFConfig(COMM_UART_TX_GPIO, COMM_UART_TX_PinSource, COMM_UART_TX_PinAF);

    RCC_APBPeriphClockCmd(RCC, COMM_UART_RCC, ENABLE);

    NVIC_EnableIRQ(COMM_UART_IRQn);
    NVIC_SetPriority(COMM_UART_IRQn, 0);

    UART_DeInit(COMM_UART);

    UART_StructInit(&UART_InitStruct);
    UART_InitStruct.baudRate                = 115200;
    UART_InitStruct.baudRateDbaud_Enable    = DISABLE;
    UART_InitStruct.baudRateTimer_Selected  = DISABLE;
    UART_InitStruct.workMode                = UART_MODE1;
    UART_InitStruct.parity_sel              = UART_PARITY_NONE;
    UART_Init(COMM_UART, TIM10, &UART_InitStruct);

    UART_ITConfig(COMM_UART, UART_IE_FE, ENABLE);
    UART_ITConfig(COMM_UART, UART_IE_RI, ENABLE);

    UART_Cmd(COMM_UART, UART_RXEN_ENABLE, ENABLE);
}

void IAP_UART_DeInit(void)
{
    UART_DeInit(COMM_UART);
}

void IAP_UART_SendData(uint8_t Data)
{
    UART_SendData(COMM_UART, Data);
}

void IAP_FLASH_EraseSector(uint32_t Address)
{
    FLASH_Sector_Erase(FLASH, Address);
}

void IAP_FLASH_Program(uint32_t Address, uint8_t *Buffer, uint32_t Length)
{
    uint32_t WriteData = 0;

    for (uint32_t i = 0; i < Length; i+=4)
    {
        WriteData  = Buffer[i + 3]; WriteData <<= 8;
        WriteData |= Buffer[i + 2]; WriteData <<= 8;
        WriteData |= Buffer[i + 1]; WriteData <<= 8;
        WriteData |= Buffer[i + 0];

        FLASH_Word_Program(FLASH, Address + i, WriteData);
    }
}

void IAP_DelayMs(uint32_t Tick)
{
    HAL_Delay(Tick);
}

void IAP_StartApplication(void)
{
    uint32_t  JumpAddress = 0;
    pFunction JumpToApplication;

    if (*((volatile uint32_t *)(APPX_START_ADDRESS)) != 0xFFFFFFFF)
    {
        __disable_irq();

        IAP_UART_DeInit();

        JumpAddress       = *((volatile uint32_t *)(APPX_START_ADDRESS + 4));
        JumpToApplication = (pFunction)JumpAddress;

        __set_MSP(*((volatile uint32_t *)(APPX_START_ADDRESS)));
        JumpToApplication();
    }
    else
    {
        IAP_FLASH_EraseSector(APPX_VALID_ADDRESS);

        IAP_DelayMs(10);
        NVIC_SystemReset();
    }
}

