# SPDX-License-Identifier: MIT
# Copyright (c) 2019 ESPHome
# Source: esphome/esphome 2026.6.4, esphome/components/gt911/__init__.py
# Modified 2026-11-22: M5Paper interrupt pin and wake handling; license notices.
import esphome.codegen as cg

CODEOWNERS = ["@jesserockz", "@clydebarrow"]
DEPENDENCIES = ["i2c"]

gt911_ns = cg.esphome_ns.namespace("gt911")
