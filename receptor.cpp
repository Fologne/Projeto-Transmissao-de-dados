#include <RH_ASK.h>
#include <SPI.h>

#define LED1 12
#define LED2 14
#define LED3 33
#define RX_PIN 27
#define TX_ACK 25

RH_ASK rf_rx(1000, RX_PIN, -1, -1);

void setup() {
  Serial.begin(115200);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  pinMode(TX_ACK, OUTPUT);
  digitalWrite(TX_ACK, LOW);   // idle = NACK

  if (!rf_rx.init()) Serial.println("ERRO iniciando RX!");
  else Serial.println("RX pronto.");
}

void enviarACK() {
  digitalWrite(TX_ACK, HIGH);
  delay(40);
  digitalWrite(TX_ACK, LOW);
}

void enviarNACK() {
  digitalWrite(TX_ACK, LOW);
  delay(40);
}

void acenderSequencia(String seq) {
  for (char c : seq) {
    if (c == '1') digitalWrite(LED1, HIGH);
    if (c == '2') digitalWrite(LED2, HIGH);
    if (c == '3') digitalWrite(LED3, HIGH);
    delay(300);
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);
    delay(150);
  }
}

void loop() {

  uint8_t buf[30];
  uint8_t len = sizeof(buf);

  if (rf_rx.recv(buf, &len)) {

    buf[len] = '\0';
    String s = (char*)buf;

    Serial.print("Recebido: ");
    Serial.println(s);

    if (!s.startsWith("SEQ:")) {
      enviarNACK();
      return;
    }

    String seq = s.substring(4);

    if (seq.length() == 0) {
      enviarNACK();
      return;
    }

    enviarACK();
    acenderSequencia(seq);
  }
}