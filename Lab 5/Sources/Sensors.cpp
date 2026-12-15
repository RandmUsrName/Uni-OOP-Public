#include "Sensors.hpp"

FahrenheitSensor::FahrenheitSensor(const float& temperature): _temperature(temperature) {}

float FahrenheitSensor::getFahrenheit() const {return _temperature;}

void FahrenheitSensor::setTemperature(const float& temperature) {_temperature = temperature;}


CelsiusAdapter::CelsiusAdapter(const FahrenheitSensor& sensor): _getter([&sensor] {return sensor.getFahrenheit();}) {}

float CelsiusAdapter::getCelsius() const {return (_getter() - 32) * (5.0/9.0);}