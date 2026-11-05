.. SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
.. SPDX-License-Identifier: BSD-3-Clause

#######################
STM32H5F5J-DK
#######################

TF-M is supported on the STM32H5F5J-DK discovery kit (STM32H5F5,
Cortex-M33, 4 MB flash, TrustZone).

https://www.st.com/en/evaluation-tools/stm32h5f5j-dk.html

.. warning::

    Once this platform is integrated, Arm CI coverage for the
    STM32H5F5J-DK is limited to compilation. The board is not part of
    Arm's hardware CI setup, so no tests are executed on the physical
    board.

Directory content
^^^^^^^^^^^^^^^^^

The platform reuses the shared ``stm/common/stm32h5xx`` device and driver
code. H5F5 support in the shared files is selected with ``STM32H5F5xx``:

- ``stm/common/stm32h5xx/Device/Include/stm32h5f5xx.h``: STM32H5F5 CMSIS
  device header
- ``stm/common/stm32h5xx/Device/Source/startup_stm32h5xx_s.c``: H5F5 uses
  the H573 vector layout for IRQs 0-130 plus its additional IRQs 131-161
  (162 IRQs in total)
- ``stm/common/stm32h5xx/secure/target_cfg.c``: H5F5 Secure interrupt
  targeting, and the storage and OEMiROT boot adaptations described below

The board-specific files are in ``stm/stm32h5f5j_dk``:

- ``include``: flash layout, memory regions, board and HAL configuration
- ``accelerator``: STM crypto accelerator (hardware RNG entropy) configuration
- ``ns``: Non-Secure platform build
- ``scripts``: programming scripts for the direct boot flow

Boot flow
^^^^^^^^^

TF-M BL2 is not supported on this platform. Two boot flows share the same
flash layout:

- Direct boot (default): TF-M boots from ``SECBOOTADD`` at the start of the
  Secure image. The images are programmed unsigned with the scripts below.
  As first boot stage, TF-M clears a tamper event left in the backup domain,
  and starts the HSI48 RNG clock and the HAL tick
  (``STM32H5_DIRECT_BOOT``).
- OEMiROT boot (``-DSTM32H5_OEMIROT_BOOT=ON``): ST's OEMiROT, the
  MCUboot-based root of trust shipped in STM32CubeH5, boots the combined
  S+NS image and owns image authentication, installation and rollback.
  Images are signed and programmed with the STM32CubeH5 OEMiROT
  provisioning scripts.

In both flows the bank 1 secure watermark ends at the Secure image, and
TF-M storage follows the Non-Secure image. At boot, TF-M makes the storage
sectors Secure with the FLASH block-based registers and adds a SAU region
for the Non-Secure flash that follows TF-M storage.

``STM32H5_OEMIROT_BOOT`` also adapts to the MPU state OEMiROT leaves
behind: a Secure MPU region is added for TF-M storage and the CMSE veneers
are kept executable.

HAL source
^^^^^^^^^^

The platform uses the STM32H5 HAL and CMSIS device files bundled in
``stm/common/stm32h5xx`` (STM32CubeH5 v1.6.0). The STM32H5F5 device
header ``stm32h5f5xx.h`` is taken unmodified from
https://github.com/STMicroelectronics/cmsis-device-h5 (tag v1.6.0).

Building
^^^^^^^^

.. code-block:: bash

    cmake -S . -B build \
        -DTFM_PLATFORM=stm/stm32h5f5j_dk \
        -DTFM_TOOLCHAIN_FILE=toolchain_GNUARM.cmake
    cmake --build build

To build the regression tests, use tf-m-tests:

.. code-block:: bash

    cd <tf-m-tests folder>/tests_reg
    cmake -S spe -B build_s -GNinja -DTFM_PLATFORM=stm/stm32h5f5j_dk \
        -DTFM_TOOLCHAIN_FILE=<trusted-firmware-m folder>/toolchain_GNUARM.cmake \
        -DCONFIG_TFM_SOURCE_PATH=<trusted-firmware-m folder> \
        -DTEST_S=ON -DTEST_NS=ON
    cmake --build build_s -- install

    cmake -S . -B build_ns -GNinja -DCONFIG_SPE_PATH=<tests_reg>/build_s/api_ns \
        -DTFM_TOOLCHAIN_FILE=<tests_reg>/build_s/api_ns/cmake/toolchain_ns_GNUARM.cmake
    cmake --build build_ns

Write software on target
^^^^^^^^^^^^^^^^^^^^^^^^

For the direct boot flow, in the ``api_ns`` folder of the Secure build:

- ``postbuild.sh``: Updates regression.sh and TFM_UPDATE.sh according to
  flash_layout.h
- ``regression.sh``: Enables TrustZone, removes write and hide protections,
  erases the flash and sets the option bytes (secure watermark, secure boot
  address)
- ``TFM_UPDATE.sh``: Programs the TF-M Secure and Non-Secure images
  (``tfm_ns.bin`` is copied from ``../../build_ns/bin`` when present)

Connect the board to ST-LINK USB, then run the 3 scripts in the following
order: postbuild.sh, regression.sh, TFM_UPDATE.sh. Each script accepts the
ST-LINK serial number as optional argument. STM32CubeProgrammer is
required.

The board must be in the OPEN product state. A board provisioned with
OEMiROT must first be regressed with Debug Authentication, using the
STM32CubeH5 ``ROT_Provisioning/DA`` scripts.

The virtual COM port of the ST-LINK is used for the TF-M logs: 115200
baud, 8 data bits, no parity, 1 stop bit, no flow control.

--------------

*Copyright (c) 2026, The TrustedFirmware-M Contributors*
