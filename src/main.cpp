#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SPI.h>
#include <Preferences.h>

// Variables 
Preferences pref;
unsigned long best[5] = {99999, 99999, 99999, 99999, 99999};

const int LIGHTS[5] = {23, 22, 21, 19, 18};
const int BUTTON = 17;
const int BUZZER = 16;
const int OLED_SDA = 33;
const int OLED_SCL = 32;

// OLED Display 
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// F1 Logo Display Array 
const unsigned char f1_logo [] PROGMEM = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xff, 0xff, 0xff, 0xe7, 0xfc, 
	0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xdf, 0xf0, 0x00, 0x03, 0xff, 0xff, 0xff, 0xff, 0x3f, 0xe0, 
	0x00, 0x0f, 0xff, 0xff, 0xff, 0xfe, 0x7f, 0xc0, 0x00, 0x1f, 0xfc, 0x00, 0x00, 0x01, 0xff, 0x00, 
	0x00, 0x3f, 0xc7, 0xff, 0xff, 0xf3, 0xfe, 0x00, 0x00, 0xff, 0x9f, 0xff, 0xff, 0xe7, 0xfc, 0x00, 
	0x01, 0xfe, 0x7f, 0xff, 0xff, 0xcf, 0xf0, 0x00, 0x03, 0xfc, 0xff, 0xff, 0xff, 0x3f, 0xe0, 0x00, 
	0x07, 0xf9, 0xfc, 0x00, 0x00, 0x7f, 0xc0, 0x00, 0x1f, 0xe7, 0xf8, 0x00, 0x00, 0xff, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

const int epd_bitmap_allArray_LEN = 1;
const unsigned char* epd_bitmap_allArray[1] = {
	f1_logo
};

void draw_start_screen(void) {
    // string 1
    display.clearDisplay();
    display.setTextColor(1);
    display.setTextWrap(false);
    display.setCursor(27, 41);
    display.print("Welcome to F1");
    // string 2
    display.setCursor(22, 52);
    display.print("Press to Start!");
    display.drawBitmap(32, 5, f1_logo, 64, 32, SSD1306_WHITE);
    display.display();
}

void draw_ready_screen(void) {
    display.clearDisplay();
    // string 3
    display.setTextColor(1);
    display.setTextWrap(false);
    display.setCursor(29, 28);
    display.print("Get Ready...");
    display.display();
}

void draw_chill_out_screen (void) {
    display.clearDisplay();
    // string 4
    display.setTextColor(1);
    display.setTextWrap(false);
    display.setCursor(35, 14);
    display.print("Chill Out!");
    // string 5
    display.setCursor(32, 26);
    display.print("The Lights ");
    // string 6
    display.setCursor(26, 38);
    display.print("Ain't Up Yet!");
    display.display();
}

void draw_jump_start_screen(void) {
    display.clearDisplay();
    // string 4
    display.setTextColor(1);
    display.setTextWrap(false);
    display.setCursor(32, 28);
    display.print("Jump Start!");
    display.display();
}

void draw_lights_out_screen(void) {
    display.clearDisplay();
    // string 3
    display.setTextColor(1);
    display.setTextWrap(false);
    display.setCursor(32, 16);
    display.print("Lights Out ");
    // string 8
    display.setCursor(32, 40);
    display.print("Away We Go!");
    // string 7
    display.setCursor(54, 28);
    display.print("And");
    display.display();
}

void draw_ending_screen(unsigned long reactionTime) {
    display.clearDisplay();
    // string 5
    display.setTextColor(1);
    display.setTextWrap(false);
    display.setCursor(32, 10);
    display.print("Game Ended!");
    // string 6
    display.setCursor(23, 24);
    display.print("Reaction Time:");
    // string 8
    display.setCursor(53, 37);
    display.printf("%lu ms", reactionTime);
    display.display();
}

void draw_leaderboard() {
  display.clearDisplay();
  display.setTextColor(1);
  display.setCursor(0, 0);
  display.println("LEADERBOARD");
  for (int i = 0; i < 5 && best[i] < 99999; i++) {
    display.printf("%d. %lu ms\n", i + 1, best[i]);
  }
  display.display();
}

// Music 
const int NOTE_E3 = 165, NOTE_A3 = 220, NOTE_B3 = 247,
          NOTE_C4 = 262, NOTE_E4 = 330, NO_NOTE = 0, NOTE_B4 = 494;

int melody[] = {
  NOTE_A3, NOTE_A3, NOTE_A3,   // three As
  NOTE_E4,                     // long E
  NO_NOTE,                     // Break
  NOTE_E4, NO_NOTE, NOTE_E4,   // two short Es with a break in between
  NOTE_C4,                     // C
  NOTE_B3                      // B
};

int lengths[] = {
  300, 300, 300,
  600,
  200,
  300, 50, 300,
  400,
  300
};

const int NOTES = sizeof(melody) / sizeof(melody[0]);

void playSong() {
  for (int i = 0; i < NOTES; i++) {
    tone(BUZZER, melody[i], lengths[i]);
    delay(lengths[i] + 50);   // the 50 ms gap keeps repeated notes separate
  }
  noTone(BUZZER);
}

// Leaderboard 
void loadBoard() {
  pref.begin("f1", true);
  pref.getBytes("top5", best, sizeof(best));
  pref.end();
}

void saveBoard() {
  pref.begin("f1", false);
  pref.putBytes("top5", best, sizeof(best));
  pref.end();
}

int addTime(unsigned long time) {
  // adds time if it beat any time in the leaderboard
  for (int i = 0; i < 5; i++) {
    if (time < best[i]) {
      // save it to best[i] and push the rest down
      for (int j = 4; j > i; j--) {
        best[j] = best[j-1];
      }
      best[i] = time;
      saveBoard();
      return i;
    }
  }
  return -1;
}

// Game Logic
bool buttonPressed() {
  // Not concerned with debounce since its a one time check for press 
  bool reading = digitalRead(BUTTON);
  return (reading == LOW) ? true : false;
}

bool waitAndWatch(unsigned long time_ms) {
  // Stay here for time_ms, if buttonPressed then it is a jump start so return true if pressed
  unsigned long start = millis();
  while (millis() - start < time_ms) {
    // during this time frame we check if button pressed 
    if (buttonPressed()) return true;
  }
  return false;
}

void start_game() { 
  bool jumped = false;
  draw_ready_screen();
  while (buttonPressed()) {}
  delay(100);
  // Delay for 1000 ms
  jumped = waitAndWatch(1000);
  if (jumped) {
    draw_chill_out_screen();
    while (buttonPressed()) {}
    delay(1000);
    return;
  }

  // Turn on the lights one by one, checking if the player jump started each time
  for (int i = 0; i < 5 && !jumped; i++) { // start up the lights 
    digitalWrite(LIGHTS[i], HIGH);
    tone(BUZZER, NOTE_B4, 150);
    if (i < 4) {
      jumped = waitAndWatch(1000);
    }
  }

  // Check for jumped, if haven't jumped proceed with turning off the lights after waitTime
  unsigned long waitTime = random(200, 3001);
  if (!jumped) {
    jumped = waitAndWatch(waitTime);
  }

  for (int pin : LIGHTS) {
    digitalWrite(pin, LOW);
  }

  // Once Lights Out check for jumped first, if not jumped calculate and print the reaction time 
   if (jumped) {
    draw_jump_start_screen();
    while (buttonPressed()) {}
    delay(1000);
    return;
  } else {
    unsigned long lightsOutTime = millis();

    draw_lights_out_screen();
    while (!buttonPressed()) {}

    unsigned long reactionTime = millis() - lightsOutTime;
    if (addTime(reactionTime) != -1) {
      playSong();
    }
    draw_ending_screen(reactionTime);
    delay(3000);
    draw_leaderboard();
  }

  delay(3000);
}


void setup() {
  Serial.begin(115200);    
  randomSeed(esp_random());
  pinMode(BUTTON, INPUT_PULLUP);
  for (int pin : LIGHTS) {
    pinMode(pin, OUTPUT);
  }

   Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found, check wiring");
    while (true) {}
  }
  loadBoard();
  draw_start_screen();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  // Press to start
  if (buttonPressed()) {
    start_game();
    draw_start_screen();
  }
}
