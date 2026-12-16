/*
  termcmd.h - Terminal Commands - Provides a Command Table Class that holds
  commands to be executed by a terminal.
  Copyright (c) 2025 John J. Gavel.  All right reserved.
*/

#ifndef GAVEL_TERMINAL_COMMAND_H
#define GAVEL_TERMINAL_COMMAND_H

#include "output_interface.h"
#include "terminal_features.h"

#include <Arduino.h>
#include <stdint.h>
#ifndef ARDUINO_ARCH_AVR
#include <functional>
#endif

namespace TerminalLibrary {

enum AddCmdStatus { CMD_ERR_INVALID = -1, CMD_ERR_DUPLICATE = -2, CMD_ERR_FULL = -3 };

class CmdItem {
public:
  enum class CallbackType : uint8_t { NONE, PTR, REF, STD_FUNC };

  String command;
  String description;
  String parameter;
  CallbackType callbackType = CallbackType::NONE;
  void (*functionPtr)(OutputInterface*) = nullptr;
  void (*functionRef)(OutputInterface&) = nullptr;
#ifndef ARDUINO_ARCH_AVR
  std::function<void(OutputInterface*)> handler;
#endif
  bool recordHistory = true;
};

class TerminalCommand {
public:
  TerminalCommand();
  int addCmd(const String& command, const String& parameterDesc, const String& description,
             void function(OutputInterface*), bool recordHistory = true);
  int addCmd(const String& command, const String& parameterDesc, const String& description,
             void (*function)(OutputInterface&), bool recordHistory = true);
#ifndef ARDUINO_ARCH_AVR
  int addCmd(const String& command, const String& parameterDesc, const String& description,
             std::function<void(OutputInterface*)> handler, bool recordHistory = true);
  int addCmd(const String& command, const String& parameterDesc, const String& description,
             std::function<void(OutputInterface&)> handler, bool recordHistory = true);
#endif
  bool removeCmd(const char* command);
  bool removeCmd(const String& command);
  int updateCmd(const String& command, const String& parameterDesc, const String& description,
                void function(OutputInterface*), bool recordHistory = true);
  int updateCmd(const String& command, const String& parameterDesc, const String& description,
                void (*function)(OutputInterface&), bool recordHistory = true);
  bool setRecordHistory(const char* command, bool record);
  bool shouldRecordHistory(int index) const;

  int getCmdCount() const { return countCmd; };
  int findCmd(const String& command) const;
  int findCmd(const char* command) const;
  String getCmd(int index) const;
  String getParameter(int index) const;
  String getDescription(int index) const;
  void callFunction(int index, OutputInterface* terminal);

private:
  CmdItem list[GAVEL_TERMINAL_MAX_CMD];
  int countCmd;
};

TerminalCommand* defaultTerminalCommand();
} // namespace TerminalLibrary

extern TerminalLibrary::TerminalCommand* terminalCommand_Ptr;

#ifndef TERM_CMD
#define TERM_CMD (::TerminalLibrary::defaultTerminalCommand())
#endif

#endif // GAVEL_TERMINAL_COMMAND_H
