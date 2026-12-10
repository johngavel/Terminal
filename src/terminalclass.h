/*
  terminalclass.h - Terminal - Processing, Parsing, Executing, and Output Control
  For Terminals.
  Copyright (c) 2025 John J. Gavel.  All right reserved.
*/
#ifndef GAVEL_TERMINAL_CLASS_H
#define GAVEL_TERMINAL_CLASS_H

#include "features.h"
#include "output_interface.h"
#include "termcmd.h"
#include "utility/commandBuffer.h"
#include "utility/queue.h"

#include <Stream.h>

namespace TerminalLibrary {

typedef enum { NO_PROCESSING, HELP_FUNCTION_CALLED, EMPTY_STRING, ERROR_NO_CMD_FOUND } ReadLineReturn;

class Terminal : public OutputInterface {
public:
  Terminal(Stream* __stream, TerminalCommand* __termCmd = TERM_CMD)
      : inputStream(__stream), outputStream(__stream), terminalCommandPtr(__termCmd) {
    initialize();
  };
  Terminal(Stream* __inputStream, Stream* __outputStream, TerminalCommand* __termCmd = TERM_CMD)
      : inputStream(__inputStream), outputStream(__outputStream), terminalCommandPtr(__termCmd) {
    initialize();
  };
  ~Terminal() override = default;
  Terminal(const Terminal&) = delete;
  Terminal& operator=(const Terminal&) = delete;

  void initialize() {
    memset(parameterParsing, 0, GAVEL_TERMINAL_MAX_INPUT_LINE);
    memset(tokenizer, 0, GAVEL_TERMINAL_MAX_INPUT_LINE);
    setTokenizer(" ");
    cachedPrompt = promptString + " ";
  };
  void configure(OutputInterface* terminal);
  void setTerminalCommand(TerminalCommand* __terminalCommandPtr) { terminalCommandPtr = __terminalCommandPtr; };
  TerminalCommand* getTerminalCommand() override { return terminalCommandPtr; };
  inline operator TerminalCommand*() { return terminalCommandPtr; }
  inline TerminalCommand* operator->() { return terminalCommandPtr; }
  template <typename... Args> inline int addCmd(const Args&... args) {
    return terminalCommandPtr ? terminalCommandPtr->addCmd(args...) : CMD_ERR_INVALID;
  }
  void setStream(Stream* __stream) override {
    inputStream = __stream;
    outputStream = __stream;
  };
  void setStream(Stream* __inputStream, Stream* __outputStream) override {
    inputStream = __inputStream;
    outputStream = __outputStream;
  };
  Stream* getInput() override { return inputStream; };
  Stream* getOutput() override { return outputStream; };
  void setup();
  void loop();
  void println() override;
#ifdef TERMINAL_COLORS
  void print(COLOR color, const String& line) override;
  void print(COLOR color, const char* line) override;
  void print(COLOR color, const __FlashStringHelper* line) override;
#else
  inline void print(COLOR color, const String& line) override {
    (void) color;
    __print(line);
  };
  inline void print(COLOR color, const char* line) override {
    (void) color;
    __print(line);
  };
  inline void print(COLOR color, const __FlashStringHelper* line) override {
    (void) color;
    __print(line);
  };
#endif
#ifdef TERMINAL_LOGGING
  void printHeader(PRINT_TYPES type);
  void print(PRINT_TYPES type, const String& line) override;
  void print(PRINT_TYPES type, const char* line) override;
  void print(PRINT_TYPES type, const __FlashStringHelper* line) override;
  void print(PRINT_TYPES type, const String& line, const String& line2) override;
  void print(PRINT_TYPES type, const char* line, const char* line2) override;
  inline void print(PRINT_TYPES type, const char* line, const String& line2) { print(type, line, line2.c_str()); };
  inline void print(PRINT_TYPES type, const String& line, const char* line2) { print(type, line.c_str(), line2); };
  void println(PRINT_TYPES type, const String& line) override;
  void println(PRINT_TYPES type, const char* line) override;
  void println(PRINT_TYPES type, const __FlashStringHelper* line) override;
  void println(PRINT_TYPES type, const String& line, const String& line2) override;
  void println(PRINT_TYPES type, const char* line, const char* line2) override;
  inline void println(PRINT_TYPES type, const char* line, const String& line2) { println(type, line, line2.c_str()); };
  inline void println(PRINT_TYPES type, const String& line, const char* line2) { println(type, line.c_str(), line2); };
  inline void print(const String& line) override { print(INFO, line); };
  inline void print(const char* line) override { print(INFO, line); };
  inline void print(const __FlashStringHelper* line) override { print(INFO, line); };
  inline void println(const String& line) override { println(INFO, line); };
  inline void println(const char* line) override { println(INFO, line); };
  inline void println(const __FlashStringHelper* line) override { println(INFO, line); };
#else
  inline void print(const String& line) override { __print(line); };
  inline void print(const char* line) override { __print(line); };
  inline void print(const __FlashStringHelper* line) override { __print(line); };
  inline void println(const String& line) override { __println(line); };
  inline void println(const char* line) override { __println(line); };
  inline void println(const __FlashStringHelper* line) override { __println(line); };
#endif
#ifdef TERMINAL_HEX_STRING
  void hexdump(unsigned char* buffer, unsigned long length) override;
#endif
  void prompt() override;
  void setTokenizer(const String& token) override;
  void setTokenizer(const char* token) override;
  char* getTokenizer() override { return tokenizer; };
  char* readParameter() override;
  int parseArguments(char* argv[], int maxArgs) override;
  void invalidParameter() override;
  void setEcho(bool __echo) override { echo = __echo; };
  bool getEcho() override { return echo; };
#ifdef TERMINAL_COLORS
  void setColor(bool __usecolor) override { usecolor = __usecolor; };
  bool getColor() override { return usecolor; };
#endif
  void setPrompt(bool __useprompt) override { useprompt = __useprompt; };
  void setPrompt(const char*) = delete;
  bool getPrompt() override { return useprompt; };
  void setPromptString(const String& __prompt) override {
    promptString = __prompt;
    cachedPrompt = promptString + " ";
  };
  void setPromptString(const char* __prompt) override {
    promptString = (__prompt != nullptr) ? __prompt : "";
    cachedPrompt = promptString + " ";
  };
  String getPromptString() override { return promptString; };
  void setTerminalName(const String& __terminalName) override { terminalName = __terminalName; };
  void setTerminalName(const char* __terminalName) override {
    terminalName = (__terminalName != nullptr) ? __terminalName : "";
  };
  String getTerminalName() override { return terminalName; };
#ifdef TERMINAL_BANNER
  void banner() override;
  void (*getBannerFunction())(OutputInterface*) override { return bannerFunctionPtr; };
  void setBannerFunction(void (*function)(OutputInterface*)) override {
    bannerFunctionPtr = function;
    bannerFunctionRef = nullptr;
  };
  void setBannerFunction(void (*function)(OutputInterface&)) override {
    bannerFunctionRef = function;
    bannerFunctionPtr = nullptr;
  };
#endif
  void clearScreen() override;
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  void clearHistory() override;
  TerminalUtility::Queue* getLastBuffer() override { return &lastBuffer; };
#endif

  void setContext(unsigned int i, void* ptr) override;
  void* getContext(unsigned int i) override;

private:
  Stream* inputStream = nullptr;
  Stream* outputStream = nullptr;
  bool echo = true;
#ifdef TERMINAL_COLORS
  bool usecolor = false;
#endif
  bool useprompt = true;
  String promptString = "PROGRAM:\\> ";
  String cachedPrompt = "PROGRAM:\\>  ";
  String terminalName = "";
#ifdef TERMINAL_BANNER
  void (*bannerFunctionPtr)(OutputInterface*) = nullptr;
  void (*bannerFunctionRef)(OutputInterface&) = nullptr;
#endif

#ifdef TERMINAL_COLORS
  void printColor(COLOR color);
#else
  inline void printColor(COLOR color) { (void) color; };
#endif
  void __print(const String& line);
  void __print(const char* line);
  void __print(const __FlashStringHelper* line);
  void __print(char character);
  void __println(const String& line);
  void __println(const char* line);
  void __println(const __FlashStringHelper* line);
  void __println(char character);

  bool readCharAvailable(unsigned int numberOfChars, unsigned int timeout);
  bool readCharAvailable(unsigned int numberOfChars) { return readCharAvailable(numberOfChars, 0); };
  ReadLineReturn readline();
  ReadLineReturn callFunction();
  static char* parseNextToken(char*& cursor, const char* delimiters);
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  const char* lastCmd();
  int lastCmdIndex = -1;
  bool lastCmdRecorded = false;
  unsigned long historyIndex = 0;
#endif

  TerminalUtility::CommandBuffer cmdBuffer;
  char parameterParsing[GAVEL_TERMINAL_MAX_INPUT_LINE];
  char* parameterParseSave = nullptr;
  char tokenizer[GAVEL_TERMINAL_MAX_INPUT_LINE];

  void clearCommandLine();
  void printCommandLine();
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  void upArrow();
  void downArrow();
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_EDITING
  void rightArrow();
  void leftArrow();
#endif
#ifdef TERMINAL_TAB
  void tab();
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  TerminalUtility::Queue lastBuffer{GAVEL_TERMINAL_HISTORY_BUFFER, GAVEL_TERMINAL_MAX_INPUT_LINE};
#endif
  TerminalCommand* terminalCommandPtr = nullptr;

  void* contextArray[GAVEL_TERMINAL_MAX_CONTEXT] = {nullptr};
};
} // namespace TerminalLibrary
#endif // GAVEL_TERMINAL_CLASS_H
