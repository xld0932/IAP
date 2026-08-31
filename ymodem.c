/*
 * YMODEM V0.1.0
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

#include "ymodem.h"
#include "iap.h"
#include "queue.h"

uint8_t  YmodemState  = 0;
uint8_t  YmodemBuffer[1024];
uint16_t YmodemLength = 0;
uint16_t YmodemIndex  = 0;
uint8_t  YmodemNumber[2];
uint8_t  YmodemCheckData[2];
uint8_t  YmodemCheckType  = 0;  /* 0:CRC, 1:SUM */
uint8_t  YmodemStartFrame = 1;

uint16_t YMODEM_CalcCheckCRC(uint8_t *Buffer, uint16_t Length)
{
    uint32_t Result = 0;

    for (uint16_t i = 0; i < Length; i++)
    {
        Result ^= (Buffer[i] << 8);

        for (uint8_t j = 0; j < 8; j++)
        {
            if (Result & 0x8000)
            {
                Result <<= 1;
                Result  ^= 0x1021;
            }
            else
            {
                Result <<= 1;
            }
        }
    }

    return (Result & 0xFFFF);
}

uint8_t YMODEM_CalcCheckSum(uint8_t *Buffer, uint16_t Length)
{
    uint16_t Result = 0;

    for (uint16_t i = 0; i < Length; i++)
    {
        Result += Buffer[i];
    }

    return (Result & 0xFF);
}

uint8_t YMODEM_CheckRxComplete(void)
{
#if USE_HYPER_TERMINAL
    if (YmodemLength == 128)
    {
        if ((YmodemNumber[0] == 0x00) && (YmodemNumber[1] == 0xFF))
        {
            for (uint16_t i = 0; i < YmodemLength; i++)
            {
                if (YmodemBuffer[i] != 0x00)
                {
                    return (0);
                }
            }

            return (1);
        }
    }
#endif

#if USE_SECURE_CRT
    uint8_t compare[128];

    memset(compare, 0, sizeof(compare));

    compare[1] = 0x30;
    compare[2] = 0x20;
    compare[3] = 0x30;
    compare[4] = 0x20;
    compare[5] = 0x30;

    if (YmodemLength == 128)
    {
        if ((YmodemNumber[0] == 0x00) && (YmodemNumber[1] == 0xFF))
        {
            for (uint16_t i = 6; i < YmodemLength; i++)
            {
                if (YmodemBuffer[i] != compare[i])
                {
                    return (0);
                }
            }

            return (1);
        }
    }
#endif

    return (0);
}

void YMODEM_MSG_Handler(void)
{
    uint32_t StartTryTimtout = 0;
    uint32_t Address = APPX_START_ADDRESS;

    QUEUE_Init(QUEUE_YMODEM_IDX);

    YmodemState      = YMODEM_RX_STATE_SOH;
    YmodemStartFrame = 1;

    while (1)
    {
        if (QUEUE_IsEmpty(QUEUE_YMODEM_IDX) == 0)
        {
            uint8_t Data = QUEUE_Read(QUEUE_YMODEM_IDX);

            switch (YmodemState)
            {
                case YMODEM_RX_STATE_SOH:
                    switch (Data)
                    {
                        case YMODEM_SOH:
                        case YMODEM_STX:
                            YmodemLength = (Data == YMODEM_STX) ? 1024 : 128;
                            YmodemIndex  = 0;
                            YmodemState  = YMODEM_RX_STATE_NUM;
                            break;

                        case YMODEM_EOT:
                            YmodemIndex++;
                            YmodemStartFrame = 1;

                            if (YmodemIndex == 1)
                            {
                                IAP_UART_SendData(YMODEM_NAK);
                            }
                            else
                            {
                                YmodemIndex = 0;
                                IAP_UART_SendData(YMODEM_ACK);
                            }
                            break;

                        case YMODEM_CAN:
                            IAP_DelayMs(10);
                            NVIC_SystemReset();
                            break;

                        default:
                            break;
                    }
                    break;

                case YMODEM_RX_STATE_NUM:
                    YmodemNumber[YmodemIndex++] = Data;

                    if (YmodemIndex == 2)
                    {
                        YmodemIndex = 0;
                        YmodemState = YMODEM_RX_STATE_DAT;

                        if ((YmodemStartFrame == 1) && (YmodemNumber[0] != 0))
                        {
                            YmodemStartFrame = 0;
                        }
                    }
                    break;

                case YMODEM_RX_STATE_DAT:
                    YmodemBuffer[YmodemIndex++] = Data;

                    if (YmodemIndex == YmodemLength)
                    {
                        YmodemIndex = 0;
                        YmodemState = YMODEM_RX_STATE_CHK;
                    }
                    break;

                case YMODEM_RX_STATE_CHK:
                    YmodemCheckData[YmodemIndex++] = Data;

                    if ((YmodemCheckType == 1) && (YmodemIndex == 1))
                    {
                        YmodemIndex = 0;

                        if (YmodemNumber[0] == ((YmodemNumber[1] ^ 0xFF) & 0xFF))
                        {
                            if (YmodemCheckData[0] == YMODEM_CalcCheckSum(YmodemBuffer, YmodemLength))
                            {
                                if (YmodemStartFrame == 0)
                                {
                                    if ((Address % 512) == 0)
                                    {
                                        if (YmodemLength == 128)
                                        {
                                            IAP_FLASH_EraseSector(Address);
                                        }
                                        else
                                        {
                                            IAP_FLASH_EraseSector(Address);
                                            IAP_FLASH_EraseSector(Address+512);
                                        }
                                    }

                                    IAP_FLASH_Program(Address, YmodemBuffer, YmodemLength);
                                    Address += YmodemLength;
                                }

                                IAP_UART_SendData(YMODEM_ACK);

                                if (YMODEM_CheckRxComplete() == 1)
                                {
                                    IAP_DelayMs(10);
                                    IAP_StartApplication();
                                }
                            }
                            else
                            {
                                IAP_UART_SendData(YMODEM_NAK);
                            }
                        }
                        else
                        {
                            IAP_UART_SendData(YMODEM_NAK);
                        }

                        YmodemState = YMODEM_RX_STATE_SOH;
                    }
                    else if ((YmodemCheckType == 0) && (YmodemIndex == 2))
                    {
                        YmodemIndex = 0;

                        if (YmodemNumber[0] == ((YmodemNumber[1] ^ 0xFF) & 0xFF))
                        {
                            uint16_t Result = 0;

                            Result   = YmodemCheckData[0];
                            Result <<= 8;
                            Result  |= YmodemCheckData[1];

                            if (Result == YMODEM_CalcCheckCRC(YmodemBuffer, YmodemLength))
                            {
                                if (YmodemStartFrame == 0)
                                {
                                    if ((Address % 512) == 0)
                                    {
                                        if (YmodemLength == 128)
                                        {
                                            IAP_FLASH_EraseSector(Address);
                                        }
                                        else
                                        {
                                            IAP_FLASH_EraseSector(Address);
                                            IAP_FLASH_EraseSector(Address+512);
                                        }
                                    }

                                    IAP_FLASH_Program(Address, YmodemBuffer, YmodemLength);
                                    Address += YmodemLength;
                                }

                                IAP_UART_SendData(YMODEM_ACK);

                                if (YMODEM_CheckRxComplete() == 1)
                                {
                                    IAP_DelayMs(10);
                                    IAP_StartApplication();
                                }
                            }
                            else
                            {
                                IAP_UART_SendData(YMODEM_NAK);
                            }
                        }
                        else
                        {
                            IAP_UART_SendData(YMODEM_NAK);
                        }

                        YmodemState = YMODEM_RX_STATE_SOH;
                    }
                    else
                    {
                    }
                    break;

                default:
                    break;
            }
        }
        else
        {
            if (StartTryTimtout == 0)
            {
                if (YmodemCheckType)
                {
                    IAP_UART_SendData(YMODEM_NAK);
                }
                else
                {
                    IAP_UART_SendData('C');
                }
            }

            StartTryTimtout = (StartTryTimtout + 1) % YMODEM_TRY_TIMEOUT;
        }
    }
}

