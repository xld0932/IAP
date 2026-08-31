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

#ifndef __YMODEM_H__
#define __YMODEM_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <string.h>

#define YMODEM_SOH              (0x01)      /* 传输 128字节启动标志 */
#define YMODEM_STX              (0x02)      /* 传输1024字节启动标志 */
#define YMODEM_EOT              (0x04)      /* 传输结束 */
#define YMODEM_ACK              (0x06)      /* 应答     */
#define YMODEM_NAK              (0x15)      /* 非应答   */
#define YMODEM_CAN              (0x18)      /* 取消传输 */
#define YMODEM_CTRLZ            (0x1A)      /* 数据填充 */

#define YMODEM_TRY_TIMEOUT      (0x100000)

#define YMODEM_RX_STATE_SOH     (0x00)      /* 帧头 */
#define YMODEM_RX_STATE_NUM     (0x01)      /* 序号 */
#define YMODEM_RX_STATE_DAT     (0x02)      /* 数据 */
#define YMODEM_RX_STATE_CHK     (0x03)      /* 校验 */

#define USE_HYPER_TERMINAL      (0)
#define USE_SECURE_CRT          (1)

void YMODEM_MSG_Handler(void);

#ifdef __cplusplus
}
#endif

#endif

