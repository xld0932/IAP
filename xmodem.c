/*
 * XMODEM V0.1.0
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

#include "xmodem.h"
#include "iap.h"
#include "queue.h"

uint8_t  XmodemState  = 0;
uint8_t  XmodemBuffer[1024];
uint16_t XmodemLength = 0;
uint16_t XmodemIndex  = 0;
uint8_t  XmodemNumber[2];
uint8_t  XmodemCheckData[2];
uint8_t  XmodemCheckType = 0;  /* 0:CRC, 1:SUM */

uint16_t XMODEM_CalcCheckCRC(uint8_t *Buffer, uint16_t Length)
{
    uint32_t Result = 0;

    for (uint16_t i = 0; i < Length; i++)
    {
        Result ^= (Buffer[i] << 8);

        for(uint8_t j = 0; j < 8; j++)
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

uint8_t XMODEM_CalcCheckSum(uint8_t *Buffer, uint16_t Length)
{
    uint16_t Result = 0;

    for (uint16_t i = 0; i < Length; i++)
    {
        Result += Buffer[i];
    }

    return (Result & 0xFF);
}

void XMODEM_MSG_Handler(void)
{
    uint32_t StartTryTimtout = 0;
    uint32_t Address = APPX_START_ADDRESS;

    QUEUE_Init(QUEUE_XMODEM_IDX);

    XmodemState = XMODEM_RX_STATE_SOH;

    while (1)
    {
        if (QUEUE_IsEmpty(QUEUE_XMODEM_IDX) == 0)
        {
            uint8_t Data = QUEUE_Read(QUEUE_XMODEM_IDX);

            switch (XmodemState)
            {
                case XMODEM_RX_STATE_SOH:
                    switch (Data)
                    {
                        case XMODEM_SOH:
                        case XMODEM_STX:
                            XmodemLength = (Data == XMODEM_STX) ? 1024 : 128;
                            XmodemIndex  = 0;
                            XmodemState  = XMODEM_RX_STATE_NUM;
                            break;

                        case XMODEM_EOT:
                            IAP_UART_SendData(XMODEM_ACK);

                            IAP_DelayMs(10);
                            IAP_StartApplication();
                            break;

                        case XMODEM_CAN:
                            IAP_DelayMs(10);
                            NVIC_SystemReset();
                            break;

                        default:
                            break;
                    }
                    break;

                case XMODEM_RX_STATE_NUM:
                    XmodemNumber[XmodemIndex++] = Data;

                    if (XmodemIndex == 2)
                    {
                        XmodemIndex = 0;
                        XmodemState = XMODEM_RX_STATE_DAT;
                    }
                    break;

                case XMODEM_RX_STATE_DAT:
                    XmodemBuffer[XmodemIndex++] = Data;

                    if (XmodemIndex == XmodemLength)
                    {
                        XmodemIndex = 0;
                        XmodemState = XMODEM_RX_STATE_CHK;
                    }
                    break;

                case XMODEM_RX_STATE_CHK:
                    XmodemCheckData[XmodemIndex++] = Data;

                    if ((XmodemCheckType == 1) && (XmodemIndex == 1))
                    {
                        XmodemIndex = 0;

                        if (XmodemNumber[0] == ((XmodemNumber[1] ^ 0xFF) & 0xFF))
                        {
                            if (XmodemCheckData[0] == XMODEM_CalcCheckSum(XmodemBuffer, XmodemLength))
                            {
                                if ((Address % 512) == 0)
                                {
                                    if (XmodemLength == 128)
                                    {
                                        IAP_FLASH_EraseSector(Address);
                                    }
                                    else
                                    {
                                        IAP_FLASH_EraseSector(Address);
                                        IAP_FLASH_EraseSector(Address+512);
                                    }
                                }

                                IAP_FLASH_Program(Address, XmodemBuffer, XmodemLength);
                                Address += XmodemLength;

                                IAP_UART_SendData(XMODEM_ACK);
                            }
                            else
                            {
                                IAP_UART_SendData(XMODEM_NAK);
                            }
                        }
                        else
                        {
                            IAP_UART_SendData(XMODEM_NAK);
                        }

                        XmodemState = XMODEM_RX_STATE_SOH;
                    }
                    else if ((XmodemCheckType == 0) && (XmodemIndex == 2))
                    {
                        XmodemIndex = 0;

                        if (XmodemNumber[0] == ((XmodemNumber[1] ^ 0xFF) & 0xFF))
                        {
                            uint16_t Result = 0;

                            Result   = XmodemCheckData[0];
                            Result <<= 8;
                            Result  |= XmodemCheckData[1];

                            if (Result == XMODEM_CalcCheckCRC(XmodemBuffer, XmodemLength))
                            {
                                if ((Address % 512) == 0)
                                {
                                    if (XmodemLength == 128)
                                    {
                                        IAP_FLASH_EraseSector(Address);
                                    }
                                    else
                                    {
                                        IAP_FLASH_EraseSector(Address);
                                        IAP_FLASH_EraseSector(Address+512);
                                    }
                                }

                                IAP_FLASH_Program(Address, XmodemBuffer, XmodemLength);
                                Address += XmodemLength;

                                IAP_UART_SendData(XMODEM_ACK);
                            }
                            else
                            {
                                IAP_UART_SendData(XMODEM_NAK);
                            }
                        }
                        else
                        {
                            IAP_UART_SendData(XMODEM_NAK);
                        }

                        XmodemState = XMODEM_RX_STATE_SOH;
                    }
                    else
                    {
                        /* do nothing */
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
                if (XmodemCheckType)
                {
                    IAP_UART_SendData(XMODEM_NAK);
                }
                else
                {
                    IAP_UART_SendData('C');
                }
            }

            StartTryTimtout = (StartTryTimtout + 1) % XMODEM_TRY_TIMEOUT;
        }
    }
}

