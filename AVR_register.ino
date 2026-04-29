void setup() {
  Serial.begin(9600);

  // Pin Configurations (DDRB)
  DDRB |= (1 << 5) | (1 << 2) | (1 << 0) | (1 << 4); // LED indicators & Trig as Output
  DDRB &= ~(1 << 3); // Echo as Input

  // Timer1 Initialization
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;

  // Start Timer1 with 1024 Prescaler
  TCCR1B |= (1 << CS12) | (1 << CS10); 
}

void loop() {
  // Measurement cycle every ~100ms (1562 ticks)
  if (TCNT1 >= 1562) {
    TCNT1 = 0; 

    // Trigger Pulse
    PORTB |= (1 << 4);
    delayMicroseconds(10); 
    PORTB &= ~(1 << 4);

    // Timing the Echo
    long duration = pulseIn(11, HIGH);
    int distance = duration * 0.034 / 2;

    // Serial Feedback
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Reset Indicators
    PORTB &= ~((1 << 5) | (1 << 2) | (1 << 0));

    // Threshold Logic
    if (distance > 0 && distance <= 10) {
      PORTB |= (1 << 5) | (1 << 2) | (1 << 0);
    } 
    else if (distance <= 20) {
      PORTB |= (1 << 2) | (1 << 0);
    } 
    else if (distance <= 30) {
      PORTB |= (1 << 0);
    }
  }
  
  // Non-blocking zone: Other tasks can be handled here
}