#pragma once

#include <string>
#include <concepts>
#include <format>
#include <functional>
#include <iostream>


class FahrenheitSensor {
    public:
        FahrenheitSensor(const float& temperature = 0);

        float getFahrenheit() const;

        void setTemperature(const float& temperature);

    private:
        float _temperature;
};


class CelsiusAdapter {
    public:
        CelsiusAdapter(const FahrenheitSensor& sensor);

        float getCelsius() const;

    private:
        std::function<float()> _getter;
};


template <typename type>
concept SuppliesCelsius = requires(type obj) {
    {obj.getCelsius()} -> std::same_as<float>;
};

template <SuppliesCelsius type>
void showTemperature(const type& sensor) {
    std::cout << std::format("{:.1f}", sensor.getCelsius());
};