###########
KW47/MCXW72
###########

The NXP KW47/MCXW72 SoC platform covers the KW47 and MCXW72 wireless MCUs.
They use the same silicon and the same device drivers, and provide an Arm
Cortex-M33 TrustZone application core. TF-M runs on CPU core 0.

The following boards use this platform. Select the board with
``-DTFM_PLATFORM=nxp/<board>``:

.. list-table::
    :header-rows: 1

    * - Board
      - ``TFM_PLATFORM``
      - Device on board
      - J-Link device
    * - FRDM-MCXW72
      - ``nxp/frdmmcxw72``
      - MCXW727C
      - ``MCXW727C_M33_0``
    * - MCX-W72-EVK
      - ``nxp/mcxw72evk``
      - MCXW727C
      - ``MCXW727C_M33_0``
    * - KW47-EVK
      - ``nxp/kw47evk``
      - KW47B42ZB7
      - ``KW47B42ZB7_M33_0``

The device of the board is selected by default. Another supported device
(MCXW727C or KW47B42ZB7) can be selected with
``-DNXP_DEVICE=<device>``, for example on a board fitted with that device.

****************
1. Building TF-M
****************

Prepare the tf-m-tests repository inside the TF-M base folder.

.. code-block:: bash

    cd <TF-M base folder>
    git clone https://git.trustedfirmware.org/TF-M/tf-m-tests.git

There are two options for the TF-M build: with or without the secondary
bootloader (BL2). With BL2, MCUboot is used in overwrite only mode and boots
the signed secure and non-secure image.

In the commands below, replace ``<board>`` with the board directory name from
the ``TFM_PLATFORM`` column of the table above, for example ``frdmmcxw72``.

1.1 Building TF-M demo with BL2
===============================

To build S and NS application image with BL2, run the following commands:

.. code:: bash

    cd <TF-M base folder>/tf-m-tests/tests_reg
    cmake -S spe -B build_spe -DTFM_PLATFORM=nxp/<board> \
          -DCONFIG_TFM_SOURCE_PATH=<TF-M base folder>/trusted-firmware-m \
          -G "Unix Makefiles" -DBL2=ON -DTFM_BL2_LOG_LEVEL=LOG_LEVEL_INFO
    cmake --build build_spe -- install
    cmake -S . -B build_test -G"Unix Makefiles" \
          -DCONFIG_SPE_PATH=<TF-M base folder>/tf-m-tests/tests_reg/build_spe/api_ns
    cmake --build build_test

1.2 Building TF-M demo without BL2
==================================

To build S and NS application image without BL2, run the following commands:

.. code:: bash

    cd <TF-M base folder>/tf-m-tests/tests_reg
    cmake -S spe -B build_spe -DTFM_PLATFORM=nxp/<board> \
          -DCONFIG_TFM_SOURCE_PATH=<TF-M base folder>/trusted-firmware-m \
          -G "Unix Makefiles" -DBL2=OFF
    cmake --build build_spe -- install
    cmake -S . -B build_test -G"Unix Makefiles" \
          -DCONFIG_SPE_PATH=<TF-M base folder>/tf-m-tests/tests_reg/build_spe/api_ns
    cmake --build build_test

1.3 Building TF-M regression tests with BL2
===========================================

To build the S and NS regression tests with BL2, run the following commands:

* Profile Medium:

.. code:: bash

    cd <TF-M base folder>/tf-m-tests/tests_reg
    cmake -S spe -B build_spe -DTFM_PLATFORM=nxp/<board> \
          -DCONFIG_TFM_SOURCE_PATH=<TF-M base folder>/trusted-firmware-m \
          -G "Unix Makefiles" -DTFM_PROFILE=profile_medium \
          -DTEST_S=ON -DTEST_NS=ON -DBL2=ON \
          -DTFM_BL2_LOG_LEVEL=LOG_LEVEL_INFO
    cmake --build build_spe -- install
    cmake -S . -B build_test -G"Unix Makefiles" \
          -DCONFIG_SPE_PATH=<TF-M base folder>/tf-m-tests/tests_reg/build_spe/api_ns
    cmake --build build_test

1.4 Building TF-M regression tests without BL2
==============================================

To build the S and NS regression tests without BL2, run the following
commands:

* Profile Medium:

.. code:: bash

    cd <TF-M base folder>/tf-m-tests/tests_reg
    cmake -S spe -B build_spe -DTFM_PLATFORM=nxp/<board> \
          -DCONFIG_TFM_SOURCE_PATH=<TF-M base folder>/trusted-firmware-m \
          -G "Unix Makefiles" -DTFM_PROFILE=profile_medium \
          -DTEST_S=ON -DTEST_NS=ON -DBL2=OFF
    cmake --build build_spe -- install
    cmake -S . -B build_test -G"Unix Makefiles" \
          -DCONFIG_SPE_PATH=<TF-M base folder>/tf-m-tests/tests_reg/build_spe/api_ns
    cmake --build build_test

***********************************
2. Flashing TF-M with Segger J-Link
***********************************

.. note::

    Precondition: the NBU (wireless core) firmware must already be programmed
    on the board. It is in a separate flash and is not changed by the steps
    below.

Prerequisites:

#. Install the `J-Link Software and documentation pack`_.
#. Connect the board to the host through the on-board debug USB port.
#. Have the TF-M images available:

   * With BL2: ``bl2.bin`` from ``build_spe/bin/`` and
     ``tfm_s_ns_signed.bin`` from ``build_test/bin/``.
   * Without BL2: ``tfm_s.bin`` from ``build_spe/bin/`` and ``tfm_ns.bin``
     from ``build_test/bin/``.

In the commands below, replace ``<J-Link device>`` with the J-Link device of
the board from the table above, for example ``MCXW727C_M33_0``.

Flash layout with BL2:

.. list-table::
    :header-rows: 1

    * - Area
      - Address
      - Size
    * - BL2 (MCUboot)
      - ``0x00000``
      - 64 KB
    * - Secure image primary slot
      - ``0x10000``
      - 256 KB
    * - Non-secure image primary slot
      - ``0x50000``
      - 192 KB
    * - Secure image secondary slot
      - ``0x80000``
      - 256 KB
    * - Non-secure image secondary slot
      - ``0xC0000``
      - 192 KB
    * - PS, ITS and NV counters
      - ``0xF0000``
      - 48 KB

Flash layout without BL2:

.. list-table::
    :header-rows: 1

    * - Area
      - Address
      - Size
    * - Secure image
      - ``0x00000``
      - 512 KB
    * - Non-secure image
      - ``0x80000``
      - 256 KB
    * - PS, ITS and NV counters
      - ``0xC0000``
      - 48 KB

Flash Erase
===========

.. code-block:: console

    JLinkExe -device <J-Link device> -if SWD -speed 4000 -autoconnect 1
    J-Link>r
    J-Link>h
    J-Link>erase 0x0 0x100000
    J-Link>r

Flash Write
===========

With BL2, flash the bootloader and the signed secure and non-secure image:

.. code-block:: console

    JLinkExe -device <J-Link device> -if SWD -speed 4000 -autoconnect 1
    J-Link>r
    J-Link>h
    J-Link>loadbin <TF-M base folder>/tf-m-tests/tests_reg/build_spe/bin/bl2.bin,0x0
    J-Link>h
    J-Link>loadbin <TF-M base folder>/tf-m-tests/tests_reg/build_test/bin/tfm_s_ns_signed.bin,0x10000
    J-Link>r

Without BL2, flash the secure and non-secure images:

.. code-block:: console

    JLinkExe -device <J-Link device> -if SWD -speed 4000 -autoconnect 1
    J-Link>r
    J-Link>h
    J-Link>loadbin <TF-M base folder>/tf-m-tests/tests_reg/build_spe/bin/tfm_s.bin,0x0
    J-Link>h
    J-Link>loadbin <TF-M base folder>/tf-m-tests/tests_reg/build_test/bin/tfm_ns.bin,0x80000
    J-Link>r

.. _J-Link Software and documentation pack: https://www.segger.com/jlink-software.html

--------------

*Copyright 2026 NXP*
*SPDX-License-Identifier: BSD-3-Clause*
