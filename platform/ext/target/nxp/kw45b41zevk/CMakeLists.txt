#-------------------------------------------------------------------------------
# Copyright 2025-2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)

set(CMAKE_CURRENT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})
set(NXP_STARTUP_FILE ${CMAKE_CURRENT_LIST_DIR}/Device/Source/startup_kw45b41zevk.c)

include(${CMAKE_CURRENT_LIST_DIR}/../soc/kw45_mcxw71/common.cmake)
