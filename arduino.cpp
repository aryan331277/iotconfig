// Serplex 6-in-1 integration with Arduino
// Reads analog/digital sensors, computes a risk score, sends via Serial

// Example analog pins (change based on your wiring)
const int pinPH = A0;
const int pinMoisture = A1;
const int pinFertility = A2;
const int pinLight = A3;
const int pinTemp = A4;
const int pinHumidity = A5;

// Risk score variables
float riskScore = 0;

void setup() {
  Serial.begin(9600); // For data output
  pinMode(pinPH, INPUT);
  pinMode(pinMoisture, INPUT);
  pinMode(pinFertility, INPUT);
  pinMode(pinLight, INPUT);
  pinMode(pinTemp, INPUT);
  pinMode(pinHumidity, INPUT);
}

void loop() {
  // Read raw sensor values
  float ph = analogRead(pinPH) * (14.0 / 1023.0); // Map to pH scale 0-14
  float moisture = analogRead(pinMoisture) * 100.0 / 1023.0; // %
  float fertility = analogRead(pinFertility) * 100.0 / 1023.0; // %
  float light = analogRead(pinLight) * 100.0 / 1023.0; // %
  float temp = analogRead(pinTemp) * 100.0 / 1023.0; // Approx Celsius
  float humidity = analogRead(pinHumidity) * 100.0 / 1023.0; // %

  // Simple risk score calculation (you can tweak weights)
  riskScore = (0.3 * (14.0 - ph)) + (0.25 * (100 - moisture)) + (0.2 * (100 - fertility))
            + (0.15 * (100 - light)) + (0.05 * temp) + (0.05 * humidity);

  // Normalize risk score 0-100
  if (riskScore > 100) riskScore = 100;
  if (riskScore < 0) riskScore = 0;

  // Send data over Serial (or to backend via Wi-Fi/LoRa)
  Serial.print("pH: "); Serial.print(ph);
  Serial.print(" | Moisture: "); Serial.print(moisture);
  Serial.print(" | Fertility: "); Serial.print(fertility);
  Serial.print(" | Light: "); Serial.print(light);
  Serial.print(" | Temp: "); Serial.print(temp);
  Serial.print(" | Humidity: "); Serial.print(humidity);
  Serial.print(" | RiskScore: "); Serial.println(riskScore);

  delay(2000); // 2-second sample interval
}
