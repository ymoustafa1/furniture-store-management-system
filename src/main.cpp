// Group 08 - Furniture Store Management System
// Main menu integration template (C++17)
// Business logic belongs in the module classes, not in this file.

#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include "accounts/accounts.h"
#include "inventory/inventory.h"

// TODO: Enable these after Order and OrderList are implemented.
// #include "../purchases/orders.h"
// #include "../returns/returns.h"
// #include "../delivery-and-reports/report.h"

using namespace std;

// Menu helper functions
string readLine(const string& prompt);
int readInt(const string& prompt);
void customerMenu(Session& session, AccountStore& accounts, ProductList& inventory);
void adminMenu(Session& session, AccountStore& accounts, ProductList& inventory);

int main()
{
    AccountStore accounts;
    ProductList inventory;
    // TODO: OrderList orders;
    // TODO: ReturnService returns;
    // TODO: DeliveryReports reports;

    // Load once at startup. Do not continue with missing/invalid data.
    try
    {
        accounts.loadCustomers();
        accounts.loadAdmins();
        inventory.loadProducts();
        // TODO: orders.loadOrders();
    }
    catch (const exception& e)
    {
        cerr << "Startup error: " << e.what() << '\n';
        return 1;
    }

    Session session("", NONE);

    while (true)
    {
        cout << "\n=====================================\n"
             << "   FURNITURE STORE MANAGEMENT SYSTEM\n"
             << "=====================================\n"
             << "1. Customer sign in\n"
             << "2. Customer registration\n"
             << "3. Admin sign in\n"
             << "0. Exit\n";

        try
        {
            int choice = readInt("Enter choice: ");
            switch (choice)
            {
                case 1: // Customer sign in
                {
                    string username = readLine("Username: ");
                    string password = readLine("Password: ");
                    session = accounts.signInCustomer(username, password);
                    if (session.getRole() == CUSTOMER)
                    {
                        cout << "Customer sign in successful.\n";
                        // TODO: Pass orders, returns and reports by reference too.
                        customerMenu(session, accounts, inventory);
                    }
                    else
                        cout << "Sign in unsuccessful.\n";
                    accounts.logout(session);
                    break;
                }
                case 2: // Customer registration
                {
                    // TODO: Read name, username and password using readLine().
                    // accounts.registerCustomer(name, username, password);
                    // accounts.saveCustomers(); // Saving is handled here.
                    // TODO: Print success only after save succeeds.
                    cout << "Registration integration pending.\n";
                    break;
                }
                case 3: // Admin sign in
                {
                    string username = readLine("Username: ");
                    string password = readLine("Password: ");
                    session = accounts.signInAdmin(username, password);
                    if (session.getRole() == ADMIN)
                    {
                        cout << "Admin sign in successful.\n";
                        // TODO: Pass orders and reports by reference too.
                        adminMenu(session, accounts, inventory);
                    }
                    else
                        cout << "Sign in unsuccessful.\n";
                    accounts.logout(session);
                    break;
                }
                case 0:
                    // TODO: All mutations should already have been saved.
                    cout << "Goodbye!\n";
                    return 0;
                default:
                    cout << "Invalid choice.\n";
            }
        }
        catch (const exception& e)
        {
            accounts.logout(session);
            if (cin.eof()) return 0;
            cerr << "Error: " << e.what() << '\n';
        }
        if (cin.eof()) return 0;
    }
}

// CUSTOMER MENU
// TODO: Add OrderList&, ReturnService& and DeliveryReports& parameters
// to the declaration, definition and call in main().
void customerMenu(Session& session, AccountStore& accounts, ProductList& inventory)
{
    (void)inventory; // Remove after enabling inventory calls below.
    while (session.getRole() == CUSTOMER)
    {
        cout << "\n========== CUSTOMER MENU ==========\n"
             << "1. Display available products\n"
             << "2. Buy a product\n"
             << "3. Return a product\n"
             << "4. Display my receipts\n"
             << "5. View delivery status\n"
             << "0. Log out\n";

        try
        {
            int choice = readInt("Enter choice: ");
            switch (choice)
            {
                case 1: // Display products with stock > 0, including dimensions
                {
                    // inventory.displayProducts(true);
                    cout << "Display products integration pending.\n";
                    break;
                }
                case 2: // Buy product
                {
                    // TODO: Read productId and quantity.
                    // TODO: Declare string newOrderId;
                    // orders.buyProduct(session, productId, quantity, inventory, newOrderId);
                    // TODO: OrderList validates ID/quantity/stock, deducts stock,
                    // creates order and saves products + orders (or rolls back).
                    // TODO: Display new order ID after success.
                    cout << "Purchase integration pending.\n";
                    break;
                }
                case 3: // Return previously purchased product
                {
                    // TODO: Read orderId and quantity.
                    // if (returns.returnProduct(session, orderId, quantity, inventory, orders))
                    //     cout << "Return successful.\n";
                    // ReturnService already saves both files on success.
                    cout << "Return integration pending.\n";
                    break;
                }
                case 4: // Customer's actual receipts
                {
                    // orders.displayReceipt(session, cout);
                    // TODO: Print only this customer's orders.
                    cout << "Receipt integration pending.\n";
                    break;
                }
                case 5: // Pending or delivered
                {
                    // TODO: Read orderId.
                    // reports.displayDeliveryStatus(session, orderId, orders);
                    cout << "Delivery status integration pending.\n";
                    break;
                }
                case 0:
                    accounts.logout(session);
                    cout << "Logged out.\n";
                    return; // Return to main menu; do not call main again.
                default:
                    cout << "Invalid choice.\n";
            }
        }
        catch (const exception& e)
        {
            if (cin.eof()) return;
            cerr << "Error: " << e.what() << '\n';
        }
    }
}

// ADMIN MENU
// TODO: Add OrderList& and DeliveryReports& parameters to the declaration,
// definition and call in main().
void adminMenu(Session& session, AccountStore& accounts, ProductList& inventory)
{
    (void)inventory; // Remove after enabling inventory calls below.
    while (session.getRole() == ADMIN)
    {
        cout << "\n============ ADMIN MENU ============\n"
             << "1. Display all products\n"
             << "2. Add product\n"
             << "3. Adjust product information\n"
             << "4. Delete product\n"
             << "5. Low-stock report\n"
             << "6. Customer order count\n"
             << "7. Update delivery status\n"
             << "8. View delivery status\n"
             << "0. Log out\n";

        try
        {
            int choice = readInt("Enter choice: ");
            switch (choice)
            {
                case 1: // Includes zero-stock products and dimensions
                {
                    // inventory.displayProducts(false);
                    cout << "Display products integration pending.\n";
                    break;
                }
                case 2: // Add product with automatically generated ID
                {
                    // TODO: Read name, price, stock, length, width, height.
                    // Product draft("", name, price, stock, length, width, height, true);
                    // string newId;
                    // inventory.addProduct(draft, newId);
                    // addProduct already saves products.txt.
                    // TODO: Print the new product ID after success.
                    cout << "Add product integration pending.\n";
                    break;
                }
                case 3: // Modify product by ID
                {
                    // TODO: Read productId.
                    // Product* product = inventory.findProduct(productId);
                    // TODO: Reject nullptr or inactive product; read updated information.
                    // Product draft = *product; // Edit a copy, not the stored record.
                    // draft.setName(name); draft.setPrice(price); draft.setStock(stock);
                    // draft.setLengthCm(length); draft.setWidthCm(width); draft.setHeightCm(height);
                    // inventory.editProduct(productId, draft);
                    // editProduct already saves products.txt.
                    cout << "Adjust product integration pending.\n";
                    break;
                }
                case 4: // Delete/retire product by ID
                {
                    // TODO: Read productId.
                    // inventory.deleteProduct(productId);
                    // deleteProduct already saves products.txt.
                    cout << "Delete product integration pending.\n";
                    break;
                }
                case 5: // Stock strictly below the given threshold
                {
                    // TODO: Read threshold with readInt().
                    // reports.lowStockReport(threshold, inventory);
                    cout << "Low-stock report integration pending.\n";
                    break;
                }
                case 6: // Count orders belonging to a specified customer
                {
                    // TODO: Read customerId; declare int count = 0;
                    // if (reports.customerOrderCount(customerId, accounts, orders, count))
                    //     cout << "Number of orders: " << count << '\n';
                    cout << "Order count integration pending.\n";
                    break;
                }
                case 7: // Update status: pending or delivered
                {
                    // TODO: Read orderId and status (pending/delivered).
                    // if (reports.updateDeliveryStatus(session, orderId, status, orders))
                    //     cout << "Delivery status updated.\n";
                    // DeliveryReports already saves orders.txt on success.
                    cout << "Update delivery integration pending.\n";
                    break;
                }
                case 8: // View any order's delivery status
                {
                    // TODO: Read orderId.
                    // reports.displayDeliveryStatus(session, orderId, orders);
                    cout << "View delivery integration pending.\n";
                    break;
                }
                case 0:
                    accounts.logout(session);
                    cout << "Logged out.\n";
                    return;
                default:
                    cout << "Invalid choice.\n";
            }
        }
        catch (const exception& e)
        {
            if (cin.eof()) return;
            cerr << "Error: " << e.what() << '\n';
        }
    }
}

// INPUT HELPERS
// getline everywhere avoids leftover newline problems from mixing cin >> and getline.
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
    string input = readLine(prompt);
    istringstream stream(input);
    int value;
    char extra;
    if (!(stream >> value) || (stream >> extra))
        throw invalid_argument("Enter a valid whole number.");
    return value;
}
