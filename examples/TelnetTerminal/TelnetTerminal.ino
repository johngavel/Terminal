/*
  TelnetTerminal.ino - PicoW Telnet Terminal Example
  Modified from the WiFiServer.ino Example Placed in the public domain by Earle F. Philhower, III, 2022
  Copyright (c) 2025 John J. Gavel.  All right reserved.
*/

/* This program will open a serial terminal on the usb port of the PicoW */
/* It will open a socket for the telnet program to access on the wifi.*/

#include <Terminal.h>
#include <WiFi.h>

// Replace the following with your network
#ifndef STASSID
#define STASSID "your-ssid"
#define STAPSK "your-password"
#endif

const char* ssid = STASSID;
const char* password = STAPSK;

int port = 23;

WiFiServer server(port);
WiFiClient client;
Terminal telnet(&client);
bool isTelnetConnected = false;

// Serial Port Terminal Initialized with the Serial Stream
Terminal terminal(&Serial);

/******* Terminal Commands ***************/

// Five Commands added to the Terminal
// ipconfig, exit, reboot, upload, and slowCount
// Functions must be in the form of:
// void functionName(OutputInterface* terminal)

#ifdef TERMINAL_LOGGING
#define TERM_LOG(t, type, msg) (t).println((type), (msg))
#define TERM_LOG_INLINE(t, type, msg) (t).print((type), (msg))
#else
#define TERM_LOG(t, type, msg) (t).println((msg))
#define TERM_LOG_INLINE(t, type, msg) (t).print((msg))
#endif

void wifiIFConfig(OutputInterface& terminal) {
  IPAddress ipAddress = WiFi.localIP();
  bool linked = WiFi.isConnected();
  TERM_LOG(terminal, INFO, "Network: " + WiFi.SSID() + ((linked) ? " Connected" : " Unconnected"));
  terminal.println(
#ifdef TERMINAL_LOGGING
      INFO,
#endif
      "  IP Address:  " + String(ipAddress[0]) + "." + String(ipAddress[1]) + "." + String(ipAddress[2]) + "." +
          String(ipAddress[3]));
  ipAddress = WiFi.subnetMask();
  terminal.println(
#ifdef TERMINAL_LOGGING
      INFO,
#endif
      "  Subnet Mask: " + String(ipAddress[0]) + "." + String(ipAddress[1]) + "." + String(ipAddress[2]) + "." +
          String(ipAddress[3]));
  ipAddress = WiFi.gatewayIP();
  terminal.println(
#ifdef TERMINAL_LOGGING
      INFO,
#endif
      "  Gateway:     " + String(ipAddress[0]) + "." + String(ipAddress[1]) + "." + String(ipAddress[2]) + "." +
          String(ipAddress[3]));
  ipAddress = WiFi.dnsIP();
  terminal.println(
#ifdef TERMINAL_LOGGING
      INFO,
#endif
      "  DNS Server:  " + String(ipAddress[0]) + "." + String(ipAddress[1]) + "." + String(ipAddress[2]) + "." +
          String(ipAddress[3]));
  terminal.prompt();
}

// Reboot the Arduino from the Terminal
void reboot(OutputInterface& terminal) {
  TERM_LOG(terminal, WARNING, "Pico Rebooting.....");
  delay(100);
  rp2040.reboot();
}

// Reboots the Pico into Upload Code Mode
void uploadPico(OutputInterface& terminal) {
  TERM_LOG(terminal, WARNING, "Rebooting in USB Mode....");
  delay(100);
  rp2040.rebootToBootloader();
}

// Exits the Telnet Session
void exitTelnet(OutputInterface& terminal) {
  if (&terminal == &telnet) {
    TERM_LOG(terminal, WARNING, "Closing Telnet Session....");
    delay(100);
    client.stop();
  } else {
    TERM_LOG(terminal, ERROR, "Not Supported on this terminal.");
    terminal.prompt();
  }
}

// Scan the Wifi for networks
static const char* macToString(uint8_t mac[6]) {
  static char s[20];
  sprintf(s, "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  return s;
}

static const char* encToString(uint8_t enc) {
  switch (enc) {
  case ENC_TYPE_NONE: return "NONE";
  case ENC_TYPE_TKIP: return "WPA";
  case ENC_TYPE_CCMP: return "WPA2";
  case ENC_TYPE_AUTO: return "AUTO";
  }
  return "UNKN";
}

void wifiScan(OutputInterface& terminal) {
  TERM_LOG(terminal, INFO, "Beginning Scan.........");
  auto cnt = WiFi.scanNetworks();
  if (!cnt) {
    TERM_LOG(terminal, INFO, "No Networks Found.");
  } else {
    char line[80];
    snprintf(line, sizeof(line), "Found %d networks\n", cnt);
    TERM_LOG(terminal, INFO, line);
    snprintf(line, sizeof(line), "%32s %5s %17s %2s %4s", "SSID", "ENC", "BSSID        ", "CH", "RSSI");
    TERM_LOG(terminal, INFO, line);
    for (auto i = 0; i < cnt; i++) {
      uint8_t bssid[6];
      WiFi.BSSID(i, bssid);
      snprintf(line, sizeof(line), "%32s %5s %17s %2d %4ld", WiFi.SSID(i), encToString(WiFi.encryptionType(i)),
               macToString(bssid), WiFi.channel(i), WiFi.RSSI(i));
      TERM_LOG(terminal, INFO, line);
    }
  }
  TERM_LOG(terminal, PASSED, "Scan Complete");
  terminal.prompt();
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
        TERM_LOG_INLINE(terminal, INFO, String(i + 1) + " ");
        delay(1000);
      }
    } else {
      TERM_LOG(terminal, ERROR, "Parameter " + String(count) + " is not between 1 and 60!");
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
/******* End Terminal Commands ***************/

#ifdef TERMINAL_BANNER
// Custom Banner - Added to the start of the Terminal and Help Command
void banner(OutputInterface& terminal) {
  terminal.println();
  TERM_LOG(terminal, PROMPT, "PicoW Telnet Example Program");
  TERM_LOG(terminal, INFO, "Build Date: " + String(__DATE__) + " Time: " + String(__TIME__));
  terminal.println();
  TERM_LOG_INLINE(terminal, INFO, "Core is running at ");
  TERM_LOG_INLINE(terminal, INFO, String(rp2040.f_cpu() / 1000000));
  TERM_LOG(terminal, INFO, " Mhz");
  int used = rp2040.getUsedHeap();
  int total = rp2040.getTotalHeap();
  int percentage = (used * 100) / total;
  TERM_LOG_INLINE(terminal, INFO, "RAM Memory Usage: ");
  TERM_LOG_INLINE(terminal, INFO, String(used));
  TERM_LOG_INLINE(terminal, INFO, "/");
  TERM_LOG_INLINE(terminal, INFO, String(total));
  TERM_LOG_INLINE(terminal, INFO, " --> ");
  TERM_LOG_INLINE(terminal, INFO, String(percentage));
  TERM_LOG(terminal, INFO, "%");
  TERM_LOG_INLINE(terminal, INFO, "CPU Temperature: ");
  TERM_LOG_INLINE(terminal, INFO, String((9.0 / 5.0 * analogReadTemp()) + 32.0, 0));
  TERM_LOG(terminal, INFO, "°F.");
}
#endif

void setupSerialPort() {
  // Setup of the Serial Terminal
  Serial.begin(115200); // Setup your serial line
  terminal.setup();     // Setup the Terminal
#ifdef TERMINAL_COLORS
  terminal.setColor(true); // Output color to the Terminal
#endif
  terminal.setPromptString("example://>");
#ifdef TERMINAL_BANNER
  terminal.setBannerFunction(banner);
  terminal.banner();
#endif

  terminal.println();
  TERM_LOG(terminal, INFO, "Connected to WiFi");
  terminal.println();
  TERM_LOG(terminal, INFO, "Connect to server at " + WiFi.localIP().toString() + ":" + String(port));
#ifdef TERMINAL_BANNER
  terminal.banner();
#endif
  TERM_LOG(terminal, PASSED, "Setup Complete");
  terminal.prompt();
}

void setupTelnet() {
  // Setup the Telnet Terminal
  telnet.setup();
#ifdef TERMINAL_COLORS
  telnet.setColor(true);
#endif
  telnet.setPromptString("telnet://>");
#ifdef TERMINAL_BANNER
  telnet.setBannerFunction(banner);
#endif
  telnet.setEcho(true);
}

void setup() {
  delay(10000);
  setupTelnet();

  // Setup of the Wifi
  WiFi.mode(WIFI_STA);
  WiFi.setHostname("PicoW2");
  TERM_LOG(terminal, INFO, "Connecting to '" + String(ssid) + "' with '" + String(password) + "'");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    TERM_LOG_INLINE(terminal, INFO, ".");
    delay(100);
  }
  server.begin();
  addStandardTerminalCommands(terminal);

  terminal.addCmd("ifconfig", "", "IP Configuration", wifiIFConfig);
  terminal.addCmd("reboot", "", "Restarts the Pico", reboot);
  terminal.addCmd("upload", "", "Restarts the Pico in Upload Mode", uploadPico);
  terminal.addCmd("exit", "", "Close the Terminal", exitTelnet);
  terminal.addCmd("wifiscan", "", "Scans the Wifi for Networks", wifiScan);
  terminal.addCmd("slow", "[n]", "1 - 60 Seconds to Count.", slowCount);

  setupSerialPort();
}

void loop() {
  // Process the telnet session
  if (!isTelnetConnected) {
    client = server.accept();
    if (client.connected()) {
      isTelnetConnected = true;
      telnet.setStream(&client);
      TERM_LOG(telnet, INFO, "Starting Telnet Session.");
#ifdef TERMINAL_BANNER
      telnet.banner();
#endif
      telnet.prompt();
    }
  } else {
    if (client.connected()) {
      telnet.loop();
    } else {
      isTelnetConnected = false;
    }
  }

  terminal.loop();
}
