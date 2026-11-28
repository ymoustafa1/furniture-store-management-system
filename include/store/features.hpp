#pragma once

#include <iosfwd>
#include "store/contracts.hpp"

namespace store {

// Kenzy
class ProductList final : public InventoryPort {
public:
    ProductList() = default;
    ~ProductList() override;
    ProductList(const ProductList&) = delete;
    ProductList& operator=(const ProductList&) = delete;

    bool loadProducts();
    bool saveProducts() const override;
    bool addProduct(const Product& draft, Id& newId);
    bool editProduct(const Id& id, const Product& draft);
    bool deleteProduct(const Id& id);
    void displayProducts(std::ostream& out, bool inStockOnly) const;

    const Product* findProduct(const Id& id) const override;
    void visitProducts(const std::function<void(const Product&)>& visitor) const override;
    bool adjustStock(const Id& id, int delta) override;

private:
    Node<Product>* head_ = nullptr;
    int nextProductNumber_ = 801;
};

// Ali
class AccountStore final : public AccountsPort {
public:
    AccountStore() = default;
    ~AccountStore() override;
    AccountStore(const AccountStore&) = delete;
    AccountStore& operator=(const AccountStore&) = delete;

    bool loadCustomers();
    bool loadAdmins();
    bool saveCustomers() const;
    bool saveAdmins() const;
    bool registerCustomer(const std::string& name, const std::string& username,
                          const std::string& password, Id& newId);
    Session signInCustomer(const std::string& username, const std::string& password) const;
    Session signInAdmin(const std::string& username, const std::string& password) const;
    void logout(Session& session) const;
    const Customer* findCustomer(const Id& id) const override;

private:
    Node<Customer>* customers_ = nullptr;
    Node<Admin>* admins_ = nullptr;
    int nextCustomerNumber_ = 801;
};

// Youssef
class OrderList final : public OrdersPort {
public:
    OrderList() = default;
    ~OrderList() override;
    OrderList(const OrderList&) = delete;
    OrderList& operator=(const OrderList&) = delete;

    bool loadOrders();
    bool saveOrders() const override;
    bool buyProduct(const Session& session, const Id& productId, int quantity,
                    InventoryPort& inventory, Id& newOrderId);
    void displayReceipt(const Session& session, std::ostream& out) const;

    const Order* findOrder(const Id& id) const override;
    void visitOrders(const std::function<void(const Order&)>& visitor) const override;
    bool setReturnedQuantity(const Id& orderId, int total) override;
    bool setDeliveryStatus(const Id& orderId, DeliveryStatus status) override;

private:
    Node<Order>* head_ = nullptr;
    int nextOrderNumber_ = 801;
};

// Malek
bool returnProduct(const Session& session, const Id& orderId, int quantity,
                   InventoryPort& inventory, OrdersPort& orders);

// Amira
bool updateDeliveryStatus(const Session& session, const Id& orderId,
                          DeliveryStatus status, OrdersPort& orders);
bool displayDeliveryStatus(const Session& session, const Id& orderId,
                           const OrdersPort& orders, std::ostream& out);
bool lowStockReport(int threshold, const InventoryPort& inventory, std::ostream& out);
bool customerOrderCount(const Id& customerId, const AccountsPort& accounts,
                        const OrdersPort& orders, int& count);

} // namespace store
