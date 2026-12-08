#pragma once

#include <Arduino.h>

#include "AppConfig.h"
#include "Diagnostics.h"
#include "WifiManager.h"

namespace svb {

class SvitlobotClient {
 public:
  enum class Result : uint8_t {
    Never,
    Success,
    Paused,
    MissingConfiguration,
    NoWifi,
    ClockNotReady,
    WaitingSlot,
    TlsError,
    HttpError
  };

  struct Attempt {
    DiagnosticTime time;
    uint16_t durationMs;
    int16_t httpCode;
    Result result;
    bool off;
    bool custom;
  };

#if defined(SVB_PROFILE_MINIMAL)
  static constexpr uint8_t kHistoryCapacity = 16;
#else
  static constexpr uint8_t kHistoryCapacity = 120;
#endif

  SvitlobotClient(AppConfig& config, WifiManager& wifi, Diagnostics& diagnostics)
      : config_(config), wifi_(wifi), diagnostics_(diagnostics) {}

  void begin();
  void loop();
  void requestPingNow();
  void requestPingAfter(uint32_t delayMs);
  void queueOffNotification();
  void cancelQueuedOffNotification();
  String statusPageUrl() const;

  Result result() const { return result_; }
  const char* resultName() const { return resultName(result_); }
  static const char* resultName(Result result);
  int httpCode() const { return httpCode_; }
  uint32_t lastAttemptMs() const { return lastAttemptMs_; }
  uint32_t lastSuccessMs() const { return lastSuccessMs_; }
  bool offQueued() const { return offQueued_; }
  bool clockReady() const;
  const Attempt* lastHeartbeat() const {
    return lastHeartbeat_.result == Result::Never ? nullptr : &lastHeartbeat_;
  }
  const DiagnosticTime* lastHeartbeatSuccess() const {
    return heartbeatSucceeded_ ? &lastHeartbeatSuccess_ : nullptr;
  }
  uint32_t requestCount() const { return requestCount_; }
  uint32_t errorCount() const { return errorCount_; }
  uint8_t historyCount() const { return historyCount_; }
  const Attempt& recentAttempt(uint8_t offset) const;

 private:
  bool sendRequest(bool off);
  void recordAttempt(DiagnosticTime startedAt, uint32_t finishedAtMs, bool off);
  String requestUrl(bool off) const;
  bool customBackend() const;
  void ensureClockStarted();

  AppConfig& config_;
  WifiManager& wifi_;
  Diagnostics& diagnostics_;
  PingSlots slots_;
  Result result_ = Result::Never;
  int httpCode_ = 0;
  uint32_t lastAttemptMs_ = 0;
  uint32_t lastSuccessMs_ = 0;
  uint32_t nextPingMs_ = 0;
  uint32_t pingRequestAtMs_ = 0;
  uint32_t offRetryAtMs_ = 0;
  uint32_t offRetryMs_ = 30000;
  Attempt history_[kHistoryCapacity]{};
  Attempt lastHeartbeat_{};
  DiagnosticTime lastHeartbeatSuccess_{};
  uint32_t requestCount_ = 0;
  uint32_t errorCount_ = 0;
  uint8_t historyHead_ = 0;
  uint8_t historyCount_ = 0;
  bool heartbeatSucceeded_ = false;
  bool clockStarted_ = false;
  bool pingRequested_ = false;
  bool offQueued_ = false;
};

}  // namespace svb
