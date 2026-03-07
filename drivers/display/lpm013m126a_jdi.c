/*
 * Copyright (c) 2018 Jan Van Winkel <jan.van_winkel@dxplore.eu>
 * Copyright (c) 2021 Nordic Semiconductor
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define DT_DRV_COMPAT jdi_lpm013m126a

#include <errno.h>
#include <string.h>
#include <zephyr/device.h>
#include <zephyr/drivers/display.h>

#include "LPM013M126A.h"

struct lpm013m126a_jdi_config {
  uint16_t height;
  uint16_t width;
};

struct lpm013m126a_jdi_data {
  enum display_pixel_format current_pixel_format;
};

static uint8_t rgb565_to_lcd4(uint16_t rgb565) {
  uint8_t r5 = (rgb565 >> 11) & 0x1F;
  uint8_t g6 = (rgb565 >> 5) & 0x3F;
  uint8_t b5 = rgb565 & 0x1F;
  uint8_t r1 = (r5 >= 16U) ? 1U : 0U;
  uint8_t g1 = (g6 >= 32U) ? 1U : 0U;
  uint8_t b1 = (b5 >= 16U) ? 1U : 0U;

  return (uint8_t)((((r1 << 2) | (g1 << 1) | b1) << 1) & 0x0F);
}

static int lpm013m126a_jdi_init(const struct device* dev) {
  struct lpm013m126a_jdi_data* disp_data = dev->data;
  int ret;

  disp_data->current_pixel_format = PIXEL_FORMAT_RGB_565;

  ret = cmlcd_init();
  if (ret < 0) {
    return ret;
  }

  cmlcd_set_blink_mode(LCD_BLINKMODE_NONE);
  cmlcd_cls();
  cmlcd_refresh();

  return 0;
}

static int lpm013m126a_jdi_write(const struct device* dev, const uint16_t x, const uint16_t y,
                                 const struct display_buffer_descriptor* desc, const void* buf) {
  const struct lpm013m126a_jdi_config* config = dev->config;

  ARG_UNUSED(buf);

  __ASSERT(desc->width <= desc->pitch, "Pitch is smaller than width");
  __ASSERT(desc->pitch <= config->width, "Pitch in descriptor is larger than screen size");
  __ASSERT(desc->height <= config->height, "Height in descriptor is larger than screen size");
  __ASSERT(x + desc->pitch <= config->width, "Writing outside screen boundaries in horizontal direction");
  __ASSERT(y + desc->height <= config->height, "Writing outside screen boundaries in vertical direction");

  if (desc->width > desc->pitch || x + desc->pitch > config->width || y + desc->height > config->height) {
    return -EINVAL;
  }

  if (buf == NULL) {
    return -EINVAL;
  }

  if (((desc->pitch * desc->height) * 2U) > desc->buf_size) {
    return -EINVAL;
  }

  if (((struct lpm013m126a_jdi_data*)dev->data)->current_pixel_format != PIXEL_FORMAT_RGB_565) {
    return -ENOTSUP;
  }

  const uint8_t* px = buf;

  for (uint16_t row = 0; row < desc->height; row++) {
    uint32_t row_base = (uint32_t)row * desc->pitch;

    for (uint16_t col = 0; col < desc->width; col++) {
      uint32_t p = (row_base + col) * 2U;
      uint16_t rgb565 = (uint16_t)px[p] | ((uint16_t)px[p + 1U] << 8);

      cmlcd_draw_pixel((int16_t)(x + col), (int16_t)(y + row), rgb565_to_lcd4(rgb565));
    }
  }

  cmlcd_refresh();

  return 0;
}

static int lpm013m126a_jdi_blanking_off(const struct device* dev) {
  ARG_UNUSED(dev);
  return 0;
}

static int lpm013m126a_jdi_blanking_on(const struct device* dev) {
  ARG_UNUSED(dev);
  return 0;
}

static int lpm013m126a_jdi_set_brightness(const struct device* dev, const uint8_t brightness) {
  ARG_UNUSED(dev);
  return cmlcd_backlight_set(brightness);
}

static int lpm013m126a_jdi_set_contrast(const struct device* dev, const uint8_t contrast) {
  ARG_UNUSED(dev);
  ARG_UNUSED(contrast);
  return 0;
}

static void lpm013m126a_jdi_get_capabilities(const struct device* dev, struct display_capabilities* capabilities) {
  const struct lpm013m126a_jdi_config* config = dev->config;
  struct lpm013m126a_jdi_data* disp_data = dev->data;

  memset(capabilities, 0, sizeof(struct display_capabilities));
  capabilities->x_resolution = config->width;
  capabilities->y_resolution = config->height;
  capabilities->supported_pixel_formats = PIXEL_FORMAT_RGB_565;
  capabilities->current_pixel_format = disp_data->current_pixel_format;
  capabilities->screen_info = SCREEN_INFO_MONO_VTILED | SCREEN_INFO_MONO_MSB_FIRST;
}

static int lpm013m126a_jdi_set_pixel_format(const struct device* dev, const enum display_pixel_format pixel_format) {
  struct lpm013m126a_jdi_data* disp_data = dev->data;

  disp_data->current_pixel_format = pixel_format;
  return 0;
}

static DEVICE_API(display, lpm013m126a_jdi_api) = {
    .blanking_on = lpm013m126a_jdi_blanking_on,
    .blanking_off = lpm013m126a_jdi_blanking_off,
    .write = lpm013m126a_jdi_write,
    .set_brightness = lpm013m126a_jdi_set_brightness,
    .set_contrast = lpm013m126a_jdi_set_contrast,
    .get_capabilities = lpm013m126a_jdi_get_capabilities,
    .set_pixel_format = lpm013m126a_jdi_set_pixel_format,
};

#define LPM013M126A_JDI_DEFINE(n)                                                                               \
  static const struct lpm013m126a_jdi_config lpm013m126a_jdi_config_##n = {                                     \
      .height = DT_INST_PROP(n, height),                                                                        \
      .width = DT_INST_PROP(n, width),                                                                          \
  };                                                                                                            \
                                                                                                                \
  static struct lpm013m126a_jdi_data lpm013m126a_jdi_data_##n;                                                  \
                                                                                                                \
  DEVICE_DT_INST_DEFINE(n, &lpm013m126a_jdi_init, NULL, &lpm013m126a_jdi_data_##n, &lpm013m126a_jdi_config_##n, \
                        POST_KERNEL, CONFIG_DISPLAY_INIT_PRIORITY, &lpm013m126a_jdi_api);

DT_INST_FOREACH_STATUS_OKAY(LPM013M126A_JDI_DEFINE)
