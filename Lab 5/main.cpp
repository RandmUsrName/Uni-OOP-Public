#include <iostream>

#include "utils.hpp"
#include "Notifications.hpp"
#include "Sensors.hpp"
#include "Strategies.hpp"

using namespace std;

int main() {
    if (system("CLS")) {system("clear");}

    // Notifications
    cout << "=== Notifications ===\n";
    cout << "SMS Notification: ";
    cout << createNotification(NotificationType::SMS).get()->send("test_SMS");
    cout << "\nEmail Notification: ";
    cout << createNotification(NotificationType::EMAIL).get()->send("test_EMAIL");
    cout << "\nPush Notification: ";
    cout << createNotification(NotificationType::PUSH).get()->send("test_PUSH");
    cout << "\nAttempt to create a notificaton of non existant type: ";
    try {createNotification(NotificationType::SOME_RANDOM_TYPE_WE_DONT_SUPPORT); cout << "No Error\n";}
    catch (const runtime_error& err) {cout << err.what() << "\n";}

    // Sensors
    FahrenheitSensor sensor_1(212);
    FahrenheitSensor sensor_2(32);
    CelsiusAdapter sensor1ToCelsius(sensor_1);
    CelsiusAdapter sensor2ToCelsius(sensor_2);

    cout << "\n=== Sensors ===\n";
    cout << std::format("Sensor data (F): [{0}] - 1, [{1}] - 2\n", sensor_1.getFahrenheit(), sensor_2.getFahrenheit());
    cout << std::format("Sensor data (C): [{0}] - 1, [{1}] - 2\n", sensor1ToCelsius.getCelsius(), sensor2ToCelsius.getCelsius());
    cout << "Show temperature showcase: "; showTemperature(sensor1ToCelsius);

    // Strategies
    Order orderObj(2);

    cout << "\n\n=== Strategies ===\n";
    orderObj.setDelivery(make_shared<ExpressDelivery>());
    cout << std::format("Delivery cost with Express Delivery: {0}\n", orderObj.total());
    orderObj.setDelivery(make_shared<StandardDelivery>());
    cout << std::format("Delivery cost with Standard Delivery: {0}\n", orderObj.total());
    orderObj.setDelivery(make_shared<PickupDelivery>());
    cout << std::format("Delivery cost with Pickup Delivery: {0}\n", orderObj.total());



    cout << "\n\nPress any key to exit..."; getch();
    return 0;
}