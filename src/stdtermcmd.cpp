/*
  stdtermcmd.cpp - Standard Terminal Commands - Provides some standard commands to add to the terminal.
  Copyright (c) 2025 John J. Gavel.  All right reserved.
*/

#include "stdtermcmd.h"

#include "output_interface.h"
#include "termcmd.h"

#include <stdio.h>
#include <string.h>

namespace TerminalLibrary {
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HELP
void help(OutputInterface* terminal);
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
void history(OutputInterface* terminal);
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_CLEAR
void clearScreen(OutputInterface* terminal);
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_RESET
void resetTerminal(OutputInterface* terminal);
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_STTY
void sttyCommand(OutputInterface* terminal);
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_DIAGNOSTICS
void diagCommand(OutputInterface* terminal);
#endif
#ifdef TERMINAL_BANNER
void bannerCommand(OutputInterface* terminal);
#endif

void addStandardTerminalCommands(TerminalCommand* __termCmd) {
  if (__termCmd == nullptr) return;
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HELP
  __termCmd->addCmd("?", "", "Print Help", help);
  __termCmd->addCmd("help", "", "Print Help", help);
#endif
#ifdef TERMINAL_BANNER
  __termCmd->addCmd("banner", "", "Print Banner", bannerCommand);
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_CLEAR
  __termCmd->addCmd("clear", "", "Clear the terminal screen", clearScreen);
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_RESET
  __termCmd->addCmd("reset", "", "Reset the Terminal", resetTerminal);
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_STTY
#ifdef TERMINAL_COLORS
  __termCmd->addCmd("stty", "echo|-echo|color|-color|prompt|-prompt",
                    "Enables/Disables Terminal Echo, Color, or Prompt", sttyCommand);
#else
  __termCmd->addCmd("stty", "echo|-echo|prompt|-prompt", "Enables/Disables Terminal Echo or Prompt", sttyCommand);
#endif
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  __termCmd->addCmd("history", "", "Command History", history);
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_DIAGNOSTICS
  __termCmd->addCmd("diag", "", "Memory Diagnostics of the Terminal Library", diagCommand);
#endif
}

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HELP
namespace {
constexpr size_t kMaxCmdLen = 48;
constexpr size_t kMaxParamLen = 64;
constexpr size_t kMaxDescLen = 96;
constexpr size_t kMaxLhsLen = kMaxCmdLen + 1 + kMaxParamLen; // "cmd param"
} // namespace

void help(OutputInterface* terminal) {
  if (terminal == nullptr) return;
#ifdef TERMINAL_BANNER
  terminal->banner();
#endif

  TerminalCommand* term_cmd = terminal->getTerminalCommand();
  if (term_cmd == nullptr) return;

  const int count = term_cmd->getCmdCount();
  size_t maxWidth = 0;

  // First pass: compute display width (clamped)
  for (int i = 0; i < count; ++i) {
    const String cmd = term_cmd->getCmd(i);
    const String param = term_cmd->getParameter(i);
    const bool hasParam = param.length() > 0;

    size_t width = cmd.length() + (hasParam ? (1 + param.length()) : 0);
    if (width > kMaxLhsLen) width = kMaxLhsLen;
    if (width > maxWidth) maxWidth = width;
  }

  // Second pass: build and print
  for (int i = 0; i < count; ++i) {
    const String cmd = term_cmd->getCmd(i);
    const String param = term_cmd->getParameter(i);
    const String desc = term_cmd->getDescription(i);

    char lhs[kMaxLhsLen + 1];
    size_t pos = 0;

    for (size_t j = 0; j < cmd.length() && pos < kMaxLhsLen; ++j) lhs[pos++] = cmd[j];

    if (param.length() && pos < kMaxLhsLen) {
      lhs[pos++] = ' ';
      for (size_t j = 0; j < param.length() && pos < kMaxLhsLen; ++j) lhs[pos++] = param[j];
    }

    while (pos < maxWidth && pos < kMaxLhsLen) lhs[pos++] = ' ';
    lhs[pos] = '\0';

#ifdef TERMINAL_LOGGING
    char rhs[3 + kMaxDescLen + 1];
    rhs[0] = ' ';
    rhs[1] = '-';
    rhs[2] = ' ';
    size_t rpos = 3;
    for (size_t j = 0; j < desc.length() && j < kMaxDescLen; ++j) rhs[rpos++] = desc[j];
    rhs[rpos] = '\0';

    terminal->println(HELP, lhs, rhs);
#else
    terminal->print(lhs);
    terminal->print(" - ");
    terminal->println(desc);
#endif
  }

  terminal->println();
  terminal->prompt();
}
#endif

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
void history(OutputInterface* terminal) {
  if (terminal == nullptr) return;
  TerminalUtility::Queue* buf = terminal->getLastBuffer();
  if (buf == nullptr) {
    terminal->prompt();
    return;
  }
  char numBuf[16];
#ifdef TERMINAL_LOGGING
  terminal->println(INFO, "Command History");
  for (unsigned long i = 0; i < buf->size(); i++) {
    snprintf(numBuf, sizeof(numBuf), "%lu. ", i + 1);
    const char* entry = static_cast<const char*>(buf->get(i));
    terminal->println(HELP, numBuf, entry ? entry : "");
  }
  terminal->println(PASSED, "Command History");
#else
  terminal->println("Command History");
  for (unsigned long i = 0; i < buf->size(); i++) {
    snprintf(numBuf, sizeof(numBuf), "%lu. ", i + 1);
    const char* entry = static_cast<const char*>(buf->get(i));
    terminal->print(numBuf);
    terminal->println(entry ? entry : "");
  }
  terminal->println("Command History");
#endif
  terminal->prompt();
}
#endif

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_CLEAR
void clearScreen(OutputInterface* terminal) {
  if (terminal == nullptr) return;
  terminal->clearScreen();
  terminal->prompt();
}
#endif

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_RESET
void resetTerminal(OutputInterface* terminal) {
  if (terminal == nullptr) return;
  terminal->clearScreen();
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  terminal->clearHistory();
#endif
#ifdef TERMINAL_BANNER
  terminal->banner();
#endif
  terminal->prompt();
}
#endif

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_STTY
void sttyCommand(OutputInterface* terminal) {
  if (terminal == nullptr) return;
  bool passed = false;
  char* value = terminal->readParameter();
  if (value != nullptr) {
    if (strcmp(value, "echo") == 0) {
      terminal->setEcho(true);
      passed = true;
    } else if (strcmp(value, "-echo") == 0) {
      terminal->setEcho(false);
      passed = true;
#ifdef TERMINAL_COLORS
    } else if (strcmp(value, "color") == 0) {
      terminal->setColor(true);
      passed = true;
    } else if (strcmp(value, "-color") == 0) {
      terminal->setColor(false);
      passed = true;
#endif
    } else if (strcmp(value, "prompt") == 0) {
      terminal->setPrompt(true);
      passed = true;
    } else if (strcmp(value, "-prompt") == 0) {
      terminal->setPrompt(false);
      passed = true;
    }
  }
  if (!passed) terminal->invalidParameter();
  terminal->prompt();
}
#endif

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_DIAGNOSTICS
void diagCommand(OutputInterface* terminal) {
  if (terminal == nullptr) return;
  TerminalCommand* term_cmd = terminal->getTerminalCommand();
  if (term_cmd == nullptr) return;

  char numBuf[32];
  terminal->println();
#ifdef TERMINAL_LOGGING
  terminal->println(PROMPT, "Terminal Diagnostics");
  terminal->print(INFO, "Standard Commands: ");

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HELP
  terminal->print(HELP, "help, ");
#endif
#ifdef TERMINAL_BANNER
  terminal->print(HELP, "banner, ");
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  terminal->print(HELP, "history, ");
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_CLEAR
  terminal->print(HELP, "clear, ");
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_RESET
  terminal->print(HELP, "reset, ");
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_STTY
  terminal->print(HELP, "stty, ");
#endif
  terminal->println(HELP, "diag.");

  snprintf(numBuf, sizeof(numBuf), "%d", (int) GAVEL_TERMINAL_MAX_INPUT_LINE);
  terminal->println(HELP, "Maximum Input String: ", numBuf);
  snprintf(numBuf, sizeof(numBuf), "%d", term_cmd->getCmdCount());
  terminal->println(HELP, "Current Number of Commands: ", numBuf);
  snprintf(numBuf, sizeof(numBuf), "%d", (int) GAVEL_TERMINAL_MAX_CMD);
  terminal->println(HELP, "Maximum Commands Allowed: ", numBuf);
  snprintf(numBuf, sizeof(numBuf), "%lu bytes", (unsigned long) sizeof(*term_cmd));
  terminal->println(HELP, "RAM Usage Commands: ", numBuf);
  terminal->println();
  terminal->println(PASSED, "Terminal Diagnostics");
#else
  terminal->println("Terminal Diagnostics");
  terminal->print("Standard Commands: ");

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HELP
  terminal->print("help, ");
#endif
#ifdef TERMINAL_BANNER
  terminal->print("banner, ");
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
  terminal->print("history, ");
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_CLEAR
  terminal->print("clear, ");
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_RESET
  terminal->print("reset, ");
#endif
#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_STTY
  terminal->print("stty, ");
#endif
  terminal->println("diag.");

  snprintf(numBuf, sizeof(numBuf), "%d", (int) GAVEL_TERMINAL_MAX_INPUT_LINE);
  terminal->print("Maximum Input String: ");
  terminal->println(numBuf);
  snprintf(numBuf, sizeof(numBuf), "%d", term_cmd->getCmdCount());
  terminal->print("Current Number of Commands: ");
  terminal->println(numBuf);
  snprintf(numBuf, sizeof(numBuf), "%d", (int) GAVEL_TERMINAL_MAX_CMD);
  terminal->print("Maximum Commands Allowed: ");
  terminal->println(numBuf);
  snprintf(numBuf, sizeof(numBuf), "%lu bytes", (unsigned long) sizeof(*term_cmd));
  terminal->print("RAM Usage Commands: ");
  terminal->println(numBuf);
  terminal->println();
  terminal->println("Terminal Diagnostics");
#endif
  terminal->prompt();
}
#endif

#ifdef TERMINAL_BANNER
void bannerCommand(OutputInterface* terminal) {
  if (terminal == nullptr) return;
  terminal->banner();
  terminal->prompt();
}
#endif
} // namespace TerminalLibrary