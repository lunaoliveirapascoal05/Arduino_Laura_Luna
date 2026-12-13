#include <Arduino.h>
#include <SD.h>
#include <EEPROM.h>
#include <SoftwareSerial.h>
#include <Adafruit_VS1053.h>
#include <Adafruit_Fingerprint.h>

// número dos pinos do shield
Adafruit_VS1053_FilePlayer player(-1, 7, 6, 3, 4);
// leitor: TX->2, RX->5 ligações dos pinos amarelo no 2 e braco no 5
SoftwareSerial sensorSerial(2, 5);
Adafruit_Fingerprint finger(&sensorSerial);

void setup() {
// aplicação do random nas músicas (sorteio)
  player.begin();
  randomSeed(analogRead(A0));
// cartão SD
  SD.begin(4);
// volume das músicas
  player.setVolume(10, 10);
  player.useInterrupt(VS1053_FILEPLAYER_PIN_INT);
  finger.begin(57600);
}

void loop() {
// lê o leitor
  uint8_t g = finger.getImage();

// Ele toca quando um dedo é posicionado no leitor de impressões digitais, e para quando o dedo é retirado
  if (player.playingMusic) {
    if (g == FINGERPRINT_NOFINGER) player.stopPlaying();
    return;
  }

// Fica parado (sem tocar música) á espera de um dedo
  if (g != FINGERPRINT_OK || finger.image2Tz(1) != FINGERPRINT_OK) return;

  int id;
  if (finger.fingerSearch() == FINGERPRINT_OK) {
// dedo previamente reconhecido
    id = finger.fingerID;
  } else {
// dedo novo: regista
    id = EEPROM.read(0);
// próximo número de música a usar ex track007.mp3 (7)
    if (id < 1 || id > 15) id = 1;
    finger.image2Tz(2);
    finger.createModel();
    finger.storeModel(id);
// se o número já existe, substitui o mais antigo
// próximo número (1 a 15, em loop)
    EEPROM.update(0, id % 15 + 1);  
// música nova para este número
  }                
    EEPROM.update(id, 0);
// música deste dedo
  int song = EEPROM.read(id);
// sem música: sorteia e guarda
  if (song < 1 || song > 15) {
    song = random(1, 16);
    EEPROM.update(id, song);
  }

  char file[16];
// ex.: /track007.mp3
  sprintf(file, "/track%03d.mp3", song);
  player.startPlayingFile(file);
}