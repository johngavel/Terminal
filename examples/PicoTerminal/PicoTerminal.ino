/*
  PicoTerminal.ino - Pico Serial Terminal Example
  Copyright (c) 2025 John J. Gavel.  All right reserved.
*/
#include <Terminal.h>

// Actual Terminal Initialized with the Serial Stream
Terminal terminal(&Serial1);

// Three Commands added to the Terminal
// reboot, upload, and slowCount
// Functions must be in the form of:
// void functionName(OutputInterface* terminal)

// Reboot the Arduino from the Terminal
void reboot(OutputInterface& terminal) {
#ifdef TERMINAL_LOGGING
  terminal.println(WARNING, "Pico Rebooting.....");
#else
  terminal.println("Pico Rebooting.....");
#endif
  delay(100);
  rp2040.reboot();
}

// Reboots the Pico into Upload Code Mode
void uploadPico(OutputInterface& terminal) {
#ifdef TERMINAL_LOGGING
  terminal.println(WARNING, "Rebooting in USB Mode....");
#else
  terminal.println("Rebooting in USB Mode....");
#endif
  delay(100);
  rp2040.rebootToBootloader();
}

// Slow Count - Example Command added to the Terminal, Slowing count up from the parameter given in the command
void slowCount(OutputInterface& terminal) {
  bool passed = false;
  char* rawValue = terminal.readParameter(); // Read the Parameter from the command line
  if (rawValue != nullptr) {
    int count = String(rawValue).toInt();
    if ((count > 0) && (count <= 60)) {
      passed = true;
      for (int i = 0; i < count; i++) {
#ifdef TERMINAL_LOGGING
        terminal.print(INFO, String(i + 1) + " ");
#else
        terminal.print(String(i + 1) + " ");
#endif
        delay(1000);
      }
    } else {
#ifdef TERMINAL_LOGGING
      terminal.println(ERROR, "Parameter " + String(count) + " is not between 1 and 60!");
#else
      terminal.println("Parameter " + String(count) + " is not between 1 and 60!");
#endif
    }
  } else
    terminal.invalidParameter();
  terminal.println();
#ifdef TERMINAL_LOGGING
  terminal.println((passed) ? PASSED : FAILED, "Slow Count Complete");
#else
  terminal.println(passed ? "PASSED - Slow Count Complete" : "FAILED - Slow Count Complete");
#endif
  terminal.prompt(); // Prompt the user for the next command
}

#ifdef TERMINAL_BANNER
// Custom Banner - Added to the start of the Terminal and Help Command
void banner(OutputInterface& terminal) {
  terminal.println();
#ifdef TERMINAL_LOGGING
  terminal.println(PROMPT, "Pico Example Program");
  terminal.println(INFO, "Build Date: " + String(__DATE__) + " Time: " + String(__TIME__));
  terminal.println();
  terminal.print(INFO, "Core is running at ");
  terminal.print(INFO, String(rp2040.f_cpu() / 1000000));
  terminal.println(INFO, " Mhz");
  int used = rp2040.getUsedHeap();
  int total = rp2040.getTotalHeap();
  int percentage = (used * 100) / total;
  terminal.print(INFO, "RAM Memory Usage: ");
  terminal.print(INFO, String(used));
  terminal.print(INFO, "/");
  terminal.print(INFO, String(total));
  terminal.print(INFO, " --> ");
  terminal.print(INFO, String(percentage));
  terminal.println(INFO, "%");
  terminal.print(INFO, "CPU Temperature: ");
  terminal.print(INFO, String((9.0 / 5.0 * analogReadTemp()) + 32.0, 0));
  terminal.println(INFO, "°F.");
#else
  terminal.println("Pico Example Program");
  terminal.println("Build Date: " + String(__DATE__) + " Time: " + String(__TIME__));
  terminal.println();
  int used = rp2040.getUsedHeap();
  int total = rp2040.getTotalHeap();
  int percentage = (used * 100) / total;
  terminal.println("Core is running at " + String(rp2040.f_cpu() / 1000000) + " Mhz");
  terminal.println("RAM Memory Usage: " + String(used) + "/" + String(total) + " --> " + String(percentage) + "%");
  terminal.println("CPU Temperature: " + String((9.0 / 5.0 * analogReadTemp()) + 32.0, 0) + "°F.");
#endif
}
#endif

void setup() {
  Serial1.begin(115200); // Setup your serial line
  terminal.setup();      // Setup the Terminal
#ifdef TERMINAL_COLORS
  terminal.setColor(true); // Output color to the Terminal
#endif
  terminal.setPromptString("example://>");
#ifdef TERMINAL_BANNER
  terminal.setBannerFunction(banner);
#endif
  addStandardTerminalCommands(terminal);

  terminal.addCmd("reboot", "", "Restarts the Pico", reboot);
  terminal.addCmd("upload", "", "Restarts the Pico in Upload Mode", uploadPico);
  terminal.addCmd("slow", "[n]", "1 - 60 Seconds to Count.", slowCount);

#ifdef TERMINAL_BANNER
  terminal.banner();
#endif
#ifdef TERMINAL_LOGGING
  terminal.println(PASSED, "Setup Complete");
#else
  terminal.println("PASSED Setup Complete");
#endif
  terminal.prompt();
}

void loop() {
  // Process the terminal
  terminal.loop();
}
