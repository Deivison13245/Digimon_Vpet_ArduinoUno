// ════════════════════════════════════════════════════════════════════════════
//  DIGIMON V-PET — Arduino UNO R3 + LCD 16x2 I2C + 1 Buzzer passivo
//  Versão 3.5 — 1 buzzer passivo (D7)
//
//  CONEXÕES LCD I2C (4 fios):
//    GND → GND | VCC → 5V | SDA → A4 | SCL → A5
//
//  CONEXÃO BUZZER PASSIVO:
//    Pino + do buzzer → D7 do Arduino
//    Pino – do buzzer → GND
//    (opcional: resistor 100Ω em série para reduzir volume)
//    ATENÇÃO: use buzzer PASSIVO — o ativo não funciona com tone()
//
//  BOTÕES (INPUT_PULLUP — conectar ao GND):
//    ESQ = D8  |  DIR = D9  |  OK = D10
//
//  BIBLIOTECA NECESSÁRIA: LiquidCrystal_I2C
//    Arduino IDE → Gerenciar Bibliotecas → buscar "LiquidCrystal I2C"
//    Instalar: "LiquidCrystal I2C" por Frank de Brabander
// ════════════════════════════════════════════════════════════════════════════

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ── Pinos ────────────────────────────────────────────────────────────────────
const int botaoEsq = 8;
const int botaoDir = 9;
const int botaoOk  = 10;
const int BUZZER   = 7;   // buzzer passivo

// ── Status ───────────────────────────────────────────────────────────────────
int fome        = 50;
int felicidade  = 50;
int treino      = 0;
int menu        = 0;
int estagio     = 0;
int linhaCrianca= 0;
int tipoEvo     = -1;

unsigned long tempoAnterior = 0;
unsigned long tempoAnimacao = 0;
bool frameAnim  = false;
bool estaVivo   = true;
bool podeEvolir = false;

// ════════════════════════════════════════════════════════════════════════════
//  NOTAS (Hz)
// ════════════════════════════════════════════════════════════════════════════
#define C3  131
#define E3  165
#define F3  175
#define G3  196
#define A3  220
#define B3  247
#define C4  262
#define D4  294
#define E4  330
#define F4  349
#define G4  392
#define A4  440
#define B4  494
#define C5  523
#define D5  587
#define E5  659
#define G5  784
#define A5  880
#define C6  1047

// ════════════════════════════════════════════════════════════════════════════
//  SONS — buzzer passivo em D7
// ════════════════════════════════════════════════════════════════════════════

// ── Comer: 3 "nom nom" rítmicos ──────────────────────────────────────────────
void somComer() {
  tone(BUZZER, G4,  80); delay(120);
  tone(BUZZER, E4,  80); delay(120);
  tone(BUZZER, G4, 100); delay(130);
  noTone(BUZZER);
}

// ── Brincar acerto: escala alegre ascendente ─────────────────────────────────
void somBrincarAcerto() {
  tone(BUZZER, C5,  80); delay(100);
  tone(BUZZER, E5,  80); delay(100);
  tone(BUZZER, G5,  80); delay(100);
  tone(BUZZER, C6, 180); delay(210);
  noTone(BUZZER);
}

// ── Brincar erro: descida triste ─────────────────────────────────────────────
void somBrincarErro() {
  tone(BUZZER, E5, 100); delay(130);
  tone(BUZZER, C5, 100); delay(130);
  tone(BUZZER, A4, 200); delay(230);
  noTone(BUZZER);
}

// ── Treinar acerto: jingle energético ────────────────────────────────────────
void somTreinarAcerto() {
  tone(BUZZER, E5,  70); delay(90);
  tone(BUZZER, E5,  70); delay(90);
  tone(BUZZER, G5, 150); delay(180);
  noTone(BUZZER);
}

// ── Treinar erro/timeout: dois tons graves ───────────────────────────────────
void somTreinarErro() {
  tone(BUZZER, E4, 120); delay(150);
  tone(BUZZER, C4, 220); delay(250);
  noTone(BUZZER);
}

// ── Evolução: Brave Heart (melodia principal) ────────────────────────────────
//  Motivo: G→A→B→D→E  (refrão de "Brave Heart" — Digimon Adventure)
void somEvoluir() {
  // Intro ascendente
  tone(BUZZER, G4, 110); delay(140);
  tone(BUZZER, A4, 110); delay(140);
  tone(BUZZER, B4, 110); delay(140);
  tone(BUZZER, D5, 150); delay(180);
  noTone(BUZZER); delay(130);

  // Motivo principal — "Brave Heart"
  tone(BUZZER, G4, 130); delay(160);
  tone(BUZZER, A4, 130); delay(160);
  tone(BUZZER, B4, 190); delay(220);

  tone(BUZZER, D5, 130); delay(160);
  tone(BUZZER, E5, 130); delay(160);
  tone(BUZZER, D5, 160); delay(190);

  tone(BUZZER, B4, 130); delay(160);
  tone(BUZZER, A4, 130); delay(160);
  tone(BUZZER, G4, 210); delay(250);

  // Segunda frase — subida para o clímax
  tone(BUZZER, A4, 110); delay(140);
  tone(BUZZER, B4, 110); delay(140);
  tone(BUZZER, D5, 110); delay(140);
  tone(BUZZER, E5, 110); delay(140);

  // Clímax final — G5 sustentado
  tone(BUZZER, G5, 170); delay(200);
  tone(BUZZER, G5, 170); delay(200);
  tone(BUZZER, G5, 360); delay(400);
  noTone(BUZZER);
}

// ── Morte: marcha fúnebre lenta ───────────────────────────────────────────────
void somMorte() {
  tone(BUZZER, A4, 200); delay(270);
  tone(BUZZER, G4, 200); delay(270);
  tone(BUZZER, F4, 200); delay(270);
  tone(BUZZER, E4, 200); delay(270);
  noTone(BUZZER); delay(180);
  tone(BUZZER, A3, 450); delay(500);
  noTone(BUZZER);
}

// ════════════════════════════════════════════════════════════════════════════
//  SPRITES LCD 5x8 — v3 ROSTO
// ════════════════════════════════════════════════════════════════════════════

byte k_L[8]  = { B01000, B11111, B10111, B11111, B11111, B01111, B00111, B00000 };
byte k_R[8]  = { B00010, B11111, B11101, B11111, B11111, B11110, B11100, B00000 };
byte k_L2[8] = { B10000, B11111, B10111, B11111, B11111, B01111, B00111, B00000 };
byte k_R2[8] = { B00001, B11111, B11101, B11111, B11111, B11110, B11100, B00000 };
byte k_Lc[8] = { B01000, B11111, B10111, B11111, B11000, B11111, B01111, B00111 };
byte k_Rc[8] = { B00010, B11111, B11101, B11111, B00011, B11111, B11110, B11100 };

byte a_L[8]  = { B01110, B11111, B10111, B10111, B11000, B11111, B01110, B00000 };
byte a_R[8]  = { B01110, B11111, B11111, B11111, B00000, B11111, B01110, B00000 };
byte a_L2[8] = { B01110, B11111, B10111, B10111, B10000, B11111, B01110, B00000 };
byte a_R2[8] = { B01110, B11111, B11111, B11111, B00000, B11111, B01110, B00000 };
byte a_Lc[8] = { B01110, B11111, B10111, B10111, B11000, B11000, B11111, B01110 };
byte a_Rc[8] = { B01110, B11111, B11111, B11111, B00000, B00011, B11111, B01110 };

byte gb_L[8]  = { B10110, B11111, B11111, B11011, B11111, B01110, B00000, B00000 };
byte gb_R[8]  = { B01101, B11111, B11111, B11011, B11111, B01110, B00000, B00000 };
byte gb_L2[8] = { B10000, B10110, B11111, B11011, B11111, B01110, B00000, B00000 };
byte gb_R2[8] = { B00001, B01101, B11111, B11011, B11111, B01110, B00000, B00000 };
byte gb_Lc[8] = { B10110, B11111, B11111, B11011, B11000, B11111, B01110, B00000 };
byte gb_Rc[8] = { B01101, B11111, B11111, B11011, B00011, B11111, B01110, B00000 };

byte g_L[8]  = { B10110, B11011, B11111, B10111, B11111, B11111, B01110, B00000 };
byte g_R[8]  = { B01101, B11011, B11111, B11101, B11111, B11111, B01110, B00000 };
byte g_L2[8] = { B10110, B11011, B11111, B10111, B11111, B11111, B11000, B00000 };
byte g_R2[8] = { B01101, B11011, B11111, B11101, B11111, B11111, B00011, B00000 };
byte g_Lc[8] = { B10110, B11011, B11111, B10111, B11000, B11111, B01110, B00000 };
byte g_Rc[8] = { B01101, B11011, B11111, B11101, B00011, B11111, B01110, B00000 };

byte sk_L[8]  = { B01110, B10001, B10001, B11011, B11011, B11111, B10101, B00000 };
byte sk_R[8]  = { B01110, B10001, B10001, B11011, B11011, B11111, B10101, B00000 };
byte sk_L2[8] = { B01110, B10001, B10001, B11011, B11011, B11111, B10101, B00000 };
byte sk_R2[8] = { B01110, B10001, B10001, B11011, B11011, B11111, B10101, B00000 };
byte sk_Lc[8] = { B01110, B10001, B10001, B11011, B11011, B11000, B11111, B10101 };
byte sk_Rc[8] = { B01110, B10001, B10001, B11011, B11011, B00011, B11111, B10101 };

byte gr_L[8]  = { B10000, B11000, B11111, B10111, B11100, B11111, B01110, B00000 };
byte gr_R[8]  = { B00001, B00011, B11111, B11101, B00111, B11111, B01110, B00000 };
byte gr_L2[8] = { B10000, B11000, B11111, B10111, B11110, B11111, B01110, B00000 };
byte gr_R2[8] = { B00001, B00011, B11111, B11101, B01111, B11111, B01110, B00000 };
byte gr_Lc[8] = { B10000, B11000, B11111, B10111, B11000, B11000, B11111, B01110 };
byte gr_Rc[8] = { B00001, B00011, B11111, B11101, B00011, B00011, B11111, B01110 };

byte as_L[8]  = { B10000, B11000, B01100, B01111, B11011, B11111, B01110, B00000 };
byte as_R[8]  = { B00001, B00011, B00110, B11110, B11011, B11111, B01110, B00000 };
byte as_L2[8] = { B10000, B11000, B01100, B01111, B11011, B11111, B01110, B00000 };
byte as_R2[8] = { B00001, B00011, B00110, B11110, B11011, B11111, B01110, B00000 };
byte as_Lc[8] = { B10000, B11000, B01100, B01111, B11000, B11111, B01110, B00000 };
byte as_Rc[8] = { B00001, B00011, B00110, B11110, B00011, B11111, B01110, B00000 };

byte icone_feed[8]  = { B10100, B10100, B10100, B11100, B01100, B01010, B00110, B00000 };
byte icone_happy[8] = { B00000, B01010, B11111, B11111, B01110, B00100, B00000, B00000 };
byte icone_train[8] = { B01110, B10001, B00011, B00110, B00100, B00000, B00100, B00000 };
byte icone_evo[8]   = { B00100, B00100, B11111, B01110, B11111, B00100, B00100, B00000 };

// ════════════════════════════════════════════════════════════════════════════
//  SPRITES — carregamento
// ════════════════════════════════════════════════════════════════════════════
void carregarSprites(int frame) {
  if (estagio == 0) {
    if (frame == 0) { lcd.createChar(0, k_L);  lcd.createChar(1, k_R);  }
    if (frame == 1) { lcd.createChar(0, k_L2); lcd.createChar(1, k_R2); }
    if (frame == 2) { lcd.createChar(0, k_Lc); lcd.createChar(1, k_Rc); }
  } else if (estagio == 1 && linhaCrianca == 0) {
    if (frame == 0) { lcd.createChar(0, a_L);  lcd.createChar(1, a_R);  }
    if (frame == 1) { lcd.createChar(0, a_L2); lcd.createChar(1, a_R2); }
    if (frame == 2) { lcd.createChar(0, a_Lc); lcd.createChar(1, a_Rc); }
  } else if (estagio == 1 && linhaCrianca == 1) {
    if (frame == 0) { lcd.createChar(0, gb_L);  lcd.createChar(1, gb_R);  }
    if (frame == 1) { lcd.createChar(0, gb_L2); lcd.createChar(1, gb_R2); }
    if (frame == 2) { lcd.createChar(0, gb_Lc); lcd.createChar(1, gb_Rc); }
  } else if (estagio == 2 && tipoEvo == 0) {
    if (frame == 0) { lcd.createChar(0, g_L);  lcd.createChar(1, g_R);  }
    if (frame == 1) { lcd.createChar(0, g_L2); lcd.createChar(1, g_R2); }
    if (frame == 2) { lcd.createChar(0, g_Lc); lcd.createChar(1, g_Rc); }
  } else if (estagio == 2 && tipoEvo == 1) {
    if (frame == 0) { lcd.createChar(0, sk_L);  lcd.createChar(1, sk_R);  }
    if (frame == 1) { lcd.createChar(0, sk_L2); lcd.createChar(1, sk_R2); }
    if (frame == 2) { lcd.createChar(0, sk_Lc); lcd.createChar(1, sk_Rc); }
  } else if (estagio == 2 && tipoEvo == 2) {
    if (frame == 0) { lcd.createChar(0, gr_L);  lcd.createChar(1, gr_R);  }
    if (frame == 1) { lcd.createChar(0, gr_L2); lcd.createChar(1, gr_R2); }
    if (frame == 2) { lcd.createChar(0, gr_Lc); lcd.createChar(1, gr_Rc); }
  } else if (estagio == 2 && tipoEvo == 3) {
    if (frame == 0) { lcd.createChar(0, as_L);  lcd.createChar(1, as_R);  }
    if (frame == 1) { lcd.createChar(0, as_L2); lcd.createChar(1, as_R2); }
    if (frame == 2) { lcd.createChar(0, as_Lc); lcd.createChar(1, as_Rc); }
  }
}

// ════════════════════════════════════════════════════════════════════════════
//  SETUP
// ════════════════════════════════════════════════════════════════════════════
void setup() {
  lcd.init();
  lcd.backlight();
  lcd.createChar(2, icone_feed);
  lcd.createChar(3, icone_happy);
  lcd.createChar(4, icone_train);
  lcd.createChar(5, icone_evo);
  carregarSprites(0);

  pinMode(botaoEsq, INPUT_PULLUP);
  pinMode(botaoDir, INPUT_PULLUP);
  pinMode(botaoOk,  INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  noTone(BUZZER);

  tela();
}

// ════════════════════════════════════════════════════════════════════════════
//  LOOP
// ════════════════════════════════════════════════════════════════════════════
void loop() {
  if (!estaVivo) return;
  animarPasseio();
  atualizarStatus();
  lerBotoes();
}

// ════════════════════════════════════════════════════════════════════════════
//  TELA PRINCIPAL
// ════════════════════════════════════════════════════════════════════════════
void tela() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.write(byte(0));
  lcd.setCursor(1, 0); lcd.write(byte(1));

  lcd.setCursor(3, 0); lcd.print("F");
  if (fome < 10) lcd.print("0");
  lcd.print(fome);

  lcd.setCursor(0, 1); lcd.print("T");
  if (treino < 10) lcd.print("0");
  lcd.print(treino);

  lcd.setCursor(4, 1); lcd.print("H");
  if (felicidade < 10) lcd.print("0");
  lcd.print(felicidade);

  lcd.setCursor(7, 0); lcd.print("|");
  lcd.setCursor(7, 1); lcd.print("|");

  lcd.setCursor(9,  0); lcd.write(byte(2));
  lcd.setCursor(11, 0); lcd.write(byte(3));
  lcd.setCursor(13, 0); lcd.write(byte(4));
  lcd.setCursor(15, 0);
  if (podeEvolir) lcd.write(byte(5));
  else            lcd.print("-");

  lcd.setCursor(9,  1); lcd.print(menu == 0 ? char(0x7E) : ' ');
  lcd.setCursor(11, 1); lcd.print(menu == 1 ? char(0x7E) : ' ');
  lcd.setCursor(13, 1); lcd.print(menu == 2 ? char(0x7E) : ' ');
  lcd.setCursor(15, 1); lcd.print(menu == 3 ? char(0x7E) : ' ');
}

// ════════════════════════════════════════════════════════════════════════════
//  ANIMAÇÃO PASSIVA
// ════════════════════════════════════════════════════════════════════════════
void animarPasseio() {
  if (millis() - tempoAnimacao < 500) return;
  tempoAnimacao = millis();
  frameAnim = !frameAnim;
  carregarSprites(frameAnim ? 1 : 0);
  lcd.setCursor(0, 0); lcd.write(byte(0));
  lcd.setCursor(1, 0); lcd.write(byte(1));
}

// ════════════════════════════════════════════════════════════════════════════
//  ATUALIZAÇÃO DE STATUS
// ════════════════════════════════════════════════════════════════════════════
void atualizarStatus() {
  if (millis() - tempoAnterior < 5000) return;
  tempoAnterior = millis();

  fome       += 2;  if (fome       > 100) fome       = 100;
  felicidade -= 1;  if (felicidade <   0) felicidade = 0;
  treino     -= 1;  if (treino     <   0) treino     = 0;

  if (fome >= 100 && felicidade <= 0) {
    estaVivo = false;
    animacaoMorte();
    return;
  }

  if (estagio == 0)
    podeEvolir = (fome <= 50 && (felicidade >= 40 || treino >= 40));
  else if (estagio == 1)
    podeEvolir = (fome <= 40 && (felicidade >= 60 || treino >= 60));
  else
    podeEvolir = false;

  tela();
}

// ════════════════════════════════════════════════════════════════════════════
//  BOTÕES
// ════════════════════════════════════════════════════════════════════════════
void lerBotoes() {
  if (digitalRead(botaoEsq) == LOW) { menu = (menu - 1 + 4) % 4; tela(); delay(200); }
  if (digitalRead(botaoDir) == LOW) { menu = (menu + 1) % 4;     tela(); delay(200); }
  if (digitalRead(botaoOk)  == LOW) { executarAcao(); carregarSprites(0); tela(); delay(200); }
}

// ════════════════════════════════════════════════════════════════════════════
//  AÇÕES DO MENU
// ════════════════════════════════════════════════════════════════════════════
void executarAcao() {
  switch (menu) {
    case 0:
      fome -= 20; if (fome < 0) fome = 0;
      somComer();
      animacaoComer();
      break;
    case 1:
      minijogoMemoria();
      break;
    case 2:
      minijogoTabuada();
      break;
    case 3:
      if (!podeEvolir) { telaNaoPodeEvoluir(); return; }
      if (estagio == 0) {
        int felK = felicidade, trK = treino;
        estagio = 1; podeEvolir = false; fome = 40; felicidade = 60; treino = 0;
        if (felK >= trK) { linhaCrianca = 0; telaEvolucao("-> AGUMON!", "<Felicidade>"); }
        else             { linhaCrianca = 1; telaEvolucao("-> GABUMON!", "<  Treino! >"); }
      } else if (estagio == 1) {
        int felA = felicidade, trA = treino;
        estagio = 2; podeEvolir = false; fome = 30; felicidade = 50; treino = 30;
        if (linhaCrianca == 0) {
          if (felA >= trA) { tipoEvo = 0; telaEvolucao("-> GREYMON!", "<Felicidade>"); }
          else             { tipoEvo = 1; telaEvolucao("->SKULLGREYMON", "<  Forca!  >"); }
        } else {
          if (felA >= trA) { tipoEvo = 2; telaEvolucao("->GARURUMON!", "<Felicidade>"); }
          else             { tipoEvo = 3; telaEvolucao("-> ASTAMON!", "<  Forca!  >"); }
        }
      }
      carregarSprites(0);
      break;
  }
}

// ════════════════════════════════════════════════════════════════════════════
//  ANIMAÇÕES
// ════════════════════════════════════════════════════════════════════════════
void animacaoComer() {
  carregarSprites(2);
  for (int i = 0; i < 3; i++) {
    lcd.setCursor(0, 0); lcd.write(byte(0)); lcd.setCursor(1, 0); lcd.write(byte(1));
    delay(220);
    carregarSprites(0);
    lcd.setCursor(0, 0); lcd.write(byte(0)); lcd.setCursor(1, 0); lcd.write(byte(1));
    delay(180);
    if (i < 2) carregarSprites(2);
  }
}

// ════════════════════════════════════════════════════════════════════════════
//  GERADOR PSEUDOALEATÓRIO
// ════════════════════════════════════════════════════════════════════════════
unsigned int semente = 0;
unsigned int aleatorio(unsigned int limite) {
  semente = semente * 1103515245UL + 12345;
  return (unsigned int)((semente >> 8) % limite);
}

// ════════════════════════════════════════════════════════════════════════════
//  MINI-JOGO: MEMÓRIA
// ════════════════════════════════════════════════════════════════════════════
void mostrarSimbolo(int s, bool aceso) {
  lcd.setCursor(4, 1);
  if (!aceso)    lcd.print("       ");
  else if (s==0) lcd.print("<<     ");
  else if (s==1) lcd.print("  ==   ");
  else           lcd.print("     >>");
}

void minijogoMemoria() {
  int tamanho = (estagio == 0) ? 2 : (estagio == 1) ? 3 : 4;
  int seq[4];
  for (int i = 0; i < tamanho; i++) seq[i] = (int)aleatorio(3);

  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("** MEMORIA! **");
  lcd.setCursor(0, 1); lcd.print("  Seq. de "); lcd.print(tamanho);
  delay(1500);

  lcd.clear();
  lcd.setCursor(0, 0); lcd.write(byte(0)); lcd.setCursor(1, 0); lcd.write(byte(1));
  lcd.setCursor(3, 0); lcd.print("Memorize!");

  for (int i = 0; i < tamanho; i++) {
    mostrarSimbolo(seq[i], true);  delay(700);
    mostrarSimbolo(seq[i], false); delay(200);
  }
  delay(400);

  lcd.clear();
  lcd.setCursor(0, 0); lcd.write(byte(0)); lcd.setCursor(1, 0); lcd.write(byte(1));
  lcd.setCursor(3, 0); lcd.print("Sua vez!");

  while (digitalRead(botaoEsq)==LOW||digitalRead(botaoDir)==LOW||digitalRead(botaoOk)==LOW) delay(10);

  bool acertou = true;
  for (int i = 0; i < tamanho; i++) {
    lcd.setCursor(13, 0); lcd.print(i+1); lcd.print("/"); lcd.print(tamanho);
    lcd.setCursor(0, 1); lcd.print("ESQ  OK   DIR   ");

    int pressionado = -1;
    unsigned long t0 = millis();
    while (pressionado == -1) {
      int seg = 6 - (int)((millis()-t0)/1000); if (seg<0) seg=0;
      lcd.setCursor(15, 1); lcd.print(seg);
      if (digitalRead(botaoEsq)==LOW) { pressionado=0; delay(50); }
      if (digitalRead(botaoOk) ==LOW) { pressionado=1; delay(50); }
      if (digitalRead(botaoDir)==LOW) { pressionado=2; delay(50); }
      if (millis()-t0 > 6000) { pressionado=-2; break; }
      delay(80);
    }
    mostrarSimbolo(pressionado>=0?pressionado:0, true); delay(250);
    mostrarSimbolo(pressionado>=0?pressionado:0, false);
    if (pressionado != seq[i]) { acertou = false; break; }
    while (digitalRead(botaoEsq)==LOW||digitalRead(botaoDir)==LOW||digitalRead(botaoOk)==LOW) delay(10);
  }

  lcd.clear();
  lcd.setCursor(0, 0); lcd.write(byte(0)); lcd.setCursor(1, 0); lcd.write(byte(1));
  if (acertou) {
    felicidade += 12; if (felicidade>100) felicidade=100;
    treino     += 2;  if (treino>100) treino=100;
    somBrincarAcerto();
    lcd.setCursor(3, 0); lcd.print("PERFEITO!");
    lcd.setCursor(0, 1); lcd.print("+12H +2T :)");
  } else {
    treino -= 3; if (treino<0) treino=0;
    somBrincarErro();
    lcd.setCursor(3, 0); lcd.print("ERROU...");
    lcd.setCursor(0, 1); lcd.print("Era:");
    for (int i=0; i<tamanho; i++) lcd.print(seq[i]==0?"<":seq[i]==1?"=":">");
  }
  delay(2000);
}

// ════════════════════════════════════════════════════════════════════════════
//  MINI-JOGO: CÁLCULO
// ════════════════════════════════════════════════════════════════════════════
int ultimasPerguntas[3] = {-1, -1, -1};

bool jaFoiPerguntado(int cod) {
  for (int i=0; i<3; i++) if (ultimasPerguntas[i]==cod) return true;
  return false;
}
void registrarPergunta(int cod) {
  ultimasPerguntas[0] = ultimasPerguntas[1];
  ultimasPerguntas[1] = ultimasPerguntas[2];
  ultimasPerguntas[2] = cod;
}

void minijogoTabuada() {
  semente = (unsigned int)(millis() & 0xFFFF) ^ (unsigned int)(millis() >> 7);
  int maxNum = (estagio==0)?5:(estagio==1)?10:12;
  int maxOp  = (estagio==0)?1:(estagio==1)?2:3;

  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("** CALCULO! **");
  lcd.setCursor(0, 1);
  if      (estagio==0) lcd.print("  +  x  (1-5) ");
  else if (estagio==1) lcd.print(" + - x  (1-10)");
  else                 lcd.print("+ - x / (1-12)");
  delay(1800);

  int acertos = 0;
  for (int q = 0; q < 3; q++) {
    int a, b, resp, op, cod;
    char opChar;
    int tent = 0;
    do {
      op = (int)aleatorio(maxOp+1); tent++;
      if (op==0) { a=(int)aleatorio(maxNum)+1; b=(int)aleatorio(maxNum)+1; resp=a+b; opChar='+'; }
      else if (op==1) { a=(int)aleatorio(maxNum-1)+2; b=(int)aleatorio(a-1)+1; resp=a-b; opChar='-'; }
      else if (op==2) { int mf=(estagio==1)?6:10; a=(int)aleatorio(mf)+1; b=(int)aleatorio(mf)+1; resp=a*b; opChar='x'; }
      else { int r=(int)aleatorio(maxNum/2)+2; b=(int)aleatorio(5)+2; a=r*b; resp=r; opChar='/'; }
      cod = a*1000 + b*10 + op;
    } while (jaFoiPerguntado(cod) && tent<15);
    registrarPergunta(cod);

    int d = (resp>10)?3:2;
    int e1, e2;
    do { e1=resp+((aleatorio(2)==0)?1:-1)*((int)aleatorio(d)+1); } while(e1<=0||e1==resp);
    do { e2=resp+((aleatorio(2)==0)?1:-1)*((int)aleatorio(d+1)+2); } while(e2<=0||e2==resp||e2==e1);

    int pos = (int)aleatorio(3);
    int ops[3]; ops[pos]=resp;
    int tmp[2]={e1,e2}; int ti=0;
    for (int i=0;i<3;i++) if(i!=pos) ops[i]=tmp[ti++];

    lcd.clear();
    lcd.setCursor(0,0); lcd.write(byte(0)); lcd.setCursor(1,0); lcd.write(byte(1));
    lcd.setCursor(3,0); lcd.print(a); lcd.print(opChar); lcd.print(b); lcd.print("=?");
    lcd.setCursor(13,0); lcd.print(q+1); lcd.print("/3");
    lcd.setCursor(0,1);
    lcd.print("A:"); if(ops[0]<10)lcd.print(" "); lcd.print(ops[0]);
    lcd.setCursor(5,1);
    lcd.print("B:"); if(ops[1]<10)lcd.print(" "); lcd.print(ops[1]);
    lcd.setCursor(10,1);
    lcd.print("C:"); if(ops[2]<10)lcd.print(" "); lcd.print(ops[2]);

    while(digitalRead(botaoEsq)==LOW||digitalRead(botaoDir)==LOW||digitalRead(botaoOk)==LOW) delay(10);

    int escolha=-1;
    unsigned long t0=millis();
    unsigned long lim=(estagio==0)?9000:(estagio==1)?7000:6000;
    bool timeout=false;
    while(escolha==-1) {
      int seg=(int)((lim-(millis()-t0))/1000); if(seg<0)seg=0;
      lcd.setCursor(15,0); lcd.print(seg);
      if(digitalRead(botaoEsq)==LOW){escolha=0;delay(50);}
      if(digitalRead(botaoOk) ==LOW){escolha=1;delay(50);}
      if(digitalRead(botaoDir)==LOW){escolha=2;delay(50);}
      if(millis()-t0>=lim){timeout=true;break;}
      delay(80);
    }

    lcd.clear();
    lcd.setCursor(0,0); lcd.write(byte(0)); lcd.setCursor(1,0); lcd.write(byte(1));
    if(timeout) {
      somTreinarErro();
      lcd.setCursor(3,0); lcd.print("TEMPO!");
      lcd.setCursor(0,1); lcd.print("Era:"); lcd.print(a); lcd.print(opChar); lcd.print(b); lcd.print("="); lcd.print(resp);
      felicidade-=3; if(felicidade<0)felicidade=0;
    } else if(escolha==pos) {
      acertos++;
      treino+=10; if(treino>100)treino=100;
      felicidade+=2; if(felicidade>100)felicidade=100;
      fome+=3; if(fome>100)fome=100;
      somTreinarAcerto();
      lcd.setCursor(3,0); lcd.print("ACERTOU!+10T");
      lcd.setCursor(0,1); lcd.print("Treino:"); lcd.print(treino);
    } else {
      somTreinarErro();
      felicidade-=5; if(felicidade<0)felicidade=0;
      lcd.setCursor(3,0); lcd.print("ERROU! -5H");
      lcd.setCursor(0,1); lcd.print("Era:"); lcd.print(a); lcd.print(opChar); lcd.print(b); lcd.print("="); lcd.print(resp);
    }
    delay(1800);
  }

  lcd.clear();
  lcd.setCursor(0,0); lcd.write(byte(0)); lcd.setCursor(1,0); lcd.write(byte(1));
  lcd.setCursor(3,0); lcd.print("FIM! "); lcd.print(acertos); lcd.print("/3");
  lcd.setCursor(0,1);
  if(acertos==3){ treino+=5; if(treino>100)treino=100; lcd.print("Perfeito!+35T"); }
  else if(acertos==2) lcd.print("Bom treino!+20T");
  else if(acertos==1) lcd.print("Continue assim!");
  else                lcd.print("Estude mais...");
  delay(2200);
}

// ════════════════════════════════════════════════════════════════════════════
//  REINICIAR
// ════════════════════════════════════════════════════════════════════════════
void reiniciarJogo() {
  fome=50; felicidade=50; treino=0; menu=0; estagio=0;
  linhaCrianca=0; tipoEvo=-1; estaVivo=true; podeEvolir=false;
  frameAnim=false; tempoAnterior=millis(); tempoAnimacao=millis();
  ultimasPerguntas[0]=ultimasPerguntas[1]=ultimasPerguntas[2]=-1;
  lcd.createChar(2,icone_feed); lcd.createChar(3,icone_happy);
  lcd.createChar(4,icone_train); lcd.createChar(5,icone_evo);
  carregarSprites(0); tela();
}

// ════════════════════════════════════════════════════════════════════════════
//  MORTE E GAME OVER
// ════════════════════════════════════════════════════════════════════════════
void animacaoMorte() {
  for (int i=0;i<5;i++) {
    lcd.setCursor(0,0); lcd.write(byte(0)); lcd.setCursor(1,0); lcd.write(byte(1));
    delay(300);
    lcd.setCursor(0,0); lcd.print("  "); delay(300);
  }
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("  x_x  GAME");
  lcd.setCursor(0,1); lcd.print("      OVER!");
  somMorte();
  delay(1000);

  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Recomecar?");
  lcd.setCursor(0,1); lcd.print("ESQ=Nao  DIR=Sim");

  while(digitalRead(botaoEsq)==LOW||digitalRead(botaoDir)==LOW||digitalRead(botaoOk)==LOW) delay(10);
  while(true) {
    if(digitalRead(botaoDir)==LOW) {
      delay(200); lcd.clear();
      lcd.setCursor(2,0); lcd.print("Recomeçando!");
      lcd.setCursor(1,1); lcd.print("Boa sorte! :)");
      delay(1500); reiniciarJogo(); return;
    }
    if(digitalRead(botaoEsq)==LOW) {
      delay(200); lcd.clear();
      lcd.setCursor(1,0); lcd.print("Ate a proxima");
      lcd.setCursor(3,1); lcd.print("Digimon...");
      return;
    }
    delay(50);
  }
}

// ════════════════════════════════════════════════════════════════════════════
//  TELAS DE FEEDBACK
// ════════════════════════════════════════════════════════════════════════════
void telaEvolucao(const char* l0, const char* l1) {
  lcd.clear();
  lcd.setCursor(1,0); lcd.print("* DIGIVOLVED *");
  somEvoluir();
  delay(200);
  lcd.clear();
  lcd.setCursor(0,0); lcd.print(l0);
  lcd.setCursor(0,1); lcd.print(l1);
  delay(2000);
}

void telaNaoPodeEvoluir() {
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Ainda nao...");
  if(estagio==0)      { lcd.setCursor(0,1); lcd.print("F<=50 H/T>=40"); }
  else if(estagio==1) { lcd.setCursor(0,1); lcd.print("F<=40 H/T>=60"); }
  else                { lcd.setCursor(0,1); lcd.print("Ja evoluiu!"); }
  delay(1800);
  carregarSprites(0);
}
