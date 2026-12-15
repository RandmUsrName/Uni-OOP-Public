#include "Notifications.hpp"

NotificationClass::NotificationClass() : _type("NotificationBase") {}

std::string NotificationClass::send(const std::string& message) {throw std::runtime_error("[NotificationClass::send] Not Implemented");}


EmailNotification::EmailNotification() : NotificationClass() {_type = "EMAIL";}

std::string EmailNotification::send(const std::string& message) {return std::format("[{0}] {1}", _type, message);}


SmsNotification::SmsNotification() : NotificationClass() {_type = "SMS";}

std::string SmsNotification::send(const std::string& message) {return std::format("[{0}] {1}", _type, message);}


PushNotification::PushNotification() : NotificationClass() {_type = "PUSH";}

std::string PushNotification::send(const std::string& message) {return std::format("[{0}] {1}", _type, message);}