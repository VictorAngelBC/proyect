#include <Keypad.h>

// Pines
int buzzer = 10;
int ledVerde = A4;
int ledRojo = 13;

// Clave
String claveCorrecta = "1234";
String claveIngresada = "";

// Teclado
const byte FILAS = 4;
const byte COLUMNAS = 4;

char teclas[FILAS][COLUMNAS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte pinesFilas[FILAS] = {A0, A1, A2, A3};
byte pinesColumnas[COLUMNAS] = {6, 7, 8, 9};

Keypad teclado = Keypad(makeKeymap(teclas), pinesFilas, pinesColumnas, FILAS, COLUMNAS);

void setup() {

  digitalWrite(ledVerde, LOW);
  digitalWrite(ledRojo, LOW);
  pinMode(buzzer, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledRojo, OUTPUT);
}

void loop() {
  Serial.begin(9600);
  char tecla = teclado.getKey();

  if (tecla) {
    Serial.println(tecla);


    if (tecla == '#') {
      verificarClave();
    } 
    else if (tecla == '*') {
      claveIngresada = "";
    } 
    else {
      if (claveIngresada.length() < 4) {
        claveIngresada += tecla;

      }
    }
  }
}

void verificarClave() {


  if (claveIngresada == "1234") {

    digitalWrite(ledVerde, HIGH);
    tone(buzzer, 1000, 200);

    delay(2000);
    digitalWrite(ledVerde, LOW);

  } else {

    digitalWrite(ledRojo, HIGH);
    tone(buzzer, 500, 1000);

    delay(2000);
    digitalWrite(ledRojo, LOW);
  }

  claveIngresada = "";
  delay(1500);

}