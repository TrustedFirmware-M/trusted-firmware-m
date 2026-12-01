# Copyright 2025-2026 NXP
# SPDX-License-Identifier: BSD-3-Clause

if (CONFIG_MCUX_COMPONENT_middleware.tfm.s.board)
    mcux_add_source(
        SOURCES
        ./frdmmcxl255/target_cfg.c
        ./frdmmcxl255/Device/Source/startup_${board}.c
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS frdmmcxl255
    )
endif()
if (CONFIG_MCUX_COMPONENT_middleware.tfm.s.romapi)
    mcux_add_macro(
        CC "-DROMAPI_PROXY_HAL_MCXL"
        BOARDS frdmmcxl255
    )
endif()
if (CONFIG_MCUX_COMPONENT_middleware.tfm.ns.board)
    mcux_add_source(
        SOURCES
        ./frdmmcxl255/Device/Source/startup_${board}.c
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS frdmmcxl255
    )
endif()
if (CONFIG_MCUX_COMPONENT_middleware.tfm.ns.romapi)
    mcux_add_source(
        SOURCES
        ./common/services/include/fsl_flash_ns_proxy_mcxl_mcxa.h
        ./common/services/include/fsl_romapi_ns_proxy_mcxl_mcxa.h
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS frdmmcxl255
    )
    mcux_add_macro(
        CC "-DROMAPI_PROXY_HAL_MCXL"
        BOARDS frdmmcxl255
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
        ./frdmmcxl255/platform_psa_hw_accel.h
        ./frdmmcxl255/config_tfm_target.h
        ./frdmmcxl255/target_cfg.h
        ./frdmmcxl255/tfm_peripherals_def.h
        ./frdmmcxl255/Device/Include/platform_base_address.h
        ./frdmmcxl255/partition/region_defs.h
        ./frdmmcxl255/partition/flash_layout.h
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS frdmmcxl255
    )
    mcux_add_include(
        INCLUDES
        ./common/
        ./frdmmcxl255/
        ./frdmmcxl255/partition
        ./frdmmcxl255/Device/Include/
        ./common/services/include
        BASE_PATH ${SdkRootDirPath}/middleware/tfm/tf-m/platform/ext/target/nxp
        BOARDS frdmmcxl255
    )
endif()
