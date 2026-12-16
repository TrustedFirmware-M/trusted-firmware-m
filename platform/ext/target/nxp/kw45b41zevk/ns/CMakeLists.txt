#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
# Copyright 2025-2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# This file is exported to NS side during CMake installation phase and renamed
# to CMakeLists.txt. It instructs how to build a platform on non-secure side.
# The common KW45/MCXW71 NS build description is installed next to it.

set(NXP_STARTUP_FILE Device/Source/startup_kw45b41zevk.c)

include(${CMAKE_CURRENT_LIST_DIR}/common_ns.cmake)
