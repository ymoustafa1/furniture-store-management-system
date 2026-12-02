#pragma once
#include <iostream>
#include <string>
#include <cctype>
#include <cmath>
#include <climits>
#include <functional>
using namespace std;

class Product {


private:
	string id;
	string name;
	double price;
	int stock;
	int lengthCm;
	int widthCm;
	int heightCm;
	bool active;


	bool isValidName(const string& Name) const;
	bool isValidId(const string& Id) const;


public:

	Product();

	Product(const string& id, const string& name,  //constructor 
		double Price, int stock, int lengthCm,
		int widthCm, int heightCm, bool active);

	// Getters
	const string& getId() const;
	const string& getName() const;
	double getPrice() const;
	int getStock() const;
	int getLengthCm() const;
	int getWidthCm() const;
	int getHeightCm() const;
	bool getActive() const;


	// Setters
	bool setStock(int stock);
	bool setId(const string& Id);
	bool setName(const string& Name);
	bool setPrice(double Price);
	bool setLengthCm(int Length);
	bool setWidthCm(int Width);
	bool setHeightCm(int Height);
	void setActive(bool Active);


	bool isValid() const;
	void display() const;

};

struct ProductNode {
	Product data;
	ProductNode* Next;

	ProductNode(const Product& Data);
};


class ProductList {
private:
	ProductNode* head;
	int counter;

	string generateId();

public:
	ProductList();

	bool addProduct(const Product& draft, string& newId);

	Product* findProduct(const string& Id);

	bool editProduct(const string& Id, const Product& draft);

	bool deleteProduct(const string& Id);

	bool adjustStock(const string& Id, int delta);

	void displayProducts(bool inStockOnly) const;

	void visitProducts(const function<void(const Product&)>& visitor) const; // Takes a callback function as a parameter

	~ProductList();

	// Prevent shallow copying and double deletion
	ProductList(const ProductList&) = delete;
	ProductList& operator=(const ProductList&) = delete;


};


