#include "inventory.h"
#include <iostream>
#include <cctype>
#include <cmath>
#include <climits>
#include <fstream>
#include <sstream>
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
void Product::setStock(int stock) {
	if (stock < 0) {
		throw invalid_argument("Invalid stock value");
	}
	this->stock = stock;
}

void Product::setId(const string& Id) {
	if (!isValidId(Id)) {
		throw invalid_argument("Invalid product ID");
	}

	this->id = Id;
}

void Product::setName(const string& Name) {
	if (!isValidName(Name)) {
		throw invalid_argument("Invalid product name");
	}
this->name = Name;	
}



void Product::setPrice(double Price) {
	if (Price < 0 || !isfinite(Price)) {
		throw invalid_argument("Invalid product price");
	}
	this->price = Price;
}


void Product::setLengthCm(int Length) {
	if (Length <= 0) {
		throw invalid_argument("Invalid product length");
	}
	this->lengthCm = Length;
}


void Product::setWidthCm(int Width) {
	if (Width <= 0) {
		throw invalid_argument("Invalid product width");
	}
	this->widthCm = Width;
}

void Product::setHeightCm(int Height) {
	if (Height <= 0) {
		throw invalid_argument("Invalid product height");
	}
	this->heightCm = Height;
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


string ProductList::generateId()
{
	int counter = 1;

	while (true)
	{
		string number = to_string(counter);

		if (number.length() < 4)
		{
			number = string(4 - number.length(), '0') + number;
		}

		string id = "P" + number;

		if (findProduct(id) == nullptr)
		{
			return id;
		}

		counter++;
	}
}


// ProductList - Constructor
ProductList::ProductList() {
	head = nullptr;
}


//ProductList - addProduct
void ProductList::addProduct(const Product& draft, string& newId) {

	if (!draft.isValid() ){
		throw invalid_argument("Invalid product data");
	}


	Product temp = draft;
	string Id = generateId();

	temp.setId(Id);

	temp.setActive(true);

	ProductNode* newNode = new ProductNode(temp);

	newNode->Next = head;
	head = newNode;

	newId = Id;
	saveProducts();
}


//ProductList - delete product
void ProductList::deleteProduct(const string& Id) {
	Product* current = findProduct(Id);
	if (current == nullptr || !current->getActive()) {
		throw invalid_argument("Product not found or inactive");
	}
	current->setActive(false);
	saveProducts();
}


//ProductList - adjust stock
void ProductList::adjustStock(const string& Id, int delta) {
	Product* current = findProduct(Id);
	if (current == nullptr) {
		throw invalid_argument("Product not found");
	}
	long long oldStock = current->getStock();
	long long newStock = oldStock + delta;
	if (newStock < 0 || newStock > INT_MAX)
		throw invalid_argument("Invalid stock level");

	current->setStock(static_cast<int>(newStock));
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
void ProductList::editProduct(const string& Id, const Product& draft) {

	Product* current = findProduct(Id);

	if (current == nullptr || !current->getActive())
		throw invalid_argument("Product not found or inactive");

	if (!draft.isValid())
		throw invalid_argument("Invalid product data");

	current->setName(draft.getName());
	current->setPrice(draft.getPrice());
	current->setLengthCm(draft.getLengthCm());
	current->setHeightCm(draft.getHeightCm());
	current->setWidthCm(draft.getWidthCm());
	current->setStock(draft.getStock());

	saveProducts();	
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


//ProductList - save products to file
void ProductList::saveProducts() const {
ofstream out("data/products.txt");
if (!out.is_open()) {
	throw runtime_error("Failed to open products.txt for writing");
}
ProductNode* current = head;
while (current != nullptr) {
	out << current->data.getId() << "|"
		<< current->data.getName() << "|"
		<< llround(current->data.getPrice()) << "|"
		<< current->data.getStock() << "|"
		<< current->data.getLengthCm() << "|"
		<< current->data.getWidthCm() << "|"
		<< current->data.getHeightCm() << "|"
		<< current->data.getActive() << endl;
		current = current->Next;
}
out.close();
if (!out) {
	throw runtime_error("Failed to write to products.txt");
}
} 


void ProductList::loadProducts() {
	ifstream in("data/products.txt");
	if (!in.is_open()) {
		throw runtime_error("Failed to open products.txt for reading");
	}

	string line;
	while (getline(in, line)) {
		if (!line.empty() && line.back() == '\r')
   						 line.pop_back();
		istringstream iss(line);
		string id, name, priceStr, stockStr, lengthStr, widthStr, heightStr, activeStr;

		if (!getline(iss, id, '|') ||
			!getline(iss, name, '|') ||
			!getline(iss, priceStr, '|') ||
			!getline(iss, stockStr, '|') ||
			!getline(iss, lengthStr, '|') ||
			!getline(iss, widthStr, '|') ||
			!getline(iss, heightStr, '|') ||
			!getline(iss, activeStr)) {
			throw runtime_error("Malformed line in products.txt: " + line);
		}

		double price = stod(priceStr);
		int stock = stoi(stockStr);
		int length = stoi(lengthStr);
		int width = stoi(widthStr);
		int height = stoi(heightStr);
		bool active = (activeStr == "1");

		Product product(id, name, price, stock, length, width, height, active);
		if (!product.isValid()) {
			throw runtime_error("Invalid product data in products.txt: " + line);
		}
		if (findProduct(id) != nullptr)
		{
			throw runtime_error("Duplicate product ID: " + id);
		}
		ProductNode* newNode = new ProductNode(product);
			if(head == nullptr ){
				head = newNode;
			}else{ ProductNode* last = head;
				while(last->Next != nullptr){
					last = last->Next;
				}
				last->Next = newNode;
			}
			

		}

	in.close();
	if (!in.eof()) {
		throw runtime_error("Failed to read products.txt");
	}
}