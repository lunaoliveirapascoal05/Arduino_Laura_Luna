#include <Arduino.h>
#include <SD.h>
#include <EEPROM.h>
#include <SoftwareSerial.h>
#include <Adafruit_VS1053.h>
#include <Adafruit_Fingerprint.h>

Adafruit_VS1053_FilePlayer player(-1, 7, 6, 3, 4);  // pinos do shield
SoftwareSerial sensorSerial(2, 5);                  // leitor: TX->2, RX->5
Adafruit_Fingerprint finger(&sensorSerial);

void setup() {
  randomSeed(analogRead(A0));                       // sorteio diferente de cada vez
  player.begin();
  SD.begin(4);                                      // cartão SD
  player.setVolume(10, 10);                         // volume (menor = mais alto)
  player.useInterrupt(VS1053_FILEPLAYER_PIN_INT);
  finger.begin(57600);
}

void loop() {
  uint8_t g = finger.getImage();                    // lê o leitor

  // A tocar: pára quando o dedo sai
  if (player.playingMusic) {
    if (g == FINGERPRINT_NOFINGER) player.stopPlaying();
    return;
  }

  // Parado: espera um dedo
  if (g != FINGERPRINT_OK || finger.image2Tz(1) != FINGERPRINT_OK) return;

  int id;
  if (finger.fingerSearch() == FINGERPRINT_OK) {
    id = finger.fingerID;                           // dedo conhecido
  } else {                                          // dedo novo: regista sozinho
    id = EEPROM.read(0);                            // próximo número a usar
    if (id < 1 || id > 15) id = 1;
    finger.image2Tz(2);
    finger.createModel();
    finger.storeModel(id);                          // se o número já existe, substitui o mais antigo
    EEPROM.update(0, id % 15 + 1);                  // próximo número (1 a 15, em círculo)
    EEPROM.update(id, 0);                           // música nova para este número
  }

  int song = EEPROM.read(id);                       // música deste dedo
  if (song < 1 || song > 15) {                      // sem música: sorteia e guarda
    song = random(1, 16);
    EEPROM.update(id, song);
  }

  char file[16];
  sprintf(file, "/track%03d.mp3", song);            // ex.: /track007.mp3
  player.startPlayingFile(file);
}