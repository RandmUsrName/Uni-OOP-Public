#include "Strategies.hpp"

long double DeliveryClass::cost(const double& weight) const {throw std::runtime_error("[NotificationClass::send] Not Implemented");}


StandardDelivery::StandardDelivery() : DeliveryClass() {_costMod = 10;}

long double StandardDelivery::cost(const double& weight) const {return _costMod * weight;}


ExpressDelivery::ExpressDelivery() : DeliveryClass() {_costMod = 25;}

long double ExpressDelivery::cost(const double& weight) const {return _costMod * weight;}


PickupDelivery::PickupDelivery() : DeliveryClass() {_costMod = 0;}

long double PickupDelivery::cost(const double& weight) const {return _costMod * weight;}


Order::Order(const double& weight, const std::shared_ptr<DeliveryClass>& deliveryType): _weight(weight), _deliveryType(deliveryType) {}

long double Order::total() const {return _deliveryType.get()->cost(_weight);}

void Order::setDelivery(const std::shared_ptr<DeliveryClass>& deliveryType) {_deliveryType = deliveryType;}

void Order::setWeight(const double& weight) {_weight = weight;};
