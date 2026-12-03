# Estufa Automatizada com Arduino

Sistema embarcado simulado no **Tinkercad Circuits** com **Arduino Uno R3**, que monitora temperatura, luminosidade e umidade do solo de uma estufa e aciona automaticamente ventilação, iluminação e alarme.

🔗 **Simulação no Tinkercad:** [abrir projeto](https://www.tinkercad.com/things/fS1nqHJTA9U-heelloword/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard&sharecode=cfjlGj8VbfHZt9zVzxdrnDlKc5Ji0BVM3ZrWHfNs8sg)

---

## 1. Integrantes

- Diego
- Gustavo

## 2. Objetivo

Automatizar o cuidado básico de uma pequena estufa, mantendo as plantas em condições adequadas sem intervenção manual:

- **Temperatura alta** → o servo abre a janela de ventilação (fechada até 25 °C, totalmente aberta a partir de 35 °C).
- **Pouca luz** → o LED acende como iluminação artificial (mais forte quanto mais escuro).
- **Solo seco** → o buzzer apita até a umidade voltar ao normal (liga abaixo de 30%, desliga acima de 40%).

As leituras são exibidas no Serial Monitor a cada 1 segundo.

## 3. Elementos utilizados

| Tipo | Componente | Função | Pino |
|---|---|---|---|
| Microcontrolador | Arduino Uno R3 (ATmega328P) | Controle do sistema | — |
| Sensor | TMP36 | Temperatura | A0 |
| Sensor | LDR (fotoresistor) + resistor 10 kΩ | Luminosidade | A1 |
| Sensor | Sensor de umidade do solo | Umidade do solo | A2 |
| Atuador | Micro servo SG90 | Janela de ventilação | 9 |
| Atuador | LED 5 mm + resistor 220 Ω | Iluminação artificial | 6 (PWM) |
| Atuador | Buzzer piezo | Alarme de solo seco | 8 |
| Outros | Protoboard e jumpers | Montagem | — |

## 4. Custo estimado

Valores aproximados para a montagem física, com base em lojas online brasileiras (dez/2026).

| Componente | Qtd. | Valor aprox. |
|---|---|---|
| Arduino Uno R3 compatível + cabo USB | 1 | R$ 50,00 |
| Protoboard 400 pontos | 1 | R$ 20,00 |
| Kit de jumpers macho-macho | 1 | R$ 26,00 |
| Sensor de temperatura TMP36 | 1 | R$ 15,00 |
| Sensor de umidade do solo | 1 | R$ 10,00 |
| LDR 5 mm | 1 | R$ 1,00 |
| Micro servo SG90 | 1 | R$ 21,00 |
| Buzzer | 1 | R$ 3,00 |
| LED 5 mm | 1 | R$ 0,50 |
| Resistores (220 Ω e 10 kΩ) | 2 | R$ 0,50 |
| **Total** | | **≈ R$ 147,00** |

## 5. Esquema de montagem

![Esquema elétrico](esquema.pdf)

**Ligações** (5V e GND do Arduino ligados aos trilhos + e − da protoboard):

| Componente | Ligação |
|---|---|
| TMP36 | +Vs → 5V · Vout → **A0** · GND → GND |
| LDR | uma perna → 5V · outra perna → **A1** |
| Resistor 10 kΩ | entre **A1** (junção com o LDR) e GND |
| Sensor de solo | VCC → 5V · SIG → **A2** · GND → GND |
| Servo | vermelho → 5V · laranja (sinal) → **pino 9** · marrom → GND |
| LED | ânodo → resistor 220 Ω → **pino 6** · cátodo → GND |
| Buzzer | + → **pino 8** · − → GND |

> O LED fica no pino 6 porque a biblioteca `Servo` usa o Timer1 (desativa PWM nos pinos 9 e 10) e `tone()` usa o Timer2 (afeta os pinos 3 e 11).

## 6. Fotos e GIFs

**Circuito montado no Tinkercad**

![Circuito montado](image.png)

**Simulação em funcionamento**

![Simulação](Circuit design heello_word - Tinkercad - Google Chrome 2026-12-03 19-15-00.mp4)

---

## Código-fonte

O código está em [`Estufa_Automatizada.ino`](Estufa_Automatizada.ino). Para rodar no Tinkercad: abra o editor de código, mude para **Texto**, cole o conteúdo e clique em **Iniciar simulação**.
