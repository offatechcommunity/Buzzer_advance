/*
 * Passive Buzzer Module Test
 * Tests passive buzzer with tone generation
 * 
 * Connections:
 * Passive Buzzer VCC -> 5V
 * Passive Buzzer GND -> GND
 * Passive Buzzer Signal -> Pin 4 (PWM)
 */

#define PASSIVE_BUZZER 4

// Musical note frequencies (in Hz)
#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_B4 494
#define NOTE_C5 523

// Array of notes for simple melodies
int melody1[] = {NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5};
int melody2[] = {NOTE_C5, NOTE_B4, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_C4};
int twinkleStar[] = {NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4, 
                     NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4};

void setup() {
  Serial.begin(9600);
  Serial.println("Passive Buzzer Test Starting...");
  
  pinMode(PASSIVE_BUZZER, OUTPUT);
  
  Serial.println("Testing passive buzzer with various tones and melodies...");
}

void loop() {
  Serial.println("\n=== Passive Buzzer Tests ===");
  
  // Test 1: Frequency sweep
  Serial.println("1. Frequency sweep (200Hz to 2000Hz)");
  frequencySweep();
  delay(1000);
  
  // Test 2: Musical scale
  Serial.println("2. Musical scale (C4 to C5)");
  playScale();
  delay(1000);
  
  // Test 3: Simple melody - Twinkle Star
  Serial.println("3. Playing 'Twinkle Twinkle Little Star'");
  playTwinkleStar();
  delay(1000);
  
  // Test 4: Siren effect
  Serial.println("4. Siren effect");
  sirenEffect();
  delay(1000);
  
  // Test 5: Beep patterns
  Serial.println("5. Various beep patterns");
  beepPatterns();
  delay(1000);
  
  // Test 6: Alarm sounds
  Serial.println("6. Alarm sounds");
  alarmSounds();
  
  delay(3000); // Wait before repeating
}

// Test 1: Frequency sweep from low to high
void frequencySweep() {
  Serial.println("   Sweeping from low to high frequency...");
  for(int freq = 200; freq <= 2000; freq += 50) {
    tone(PASSIVE_BUZZER, freq, 100);
    delay(120);
  }
  noTone(PASSIVE_BUZZER);
  
  Serial.println("   Sweeping from high to low frequency...");
  for(int freq = 2000; freq >= 200; freq -= 50) {
    tone(PASSIVE_BUZZER, freq, 100);
    delay(120);
  }
  noTone(PASSIVE_BUZZER);
}

// Test 2: Play musical scale
void playScale() {
  Serial.println("   Playing ascending scale...");
  for(int i = 0; i < 8; i++) {
    Serial.print("   Note: ");
    Serial.println(melody1[i]);
    tone(PASSIVE_BUZZER, melody1[i], 400);
    delay(500);
  }
  noTone(PASSIVE_BUZZER);
  
  delay(500);
  
  Serial.println("   Playing descending scale...");
  for(int i = 0; i < 8; i++) {
    tone(PASSIVE_BUZZER, melody2[i], 400);
    delay(500);
  }
  noTone(PASSIVE_BUZZER);
}

// Test 3: Play Twinkle Twinkle Little Star
void playTwinkleStar() {
  int noteDurations[] = {4, 4, 4, 4, 4, 4, 2, 4, 4, 4, 4, 4, 4, 2};
  
  for(int i = 0; i < 14; i++) {
    int noteDuration = 1000 / noteDurations[i];
    tone(PASSIVE_BUZZER, twinkleStar[i], noteDuration);
    
    int pauseBetweenNotes = noteDuration * 1.30;
    delay(pauseBetweenNotes);
    noTone(PASSIVE_BUZZER);
  }
}

// Test 4: Siren effect
void sirenEffect() {
  Serial.println("   Creating siren effect...");
  for(int cycle = 0; cycle < 5; cycle++) {
    // Rising siren
    for(int freq = 400; freq <= 1000; freq += 20) {
      tone(PASSIVE_BUZZER, freq, 50);
      delay(50);
    }
    // Falling siren
    for(int freq = 1000; freq >= 400; freq -= 20) {
      tone(PASSIVE_BUZZER, freq, 50);
      delay(50);
    }
  }
  noTone(PASSIVE_BUZZER);
}

// Test 5: Various beep patterns
void beepPatterns() {
  Serial.println("   Pattern 1: Short beeps");
  for(int i = 0; i < 5; i++) {
    tone(PASSIVE_BUZZER, 1000, 200);
    delay(400);
  }
  
  delay(1000);
  
  Serial.println("   Pattern 2: Long beeps");
  for(int i = 0; i < 3; i++) {
    tone(PASSIVE_BUZZER, 800, 800);
    delay(1200);
  }
  
  delay(1000);
  
  Serial.println("   Pattern 3: Morse code SOS");
  // S (three short)
  for(int i = 0; i < 3; i++) {
    tone(PASSIVE_BUZZER, 1500, 200);
    delay(300);
  }
  delay(500);
  
  // O (three long)
  for(int i = 0; i < 3; i++) {
    tone(PASSIVE_BUZZER, 1500, 600);
    delay(700);
  }
  delay(500);
  
  // S (three short)
  for(int i = 0; i < 3; i++) {
    tone(PASSIVE_BUZZER, 1500, 200);
    delay(300);
  }
  
  noTone(PASSIVE_BUZZER);
}

// Test 6: Different alarm sounds
void alarmSounds() {
  Serial.println("   Alarm 1: Fast beeping");
  for(int i = 0; i < 10; i++) {
    tone(PASSIVE_BUZZER, 2000, 100);
    delay(150);
  }
  
  delay(1000);
  
  Serial.println("   Alarm 2: Warble effect");
  for(int i = 0; i < 20; i++) {
    tone(PASSIVE_BUZZER, (i % 2 == 0) ? 800 : 1200, 200);
    delay(250);
  }
  
  delay(1000);
  
  Serial.println("   Alarm 3: Chirping");
  for(int i = 0; i < 8; i++) {
    for(int freq = 2000; freq >= 1000; freq -= 100) {
      tone(PASSIVE_BUZZER, freq, 30);
      delay(30);
    }
    delay(300);
  }
  
  noTone(PASSIVE_BUZZER);
}