# SPDX-License-Identifier: MIT
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import pins
from esphome.const import CONF_ID

DEPENDENCIES = ["esp32"]
power_ns = cg.esphome_ns.namespace("m5paper_power")
M5PaperPower = power_ns.class_("M5PaperPower", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(M5PaperPower),
        cv.Required("main_power_pin"): pins.internal_gpio_output_pin_schema,
        cv.Required("aux_power_pin"): pins.internal_gpio_output_pin_schema,
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    for name in ("main_power_pin", "aux_power_pin"):
        pin = await cg.gpio_pin_expression(config[name])
        cg.add(getattr(var, f"set_{name}")(pin))
