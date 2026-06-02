#pragma once // - alternativ moderne e ifndef define dhe endif
#include <string>
#include <iostream>
using namespace std;

// klasa abstrakte per personat
class Person {
protected:
    int id;
    string name;
    string phone;

public:
    Person();
    Person(int id, string name, string phone);
    virtual ~Person() {}

    // metode pure virtuale - duhet implementuar nga trasheguesi
    virtual void display() const = 0;
    virtual string getType() const = 0;

    string getName() const { return name; }
    string getPhone() const { return phone; }
    int getID() const { return id; }
};
