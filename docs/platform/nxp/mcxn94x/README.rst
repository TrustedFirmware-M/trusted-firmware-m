#######
MCXN94x
#######

The NXP MCXN94x SoC platform covers the MCXN24x, MCXN52x, MCXN53x, MCXN54x,
MCXN55x and MCXN94x devices, which provide an Arm Cortex-M33 TrustZone core
and use the same device drivers. TF-M runs on CPU core 0 of the dual core
devices.

The following boards use this platform. Select the board with
``-DTFM_PLATFORM=nxp/<board>``:

.. list-table::
    :header-rows: 1

    * - Board
      - ``TFM_PLATFORM``
      - Device on board
      - J-Link device
    * - `FRDM-MCXN947`_
      - ``nxp/frdmmcxn947``
      - MCXN947
      - ``MCXN947_M33_0``
    * - FRDM-MCXN947T
      - ``nxp/frdmmcxn947t``
      - MCXN947T
      - ``MCXN947T_M33_0``
    * - MCX-N9XX-EVK
      - ``nxp/mcxn9xxevk``
      - MCXN947
      - ``MCXN947_M33_0``
    * - MCX-N5XX-EVK
      - ``nxp/mcxn5xxevk``
      - MCXN547
      - ``MCXN547_M33_0``

The device of the board is selected by default. Another supported device
(MCXN947, MCXN947T, MCXN547 or MCXN946) can be selected with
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
the ``TFM_PLATFORM`` column of the table above, for example ``frdmmcxn947``.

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

1.5 Building for the 1 MB flash MCXN946 device
==============================================

The 1 MB flash MCXN946 device is selected with ``-DNXP_DEVICE=MCXN946``
added to the ``cmake -S spe`` commands above. On this device:

* Without BL2, the secure and non-secure images are 320 KB each
  (non-secure image at ``0x50000``).
* With BL2, the secure image slots are 192 KB and the non-secure image
  slots are 128 KB (signed image at ``0x10000``, non-secure image at
  ``0x40000``). The profile medium regression test images use nearly all of
  these slots, so larger profiles or extra test suites do not fit.

***********************************
2. Flashing TF-M with Segger J-Link
***********************************

Prerequisites:

#. Install the `J-Link Software and documentation pack`_.
#. Connect the board to the host through the on-board debug USB port.
#. Have the TF-M images available:

   * With BL2: ``bl2.bin`` from ``build_spe/bin/`` and
     ``tfm_s_ns_signed.bin`` from ``build_test/bin/``.
   * Without BL2: ``tfm_s.bin`` from ``build_spe/bin/`` and ``tfm_ns.bin``
     from ``build_test/bin/``.

In the commands below, replace ``<J-Link device>`` with the J-Link device of
the board from the table above, for example ``MCXN947_M33_0``.

Flash layout of the 2 MB flash devices with BL2:

.. list-table::
    :header-rows: 1

    * - Area
      - Address
      - Size
    * - BL2 (MCUboot)
      - ``0x000000``
      - 64 KB
    * - Secure image primary slot
      - ``0x010000``
      - 288 KB
    * - Non-secure image primary slot
      - ``0x058000``
      - 256 KB
    * - Secure image secondary slot
      - ``0x098000``
      - 288 KB
    * - Non-secure image secondary slot
      - ``0x0E0000``
      - 256 KB
    * - PS, ITS and NV counters
      - ``0x120000``
      - 48 KB

Flash layout of the 2 MB flash devices without BL2:

.. list-table::
    :header-rows: 1

    * - Area
      - Address
      - Size
    * - Secure image
      - ``0x000000``
      - 512 KB
    * - Non-secure image
      - ``0x080000``
      - 512 KB
    * - PS, ITS and NV counters
      - ``0x100000``
      - 48 KB

Flash Erase
===========

.. code-block:: console

    JLinkExe -device <J-Link device> -if SWD -speed 4000 -autoconnect 1
    J-Link>r
    J-Link>h
    J-Link>exec EnableEraseAllFlashBanks
    J-Link>erase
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

Without BL2, flash the secure and non-secure images (on the 1 MB flash
MCXN946 device, flash ``tfm_ns.bin`` at ``0x50000``):

.. code-block:: console

    JLinkExe -device <J-Link device> -if SWD -speed 4000 -autoconnect 1
    J-Link>r
    J-Link>h
    J-Link>loadbin <TF-M base folder>/tf-m-tests/tests_reg/build_spe/bin/tfm_s.bin,0x0
    J-Link>h
    J-Link>loadbin <TF-M base folder>/tf-m-tests/tests_reg/build_test/bin/tfm_ns.bin,0x80000
    J-Link>r

.. _FRDM-MCXN947: https://www.nxp.com/design/design-center/development-boards-and-designs/FRDM-MCXN947
.. _J-Link Software and documentation pack: https://www.segger.com/jlink-software.html

--------------

*Copyright 2025-2026 NXP*
*SPDX-License-Identifier: BSD-3-Clause*
