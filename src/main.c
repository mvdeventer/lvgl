/*
 * Copyright (c) 2018 Jan Van Winkel <jan.van_winkel@dxplore.eu>
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#include <stdio.h>
#include <string.h>
#include <zephyr/kernel.h>

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(app, LOG_LEVEL_INF);

/* DT width=296, height=176 */
#define DISP_W  296
#define DISP_H  176
#define FB_SIZE (DISP_W * DISP_H / 8)

static uint8_t fb[FB_SIZE];

int main(void)
{
	const struct device *display_dev;

	display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
	if (!device_is_ready(display_dev)) {
		LOG_ERR("Device not ready");
		return 0;
	}

	/* Thick black horizontal stripe across the full width, top third */
	LOG_INF("Thick stripe test");
	memset(fb, 0xFF, FB_SIZE);
	/* Tile rows 0-6 (top 56 pixels) = all black across full 296 cols */
	for (int tr = 0; tr < 7; tr++) {
		memset(fb + tr * DISP_W, 0x00, DISP_W);
	}

	struct display_buffer_descriptor desc = {
		.buf_size = FB_SIZE,
		.width    = DISP_W,
		.height   = DISP_H,
		.pitch    = DISP_W,
	};

	display_blanking_on(display_dev);
	int err = display_write(display_dev, 0, 0, &desc, fb);
	LOG_INF("result: %d", err);
	display_blanking_off(display_dev);

	while (1) {
		k_sleep(K_FOREVER);
	}
}
