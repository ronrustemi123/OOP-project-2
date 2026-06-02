#include "RentalSystem.h"
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

// konstruktor - inicializon numrat ne 0
RentalSystem::RentalSystem(string name) {
    agencyName   = name;
    numCars      = 0;
    numCustomers = 0;
    numRentals   = 0;
}

// shton disa te dhena per testim
void RentalSystem::initSampleData() {
    cars[0] = Car(1, "Toyota", "Corolla", 2020, 35.0, true);
    cars[1] = Car(2, "BMW",    "Seria 3", 2022, 75.0, true);
    cars[2] = Car(3, "Ford",   "Focus",   2019, 30.0, true);
    numCars = 3;

    customers[0] = Customer(1, "Arben Islami",    "070123456", "Rr. Ilindenska",  "Tetove", "1200");
    customers[1] = Customer(2, "Blerina Mehmeti", "071654321", "Rr. Partizanska", "Shkup",  "1000");
    numCustomers = 2;
}

// shton makine re
void RentalSystem::addCar() {
    if (numCars >= MAX_CARS) {
        cout << "Lista eshte plot" << endl;
        return;
    }

    string brand, model;
    int year;
    double rate;

    cout << "Marka: ";   getline(cin, brand);
    cout << "Modeli: ";  getline(cin, model);
    cout << "Viti: ";    cin >> year;    cin.ignore();
    cout << "$/Dite: ";  cin >> rate;    cin.ignore();

    cars[numCars] = Car(numCars + 1, brand, model, year, rate, true);
    numCars++;
    cout << "Makina u shtua" << endl;
}

// shton klient te ri
void RentalSystem::addCustomer() {
    if (numCustomers >= MAX_CUSTOMERS) {
        cout << "Lista eshte plot" << endl;
        return;
    }

    string name, phone, street, city, zip;
    cout << "Emri: ";        getline(cin, name);
    cout << "Telefoni: ";    getline(cin, phone);
    cout << "Rruga: ";       getline(cin, street);
    cout << "Qyteti: ";      getline(cin, city);
    cout << "Kodi Postar: "; getline(cin, zip);

    customers[numCustomers] = Customer(numCustomers + 1, name, phone, street, city, zip);
    numCustomers++;
    cout << "Klienti u shtua" << endl;
}

// jep makine me qira
void RentalSystem::rentCar() {
    cout << "\n--- Klientet ---" << endl;
    for (int i = 0; i < numCustomers; i++) {
        cout << i + 1 << ". ";
        // polimorfizem - Person& theret display() te Customer
        Person& p = customers[i];
        p.display();
    }

    int custChoice;
    cout << "Zgjidhni klientin: ";
    cin >> custChoice;
    cin.ignore();

    if (custChoice < 1 || custChoice > numCustomers) {
        cout << "Zgjedhje e gabuar" << endl;
        return;
    }

    cout << "\n--- Makinat e Disponueshme ---" << endl;
    for (int i = 0; i < numCars; i++) {
        if (cars[i].getIsAvailable()) {
            // operator << per Car
            cout << i + 1 << ". " << cars[i] << endl;
        }
    }

    int carChoice;
    cout << "Zgjidhni makinen: ";
    cin >> carChoice;
    cin.ignore();

    if (carChoice < 1 || carChoice > numCars || !cars[carChoice - 1].getIsAvailable()) {
        cout << "Zgjedhje e gabuar" << endl;
        return;
    }

    int startDay, endDay;
    cout << "Dita e fillimit: "; cin >> startDay; cin.ignore();
    cout << "Dita e mbarimit: "; cin >> endDay;   cin.ignore();

    int days      = endDay - startDay;
    double cost   = days * cars[carChoice - 1].getDailyRate();

    RentalRecord rec(
        customers[custChoice - 1].getID(),
        customers[custChoice - 1].getName(),
        cars[carChoice - 1],
        startDay, endDay, cost
    );

    cars[carChoice - 1].setAvailable(false);
    rentals[numRentals++] = rec;

    cout << "Makina u dha me qira - Kostoja: $" << cost << endl;
}

// kthen makinen dhe e liron
void RentalSystem::returnCar() {
    if (numRentals == 0) {
        cout << "Nuk ka qira aktive" << endl;
        return;
    }

    cout << "\n--- Qirate Aktive ---" << endl;
    for (int i = 0; i < numRentals; i++) {
        cout << i + 1 << ". "
             << rentals[i].customerName << " - "
             << rentals[i].car.getBrand() << " "
             << rentals[i].car.getModel() << endl;
    }

    int choice;
    cout << "Zgjidhni qirane: ";
    cin >> choice;
    cin.ignore();

    if (choice < 1 || choice > numRentals) {
        cout << "Zgjedhje e gabuar" << endl;
        return;
    }

    // operator == per Car - gjen makinen dhe e liron
    for (int i = 0; i < numCars; i++) {
        if (cars[i] == rentals[choice - 1].car) {
            cars[i].setAvailable(true);
            break;
        }
    }

    cout << "Makina u kthye - Kostoja ishte: $" << rentals[choice - 1].totalCost << endl;
}

// shfaq te gjitha makinat
void RentalSystem::displayCars() const {
    cout << "\n===== Makinat (" << agencyName << ") =====" << endl;
    cout << left << setw(5) << "ID" << setw(12) << "Marka"
         << setw(12) << "Modeli" << setw(8) << "Viti"
         << setw(10) << "$/Dite" << "Statusi" << endl;
    cout << string(52, '-') << endl;

    for (int i = 0; i < numCars; i++) {
        // operator << per Car
        cout << cars[i] << endl;
    }
}

// shfaq te gjithe klientet
void RentalSystem::displayCustomers() const {
    cout << "\n===== Klientet =====" << endl;
    cout << left << setw(5) << "ID" << setw(22) << "Emri"
         << setw(15) << "Telefoni" << "Qyteti" << endl;
    cout << string(50, '-') << endl;

    for (int i = 0; i < numCustomers; i++) {
        // polimorfizem - Person& theret display() te Customer
        Person& p = const_cast<Customer&>(customers[i]);
        p.display();
    }
}

// shfaq te gjitha qirate
void RentalSystem::displayRentals() const {
    if (numRentals == 0) {
        cout << "Nuk ka qira" << endl;
        return;
    }

    cout << "\n===== Qirate =====" << endl;
    cout << left << setw(22) << "Klienti" << setw(18) << "Makina"
         << setw(10) << "Fillimi" << setw(10) << "Mbarimi" << "Kostoja" << endl;
    cout << string(60, '-') << endl;

    for (int i = 0; i < numRentals; i++) {
        RentalRecord r = rentals[i];
        cout << left
             << setw(22) << r.customerName
             << setw(18) << (r.car.getBrand() + " " + r.car.getModel())
             << setw(10) << r.startDay
             << setw(10) << r.endDay
             << "$" << r.totalCost << endl;
    }
}

// ---- skedaret ----
// ruhet nje vlere ne cdo rresht - me e thjeshta pa delimiter

void RentalSystem::saveToFile() const {
    // ruan makinat
    ofstream cf("cars.txt");
    cf << numCars << "\n";
    for (int i = 0; i < numCars; i++) {
        cf << cars[i].getID()          << "\n";
        cf << cars[i].getBrand()       << "\n";
        cf << cars[i].getModel()       << "\n";
        cf << cars[i].getYear()        << "\n";
        cf << cars[i].getDailyRate()   << "\n";
        cf << cars[i].getIsAvailable() << "\n";
    }
    cf.close();

    // ruan klientet
    ofstream kf("customers.txt");
    kf << numCustomers << "\n";
    for (int i = 0; i < numCustomers; i++) {
        kf << customers[i].getID()      << "\n";
        kf << customers[i].getName()    << "\n";
        kf << customers[i].getPhone()   << "\n";
        kf << customers[i].getStreet()  << "\n";
        kf << customers[i].getCity()    << "\n";
        kf << customers[i].getZipCode() << "\n";
    }
    kf.close();

    // ruan qirate
    ofstream rf("rentals.txt");
    rf << numRentals << "\n";
    for (int i = 0; i < numRentals; i++) {
        RentalRecord r = rentals[i];
        rf << r.customerID              << "\n";
        rf << r.customerName            << "\n";
        rf << r.car.getBrand()          << "\n";
        rf << r.car.getModel()          << "\n";
        rf << r.car.getYear()           << "\n";
        rf << r.car.getDailyRate()      << "\n";
        rf << r.car.getIsAvailable()    << "\n";
        rf << r.startDay                << "\n";
        rf << r.endDay                  << "\n";
        rf << r.totalCost               << "\n";
    }
    rf.close();

    cout << "Te dhenat u ruajten" << endl;
}

void RentalSystem::loadFromFile() {
    // lexon makinat
    ifstream cf("cars.txt");
    if (cf.is_open()) {
        cf >> numCars;
        cf.ignore();
        for (int i = 0; i < numCars; i++) {
            int id, year;
            double rate;
            bool avail;
            string brand, model;
            cf >> id;           cf.ignore();
            getline(cf, brand);
            getline(cf, model);
            cf >> year;         cf.ignore();
            cf >> rate;         cf.ignore();
            cf >> avail;        cf.ignore();
            cars[i] = Car(id, brand, model, year, rate, avail);
        }
        cf.close();
        cout << "U ngarkuan " << numCars << " makina" << endl;
    }

    // lexon klientet
    ifstream kf("customers.txt");
    if (kf.is_open()) {
        kf >> numCustomers;
        kf.ignore();
        for (int i = 0; i < numCustomers; i++) {
            int id;
            string name, phone, street, city, zip;
            kf >> id;           kf.ignore();
            getline(kf, name);
            getline(kf, phone);
            getline(kf, street);
            getline(kf, city);
            getline(kf, zip);
            customers[i] = Customer(id, name, phone, street, city, zip);
        }
        kf.close();
        cout << "U ngarkuan " << numCustomers << " klientë" << endl;
    }

    // lexon qirate
    ifstream rf("rentals.txt");
    if (rf.is_open()) {
        rf >> numRentals;
        rf.ignore();
        for (int i = 0; i < numRentals; i++) {
            int cid, year, start, end;
            double rate, cost;
            bool avail;
            string cname, brand, model;
            rf >> cid;          rf.ignore();
            getline(rf, cname);
            getline(rf, brand);
            getline(rf, model);
            rf >> year;         rf.ignore();
            rf >> rate;         rf.ignore();
            rf >> avail;        rf.ignore();
            rf >> start;        rf.ignore();
            rf >> end;          rf.ignore();
            rf >> cost;         rf.ignore();
            Car c(0, brand, model, year, rate, avail);
            rentals[i] = RentalRecord(cid, cname, c, start, end, cost);
        }
        rf.close();
        cout << "U ngarkuan " << numRentals << " qira" << endl;
    }
}
