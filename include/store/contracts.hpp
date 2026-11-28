#pragma once

#include <functional>
#include <string>

namespace store {

using Id = std::string;

enum class Role { None, Customer, Admin };
enum class DeliveryStatus { Pending, Delivered };

struct Session {
    Role role = Role::None;
    Id accountId;
};

struct Product {
    Id id;
    std::string name;
    int pricePiastres = 0;
    int stock = 0;
    int lengthCm = 0;
    int widthCm = 0;
    int heightCm = 0;
    bool active = true;
};

struct Customer {
    Id id;
    std::string name;
    std::string username;
    std::string password;
};

struct Admin {
    Id id;
    std::string username;
    std::string password;
};

struct Order {
    Id id;
    Id customerId;
    Id productId;
    std::string productName;
    int unitPricePiastres = 0;
    int quantity = 0;
    int returnedQuantity = 0;
    DeliveryStatus deliveryStatus = DeliveryStatus::Pending;
};

template <typename Record>
struct Node {
    Record data;
    Node* next = nullptr;
};

class InventoryPort {
public:
    virtual ~InventoryPort() = default;
    virtual const Product* findProduct(const Id& id) const = 0;
    virtual void visitProducts(
        const std::function<void(const Product&)>& visitor) const = 0;
    virtual bool adjustStock(const Id& id, int delta) = 0;
    virtual bool saveProducts() const = 0;
};

class AccountsPort {
public:
    virtual ~AccountsPort() = default;
    virtual const Customer* findCustomer(const Id& id) const = 0;
};

class OrdersPort {
public:
    virtual ~OrdersPort() = default;
    virtual const Order* findOrder(const Id& id) const = 0;
    virtual void visitOrders(
        const std::function<void(const Order&)>& visitor) const = 0;
    virtual bool setReturnedQuantity(const Id& orderId, int total) = 0;
    virtual bool setDeliveryStatus(const Id& orderId, DeliveryStatus status) = 0;
    virtual bool saveOrders() const = 0;
};

} // namespace store
