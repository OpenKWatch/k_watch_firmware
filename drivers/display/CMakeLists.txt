# SPDX-License-Identifier: Apache-2.0

zephyr_library_sources_ifdef(CONFIG_LPM013M126A_JDI lpm013m126a_jdi.c)
zephyr_library_sources_ifdef(CONFIG_LPM013M126A_JDI LPM013M126A.c)
