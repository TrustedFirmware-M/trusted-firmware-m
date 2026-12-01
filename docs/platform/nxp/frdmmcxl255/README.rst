############
FRDM-MCXL255
############

The NXP FRDM-MCXL255 is a development board for the MCXL255 low-power MCU,
which provides an Arm Cortex-M33 TrustZone application core and an Arm
Cortex-M0+ core. TF-M runs on the Cortex-M33 core.

MCU device and part on board is shown below:

* Device: MCXL255
* Boardname: frdmmcxl255

****************
1. Building TF-M
****************

Prepare the tf-m-tests repository inside the TF-M base folder.

.. code-block:: bash

    cd <TF-M base folder>
    git clone https://git.trustedfirmware.org/TF-M/tf-m-tests.git

This board does not support the secondary bootloader (BL2) yet, so TF-M is built with ``-DBL2=OFF``.

1.1 Building TF-M demo
======================
To build S and NS application image, run the following commands:

.. code:: bash

    cd <TF-M base folder>/tf-m-tests/tests_reg
    cmake -S spe -B build_spe -DTFM_PLATFORM=nxp/frdmmcxl255 \
          -DCONFIG_TFM_SOURCE_PATH=<TF-M base folder>/trusted-firmware-m \
          -G "Unix Makefiles" -DBL2=OFF
    cmake --build build_spe -- install
    cmake -S . -B build_test -G"Unix Makefiles" \
          -DCONFIG_SPE_PATH=<TF-M base folder>/tf-m-tests/tests_reg/build_spe/api_ns
    cmake --build build_test

1.2 Building TF-M regression tests
==================================

To build the S and NS regression tests, run the following commands:

* Profile Medium:

.. code:: bash

    cd <TF-M base folder>/tf-m-tests/tests_reg
    cmake -S spe -B build_spe -DTFM_PLATFORM=nxp/frdmmcxl255 \
          -DCONFIG_TFM_SOURCE_PATH=<TF-M base folder>/trusted-firmware-m \
          -G "Unix Makefiles" -DTFM_PROFILE=profile_medium \
          -DTEST_S=ON -DTEST_NS=ON -DBL2=OFF \
          -DMCU_SDK_REGRESSION=ON
    cmake --build build_spe -- install
    cmake -S . -B build_test -G"Unix Makefiles" \
          -DCONFIG_SPE_PATH=<TF-M base folder>/tf-m-tests/tests_reg/build_spe/api_ns \
          -DMCU_SDK_REGRESSION=ON
    cmake --build build_test

.. note::

    ``-DMCU_SDK_REGRESSION=ON`` enlarges the secure partition (flash 160 KB,
    RAM 50 KB) so the regression tests fit. Pass it to both the secure and the
    non-secure build, so that both sides use the same memory layout.

.. note::

    The ROM API flash service (``USE_TFM_ROMAPI_FLASH_SERVICE``) is enabled by
    default in ``config.cmake``. It gives the non-secure application flash
    access through the TF-M Platform service, so ``TFM_PARTITION_PLATFORM`` is
    enabled automatically.

***********************************
2. Flashing TF-M with Segger J-Link
***********************************

Prerequisites:

#. Install the `J-Link Software and documentation pack`_.
#. Connect the board to the host through the on-board debug USB port.
#. Have the TF-M images available: ``tfm_s.bin`` from ``build_spe/bin/`` and
   ``tfm_ns.bin`` from ``build_test/bin/``.

Load addresses on this board:

.. list-table::
    :header-rows: 1

    * - Image
      - Address
    * - Secure image (``tfm_s.bin``)
      - ``0x0``
    * - Non-secure image (``tfm_ns.bin``)
      - ``0x24000``

Flash Erase
===========

.. warning::

    Erase only the application area. The end of the main flash holds the CMPA
    and Secure Installer regions, so do not erase the whole flash. Run the
    erase step only when a full reflash is needed.

.. code-block:: console

    JLinkExe -device MCXL255_M33 -if SWD -speed 4000 -autoconnect 1
    J-Link>r
    J-Link>h
    J-Link>erase 0x0 0x56000
    J-Link>r

Flash Write
===========

Flash the secure and non-secure TF-M images:

.. code-block:: console

    JLinkExe -device MCXL255_M33 -if SWD -speed 4000 -autoconnect 1
    J-Link>r
    J-Link>h
    J-Link>loadbin <TF-M base folder>/tf-m-tests/tests_reg/build_spe/bin/tfm_s.bin,0x0
    J-Link>h
    J-Link>loadbin <TF-M base folder>/tf-m-tests/tests_reg/build_test/bin/tfm_ns.bin,0x24000
    J-Link>r

.. note::

    The NS offset ``0x24000`` is for the demo build, with the default 144 KB
    secure partition. The regression test build uses
    ``-DMCU_SDK_REGRESSION=ON`` and a 160 KB secure partition, so flash its
    NS image at ``0x28000`` instead. Check this against the built layout
    before flashing.

.. _J-Link Software and documentation pack: https://www.segger.com/jlink-software.html

--------------

*Copyright 2026 NXP*
*SPDX-License-Identifier: BSD-3-Clause*
