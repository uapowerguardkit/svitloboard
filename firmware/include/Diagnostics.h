#pragma once

#include <Arduino.h>
#include <time.h>

#include "BuildConfig.h"

namespace svb {

enum class EventLevel : uint8_t { Info, Warning, Error };

struct DiagnosticTime {
  uint32_t uptimeMs;
  uint32_t unixSeconds;
};

inline DiagnosticTime diagnosticTime(uint32_t uptimeMs) {
  const time_t unixSeconds = time(nullptr);
  return {uptimeMs, unixSeconds >= static_cast<time_t>(kValidUnixTime)
                       ? static_cast<uint32_t>(unixSeconds) : 0};
}

struct DiagnosticEvent {
  DiagnosticTime time;
  EventLevel level;
  char message[72];
};

class Diagnostics {
 public:
  static constexpr uint8_t kCapacity = 16;

  void add(EventLevel level, const String& message);
  uint8_t count() const { return count_; }
  const DiagnosticEvent& newest(uint8_t offset) const;

 private:
  DiagnosticEvent events_[kCapacity]{};
  uint8_t head_ = 0;
  uint8_t count_ = 0;
};

const char* eventLevelName(EventLevel level);

}  // namespace svb
