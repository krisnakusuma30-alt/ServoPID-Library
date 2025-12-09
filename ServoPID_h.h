#ifndef SERVOPID_H
#define SERVOPID_H

#include <Arduino.h>

class ServoPID {
  public:
    ServoPID(int pwmPin, int dirPin, int feedbackPin);

    void setPID(float kp, float ki, float kd);
    void setTarget(float target);
    void update();

  private:
    int _pwmPin;
    int _dirPin;
    int _feedbackPin;

    float _kp, _ki, _kd;
    float _target;

    float _error, _lastError;
    float _integral;
    unsigned long _lastTime;
};

#endif