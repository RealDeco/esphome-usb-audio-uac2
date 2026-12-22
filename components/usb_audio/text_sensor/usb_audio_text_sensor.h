#pragma once

#include "esphome/core/defines.h"

#ifdef USE_USB_AUDIO

#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/core/component.h"
#include "esphome/core/helpers.h"

#include "esphome/components/usb_audio/usb_audio.h"

namespace esphome::usb_audio {

/// The output of the connected device that is open for playback, as "interface 4 (headphones)", or with set_input()
/// the input open for recording, as "interface 2 (line in)"; "none" when there is none.
class USBAudioOutputTextSensor : public text_sensor::TextSensor, public Component, public Parented<USBAudioComponent> {
 public:
  void setup() override;
  void dump_config() override;
  void set_input(bool input) { this->input_ = input; }

 protected:
  /// iface is -1 when none is open; `kind` is the words for its kind.
  void publish_(int iface, const LogString *kind);

  bool input_{false};
};

}  // namespace esphome::usb_audio

#endif
