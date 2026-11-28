#pragma once

#include "esphome.h"
#include "esphome/components/remote_base/raw_protocol.h"
#include "esphome/components/remote_base/rc_switch_protocol.h"

// Sample diagnostic work before invoking dumpers; event debounce is independent.
inline bool rf_diagnostic_log_due(uint32_t now) {
  static uint32_t last_log = 0;
  static bool logged = false;
  if (logged && uint32_t(now - last_log) < 1000U)
    return false;
  last_log = now;
  logged = true;
  return true;
}

// Store raw information
inline void rf_handle_raw(auto &pulses, int debounce_ms, bool enable_raw_logging) {
  id(last_raw_pulses) = pulses.size();
  id(last_raw_bits)   = pulses.size() / 2;

  if (enable_raw_logging != 0) {
    ESP_LOGI("RAW", "pulses=%d bits=%d",
         id(last_raw_pulses), id(last_raw_bits));
  }
}

// Process rc_switch data using raw info
inline void rf_handle_rcswitch(esphome::remote_base::RCSwitchData &x, int debounce_ms, uint64_t minimum_code) {
    int bits = id(last_raw_bits);
    id(debounced) = false;
    switch (x.protocol) {

      // Lengths are raw pulse-pair estimates, allowing up to two framing pairs.
      case 1:  // Intertechno et al: 24 bits
      case 4:  // Globaltronics, Kjell & Company, SilverCrest: 24 bits
      case 5:  // Globaltronics, SilverCrest: 24 bits
        if (bits < 24 || bits > 26) {
          return;
        }
        break;

      case 2:  // ELV: 28 bits; Conrad RSL88R/B: 32 bits
        if (!((bits >= 28 && bits <= 30) ||
              (bits >= 32 && bits <= 34))) {
          return;
        }
        break;

      case 8:  // A-Trust et al
        if (bits < 64 || bits > 70) {
          return;
        }
        break;

      default:  //other protocols - no length check
        return;
    }

    // Apply to every supported protocol. Equality is rejected too.
    // Reject fragments before debounce so they cannot consume its interval.
    if (x.code <= minimum_code) {
      return;
    }

    static uint32_t last_time = 0;
    static uint8_t  last_proto_local = 0;
    static uint64_t last_code_local = 0;

    uint32_t now = millis();

    // Debounce using provided debounce_ms
    if (now - last_time < debounce_ms &&
        x.protocol == last_proto_local) {
      return;
    }




    last_time = now;
    last_code_local = x.code;
    last_proto_local = x.protocol;

    id(last_proto) = x.protocol;
    id(last_code) = x.code;

    // ✔ Debounced Log
    ESP_LOGI("RCS_DEB", "Debounced RCSwitch → proto=%d code=%llu bitCount=%d", x.protocol, (unsigned long long) x.code, bits);
    id(debounced) = true;
         
}
