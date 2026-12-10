#include "commandBuffer.h"

#include <string.h>

namespace TerminalUtility {
CommandBuffer::CommandBuffer() {
  clearBuffer();
}

void CommandBuffer::clearBuffer() {
  memset(cmdBuffer, 0, GAVEL_TERMINAL_MAX_INPUT_LINE);
  cmdBufferIndex = 0;
}

void CommandBuffer::setCommand(const char* command) {
  clearBuffer();
  if (command == nullptr) return;
  strncpy(cmdBuffer, command, GAVEL_TERMINAL_MAX_INPUT_LINE - 1);
  cmdBufferIndex = strnlen(cmdBuffer, GAVEL_TERMINAL_MAX_INPUT_LINE);
}

char* CommandBuffer::getCommand() {
  return cmdBuffer;
}

unsigned long CommandBuffer::getCommandLength() {
  return strnlen(cmdBuffer, MAX_INPUT_LINE);
}

bool CommandBuffer::addCharacter(char character) {
  unsigned long len = getCommandLength();
  if (len >= MAX_INPUT_LINE - 1) { return false; }
  if (cmdBufferIndex > len) { cmdBufferIndex = len; }
  memmove(&cmdBuffer[cmdBufferIndex + 1], &cmdBuffer[cmdBufferIndex], len - cmdBufferIndex + 1);
  cmdBuffer[cmdBufferIndex] = character;
  cmdBuffer[MAX_INPUT_LINE - 1] = 0;
  cmdBufferIndex++;
  return true;
}

bool CommandBuffer::deleteCharacter() {
  if (cmdBufferIndex == 0) { return false; }
  unsigned long len = getCommandLength();
  if (cmdBufferIndex > len) { cmdBufferIndex = len; }
  memmove(&cmdBuffer[cmdBufferIndex - 1], &cmdBuffer[cmdBufferIndex], len - cmdBufferIndex + 1);
  cmdBuffer[MAX_INPUT_LINE - 1] = 0;
  cmdBufferIndex--;
  return true;
}

bool CommandBuffer::backIndex() {
  if (cmdBufferIndex > 0) {
    cmdBufferIndex--;
    return true;
  }
  return false;
}

bool CommandBuffer::forwardIndex() {
  if (cmdBufferIndex < getCommandLength()) {
    cmdBufferIndex++;
    return true;
  }
  return false;
}
} // namespace TerminalUtility