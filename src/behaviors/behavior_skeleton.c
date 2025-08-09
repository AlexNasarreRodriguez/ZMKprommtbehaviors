/*
 * Copyright (c) 2025
 * SPDX-License-Identifier: MIT
 */

#define DT_DRV_COMPAT prommt_behavior_skeleton

#include <zephyr/device.h>
#include <drivers/behavior.h>
#include <zephyr/logging/log.h>

#include <zmk/behavior.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

static int on_keymap_binding_pressed(struct zmk_behavior_binding *binding,
                                     struct zmk_behavior_binding_event event) {
    ARG_UNUSED(binding);
    LOG_INF("PROMMT skeleton pressed at position %d", event.position);
    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_keymap_binding_released(struct zmk_behavior_binding *binding,
                                      struct zmk_behavior_binding_event event) {
    ARG_UNUSED(binding);
    LOG_INF("PROMMT skeleton released at position %d", event.position);
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api behavior_skeleton_driver_api = {
    .binding_pressed = on_keymap_binding_pressed,
    .binding_released = on_keymap_binding_released,
};

#define PROMMT_SKELETON_INST(n)                                                                     \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, NULL, POST_KERNEL,                                \
                            CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &behavior_skeleton_driver_api);

DT_INST_FOREACH_STATUS_OKAY(PROMMT_SKELETON_INST)
