#ifndef GAVEL_TERMINAL_TEST_STREAM_H
#define GAVEL_TERMINAL_TEST_STREAM_H

#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

class __FlashStringHelper;
#define F(string_literal) (reinterpret_cast<const __FlashStringHelper*>(string_literal))

class String {
public:
  String() = default;
  String(const char* s) : data_(s ? s : "") {}
  explicit String(char c) : data_(1, c) {}
  explicit String(int v) : data_(std::to_string(v)) {}
  explicit String(unsigned long v) : data_(std::to_string(v)) {}

  const char* c_str() const { return data_.c_str(); }
  size_t length() const { return data_.size(); }
  bool equals(const char* other) const { return other && data_ == other; }
  bool equals(const String& other) const { return data_ == other.data_; }
  int toInt() const { return std::atoi(data_.c_str()); }

  char operator[](size_t i) const { return data_[i]; }
  String operator+(const String& rhs) const { return String((data_ + rhs.data_).c_str()); }
  String operator+(const char* rhs) const { return String((data_ + (rhs ? rhs : "")).c_str()); }
  bool operator==(const String& rhs) const { return data_ == rhs.data_; }
  bool operator!=(const String& rhs) const { return data_ != rhs.data_; }
  bool operator==(const char* rhs) const { return rhs && data_ == rhs; }
  bool operator!=(const char* rhs) const { return !(*this == rhs); }

private:
  std::string data_;
};

inline String operator+(const char* lhs, const String& rhs) {
  return String(((lhs ? std::string(lhs) : std::string()) + rhs.c_str()).c_str());
}

class Stream {
public:
  virtual ~Stream() = default;
  virtual int available() = 0;
  virtual size_t readBytes(char* buffer, size_t length) = 0;
  virtual size_t write(uint8_t b) = 0;
  virtual void print(const char* s) = 0;
  virtual void print(const String& s) { print(s.c_str()); }
  virtual void print(const __FlashStringHelper* s) { print(reinterpret_cast<const char*>(s)); }
  virtual void println() = 0;
  virtual void println(const char* s) {
    print(s);
    println();
  }
  virtual void println(const String& s) {
    print(s);
    println();
  }
  virtual void println(const __FlashStringHelper* s) {
    print(s);
    println();
  }
};

#endif // GAVEL_TERMINAL_TEST_STREAM_H
