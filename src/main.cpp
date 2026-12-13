#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include "accounts/accounts.h"
#include "inventory/inventory.h"
#include "purchases/orders.h"
#include "returns/returns.h"
#include "delivery-and-reports/report.h"

using namespace std;

string readLine(const string& prompt);
int readInt(const string& prompt);
void login(AccountStore& accounts, ProductList& inventory, OrderList& orders,
           ReturnService& returns, DeliveryReports& reports);
void customerMenu(const Session& session, ProductList& inventory,
                  OrderList& orders, ReturnService& returns, DeliveryReports& reports);
void adminMenu(const Session& session, AccountStore& accounts,
               ProductList& inventory, OrderList& orders, DeliveryReports& reports);

int main()
{
    AccountStore accounts;
    ProductList inventory;
    OrderList orders;
    ReturnService returns;
    DeliveryReports reports;

    try
    {
        accounts.loadCustomers();
        accounts.loadAdmins();
        inventory.loadProducts();
        orders.loadOrders();

        login(accounts, inventory, orders, returns, reports);
    }
    catch (const exception& e)
    {
        cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}

void login(AccountStore& accounts, ProductList& inventory, OrderList& orders,
           ReturnService& returns, DeliveryReports& reports)
{
    while (true)
    {
        cout << "\n===== FURNITURE STORE =====\n"
             << "1. Customer login\n"
             << "2. Customer registration\n"
             << "3. Admin login\n"
             << "0. Exit\n";

        Session session("", NONE);

        try
        {
            int choice = readInt("Enter choice: ");

            if (choice == 0)
                return;

            if (choice == 1 || choice == 3)
            {
                string username = readLine("Username: ");
                string password = readLine("Password: ");

                if (choice == 1)
                    session = accounts.signInCustomer(username, password);
                else
                    session = accounts.signInAdmin(username, password);

                if (session.getRole() == CUSTOMER)
                    customerMenu(session, inventory, orders, returns, reports);
                else if (session.getRole() == ADMIN)
                    adminMenu(session, accounts, inventory, orders, reports);

                accounts.logout(session);
            }
            else if (choice == 2)
            {
                // TODO: Read customer details, register the customer and save customers.
                cout << "Not implemented yet.\n";
            }
            else
                cout << "Invalid choice.\n";
        }
        catch (const exception& e)
        {
            accounts.logout(session);
            if (cin.eof() || cin.bad())
                return;
            cout << e.what() << '\n';
        }
    }
}

void customerMenu(const Session& session, ProductList& inventory,
                  OrderList& orders, ReturnService& returns, DeliveryReports& reports)
{
    while (true)
    {
        cout << "\n===== CUSTOMER MENU =====\n"
             << "1. Display available products\n"
             << "2. Buy a product\n"
             << "3. Return a product\n"
             << "4. Display my receipts\n"
             << "5. View delivery status\n"
             << "0. Logout\n";

        try
        {
            switch (readInt("Enter choice: "))
            {
                case 1:
                    inventory.displayProducts(true);
                    break;
                case 2:
                {
                    string productId = readLine("Product ID: ");
                    int quantity = readInt("Quantity: ");
                    string newOrderId;
                    orders.buyProduct(session, productId, quantity, inventory, newOrderId);
                    cout << "New order id is: " << newOrderId;
                }
                break;
                case 3:
                {
                    string orderId = readLine("Order ID: ");
                    int quantity = readInt("Quantity to return: ");
                    returns.returnProduct(session, orderId, quantity, inventory, orders);
                    cout << "Return successful";
                }
                break;
                  
                case 4:
                    orders.displayReceipt(session);
                    break;
                case 5:
                {
                    string orderId = readLine("Order ID: ");
                    reports.displayDeliveryStatus(session, orderId, orders);
                }
                    break;
                case 0:
                    return;
                default:
                    cout << "Invalid choice.\n";
            }
        }
        catch (const exception& e)
        {
            if (cin.eof() || cin.bad())
                return;
            cout << e.what() << '\n';
        }
    }
}

void adminMenu(const Session& session, AccountStore& accounts,
               ProductList& inventory, OrderList& orders, DeliveryReports& reports)
{
    while (true)
    {
        cout << "\n===== ADMIN MENU =====\n"
             << "1. Display all products\n"
             << "2. Add product\n"
             << "3. Adjust product information\n"
             << "4. Delete product\n"
             << "5. Low-stock report\n"
             << "6. Customer order count\n"
             << "7. Update delivery status\n"
             << "8. View delivery status\n"
             << "0. Logout\n";

        try
        {
            switch (readInt("Enter choice: "))
            {
                case 1:
                    inventory.displayProducts(false);
                    break;
                case 2:
                    // TODO: Read product details, create a draft and call inventory.addProduct.
                    cout << "Not implemented yet.\n";
                    break;
                case 3:
                    // TODO: Find the product, edit a copy of it and call inventory.editProduct.
                    cout << "Not implemented yet.\n";
                    break;
                case 4:
                    // TODO: Read product ID and call inventory.deleteProduct.
                    cout << "Not implemented yet.\n";
                    break;
                case 5:
                    // TODO: Read stock threshold and call reports.lowStockReport.
                    cout << "Not implemented yet.\n";
                    break;
                case 6:
                    // TODO: Read customer ID, call reports.customerOrderCount and display the count.
                    cout << "Not implemented yet.\n";
                    break;
                case 7:
                    // TODO: Read order ID and new status, then call reports.updateDeliveryStatus.
                    cout << "Not implemented yet.\n";
                    break;
                case 8:
                    // TODO: Read order ID and call reports.displayDeliveryStatus.
                    cout << "Not implemented yet.\n";
                    break;
                case 0:
                    return;
                default:
                    cout << "Invalid choice.\n";
            }
        }
        catch (const exception& e)
        {
            if (cin.eof() || cin.bad())
                return;
            cout << e.what() << '\n';
        }
    }
}

string readLine(const string& prompt)
{
    cout << prompt;
    string input;
    if (!getline(cin, input))
        throw runtime_error("Unable to read input.");
    return input;
}

int readInt(const string& prompt)
{
    istringstream input(readLine(prompt));
    int value;
    char extra;
    if (!(input >> value) || (input >> extra))
        throw invalid_argument("Enter a valid whole number.");
    return value;
}
