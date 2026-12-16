#include "Terminal.h"

#include <cassert>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace TerminalLibrary;
using namespace TerminalUtility;

class MockStream : public Stream {
public:
  std::string in;
  size_t inPos = 0;
  std::string out;

  void feed(const std::string& s) { in += s; }
  void clearOut() { out.clear(); }

  int available() override { return static_cast<int>(in.size() - inPos); }

  size_t readBytes(char* buffer, size_t length) override {
    size_t avail = in.size() - inPos;
    size_t n = (length < avail) ? length : avail;
    if (n > 0) {
      std::memcpy(buffer, in.data() + inPos, n);
      inPos += n;
    }
    return n;
  }

  size_t write(uint8_t b) override {
    out.push_back(static_cast<char>(b));
    return 1;
  }

  void print(const char* s) override {
    if (s) out += s;
  }

  void println() override { out += "\r\n"; }
};

static std::vector<std::string> g_parsedArgs;
static int g_cmdCalls = 0;
static int g_secretCalls = 0;

static void cmdEchoArgs(OutputInterface& term) {
  g_cmdCalls++;
  g_parsedArgs.clear();
  char* argv[8];
  int argc = term.parseArguments(argv, 8);
  for (int i = 0; i < argc; ++i) { g_parsedArgs.emplace_back(argv[i]); }
  term.prompt();
}

static void cmdSecret(OutputInterface* term) {
  g_secretCalls++;
  char* tok = term->readParameter();
  if (tok != nullptr) { term->println(F("SECRET_OK")); }
  term->prompt();
}

static void testCommandBuffer() {
  CommandBuffer cb;
  assert(cb.getCommandLength() == 0);

  // Fill to max (MAX_INPUT_LINE - 1 = 79)
  for (int i = 0; i < MAX_INPUT_LINE - 1; ++i) { assert(cb.addCharacter('a')); }
  assert(cb.getCommandLength() == MAX_INPUT_LINE - 1);
  // Reject 80th character
  assert(!cb.addCharacter('b'));
  assert(cb.getCommandLength() == MAX_INPUT_LINE - 1);

  // Mid-line insert when full must also be rejected (no truncation)
  assert(cb.backIndex());
  assert(!cb.addCharacter('c'));
  assert(cb.getCommandLength() == MAX_INPUT_LINE - 1);

  // Delete one, then mid-line insert succeeds
  assert(cb.deleteCharacter());
  assert(cb.getCommandLength() == MAX_INPUT_LINE - 2);
  assert(cb.addCharacter('z'));
  assert(cb.getCommandLength() == MAX_INPUT_LINE - 1);
  assert(cb.getCommand()[MAX_INPUT_LINE - 3] == 'z');
  assert(cb.getCommand()[MAX_INPUT_LINE - 2] == 'a');
}

static void testQueue() {
  Queue q(3, sizeof(int));
  assert(q.empty());
  int v = 10;
  assert(q.push(&v));
  v = 20;
  assert(q.push(&v));
  v = 30;
  assert(q.push(&v));
  assert(q.full());
  v = 40;
  assert(!q.push(&v));

  int out = 0;
  assert(q.pop(&out) && out == 10);
  v = 40;
  assert(q.push(&v));
  assert(*static_cast<int*>(q.get(0)) == 20);
  assert(*static_cast<int*>(q.get(2)) == 40);
  assert(q.get(3) == nullptr);
  q.clear();
  assert(q.empty());

  // Zero-capacity queue must not crash or underflow
  Queue zeroQ(0, sizeof(int));
  assert(!zeroQ.push(&v));
  assert(zeroQ.get(0) == nullptr);
}

static void testTerminalCommand() {
  TerminalCommand tc;
  assert(tc.addCmd("", "", "bad", cmdEchoArgs) == CMD_ERR_INVALID);
  assert(tc.addCmd("echo", "[args]", "Echo args", cmdEchoArgs) == 0);
  assert(tc.addCmd("echo", "[args]", "Dup", cmdEchoArgs) == CMD_ERR_DUPLICATE);
  assert(tc.addCmd("secret", "<pw>", "Secret", cmdSecret, false) == 1);

  // Bounds checks
  assert(tc.getCmd(-1) == "");
  assert(tc.getCmd(999) == "");
  assert(tc.getParameter(-5) == "");
  assert(tc.getDescription(999) == "");
  tc.callFunction(-1, nullptr);
  tc.callFunction(999, nullptr);

  assert(tc.shouldRecordHistory(0) == true);
  assert(tc.shouldRecordHistory(1) == false);
  assert(tc.updateCmd("echo", "[new]", "Updated", cmdEchoArgs) == 0);
  assert(tc.getParameter(0) == "[new]");
  assert(tc.removeCmd("secret"));
  assert(!tc.removeCmd("secret"));

  // Fill remaining slots to test CMD_ERR_FULL
  char name[16];
  for (int i = tc.getCmdCount(); i < GAVEL_TERMINAL_MAX_CMD; ++i) {
    std::snprintf(name, sizeof(name), "cmd%d", i);
    assert(tc.addCmd(name, "", "Auto", cmdEchoArgs) >= 0);
  }
  assert(tc.addCmd("overflow", "", "Overflow", cmdEchoArgs) == CMD_ERR_FULL);
}

static void testTerminalIOAndParsing() {
  MockStream stream;
  TerminalCommand cmds;
  cmds.addCmd("echo", "[args]", "Echo", cmdEchoArgs);
  cmds.addCmd("secret", "<tok>", "Secret", cmdSecret, false);
  addStandardTerminalCommands(&cmds);

  Terminal term(&stream, &cmds);
  term.setup();
  term.setPromptString("app>");
  term.setEcho(true);

  // Unknown command on empty history must not crash
  stream.feed("unknown\r");
  term.loop();
  assert(stream.out.find("Unrecognized command: unknown") != std::string::npos);
  stream.clearOut();

  // Whitespace-only input should just re-prompt, not print "Unrecognized command"
  stream.feed("   \r");
  term.loop();
  assert(stream.out.find("Unrecognized command") == std::string::npos);
  assert(stream.out.find("app> ") != std::string::npos);
  stream.clearOut();

  // Fast-path echo & backspace at end
  stream.feed("ab\b");
  term.loop();
  assert(stream.out == "ab\b \b");
  stream.clearOut();

  // Left arrow (SS3) + mid-line insert uses single CSI backup and does not break
  stream.feed("\x1BODx\r");
  term.loop();
  assert(stream.out.find("\x1B[1D") != std::string::npos);
  stream.clearOut();

  // Lone ESC timeout must NOT delete previous character
  stream.feed("ec\x1B");
  term.loop();
  stream.feed("ho ok\r");
  term.loop();
  assert(g_cmdCalls == 1);
  assert(g_parsedArgs.size() == 1 && g_parsedArgs[0] == "ok");
  stream.clearOut();

  // Quoted, escaped, and empty arguments
  stream.feed("echo \"hello world\" 'single quoted' foo\\ bar \"\"\r");
  term.loop();
  assert(g_cmdCalls == 2);
  assert(g_parsedArgs.size() == 4);
  assert(g_parsedArgs[0] == "hello world");
  assert(g_parsedArgs[1] == "single quoted");
  assert(g_parsedArgs[2] == "foo bar");
  assert(g_parsedArgs[3] == "");
  stream.clearOut();

  // History privacy: secret command is NOT stored in history
  size_t histBefore = term.getLastBuffer()->size();
  stream.feed("secret hunter2\r");
  term.loop();
  assert(g_secretCalls == 1);
  assert(stream.out.find("SECRET_OK") != std::string::npos);
  assert(term.getLastBuffer()->size() == histBefore);
  stream.clearOut();

  // Full 79-char line triggers BEL ('\a') feedback
  std::string longLine(82, 'k');
  stream.feed(longLine);
  term.loop();
  assert(stream.out.find('\a') != std::string::npos);
  stream.feed("\r");
  term.loop();
  stream.clearOut();

  // Standard commands without downcasting
  stream.feed("help\r");
  term.loop();
  assert(stream.out.find("Echo") != std::string::npos);
  stream.clearOut();

  stream.feed("diag\r");
  term.loop();
  assert(stream.out.find("Terminal Diagnostics") != std::string::npos);
  stream.clearOut();

  // Reentrant hexdump
  unsigned char data1[4] = {0xDE, 0xAD, 0xBE, 0xEF};
  unsigned char data2[2] = {0xCA, 0xFE};
  term.hexdump(data1, sizeof(data1));
  term.hexdump(data2, sizeof(data2));
  assert(stream.out.find("DE AD BE EF") != std::string::npos);
  assert(stream.out.find("CA FE") != std::string::npos);
}

static void testDebugMulticaster() {
  MockStream s1;
  Terminal t1(&s1);
  t1.setup();
  DBG_REGISTER(&t1);
  DBG_PRINT(F("flash-msg"));
  DBG_PRINTF("num=%d", 42);
  assert(s1.out.find("flash-msg") != std::string::npos);
  assert(s1.out.find("num=42") != std::string::npos);
  DBG_DEREGISTER(&t1);
}

int main() {
  testCommandBuffer();
  testQueue();
  testTerminalCommand();
  testTerminalIOAndParsing();
  testDebugMulticaster();
  std::printf("All Terminal unit tests passed.\n");
  return 0;
}
