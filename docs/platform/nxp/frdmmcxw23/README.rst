###########
FRDM-MCXW23
###########

The NXP FRDM-MCXW23 is a development board for the MCXW23 wireless MCU,
which provides an Arm Cortex-M33 TrustZone application core.

MCU device and part on board is shown below:

* Device: MCXW236
* Boardname: frdmmcxw23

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
    cmake -S spe -B build_spe -DTFM_PLATFORM=nxp/frdmmcxw23 \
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
    cmake -S spe -B build_spe -DTFM_PLATFORM=nxp/frdmmcxw23 \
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
      - ``0x30000``

Flash Erase
===========

.. warning::

    Erase only the TF-M area (secure and non-secure images, PS, ITS and NV
    counters). The end of the flash holds the CFPA scratch and the protected
    flash regions, so do not erase the whole flash. Run the erase step only
    when a full reflash is needed.

.. code-block:: console

    JLinkExe -device MCXW236 -if SWD -speed 4000 -autoconnect 1
    J-Link>r
    J-Link>h
    J-Link>erase 0x0 0x6C000
    J-Link>r

Flash Write
===========

Flash the secure and non-secure TF-M images:

.. code-block:: console

    JLinkExe -device MCXW236 -if SWD -speed 4000 -autoconnect 1
    J-Link>r
    J-Link>h
    J-Link>loadbin <TF-M base folder>/tf-m-tests/tests_reg/build_spe/bin/tfm_s.bin,0x0
    J-Link>h
    J-Link>loadbin <TF-M base folder>/tf-m-tests/tests_reg/build_test/bin/tfm_ns.bin,0x30000
    J-Link>r

.. _J-Link Software and documentation pack: https://www.segger.com/jlink-software.html

--------------

*Copyright 2026 NXP*
*SPDX-License-Identifier: BSD-3-Clause*
