#include <DHT.h>
#include <Servo.h>
#include <LiquidCrystal.h>

// Pines
#define DHT_PIN 2
#define PIR_PIN 3  
#define SERVO_PIN 6
#define LED_PIN 7

// Pines LCD
const int rs = 8, en = 9, d4 = 10, d5 = 11, d6 = 12, d7 = 13;

// Objetos
DHT dht(DHT_PIN, DHT22);
Servo doorServo;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void setup() {
  Serial.begin(9600);
  delay(2000);
  
  // REQUERIDO: Información del developer
  Serial.println("=== VIVINT, INC. ===");
  Serial.println("Developer: Pardo Zapata Gustavo Adolfo");
  
  // Inicializar componentes
  lcd.begin(16, 2);
  dht.begin();
  pinMode(PIR_PIN, INPUT);
  doorServo.attach(SERVO_PIN);
  pinMode(LED_PIN, OUTPUT);
  
  lcd.print("SISTEMA LISTO!");
  Serial.println("Sistema inicializado");
}

void loop() {
  // Leer sensores
  float temp = dht.readTemperature();
  bool motion = digitalRead(PIR_PIN);
  
  // Control básico
  if (motion) {
    doorServo.write(90);
    digitalWrite(LED_PIN, HIGH);
  } else {
    doorServo.write(0);
    digitalWrite(LED_PIN, LOW);
  }
  
  // Mostrar en LCD
  lcd.setCursor(0, 1);
  lcd.print("T:");
  lcd.print(temp, 1);
  lcd.print("C M:");
  lcd.print(motion ? "SI" : "NO");
  
  delay(500);
}