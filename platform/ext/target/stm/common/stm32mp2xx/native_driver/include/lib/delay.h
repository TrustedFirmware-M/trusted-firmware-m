/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2026, STMicroelectronics - All Rights Reserved
 */

#ifndef  __DELAY_H__
#define  __DELAY_H__

#include <lib/timeout.h>

void udelay(unsigned long usec);

static inline void mdelay(unsigned long msec)
{
	udelay(USEC_PER_MSEC * msec);
}

#endif   /* ----- #ifndef __DELAY_H__  ----- */
