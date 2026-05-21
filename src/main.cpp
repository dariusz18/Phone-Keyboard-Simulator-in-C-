#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <LedControl.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
LedControl lc = LedControl(11, 13, 10, 1);

#define BTN_LITERE    2
#define BTN_INT_PLUS  3
#define BTN_INT_MINUS 4
#define BTN_CIFRE     5
#define BTN_SIMBOLURI 6
#define BTN_SPACE     7
#define BTN_DELETE    8
#define BTN_CALL      9
#define BTN_RESET     A1
#define BTN_CONFIRM   A2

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
  {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E,0x00}, // 0
  {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E,0x00}, // 1
  {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F,0x00}, // 2
  {0x1F,0x02,0x04,0x06,0x01,0x11,0x0E,0x00}, // 3
  {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02,0x00}, // 4
  {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E,0x00}, // 5
  {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E,0x00}, // 6
  {0x1F,0x01,0x02,0x04,0x08,0x08,0x08,0x00}, // 7
  {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E,0x00}, // 8
  {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C,0x00}, // 9
};

byte fontSimboli[6][8] = {
  {0x04,0x04,0x04,0x04,0x00,0x00,0x04,0x00}, // !
  {0x0E,0x11,0x01,0x02,0x04,0x00,0x04,0x00}, // ?
  {0x0A,0x0A,0x1F,0x0A,0x1F,0x0A,0x0A,0x00}, // #
  {0x0E,0x11,0x17,0x15,0x17,0x10,0x0E,0x00}, // @
  {0x00,0x0A,0x04,0x1F,0x04,0x0A,0x00,0x00}, // *
  {0x00,0x04,0x04,0x1F,0x04,0x04,0x00,0x00}, // +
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
  for (int r = 0; r < 8; r++) lc.setRow(0, r, bitmap[r]);
}

void afiseazaIdle() {
  for (int r = 0; r < 8; r++) lc.setRow(0, r, 0xFF);
}

void updateLinia1() {
  lcd.setCursor(0, 0);
  if (modApeluri) {
    lcd.print("Apeluri:        ");
  } else {
    lcd.print("Mesaje:         ");
  }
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

void setup() {
  Serial.begin(9600);
  Serial.println("Sistem pornit!");

  pinMode(BTN_LITERE, INPUT_PULLUP);
  pinMode(BTN_INT_PLUS, INPUT_PULLUP);
  pinMode(BTN_INT_MINUS, INPUT_PULLUP);
  pinMode(BTN_CIFRE, INPUT_PULLUP);
  pinMode(BTN_SIMBOLURI, INPUT_PULLUP);
  pinMode(BTN_SPACE, INPUT_PULLUP);
  pinMode(BTN_DELETE, INPUT_PULLUP);
  pinMode(BTN_CALL, INPUT_PULLUP);
  pinMode(BTN_RESET, INPUT_PULLUP);
  pinMode(BTN_CONFIRM, INPUT_PULLUP);

  delay(500);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Mesaje:         ");
  lcd.setCursor(0, 1);

  lc.shutdown(0, false);
  lc.setIntensity(0, brightness);
  afiseazaIdle();
}

void loop() {

  if (inApel) {
    if (debounce(BTN_DELETE)) {
      inApel = false;
      lc.clearDisplay(0);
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
      lc.clearDisplay(0);
      afiseazaIdle();
      updateLCD();
      Serial.println("Apel inchis + RESET complet.");
    } else {
      for (int r = 0; r < 8; r++) lc.setRow(0, r, 0xFF);
      delay(700);
      lc.clearDisplay(0);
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

  if (debounce(BTN_CONFIRM)) {
    if (literaCurenta != ' ' && cursorIndex < 16) {
      if (cursorIndex == 0) {
        modApeluri = (literaCurenta >= '0' && literaCurenta <= '9');
      }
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
    lc.setIntensity(0, brightness);
    Serial.print("Brightness: "); Serial.println(brightness);
  }

  if (debounce(BTN_INT_MINUS)) {
    if (brightness > 0) brightness--;
    lc.setIntensity(0, brightness);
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