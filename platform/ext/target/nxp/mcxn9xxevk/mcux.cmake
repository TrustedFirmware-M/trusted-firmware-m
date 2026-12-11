# Copyright 2025-2026 NXP
# SPDX-License-Identifier: BSD-3-Clause

if (CONFIG_MCUX_COMPONENT_middleware.tfm.s.board)
    mcux_add_source(
        SOURCES
        ./soc/mcxn94x/target_cfg.c
        ./mcxn9xxevk/Device/Source/startup_${board}.c
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS mcxn9xxevk
    )
endif()
if (CONFIG_MCUX_COMPONENT_middleware.tfm.ns.board)
    mcux_add_source(
        SOURCES
        ./mcxn9xxevk/Device/Source/startup_${board}.c
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS mcxn9xxevk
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
        ./soc/mcxn94x/platform_psa_hw_accel.h
        ./mcxn9xxevk/config_tfm_target.h
        ./soc/mcxn94x/target_cfg.h
        ./soc/mcxn94x/tfm_peripherals_def.h
        ./soc/mcxn94x/Device/Include/platform_base_address.h
        ./soc/mcxn94x/partition/region_defs.h
        ./soc/mcxn94x/partition/flash_layout.h
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS mcxn9xxevk
    )
    mcux_add_include(
        INCLUDES
        ./common/
        ./mcxn9xxevk/
        ./soc/mcxn94x/
        ./soc/mcxn94x/partition
        ./soc/mcxn94x/Device/Include/
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS mcxn9xxevk
    )
endif()
