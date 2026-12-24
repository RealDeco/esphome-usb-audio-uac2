import esphome.codegen as cg
from esphome.components import text_sensor
import esphome.config_validation as cv
from esphome.const import ENTITY_CATEGORY_DIAGNOSTIC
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

USBAudioOutputTextSensor = usb_audio_ns.class_(
    "USBAudioOutputTextSensor", text_sensor.TextSensor, cg.Component
)

CONFIG_SCHEMA = (
    text_sensor.text_sensor_schema(
        USBAudioOutputTextSensor, entity_category=ENTITY_CATEGORY_DIAGNOSTIC
    )
    .extend(
        {
            cv.GenerateID(CONF_USB_AUDIO_ID): cv.use_id(USBAudioComponent),
            TYPE_SCHEMA: TYPE_VALIDATOR,
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)

FINAL_VALIDATE_SCHEMA = final_validate_one_per_type("text_sensor")


async def to_code(config: ConfigType) -> None:
    var = await text_sensor.new_text_sensor(config)
    await register_component(var, config)
    hub = await cg.get_variable(config[CONF_USB_AUDIO_ID])
    await register_parented(var, hub)
    if config[CONF_TYPE] == TYPE_INPUT:
        cg.add(var.set_input(True))
