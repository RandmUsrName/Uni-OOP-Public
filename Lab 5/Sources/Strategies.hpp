#pragma once

#include <stdexcept>
#include <memory>

class DeliveryClass {
    public: 
        DeliveryClass() = default;

        virtual long double cost(const double& weight) const;

    protected:
        char _costMod;
};

class StandardDelivery : public DeliveryClass {
    public:
        StandardDelivery();

        long double cost(const double& weight) const override;
};

class ExpressDelivery : public DeliveryClass {
    public:
        ExpressDelivery();

        long double cost(const double& weight) const override;
};

class PickupDelivery : public DeliveryClass {
    public:
        PickupDelivery();

        long double cost(const double& weight) const override;
};


class Order {
    public:
        Order(const double& weight = 0, const std::shared_ptr<DeliveryClass>& deliveryType = std::make_shared<StandardDelivery>());

        long double total() const;

        void setDelivery(const std::shared_ptr<DeliveryClass>& deliveryType);
        void setWeight(const double& weight);

    private:
        std::shared_ptr<DeliveryClass> _deliveryType;
        double _weight;
};