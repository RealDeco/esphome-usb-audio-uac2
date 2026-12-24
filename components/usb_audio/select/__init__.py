import esphome.codegen as cg
from esphome.components import select
import esphome.config_validation as cv
from esphome.const import ENTITY_CATEGORY_CONFIG
from esphome.cpp_helpers import register_component, register_parented
from esphome.types import ConfigType

from .. import (
    CONF_TYPE,
    CONF_USB_AUDIO_ID,
    TYPE_INPUT,
    TYPE_SCHEMA,
    TYPE_VALIDATOR,
    USBAudioComponent,
    final_validate_one_per_type,
    usb_audio_ns,
)

USBAudioOutputSelect = usb_audio_ns.class_(
    "USBAudioOutputSelect", select.Select, cg.Component
)

# In the order of OutputKind
OUTPUTS = ["Automatic", "Headphones", "Speakers", "Line out", "Digital out"]
# In the order of InputKind
INPUTS = ["Automatic", "Microphone", "Line in", "Digital in"]

CONFIG_SCHEMA = (
    select.select_schema(USBAudioOutputSelect, entity_category=ENTITY_CATEGORY_CONFIG)
    .extend(
        {
            cv.GenerateID(CONF_USB_AUDIO_ID): cv.use_id(USBAudioComponent),
            TYPE_SCHEMA: TYPE_VALIDATOR,
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)

FINAL_VALIDATE_SCHEMA = final_validate_one_per_type("select")


async def to_code(config: ConfigType) -> None:
    is_input = config[CONF_TYPE] == TYPE_INPUT
    var = await select.new_select(config, options=INPUTS if is_input else OUTPUTS)
    await register_component(var, config)
    hub = await cg.get_variable(config[CONF_USB_AUDIO_ID])
    await register_parented(var, hub)
    if is_input:
        cg.add(var.set_input(True))
