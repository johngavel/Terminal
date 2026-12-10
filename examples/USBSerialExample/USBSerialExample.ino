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