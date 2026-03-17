#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// 1. NETWORK CREDENTIALS
const char* ssid = "Barbara";
const char* password = "Cleopatra123";

// 2. GOOGLE SCRIPT URL
const char* scriptUrl = "https://script.google.com/macros/s/AKfycbzA2xcgJ3oCTECWiEcmlcdRkDJmblEvNf-6FCP09QXmxfJnl0JvQY4juof44HxoBwYO4w/exec";

// 3. DISPLAY SETTINGS
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  
  // Use your specific S2 Mini I2C pins
  Wire.begin(33, 35);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for(;;); 
  }
  
  showStatus("Connecting WiFi...");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  showStatus("WiFi Online!");
  delay(1000);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    
    http.begin(scriptUrl);
    int httpCode = http.GET();

    if (httpCode > 0) {
      String payload = http.getString(); 
      int splitIndex = payload.indexOf('|');
      
      if (splitIndex != -1) {
        String count = payload.substring(0, splitIndex);
        String subject = payload.substring(splitIndex + 1);
        updateDisplay(count, subject);
      }
    } else {
      showStatus("HTTP Error: " + String(httpCode));
    }
    http.end();
  }
  // Check every 5 minutes
  // Replace the delay(300000) at the very bottom of your loop() with this:

  Serial.println("Going to sleep for 5 minutes...");
  display.display(); // Make sure the screen stays on while the chip sleeps

  // Convert minutes to microseconds (5 min * 60 sec * 1,000,000 us)
  uint64_t sleepTime = 5 * 60 * 1000000; 
  esp_sleep_enable_timer_wakeup(sleepTime);

  // This is the "Magic" Level 3 command
  esp_deep_sleep_start();
}

void showStatus(String msg) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 10);
  display.println(msg);
  display.display();
}

// ALL TEXT SIZE 1 FOR UNIFORM LOOK
void updateDisplay(String count, String subject) {
  // 1. Clean up the strings first (This fixes the 'void' error)
  count.trim();
  subject.trim();

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextWrap(true); 
  
  // Row 1: Header
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("IMPORTANT EMAILS:");
  
  // Row 2: The Count
  display.setCursor(0, 12);
  display.print("> "); 
  display.println(count); 
  
  display.println(""); // Space
  
  // Row 3: Subject Header
  display.println("LATEST SUBJECT:");
  
  // Row 4: The actual subject
  if (subject.length() > 0) {
    display.println(subject);
  } else {
    display.println("[No Subject Found]");
  }
  
  display.display();
}