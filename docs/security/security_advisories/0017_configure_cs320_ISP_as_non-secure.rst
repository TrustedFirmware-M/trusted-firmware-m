Advisory TFMV-17
================

+-----------------+------------------------------------------------------------+
| Title           | Corstone-320 Mali-C55 ISP NS-controlled Secure Execution   |
+=================+============================================================+
| CVE ID          | `CVE-2026-124849`_                                         |
+-----------------+------------------------------------------------------------+
| Public          | Dec 04, 2026                                               |
| Disclosure Date |                                                            |
+-----------------+------------------------------------------------------------+
| Versions        | v2.2.0 - `v2.3.1`_ inclusive                               |
| Affected        |                                                            |
+-----------------+------------------------------------------------------------+
| Configurations  | Corstone-320 platform                                      |
+-----------------+------------------------------------------------------------+
| Impact          | The vulnerability allows code executing in the Non-secure  |
|                 | Processing Environment (NSPE) to cross the security        |
|                 | boundary into the Secure Processing Environment (SPE).     |
+-----------------+------------------------------------------------------------+
| Fix Version     | `d4c979550248d1930da34fb8ea250ca6a946b39c`_                |
|                 | and TF-M `v2.3.1`_                                         |
+-----------------+------------------------------------------------------------+
| Credits         | Mohammad Seet                                              |
+-----------------+------------------------------------------------------------+

Background
----------

Trusted Firmware-M contains an incorrect Image Signal Processor (ISP) security
configuration in the Arm Corstone-320 platform implementation. TF-M grants
Non-secure software access to the Mali-C55 ISP control registers but does not
configure the ISP memory master to issue Non-secure transactions. Consequently,
a Non-secure application can use the ISP to write to Secure memory, bypassing
TrustZone isolation boundary.
Successful exploitation can result in privileged Secure code execution.

Impact
------

The vulnerability allows code executing in the Non-secure Processing Environment
(NSPE) to gain privileged execution in the Secure Processing Environment (SPE),
compromising the confidentiality, integrity and availability of Secure services.

Mitigation
----------

Configure the Mali-C55 ISP memory master to issue only Non-secure transactions
when its control registers are accessible to Non-secure software.

.. _CVE-2026-124849: https://www.cve.org/CVERecord?id=CVE-2026-124849
.. _v2.3.1: https://review.trustedfirmware.org/plugins/gitiles/TF-M/trusted-firmware-m/+/34e87a33a51eb58f196c3d938faa2296107a665f
.. _d4c979550248d1930da34fb8ea250ca6a946b39c: https://review.trustedfirmware.org/plugins/gitiles/TF-M/trusted-firmware-m/+/d4c979550248d1930da34fb8ea250ca6a946b39c

---------------------

*SPDX-License-Identifier: BSD-3-Clause*

*SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors*
