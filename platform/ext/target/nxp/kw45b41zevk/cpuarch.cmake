#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright 2025-2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Default device fitted on the board. Select another supported device
# with -DNXP_DEVICE=<device>.
set(NXP_DEVICE KW45B41Z83 CACHE STRING "NXP device used on the board")

include(${CMAKE_CURRENT_LIST_DIR}/../soc/kw45_mcxw71/cpuarch.cmake)
