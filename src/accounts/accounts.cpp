#include <iostream>
#include <string>
#include <exception>
using namespace std;

class Customer
{
private:
    string id;
    string name;
    string username;
    string password;
    int CustomerCnt = 0;

public:
    string getId() const { return id; }
    string getName() const { return name; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }

    Customer();
    Customer(string name, string username, string password)
    {
        this->name = name;
        this->username = username;
        this->password = password;
        id = "C00" + to_string(CustomerCnt);
        CustomerCnt++;
    }
};

class Admin
{
private:
    string id;
    string username;
    string password;
     int AdminCnt = 0;

public:
    string getId() const { return id; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }

    Admin() = default;
    Admin(string username, string password)
    {
        this->username = username;
        this->password = password;
        id = "A00" + to_string(AdminCnt);
        AdminCnt++;
    }
};

struct Cnode
{
    Customer C;
    Cnode* next = nullptr;
};

class CustomerStore
{
private:
    Cnode* customer_head;

public:
    CustomerStore() : customer_head(nullptr) {}

    void insert(Customer C)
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

    Customer& search(string id)
    {
        if (customer_head == nullptr)
        {
            throw exception("Customer list empty , cannot search empty list");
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
        throw exception("Customer not found in list");
    }

    void deleteCustomer(string id)
    {
        if (customer_head == nullptr)
        {
            throw exception("Cannot delete from empty list");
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

        throw exception("Customer not found, could not be deleted");
    }

    void display()
    {
        if (customer_head == nullptr)
        {
            throw exception("Empty list , could not display");
        }

        Cnode* current = customer_head;
        while (current != nullptr)
        {
            cout << current->C.getId() << "|" << current->C.getName() << "|"<< current->C.getUsername() << "|"<< current->C.getPassword() << "\n";
            current = current->next;
        }
    }
};

struct Anode
{
    Admin A;
    Anode* next = nullptr;
};

class AdminStore
{
private:
    Anode* admin_head;

public:
    AdminStore() : admin_head(nullptr) {}

    void insert(Admin A)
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

    Admin& search(string id)
    {
        if (admin_head == nullptr)
        {
            throw exception("Admin list empty , cannot search empty list");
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
        throw exception("Admin not found in list");
    }

    void deleteAdmin(string id)
    {
        if (admin_head == nullptr)
        {
            throw exception("Cannot delete from empty list");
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

        throw exception("Admin not found, could not be deleted");
    }

    void display()
    {
        if (admin_head == nullptr)
        {
            throw exception("Empty list; could not display");
        }

        Anode* current = admin_head;
        while (current != nullptr)
        {
            cout << current->A.getId() << "|" << current->A.getUsername() << "|" << current->A.getPassword() << "\n";
            current = current->next;
        }
    }
};

class AccountStore
{
};

int main()
{
    return 0;
}