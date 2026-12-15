#pragma once

#include <string>
#include <format>
#include <stdexcept>
#include <memory>

class NotificationClass {
    public:
        NotificationClass();

        virtual std::string send(const std::string& message);
    
    protected:
        std::string _type;
};

class EmailNotification : public NotificationClass {
    public:
        EmailNotification();

        std::string send(const std::string& message) override;
};

class SmsNotification : public NotificationClass {
    public:
        SmsNotification();

        std::string send(const std::string& message) override;
};

class PushNotification : public NotificationClass {
    public:
        PushNotification();

        std::string send(const std::string& message) override;
};

enum NotificationType {
    SMS,
    PUSH,
    EMAIL,
    SOME_RANDOM_TYPE_WE_DONT_SUPPORT
};

inline std::shared_ptr<NotificationClass> createNotification(NotificationType type) {
    switch (type) {
        case NotificationType::SMS: return std::make_shared<SmsNotification>();
        case NotificationType::EMAIL: return std::make_shared<EmailNotification>();
        case NotificationType::PUSH: return std::make_shared<PushNotification>();
        default: throw std::runtime_error("Unknown Type");
    }
};
