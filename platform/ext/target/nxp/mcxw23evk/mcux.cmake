# Copyright 2025-2026 NXP
# SPDX-License-Identifier: BSD-3-Clause

if (CONFIG_MCUX_COMPONENT_middleware.tfm.s.board)
    mcux_add_source(
        SOURCES
        ./soc/mcxw23/target_cfg.c
        ./mcxw23evk/Device/Source/startup_${board}.c
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS mcxw23evk
    )
endif()
if (CONFIG_MCUX_COMPONENT_middleware.tfm.ns.board)
    mcux_add_source(
        SOURCES
        ./mcxw23evk/Device/Source/startup_${board}.c
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS mcxw23evk
    )
endif()
if (CONFIG_MCUX_COMPONENT_middleware.tfm.board_headers)
    mcux_add_macro(
        CC "-DTARGET_CONFIG_HEADER_FILE=\\\"config_tfm_target.h\\\"\
        "
    )
    mcux_add_source(
        SOURCES
        ./common/target_cfg_common.h
        ./soc/mcxw23/platform_psa_hw_accel.h
        ./mcxw23evk/config_tfm_target.h
        ./soc/mcxw23/target_cfg.h
        ./soc/mcxw23/tfm_peripherals_def.h
        ./soc/mcxw23/Device/Include/platform_base_address.h
        ./soc/mcxw23/partition/region_defs.h
        ./soc/mcxw23/partition/flash_layout.h
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS mcxw23evk
    )
    mcux_add_include(
        INCLUDES
        ./common/
        ./mcxw23evk/
        ./soc/mcxw23/
        ./soc/mcxw23/partition
        ./soc/mcxw23/Device/Include/
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS mcxw23evk
    )
endif()
