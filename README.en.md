# IAP

#### Description
Based on UART, the IAP upgrade function is implemented through KERMIT, XMODEM, and YMODEM protocols respectively; the host computer test software uses SecureCRT;

#### main.c

```
#include "iap.h"
#include "kermit.h"
#include "xmodem.h"
#include "ymodem.h"

volatile uint8_t IAP_Protocol = 2;   /* 0:KERMIT, 1:XMODEM, 2:YMODEM */

int main(void)
{
    ErrorStatus Status = ERROR;

    __enable_irq();
    SCB->VTOR = BOOT_START_ADDRESS;

    Status = RCC_SysClk_SwitchTo_PLL(RCC, PLL_INPUT_SOURCE_HIRC, SET_PLL_FREQ_48MHz);

    while (Status != SUCCESS)
    {
    }

    if (*((volatile uint32_t *)(APPX_VALID_ADDRESS)) == 0x55AA5A5A)
    {
        IAP_StartApplication();
    }

    PLATFORM_Init();

    printf("\r\nCPS32K116x BOOT : %s %s", __DATE__, __TIME__);

    IAP_UART_Init();

    switch (IAP_Protocol)
    {
        case 0 :
            KERMIT_MSG_Handler();
            break;

        case 1 :
            XMODEM_MSG_Handler();
            break;

        case 2 :
            YMODEM_MSG_Handler();
            break;

        default:
            break;
    }

    while (1)
    {
    }
}
```


#### Interrupt Function

```
extern volatile uint8_t IAP_Protocol;

void UART1_IRQHandler(void)
{
    if (RESET != UART_GetITStatus(UART1, UART_ISR_FE))
    {
        UART_ClearITFlag(UART1, UART_ISR_FE);
    }

    if (RESET != UART_GetITStatus(UART1, UART_ISR_RI))
    {
        QUEUE_Write(IAP_Protocol, UART_ReceiveData(UART1));

        UART_ClearITFlag(UART1, UART_ISR_RI);
    }
}
```
