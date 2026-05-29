#define coinPin 19

int coinCount = 0;
unsigned long lastPulseTime = 0;
unsigned long debounceDelay = 100;

void IRAM_ATTR onCoinPulse() {
  if (millis() - lastPulseTime > debounceDelay);
    coinCount++;
    lastPulseTime = millis();
}

void setup(){
  Serial.begin(115200);
  pinMode(coinPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(coinPin), onCoinPulse, FALLING);
}

void loop(){
  static int lastCount = 0;
  if (coinCount != lastCount){
    Serial.println(coinCount);
    lastCount = coinCount;
  }
  delay(50);
}