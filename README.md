# 🎮 Digimon V-Pet — Arduino UNO

Bichinho virtual inspirado nos V-Pets dos anos 90, construído com Arduino UNO R3, LCD 16×2 com módulo I2C, 3 botões e 1 buzzer passivo.

![Arduino](https://img.shields.io/badge/Arduino-UNO%20R3-00979D?logo=arduino&logoColor=white)
![LCD](https://img.shields.io/badge/Display-LCD%2016×2%20I2C-blue)
![Versão](https://img.shields.io/badge/Versão-3.5-green)
![Licença](https://img.shields.io/badge/Licença-MIT-yellow)

---

## 📋 Visão Geral

O jogador cuida de um Digimon alimentando-o, brincando e treinando para influenciar sua evolução. O Digimon pode seguir **4 caminhos evolutivos diferentes** dependendo dos atributos acumulados.

### Funcionalidades

- Sprite animado do Digimon (2 frames + frame de comer) em caracteres customizados do LCD
- Sistema de evolução ramificado com 4 adultos possíveis
- 2 mini-jogos educativos: **Memória de Sequência** e **Cálculo Matemático**
- 7 efeitos sonoros via buzzer passivo, incluindo tema inspirado em *Brave Heart* (Digimon Adventure) na evolução
- Decaimento passivo de status ao longo do tempo
- Tela de Game Over com opção de reiniciar

---

## 🌿 Árvore Evolutiva

```
                        ┌─ Greymon    (Felicidade ≥ Treino)
           ┌─ Agumon  ──┤
           │             └─ SkullGreymon (Treino > Felicidade)
Koromon ───┤
           │             ┌─ Garurumon  (Felicidade ≥ Treino)
           └─ Gabumon ───┤
                         └─ Astamon    (Treino > Felicidade)
```

| Estágio | Condição |
|---------|----------|
| Koromon → Criança | F ≤ 50 e (H ≥ 40 ou T ≥ 40) |
| Criança → Adulto  | F ≤ 40 e (H ≥ 60 ou T ≥ 60) |

---

## 🛒 Lista de Materiais

| Componente | Qtd | Observação |
|---|---|---|
| Arduino UNO R3 | 1 | Ou clone compatível |
| LCD 16×2 HD44780 + módulo I2C | 1 | Módulo PCF8574, 4 pinos |
| Botão tátil 6×6mm | 3 | Push button padrão |
| Buzzer passivo 5V | 1 | **Passivo** — não funciona com ativo |
| Protoboard 400+ pontos | 1 | |
| Jumpers macho-macho | ~10 | |
| Cabo USB-B | 1 | Para upload e alimentação |

> **Sem resistores externos!** O módulo I2C já integra todos os componentes passivos necessários para o LCD. O buzzer conecta direto ao pino digital sem resistor (opcional: 100Ω em série para reduzir volume).

---

## 🔌 Conexões

```
Arduino UNO R3
┌──────────────────┐
│  5V  ──────────────── LCD VCC
│  GND ──────────────── LCD GND
│  A4  ──────────────── LCD SDA
│  A5  ──────────────── LCD SCL
│  D7  ──────────────── Buzzer (+)
│  D8  ──────────────── Botão ESQ (terminal A)
│  D9  ──────────────── Botão DIR (terminal A)
│  D10 ──────────────── Botão OK  (terminal A)
│  GND ──────────────── Botões    (terminal B, via trilho -)
└──────────────────┘
```

---

## 💻 Instalação

### 1. Pré-requisitos

- [Arduino IDE](https://www.arduino.cc/en/software) instalado
- Biblioteca **LiquidCrystal I2C** por Frank de Brabander

### 2. Instalar a biblioteca

```
Arduino IDE → Ferramentas → Gerenciar Bibliotecas
→ Buscar: "LiquidCrystal I2C"
→ Instalar: "LiquidCrystal I2C" por Frank de Brabander
```

### 3. Upload do código

1. Abra o arquivo `digimon_vpet.ino` no Arduino IDE
2. Selecione: Ferramentas → Placa → **Arduino UNO**
3. Selecione a porta COM correta
4. Clique em **Upload** (→)

### 4. Endereço I2C

A maioria dos módulos usa `0x27`. Se o display não ligar após o upload, edite a linha:

```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);
//                    ^^^^
//              troque por 0x3F se necessário
```

---

## 🎮 Como Jogar

### Tela Principal

```
[Sprite] F:XX | [🍖] [❤] [💪] [-]
T:XX  H:XX  |  ►
```

- **F** = Fome (0–100, sobe com o tempo — mantenha baixo!)
- **H** = Felicidade (0–100, cai com o tempo — mantenha alto!)
- **T** = Treino (0–100, cai com o tempo)
- **►** = cursor indicando o menu selecionado

### Controles

| Botão | Função |
|-------|--------|
| ESQ (D8) | Menu anterior |
| DIR (D9) | Próximo menu |
| OK (D10) | Confirmar / executar ação |

### Menus

| Ícone | Ação | Efeito |
|-------|------|--------|
| 🍖 | **Comer** | Fome −20 |
| ❤ | **Brincar** | Mini-jogo Memória → +12H +2T (acerto) |
| 💪 | **Treinar** | Mini-jogo Cálculo → +10T +2H (acerto) |
| ★ | **Evoluir** | Aparece quando os requisitos são atingidos |

### Sons

| Evento | Som |
|--------|-----|
| Comer | 3 notas rítmicas graves |
| Brincar — acerto | Escala ascendente alegre |
| Brincar — erro | Descida melancólica |
| Treinar — acerto | Jingle energético |
| Treinar — erro | Dois tons descendentes |
| Evolução | Tema inspirado em *Brave Heart* |
| Morte | Marcha fúnebre em lá menor |

---

## 🗂 Estrutura do Projeto

```
digimon-vpet-arduino/
├── digimon_vpet/
│   └── digimon_vpet.ino       # Código principal
├── docs/
│   ├── documentacao_completa.docx   # Documentação técnica
│   └── guia_montagem.docx           # Guia de montagem passo a passo
└── README.md
```

---

## 🔧 Personalização

### Velocidade de decaimento

```cpp
// Em atualizarStatus() — atualmente a cada 5000ms
if (millis() - tempoAnterior < 5000) return;
```

Diminua o valor para um jogo mais difícil, aumente para mais tranquilo.

### Volume do buzzer

Adicione um resistor de 100Ω a 470Ω em série no pino D7 para reduzir o volume.

### Endereço I2C

Se o display não ligar: troque `0x27` por `0x3F` na declaração do LCD.

---

## 📌 Versões

| Versão | Descrição |
|--------|-----------|
| 1.0 | OLED SSD1306, sprites 32×32 |
| 2.0 | LCD 16×2 paralelo, sprites 5×8 |
| 3.0 | LCD 16×2 I2C, sprites v3 rosto |
| 3.1 | Remoção do potenciômetro |
| 3.2 | Migração completa para I2C |
| 3.3 | Adição de 3 buzzers com harmonia |
| 3.5 | Simplificado para 1 buzzer passivo |

---

## 📄 Licença

Este projeto é distribuído sob a licença MIT. Veja o arquivo `LICENSE` para detalhes.

---

## 🙏 Créditos

- **Digimon** é propriedade da Bandai Namco Entertainment
- Tema de evolução inspirado em *Brave Heart* (Koji Wada) — Digimon Adventure
- Desenvolvido com Arduino IDE e biblioteca LiquidCrystal I2C por Frank de Brabander
