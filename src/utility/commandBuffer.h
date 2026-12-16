#ifndef GAVEL_TERMINAL_COMMAND_BUFFER_H
#define GAVEL_TERMINAL_COMMAND_BUFFER_H

#include "../terminal_features.h"

namespace TerminalUtility {
class CommandBuffer {
public:
  CommandBuffer();
  void clearBuffer();
  void setCommand(const char* command);
  char* getCommand();
  unsigned long getCommandLength();
  bool addCharacter(char character);
  bool deleteCharacter();
  bool backIndex();
  bool forwardIndex();
  unsigned long getIndex() { return cmdBufferIndex; };

private:
  char cmdBuffer[GAVEL_TERMINAL_MAX_INPUT_LINE];
  unsigned long cmdBufferIndex = 0;
};
} // namespace TerminalUtility

#endif // GAVEL_TERMINAL_COMMAND_BUFFER_H