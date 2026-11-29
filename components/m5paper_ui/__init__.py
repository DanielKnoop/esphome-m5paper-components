# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Daniel Knoop
from esphome import automation
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_DISPLAY_ID
from esphome.components.m5paper_display.display import M5PaperDisplay

DEPENDENCIES = ["display"]
ui_ns = cg.esphome_ns.namespace("m5paper_ui")
M5PaperUi = ui_ns.class_("M5PaperUi", cg.Component)
RequestUpdateAction = ui_ns.class_("RequestUpdateAction", automation.Action)
FlushAction = ui_ns.class_("FlushAction", automation.Action)


def validate_timings(config):
    if config["max_delay"] < config["debounce"]:
        raise cv.Invalid("max_delay must be at least debounce")
    return config


CONFIG_SCHEMA = cv.All(
    cv.Schema({
        cv.GenerateID(): cv.declare_id(M5PaperUi),
        cv.Required(CONF_DISPLAY_ID): cv.use_id(M5PaperDisplay),
        cv.Optional("debounce", default="100ms"): cv.positive_time_period_milliseconds,
        cv.Optional("min_interval", default="250ms"): cv.positive_time_period_milliseconds,
        cv.Optional("max_delay", default="1s"): cv.positive_time_period_milliseconds,
    }).extend(cv.COMPONENT_SCHEMA),
    validate_timings,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_display(await cg.get_variable(config[CONF_DISPLAY_ID])))
    for name in ("debounce", "min_interval", "max_delay"):
        cg.add(getattr(var, "set_" + name)(config[name].total_milliseconds))


@automation.register_action("m5paper_ui.request_update", RequestUpdateAction,
                           automation.maybe_simple_id({cv.GenerateID(): cv.use_id(M5PaperUi)}),
                           synchronous=True)
async def request_update_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    return var


@automation.register_action("m5paper_ui.flush", FlushAction,
                           automation.maybe_simple_id({cv.GenerateID(): cv.use_id(M5PaperUi)}),
                           synchronous=True)
async def flush_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    return var
