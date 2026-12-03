#include <iostream>
#include <string>
#include <stdexcept>
#include<fstream>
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

    Customer() = default;
    Customer(string name, string username, string password)
    {
        this->name = name;
        this->username = username;
        this->password = password;
        id = "C00" + to_string(CustomerCnt);
        CustomerCnt++;
    }
    Customer(string id ,string name, string username, string password)
    {
        this->name = name;
        this->username = username;
        this->password = password;
        this->id =id;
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
    Admin(string id , string username, string password)
    {
        this->username = username;
        this->password = password;
        this->id = id;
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
    Cnode* getCustomerHead()
    {
        return customer_head;
    }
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

    void deleteCustomer(string id)
    {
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

    void display()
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
    Anode* getAdminHead()
    {
        return admin_head;
    }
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

    void deleteAdmin(string id)
    {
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

    void display()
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
};

class AccountStore
{
private:
    CustomerStore C;
    AdminStore A;

public:
    CustomerStore* getCustomerStore()
    {
        return &C;
    }
    AdminStore* getAdminStore()
    {
        return &A;
    }
    void loadCustomers();
    void loadAdmins();
    void saveCustomers();
    void saveAdmins();
};
void AccountStore::saveCustomers()
{
    ofstream CustomerOut("data/customers.txt");
    if (!CustomerOut.is_open())
    {
        throw runtime_error("Error opening file for writing");
    }
    else
    {
        Cnode* current = C.getCustomerHead();
        CustomerOut << "Id" << "|" << "Name" << "|" << "Username" << "|" << "Password" << endl;
        while (current != nullptr)
        {
            CustomerOut << current->C.getId() << "|";
            CustomerOut << current->C.getName() << "|";
            CustomerOut << current->C.getUsername() << "|";
            CustomerOut << current->C.getPassword() <<"|"<< endl;
            current = current->next;
        }
    }

}
void AccountStore::saveAdmins()
{
    ofstream AdminOut("data/admins.txt");
    if (!AdminOut.is_open())
    {
        throw runtime_error("Error opening file for writing");
    }
    else
    {
        Anode* current = A.getAdminHead();
        AdminOut << "Id" << "|" << "Username" << "|" << "Password" << endl;
        while (current != nullptr)
        {
            AdminOut << current->A.getId() << "|";
            AdminOut << current->A.getUsername() << "|";
            AdminOut << current->A.getPassword() <<"|"<< endl;
            current = current->next;
        }
    }

}
void AccountStore::loadCustomers()
{
    ifstream CustomerIn("data/customers.txt");
    if (!CustomerIn.is_open()) {
        throw runtime_error("Failed to open file.");
    }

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
    if (!AdminIn.is_open()) {
        throw runtime_error("Failed to open file.");
    }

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

        string id=" ";
        string username=" ";
        string password=" ";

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

int main()
{
    Customer C1 = Customer("Ali", "aliali", "hi123");
    Customer C2 = Customer("mohaned", "kkk", "hi444");
    Admin A1 = Admin("Admin1", "password");
    AccountStore AS = AccountStore();
    CustomerStore* testC = AS.getCustomerStore();
    AdminStore* testA = AS.getAdminStore();
    testC->insert(C1);
    testC->insert(C2);
    testA->insert(A1);
    AS.saveCustomers();
    AS.saveAdmins();


    return 0;
}