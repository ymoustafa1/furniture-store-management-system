#pragma once
#include <string>

using namespace std;

// elhagat dy ashany ana ya king lw feeh haga kman ht3mlha kammel ala dol - malek
enum class Role
{
    Admin,
    Customer
};

struct Session
{
    string accountId;
    Role role;
};