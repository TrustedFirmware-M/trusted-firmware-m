/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __BL2_DISABLED_CRYPTO_ACCELERATOR_CONFIG_H__
#define __BL2_DISABLED_CRYPTO_ACCELERATOR_CONFIG_H__

/* Intentionally empty.
 *
 * The NXP HW crypto drivers do not implement the PSA unified driver API yet,
 * which BL2 (MCUboot) requires. This config does not enable any accelerated
 * algorithm, so BL2 uses the software crypto implementation.
 */

#endif /* __BL2_DISABLED_CRYPTO_ACCELERATOR_CONFIG_H__ */
