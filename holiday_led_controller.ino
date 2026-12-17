const int PIN_CH1 = 3;
const int PIN_CH2 = 5;
const int PIN_BTN = 2;
const int PIN_LDR = A0;

int pragMrak = 150;
int pragDan  = 700;

const unsigned long TRAJANJE_RADA_MS = 8UL * 60UL * 60UL * 1000UL;
const unsigned long VRIJEME_POTVRDE_MS = 2500;
const unsigned long TRAJANJE_AUTO_KORAKA_MS = 14000;
const unsigned long DEBOUNCE_MS = 60;

bool ciklusAktivan     = false;
bool vecRadiloVeceras = false;

bool cekamPromjenu     = false;
bool ciljMrak          = false;
bool ciljDan           = false;
unsigned long pocetakCekanjaMs = 0;
unsigned long pocetakRadaMs    = 0;

int izabraniMod = 0;
const int UKUPNO_MODOVA = 8;

int autoEfekat = 1;
unsigned long pocetakAutoEfektaMs = 0;
unsigned long zadnjiKorakMs = 0;

int zadnjeOcitanjeDugmeta = HIGH;
int stabilnoStanjeDugmeta = HIGH;
unsigned long zadnjaPromjenaDugmetaMs = 0;

int korakAnimacije = 0;
int sjajTalasa = 0;
int smjerTalasa = 1;
bool stanjeKanalA = true;

void resetujAnimaciju(unsigned long sada) {
  korakAnimacije = 0;
  sjajTalasa = 0;
  smjerTalasa = 1;
  stanjeKanalA = true;
  zadnjiKorakMs = sada;
}

void postaviMod(int noviMod, unsigned long sada) {
  izabraniMod = noviMod % UKUPNO_MODOVA;
  autoEfekat = 1;
  pocetakAutoEfektaMs = sada;
  resetujAnimaciju(sada);
}

void sljedeciModDugmetom(unsigned long sada) {
  postaviMod((izabraniMod + 1) % UKUPNO_MODOVA, sada);
}

int ocitajLdr() {
  long zbir = 0;
  const int uzoraka = 8;
  for (int i = 0; i < uzoraka; i++) {
    zbir += analogRead(PIN_LDR);
  }
  return (int)(zbir / uzoraka);
}

void ugasiObaKanala() {
  analogWrite(PIN_CH1, 0);
  analogWrite(PIN_CH2, 0);
}

void provjeriDugme(unsigned long sada) {
  int ocitanje = digitalRead(PIN_BTN);

  if (ocitanje != zadnjeOcitanjeDugmeta) {
    zadnjaPromjenaDugmetaMs = sada;
    zadnjeOcitanjeDugmeta = ocitanje;
  }

  if ((sada - zadnjaPromjenaDugmetaMs) >= DEBOUNCE_MS) {
    if (ocitanje != stabilnoStanjeDugmeta) {
      stabilnoStanjeDugmeta = ocitanje;

      if (stabilnoStanjeDugmeta == LOW) {
        sljedeciModDugmetom(sada);
      }
    }
  }
}

void osvjeziTajmerISenzor(unsigned long sada) {
  int ocitanje = ocitajLdr();

  if (ciklusAktivan) {
    if ((sada - pocetakRadaMs) >= TRAJANJE_RADA_MS) {
      ciklusAktivan = false;
      vecRadiloVeceras = true;
      ugasiObaKanala();
    }
  }

  if (vecRadiloVeceras) {
    if (ocitanje >= pragDan) {
      if (!cekamPromjenu || !ciljDan) {
        cekamPromjenu = true;
        ciljDan = true;
        ciljMrak = false;
        pocetakCekanjaMs = sada;
      } else if ((sada - pocetakCekanjaMs) >= VRIJEME_POTVRDE_MS) {
        vecRadiloVeceras = false;
        cekamPromjenu = false;
        ciljDan = false;
      }
    } else if (ciljDan) {
      cekamPromjenu = false;
      ciljDan = false;
    }
    return;
  }

  if (!ciklusAktivan) {
    if (ocitanje <= pragMrak) {
      if (!cekamPromjenu || !ciljMrak) {
        cekamPromjenu = true;
        ciljMrak = true;
        ciljDan = false;
        pocetakCekanjaMs = sada;
      } else if ((sada - pocetakCekanjaMs) >= VRIJEME_POTVRDE_MS) {
        ciklusAktivan = true;
        pocetakRadaMs = sada;
        cekamPromjenu = false;
        ciljMrak = false;
        postaviMod(0, sada);
      }
    } else if (ciljMrak) {
      cekamPromjenu = false;
      ciljMrak = false;
    }
  }
}

void izvrsiPojedinacniEfekat(int efekat, unsigned long sada) {
  switch (efekat) {
    case 1: {
      const unsigned long interval = 550;
      if (sada - zadnjiKorakMs >= interval) {
        zadnjiKorakMs = sada;
        stanjeKanalA = !stanjeKanalA;
        analogWrite(PIN_CH1, stanjeKanalA ? 255 : 0);
        analogWrite(PIN_CH2, stanjeKanalA ? 0 : 255);
      }
      break;
    }

    case 2: {
      const unsigned long interval = 160;
      if (sada - zadnjiKorakMs >= interval) {
        zadnjiKorakMs = sada;
        korakAnimacije = (korakAnimacije + 1) % 8;

        int ch1 = (korakAnimacije == 0 || korakAnimacije == 2) ? 255 : 0;
        int ch2 = (korakAnimacije == 4 || korakAnimacije == 6) ? 255 : 0;

        analogWrite(PIN_CH1, ch1);
        analogWrite(PIN_CH2, ch2);
      }
      break;
    }

    case 3: {
      const unsigned long interval = 22;
      if (sada - zadnjiKorakMs >= interval) {
        zadnjiKorakMs = sada;
        sjajTalasa += smjerTalasa * 4;
        if (sjajTalasa >= 255) {
          sjajTalasa = 255;
          smjerTalasa = -1;
        } else if (sjajTalasa <= 0) {
          sjajTalasa = 0;
          smjerTalasa = 1;
        }
        analogWrite(PIN_CH1, sjajTalasa);
        analogWrite(PIN_CH2, 255 - sjajTalasa);
      }
      break;
    }

    case 4: {
      const unsigned long interval = 270;
      if (sada - zadnjiKorakMs >= interval) {
        zadnjiKorakMs = sada;
        stanjeKanalA = !stanjeKanalA;
        analogWrite(PIN_CH1, stanjeKanalA ? 255 : 0);
        analogWrite(PIN_CH2, stanjeKanalA ? 0 : 255);
      }
      break;
    }

    case 5: {
      const unsigned long interval = 25;
      if (sada - zadnjiKorakMs >= interval) {
        zadnjiKorakMs = sada;
        sjajTalasa += smjerTalasa * 5;
        if (sjajTalasa >= 255) {
          sjajTalasa = 255;
          smjerTalasa = -1;
        } else if (sjajTalasa <= 0) {
          sjajTalasa = 0;
          smjerTalasa = 1;
        }
        analogWrite(PIN_CH1, sjajTalasa);
        analogWrite(PIN_CH2, 255 - sjajTalasa);
      }
      break;
    }

    case 6: {
      const unsigned long interval = 260;
      if (sada - zadnjiKorakMs >= interval) {
        zadnjiKorakMs = sada;
        korakAnimacije = (korakAnimacije + 1) % 4;

        int ch1 = (korakAnimacije == 0 || korakAnimacije == 1 || korakAnimacije == 3) ? 255 : 0;
        int ch2 = (korakAnimacije == 1 || korakAnimacije == 2 || korakAnimacije == 3) ? 255 : 0;

        analogWrite(PIN_CH1, ch1);
        analogWrite(PIN_CH2, ch2);
      }
      break;
    }

    case 7:
    default: {
      analogWrite(PIN_CH1, 255);
      analogWrite(PIN_CH2, 255);
      break;
    }
  }
}

void setup() {
  pinMode(PIN_CH1, OUTPUT);
  pinMode(PIN_CH2, OUTPUT);
  pinMode(PIN_LDR, INPUT);
  pinMode(PIN_BTN, INPUT_PULLUP);

  ugasiObaKanala();

  unsigned long sada = millis();
  int pocetno = ocitajLdr();

  if (pocetno <= pragMrak) {
    ciklusAktivan = true;
    vecRadiloVeceras = false;
    pocetakRadaMs = sada;
    postaviMod(0, sada);
  }
}

void loop() {
  unsigned long sada = millis();

  provjeriDugme(sada);
  osvjeziTajmerISenzor(sada);

  if (!ciklusAktivan) {
    ugasiObaKanala();
    return;
  }

  if (izabraniMod == 0) {
    if ((sada - pocetakAutoEfektaMs) >= TRAJANJE_AUTO_KORAKA_MS) {
      pocetakAutoEfektaMs = sada;
      autoEfekat++;
      if (autoEfekat > 7) {
        autoEfekat = 1;
      }
      resetujAnimaciju(sada);
    }
    izvrsiPojedinacniEfekat(autoEfekat, sada);
  } else {
    izvrsiPojedinacniEfekat(izabraniMod, sada);
  }
}