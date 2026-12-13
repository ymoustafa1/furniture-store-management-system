#include "accounts.h"
#include "../safe_file.h"
#include <cctype>
#include <sstream>

static bool sameUsername(const string& left, const string& right)
{
    if (left.size() != right.size())
        return false;
    for (size_t i = 0; i < left.size(); ++i)
        if (tolower(static_cast<unsigned char>(left[i])) !=
            tolower(static_cast<unsigned char>(right[i])))
            return false;
    return true;
}


Customer::Customer(string id, string name, string username, string password)
{
    this->name = name;
    this->username = username;
    this->password = password;
    this->id = id;
}

Admin::Admin(string id, string username, string password)
{
    this->id = id;
    this->username = username;
    this->password = password;
}

void CustomerStore::insert(Customer C)
{
    Cnode* CN = new Cnode();
    CN->C = C;
    CN->next = nullptr;

    if (customer_head == nullptr)
    {
        customer_head = CN;
        return;
    }

    Cnode* current = customer_head;
    while (current->next != nullptr)
    {
        current = current->next;
    }
    current->next = CN;
}

Customer& CustomerStore::search(string id)
{
    if (!id.empty())
        id[0] = static_cast<char>(toupper(static_cast<unsigned char>(id[0])));
    if (customer_head == nullptr)
    {
        throw runtime_error("Customer list empty , cannot search empty list");
    }

    Cnode* current = customer_head;
    while (current != nullptr)
    {
        if (current->C.getId() == id)
        {
            return current->C;
        }
        current = current->next;
    }
    throw runtime_error("Customer not found in list");
}

Customer& CustomerStore::search_username_password(string username, string password)
{
    if (customer_head == nullptr)
    {
        throw runtime_error("Customer list empty , cannot search empty list");
    }

    Cnode* current = customer_head;
    while (current != nullptr)
    {
        if (sameUsername(current->C.getUsername(), username) && current->C.getPassword() == password)
        {
            return current->C;
        }
        current = current->next;
    }
    throw runtime_error("Customer not found in list");
}

bool CustomerStore::search_username(string username)
{
    if (customer_head == nullptr)
    {
        return false;
    }

    Cnode* current = customer_head;
    while (current != nullptr)
    {
        if (sameUsername(current->C.getUsername(), username))
        {
            return true;
        }
        current = current->next;
    }
    return false;
}

void CustomerStore::deleteCustomer(string id)
{
    if (!id.empty())
        id[0] = static_cast<char>(toupper(static_cast<unsigned char>(id[0])));
    if (customer_head == nullptr)
    {
        throw runtime_error("Cannot delete from empty list");
    }

    if (customer_head->C.getId() == id)
    {
        Cnode* temp = customer_head;
        customer_head = customer_head->next;
        delete temp;
        return;
    }

    Cnode* current = customer_head;
    while (current->next != nullptr)
    {
        if (current->next->C.getId() == id)
        {
            Cnode* temp = current->next;
            current->next = current->next->next;
            delete temp;
            return;
        }
        current = current->next;
    }

    throw runtime_error("Customer not found, could not be deleted");
}

string CustomerStore::generateId()
{
    int counter = 1;

    while (true)
    {
        string number = to_string(counter);

        if (number.length() < 4)
        {
            number = string(4 - number.length(), '0') + number;
        }

        string id = "C" + number;

        bool exists = false;
        Cnode* current = customer_head;

        while (current != nullptr)
        {
            if (current->C.getId() == id)
            {
                exists = true;
                break;
            }

            current = current->next;
        }

        if (!exists)
        {
            ifstream ordersFile("data/orders.txt");
            string line;
            while (getline(ordersFile, line))
            {
                istringstream row(line);
                string orderId, customerId;
                if (getline(row, orderId, '|') && getline(row, customerId, '|') && customerId == id)
                {
                    exists = true;
                    break;
                }
            }
        }
        if (!exists)
            return id;

        counter++;
    }
}

void CustomerStore::display()
{
    if (customer_head == nullptr)
    {
        throw runtime_error("Empty list , could not display");
    }

    Cnode* current = customer_head;
    while (current != nullptr)
    {
        cout << current->C.getId() << "|" << current->C.getName() << "|" << current->C.getUsername() << "|" << current->C.getPassword() << "\n";
        current = current->next;
    }
}

void AdminStore::insert(Admin A)
{
    Anode* AN = new Anode();
    AN->A = A;
    AN->next = nullptr;

    if (admin_head == nullptr)
    {
        admin_head = AN;
        return;
    }

    Anode* current = admin_head;
    while (current->next != nullptr)
    {
        current = current->next;
    }
    current->next = AN;
}

Admin& AdminStore::search(string id)
{
    if (!id.empty())
        id[0] = static_cast<char>(toupper(static_cast<unsigned char>(id[0])));
    if (admin_head == nullptr)
    {
        throw runtime_error("Admin list empty , cannot search empty list");
    }

    Anode* current = admin_head;
    while (current != nullptr)
    {
        if (current->A.getId() == id)
        {
            return current->A;
        }
        current = current->next;
    }
    throw runtime_error("Admin not found in list");
}

Admin& AdminStore::search_username_password(string username, string password)
{
    if (admin_head == nullptr)
    {
        throw runtime_error("Admin list empty , cannot search empty list");
    }

    Anode* current = admin_head;
    while (current != nullptr)
    {
        if (sameUsername(current->A.getUsername(), username) && current->A.getPassword() == password)
        {
            return current->A;
        }
        current = current->next;
    }
    throw runtime_error("Admin not found in list");
}

bool AdminStore::search_username(string username)
{
    if (admin_head == nullptr)
    {
        return false;
    }

    Anode* current = admin_head;
    while (current != nullptr)
    {
        if (sameUsername(current->A.getUsername(), username))
        {
            return true;
        }
        current = current->next;
    }
    return false;
}

void AdminStore::deleteAdmin(string id)
{
    if (!id.empty())
        id[0] = static_cast<char>(toupper(static_cast<unsigned char>(id[0])));
    if (admin_head == nullptr)
    {
        throw runtime_error("Cannot delete from empty list");
    }

    if (admin_head->A.getId() == id)
    {
        Anode* temp = admin_head;
        admin_head = admin_head->next;
        delete temp;
        return;
    }

    Anode* current = admin_head;
    while (current->next != nullptr)
    {
        if (current->next->A.getId() == id)
        {
            Anode* temp = current->next;
            current->next = current->next->next;
            delete temp;
            return;
        }
        current = current->next;
    }

    throw runtime_error("Admin not found, could not be deleted");
}

string AdminStore::generateId()
{
    int counter = 1;

    while (true)
    {
        string number = to_string(counter);

        if (number.length() < 4)
        {
            number = string(4 - number.length(), '0') + number;
        }

        string id = "A" + number;

        bool exists = false;
        Anode* current = admin_head;

        while (current != nullptr)
        {
            if (current->A.getId() == id)
            {
                exists = true;
                break;
            }

            current = current->next;
        }

        if (!exists)
            return id;

        counter++;
    }
}

void AdminStore::display()
{
    if (admin_head == nullptr)
    {
        throw runtime_error("Empty list; could not display");
    }

    Anode* current = admin_head;
    while (current != nullptr)
    {
        cout << current->A.getId() << "|" << current->A.getUsername() << "|" << current->A.getPassword() << "\n";
        current = current->next;
    }
}

void AccountStore::saveCustomers()
{
    SafeFile file("data/customers.txt");
    ofstream& out = file.output();
    out << "Id|Name|Username|Password\n";
    for (Cnode* current = C.getCustomerHead(); current != nullptr; current = current->next)
        out << current->C.getId() << '|' << current->C.getName() << '|'
            << current->C.getUsername() << '|' << current->C.getPassword() << "|\n";
    file.commit();
}

void AccountStore::saveAdmins()
{
    SafeFile file("data/admins.txt");
    ofstream& out = file.output();
    out << "Id|Username|Password\n";
    for (Anode* current = A.getAdminHead(); current != nullptr; current = current->next)
        out << current->A.getId() << '|' << current->A.getUsername() << '|'
            << current->A.getPassword() << "|\n";
    file.commit();
}

void AccountStore::loadCustomers()
{
    ifstream CustomerIn("data/customers.txt");
    if (!CustomerIn.is_open())
    {
        throw runtime_error("Failed to open file.");
    }
    string dummy;
    getline(CustomerIn, dummy);

    string field;
    while (getline(CustomerIn, field, '|'))
    {
        while (!field.empty() && (field.front() == '\n' || field.front() == '\r'))
        {
            field.erase(0, 1);
        }

        if (field.empty())
        {
            if (CustomerIn.eof())
            {
                break;
            }
            continue;
        }

        string id = "";
        string name = "";
        string username = "";
        string password = "";

        for (int i = 0; i < 4; i++)
        {
            if (i > 0)
            {
                if (!getline(CustomerIn, field, '|'))
                {
                    throw runtime_error("Incomplete customer record in file.");
                }
            }

            switch (i)
            {
            case 0:
                id = field;
                break;
            case 1:
                name = field;
                break;
            case 2:
                username = field;
                break;
            case 3:
                password = field;
                break;
            default:
                break;
            }
        }

        Customer CX(id, name, username, password);
        C.insert(CX);
    }

    CustomerIn.close();
}

void AccountStore::loadAdmins()
{
    ifstream AdminIn("data/admins.txt");
    if (!AdminIn.is_open())
    {
        throw runtime_error("Failed to open file.");
    }
    string dummy;
    getline(AdminIn, dummy);
    string field;
    while (getline(AdminIn, field, '|'))
    {
        while (!field.empty() && (field.front() == '\n' || field.front() == '\r'))
        {
            field.erase(0, 1);
        }

        if (field.empty())
        {
            if (AdminIn.eof())
            {
                break;
            }
            continue;
        }

        string id = "";
        string username = "";
        string password = "";

        for (int i = 0; i < 3; i++)
        {
            if (i > 0)
            {
                if (!getline(AdminIn, field, '|'))
                {
                    throw runtime_error("Incomplete admin record in file.");
                }
            }

            switch (i)
            {
            case 0:
                id = field;
                break;
            case 1:
                username = field;
                break;
            case 2:
                password = field;
                break;
            default:
                break;
            }
        }

        Admin AX(id, username, password);
        A.insert(AX);
    }

    AdminIn.close();
}

void AccountStore::registerCustomer(string name, string username, string password)
{
    if (name.find_first_not_of(" \t\r\n") == string::npos ||
        username.find_first_not_of(" \t\r\n") == string::npos ||
        name.find_first_of("|\r\n") != string::npos ||
        username.find_first_of("|\r\n") != string::npos ||
        password.find_first_of("|\r\n") != string::npos)
    {
        throw runtime_error("Invalid name, username or password");
    }
    if (C.search_username(username) || A.search_username(username))
    {
        throw runtime_error("username already taken");
    }
    if (password.length() < 8)
    {
        throw runtime_error("password length must be at least 8 characters");
    }
    string id = C.generateId();
    Customer customer(id, name, username, password);
    C.insert(customer);
    try { saveCustomers(); }
    catch (...) { C.deleteCustomer(id); throw; }
}

void AccountStore::registerAdmin(string username, string password)
{
    if (username.find_first_not_of(" \t\r\n") == string::npos || username.find_first_of("|\r\n") != string::npos ||
        password.find_first_of("|\r\n") != string::npos)
    {
        throw runtime_error("Invalid username or password");
    }
    if (A.search_username(username) || C.search_username(username))
    {
        throw runtime_error("username already taken");
    }
    if (password.length() < 8)
    {
        throw runtime_error("password length must be at least 8 characters");
    }
    string id = A.generateId();
    Admin admin(id, username, password);
    A.insert(admin);
    try { saveAdmins(); }
    catch (...) { A.deleteAdmin(id); throw; }
}

Session AccountStore::signInCustomer(string username, string password)
{
    try
    {
        Customer& customer = C.search_username_password(username, password);
        return Session(customer.getId(), CUSTOMER);
    }
    catch (const runtime_error&)
    {
        try
        {
            Customer& customer = C.search(username);
            if (customer.getPassword() == password)
                return Session(customer.getId(), CUSTOMER);
        }
        catch (const runtime_error&)
        {
        }
        throw runtime_error("invalid credentials, try again ");
    }
}

Session AccountStore::signInAdmin(string username, string password)
{
    try
    {
        Admin& admin = A.search_username_password(username, password);
        return Session(admin.getId(), ADMIN);
    }
    catch (const runtime_error&)
    {
        try
        {
            Admin& admin = A.search(username);
            if (admin.getPassword() == password)
                return Session(admin.getId(), ADMIN);
        }
        catch (const runtime_error&)
        {
        }
        throw runtime_error("invalid credentials, try again ");
    }
}

void AccountStore::logout(Session& session)
{
    session.clearAccountId();
    session.clearRole();
}

Customer& AccountStore::findCustomer(string id)
{
    return C.search(id);
}