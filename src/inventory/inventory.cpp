#include "inventory.h"
#include <iostream>
#include <cctype>
#include <cmath>
#include <climits>

using namespace std;


//name validation
bool Product::isValidName(const string& Name) const {
	if (Name.empty()) {
		return false;
	}

	for (size_t i = 0; i < Name.length(); i++) {
		if (Name[i] == '|' || Name[i] == '\r' || Name[i] == '\n') {
			return false;
		}
	}

	return true;
}


//id validation 
bool Product::isValidId(const string& Id) const {
	if (Id.length() < 2 || Id[0] != 'P') {
		return false;
	}


	for (size_t i = 1; i < Id.length(); i++) {
		if (!isdigit(static_cast<unsigned char>(Id[i]))) {
			return false;
		}
	}

	return true;
}

Product::Product() {
	id = "";
	name = "";
	price = 0;
	stock = 0;
	lengthCm = 0;
	widthCm = 0;
	heightCm = 0;
	active = true;
}

//constructor
Product::Product(const string& id, const string& name, double Price, int stock, int lengthCm, int widthCm, int heightCm, bool active) {
	this->id = id;
	this->name = name;
	this->price = Price;
	this->stock = stock;
	this->lengthCm = lengthCm;
	this->widthCm = widthCm;
	this->heightCm = heightCm;
	this->active = active;
}


// Product - getters
const string& Product::getId() const {
	return id;
}

const string& Product::getName() const {
	return name;
}

double Product::getPrice() const {
	return price;
}

int Product::getStock() const {
	return stock;
}

int Product::getLengthCm() const {
	return lengthCm;
}

int Product::getWidthCm() const {
	return widthCm;
}

int Product::getHeightCm() const {
	return heightCm;
}

bool Product::getActive() const {
	return active;
}


//Product - Setters
bool Product::setStock(int stock) {
	if (stock < 0)
		return false;

	this->stock = stock;
	return true;
}

bool Product::setId(const string& Id) {
	if (!isValidId(Id)) {
		return false;
	}

	this->id = Id;
	return true;
}

bool Product::setName(const string& Name) {
	if (!isValidName(Name))
		return false;

	this->name = Name;
	return true;
}

bool Product::setPrice(double Price) {
	if (Price < 0 || !isfinite(Price)) {
		return false;
	}
	this->price = Price;
	return true;
}

bool Product::setLengthCm(int Length) {
	if (Length <= 0) {
		return false;
	}
	this->lengthCm = Length;
	return true;
}

bool Product::setWidthCm(int Width) {
	if (Width <= 0) {
		return false;
	}
	this->widthCm = Width;
	return true;
}

bool Product::setHeightCm(int Height) {
	if (Height <= 0) {
		return false;
	}
	this->heightCm = Height;
	return true;
}

void Product::setActive(bool Active) {
	this->active = Active;
}



//Product validation and display
bool Product::isValid() const {

	if (stock < 0)
		return false;

	if (lengthCm <= 0 || heightCm <= 0 || widthCm <= 0)
		return false;

	if (price < 0 || !isfinite(price))
		return false;

	if (!isValidName(name))
		return false;

	if (!id.empty() && !isValidId(id))
		return false;

	return true;
}

void Product::display() const {
	cout << "ID: " << id << endl;
	cout << "Name: " << name << endl;
	cout << "Price: " << price << endl;
	cout << "Stock: " << stock << endl;
	cout << "Length: " << lengthCm << " cm" << endl;
	cout << "Width: " << widthCm << " cm" << endl;
	cout << "Height: " << heightCm << " cm" << endl;
}

// ProductNode
ProductNode::ProductNode(const Product& Data) {
	this->data = Data;
	this->Next = nullptr;
}


string ProductList::generateId() {
	string number = to_string(counter);

	if (number.length() < 4) {
		number = string(4 - number.length(), '0') + number;
	}

	counter++;
	return "P" + number;
}



// ProductList - Constructor
ProductList::ProductList() {
	head = nullptr;
	counter = 800;
}


//ProductList - addProduct
bool ProductList::addProduct(const Product& draft, string& newId) {

	if (!draft.isValid() || counter == INT_MAX) {
		return false;
	}

	Product temp = draft;
	string Id = generateId();

	if (!temp.setId(Id))
		return false;

	temp.setActive(true);

	ProductNode* newNode = new ProductNode(temp);

	newNode->Next = head;
	head = newNode;

	newId = Id;
	return true;
}


//ProductList - delete product
bool ProductList::deleteProduct(const string& Id) {
	Product* current = findProduct(Id);
	if (current == nullptr || !current->getActive()) {
		return false;
	}
	current->setActive(false);
	return true;
}


//ProductList - adjust stock
bool ProductList::adjustStock(const string& Id, int delta) {
	Product* current = findProduct(Id);
	if (current == nullptr) {
		return false;
	}
	long long oldStock = current->getStock();
	long long newStock = oldStock + delta;
	if (newStock < 0 || newStock > INT_MAX)
		return false;

	return current->setStock(newStock);
}

//ProductList - find a product
Product* ProductList::findProduct(const string& Id) {
	ProductNode* current = head;
	while (current != nullptr) {
		if (current->data.getId() == Id) {
			return &current->data;
		}
		current = current->Next;
	}
	return nullptr;
}


//ProductList - edit product
bool ProductList::editProduct(const string& Id, const Product& draft) {

	Product* current = findProduct(Id);

	if (current == nullptr || !current->getActive())
		return false;

	if (!draft.isValid())
		return false;

	current->setName(draft.getName());
	current->setPrice(draft.getPrice());
	current->setLengthCm(draft.getLengthCm());
	current->setHeightCm(draft.getHeightCm());
	current->setWidthCm(draft.getWidthCm());
	current->setStock(draft.getStock());

	return true;
}


//ProductList - display products
void ProductList::displayProducts(bool inStockOnly) const {
	ProductNode* current = head;
	while (current != nullptr) {
		if (current->data.getActive()) {
			//ad,in
			if (inStockOnly == false) { 
				current->data.display();
			}
			else {
				//customer
				if (current->data.getStock() > 0) {
					current->data.display();
				}
			}
		}
		current = current->Next;
	}
}


//ProductList - visit prod - executes the provided callback on every active product
void ProductList::visitProducts(
	const function<void(const Product&)>& visitor) const {
	ProductNode* current = head;
	while(current != nullptr){
		if (current->data.getActive()) {
			visitor(current->data);
		}
		current = current->Next;
	}

}


//Destructor
ProductList::~ProductList() {
	ProductNode* temp;
	while (head != nullptr) {
		temp = head;
		head = head->Next;
		delete temp;
	}
}
