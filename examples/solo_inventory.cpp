#include <cassert>
#include <limits>
#include "store/contracts.hpp"

namespace {

class ExampleInventory final : public store::InventoryPort {
public:
    const store::Product* findProduct(const store::Id& id) const override {
        return id == product_.id ? &product_ : nullptr;
    }

    void visitProducts(const std::function<void(const store::Product&)>& visitor) const override {
        visitor(product_);
    }

    bool adjustStock(const store::Id& id, int delta) override {
        const auto updated = static_cast<long long>(product_.stock) + delta;
        if (id != product_.id || updated < 0 || updated > std::numeric_limits<int>::max()) {
            return false;
        }
        product_.stock = static_cast<int>(updated);
        return true;
    }

    bool saveProducts() const override {
        return true;
    }

private:
    store::Product product_{"P0801", "Office chair", 1300, 12, 60, 60, 95, true};
};

} // namespace

int main() {
    ExampleInventory example;
    store::InventoryPort& inventory = example;
    const bool updated = inventory.adjustStock("P0801", -2);
    assert(updated);
    const bool excessive = inventory.adjustStock("P0801", -11);
    assert(!excessive);
    assert(inventory.findProduct("P0801")->stock == 10);
}
