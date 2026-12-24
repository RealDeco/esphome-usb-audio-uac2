#pragma once

#include "esphome/core/defines.h"

#ifdef USE_ESP32

#include "esphome/components/select/select.h"
#include "esphome/core/component.h"
#include "esphome/core/preferences.h"

#include "esphome/components/usb_audio/usb_audio.h"

namespace esphome::usb_audio {

/// Which output of a device with several to play on, in the order of OutputKind; or with set_input() which input to
/// record from, in the order of InputKind.
class USBAudioOutputSelect : public select::Select, public Component, public Parented<USBAudioComponent> {
 public:
  void setup() override;
  void dump_config() override;
  void set_input(bool input) { this->input_ = input; }

 protected:
  void control(size_t index) override;
  void apply_(size_t index);

  ESPPreferenceObject pref_;
  bool input_{false};
};

}  // namespace esphome::usb_audio

#endif
