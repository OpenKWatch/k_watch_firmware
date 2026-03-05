# Copyright (c) 2024 Nordic Semiconductor ASA
# SPDX-License-Identifier: Apache-2.0

if(CONFIG_BLINK_GPIO_LED)
	target_sources(app PRIVATE gpio_led.c)
endif()
