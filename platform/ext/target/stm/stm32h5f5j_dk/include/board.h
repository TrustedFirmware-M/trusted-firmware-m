/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __BOARD_H__
#define __BOARD_H__

/* config for usart */
#define COM_INSTANCE             USART2
#define COM_CLK_ENABLE()         __HAL_RCC_USART2_CLK_ENABLE()
#define COM_CLK_DISABLE()        __HAL_RCC_USART2_CLK_DISABLE()
#define COM_TX_GPIO_PORT         GPIOA
#define COM_TX_GPIO_CLK_ENABLE() __HAL_RCC_GPIOA_CLK_ENABLE()
#define COM_TX_PIN               GPIO_PIN_2
#define COM_TX_AF                GPIO_AF7_USART2
#define COM_RX_GPIO_PORT         GPIOA
#define COM_RX_GPIO_CLK_ENABLE() __HAL_RCC_GPIOA_CLK_ENABLE()
#define COM_RX_PIN               GPIO_PIN_3
#define COM_RX_AF                GPIO_AF7_USART2

/* config for flash driver */
#define FLASH0_SECTOR_SIZE 0x2000
#define FLASH0_PAGE_SIZE 0x2000
#define FLASH0_PROG_UNIT 0x10
#define FLASH0_ERASED_VAL 0xff
#endif /* __BOARD_H__ */
