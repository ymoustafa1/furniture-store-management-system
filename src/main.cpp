#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include "accounts/accounts.h"
#include "inventory/inventory.h"
#include "purchases/orders.h"
#include "returns/returns.h"
#include "delivery-and-reports/report.h"

using namespace std;

string readLine(const string& prompt);
int readInt(const string& prompt);
double readPrice(const string& prompt);
bool retryAction(const string& menu);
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

void login(AccountStore& accounts, ProductList& inventory,
           OrderList& orders, ReturnService& returns,
           DeliveryReports& reports)
{
    while (true)
    {
        cout << "\n===== FURNITURE STORE =====\n"
             << "1. Login\n"
             << "2. Customer registration\n"
             << "0. Exit\n";

        Session session("", NONE);

        try
        {
            int choice = readInt("Enter choice: ");

            if (choice == 0)
                return;

            if (choice == 1)
            {
                if (choice == 1)
                {
                    string username = readLine("Username or account ID: ");
                    string password = readLine("Password: ");

                    try
                    {
                        session = accounts.signInCustomer(username, password);
                    }
                    catch (const runtime_error&)
                    {
                        session = accounts.signInAdmin(username, password);
                    }

                    if (session.getRole() == CUSTOMER)
                    {
                        cout << "Customer login successful.\n";
                        customerMenu(session, inventory, orders, returns, reports);
                    }
                    else if (session.getRole() == ADMIN)
                    {
                        cout << "Admin login successful.\n";
                        adminMenu(session, accounts, inventory, orders, reports);
                    }

                    accounts.logout(session);
                }
            }
            else if (choice == 2)
            {
                    string name = readLine("Full name: ");
                    string username = readLine("Username: ");
                    string password = readLine("Password: ");

                    if (accounts.getAdminStore()->search_username(username))
                        throw runtime_error("Username already taken.");

                    accounts.registerCustomer(name, username, password);
                    cout << "Registration successful. You can now log in.\n";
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
             << "6. Search products by name\n"
             << "0. Logout\n";

        int choice;
        try
        {
            choice = readInt("Enter choice: ");
        }
        catch (const exception& e)
        {
            if (cin.eof() || cin.bad())
                return;
            cout << e.what() << '\n';
            continue;
        }
        if (choice == 0)
            return;
        if (choice < 1 || choice > 6)
        {
            cout << "Invalid choice.\n";
            continue;
        }

        bool retry = true;
        while (retry)
        {
            retry = false;
            try
            {
                switch (choice)
                {
                    case 1:
                        inventory.displayProducts(true);
                        break;
                    case 2:
                    {
                        string productId = readLine("Product ID: ");
                        for (char& ch : productId)
                            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
                        int quantity = readInt("Quantity: ");
                        string newOrderId;
                        orders.buyProduct(session, productId, quantity, inventory, newOrderId);
                        cout << "New order ID: " << newOrderId << '\n';
                        break;
                    }
                    case 3:
                    {
                        string orderId = readLine("Order ID: ");
                        for (char& ch : orderId)
                            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
                        int quantity = readInt("Quantity to return: ");
                        returns.returnProduct(session, orderId, quantity, inventory, orders);
                        cout << "Return successful.\n";
                        break;
                    }
                    case 4:
                        orders.displayReceipt(session);
                        break;
                    case 5:
                    {
                        string orderId = readLine("Order ID: ");
                        for (char& ch : orderId)
                            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
                        if (!reports.displayDeliveryStatus(session, orderId, orders))
                            throw runtime_error("Could not display delivery status.");
                        break;
                    }
                    case 6:
                    {
                        string query = readLine("Product name: ");
                        if (query.find_first_not_of(" \t") == string::npos)
                            throw invalid_argument("Enter a product name to search.");
                        for (char& ch : query)
                            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
                        bool found = false;
                        inventory.visitProducts([&](const Product& product) {
                            string name = product.getName();
                            for (char& ch : name)
                                ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
                            if (product.getStock() > 0 && name.find(query) != string::npos)
                            {
                                cout << '\n';
                                product.display();
                                found = true;
                            }
                        });
                        if (!found)
                            cout << "No available products match your search.\n";
                        break;
                    }
                }
            }
            catch (const exception& e)
            {
                if (cin.eof() || cin.bad())
                    return;
                cout << e.what() << '\n';
                retry = retryAction("customer");
                if (cin.eof() || cin.bad())
                    return;
            }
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
             << "9. Delete customer\n"
             << "10. Add admin\n"
             << "0. Logout\n";

        int choice;
        try
        {
            choice = readInt("Enter choice: ");
        }
        catch (const exception& e)
        {
            if (cin.eof() || cin.bad())
                return;
            cout << e.what() << '\n';
            continue;
        }

        if (choice == 0)
            return;
        if (choice < 1 || choice > 10)
        {
            cout << "Invalid choice.\n";
            continue;
        }

        bool retry = true;
        while (retry)
        {
            retry = false;
            try
            {
                switch (choice)
                {
                    case 1:
                        inventory.displayProducts(false);
                        break;
                    case 2:
                    {
                        Product draft;
                        draft.setName(readLine("Product name: "));
                        draft.setPrice(readPrice("Price (EGP): "));
                        draft.setStock(readInt("Stock: "));
                        draft.setLengthCm(readInt("Length (cm): "));
                        draft.setWidthCm(readInt("Width (cm): "));
                        draft.setHeightCm(readInt("Height (cm): "));
                        string newId;
                        inventory.addProduct(draft, newId);
                        cout << "Product added. ID: " << newId << '\n';
                        break;
                    }
                    case 3:
                    {
                        string id = readLine("Product ID: ");
                        Product* product = inventory.findProduct(id);
                        if (product == nullptr)
                            throw invalid_argument("Product not found.");

                        while (true)
                        {
                            cout << '\n';
                            product->display();
                            cout << "\nEdit: 1. Name  2. Price  3. Stock  4. Length  5. Width  6. Height  0. Back\n";
                            try
                            {
                                int field = readInt("Enter choice: ");
                                if (field == 0)
                                    break;
                                if (field < 1 || field > 6)
                                    throw invalid_argument("Invalid choice.");
                                bool retryField = true;
                                while (retryField)
                                {
                                    retryField = false;
                                    try
                                    {
                                        Product draft = *product;
                                        switch (field)
                                        {
                                            case 1: draft.setName(readLine("New name: ")); break;
                                            case 2: draft.setPrice(readPrice("New price (EGP): ")); break;
                                            case 3: draft.setStock(readInt("New stock: ")); break;
                                            case 4: draft.setLengthCm(readInt("New length (cm): ")); break;
                                            case 5: draft.setWidthCm(readInt("New width (cm): ")); break;
                                            case 6: draft.setHeightCm(readInt("New height (cm): ")); break;
                                        }
                                        inventory.editProduct(id, draft);
                                        cout << "Product updated.\n";
                                    }
                                    catch (const exception& e)
                                    {
                                        if (cin.eof() || cin.bad())
                                            return;
                                        cout << e.what() << '\n';
                                        retryField = retryAction("edit");
                                        if (cin.eof() || cin.bad())
                                            return;
                                    }
                                }
                            }
                            catch (const exception& e)
                            {
                                if (cin.eof() || cin.bad())
                                    return;
                                cout << e.what() << "\nChoose a field to retry, or 0 to go back.\n";
                            }
                        }
                        break;
                    }
                    case 4:
                        inventory.deleteProduct(readLine("Product ID: "), orders);
                        cout << "Product deleted.\n";
                        break;
                    case 5:
                    {
                        int threshold = readInt("Stock threshold: ");
                        if (threshold < 0)
                            throw invalid_argument("Threshold must be 0 or greater.");
                        reports.lowStockReport(threshold, inventory);
                        break;
                    }
                    case 6:
                    {
                        string customerId = readLine("Customer ID: ");
                        if (!customerId.empty())
                            customerId[0] = static_cast<char>(toupper(static_cast<unsigned char>(customerId[0])));
                        int count;
                        if (!reports.customerOrderCount(customerId, accounts, orders, count))
                            throw runtime_error("Could not get customer order count.");
                        cout << "Order count for " << customerId << ": " << count << '\n';
                        break;
                    }
                    case 9:
                    {
                        string id = readLine("Customer ID: ");
                        Customer removed = accounts.getCustomerStore()->search(id);
                        accounts.getCustomerStore()->deleteCustomer(id);
                        try { accounts.saveCustomers(); }
                        catch (...) { accounts.getCustomerStore()->insert(removed); throw; }
                        cout << "Customer deleted.\n";
                        break;
                    }
                    case 10:
                    {
                        string username = readLine("New admin username: ");
                        string password = readLine("New admin password (at least 8 characters): ");
                        accounts.registerAdmin(username, password);
                        cout << "Admin added. ID: "
                             << accounts.signInAdmin(username, password).getAccountId() << '\n';
                        break;
                    }
                    case 7:
                    case 8:
                    {
                        string orderId = readLine("Order ID: ");
                        for (char& ch : orderId)
                            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
                        if (choice == 7)
                        {
                            string status = readLine("New status (pending or delivered): ");
                            if (!reports.updateDeliveryStatus(session, orderId, status, orders))
                                throw runtime_error("Could not update delivery status.");
                        }
                        else if (!reports.displayDeliveryStatus(session, orderId, orders))
                            throw runtime_error("Could not display delivery status.");
                        break;
                    }
                }
            }
            catch (const exception& e)
            {
                if (cin.eof() || cin.bad())
                    return;
                cout << e.what() << '\n';
                while (true)
                {
                    try
                    {
                        int next = readInt("1. Retry  0. Back to admin menu: ");
                        if (next == 0 || next == 1)
                        {
                            retry = next == 1;
                            break;
                        }
                        cout << "Invalid choice.\n";
                    }
                    catch (const exception& inputError)
                    {
                        if (cin.eof() || cin.bad())
                            return;
                        cout << inputError.what() << '\n';
                    }
                }
            }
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


double readPrice(const string& prompt)
{
    string input = readLine(prompt);
    size_t dot = input.find('.');
    string pounds = input.substr(0, dot);
    string fraction = dot == string::npos ? "" : input.substr(dot + 1);
    if (pounds.empty() || (dot != string::npos && (fraction.empty() || fraction.size() > 2)) ||
        pounds.find_first_not_of("0123456789") != string::npos ||
        fraction.find_first_not_of("0123456789") != string::npos || pounds.size() > 9)
        throw invalid_argument("Enter a valid price in EGP with up to two decimal places.");
    long long whole = stoll(pounds);
    int piastres = fraction.empty() ? 0 : stoi(fraction) * (fraction.size() == 1 ? 10 : 1);
    return static_cast<double>(whole * 100 + piastres);
}


bool retryAction(const string& menu)
{
    while (true)
    {
        try
        {
            int choice = readInt("1. Retry  0. Back to " + menu + " menu: ");
            if (choice == 0 || choice == 1)
                return choice == 1;
            cout << "Invalid choice.\n";
        }
        catch (const exception& e)
        {
            if (cin.eof() || cin.bad())
                return false;
            cout << e.what() << '\n';
        }
    }
}
