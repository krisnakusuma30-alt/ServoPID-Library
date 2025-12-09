#include "ServoPID.h"

ServoPID::ServoPID(int pwmPin, int dirPin, int feedbackPin) {
  _pwmPin = pwmPin;
  _dirPin = dirPin;
  _feedbackPin = feedbackPin;

  pinMode(_pwmPin, OUTPUT);
  pinMode(_dirPin, OUTPUT);

  _lastError = 0;
  _integral = 0;
  _lastTime = millis();
}

void ServoPID::setPID(float kp, float ki, float kd) {
  _kp = kp;
  _ki = ki;
  _kd = kd;
}

void ServoPID::setTarget(float target) {
  _target = target;
}

void ServoPID::update() {
  unsigned long now = millis();
  float dt = (now - _lastTime) / 1000.0;
  _lastTime = now;

  int potValue = analogRead(_feedbackPin);
  float position = map(potValue, 0, 1023, 0, 180);

  _error = _target - position;
  _integral += _error * dt;
  float derivative = (_error - _lastError) / dt;

  float output = _kp * _error + _ki * _integral + _kd * derivative;
  _lastError = _error;

  if (output > 0)
    digitalWrite(_dirPin, HIGH);
  else
    digitalWrite(_dirPin, LOW);

  int pwm = constrain(abs(output), 0, 255);
  analogWrite(_pwmPin, pwm);

  Serial.print("Pos: ");
  Serial.print(position);
  Serial.print(" PWM: ");
  Serial.println(pwm);
}