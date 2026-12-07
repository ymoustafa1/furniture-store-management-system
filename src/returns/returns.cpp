#include <iostream>
#include <string>
#include "returns.h"
#include "inventory.h"
#include "accounts.h"
#include "orders.h"

using namespace std;

bool ReturnService::returnProduct(const Session& session, const string& orderId, int quantity, ProductList& inventory, OrderList& orders)
{
    
    if (session.getRole() != CUSTOMER)
    {
        throw runtime_error("Only customers can return products.");
    }
    
    if(session.getAccountId() == "")
    {
        throw runtime_error("Invalid session: account ID is empty.");
    }

    if (quantity <= 0)
    {
        throw runtime_error("Return quantity must be greater than zero.");
    }

    Order* order = orders.findOrder(orderId);
    
    if (order == nullptr)
    {
        throw runtime_error("Order not found.");
    }
    
    if(order->getCustomerId() != session.getAccountId())
    {
        throw runtime_error("This order doesn't belong to the current customer.");
    }

    int previousQuantity = order->getReturnedQuantity();
    int remainingQuantity = order->getQuantity() - previousQuantity;
    
    if (quantity > remainingQuantity)
    {
        throw runtime_error("Return quantity can't exceed the remaining quantity of the order.");
    }

    string productId = order->getProductId();
    Product* product = inventory.findProduct(productId);
    
    if (product == nullptr)
    {
        throw runtime_error("Product not found in inventory.");
    }

    int totalReturnedQuantity = previousQuantity + quantity;
    int previousStock = product->getStock();


    try
    {
        orders.setReturnedQuantity(orderId, totalReturnedQuantity); 
        inventory.adjustStock(productId, quantity);

        orders.saveOrders();
        inventory.saveProducts();
    }
    catch (const runtime_error&)
    {

        try
        {
            orders.setReturnedQuantity(orderId, previousQuantity); 
            inventory.adjustStock(productId, previousStock - product->getStock());
            
            orders.saveOrders();
            inventory.saveProducts();
        }
        catch (const runtime_error&)
        {
            throw runtime_error("Return failed and restoring previous data also failed.");
        }

        throw runtime_error("Return failed cuz updated data could not be saved and previous data restored.");
    }

    return true;
}