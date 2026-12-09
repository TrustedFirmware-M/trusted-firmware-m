#-------------------------------------------------------------------------------
# Copyright 2026 NXP
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# This file is exported to NS side during CMake installation phase and renamed
# to CMakeLists.txt. It instructs how to build a platform on non-secure side.
# The common MCXW23 NS build description is installed next to it.

set(NXP_STARTUP_FILE Device/Source/startup_frdmmcxw23.c)

include(${CMAKE_CURRENT_LIST_DIR}/common_ns.cmake)
