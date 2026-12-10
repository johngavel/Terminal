#ifndef GAVEL_TERMINAL_DEBUG_H
#define GAVEL_TERMINAL_DEBUG_H
/*
 Debug.h - Singleton multicaster for TerminalLibrary::OutputInterface sinks
 - Header-only
 - Thread/ISR-safe critical sections (saves/restores interrupt state; uses critical_section on RP2040/RP2350)
 - Non-owning sink pointers: callers must call deregisterOutput() before destroying a sink
 - Compiles out to no-ops when TERMINAL_ENABLE_DEBUG is not defined
*/
#include "output_interface.h"

#include <stdarg.h>
#include <stdio.h>

#if defined(ARDUINO_ARCH_RP2040) || defined(ARDUINO_ARCH_RP2350)
#include <pico/sync.h>
#endif

#ifndef GAVEL_TERMINAL_MAX_SINKS
#ifdef TERMINAL_MAX_SINKS
#define GAVEL_TERMINAL_MAX_SINKS TERMINAL_MAX_SINKS
#else
#define GAVEL_TERMINAL_MAX_SINKS 8
#endif
#endif
#ifndef TERMINAL_MAX_SINKS
#define TERMINAL_MAX_SINKS GAVEL_TERMINAL_MAX_SINKS
#endif

namespace TerminalLibrary {
// ============================================================================
// Build-time switch
// ============================================================================
/**
 * If TERMINAL_ENABLE_DEBUG is not defined, this header provides a stubbed
 * singleton whose methods are no-ops. Call sites compile, and the optimizer
 * removes all code and strings.
 */
#if !defined(TERMINAL_ENABLE_DEBUG)
// ------------------------------ NO-OP (Release) ------------------------------
class Debug {
public:
  static Debug& instance() {
    static Debug inst; // still a trivial singleton for call-site compatibility
    return inst;
  }
  inline void registerOutput(OutputInterface*) {}
  inline void deregisterOutput(OutputInterface*) {}
  inline void print(const String&) {}
  inline void print(const char*) {}
  inline void print(const __FlashStringHelper*) {}
  inline void print(COLOR, const String&) {}
  inline void print(COLOR, const char*) {}
  inline void print(COLOR, const __FlashStringHelper*) {}
  inline void println() {}
  inline void println(const String&) {}
  inline void println(const char*) {}
  inline void println(const __FlashStringHelper*) {}
  inline void printf(const char*, ...) {}
  inline void printf(COLOR, const char*, ...) {}
#ifdef TERMINAL_LOGGING
  inline void print(PRINT_TYPES, const String&) {}
  inline void print(PRINT_TYPES, const char*) {}
  inline void print(PRINT_TYPES, const __FlashStringHelper*) {}
  inline void print(PRINT_TYPES, const String&, const String&) {}
  inline void print(PRINT_TYPES, const char*, const char*) {}
  inline void println(PRINT_TYPES, const String&) {}
  inline void println(PRINT_TYPES, const char*) {}
  inline void println(PRINT_TYPES, const __FlashStringHelper*) {}
  inline void println(PRINT_TYPES, const String&, const String&) {}
  inline void println(PRINT_TYPES, const char*, const char*) {}
#endif
#ifdef TERMINAL_HEX_STRING
  inline void hexdump(unsigned char*, unsigned long) {}
#endif
#ifdef TERMINAL_BANNER
  inline void banner() {}
#endif
  inline void prompt() {}

private:
  Debug() = default;
  Debug(const Debug&) = delete;
  Debug& operator=(const Debug&) = delete;
};
#else
// ------------------------------ ACTIVE (Debug) ------------------------------
/**
 * Locking:
 * - Default: disable interrupts during tiny critical sections (Arduino-safe)
 * - Optional: define TERMINAL_USE_SPINLOCK to use std::atomic_flag spinlock
 */
#if defined(TERMINAL_USE_SPINLOCK)
#include <atomic>
#endif

class Debug {
public:
  // --- Singleton access ---
  static Debug& instance() {
    // Since we only protect tiny registry changes and do fan-out lock-free,
    // function-static init is fine (C++11 thread-safe initialization).
    static Debug inst;
    return inst;
  }

  Debug(const Debug&) = delete;
  Debug& operator=(const Debug&) = delete;

  // Register a sink (no ownership). Duplicate-safe; ignores if full.
  inline void registerOutput(OutputInterface* out) {
    if (!out) return;
    LockGuard g(*this);
    // Check duplicate
    for (size_t i = 0; i < sinks_count_; ++i) {
      if (sinks_[i] == out) return;
    }
    // Add if capacity allows
    if (sinks_count_ < TERMINAL_MAX_SINKS) { sinks_[sinks_count_++] = out; }
  }

  // Deregister a sink. Safe to call even if not present.
  inline void deregisterOutput(OutputInterface* out) {
    if (!out) return;
    LockGuard g(*this);
    for (size_t i = 0; i < sinks_count_; /*increment inside*/) {
      if (sinks_[i] == out) {
        // compact by moving last into this slot
        sinks_[i] = sinks_[sinks_count_ - 1];
        --sinks_count_;
      } else {
        ++i;
      }
    }
  }

  // --------------------------------------------------------------------------
  // Plain printing
  // --------------------------------------------------------------------------
  inline void print(const String& line) { print(line.c_str()); }

  inline void print(const char* line) {
    if (!line) return;
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
#ifdef TERMINAL_LOGGING
      if (w) w->print(TRACE, line);
#else
      if (w) w->print(line);
#endif
    }
  }

  inline void print(const __FlashStringHelper* line) {
    if (!line) return;
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
#ifdef TERMINAL_LOGGING
      if (w) w->print(TRACE, line);
#else
      if (w) w->print(line);
#endif
    }
  }

  // Print with color to all sinks
  inline void print(COLOR color, const String& line) { print(color, line.c_str()); }

  inline void print(COLOR color, const char* line) {
    if (!line) return;
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->print(color, line);
    }
  }

  inline void print(COLOR color, const __FlashStringHelper* line) {
    if (!line) return;
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->print(color, line);
    }
  }

  // println() blank line
  inline void println() {
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->println();
    }
  }

  // println(line) — supports both TERMINAL_LOGGING and no-logging
  inline void println(const String& line) { println(line.c_str()); }

  inline void println(const char* line) {
    if (!line) return;
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (!w) continue;
#ifdef TERMINAL_LOGGING
      w->print(TRACE, line);
      w->println();
#else
      w->println(line);
#endif
    }
  }

  inline void println(const __FlashStringHelper* line) {
    if (!line) return;
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (!w) continue;
#ifdef TERMINAL_LOGGING
      w->print(TRACE, line);
      w->println();
#else
      w->println(line);
#endif
    }
  }

  // --------------------------------------------------------------------------
  // printf-style helpers
  // --------------------------------------------------------------------------
  inline void printf(const char* fmt, ...) {
    if (!fmt) return;
    char small[128];
    va_list args;
    va_start(args, fmt);
    va_list copy;
    va_copy(copy, args);
    int n = ::vsnprintf(small, sizeof(small), fmt, copy);
    va_end(copy);
    if (n >= 0 && (size_t) n < sizeof(small)) {
      va_end(args);
      print(small);
      return;
    }
    int needed = (n < 0) ? 256 : (n + 1);
    char* buf = new char[(size_t) needed];
    if (!buf) {
      va_end(args);
      return;
    }
    ::vsnprintf(buf, (size_t) needed, fmt, args);
    va_end(args);
    print(buf);
    delete[] buf;
  }

  inline void printf(COLOR color, const char* fmt, ...) {
    if (!fmt) return;
    char small[128];
    va_list args;
    va_start(args, fmt);
    va_list copy;
    va_copy(copy, args);
    int n = ::vsnprintf(small, sizeof(small), fmt, copy);
    va_end(copy);
    if (n >= 0 && (size_t) n < sizeof(small)) {
      va_end(args);
      print(color, small);
      return;
    }
    int needed = (n < 0) ? 256 : (n + 1);
    char* buf = new char[(size_t) needed];
    if (!buf) {
      va_end(args);
      return;
    }
    ::vsnprintf(buf, (size_t) needed, fmt, args);
    va_end(args);
    print(color, buf);
    delete[] buf;
  }

  // --------------------------------------------------------------------------
  // Optional pass-throughs per your interface toggles
  // --------------------------------------------------------------------------
#ifdef TERMINAL_LOGGING
  inline void print(PRINT_TYPES type, const String& line) { print(type, line.c_str()); }
  inline void print(PRINT_TYPES type, const char* line) {
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->print(type, line);
    }
  }
  inline void print(PRINT_TYPES type, const __FlashStringHelper* line) {
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->print(type, line);
    }
  }
  inline void print(PRINT_TYPES type, const String& line, const String& line2) {
    print(type, line.c_str(), line2.c_str());
  }
  inline void print(PRINT_TYPES type, const char* line, const char* line2) {
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->print(type, line, line2);
    }
  }
  inline void println(PRINT_TYPES type, const String& line) { println(type, line.c_str()); }
  inline void println(PRINT_TYPES type, const char* line) {
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->println(type, line);
    }
  }
  inline void println(PRINT_TYPES type, const __FlashStringHelper* line) {
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->println(type, line);
    }
  }
  inline void println(PRINT_TYPES type, const String& line, const String& line2) {
    println(type, line.c_str(), line2.c_str());
  }
  inline void println(PRINT_TYPES type, const char* line, const char* line2) {
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->println(type, line, line2);
    }
  }
#endif // TERMINAL_LOGGING

#ifdef TERMINAL_HEX_STRING
  inline void hexdump(unsigned char* buffer, unsigned long length) {
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->hexdump(buffer, length);
    }
  }
#endif // TERMINAL_HEX_STRING

#ifdef TERMINAL_BANNER
  inline void banner() {
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->banner();
    }
  }
#endif // TERMINAL_BANNER

  inline void prompt() {
    auto snap = snapshotSinks_();
    for (size_t i = 0; i < snap.count; ++i) {
      auto* w = snap.arr[i];
      if (w) w->prompt();
    }
  }

private:
#if defined(ARDUINO_ARCH_RP2040) || defined(ARDUINO_ARCH_RP2350)
  Debug() { critical_section_init(&cs_); }
  ~Debug() { critical_section_deinit(&cs_); }
#else
  Debug() = default;
#endif

  // ---- Locking primitives ----
#if defined(TERMINAL_USE_SPINLOCK)
  std::atomic_flag spin_ = ATOMIC_FLAG_INIT;
  struct LockGuard {
    Debug& d_;
    explicit LockGuard(Debug& d) : d_(d) {
      while (d_.spin_.test_and_set(std::memory_order_acquire)) {
        // busy wait (critical sections are tiny)
      }
    }
    ~LockGuard() { d_.spin_.clear(std::memory_order_release); }
  };
#elif defined(ARDUINO_ARCH_RP2040) || defined(ARDUINO_ARCH_RP2350)
  // RP2040/RP2350: hardware spinlock + IRQ save/restore protects across both cores and ISRs.
  critical_section_t cs_;
  struct LockGuard {
    Debug& d_;
    explicit LockGuard(Debug& d) : d_(d) { critical_section_enter_blocking(&d_.cs_); }
    ~LockGuard() { critical_section_exit(&d_.cs_); }
  };
#elif defined(ARDUINO_ARCH_AVR)
  // AVR: single-core; save and restore SREG so nested critical sections preserve interrupt state.
  struct LockGuard {
    uint8_t sreg_;
    explicit LockGuard(Debug&) : sreg_(SREG) { noInterrupts(); }
    ~LockGuard() { SREG = sreg_; }
  };
#elif defined(ARDUINO)
  // Generic Arduino fallback (single-core; does not protect across multiple cores).
  struct LockGuard {
    explicit LockGuard(Debug&) { noInterrupts(); }
    ~LockGuard() { interrupts(); }
  };
#else
  // Host test environment: single-threaded.
  struct LockGuard {
    explicit LockGuard(Debug&) {}
  };
#endif

  // Snapshot container for sinks (no STL).
  struct SinkSnapshot {
    OutputInterface* arr[GAVEL_TERMINAL_MAX_SINKS];
    size_t count;
  };

  // Copy registry under lock so we can call sinks without holding the lock
  inline SinkSnapshot snapshotSinks_() {
    LockGuard g(*this);
    SinkSnapshot s{};
    s.count = sinks_count_;
    for (size_t i = 0; i < s.count; ++i) s.arr[i] = sinks_[i];
    return s;
  }

private:
  // Non-owning pointers; ensure deregisterOutput() is called before sink destruction.
  OutputInterface* sinks_[GAVEL_TERMINAL_MAX_SINKS]{};
  size_t sinks_count_{0};
};
#endif // TERMINAL_ENABLE_DEBUG

// ============================================================================
// Convenience macros (zero-cost in Release)
// ============================================================================
#if defined(TERMINAL_ENABLE_DEBUG)
#define DBG_PRINT(s)                                                                                                   \
  do { ::TerminalLibrary::Debug::instance().print((s)); } while (0)
#define DBG_PRINTC(c, s)                                                                                               \
  do { ::TerminalLibrary::Debug::instance().print((c), (s)); } while (0)
#define DBG_PRINTLN()                                                                                                  \
  do { ::TerminalLibrary::Debug::instance().println(); } while (0)
#define DBG_PRINTLNS(s)                                                                                                \
  do { ::TerminalLibrary::Debug::instance().println((s)); } while (0)
#define DBG_PRINTF(fmt, ...)                                                                                           \
  do { ::TerminalLibrary::Debug::instance().printf((fmt), ##__VA_ARGS__); } while (0)
#define DBG_PRINTFC(c, fmt, ...)                                                                                       \
  do { ::TerminalLibrary::Debug::instance().printf((c), (fmt), ##__VA_ARGS__); } while (0)
#define DBG_REGISTER(o)                                                                                                \
  do { ::TerminalLibrary::Debug::instance().registerOutput((o)); } while (0)
#define DBG_DEREGISTER(o)                                                                                              \
  do { ::TerminalLibrary::Debug::instance().deregisterOutput((o)); } while (0)
#else
#define DBG_PRINT(s)                                                                                                   \
  do {                                                                                                                 \
  } while (0)
#define DBG_PRINTC(c, s)                                                                                               \
  do {                                                                                                                 \
  } while (0)
#define DBG_PRINTLN()                                                                                                  \
  do {                                                                                                                 \
  } while (0)
#define DBG_PRINTLNS(s)                                                                                                \
  do {                                                                                                                 \
  } while (0)
#define DBG_PRINTF(fmt, ...)                                                                                           \
  do {                                                                                                                 \
  } while (0)
#define DBG_PRINTFC(c, fmt, ...)                                                                                       \
  do {                                                                                                                 \
  } while (0)
#define DBG_REGISTER(o)                                                                                                \
  do {                                                                                                                 \
  } while (0)
#define DBG_DEREGISTER(o)                                                                                              \
  do {                                                                                                                 \
  } while (0)
#endif

} // namespace TerminalLibrary
#endif // GAVEL_TERMINAL_DEBUG_H
