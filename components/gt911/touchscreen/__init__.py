# SPDX-License-Identifier: MIT
# Copyright (c) 2019 ESPHome
# Source: esphome/esphome 2026.6.4, esphome/components/gt911/touchscreen/__init__.py
# Modified 2026-11-22: M5Paper interrupt pin and wake handling; license notices.
from esphome import pins
import esphome.codegen as cg
from esphome.components import i2c, touchscreen
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_INTERRUPT_PIN, CONF_RESET_PIN

from .. import gt911_ns

GT911ButtonListener = gt911_ns.class_("GT911ButtonListener")
GT911Touchscreen = gt911_ns.class_(
    "GT911Touchscreen",
    touchscreen.Touchscreen,
    i2c.I2CDevice,
)

# Lokaler Patch (upstream esphome/esphome#14953): Die offizielle Komponente
# verlangt seit PR #14358 pauschal einen Output-fähigen Pin für
# interrupt_pin, um IO-Expander-Pins (die zur Konfiguration Output brauchen)
# zu unterstuetzen — der C++-Code selbst unterscheidet aber schon korrekt
# zwischen echtem MCU-Pin (nur Input nötig, siehe is_internal()-Check in
# setup_internal_()) und Expander-Pin. Auf dem M5Paper ist der GT911-INT-Pin
# GPIO36, Teil der GPIO34-39-Gruppe, die auf dem ESP32 NUR Input kann — die
# alte Schema-Anforderung lehnt das beim Compile ab ("does not support
# output pin mode"), obwohl es zur Laufzeit funktionieren würde. Fix:
# akzeptiere beides (echter Input-Pin ODER Output-fähiger Expander-Pin).
CONFIG_SCHEMA = touchscreen.TOUCHSCREEN_SCHEMA.extend(
    {
        cv.GenerateID(): cv.declare_id(GT911Touchscreen),
        cv.Optional(CONF_INTERRUPT_PIN): cv.Any(
            pins.internal_gpio_input_pin_schema, pins.gpio_output_pin_schema
        ),
        cv.Optional(CONF_RESET_PIN): pins.gpio_output_pin_schema,
    }
).extend(i2c.i2c_device_schema(0x5D))


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await touchscreen.register_touchscreen(var, config)
    await i2c.register_i2c_device(var, config)

    if interrupt_pin := config.get(CONF_INTERRUPT_PIN):
        cg.add(var.set_interrupt_pin(await cg.gpio_pin_expression(interrupt_pin)))
    if reset_pin := config.get(CONF_RESET_PIN):
        cg.add(var.set_reset_pin(await cg.gpio_pin_expression(reset_pin)))
