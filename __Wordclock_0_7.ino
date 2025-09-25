#include <FastLED.h>  //https://github.com/FastLED/FastLED
#include "Wordclock_Maske.h"
#include <Time.h>

// FastLED Konfiguration
#define DATA_PIN 6           // Verwendeter PIN für LED-Streifen
#define LED_TYPE WS2812B     // LED-Typ
#define COLOR_ORDER GRB      // Farbreihenfolge
#define NUM_LEDS 160         // Anzahl der LEDs
CRGB leds[NUM_LEDS];

// Taster-Pins
const int TasterStunde = 5;  // Pin für Stunden-Taster
const int TasterMinute = 3;  // Pin für Minuten-Taster

// Zeitvariablen
int aktuelleStunde = 1;      // Aktuelle Stunde (1-12)
int aktuelleMinute = 0;      // Aktuelle Minute (0-59)

// Timing-Variablen für automatischen Zeitfortschritt
unsigned long previousMillis = 0;
const unsigned long intervalMinute = 60000;  // 60000ms = 1 Minute
// Für schnelle Tests können Sie 1000 (1 Sekunde) verwenden

// Entprellung für Taster
unsigned long lastDebounceTimeStunde = 0;
unsigned long lastDebounceTimeMinute = 0;
unsigned long debounceDelay = 50;  // 50ms Entprellzeit
int buttonStateStunde = HIGH;
int lastButtonStateStunde = HIGH;
int buttonStateMinute = HIGH;
int lastButtonStateMinute = HIGH;

// WICHTIG: Korrekte Array-Definitionen mit festen Größen
// Da sizeof() mit extern Arrays nicht funktioniert, definieren wir die Größen manuell

// Arrays für Stunden (1-12)
// ACHTUNG: Die Reihenfolge entspricht jetzt den tatsächlichen Stunden!
const int* wordhour[] = { 
  wordhEin,    // Index 0 = 1 Uhr
  wordhZwei,   // Index 1 = 2 Uhr
  wordhDrei,   // Index 2 = 3 Uhr
  wordhVier,   // Index 3 = 4 Uhr
  wordhFuenf,  // Index 4 = 5 Uhr
  wordhSechs,  // Index 5 = 6 Uhr
  wordhSieben, // Index 6 = 7 Uhr
  wordhAcht,   // Index 7 = 8 Uhr
  wordhNeun,   // Index 8 = 9 Uhr
  wordhZehn,   // Index 9 = 10 Uhr
  wordhElf,    // Index 10 = 11 Uhr
  wordhZwoelf  // Index 11 = 12 Uhr
};
const int wordLengthHour[] = { 3, 4, 4, 4, 4, 5, 6, 4, 4, 4, 3, 5 };

// Arrays für Minuten-Einer (1-12 für Minuten)
const int* wordminuteSingles[] = { 
  wordmEins,   // 1
  wordmZwei,   // 2
  wordmDrei,   // 3
  wordmVier,   // 4
  wordmFuenf,  // 5
  wordmSechs,  // 6
  wordmSieben, // 7
  wordmAcht,   // 8
  wordmNeun,   // 9
  wordmZehn,   // 10
  wordmElf,    // 11
  wordmZwoelf  // 12
};
const int wordLengthMinSingles[] = { 4, 4, 4, 4, 4, 5, 6, 4, 4, 4, 3, 4 };

// Funktion zum Anzeigen eines Wortes
void word2stripe(const int word[], int len, CRGB color) {
  for (int letter = 0; letter < len; letter++) {
    leds[word[letter]] = color;
  }
}

// Funktion zum Löschen aller LEDs
void clearAllLEDs() {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CRGB::Black;
  }
}

// Hauptfunktion zur Anzeige der aktuellen Zeit
void zeigeZeit() {
  // Schritt 1: Alle LEDs löschen für saubere Anzeige
  clearAllLEDs();
  
  // Schritt 2: "ES IST" anzeigen (immer sichtbar)
  // Verwende feste Größen statt sizeof()
  word2stripe(wordES, 2, CRGB::Brown);   // ES hat 2 LEDs
  word2stripe(wordIST, 3, CRGB::Brown);  // IST hat 3 LEDs
  
  // Schritt 3: Stunde anzeigen
  // aktuelleStunde ist 1-12, Array-Index ist 0-11, daher -1
  int stundenIndex = aktuelleStunde - 1;
  word2stripe(wordhour[stundenIndex], wordLengthHour[stundenIndex], CRGB(8, 75, 10));
  
  // Schritt 4: "UHR" nur bei vollen Stunden anzeigen
  if (aktuelleMinute == 0) {
    word2stripe(wordhUhr, 3, CRGB::Tomato);  // UHR hat 3 LEDs
  }
  
  // Schritt 5: Minuten anzeigen (falls nicht 0)
  if (aktuelleMinute > 0) {
    zeigeMinuten();
  }
  
  // Schritt 6: LEDs physisch aktualisieren
  FastLED.show();
}

// Detaillierte Funktion zur Anzeige der Minuten
void zeigeMinuten() {
  // Diese Funktion zeigt die Minuten in natürlicher deutscher Sprache an
  // Beispiele: "EINS", "ZWANZIG", "EINUNDZWANZIG", "DREISSIG", etc.
  
  if (aktuelleMinute >= 1 && aktuelleMinute <= 12) {
    // Direkte Anzeige für 1-12 Minuten
    int index = aktuelleMinute - 1;
    word2stripe(wordminuteSingles[index], wordLengthMinSingles[index], CRGB::DarkOrange);
  }
  else if (aktuelleMinute >= 13 && aktuelleMinute <= 19) {
    // 13-19: Diese müssen als Kombination angezeigt werden
    // Beispiel: 13 = DREIZEHN (könnte als DREI + ZEHN dargestellt werden)
    // Da die Hardware-Maske diese möglicherweise nicht direkt unterstützt,
    // zeigen wir die Zehner und Einer getrennt
    
    if (aktuelleMinute == 13) {
      word2stripe(wordmDrei, 4, CRGB::DarkOrange);
      word2stripe(wordmZehn, 4, CRGB::DarkOrange);
    } else if (aktuelleMinute == 14) {
      word2stripe(wordmVier, 4, CRGB::DarkOrange);
      word2stripe(wordmZehn, 4, CRGB::DarkOrange);
    } else if (aktuelleMinute == 15) {
      word2stripe(wordmFuenf, 4, CRGB::DarkOrange);
      word2stripe(wordmZehn, 4, CRGB::DarkOrange);
    } else if (aktuelleMinute == 16) {
      word2stripe(wordmSechs, 5, CRGB::DarkOrange);
      word2stripe(wordmZehn, 4, CRGB::DarkOrange);
    } else if (aktuelleMinute == 17) {
      word2stripe(wordmSieben, 6, CRGB::DarkOrange);
      word2stripe(wordmZehn, 4, CRGB::DarkOrange);
    } else if (aktuelleMinute == 18) {
      word2stripe(wordmAcht, 4, CRGB::DarkOrange);
      word2stripe(wordmZehn, 4, CRGB::DarkOrange);
    } else if (aktuelleMinute == 19) {
      word2stripe(wordmNeun, 4, CRGB::DarkOrange);
      word2stripe(wordmZehn, 4, CRGB::DarkOrange);
    }
  }
  else if (aktuelleMinute == 20) {
    // Genau 20
    word2stripe(wordmZwanzig, 7, CRGB::DarkOrange);
  }
  else if (aktuelleMinute >= 21 && aktuelleMinute <= 29) {
    // 21-29: EINUNDZWANZIG bis NEUNUNDZWANZIG
    int einer = aktuelleMinute - 20;
    // Erst die Einer
    word2stripe(wordminuteSingles[einer - 1], wordLengthMinSingles[einer - 1], CRGB::DarkOrange);
    // Dann UND
    word2stripe(wordmUnd, 3, CRGB::DarkOrange);
    // Dann ZWANZIG
    word2stripe(wordmZwanzig, 7, CRGB::DarkOrange);
  }
  else if (aktuelleMinute == 30) {
    // Genau 30
    word2stripe(wordmDreissig, 7, CRGB::DarkOrange);
  }
  else if (aktuelleMinute >= 31 && aktuelleMinute <= 39) {
    // 31-39: EINUNDDREISSIG bis NEUNUNDDREISSIG
    int einer = aktuelleMinute - 30;
    word2stripe(wordminuteSingles[einer - 1], wordLengthMinSingles[einer - 1], CRGB::DarkOrange);
    word2stripe(wordmUnd, 3, CRGB::DarkOrange);
    word2stripe(wordmDreissig, 7, CRGB::DarkOrange);
  }
  else if (aktuelleMinute == 40) {
    // Genau 40
    word2stripe(wordmVierzig, 7, CRGB::DarkOrange);
  }
  else if (aktuelleMinute >= 41 && aktuelleMinute <= 49) {
    // 41-49: EINUNDVIERZIG bis NEUNUNDVIERZIG
    int einer = aktuelleMinute - 40;
    word2stripe(wordminuteSingles[einer - 1], wordLengthMinSingles[einer - 1], CRGB::DarkOrange);
    word2stripe(wordmUnd, 3, CRGB::DarkOrange);
    word2stripe(wordmVierzig, 7, CRGB::DarkOrange);
  }
  else if (aktuelleMinute == 50) {
    // Genau 50
    word2stripe(wordmFuenfzig, 7, CRGB::DarkOrange);
  }
  else if (aktuelleMinute >= 51 && aktuelleMinute <= 59) {
    // 51-59: EINUNDFUENFZIG bis NEUNUNDFUENFZIG
    int einer = aktuelleMinute - 50;
    word2stripe(wordminuteSingles[einer - 1], wordLengthMinSingles[einer - 1], CRGB::DarkOrange);
    word2stripe(wordmUnd, 3, CRGB::DarkOrange);
    word2stripe(wordmFuenfzig, 7, CRGB::DarkOrange);
  }
}

// Verbesserte Taster-Abfrage mit Entprellung
void pruefeTaster() {
  // === STUNDEN-TASTER ===
  int readingStunde = digitalRead(TasterStunde);
  
  // Prüfen ob sich der Zustand geändert hat
  if (readingStunde != lastButtonStateStunde) {
    lastDebounceTimeStunde = millis();
  }
  
  // Wenn genug Zeit vergangen ist (Entprellung)
  if ((millis() - lastDebounceTimeStunde) > debounceDelay) {
    // Wenn sich der Button-Zustand tatsächlich geändert hat
    if (readingStunde != buttonStateStunde) {
      buttonStateStunde = readingStunde;
      
      // Nur bei Tastendruck (LOW bei Pull-up), nicht beim Loslassen
      if (buttonStateStunde == LOW) {
        // Stunde erhöhen (1-12, dann wieder 1)
        aktuelleStunde++;
        if (aktuelleStunde > 12) {
          aktuelleStunde = 1;
        }
        
        Serial.print("Neue Stunde eingestellt: ");
        Serial.println(aktuelleStunde);
        
        // Zeit sofort aktualisieren
        zeigeZeit();
      }
    }
  }
  lastButtonStateStunde = readingStunde;
  
  // === MINUTEN-TASTER ===
  int readingMinute = digitalRead(TasterMinute);
  
  if (readingMinute != lastButtonStateMinute) {
    lastDebounceTimeMinute = millis();
  }
  
  if ((millis() - lastDebounceTimeMinute) > debounceDelay) {
    if (readingMinute != buttonStateMinute) {
      buttonStateMinute = readingMinute;
      
      if (buttonStateMinute == LOW) {
        // Minute erhöhen (0-59, dann wieder 0)
        aktuelleMinute++;
        if (aktuelleMinute >= 60) {
          aktuelleMinute = 0;
        }
        
        Serial.print("Neue Minute eingestellt: ");
        Serial.println(aktuelleMinute);
        
        // Zeit sofort aktualisieren
        zeigeZeit();
      }
    }
  }
  lastButtonStateMinute = readingMinute;
}

void setup() {
  // Taster-Pins konfigurieren
  // INPUT_PULLUP aktiviert den internen Pull-up Widerstand
  // Das bedeutet: HIGH = nicht gedrückt, LOW = gedrückt
  pinMode(TasterStunde, INPUT_PULLUP);
  pinMode(TasterMinute, INPUT_PULLUP);
  
  // FastLED initialisieren
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS)
         .setCorrection(TypicalPixelString);
  FastLED.setBrightness(10);  // Niedrige Helligkeit für Augen-Schonung
  
  // Serielle Kommunikation für Debugging
  Serial.begin(9600);
  Serial.println("=== Wordclock gestartet! ===");
  Serial.println("Taster:");
  Serial.println("- Pin 5: Stunde erhöhen");
  Serial.println("- Pin 3: Minute erhöhen");
  Serial.print("Startzeit: ");
  Serial.print(aktuelleStunde);
  Serial.print(":");
  Serial.println(aktuelleMinute);
  
  // Startzeit anzeigen
  delay(500);  // Kurze Pause für Stabilität
  zeigeZeit();
}

void loop() {
  unsigned long currentMillis = millis();
  
  // === AUTOMATISCHER ZEITFORTSCHRITT ===
  // Prüfen ob eine Minute vergangen ist
  if (currentMillis - previousMillis >= intervalMinute) {
    previousMillis = currentMillis;
    
    // Minute erhöhen
    aktuelleMinute++;
    
    // Bei 60 Minuten: zurück auf 0 und Stunde erhöhen
    if (aktuelleMinute >= 60) {
      aktuelleMinute = 0;
      aktuelleStunde++;
      
      // Bei 13 Uhr: zurück auf 1 Uhr
      if (aktuelleStunde > 12) {
        aktuelleStunde = 1;
      }
    }
    
    // Zeit anzeigen und Debug-Ausgabe
    zeigeZeit();
    
    Serial.print("Automatische Zeitaktualisierung: ");
    Serial.print(aktuelleStunde);
    Serial.print(":");
    if (aktuelleMinute < 10) Serial.print("0");  // Führende Null
    Serial.println(aktuelleMinute);
  }
  
  // === TASTER ABFRAGEN ===
  pruefeTaster();
  
  // Kleine Pause für CPU-Entlastung
  delay(10);
}