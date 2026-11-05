#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(PSA_API_TEST_TARGET                    stm32h5    CACHE STRING "PSA_API_TARGET name")

# The Initial Attestation partition is enabled in config.cmake only when the
# PSA Initial Attestation test suite is selected (TEST_PSA_API). A
# set(... CACHE BOOL) here would have no effect because config.cmake already
# set the cache entry.
