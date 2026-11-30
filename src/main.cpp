#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_VS1053.h>
#include <SD.h>

// Pinos do Music Maker SHIELD (nao mudar)
#define SHIELD_RESET  -1   // reset (nao usado)
#define SHIELD_CS      7   // chip select do VS1053
#define SHIELD_DCS     6   // data/command select
#define CARDCS         4   // chip select do cartao SD
#define DREQ           3   // pedido de dados (interrupcao)

// Pino onde ligaste o fio azul do sensor
#define PINO_TOQUE     2

// Quantas musicas tens no cartao (track001 ... trackNNN)
#define NUM_MUSICAS    5

Adafruit_VS1053_FilePlayer musicPlayer =
  Adafruit_VS1053_FilePlayer(SHIELD_RESET, SHIELD_CS, SHIELD_DCS, DREQ, CARDCS);

int musicaAtual = 0;

// Lista os ficheiros do cartao no monitor serie
void printDirectory(File dir, int numTabs) {
  while (true) {
    File entry = dir.openNextFile();
    if (!entry) {
      break;
    }
    for (uint8_t i = 0; i < numTabs; i++) {
      Serial.print('\t');
    }
    Serial.print(entry.name());
    if (entry.isDirectory()) {
      Serial.println("/");
      printDirectory(entry, numTabs + 1);
    } else {
      Serial.print("\t\t");
      Serial.println(entry.size(), DEC);
    }
    entry.close();
  }
}

// Escolhe uma musica ao calhas (diferente da atual) e toca-a
void tocarMusicaAleatoria() {
  int nova;
  do {
    nova = random(1, NUM_MUSICAS + 1);
  } while (nova == musicaAtual && NUM_MUSICAS > 1);
  musicaAtual = nova;

  char nome[20];
  sprintf(nome, "/track%03d.mp3", nova);

  Serial.print(F("A tocar: "));
  Serial.println(nome);

  musicPlayer.stopPlaying();
  musicPlayer.startPlayingFile(nome);
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("Music Maker + sensor de toque"));

  pinMode(PINO_TOQUE, INPUT_PULLUP);

  // Faz o random() dar resultados diferentes de cada vez
  randomSeed(analogRead(A0));

  if (!musicPlayer.begin()) {
    Serial.println(F("VS1053 nao encontrado. Verifica o shield."));
    while (1);
  }
  Serial.println(F("VS1053 encontrado"));

  if (!SD.begin(CARDCS)) {
    Serial.println(F("Cartao SD nao encontrado ou com erro"));
    while (1);
  }
  Serial.println(F("Cartao SD OK. Ficheiros:"));
  printDirectory(SD.open("/"), 0);

  // Volume: 0 = maximo, numeros maiores = mais baixo
  musicPlayer.setVolume(20, 20);

  // Toca em segundo plano usando a interrupcao do DREQ
  musicPlayer.useInterrupt(VS1053_FILEPLAYER_PIN_INT);

  Serial.println(F("Pronto! Poe o dedo no sensor."));
  tocarMusicaAleatoria();
}

void loop() {
  // O sensor poe o pino em LOW quando sente um dedo
  if (digitalRead(PINO_TOQUE) == LOW) {
    tocarMusicaAleatoria();

    // Espera que tires o dedo, para nao trocar varias vezes seguidas
    while (digitalRead(PINO_TOQUE) == LOW) {
      delay(20);
    }
    delay(200);
  }

  // Se a musica acabar sozinha, toca outra
  if (musicPlayer.stopped()) {
    tocarMusicaAleatoria();
  }

  // Comandos pelo monitor serie: 's' para parar, 'p' para pausar/retomar
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 's') {
      musicPlayer.stopPlaying();
    }
    if (c == 'p') {
      if (!musicPlayer.paused()) {
        Serial.println(F("Pausado"));
        musicPlayer.pausePlaying(true);
      } else {
        Serial.println(F("Retomado"));
        musicPlayer.pausePlaying(false);
      }
    }
  }

  delay(50);
}