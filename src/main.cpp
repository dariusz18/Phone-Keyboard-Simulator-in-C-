#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <MD_MAX72xx.h>
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1
#define CLK_PIN  18
#define DATA_PIN 23
#define CS_PIN   5

MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define BTN_LITERE      13
#define BTN_INT_PLUS    14
#define BTN_INT_MINUS   27
#define BTN_CIFRE       26
#define BTN_SIMBOLURI   25
#define BTN_SPACE       33
#define BTN_DELETE      32
#define BTN_CALL        4
#define BTN_RESET       16
#define BTN_CONFIRM     17
#define POT_PIN         34

byte fontLitere[26][8] = {
  {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11,0x00}, // A
  {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E,0x00}, // B
  {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E,0x00}, // C
  {0x1E,0x11,0x11,0x11,0x11,0x11,0x1E,0x00}, // D
  {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F,0x00}, // E
  {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10,0x00}, // F
  {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F,0x00}, // G
  {0x11,0x11,0x11,0x1F,0x11,0x11,0x11,0x00}, // H
  {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E,0x00}, // I
  {0x07,0x02,0x02,0x02,0x02,0x12,0x0C,0x00}, // J
  {0x11,0x12,0x14,0x18,0x14,0x12,0x11,0x00}, // K
  {0x10,0x10,0x10,0x10,0x10,0x10,0x1F,0x00}, // L
  {0x11,0x1B,0x15,0x11,0x11,0x11,0x11,0x00}, // M
  {0x11,0x19,0x15,0x13,0x11,0x11,0x11,0x00}, // N
  {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E,0x00}, // O
  {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10,0x00}, // P
  {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D,0x00}, // Q
  {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11,0x00}, // R
  {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E,0x00}, // S
  {0x1F,0x04,0x04,0x04,0x04,0x04,0x04,0x00}, // T
  {0x11,0x11,0x11,0x11,0x11,0x11,0x0E,0x00}, // U
  {0x11,0x11,0x11,0x11,0x11,0x0A,0x04,0x00}, // V
  {0x11,0x11,0x11,0x15,0x15,0x1B,0x11,0x00}, // W
  {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11,0x00}, // X
  {0x11,0x11,0x0A,0x04,0x04,0x04,0x04,0x00}, // Y
  {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F,0x00}, // Z
};

byte fontCifre[10][8] = {
  {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E,0x00},
  {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E,0x00},
  {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F,0x00},
  {0x1F,0x02,0x04,0x06,0x01,0x11,0x0E,0x00},
  {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02,0x00},
  {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E,0x00},
  {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E,0x00},
  {0x1F,0x01,0x02,0x04,0x08,0x08,0x08,0x00},
  {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E,0x00},
  {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C,0x00},
};

byte fontSimboli[6][8] = {
  {0x04,0x04,0x04,0x04,0x00,0x00,0x04,0x00},
  {0x0E,0x11,0x01,0x02,0x04,0x00,0x04,0x00},
  {0x0A,0x0A,0x1F,0x0A,0x1F,0x0A,0x0A,0x00},
  {0x0E,0x11,0x17,0x15,0x17,0x10,0x0E,0x00},
  {0x00,0x0A,0x04,0x1F,0x04,0x0A,0x00,0x00},
  {0x00,0x04,0x04,0x1F,0x04,0x04,0x00,0x00},
};

char simboluri[] = {'!','?','#','@','*','+'};

char textCurent[17] = "";
int cursorIndex = 0;
int tapCount = 0;
char literaCurenta = ' ';
int brightness = 8;
bool modCifre = false;
bool modSimboli = false;
bool modApeluri = false;
bool inApel = false;

void afiseazaBitmap(byte bitmap[8]) {
  mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);
  for (int r = 0; r < 8; r++) mx.setRow(0, r, bitmap[r]);
  mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::ON);
}

void afiseazaIdle() {
  mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);
  for (int r = 0; r < 8; r++) mx.setRow(0, r, 0xFF);
  mx.control(MD_MAX72XX::UPDATE, MD_MAX72XX::ON);
}

void clearMatrix() { mx.clear(); }

void updateLinia1() {
  lcd.setCursor(0, 0);
  if (modApeluri) lcd.print("Apeluri:        ");
  else lcd.print("Mesaje:         ");
}

void updateLCD() {
  updateLinia1();
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(textCurent);
  if (literaCurenta != ' ') {
    lcd.setCursor(cursorIndex, 1);
    lcd.print(literaCurenta);
  }
}

bool debounce(int pin) {
  if (digitalRead(pin) == LOW) {
    delay(50);
    if (digitalRead(pin) == LOW) {
      while (digitalRead(pin) == LOW);
      return true;
    }
  }
  return false;
}

int timpApasat(int pin) {
  if (digitalRead(pin) == LOW) {
    delay(50);
    if (digitalRead(pin) == LOW) {
      unsigned long start = millis();
      while (digitalRead(pin) == LOW);
      return millis() - start;
    }
  }
  return 0;
}

void setup() {
  Serial.begin(115200);
  SerialBT.begin("PhoneKeyboard");
  Serial.println("Sistem pornit!");

  Wire.begin(19, 22);

  pinMode(BTN_LITERE,     INPUT_PULLUP);
  pinMode(BTN_INT_PLUS,   INPUT_PULLUP);
  pinMode(BTN_INT_MINUS,  INPUT_PULLUP);
  pinMode(BTN_CIFRE,      INPUT_PULLUP);
  pinMode(BTN_SIMBOLURI,  INPUT_PULLUP);
  pinMode(BTN_SPACE,      INPUT_PULLUP);
  pinMode(BTN_DELETE,     INPUT_PULLUP);
  pinMode(BTN_CALL,       INPUT_PULLUP);
  pinMode(BTN_RESET,      INPUT_PULLUP);
  pinMode(BTN_CONFIRM,    INPUT_PULLUP);

  delay(500);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Mesaje:         ");
  lcd.setCursor(0, 1);

  mx.begin();
  mx.control(MD_MAX72XX::INTENSITY, brightness);
  afiseazaIdle();
}

void loop() {

  if (inApel) {
    if (debounce(BTN_DELETE)) {
      inApel = false;
      clearMatrix();
      afiseazaIdle();
      lcd.setCursor(0, 1);
      lcd.print("Apel inchis.    ");
      delay(1500);
      updateLCD();
      Serial.println("Apel inchis de utilizator.");
    } else if (debounce(BTN_RESET)) {
      inApel = false;
      memset(textCurent, 0, sizeof(textCurent));
      cursorIndex = 0;
      literaCurenta = ' ';
      tapCount = 0;
      modCifre = false; modSimboli = false;
      modApeluri = false;
      clearMatrix();
      afiseazaIdle();
      updateLCD();
      Serial.println("Apel inchis + RESET complet.");
    } else {
      afiseazaIdle();
      delay(700);
      clearMatrix();
      delay(700);
    }
    return;
  }

  if (debounce(BTN_LITERE)) {
    modCifre = false; modSimboli = false;
    tapCount++;
    int idx = (tapCount - 1) % 26;
    literaCurenta = 'a' + idx;
    afiseazaBitmap(fontLitere[idx]);
    updateLCD();
    Serial.print("Litera: "); Serial.println(literaCurenta);
  }

  if (debounce(BTN_CIFRE)) {
    modCifre = true; modSimboli = false;
    tapCount++;
    int idx = (tapCount - 1) % 10;
    literaCurenta = '0' + idx;
    afiseazaBitmap(fontCifre[idx]);
    updateLCD();
    Serial.print("Cifra: "); Serial.println(literaCurenta);
  }

  if (debounce(BTN_SIMBOLURI)) {
    modSimboli = true; modCifre = false;
    tapCount++;
    int idx = (tapCount - 1) % 6;
    literaCurenta = simboluri[idx];
    afiseazaBitmap(fontSimboli[idx]);
    updateLCD();
    Serial.print("Simbol: "); Serial.println(literaCurenta);
  }

  int tConfirm = timpApasat(BTN_CONFIRM);
  if (tConfirm > 0 && tConfirm < 5000) {
    if (literaCurenta != ' ' && cursorIndex < 16) {
      if (cursorIndex == 0)
        modApeluri = (literaCurenta >= '0' && literaCurenta <= '9');
      textCurent[cursorIndex] = literaCurenta;
      cursorIndex++;
      textCurent[cursorIndex] = '\0';
      literaCurenta = ' ';
      tapCount = 0;
      modCifre = false; modSimboli = false;
      updateLCD();
      afiseazaIdle();
      Serial.print("Confirmat: ["); Serial.print(textCurent); Serial.println("]");
    }
  } else if (tConfirm >= 5000) {
    SerialBT.println(textCurent);
    Serial.println("Trimis pe BT!");
    lcd.setCursor(0, 1);
    lcd.print("Trimis BT!      ");
    delay(1500);
    updateLCD();
  }

  if (debounce(BTN_SPACE)) {
    if (cursorIndex < 16) {
      if (cursorIndex == 0) modApeluri = false;
      textCurent[cursorIndex] = ' ';
      cursorIndex++;
      textCurent[cursorIndex] = '\0';
      literaCurenta = ' '; tapCount = 0;
      updateLCD();
      afiseazaIdle();
      Serial.println("Space adaugat");
    }
  }

  if (debounce(BTN_DELETE)) {
    if (cursorIndex > 0) {
      cursorIndex--;
      textCurent[cursorIndex] = '\0';
      literaCurenta = ' '; tapCount = 0;
      if (cursorIndex == 0) modApeluri = false;
      updateLCD();
      afiseazaIdle();
      Serial.print("Delete. Ramas: ["); Serial.print(textCurent); Serial.println("]");
    }
  }

  if (debounce(BTN_INT_PLUS)) {
    if (brightness < 15) brightness++;
    mx.control(MD_MAX72XX::INTENSITY, brightness);
    Serial.print("Brightness: "); Serial.println(brightness);
  }

  if (debounce(BTN_INT_MINUS)) {
    if (brightness > 0) brightness--;
    mx.control(MD_MAX72XX::INTENSITY, brightness);
    Serial.print("Brightness: "); Serial.println(brightness);
  }

  if (debounce(BTN_CALL)) {
    Serial.print("Call attempt: ["); Serial.print(textCurent); Serial.println("]");
    if (strlen(textCurent) == 10 && textCurent[0] == '0' && textCurent[1] == '7') {
      Serial.println("Apel valid! Se suna...");
      lcd.setCursor(0, 0);
      lcd.print("Apeluri:        ");
      lcd.setCursor(0, 1);
      lcd.print("Se suna...      ");
      inApel = true;
    } else {
      Serial.println("Numar invalid!");
      lcd.setCursor(0, 0);
      lcd.print("Apeluri:        ");
      lcd.setCursor(0, 1);
      lcd.print("Numar invalid!  ");
      delay(2000);
      updateLCD();
    }
  }

  if (debounce(BTN_RESET)) {
    memset(textCurent, 0, sizeof(textCurent));
    cursorIndex = 0;
    literaCurenta = ' ';
    tapCount = 0;
    modCifre = false; modSimboli = false;
    modApeluri = false;
    updateLCD();
    afiseazaIdle();
    Serial.println("RESET complet.");
  }
}