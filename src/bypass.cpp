#include <esp_wifi.h>

extern "C" {
  bool ieee80211_raw_frame_sanity_check(wifi_interface_t ifx, const uint8_t *buffer, int len) __attribute__((alias("__wrap_ieee80211_raw_frame_sanity_check")));
  bool __wrap_ieee80211_raw_frame_sanity_check(wifi_interface_t ifx, const uint8_t *buffer, int len) {
    return true; 
  }
}
