# SPDX-License-Identifier: MIT
from esphome import automation, pins
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import display, spi
from esphome.const import CONF_BUSY_PIN, CONF_ID, CONF_LAMBDA, CONF_PAGES, CONF_RESET_PIN

from . import m5paper_display_ns

DEPENDENCIES = ["spi", "esp32"]
M5PaperDisplay = m5paper_display_ns.class_(
    "M5PaperDisplay", display.DisplayBuffer, spi.SPIDevice
)
FullRefreshAction = m5paper_display_ns.class_("FullRefreshAction", automation.Action)

CONFIG_SCHEMA = cv.All(
    display.FULL_DISPLAY_SCHEMA.extend(
        {
            cv.GenerateID(): cv.declare_id(M5PaperDisplay),
            cv.Required(CONF_RESET_PIN): pins.internal_gpio_output_pin_schema,
            cv.Required(CONF_BUSY_PIN): pins.internal_gpio_input_pin_schema,
        }
    ).extend(cv.polling_component_schema("never")).extend(spi.spi_device_schema()),
    cv.has_at_most_one_key(CONF_PAGES, CONF_LAMBDA),
    cv.only_with_arduino,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await display.register_display(var, config)
    await spi.register_spi_device(var, config)
    for name in (CONF_RESET_PIN, CONF_BUSY_PIN):
        pin = await cg.gpio_pin_expression(config[name])
        cg.add(getattr(var, f"set_{name}")(pin))
    if hasattr(display, "add_writer"):
        await display.add_writer(var, config)
    elif CONF_LAMBDA in config:
        writer = await cg.process_lambda(
            config[CONF_LAMBDA], [(display.DisplayRef, "it")], return_type=cg.void
        )
        cg.add(var.set_writer(writer))


@automation.register_action(
    "m5paper_display.full_refresh",
    FullRefreshAction,
    automation.maybe_simple_id({cv.GenerateID(): cv.use_id(M5PaperDisplay)}),
    synchronous=True,
)
async def full_refresh_to_code(config, action_id, template_arg, args):
    action = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(action, config[CONF_ID])
    return action
