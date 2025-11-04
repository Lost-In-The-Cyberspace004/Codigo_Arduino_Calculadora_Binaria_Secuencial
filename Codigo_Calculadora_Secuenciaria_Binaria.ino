const int LED_UNO_PIN = 13;

float num1 = 0;
float num2 = 0;
char operador = ' ';
float resultado = 0;

int estado = 0;

void setup() {
  Serial.begin(9600);
  
  pinMode(LED_UNO_PIN, OUTPUT);
  
  Serial.println("\n--- Calculadora Binaria Arduino (1 LED) ---");
  Serial.println("Ingrese el PRIMER número y presione ENVIAR:");
}

void loop() {
  if (Serial.available() > 0) {
    if (estado == 0) {
      num1 = Serial.parseFloat(); 
      Serial.print("N1: ");
      Serial.println(num1);
      while (Serial.available() > 0) { Serial.read(); }
      
      estado = 1;
      Serial.println("Ingrese el OPERADOR (+, -, *, /) y presione ENVIAR:");

    } else if (estado == 1) {
      operador = Serial.read(); 
      
      Serial.print("Operador: ");
      Serial.println(operador);
      while (Serial.available() > 0) { Serial.read(); }
      
      estado = 2;
      Serial.println("Ingrese el SEGUNDO número y presione ENVIAR:");

    } else if (estado == 2) {
      num2 = Serial.parseFloat(); 
      Serial.print("N2: ");
      Serial.println(num2);
      while (Serial.available() > 0) { Serial.read(); }
      
      resultado = realizarCalculo(num1, operador, num2);
      
      Serial.print("\n>>> RESULTADO DECIMAL: ");
      Serial.println(resultado);

      mostrarResultadoBinario(resultado);
      
      estado = 0; 
      Serial.println("\n--- INICIO DE NUEVA OPERACIÓN ---");
      Serial.println("Ingrese el PRIMER número y presione ENVIAR:");
    }
  }
}

float realizarCalculo(float a, char op, float b) {
  if (op == '+') return a + b;
  if (op == '-') return a - b;
  if (op == '*') return a * b;
  if (op == '/') {
    if (b == 0) {
      Serial.println("¡ERROR! División por cero.");
      return 0;
    }
    return a / b;
  }
  Serial.println("¡ERROR! Operador no válido.");
  return 0;
}

void mostrarResultadoBinario(float valor) {
  int entero = (int)round(valor);

  String binario = String(entero, BIN);
  
  Serial.print(">>> RESULTADO BINARIO (completo): ");
  Serial.println(binario);
  
  Serial.println("\n--- INICIANDO SECUENCIA BIT A BIT ---");
  
  for (int i = 0; i < binario.length(); i++) {
    char bit = binario.charAt(i);

    if (bit == '1') {
      Serial.println("BIT ACTUAL: 1");
      
      digitalWrite(LED_UNO_PIN, HIGH);
      delay(1000);
      
      digitalWrite(LED_UNO_PIN, LOW);
      delay(500);
    } 
    
    else if (bit == '0') {
      Serial.println("BIT ACTUAL: 0");

      digitalWrite(LED_UNO_PIN, HIGH);
      delay(200); 
      digitalWrite(LED_UNO_PIN, LOW);
      delay(200); 

      digitalWrite(LED_UNO_PIN, HIGH);
      delay(200);
      digitalWrite(LED_UNO_PIN, LOW);
      
      delay(1000); 
    }
  }
  Serial.println("\n--- SECUENCIA BINARIA TERMINADA ---");
}