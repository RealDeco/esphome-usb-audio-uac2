#include "usb_audio_text_sensor.h"

#ifdef USE_USB_AUDIO

#include <cstdio>

#include "esphome/core/log.h"

namespace esphome::usb_audio {

ESPHOME_LOG_TAG(TAG, "usb_audio.text_sensor");

void USBAudioOutputTextSensor::setup() {
  // The hub may have opened an output or input before this setup().
  uint8_t open_iface = 0;
  if (this->input_) {
    InputKind open_kind = InputKind::AUTOMATIC;
    const bool open = this->parent_->get_open_input(open_iface, open_kind);
    this->publish_(open ? open_iface : -1, input_kind_name(open_kind));
    this->parent_->add_on_input_callback(
        [this](int iface, InputKind kind) { this->publish_(iface, input_kind_name(kind)); });
    return;
  }
  OutputKind open_kind = OutputKind::AUTOMATIC;
  const bool open = this->parent_->get_open_output(open_iface, open_kind);
  this->publish_(open ? open_iface : -1, kind_name(open_kind));
  this->parent_->add_on_output_callback([this](int iface, OutputKind kind) { this->publish_(iface, kind_name(kind)); });
}

void USBAudioOutputTextSensor::publish_(int iface, const LogString *kind) {
  if (iface < 0) {
    this->publish_state("none");
    return;
  }
  // Holds "interface 255 (digital out)"
  char text[32];
  snprintf(text, sizeof(text), "interface %d (%s)", iface, LOG_STR_ARG(kind));
  this->publish_state(text);
}

void USBAudioOutputTextSensor::dump_config() {
  if (this->input_) {
    LOG_TEXT_SENSOR("", "USB Audio Input", this);
  } else {
    LOG_TEXT_SENSOR("", "USB Audio Output", this);
  }
}

}  // namespace esphome::usb_audio

#endif
