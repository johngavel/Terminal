/*
  terminal.cpp - Terminal - Processing, Parsing, Executing, and Output Control
  For Terminals.
  Copyright (c) 2025 John J. Gavel.  All right reserved.
*/

#include "stdtermcmd.h"
#include "termcmd.h"
#include "terminalclass.h"
#include "utility/characterCodes.h"

#include <Arduino.h>
namespace TerminalLibrary {
#ifdef TERMINAL_BANNER
void Terminal::banner() {
  if (bannerFunctionPtr != nullptr) {
    bannerFunctionPtr(this);
  } else if (bannerFunctionRef != nullptr) {
    bannerFunctionRef(*this);
  } else {
    println();
#ifdef TERMINAL_LOGGING
    println(PROMPT, "Arduino Program");
#else
    println("Arduino Program");
#endif
  }
}
#endif

void Terminal::prompt() {
  if (useprompt)
#ifdef TERMINAL_LOGGING
    print(PROMPT, cachedPrompt);
#else
    print(cachedPrompt);
#endif
}

void Terminal::__print(const String& line) {
  if (outputStream == nullptr) return;
  outputStream->print(line);
}

void Terminal::__print(const char* line) {
  if (outputStream == nullptr || line == nullptr) return;
  outputStream->print(line);
}

void Terminal::__print(const __FlashStringHelper* line) {
  if (outputStream == nullptr || line == nullptr) return;
  outputStream->print(line);
}

void Terminal::__print(char character) {
  if (outputStream == nullptr) return;
  outputStream->write(static_cast<uint8_t>(character));
}

void Terminal::__println(const String& line) {
  if (outputStream == nullptr) return;
  outputStream->println(line);
}

void Terminal::__println(const char* line) {
  if (outputStream == nullptr) return;
  if (line == nullptr) {
    outputStream->println();
  } else {
    outputStream->println(line);
  }
}

void Terminal::__println(const __FlashStringHelper* line) {
  if (outputStream == nullptr) return;
  if (line == nullptr) {
    outputStream->println();
  } else {
    outputStream->println(line);
  }
}

void Terminal::__println(char character) {
  if (outputStream == nullptr) return;
  outputStream->write(static_cast<uint8_t>(character));
  outputStream->println();
}

#ifdef TERMINAL_COLORS
void Terminal::printColor(COLOR color) {
  if (usecolor) {
    char colorString[16];
    snprintf(colorString, sizeof(colorString), "\033[%dm", color);
    __print(colorString);
  }
}

void Terminal::print(COLOR color, const String& line) {
  print(color, line.c_str());
}

void Terminal::print(COLOR color, const char* line) {
  printColor(color);
  __print(line);
  printColor(Normal);
}

void Terminal::print(COLOR color, const __FlashStringHelper* line) {
  printColor(color);
  __print(line);
  printColor(Normal);
}
#endif

#ifdef TERMINAL_LOGGING
void Terminal::printHeader(PRINT_TYPES type) {
  printColor(Normal);
  switch (type) {
  case TRACE:
    __print("[");
    print(Cyan, "  DEBUG ");
    __print("] ");
    printColor(Cyan);
    break;
  case PROMPT: printColor(Green); break;
  case ERROR:
    __print("[");
    print(Red, "  ERROR ");
    __print("] ");
    printColor(Red);
    break;
  case PASSED:
    __print("[");
    print(Green, "   OK   ");
    __print("] ");
    break;
  case FAILED:
    __print("[");
    print(Red, " FAILED ");
    __print("] ");
    break;
  case WARNING:
    __print("[");
    print(Magenta, "  WARN  ");
    __print("] ");
    break;
  case HELP: printColor(Yellow); break;
  case INFO:
  default: break;
  }
}

static void selectLogColor(COLOR& out, PRINT_TYPES type) {
  switch (type) {
  case TRACE: out = Cyan; break;
  case PROMPT: out = Green; break;
  case ERROR: out = Red; break;
  case PASSED: out = Green; break;
  case FAILED: out = Red; break;
  case WARNING: out = Magenta; break;
  case HELP: out = Yellow; break;
  case INFO:
  default: out = Normal; break;
  }
}

void Terminal::print(PRINT_TYPES type, const String& line) {
  print(type, line.c_str());
}

void Terminal::print(PRINT_TYPES type, const char* line) {
  COLOR color = Normal;
  selectLogColor(color, type);
  printColor(Normal);
  if (color != Normal) printColor(color);
  __print(line);
  printColor(Normal);
}

void Terminal::print(PRINT_TYPES type, const __FlashStringHelper* line) {
  COLOR color = Normal;
  selectLogColor(color, type);
  printColor(Normal);
  if (color != Normal) printColor(color);
  __print(line);
  printColor(Normal);
}

void Terminal::print(PRINT_TYPES type, const String& line, const String& line2) {
  print(type, line.c_str(), line2.c_str());
}

void Terminal::print(PRINT_TYPES type, const char* line, const char* line2) {
  printColor(Normal);
  switch (type) {
  case HELP:
    print(INFO, line);
    print(HELP, line2);
    break;
  default:
    print(type, line);
    print(INFO, line2);
    break;
  }
}
#endif

void Terminal::println() {
  if (outputStream == nullptr) return;
  outputStream->println();
}

#ifdef TERMINAL_LOGGING
void Terminal::println(PRINT_TYPES type, const String& line) {
  println(type, line.c_str());
}

void Terminal::println(PRINT_TYPES type, const char* line) {
  printHeader(type);
  print(type, line);
  println();
}

void Terminal::println(PRINT_TYPES type, const __FlashStringHelper* line) {
  printHeader(type);
  print(type, line);
  println();
}

void Terminal::println(PRINT_TYPES type, const String& line, const String& line2) {
  println(type, line.c_str(), line2.c_str());
}

void Terminal::println(PRINT_TYPES type, const char* line, const char* line2) {
  printHeader(type);
  print(type, line, line2);
  println();
}
#endif

#ifdef TERMINAL_HEX_STRING
void Terminal::hexdump(unsigned char* buffer, unsigned long length) {
  if (buffer == nullptr || length == 0) return;

  char line[80];
  for (unsigned long offset = 0; offset < length; offset += 16) {
    int pos = snprintf(line, sizeof(line), "%08lX: ", offset);
    if (pos < 0) break;
    unsigned long rowEnd = offset + 16;
    if (rowEnd > length) rowEnd = length;
    for (unsigned long i = offset; i < rowEnd && pos + 3 < (int) sizeof(line); ++i) {
      int n = snprintf(&line[pos], sizeof(line) - (size_t) pos, "%02X ", buffer[i]);
      if (n < 0) break;
      pos += n;
    }
#ifdef TERMINAL_LOGGING
    println(TRACE, line);
#else
    println(line);
#endif
  }
}
#endif

void Terminal::loop() {
  if (inputStream == nullptr) return;

  for (unsigned int count = 0; count < GAVEL_TERMINAL_LOOP_BUDGET && inputStream->available() > 0; ++count) {
    ReadLineReturn ret = readline();

    if (ret == ERROR_NO_CMD_FOUND) {
      println();
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
      const char* cmd = lastCmdRecorded ? lastCmd() : nullptr;
#else
      const char* cmd = nullptr;
#endif
#ifdef TERMINAL_LOGGING
      char line[80];
      memset(line, 0, sizeof(line));
      strncpy(line, "Unrecognized command: ", sizeof(line) - 1);
      if (cmd != nullptr) { strncat(line, cmd, sizeof(line) - strlen(line) - 1); }
      println(ERROR, line);
      println(INFO, "Enter \'?\' or \'help\' for a list of commands.");
#else
      print("Unrecognized command: ");
      if (cmd != nullptr) {
        println(cmd);
      } else {
        println();
      }
      println("Enter \'?\' or \'help\' for a list of commands.");
#endif
      prompt();
    }

    if (ret == HELP_FUNCTION_CALLED) { break; }
  }
}

void Terminal::setTokenizer(const String& token) {
  setTokenizer(token.c_str());
}

void Terminal::setTokenizer(const char* token) {
  memset(tokenizer, 0, GAVEL_TERMINAL_MAX_INPUT_LINE);
  if (token != nullptr) { strncpy(tokenizer, token, GAVEL_TERMINAL_MAX_INPUT_LINE - 1); }
}

char* Terminal::parseNextToken(char*& cursor, const char* delimiters) {
  if (cursor == nullptr || delimiters == nullptr) return nullptr;

  while (*cursor != '\0' && strchr(delimiters, *cursor) != nullptr) { ++cursor; }
  if (*cursor == '\0') { return nullptr; }

  char* tokenStart = cursor;
  char* dst = cursor;
  const char* src = cursor;
  char quote = '\0';

  while (*src != '\0') {
    char c = *src;
    if (quote != '\0') {
      if (c == '\\' && (src[1] == quote || src[1] == '\\')) {
        ++src;
        *dst++ = *src++;
      } else if (c == quote) {
        quote = '\0';
        ++src;
      } else {
        *dst++ = *src++;
      }
    } else {
      if (c == '\'' || c == '"') {
        quote = c;
        ++src;
      } else if (c == '\\' && src[1] != '\0') {
        ++src;
        *dst++ = *src++;
      } else if (strchr(delimiters, c) != nullptr) {
        break;
      } else {
        *dst++ = *src++;
      }
    }
  }

  bool atEnd = (*src == '\0');
  *dst = '\0';
  cursor = atEnd ? const_cast<char*>(src) : const_cast<char*>(src + 1);
  return tokenStart;
}

char* Terminal::readParameter() {
  return parseNextToken(parameterParseSave, tokenizer);
}

int Terminal::parseArguments(char* argv[], int maxArgs) {
  if (argv == nullptr || maxArgs <= 0) return 0;
  int argc = 0;
  while (argc < maxArgs) {
    char* arg = readParameter();
    if (arg == nullptr) break;
    argv[argc++] = arg;
  }
  return argc;
}

void Terminal::invalidParameter() {
  println();
#ifdef TERMINAL_LOGGING
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  if (terminalCommandPtr && lastCmdIndex >= 0)
    println(ERROR, "Unrecognized parameter: ", terminalCommandPtr->getParameter(lastCmdIndex));
  else if (!terminalCommandPtr)
    println(ERROR, "No Command Processor.");
  else
    println(ERROR, "Unrecognized parameter.");
  if (lastCmdRecorded) {
    const char* cmd = lastCmd();
    if (cmd != nullptr) println(WARNING, "Command: ", cmd);
  }
#else
  println(ERROR, "Unrecognized parameter.");
#endif
  println(INFO, "Enter \'?\' or \'help\' for a list of commands.");
#else
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  if (terminalCommandPtr && lastCmdIndex >= 0) {
    print("Unrecognized parameter: ");
    println(terminalCommandPtr->getParameter(lastCmdIndex));
  } else if (!terminalCommandPtr) {
    println("No Command Processor.");
  } else {
    println("Unrecognized parameter.");
  }
  if (lastCmdRecorded) {
    const char* cmd = lastCmd();
    if (cmd != nullptr) {
      print("Command: ");
      println(cmd);
    }
  }
#else
  println("Unrecognized parameter");
#endif
  println("Enter \'?\' or \'help\' for a list of commands.");
#endif
}

void Terminal::configure(OutputInterface* terminal) {
  if (terminal == nullptr) return;
  setEcho(terminal->getEcho());
  setPrompt(terminal->getPrompt());
  setPromptString(terminal->getPromptString());
  setTokenizer(terminal->getTokenizer());
#ifdef TERMINAL_COLORS
  setColor(terminal->getColor());
#endif
#ifdef TERMINAL_BANNER
  setBannerFunction(terminal->getBannerFunction());
#endif
}

void Terminal::setup() {
  cmdBuffer.clearBuffer();
  memset(parameterParsing, 0, GAVEL_TERMINAL_MAX_INPUT_LINE);
  parameterParseSave = nullptr;
}

ReadLineReturn Terminal::callFunction() {
  ReadLineReturn functionCalled = NO_PROCESSING;
  if (cmdBuffer.getCommandLength() > 0) {
    memset(parameterParsing, 0, GAVEL_TERMINAL_MAX_INPUT_LINE);
    memcpy(parameterParsing, cmdBuffer.getCommand(), GAVEL_TERMINAL_MAX_INPUT_LINE);
    parameterParseSave = parameterParsing;

    char* cmdName = parseNextToken(parameterParseSave, tokenizer);
    if (cmdName == nullptr || *cmdName == '\0') {
      cmdBuffer.clearBuffer();
      prompt();
      return EMPTY_STRING;
    }

    functionCalled = ERROR_NO_CMD_FOUND;
    int cmdIndex = terminalCommandPtr ? terminalCommandPtr->findCmd(cmdName) : -1;

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
    bool shouldRecord = (cmdIndex == -1) ? true : terminalCommandPtr->shouldRecordHistory(cmdIndex);
    lastCmdIndex = cmdIndex;
    lastCmdRecorded = shouldRecord;
    if (shouldRecord) {
      if (lastBuffer.full()) { lastBuffer.pop(); }
      lastBuffer.push(cmdBuffer.getCommand());
      historyIndex = lastBuffer.size();
    }
#endif

    cmdBuffer.clearBuffer();
    if (terminalCommandPtr && cmdIndex != -1) {
      functionCalled = HELP_FUNCTION_CALLED;
      terminalCommandPtr->callFunction(cmdIndex, this);
    }
  } else {
    functionCalled = EMPTY_STRING;
    prompt();
  }
  return functionCalled;
}

bool Terminal::readCharAvailable(unsigned int numberOfChars, unsigned int timeout) {
  bool available = false;
  unsigned int availableChar = inputStream->available();
  if (timeout > 0) {
    uint32_t start = millis();
    while ((!available) && ((millis() - start) < timeout)) {
      availableChar = inputStream->available();
      available = availableChar >= numberOfChars;
    }
  } else {
    available = availableChar >= numberOfChars;
  }
  return available;
}

ReadLineReturn Terminal::readline() {
  if (inputStream == nullptr) return NO_PROCESSING;

  char readChar[5];
  if (!readCharAvailable(1)) return NO_PROCESSING;

  inputStream->readBytes(&readChar[0], 1);
  char c = readChar[0];

  if (c == HT_CHAR) {
#ifdef TERMINAL_TAB
    if (echo) tab();
#endif
  } else if (isPrintable(c)) {
    bool wasAtEnd = (cmdBuffer.getIndex() == cmdBuffer.getCommandLength());
    if (cmdBuffer.addCharacter(c)) {
      if (echo) {
        if (wasAtEnd) {
          __print(c);
        } else {
          printCommandLine();
        }
      }
    } else if (echo) {
      __print('\a');
    }
  } else if (c == CR_CHAR || (c == NL_CHAR && cmdBuffer.getCommandLength() > 0)) {
    if (echo) println();
    return callFunction();
  } else if (c == DEL_CHAR || c == BS_CHAR) {
    bool wasAtEnd = (cmdBuffer.getIndex() == cmdBuffer.getCommandLength());
    if (cmdBuffer.deleteCharacter() && echo) {
      if (wasAtEnd) {
        __print("\b \b");
      } else {
        printCommandLine();
      }
    }
  } else if (c == ESC_CHAR && echo) {
    // Wait for the next two bytes of a CSI (ESC [ X) or SS3 (ESC O X) escape sequence.
    // Do not mutate cmdBuffer if the sequence is incomplete.
    if (!readCharAvailable(2, 12)) { return NO_PROCESSING; }
    inputStream->readBytes(&readChar[1], 2);

    bool isArrowPrefix = (readChar[1] == '[' || readChar[1] == 'O');
    (void) isArrowPrefix;
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
    if (isArrowPrefix && readChar[2] == VT100_UP_ARROW[2]) {
      upArrow();
    } else if (isArrowPrefix && readChar[2] == VT100_DOWN_ARROW[2]) {
      downArrow();
#else
    if (0) {
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_EDITING
    } else if (isArrowPrefix && readChar[2] == VT100_RIGHT_ARROW[2]) {
      rightArrow();
    } else if (isArrowPrefix && readChar[2] == VT100_LEFT_ARROW[2]) {
      leftArrow();
#else
    } else if (0) {
#endif
    } else {
      // Unknown escape sequence: leave command buffer intact.
    }
  }

  return NO_PROCESSING;
}

void Terminal::setContext(unsigned int i, void* ptr) {
  if (i >= GAVEL_TERMINAL_MAX_CONTEXT) return;
  contextArray[i] = ptr;
};
void* Terminal::getContext(unsigned int i) {
  if (i >= GAVEL_TERMINAL_MAX_CONTEXT) return nullptr;
  return contextArray[i];
};

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
const char* Terminal::lastCmd() {
  if (lastBuffer.empty()) return nullptr;
  return static_cast<const char*>(lastBuffer.get(lastBuffer.size() - 1));
}
#endif

void Terminal::clearScreen() {
#ifdef TERMINAL_COLORS
  if (usecolor) {
    __print(VT100_CLEAR_SCREEN);
    __print(VT100_SET_CURSOR_HOME);
  } else {
#else
  if (0) {
#endif
#ifdef TERMINAL_LOGGING
    println(ERROR, "Command not implemented for this terminal.");
#else
    println("Command not implemented for this terminal.");
#endif
  }
}

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
void Terminal::clearHistory() {
  lastBuffer.clear();
  historyIndex = 0;
  lastCmdIndex = -1;
  lastCmdRecorded = false;
}
#endif

} // namespace TerminalLibrary