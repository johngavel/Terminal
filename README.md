[![Arduino-lint](https://github.com/johngavel/Terminal/actions/workflows/lint.yml/badge.svg)](https://github.com/johngavel/Terminal/actions/workflows/lint.yml)
[![Compile Examples](https://github.com/johngavel/Terminal/actions/workflows/build.yml/badge.svg)](https://github.com/johngavel/Terminal/actions/workflows/build.yml)
[![CPP Check](https://github.com/johngavel/Terminal/actions/workflows/cpp-check.yml/badge.svg)](https://github.com/johngavel/Terminal/actions/workflows/cpp-check.yml)
[![Check License status](https://github.com/johngavel/Terminal/actions/workflows/check-license.yml/badge.svg)](https://github.com/johngavel/Terminal/actions/workflows/check-license.yml)

[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](https://github.com/johngavel/Terminal/blob/master/LICENSE)
[![GitHub issues](https://img.shields.io/github/issues/johngavel/Terminal.svg)](https://github.com/johngavel/Terminal/issues)
[![Spell Check](https://github.com/johngavel/Terminal/actions/workflows/spell-check.yml/badge.svg)](https://github.com/johngavel/Terminal/actions/workflows/spell-check.yml)

[![GitHub release](https://img.shields.io/github/release/johngavel/Terminal.svg?maxAge=3600)](https://github.com/johngavel/Terminal/releases)
# Terminal v. 1.0.15
Terminal for Serial Ports, Telnet, and other Streams. Processing, Parsing, Executing, and Output Control for Terminals. Provides the ability to easily add commands to Terminals, Execute commands, and Parse and Tokenize the Input. 

The Terminal handles left/right arrows for editing, up/down arrows for history, and tab for auto-complete.

The default tokenizer for commands is a space (' '). This is configurable via the setTokenizer method.

Some simple commands that I have implemented, include rebooting the device, setting the device to Upload Mode (For the Raspberry Pi Pico, type in the command and you don't have to push any buttons or reset the device), simple status commands of the code in progress. You can read parameters for the command line for turning on and off gpio lines.

Please see the Telnet Example for how to setup a Telnet "like" session using this Terminal.

If you have any ideas, suggestions, or problems; please let me know in the Discussions page!

Written by John J. Gavel
## Release
* 1.0.15 - Reliability, Responsiveness, API, and CI Upgrades
  * Input & Responsiveness
    * Bounded input drain in `Terminal::loop()` (`GAVEL_TERMINAL_LOOP_BUDGET`) and removed `delay(10)` from examples and `client.flush()` from `TelnetTerminal`.
    * Added fast-path character echo and end-of-line `"\b \b"` backspace handling in `readline()`, BEL (`'\a'`) feedback on a full 79-character input line, and single-sequence `\x1B[2K\r` / `\x1B[<n>D` line redraws.
    * Added SS3 (`ESC O`) arrow sequence support alongside CSI (`ESC [`), and fixed incomplete `ESC` sequences so they no longer delete the previous character.
  * Memory, Lifetime & String Optimization
    * Added `const String&`, `const char*`, and `F()`/`__FlashStringHelper*` overloads on `OutputInterface`, `Terminal`, and `Debug`, cached the formatted prompt, reduced temporary `String` allocations in `tab()`, and switched single-character output to `write()`.
    * Removed `static` non-reentrant state from `hexdump()` and replaced `new`-allocated `lastBuffer` with value ownership, virtual destructor on `OutputInterface`, and deleted copy operations on `Terminal`.
    * Eliminated `void*` function-pointer casts in `TerminalCommand` and `bannerFunction`, removed `static_cast<Terminal*>` downcasts in `stdtermcmd.cpp`, and guarded `lastCmd()` against empty history.
    * Fixed one-byte overflow in `CommandBuffer::addCharacter()`, `Queue` zero-capacity edge cases, `help()` separator formatting, and missing `nullptr` guards in `stdtermcmd.cpp`.
  * Parsing, Commands & Privacy
    * Added structured in-place parameter parsing (`readParameter()` and `parseArguments()`) supporting quotes, backslash escapes, empty quoted strings `""`, and whitespace-only line rejection.
    * Added bounds checks, distinct `AddCmdStatus` error codes (`CMD_ERR_INVALID`, `CMD_ERR_DUPLICATE`, `CMD_ERR_FULL`), `removeCmd()`, `updateCmd()`, and `recordHistory` / `setRecordHistory()` to exclude sensitive commands from history.
    * Updated `Debug::LockGuard` to use `critical_section_t` on RP2040/RP2350 and `SREG` save/restore on AVR.
    * Prefixed public macros/guards (`GAVEL_TERMINAL_*`), added `OutputInterface::getTerminalCommand()` and `const char*` setter overloads (`setPromptString()`, `setTokenizer()`, `setTerminalName()`), replaced `TERM_CMD` with `defaultTerminalCommand()` (keeping compatibility alias), and added `setPrompt(const char*) = delete`.
  * Feature Guards, Examples, Tests & CI
    * Renamed `src/features.h` to `src/terminal_features.h`, fixed `stty` color guards, `bannerCommand()` feature guards, and `getLastBuffer()` history guards, and added `-DTERMINAL_NO_*` switches.
    * Updated examples (`setPromptString()` and feature guards), updated `README.md` and `license.txt` (2026), added host unit tests in `test/terminal_test.cpp`, and expanded `.github/workflows/build.yml` with a feature matrix and ASan/UBSan test job.
* 1.0.14 - Updated Version Numbers
  * latchdevel - pull requests
    * Merge pull request #22 from latchdevel - Resolve PicoOTA static assertion build failure
    * Merge pull request #21 from latchdevel - Refactor Global Singleton TERM_CMD with backward compatibility
* 1.0.13 - Updated Version Numbers
  * Added Terminal Debug - This allows the user to setup multiple terminals for debugging output, along with helper functions.
  * latchdevel - pull requests
    * Merge pull request #19 from latchdevel/fix/disabled-logging-build
    * Merge pull request #18 from latchdevel/fix/disabled-banner-build
    * Fix build errors when banner features are disabled
    * Support type-less print when logging is enabled
    * Fix build errors when logging features are disabled
* 1.0.12 - Updated Version Numbers
  * Replaced Terminal Commands from a Singleton to a global. Allowing the user to create different Terminal Commands for each different Terminal or use the same one.
  * BREAKING - Changed the format of the Terminal Command Function. Instead of being passed the called terminal, they are now passed an "OutputInterface*". This change allowed the separation of the Terminal and the Terminal Commands. OutputInterface contains all of the methods that Terminal had so no other code change is necessary. (Maybe?!?).
    * void hello(Terminal* terminal); --> void hello(OutputInterface* terminal);
  * Added ASCII Table utility, that allows the terminal to print nice multi-color tables.
  * Removed terminal configuration command
  * Standardized get/set methods
  * Added Terminal Name String
* 1.0.11 - Updated Version Numbers
  * Fixing and updating Arduino UNO Example
  * Updated stty command, to control Echo, Color, and Prompt. Changed Feature Name.
* 1.0.10 - Updated Version Numbers
  * Added custom Tokenizer
  * Changed the reading of escape codes to be non-blocking
  * Added CI tools to GitHub
  * Fixed issue with Arduino Terminal Example not compiling
  * Added Terminal Memory Diagnostics Helper in features.h
* 1.0.9 - Updated Version Numbers
  * Added features.h - Allows the user to customize the Terminal library by adding and removing Terminal Features. Such as Color, History, Logging, and each of the standard terminal commands. Just comment out the unwanted feature.
  * Updated Terminal Utilities by adding a destructor, and removing the copy constructor
  * Add namespaces TerminalUtility and TerminalLibrary. Uses TerminalLibrary in Terminal.h.
* 1.0.8 - Updated Version Numbers
  * Added Left/Right Arrow Support
  * Added echo enable/disable command
  * Updated Escape Codes for erasing lines on the terminal
* 1.0.7 - Updated Version Numbers
  * Lint Fixes
  * Add Auto-complete for TAB functionality
  * Reformatted Up/Down Arrow Key 
* 1.0.5 - Updated Version Numbers
  * Added Clear and Reset Terminal Commands
* 1.0.4 - Updated Version Numbers
  * Added Example Code
* 1.0.3 - Updated Version Numbers
  * Added dynamic echo setting
  * Added Example Code
* 1.0.2 - Updated Version Numbers
  * Formatting and Lint Fixes
* 1.0.1 - Updated Version Numbers
  * Setting up a new Terminal, based on an old Terminal
  * Fixing Backspace and Delete 
* 1.0.0 - Initial Revision
## Future Work
- [X] Tokenizer is fixed – only splits on spaces; no quotes/escaped args.
- [X] Global singleton (TERM_CMD) – simplifies API but reduces modularity. This will require code changes when fixed.
- [ ] Minimal error handling – bad input mostly ignored.
- [X] No namespaces – commands live in a flat registry; collisions possible.
- [X] Memory footprint – holds command history; not tuned for very low-RAM MCUs. Add the ability to turn off Terminal Features via #defines

## Simple Example
I have set this example up on a Raspberry Pi Pico and set the USB to connect to the PC as a Serial Device. 
```
/*
  USBSerialExample.ino - Pico Serial Terminal Example
  Copyright (c) 2025 John J. Gavel.  All right reserved.
*/
#include <Terminal.h>

// Actual Terminal Initialized with the Serial Stream
Terminal terminal(&Serial);

// Simple Hello World Example Command
void hello(OutputInterface& terminal) {
#ifdef TERMINAL_LOGGING
  terminal.println(INFO, "Hello World!");
#else
  terminal.println("Hello World!");
#endif
  terminal.prompt();
}

void setup() {
  Serial.begin();   // Setup your serial line
  terminal.setup(); // Setup the Terminal
  addStandardTerminalCommands(terminal);
  terminal.addCmd("hello", "", "Prints Hello World!", hello);
#ifdef TERMINAL_BANNER
  terminal.banner();
#endif
  terminal.prompt();
}

void loop() {
  // Process the terminal
  terminal.loop();
}
```
Serial Port Output
```
PROGRAM:\>
PROGRAM:\> help

Arduino Program
?        - Print Help
help     - Print Help
history  - Command History
hello    - Prints Hello World!

PROGRAM:\> hello
Hello World!
PROGRAM:\>
```
## Classes
The Terminal library provides 2 classes. A Terminal Class for Processing, Parsing, Executing, and Output Control. And the TerminalCommand class for handling and storing the terminal commands.

## Terminal Class
### Setup
* Terminal - Constructor, this is initialized with a pointer to a Stream. Some common Stream classes are Serial, Serial1, EthernetClient, WiFiClient, and File.
* setup - Initialize the Terminal Classes, call this in the setup function of the Arduino code.
* setPrompt - Enable or disable displaying the prompt (`true` / `false`).
* setPromptString - Sets the prompt text displayed to the user (e.g. `terminal.setPromptString("app://>")`).
* setBannerFunction - The banner can be displayed and show whatever information you desire.
### Execution
* loop - call this function in the loop function of the Arduino.
### Terminal Configuration
* configure - This uses another terminal setup and configuration for itself.
* setTokenizer - This overrides the default tokenizer of " " with user supplied tokens.
* setEcho - This configures the terminal class to echo the incoming data.
* getEcho - Returns the echo setting for the terminal.
* setColor - The Terminal Class can use the common color escape codes. However not all terminals process these.
* setPrompt - Allows you to suppress all prompts to the user.
### Terminal Output
* banner - displays the banner for the terminal to the user.
* prompt - displays the prompt for the terminal to the user, indicating input requested.
* print(COLOR, String) - Outputs in the Color you have chosen to the Terminal
  * Normal, Black, Red, Green, Yellow, Blue, Magenta, Cyan, White
* print(PRINT_TYPES, String) - Pre-defined output print types that all output must conform to.
  * INFO - This is the Normal print type
  * TRACE - Debugging print type, will print a [ DEBUG  ] before the line.
  * WARNING - This changes the Color of the output so that Warnings are more noticeable.
  * ERROR - This changes the Color of the output and will print a [ ERROR ] before the output line.
  * HELP - This exists for making the Help Command be better formatted.
  * PASSED - This changes the Color of the output and will print a [   OK   ] before the output line.
  * FAILED - This changes the Color of the output and will print a [ FAILED ] before the output line.
  * PROMPT - This changes the Color of the output. Normally associated with the input prompt.
* println - Outputs and Carriage Return and Newline to the Terminal.
* println(PRINT_TYPES, String) - Pre-defined output print types that all output must conform to.
* clearScreen - Sends Escape Commands to Clear the Terminal Screen
* clearHistory - Clears the command history from the terminal
### Terminal Input
Since the Terminal Class is processing and parsing all of the Inputs, these functions are only supposed to be called from within a called command.
* readParameter - Returns the next parameter token for the command (supports double/single quotes, backslash escapes, and empty quoted strings `""`). Returns `nullptr` when no more parameters remain.
* parseArguments - Parses remaining parameters into an `argv[]` array up to `maxArgs` entries.
* invalidParameter - Indicates that the command parameters were malformed.

## TerminalCommand Class
`TerminalCommand` stores and manages registered commands. You can instantiate separate `TerminalCommand` tables per `Terminal` or share the default global table via `defaultTerminalCommand()` (also accessible as `TERM_CMD`).
`terminal.addCmd(command, parameterDesc, description, function, recordHistory = true)`
* command - Command name typed by the user (such as `"dir"` or `"copy"`).
* parameterDesc - Parameter summary shown in Help or on invalid parameters.
* description - Short description shown in Help.
* function - Handler callback (`void fn(OutputInterface&)` or `void fn(OutputInterface*)`).
* recordHistory - Optional boolean (default `true`). Set to `false` for sensitive commands (e.g., login/passwords) so raw input lines are not saved in command history. Note: history retains raw command text for recorded commands and is not suitable for secrets unless `recordHistory` is disabled.

Returns `>= 0` (slot index) on success, `CMD_ERR_INVALID` (`-1`), `CMD_ERR_DUPLICATE` (`-2`), or `CMD_ERR_FULL` (`-3`). Commands can also be updated (`updateCmd`), removed (`removeCmd`), or marked non-recordable (`setRecordHistory`).

## Standard Commands
Several standard commands are already available to you and can be registered by calling:
* `addStandardTerminalCommands(terminal)` (or `addStandardTerminalCommands(defaultTerminalCommand())`)
  * Help - Accessed by typing `"help"` or `"?"`. Prints a formatted listing of all registered commands and their descriptions.
  * Banner - Accessed by typing `"banner"`. Prints the configured terminal banner.
  * History - Accessed by typing `"history"`. Prints the recent commands entered on this terminal.
  * Clear Screen - Accessed by typing `"clear"`. Sends escape commands to clear the terminal screen.
  * Reset Terminal - Accessed by typing `"reset"`. Clears the screen and deletes the command history.
  * Terminal Settings - Accessed by typing `"stty"` with `echo|-echo|color|-color|prompt|-prompt`. Enables or disables echo, color, or prompt output for the terminal.
  * Diagnostics - Accessed by typing `"diag"`. Prints memory diagnostics for the Terminal library.

## Writing your own Commands
I have provided in the examples some basic commands.

All commands shall be functions within your code. Methods of classes must be static.
The format of the function shall be: void functionName(OutputInterface* terminal)
* void - There is no return processing done by the Terminal class from calling your function.
* functionName - Whatever name you choose to call your function.
* terminal - This a pointer back to the Terminal that called your function, use this terminal to execute and respond back to the user.
  
### Simple Command Example
This is a simple command that will do a digital read on GPIO Pin 3. I have already pre-supposed that you have setup this Pin 3 as a digital input.
```
void readPin3(OutputInterface* terminal) {
  int val = digitalRead(3);
  if (val == HIGH) terminal->println(INFO, "Pin 3 is HIGH");
  else terminal->println(INFO, "Pin 3 is LOW");
  terminal->prompt();
}
```
> [!NOTE]
> Custom command handlers are responsible for calling `terminal->prompt()` (or `terminal.prompt()`) when they finish producing output. Some commands might start an asynchronous operation and call `prompt()` later.

In the setup section where you are setting up your Terminal you would add this command to the Terminal Command class.
```
TERM_CMD->addCmd("read3", "", "Reads Pin 3 of the device.", readPin3);
```
Now your output from running this command on the serial port would be:
```
program:/> read3
Pin 3 is HIGH
program:/>
```
### Parameter Command Example
This is a simple command that takes one parameter.
```
void slowCount(OutputInterface* terminal) {
  bool passed = false;
  char* value = terminal->readParameter();  // Read the Parameter from the command line
  if (value != nullptr) {
    int count = String(value).toInt();
    if ((count > 0) && (count <= 60)) {
      passed = true;
      for (int i = 0; i < count; i++) {
        terminal->print(INFO, String(i + 1) + " ");  // Output to the terminal
        delay(1000);
      }
    } else {
      terminal->println(ERROR, "Parameter " + String(count) + " is not between 1 and 60!");  // Error Output to the Terminal
    }
  } else terminal->invalidParameter();
  terminal->println();
  terminal->println((passed) ? PASSED : FAILED, "Slow Count Complete");  // Indication to the Terminal that the command has passed or failed.
  terminal->prompt();                                                    // Prompt the user for the next command
}
```
In the setup section where you are setting up your Terminal you would add this command to the Terminal Command class.
```
TERM_CMD->addCmd("slow", "[n]", "Counts slowly on output.", slowCount);
```
Some sample outputs from running this command on the serial port would be:
```
program:/> slow 5
1 2 3 4 5
program:/>
```
```
program:/> slow 120
[  ERROR ] Parameter 120 is not between 1 and 60!

[ FAILED ] Slow Count Complete
program:/>
```
```
program:/> slow

[  ERROR ] Unrecognized parameter: [n]:
slow
Enter '?' or 'help' for a list of commands.

[ FAILED ] Slow Count Complete
program:/>
```
## Sample Commands
### Arduino Reboot Command
Reboot the Arduino Device from the Command Line
```
// Reboot the Arduino from the Terminal
void(* resetFunc) (void) = 0;//declare reset function at address 0
void reboot(OutputInterface* terminal) {
  terminal->println(WARNING, "Arduino Uno Rebooting.....");
  delay(100);
  resetFunc();
}
```
### Raspberry Pi Pico Reboot Command
Reboot the Raspberry Pico from the Command Line
```
// Reboot the Arduino from the Terminal
void reboot(OutputInterface* terminal) {
  terminal->println(WARNING, "Pico Rebooting.....");
  delay(100);
  rp2040.reboot();
}
```
### Raspberry Pi Pico Upload Command
Reboot the Raspberry Pico from the Command Line into the Upload state, prevents you from having to do the double button press or holding the button when powering on.
```
// Reboots the Pico into Upload Code Mode
void uploadPico(OutputInterface* terminal) {
  terminal->println(WARNING, "Rebooting in USB Mode....");
  delay(100);
  rp2040.rebootToBootloader();
}
```
### Batch File Command
One of the neat things that the Terminal Command Class can do is create a batch file command. This command assumes that you have setup a littlefs file system and have some other terminal setup.
```
void runCommand(OutputInterface* terminal) {
  char* value;
  value = terminal->readParameter();
  if (value != NULL) {
    File file = LittleFS.open(value, "r");
    Terminal runTerminal(&file, terminal->getOutput());
    runTerminal.configure(terminal);
    runTerminal.setup();
    runTerminal.setEcho(false);
    runTerminal.setPrompt(false);
    while (file.available()) runTerminal.loop();
  } else {
    terminal->invalidParameter();
  }
  terminal->prompt();
}
```
This is a basic way of storing commands in a file and then having the Terminal code execute and still output the results to the main terminal.
