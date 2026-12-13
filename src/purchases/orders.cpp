#include "orders.h"
#include "../safe_file.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <climits>
#include <cctype>

Order::Order()
{
    id = "";
    customerId = "";
    productId = "";
    productName = "";
    unitPrice = 0;
    quantity = 0;
    returnedQuantity = 0;
    deliveryStatus = "pending";
}

Order::Order(const string& id, const string& customerId,
             const string& productId, const string& productName,
             double unitPrice, int quantity, int returnedQuantity,
             const string& deliveryStatus)
{
    if (id.empty() || customerId.empty() || productId.empty() || productName.empty())
        throw runtime_error("Order fields cannot be empty");
    if (id.find_first_of("|\r\n") != string::npos ||
        customerId.find_first_of("|\r\n") != string::npos ||
        productId.find_first_of("|\r\n") != string::npos ||
        productName.find_first_of("|\r\n") != string::npos)
        throw runtime_error("Invalid characters in order fields");
    if (!isfinite(unitPrice) || unitPrice < 0)
        throw runtime_error("Invalid unit price");
    if (quantity <= 0)
        throw runtime_error("Invalid purchased quantity");

    this->id = id;
    this->customerId = customerId;
    this->productId = productId;
    this->productName = productName;
    this->unitPrice = unitPrice;
    this->quantity = quantity;
    setReturnedQuantity(returnedQuantity);
    setDeliveryStatus(deliveryStatus);
}

string Order::getId() const { return id; }
string Order::getCustomerId() const { return customerId; }
string Order::getProductId() const { return productId; }
string Order::getProductName() const { return productName; }
double Order::getUnitPrice() const { return unitPrice; }
int Order::getQuantity() const { return quantity; }
int Order::getReturnedQuantity() const { return returnedQuantity; }
string Order::getDeliveryStatus() const { return deliveryStatus; }

void Order::setReturnedQuantity(int quantity)
{
    if (quantity < 0 || quantity > this->quantity)
        throw runtime_error("Invalid returned quantity");
    returnedQuantity = quantity;
}

void Order::setDeliveryStatus(const string& status)
{
    if (status != "pending" && status != "delivered")
        throw runtime_error("Invalid delivery status");
    deliveryStatus = status;
}

OrderNode::OrderNode(const Order& order)
{
    data = order;
    Next = nullptr;
}

OrderList::OrderList()
{
    head = nullptr;
}

void OrderList::clear()
{
    while (head != nullptr)
    {
        OrderNode* temp = head;
        head = head->Next;
        delete temp;
    }
}

OrderList::~OrderList()
{
    clear();
}

string OrderList::generateId() const
{
    int counter = 1;
    while (true)
    {
        string number = to_string(counter);
        if (number.length() < 4)
            number = string(4 - number.length(), '0') + number;
        string id = "O" + number;
        if (findOrder(id) == nullptr)
            return id;
        if (counter == INT_MAX)
            throw runtime_error("No available order IDs");
        counter++;
    }
}

Order* OrderList::findOrder(const string& id)
{
    string normalizedId = id;
    for (char& ch : normalizedId)
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    OrderNode* current = head;
    while (current != nullptr)
    {
        if (current->data.getId() == normalizedId)
            return &current->data;
        current = current->Next;
    }
    return nullptr;
}

const Order* OrderList::findOrder(const string& id) const
{
    string normalizedId = id;
    for (char& ch : normalizedId)
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    const OrderNode* current = head;
    while (current != nullptr)
    {
        if (current->data.getId() == normalizedId)
            return &current->data;
        current = current->Next;
    }
    return nullptr;
}

void OrderList::visitOrders(const function<void(const Order&)>& visitor) const
{
    const OrderNode* current = head;
    while (current != nullptr)
    {
        visitor(current->data);
        current = current->Next;
    }
}

void OrderList::setReturnedQuantity(const string& id, int quantity)
{
    Order* order = findOrder(id);
    if (order == nullptr)
        throw runtime_error("Order not found");
    order->setReturnedQuantity(quantity);
}

void OrderList::setDeliveryStatus(const string& id, const string& status)
{
    Order* order = findOrder(id);
    if (order == nullptr)
        throw runtime_error("Order not found");
    order->setDeliveryStatus(status);
}

bool OrderList::buyProduct(const Session& session, const string& productId,
                           int quantity, ProductList& inventory, string& newOrderId)
{
    if (session.getRole() != CUSTOMER || session.getAccountId().empty())
        throw runtime_error("Only signed-in customers can buy products");
    if (quantity <= 0)
        throw runtime_error("Quantity must be greater than zero");

    Product* product = inventory.findProduct(productId);
    if (product == nullptr)
        throw runtime_error("Product not found");
    if (quantity > product->getStock())
        throw runtime_error("Not enough stock");

    string id = generateId();
    Order order(id, session.getAccountId(), product->getId(), product->getName(),
                product->getPrice(), quantity, 0, "pending");
    OrderNode* newNode = new OrderNode(order);
    int previousStock = product->getStock();

    newNode->Next = head;
    head = newNode;

    try
    {
        inventory.adjustStock(productId, -quantity);
        inventory.saveProducts();
        saveOrders();
    }
    catch (const exception&)
    {
        head = newNode->Next;
        delete newNode;
        try
        {
            inventory.adjustStock(productId, previousStock - product->getStock());
            inventory.saveProducts();
            saveOrders();
        }
        catch (const exception&)
        {
            throw runtime_error("Purchase failed and restoring saved data also failed");
        }
        throw runtime_error("Purchase failed; previous data restored");
    }
    newOrderId = id;
    return true;
}

void OrderList::displayReceipt(const Session& session, ostream& out) const
{
    if (session.getRole() != CUSTOMER || session.getAccountId().empty())
        throw runtime_error("Only signed-in customers can view receipts");

    bool found = false;
    const OrderNode* current = head;
    while (current != nullptr)
    {
        const Order& order = current->data;
        if (order.getCustomerId() == session.getAccountId())
        {
            found = true;
            double priceEGP = order.getUnitPrice() / 100.0;
            out << "\nOrder ID: " << order.getId()
                << "\nProduct: " << order.getProductName()
                << "\nUnit price: " << fixed << setprecision(2) << priceEGP << " EGP"
                << "\nQuantity: " << order.getQuantity()
                << "\nReturned quantity: " << order.getReturnedQuantity()
                << "\nOriginal total: " << priceEGP * order.getQuantity() << " EGP"
                << "\nDelivery status: " << order.getDeliveryStatus() << '\n';
        }
        current = current->Next;
    }
    if (!found)
        out << "No orders found for this customer.\n";
}

void OrderList::saveOrders() const
{
    SafeFile file("data/orders.txt");
    ofstream& out = file.output();

    const OrderNode* current = head;
    while (current != nullptr)
    {
        const Order& order = current->data;
        out << order.getId() << '|'
            << order.getCustomerId() << '|'
            << order.getProductId() << '|'
            << order.getProductName() << '|'
            << setprecision(17) << order.getUnitPrice() << '|'
            << order.getQuantity() << '|'
            << order.getReturnedQuantity() << '|'
            << order.getDeliveryStatus() << '\n';
        current = current->Next;
    }
    file.commit();
}

void OrderList::loadOrders()
{
    ifstream in("data/orders.txt");
    if (!in.is_open())
        throw runtime_error("Failed to open orders.txt for reading");

    OrderList loaded;
    OrderNode* tail = nullptr;
    string line;
    while (getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        istringstream row(line);
        string id, customerId, productId, productName;
        string priceText, quantityText, returnedText, status;
        if (!getline(row, id, '|') || !getline(row, customerId, '|') ||
            !getline(row, productId, '|') || !getline(row, productName, '|') ||
            !getline(row, priceText, '|') || !getline(row, quantityText, '|') ||
            !getline(row, returnedText, '|') || !getline(row, status) ||
            status.find('|') != string::npos)
            throw runtime_error("Malformed order record: " + line);

        double price;
        int quantity, returnedQuantity;
        char extra;
        istringstream p(priceText), q(quantityText), r(returnedText);
        if (!(p >> price) || (p >> extra) ||
            !(q >> quantity) || (q >> extra) ||
            !(r >> returnedQuantity) || (r >> extra))
            throw runtime_error("Invalid number in orders.txt: " + id);

        if (loaded.findOrder(id) != nullptr)
            throw runtime_error("Duplicate order ID: " + id);

        Order order(id, customerId, productId, productName, price,
                    quantity, returnedQuantity, status);
        OrderNode* newNode = new OrderNode(order);
        if (loaded.head == nullptr)
            loaded.head = newNode;
        else
            tail->Next = newNode;
        tail = newNode;
    }
    if (!in.eof() || in.bad())
        throw runtime_error("Failed to read orders.txt");

    clear();
    head = loaded.head;
    loaded.head = nullptr;
}
