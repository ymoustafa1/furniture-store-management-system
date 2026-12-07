#include "../src/inventory/inventory.h"
#include <iostream>
#include <cassert>
#include <climits>
#include <limits>
#include <sstream>

using namespace std;


template <typename F>
void expectThrow(F action) {
    try { action(); }
    catch (const exception&) { return; }   // it threw: good
    assert(false);                         // it didn't: fail
}


int main() {

    // =====================================
    // TEST 1: Default constructor
    // =====================================

    Product empty;

    assert(empty.getId().empty());
    assert(empty.getName().empty());
    assert(empty.getPrice() == 0);
    assert(empty.getStock() == 0);
    assert(empty.getLengthCm() == 0);
    assert(empty.getWidthCm() == 0);
    assert(empty.getHeightCm() == 0);
    assert(empty.getActive());
    assert(!empty.isValid());

    cout << "[PASS] Default constructor\n";


    // =====================================
    // TEST 2: Parameterized constructor
    // =====================================

    Product chair("P0800", "Chair", 150, 12,
        60, 60, 95, true);

    assert(chair.getId() == "P0800");
    assert(chair.getName() == "Chair");
    assert(chair.getPrice() == 150);
    assert(chair.getStock() == 12);
    assert(chair.getLengthCm() == 60);
    assert(chair.getWidthCm() == 60);
    assert(chair.getHeightCm() == 95);
    assert(chair.isValid());

    cout << "[PASS] Constructor and getters\n";


    // =====================================
    // TEST 3: ID validation
    // =====================================

    expectThrow([&] { chair.setId(""); });
    expectThrow([&] { chair.setId("P"); });
    expectThrow([&] { chair.setId("C0800"); });
    expectThrow([&] { chair.setId("P08AB"); });
    assert(chair.getId() == "P0800");

    chair.setId("P0805");
    cout << "[PASS] ID validation\n";


    // =====================================
    // TEST 4: Name validation
    // =====================================

    expectThrow([&] { chair.setName(""); });
    expectThrow([&] { chair.setName("Office|Chair"); });
    expectThrow([&] { chair.setName("Chair\n"); });
    expectThrow([&] { chair.setName("Chair\r"); });
    assert(chair.getName() == "Chair");

    chair.setName("Office Chair");

    cout << "[PASS] Name validation\n";


    // =====================================
    // TEST 5: Price validation
    // =====================================

    expectThrow([&] { chair.setPrice(-100); });
    expectThrow([&] { chair.setPrice(
        numeric_limits<double>::infinity()); });

    expectThrow([&] { chair.setPrice(
        numeric_limits<double>::quiet_NaN()); });

    assert(chair.getPrice() == 150);

    chair.setPrice(0);
    chair.setPrice(200.50);

    cout << "[PASS] Price validation\n";


    // =====================================
    // TEST 6: Stock validation
    // =====================================

    expectThrow([&] { chair.setStock(-5); });
    assert(chair.getStock() == 12);

    chair.setStock(0);
    chair.setStock(15);

    cout << "[PASS] Stock validation\n";


    // =====================================
    // TEST 7: Dimension validation
    // =====================================

    expectThrow([&] { chair.setLengthCm(0); });
    expectThrow([&] { chair.setWidthCm(0); });
    expectThrow([&] { chair.setHeightCm(0); });

    expectThrow([&] { chair.setLengthCm(-5); });
    expectThrow([&] { chair.setWidthCm(-5); });
    expectThrow([&] { chair.setHeightCm(-5); });

    chair.setLengthCm(70);
    chair.setWidthCm(65);
    chair.setHeightCm(100);

    cout << "[PASS] Dimension validation\n";


    // =====================================
    // TEST 8: Active status and isValid()
    // =====================================

    chair.setActive(false);
    assert(!chair.getActive());

    chair.setActive(true);
    assert(chair.getActive());

    Product invalid("", "Invalid Chair", -50,
        10, 60, 60, 95, true);

    assert(!invalid.isValid());
    assert(chair.isValid());

    cout << "[PASS] Active status and validation\n";


    // =====================================
    // TEST 9: ProductNode
    // =====================================

    ProductNode node(chair);

    assert(node.Next == nullptr);
    assert(node.data.getId() == chair.getId());
    assert(node.data.getName() == chair.getName());

    cout << "[PASS] ProductNode\n";


    // =====================================
    // TEST 10: Adding products
    // =====================================

    ProductList inventory;

    Product p1("", "Chair", 150, 12,
        60, 60, 95, true);

    Product p2("", "Table", 300, 0,
        100, 80, 75, true);

    Product p3("", "Sofa", 500, 5,
        200, 80, 90, true);

    string id1, id2, id3;

    inventory.addProduct(p1, id1);
    inventory.addProduct(p2, id2);
    inventory.addProduct(p3, id3);

    cout << "[PASS] Adding products\n";


    // =====================================
    // TEST 11: Unique automatic IDs
    // =====================================

    assert(id1 == "P0801");
    assert(id2 == "P0802");
    assert(id3 == "P0803");

    assert(id1 != id2);
    assert(id1 != id3);
    assert(id2 != id3);

    cout << "Generated IDs: "
        << id1 << ", " << id2
        << ", " << id3 << endl;

    cout << "[PASS] Unique automatic IDs\n";


    // =====================================
    // TEST 12: Reject invalid products
    // =====================================

    string invalidId;

    expectThrow([&] { inventory.addProduct(invalid, invalidId); });

    cout << "[PASS] Invalid product rejection\n";


    // =====================================
    // TEST 13: Finding products
    // =====================================

    assert(inventory.findProduct(id1) != nullptr);
    assert(inventory.findProduct(id2) != nullptr);
    assert(inventory.findProduct(id3) != nullptr);

    assert(inventory.findProduct("P9999") == nullptr);

    assert(inventory.findProduct(id1)->getName()
        == "Chair");

    cout << "[PASS] Searching products\n";


    // =====================================
    // TEST 14: Editing products
    // =====================================

    Product updated("", "Gaming Chair", 250, 20,
        70, 65, 100, true);

    inventory.editProduct(id1, updated);

    Product* found = inventory.findProduct(id1);

    assert(found->getName() == "Gaming Chair");
    assert(found->getPrice() == 250);
    assert(found->getStock() == 20);
    assert(found->getLengthCm() == 70);
    assert(found->getWidthCm() == 65);
    assert(found->getHeightCm() == 100);
    assert(found->getId() == id1);

    expectThrow([&] { inventory.editProduct(id1, invalid); });
    expectThrow([&] { inventory.editProduct("P9999", updated); });

    assert(found->getPrice() == 250);

    cout << "[PASS] Editing products\n";


    // =====================================
    // TEST 15: Purchases and returns
    // =====================================

    inventory.adjustStock(id1, -3);
    assert(found->getStock() == 17);

    inventory.adjustStock(id1, 2);
    assert(found->getStock() == 19);

    expectThrow([&] { inventory.adjustStock(id1, -100); });
    assert(found->getStock() == 19);

    expectThrow([&] { inventory.adjustStock("P9999", 5); });

    cout << "[PASS] Stock adjustments\n";


    // =====================================
    // TEST 16: Integer overflow
    // =====================================

    expectThrow([&] { inventory.adjustStock(id1, INT_MAX); });
    assert(found->getStock() == 19);

    cout << "[PASS] Overflow prevention\n";


    // =====================================
    // TEST 17: Deleting (retiring) products
    // =====================================

    inventory.deleteProduct(id3);

    Product* retired = inventory.findProduct(id3);

    assert(retired != nullptr);
    assert(!retired->getActive());

    expectThrow([&] { inventory.deleteProduct(id3); });
    expectThrow([&] { inventory.deleteProduct("P9999"); });
    expectThrow([&] { inventory.editProduct(id3, updated); });

    cout << "[PASS] Product retirement\n";


    // =====================================
    // TEST 18: Returning retired products
    // =====================================

    inventory.adjustStock(id3, 2);
    assert(retired->getStock() == 7);
    assert(!retired->getActive());

    cout << "[PASS] Returns of retired products\n";


    // =====================================
    // TEST 19: IDs are not reused
    // =====================================

    string id4;

    // Even though the draft contains an existing ID,
    // addProduct must generate a new one.

    Product desk(id1, "Desk", 200, 2,
        100, 60, 80, true);

    inventory.addProduct(desk, id4);

    assert(id4 == "P0804");
    assert(id4 != id1);
    assert(id4 != id2);
    assert(id4 != id3);

    cout << "[PASS] No ID reuse\n";


    // =====================================
    // TEST 20: Customer display
    // =====================================

    ostringstream customerOutput;

    streambuf* original = cout.rdbuf(
        customerOutput.rdbuf());

    inventory.displayProducts(true);

    cout.rdbuf(original);

    string customer = customerOutput.str();

    assert(customer.find(id1) != string::npos);
    assert(customer.find(id2) == string::npos);
    assert(customer.find(id3) == string::npos);
    assert(customer.find(id4) != string::npos);

    cout << "[PASS] Customer display\n";


    // =====================================
    // TEST 21: Admin display
    // =====================================

    ostringstream adminOutput;

    original = cout.rdbuf(adminOutput.rdbuf());

    inventory.displayProducts(false);

    cout.rdbuf(original);

    string admin = adminOutput.str();

    assert(admin.find(id1) != string::npos);
    assert(admin.find(id2) != string::npos);
    assert(admin.find(id3) == string::npos);
    assert(admin.find(id4) != string::npos);

    cout << "[PASS] Admin display\n";


    // =====================================
    // TEST 22: visitProducts()
    // =====================================

    int count = 0;

    inventory.visitProducts(
        [&](const Product& p) {
            assert(p.getActive());
            count++;
        }
    );

    assert(count == 3);

    cout << "[PASS] visitProducts()\n";


    // =====================================
    // TEST 23: Destructor smoke test
    // =====================================

    {
        ProductList temporary;
        string tempId;

        temporary.addProduct(p1, tempId);

    } // Destructor executes here

    cout << "[PASS] Destructor smoke test\n";


    // =====================================
    // FINAL RESULT
    // =====================================

    cout << "\n============================\n";
    cout << "ALL 23 TEST GROUPS PASSED\n";
    cout << "============================\n";

    return 0;
}