#include "termcmd.h"
#include "terminalclass.h"
#include "utility/characterCodes.h"

#include <stdio.h>

namespace TerminalLibrary {
void Terminal::clearCommandLine() {
  __print("\x1B[2K\r");
  prompt();
}

void Terminal::printCommandLine() {
  clearCommandLine();
  __print(cmdBuffer.getCommand());
  int backupCursor = cmdBuffer.getCommandLength() - cmdBuffer.getIndex();
  if (backupCursor > 0) {
    char esc[16];
    snprintf(esc, sizeof(esc), "\x1B[%dD", backupCursor);
    __print(esc);
  }
}

#ifdef TERMINAL_TAB
void Terminal::tab() {
  if (!echo || terminalCommandPtr == nullptr) return;
  unsigned long prefixLen = cmdBuffer.getCommandLength();
  if (prefixLen == 0) return;

  const char* prefix = cmdBuffer.getCommand();
  int cmdCount = 0;
  int cmdIndex = -1;
  int totalCmds = terminalCommandPtr->getCmdCount();

  for (int i = 0; i < totalCmds; i++) {
    String cmd = terminalCommandPtr->getCmd(i);
    if (cmd.length() >= prefixLen && strncmp(cmd.c_str(), prefix, prefixLen) == 0) {
      cmdCount++;
      cmdIndex = i;
    }
  }

  if (cmdCount == 1) {
    String cmd = terminalCommandPtr->getCmd(cmdIndex);
    __print(cmd.c_str() + prefixLen);
    cmdBuffer.clearBuffer();
    cmdBuffer.setCommand(cmd.c_str());
    __print(' ');
    cmdBuffer.addCharacter(' ');
  } else if (cmdCount > 1) {
    int printed = 0;
    for (int i = 0; i < totalCmds; i++) {
      String cmd = terminalCommandPtr->getCmd(i);
      if (cmd.length() >= prefixLen && strncmp(cmd.c_str(), prefix, prefixLen) == 0) {
        if (printed % 3 == 0) println();
        __print(cmd);
        int pad = 16 - (int) cmd.length();
        for (int s = 0; s < pad; ++s) __print(' ');
        printed++;
      }
    }
    println();
    prompt();
    __print(cmdBuffer.getCommand());
  }
}
#endif

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_HISTORY
void Terminal::upArrow() {
  char tempBuffer[GAVEL_TERMINAL_MAX_INPUT_LINE];
  memset(tempBuffer, 0, sizeof(tempBuffer));
  if (lastBuffer.size() > 0) {
    clearCommandLine();
    cmdBuffer.clearBuffer();
    if (historyIndex > 0) historyIndex--;
    lastBuffer.get(historyIndex, tempBuffer);
    cmdBuffer.setCommand(tempBuffer);
    __print(cmdBuffer.getCommand());
  }
}

void Terminal::downArrow() {
  char tempBuffer[GAVEL_TERMINAL_MAX_INPUT_LINE];
  memset(tempBuffer, 0, sizeof(tempBuffer));
  if (lastBuffer.size() > 0) {
    clearCommandLine();
    cmdBuffer.clearBuffer();
    if (historyIndex < (lastBuffer.size() - 1)) historyIndex++;
    lastBuffer.get(historyIndex, tempBuffer);
    cmdBuffer.setCommand(tempBuffer);
    __print(cmdBuffer.getCommand());
  }
}
#endif

#ifdef TERMINAL_STANDARD_COMMANDS_TERMINAL_EDITING
void Terminal::rightArrow() {
  if (echo) {
    if (cmdBuffer.forwardIndex()) __print(VT100_RIGHT_CURSOR);
  }
}

void Terminal::leftArrow() {
  if (echo) {
    if (cmdBuffer.backIndex()) __print(VT100_LEFT_CURSOR);
  }
}
#endif
} // namespace TerminalLibrary