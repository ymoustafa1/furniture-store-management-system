#pragma once
#include <iostream>
#include <string>
#include <cctype>
#include <cmath>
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

	bool isValidName(const string& Name) const {
		if (Name.empty()) {
			return false;
		}

		for (size_t int i = 0; i < Name.length(); i++) {
			if (Name[i] == '|' || Name[i] == '\r' || Name[i] == '\n') {
				return false;
			}
		}

		return true;
	}

	bool isValidId(const string& Id) const {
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

public: 
	Product() {
		id = "";
		name = "";
		price = 0;
		stock = 0;
		lengthCm = 0;
		widthCm = 0;
		heightCm = 0;
		active = true;
	}
	Product(const string& id, const string& name, double Price, int stock, int lengthCm, int widthCm, int heightCm, bool active) {
		this->id = id;
		this->name = name;
		this->price = Price;
		this->stock = stock;
		this->lengthCm = lengthCm;
		this->widthCm = widthCm;
		this->heightCm = heightCm;
		this->active = active;
	}

	const string& getId() const {     //avoids copying
		return id;
	}

	const string& getName() const {
		return name;
	}

	double getPrice() const {
		return price;
	}

	int getStock() const {
		return stock;
	}

	int getLengthCm() const {
		return lengthCm;
	}

	int getWidthCm() const {
		return widthCm;
	}

	int getHeightCm() const {
		return heightCm;
	}

	bool getActive() const {
		return active;
	}

	bool setStock(int stock) {
		if (stock < 0)
			return false;

		this->stock = stock;
		return true;
	}

	bool setId(const string& Id) {
		if (!isValidId(Id)) {
			return false;
		}

		this->id = Id;
		return true;
	}

	bool setName(const string& Name) {
		if (!isValidName(Name))
			return false;

		this->name = Name;
		return true;
	}

	bool setPrice(double Price) {
		if (Price < 0 || !isfinite(Price)) {
			return false;
		}
		this->price = Price;
		return true;
	}

	bool setLengthCm(int Length) {
		if (Length <= 0) {
			return false;
		}
		this->lengthCm = Length;
		return true;
	}

	bool setWidthCm(int Width) {
		if (Width <= 0) {
			return false;
		}
		this->widthCm = Width;
		return true;
	}

	bool setHeightCm(int Height) {
		if (Height <= 0) {
			return false;
		}
		this->heightCm = Height;
		return true;
	}

	void setActive(bool Active) {
		this->active = Active;
	}

	bool isValid() const {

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

	void display() const {
		cout << "ID: " << id << endl;
		cout << "Name: " << name << endl;
		cout << "Price: " << price << endl;
		cout << "Stock: " << stock << endl;
		cout << "Length: " << lengthCm << " cm" << endl;
		cout << "Width: " << widthCm << " cm" << endl;
		cout << "Height: " << heightCm << " cm" << endl;
	}
};