/*
 * ESP32 + SSD1306 OLED + Nova Band messages + Indian Date & Time
 * Tested on Arduino IDE 1.8.19 with ESP32 Dev Module
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFiUdp.h>
#include <NTPClient.h>

// --- Forward declarations ---
void displayMessage();
void displayNoMessages();
void fetchMessages();
void parseMessages(String jsonData);
String getISTDateTimeString();

// WiFi credentials
const char* ssid = "Spider man";
const char* password = "iloveudeepu";

// Nova Band server URL
const char* serverURL = "http://172.28.28.125:5006/api/messages";

// OLED setup
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Message handling
String messages[10];
String messageAuthors[10];
int messagePriorities[10];
int messageCount = 0;
int currentMessageIndex = 0;
unsigned long lastUpdate = 0;
unsigned long scrollPosition = 0;
const unsigned long updateInterval = 30000;
const unsigned long scrollInterval = 50;
const unsigned long messageDisplayTime = 5000;

// Scroll control
int scrollOffset = 0;
int maxScrollOffset = 0;
bool isScrolling = false;
unsigned long lastScrollTime = 0;
const unsigned long scrollDelay = 30;

// NTP Client setup for IST
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 0, 60000); // UTC
const long IST_OFFSET_SECONDS = 19800L; // +5:30

void setup() {
  Serial.begin(115200);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println("Nova Pass");
  display.println("Connecting...");
  display.display();

  // Wi-Fi connect
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("Connected!");
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Connected!");
  display.println(WiFi.localIP());
  display.display();

  delay(1500);

  timeClient.begin();
  timeClient.update();

  fetchMessages();
}

void loop() {
  // Refresh message list
  if (millis() - lastUpdate > updateInterval) {
    fetchMessages();
    lastUpdate = millis();
  }

  timeClient.update();

  if (messageCount > 0) {
    displayMessage();
    if (millis() - scrollPosition > messageDisplayTime) {
      currentMessageIndex = (currentMessageIndex + 1) % messageCount;
      scrollPosition = millis();
      scrollOffset = 0;
    }
  } else {
    displayNoMessages();
  }

  delay(scrollInterval);
}

// Fetch messages
void fetchMessages() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected");
    return;
  }

  HTTPClient http;
  http.begin(serverURL);
  int httpCode = http.GET();

  if (httpCode > 0) {
    String payload = http.getString();
    Serial.println("Received messages:");
    Serial.println(payload);
    parseMessages(payload);
  } else {
    Serial.println("HTTP Error: " + String(httpCode));
  }

  http.end();
}

// Parse JSON
void parseMessages(String jsonData) {
  DynamicJsonDocument doc(2048);
  DeserializationError error = deserializeJson(doc, jsonData);

  if (error) {
    Serial.println("JSON parsing failed: " + String(error.c_str()));
    return;
  }

  JsonArray arr = doc.as<JsonArray>();
  messageCount = min((int)arr.size(), 10);

  for (int i = 0; i < messageCount; i++) {
    JsonObject msg = arr[i];
    messages[i] = msg["content"].as<String>();
    messageAuthors[i] = msg["author"].as<String>();
    messagePriorities[i] = msg["priority"].as<int>();
  }

  currentMessageIndex = 0;
}

// Get Indian Date + Time
String getISTDateTimeString() {
  unsigned long epochUTC = timeClient.getEpochTime();
  unsigned long epochIST = epochUTC + IST_OFFSET_SECONDS;
  time_t t = (time_t) epochIST;
  struct tm *ti = gmtime(&t);
  char buf[24];
  sprintf(buf, "%02d/%02d/%04d %02d:%02d:%02d",
          ti->tm_mday, ti->tm_mon + 1, ti->tm_year + 1900,
          ti->tm_hour, ti->tm_min, ti->tm_sec);
  return String(buf);
}

// Display message on OLED
void displayMessage() {
  if (currentMessageIndex >= messageCount) return;

  String message = messages[currentMessageIndex];
  String author = messageAuthors[currentMessageIndex];
  int priority = messagePriorities[currentMessageIndex];

  display.clearDisplay();

  // Show Date + Time
  String dateTime = getISTDateTimeString();
  int timeWidth = dateTime.length() * 6;
  int timeX = (SCREEN_WIDTH - timeWidth) / 2;
  display.setTextSize(1);
  display.setCursor(timeX, 0);
  display.println(dateTime);

  // Priority + Author
  String priorityText = (priority == 3) ? "URGENT" : (priority == 2) ? "HIGH" : "NORMAL";
  display.setCursor(2, 12);
  display.println(priorityText);

  int authorWidth = author.length() * 6;
  display.setCursor(SCREEN_WIDTH - authorWidth - 2, 12);
  display.println(author);

  // Main Message
  display.setTextSize(1);
  int textWidth = message.length() * 6;
  if (textWidth > SCREEN_WIDTH) {
    int xPos = SCREEN_WIDTH - scrollOffset;
    display.setCursor(xPos, SCREEN_HEIGHT / 2 - 8);
    display.println(message);
    if (millis() - lastScrollTime > scrollDelay) {
      scrollOffset++;
      if (scrollOffset > textWidth) scrollOffset = 0;
      lastScrollTime = millis();
    }
  } else {
    int centerX = (SCREEN_WIDTH - textWidth) / 2;
    display.setCursor(centerX, SCREEN_HEIGHT / 2 - 8);
    display.println(message);
  }

  // Footer
  display.setCursor(2, SCREEN_HEIGHT - 10);
  display.println(String(currentMessageIndex + 1) + "/" + String(messageCount));
  display.setCursor(SCREEN_WIDTH - 25, SCREEN_HEIGHT - 10);
  display.println("Nova");
  display.display();
}

// When no messages
void displayNoMessages() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(15, 24);
  display.println("No messages yet");
  display.display();
}
