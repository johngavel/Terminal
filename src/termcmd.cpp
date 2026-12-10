/*
  termcmd.cpp - Terminal Commands - Provides a Command Table Class that holds
  commands to be executed by a terminal.
  Copyright (c) 2025 John J. Gavel.  All right reserved.
*/

#include "termcmd.h"

static TerminalLibrary::TerminalCommand terminalCommand;
TerminalLibrary::TerminalCommand* terminalCommand_Ptr = &terminalCommand;

namespace TerminalLibrary {

TerminalCommand* defaultTerminalCommand() {
  return terminalCommand_Ptr;
}

TerminalCommand::TerminalCommand() {
  countCmd = 0;
  for (int i = 0; i < GAVEL_TERMINAL_MAX_CMD; i++) {
    list[i].command = "";
    list[i].parameter = "";
    list[i].description = "";
    list[i].callbackType = CmdItem::CallbackType::NONE;
    list[i].functionPtr = nullptr;
    list[i].functionRef = nullptr;
#ifndef ARDUINO_ARCH_AVR
    list[i].handler = nullptr;
#endif
    list[i].recordHistory = true;
  }
}

int TerminalCommand::addCmd(const String& command, const String& parameterDesc, const String& description,
                            void function(OutputInterface*), bool recordHistory) {
  if (command.length() == 0 || function == nullptr) return CMD_ERR_INVALID;
  if (findCmd(command) != -1) return CMD_ERR_DUPLICATE;
  if (countCmd >= GAVEL_TERMINAL_MAX_CMD) return CMD_ERR_FULL;

  list[countCmd].command = command;
  list[countCmd].parameter = parameterDesc;
  list[countCmd].description = description;
  list[countCmd].callbackType = CmdItem::CallbackType::PTR;
  list[countCmd].functionPtr = function;
  list[countCmd].functionRef = nullptr;
#ifndef ARDUINO_ARCH_AVR
  list[countCmd].handler = nullptr;
#endif
  list[countCmd].recordHistory = recordHistory;
  return countCmd++;
}

int TerminalCommand::addCmd(const String& command, const String& parameterDesc, const String& description,
                            void (*function)(OutputInterface&), bool recordHistory) {
  if (command.length() == 0 || function == nullptr) return CMD_ERR_INVALID;
  if (findCmd(command) != -1) return CMD_ERR_DUPLICATE;
  if (countCmd >= GAVEL_TERMINAL_MAX_CMD) return CMD_ERR_FULL;

  list[countCmd].command = command;
  list[countCmd].parameter = parameterDesc;
  list[countCmd].description = description;
  list[countCmd].callbackType = CmdItem::CallbackType::REF;
  list[countCmd].functionPtr = nullptr;
  list[countCmd].functionRef = function;
#ifndef ARDUINO_ARCH_AVR
  list[countCmd].handler = nullptr;
#endif
  list[countCmd].recordHistory = recordHistory;
  return countCmd++;
}

#ifndef ARDUINO_ARCH_AVR
int TerminalCommand::addCmd(const String& command, const String& parameterDesc, const String& description,
                            std::function<void(OutputInterface*)> handler, bool recordHistory) {
  if (command.length() == 0 || !handler) return CMD_ERR_INVALID;
  if (findCmd(command) != -1) return CMD_ERR_DUPLICATE;
  if (countCmd >= GAVEL_TERMINAL_MAX_CMD) return CMD_ERR_FULL;

  list[countCmd].command = command;
  list[countCmd].parameter = parameterDesc;
  list[countCmd].description = description;
  list[countCmd].callbackType = CmdItem::CallbackType::STD_FUNC;
  list[countCmd].functionPtr = nullptr;
  list[countCmd].functionRef = nullptr;
  list[countCmd].handler = handler;
  list[countCmd].recordHistory = recordHistory;
  return countCmd++;
}

int TerminalCommand::addCmd(const String& command, const String& parameterDesc, const String& description,
                            std::function<void(OutputInterface&)> handler, bool recordHistory) {
  if (!handler) return CMD_ERR_INVALID;
  return addCmd(command, parameterDesc, description,
                std::function<void(OutputInterface*)>([handler](OutputInterface* t) {
                  if (t && handler) handler(*t);
                }),
                recordHistory);
}
#endif

bool TerminalCommand::removeCmd(const char* command) {
  int idx = findCmd(command);
  if (idx < 0) return false;
  for (int i = idx; i < countCmd - 1; ++i) { list[i] = list[i + 1]; }
  --countCmd;
  list[countCmd].command = "";
  list[countCmd].parameter = "";
  list[countCmd].description = "";
  list[countCmd].callbackType = CmdItem::CallbackType::NONE;
  list[countCmd].functionPtr = nullptr;
  list[countCmd].functionRef = nullptr;
#ifndef ARDUINO_ARCH_AVR
  list[countCmd].handler = nullptr;
#endif
  list[countCmd].recordHistory = true;
  return true;
}

bool TerminalCommand::removeCmd(const String& command) {
  return removeCmd(command.c_str());
}

int TerminalCommand::updateCmd(const String& command, const String& parameterDesc, const String& description,
                               void function(OutputInterface*), bool recordHistory) {
  if (command.length() == 0 || function == nullptr) return CMD_ERR_INVALID;
  int idx = findCmd(command);
  if (idx < 0) return addCmd(command, parameterDesc, description, function, recordHistory);
  list[idx].parameter = parameterDesc;
  list[idx].description = description;
  list[idx].callbackType = CmdItem::CallbackType::PTR;
  list[idx].functionPtr = function;
  list[idx].functionRef = nullptr;
#ifndef ARDUINO_ARCH_AVR
  list[idx].handler = nullptr;
#endif
  list[idx].recordHistory = recordHistory;
  return idx;
}

int TerminalCommand::updateCmd(const String& command, const String& parameterDesc, const String& description,
                               void (*function)(OutputInterface&), bool recordHistory) {
  if (command.length() == 0 || function == nullptr) return CMD_ERR_INVALID;
  int idx = findCmd(command);
  if (idx < 0) return addCmd(command, parameterDesc, description, function, recordHistory);
  list[idx].parameter = parameterDesc;
  list[idx].description = description;
  list[idx].callbackType = CmdItem::CallbackType::REF;
  list[idx].functionPtr = nullptr;
  list[idx].functionRef = function;
#ifndef ARDUINO_ARCH_AVR
  list[idx].handler = nullptr;
#endif
  list[idx].recordHistory = recordHistory;
  return idx;
}

bool TerminalCommand::setRecordHistory(const char* command, bool record) {
  int idx = findCmd(command);
  if (idx < 0) return false;
  list[idx].recordHistory = record;
  return true;
}

bool TerminalCommand::shouldRecordHistory(int index) const {
  if (index < 0 || index >= countCmd) return true;
  return list[index].recordHistory;
}

int TerminalCommand::findCmd(const String& command) const {
  return findCmd(command.c_str());
}

int TerminalCommand::findCmd(const char* command) const {
  if (command == nullptr) return -1;
  for (int i = 0; i < countCmd; i++) {
    if (list[i].command.equals(command)) return i;
  }
  return -1;
}

String TerminalCommand::getCmd(int index) const {
  if (index < 0 || index >= countCmd) return "";
  return list[index].command;
}

String TerminalCommand::getParameter(int index) const {
  if (index < 0 || index >= countCmd) return "";
  return list[index].parameter;
}

String TerminalCommand::getDescription(int index) const {
  if (index < 0 || index >= countCmd) return "";
  return list[index].description;
}

void TerminalCommand::callFunction(int index, OutputInterface* terminal) {
  if (index < 0 || index >= countCmd || terminal == nullptr) return;
  switch (list[index].callbackType) {
  case CmdItem::CallbackType::PTR:
    if (list[index].functionPtr) list[index].functionPtr(terminal);
    break;
  case CmdItem::CallbackType::REF:
    if (list[index].functionRef) list[index].functionRef(*terminal);
    break;
  case CmdItem::CallbackType::STD_FUNC:
#ifndef ARDUINO_ARCH_AVR
    if (list[index].handler) list[index].handler(terminal);
#endif
    break;
  case CmdItem::CallbackType::NONE:
  default: break;
  }
}
} // namespace TerminalLibrary