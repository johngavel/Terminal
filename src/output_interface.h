/*
  output_interface.h - Abstract interface for Terminal I/O and command context
  For Terminals.
  Copyright (c) 2025 John J. Gavel.  All right reserved.
*/
#ifndef GAVEL_TERMINAL_OUTPUT_INTERFACE_H
#define GAVEL_TERMINAL_OUTPUT_INTERFACE_H

#include "terminal_features.h"
#include "utility/queue.h"

#include <Arduino.h>

namespace TerminalLibrary {

class TerminalCommand;

#ifdef TERMINAL_LOGGING
typedef enum { TRACE, INFO, WARNING, ERROR, HELP, PASSED, FAILED, PROMPT } PRINT_TYPES;
#endif

typedef enum { Normal = 0, Black = 30, Red, Green, Yellow, Blue, Magenta, Cyan, White } COLOR;

class OutputInterface {
public:
  virtual ~OutputInterface() = default;
  virtual TerminalCommand* getTerminalCommand() = 0;

  virtual void println() = 0;
  virtual void print(COLOR color, const String& line) = 0;
  virtual void print(COLOR color, const char* line) = 0;
  virtual void print(COLOR color, const __FlashStringHelper* line) = 0;
#ifdef TERMINAL_LOGGING
  virtual void print(PRINT_TYPES type, const String& line) = 0;
  virtual void print(PRINT_TYPES type, const char* line) = 0;
  virtual void print(PRINT_TYPES type, const __FlashStringHelper* line) = 0;
  virtual void print(PRINT_TYPES type, const String& line, const String& line2) = 0;
  virtual void print(PRINT_TYPES type, const char* line, const char* line2) = 0;
  inline void print(PRINT_TYPES type, const char* line, const String& line2) { print(type, line, line2.c_str()); }
  inline void print(PRINT_TYPES type, const String& line, const char* line2) { print(type, line.c_str(), line2); }
  virtual void println(PRINT_TYPES type, const String& line) = 0;
  virtual void println(PRINT_TYPES type, const char* line) = 0;
  virtual void println(PRINT_TYPES type, const __FlashStringHelper* line) = 0;
  virtual void println(PRINT_TYPES type, const String& line, const String& line2) = 0;
  virtual void println(PRINT_TYPES type, const char* line, const char* line2) = 0;
  inline void println(PRINT_TYPES type, const char* line, const String& line2) { println(type, line, line2.c_str()); }
  inline void println(PRINT_TYPES type, const String& line, const char* line2) { println(type, line.c_str(), line2); }
  virtual void print(const String& line) = 0;
  virtual void print(const char* line) = 0;
  virtual void print(const __FlashStringHelper* line) = 0;
  virtual void println(const String& line) = 0;
  virtual void println(const char* line) = 0;
  virtual void println(const __FlashStringHelper* line) = 0;
#else
  virtual void print(const String& line) = 0;
  virtual void print(const char* line) = 0;
  virtual void print(const __FlashStringHelper* line) = 0;
  virtual void println(const String& line) = 0;
  virtual void println(const char* line) = 0;
  virtual void println(const __FlashStringHelper* line) = 0;
#endif
#ifdef TERMINAL_HEX_STRING
  virtual void hexdump(unsigned char* buffer, unsigned long length) = 0;
#endif
#ifdef TERMINAL_BANNER
  virtual void banner() = 0;
#endif
  virtual void prompt() = 0;
  virtual char* readParameter() = 0;
  virtual int parseArguments(char* argv[], int maxArgs) = 0;
  virtual void invalidParameter() = 0;
  virtual void setEcho(bool __echo) = 0;
  virtual bool getEcho() = 0;
#ifdef TERMINAL_COLORS
  virtual void setColor(bool __usecolor) = 0;
  virtual bool getColor() = 0;
#endif
  virtual void setPrompt(bool __useprompt) = 0;
  void setPrompt(const char*) = delete; // Use setPromptString() to change prompt text
  virtual bool getPrompt() = 0;
  virtual String getPromptString() = 0;
  virtual void setPromptString(const String& __prompt) = 0;
  virtual void setPromptString(const char* __prompt) = 0;
  virtual String getTerminalName() = 0;
  virtual void setTerminalName(const String& __terminalName) = 0;
  virtual void setTerminalName(const char* __terminalName) = 0;
#ifdef TERMINAL_BANNER
  virtual void (*getBannerFunction())(OutputInterface*) = 0;
  virtual void setBannerFunction(void (*function)(OutputInterface*)) = 0;
  virtual void setBannerFunction(void (*function)(OutputInterface&)) = 0;
#endif
  virtual void clearScreen() = 0;
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  virtual void clearHistory() = 0;
  virtual TerminalUtility::Queue* getLastBuffer() = 0;
#endif
  virtual void setTokenizer(const String& token) = 0;
  virtual void setTokenizer(const char* token) = 0;
  virtual char* getTokenizer() = 0;

  virtual void setStream(Stream* __stream) = 0;
  virtual void setStream(Stream* __inputStream, Stream* __outputStream) = 0;
  virtual Stream* getInput() = 0;
  virtual Stream* getOutput() = 0;

  virtual void setContext(unsigned int i, void* ptr) = 0;
  virtual void* getContext(unsigned int i) = 0;
};

}; // namespace TerminalLibrary
#endif // GAVEL_TERMINAL_OUTPUT_INTERFACE_H