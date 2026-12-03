#include <Servo.h>
 
// ---------------- Pinos ----------------
const int PINO_TEMP   = A0;
const int PINO_LUZ    = A1;
const int PINO_SOLO   = A2;
const int PINO_SERVO  = 9;
const int PINO_LED    = 6;
const int PINO_BUZZER = 8;
 
// ---------------- Temperatura / janela ----------------
const float TEMP_JANELA_FECHADA = 25.0; // até 25 °C a janela fica fechada
const float TEMP_JANELA_ABERTA  = 35.0; // a partir de 35 °C abre totalmente
const int   ANGULO_FECHADA = 0;
const int   ANGULO_ABERTA  = 90;
 
// ---------------- Luz / LED ----------------
const int LUZ_MINIMA = 40;      // abaixo de 40% de luz o LED acende
 
// ---------------- Solo / alarme ----------------
// Calibração: com a simulação rodando, arraste o slider do sensor
// até o mínimo e o máximo e anote o valor "bruto" no Serial Monitor.
const int SOLO_SECO_RAW    = 0;
const int SOLO_MOLHADO_RAW = 876;
const int SOLO_ALARME_LIGA    = 30;  // liga o alarme abaixo de 30%
const int SOLO_ALARME_DESLIGA = 40;  // desliga só acima de 40% (histerese)
 
// ---------------- Temporização ----------------
const unsigned long INTERVALO_MS = 1000; // um ciclo de leitura por segundo
 
Servo janela;
unsigned long ultimoCiclo = 0;
bool alarmeSolo = false;
 
// ============================================================
// Leitura dos sensores
// ============================================================
 
// TMP36: 10 mV/°C com offset de 500 mV (0,5 V = 0 °C)
float lerTemperatura() {
  int leitura = analogRead(PINO_TEMP);
  float tensao = leitura * (5.0 / 1023.0);
  return (tensao - 0.5) * 100.0;
}
 
// LDR em divisor de tensão: mais luz -> leitura maior
int lerLuz() {
  int leitura = analogRead(PINO_LUZ);
  return map(leitura, 0, 1023, 0, 100);
}
 
// Umidade do solo convertida para porcentagem
int lerSoloBruto() {
  return analogRead(PINO_SOLO);
}
 
int converterSoloPct(int bruto) {
  int pct = map(bruto, SOLO_SECO_RAW, SOLO_MOLHADO_RAW, 0, 100);
  return constrain(pct, 0, 100);
}
 
// ============================================================
// Controle dos atuadores
// ============================================================
 
// Abre a janela proporcionalmente à temperatura
int controlarJanela(float temp) {
  int angulo;
  if (temp <= TEMP_JANELA_FECHADA) {
    angulo = ANGULO_FECHADA;
  } else if (temp >= TEMP_JANELA_ABERTA) {
    angulo = ANGULO_ABERTA;
  } else {
    float fracao = (temp - TEMP_JANELA_FECHADA) / (TEMP_JANELA_ABERTA - TEMP_JANELA_FECHADA);
    angulo = ANGULO_FECHADA + (int)(fracao * (ANGULO_ABERTA - ANGULO_FECHADA));
  }
  janela.write(angulo);
  return angulo;
}
 
// Quanto mais escuro, mais forte o LED (PWM 0-255)
int controlarIluminacao(int luzPct) {
  int brilho = 0;
  if (luzPct < LUZ_MINIMA) {
    brilho = map(luzPct, 0, LUZ_MINIMA, 255, 50);
  }
  analogWrite(PINO_LED, brilho);
  return brilho;
}
 
// Alarme com histerese para não ficar ligando/desligando no limite
void controlarAlarme(int soloPct) {
  if (!alarmeSolo && soloPct < SOLO_ALARME_LIGA) {
    alarmeSolo = true;
  } else if (alarmeSolo && soloPct > SOLO_ALARME_DESLIGA) {
    alarmeSolo = false;
  }
 
  if (alarmeSolo) {
    tone(PINO_BUZZER, 1000, 300); // bipe de 300 ms (não bloqueia o código)
  } else {
    noTone(PINO_BUZZER);
  }
}
 
// ============================================================
// Programa principal
// ============================================================
 
void setup() {
  Serial.begin(9600);
  pinMode(PINO_LED, OUTPUT);
  pinMode(PINO_BUZZER, OUTPUT);
 
  janela.attach(PINO_SERVO);
  janela.write(ANGULO_FECHADA);
 
  Serial.println("=== Estufa automatizada iniciada ===");
}
 
void loop() {
  // millis() em vez de delay(): o loop nunca fica travado esperando
  unsigned long agora = millis();
  if (agora - ultimoCiclo < INTERVALO_MS) {
    return;
  }
  ultimoCiclo = agora;
 
  // 1) Ler sensores
  float temperatura = lerTemperatura();
  int luz           = lerLuz();
  int soloBruto     = lerSoloBruto();
  int solo          = converterSoloPct(soloBruto);
 
  // 2) Acionar atuadores
  int angulo = controlarJanela(temperatura);
  int brilho = controlarIluminacao(luz);
  controlarAlarme(solo);
 
  // 3) Mostrar no Serial Monitor
  Serial.print("Temp: ");
  Serial.print(temperatura, 1);
  Serial.print(" C | Luz: ");
  Serial.print(luz);
  Serial.print("% | Solo: ");
  Serial.print(solo);
  Serial.print("% (bruto ");
  Serial.print(soloBruto);
  Serial.print(") | Janela: ");
  Serial.print(angulo);
  Serial.print(" graus | LED: ");
  Serial.print(brilho);
  Serial.print(" | Alarme: ");
  Serial.println(alarmeSolo ? "LIGADO" : "desligado");
}