#include <RH_ASK.h>
#include <SPI.h>

#define BTN1 12
#define BTN2 14
#define BTN3 27
#define BTN_SEND 26
#define BTN_RESET 25
#define LED0 33
#define TX_PIN 32
#define RX_ACK 35

RH_ASK rf_tx(1000, -1, TX_PIN, -1);

String sequencia = "";

void setup() {
  Serial.begin(115200);

  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);
  pinMode(BTN_SEND, INPUT_PULLUP);
  pinMode(BTN_RESET, INPUT_PULLUP);

  pinMode(LED0, OUTPUT);
  pinMode(RX_ACK, INPUT);   // ACK / NACK simples

  if (!rf_tx.init()) Serial.println("ERRO iniciando TX!");
  else Serial.println("TX pronto.");
}

// ------------- PISCAR LED --------------
void piscarACK() {
  digitalWrite(LED0, HIGH);
  delay(150);
  digitalWrite(LED0, LOW);
}

void piscarNACK() {
  for (int i=0;i<2;i++){
    digitalWrite(LED0, HIGH);
    delay(150);
    digitalWrite(LED0, LOW);
    delay(150);
  }
}

// ------------- ENVIO DE PACOTE RF --------------
void enviarPacote(String msg) {
  rf_tx.send((uint8_t*)msg.c_str(), msg.length());
  rf_tx.waitPacketSent();
  Serial.print("Enviado: ");
  Serial.println(msg);
}

// ------------- AGUARDAR ACK --------------
int aguardarACK() {
  unsigned long t0 = millis();
  while (millis() - t0 < 200) {  // 200 ms timeout
    int v = digitalRead(RX_ACK);
    if (v == HIGH) return 1;  // ACK
    if (v == LOW)  return 0;  // NACK
  }
  return -1; // não chegou nada
}

// ------------- LOOP PRINCIPAL --------------
void loop() {

  if (!digitalRead(BTN1)) { sequencia += "1"; Serial.println("1"); delay(250); }
  if (!digitalRead(BTN2)) { sequencia += "2"; Serial.println("2"); delay(250); }
  if (!digitalRead(BTN3)) { sequencia += "3"; Serial.println("3"); delay(250); }

  if (!digitalRead(BTN_RESET)) {
    sequencia = "";
    Serial.println("RESET");
    digitalWrite(LED0, HIGH);
    delay(400);
    digitalWrite(LED0, LOW);
    delay(300);
  }

  if (!digitalRead(BTN_SEND) && sequencia.length() > 0) {

    bool enviado = false;

    while (!enviado) {

      String pacote = "SEQ:" + sequencia;
      enviarPacote(pacote);

      int ack = aguardarACK();

      if (ack == 1) {
        piscarACK();
        enviado = true;
      } else {
        piscarNACK();
      }
    }

    sequencia = "";
    delay(500);
  }
}