/*
 * KERMIT V0.1.0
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

#include "kermit.h"
#include "iap.h"
#include "queue.h"

KermitPacket_TypeDef KermitPacket;
uint8_t  KermitState = 0;
uint32_t KermitCheck = 0;
uint8_t  FlashBuffer[512];
uint32_t FlashLength = 0;

uint8_t KERMIT_SubHandler(uint8_t Data)
{
    uint8_t Result = 0;

    switch(KermitState)
    {
        case 0x00:
            if(Data == 0x01)
            {
                KermitState = 0x01;
                KermitCheck = 0x00;
                KermitPacket.MARK = Data;
            }
            break;

        case 0x01:
            KermitState  = 0x02;
            KermitCheck += Data;
            KermitPacket.LEN = Data;
            break;

        case 0x02:
            KermitState  = 0x03;
            KermitCheck += Data;
            KermitPacket.SEQ = Data;
            break;

        case 0x03:
            KermitState  = 0x04;
            KermitCheck += Data;
            KermitPacket.TYPE  = Data;
            KermitPacket.Index = 0x00;
            memset(KermitPacket.DATA, 0xFF, sizeof(KermitPacket.DATA));
            break;

        case 0x04:
            if((KermitPacket.Index + 3) == KERMIT_UNCHAR(KermitPacket.LEN))
            {
                KermitState = 0x05;
                KermitPacket.CHECK = Data;
            }
            else
            {
                KermitCheck += Data;
                KermitPacket.DATA[KermitPacket.Index++] = Data;
            }
            break;

        case 0x05:
            if(Data == 0x0D)
            {
                KermitCheck %= 256;

                if(KermitPacket.CHECK == KERMIT_TOCHAR((KermitCheck + ((KermitCheck & 0xC0) / 0x40)) & 0x3F))
                {
                    Result = 0x01;
                }
                else
                {
                    Result = 0x02;
                }

                KermitState = 0x00;
                KermitPacket.EOL = Data;
            }
            break;

        default:
            KermitState = 0x00;
            break;
    }

    return Result;
}

void KERMIT_MSG_Handler(void)
{
    uint32_t Address = APPX_START_ADDRESS;

    FlashLength = 0;
    memset(FlashBuffer, 0xFF, sizeof(FlashBuffer));

    QUEUE_Init(QUEUE_KERMIT_IDX);

    while(1)
    {
        if(QUEUE_IsEmpty(QUEUE_KERMIT_IDX) == 0)
        {
            uint8_t Result = KERMIT_SubHandler(QUEUE_Read(QUEUE_KERMIT_IDX));

            if(Result != 0)
            {
                if ((Result == 1) && (KermitPacket.TYPE == 'D'))
                {
                    uint8_t NumberSign = 0;

                    for (uint32_t i = 0; i < KermitPacket.Index; i++)
                    {
                        if (KermitPacket.DATA[i] == 0x23)
                        {
                            if (NumberSign == 0)
                            {
                                NumberSign = 1;
                            }
                            else
                            {
                                NumberSign = 0;
                                FlashBuffer[FlashLength++] = KermitPacket.DATA[i];
                            }
                        }
                        else
                        {
                            if (NumberSign == 0)
                            {
                                FlashBuffer[FlashLength++] = KermitPacket.DATA[i];
                            }
                            else
                            {
                                NumberSign = 0;
                                FlashBuffer[FlashLength++] = KERMIT_CTRL(KermitPacket.DATA[i]);
                            }
                        }                      

                        if (FlashLength == 512)
                        {
                            IAP_FLASH_EraseSector(Address);
                            IAP_FLASH_Program(Address, FlashBuffer, FlashLength);

                            Address += FlashLength;

                            FlashLength = 0;
                            memset(FlashBuffer, 0xFF, sizeof(FlashBuffer));
                        }
                    }
                }

                if((KermitPacket.TYPE == 'S') || (KermitPacket.TYPE == 'F') ||
                   (KermitPacket.TYPE == 'D') || (KermitPacket.TYPE == 'Z') ||
                   (KermitPacket.TYPE == 'B') || (KermitPacket.TYPE == 'E'))
                {
                    uint32_t CheckSum = 0;

                    IAP_UART_SendData(KermitPacket.MARK); 
                    IAP_UART_SendData(KERMIT_TOCHAR(0x03)); CheckSum += KERMIT_TOCHAR(0x03);
                    IAP_UART_SendData(KermitPacket.SEQ );   CheckSum += KermitPacket.SEQ;

                    if(Result == 1)
                    {
                        IAP_UART_SendData('Y');             CheckSum += 'Y';
                    }
                    else
                    {
                        IAP_UART_SendData('N');             CheckSum += 'N';
                    }

                    CheckSum %= 256;

                    IAP_UART_SendData(KERMIT_TOCHAR((CheckSum + ((CheckSum & 0xC0) / 0x40)) & 0x3F));
                }

                if(KermitPacket.TYPE == 'B')
                {
                    if (FlashLength != 0)
                    {
                        IAP_FLASH_EraseSector(Address);
                        IAP_FLASH_Program(Address, FlashBuffer, sizeof(FlashBuffer));
                    }

                    IAP_DelayMs(10);
                    IAP_StartApplication();
                }

                if(KermitPacket.TYPE == 'E')
                {
                    IAP_DelayMs(10);
                    NVIC_SystemReset();
                }
            }
        }
    }
}

