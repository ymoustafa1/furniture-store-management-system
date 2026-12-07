#ifndef ACCOUNTS_H
#define ACCOUNTS_H

#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream>

using namespace std;

class Customer
{
private:
    string id;
    string name;
    string username;
    string password;

public:
    string getId() const { return id; }
    string getName() const { return name; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    Customer() = default;
    Customer(string id, string name, string username, string password);
};

class Admin
{
private:
    string id;
    string username;
    string password;

public:
    string getId() const { return id; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    Admin() = default;
    Admin(string id, string username, string password);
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
    Cnode* getCustomerHead() { return customer_head; }
    void insert(Customer C);
    Customer& search(string id);
    Customer& search_username_password(string username, string password);
    bool search_username(string username);
    void deleteCustomer(string id);
    string generateId();
    void display();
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
    Anode* getAdminHead() { return admin_head; }
    void insert(Admin A);
    Admin& search(string id);
    Admin& search_username_password(string username, string password);
    bool search_username(string username);
    void deleteAdmin(string id);
    string generateId();
    void display();
};

enum Role
{
    CUSTOMER,
    ADMIN,
    NONE
};

class Session
{
private:
    string accountId;
    Role role;

public:
    string getAccountId() const{ return accountId; }
    Role getRole() const { return role; }
    void clearRole() { role = NONE; }
    void clearAccountId() { accountId = ""; }
    Session(string id, Role role) : accountId(id), role(role) {}
};

class AccountStore
{
private:
    CustomerStore C;
    AdminStore A;

public:
    CustomerStore* getCustomerStore() { return &C; }
    AdminStore* getAdminStore() { return &A; }
    void loadCustomers();
    void loadAdmins();
    void saveCustomers();
    void saveAdmins();
    void registerCustomer(string name, string username, string password);
    void registerAdmin(string username, string password);
    Session signInCustomer(string username, string password);
    Session signInAdmin(string username, string password);
    void logout(Session& session);
    Customer& findCustomer(string id);
};

#endif