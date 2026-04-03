const int POT_PIN = A0;
const int LED_PIN = 3;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  
  Serial.println("=== DIAGNÓSTICO DE POTENCIÓMETRO ===");
  Serial.println("Esperando 2 segundos...");
  delay(2000);
  Serial.println("\nComenzando lecturas:");
  Serial.println("Tiempo(ms)\tValor ADC\tVoltaje(V)\tEstado");
  Serial.println("─────────────────────────────────────────────");
}

void loop() {
  int potValue = analogRead(POT_PIN);
  float voltaje = (potValue / 1023.0) * 5.0;
  
  // Determina el estado según el valor
  String estado;
  if (potValue < 10) {
    estado = "⚠️ MUY BAJO (posible problema)";
  } else if (potValue < 100) {
    estado = "Mínimo";
  } else if (potValue < 900) {
    estado = "✓ Normal";
  } else if (potValue > 1013) {
    estado = "Máximo";
  } else {
    estado = "⚠️ MUY ALTO (posible problema)";
  }
  
  // Imprime diagnóstico detallado
  Serial.print(millis());
  Serial.print("\t\t");
  Serial.print(potValue);
  Serial.print("\t\t");
  Serial.print(voltaje, 2);
  Serial.print("\t\t");
  Serial.println(estado);
  
  // LED como indicador visual
  if (potValue > 5) {
    // Control normal de brillo
    int brillo = map(potValue, 0, 1023, 0, 255);
    analogWrite(LED_PIN, brillo);
    delay(200);
  }else{
        analogWrite(LED_PIN, 0);
  }
}