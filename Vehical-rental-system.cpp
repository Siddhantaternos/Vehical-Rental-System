#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

/* ============================================================
   ABSTRACT BASE CLASS: Vehicle
   OOP: Abstraction, Encapsulation, Virtual Functions
   ============================================================ */
class Vehicle {
protected:
    int    vehicleId;
    string brand;
    string model;
    float  rentPerDay;
    bool   isAvailable;

    // OOP: Static member — shared across ALL Vehicle objects
    static int totalVehiclesCreated;

public:
    // OOP: Constructor with Initializer List
    Vehicle(int id, const string& b, const string& m, float rent, bool avail)
        : vehicleId(id), brand(b), model(m), rentPerDay(rent), isAvailable(avail) {
        totalVehiclesCreated++;
    }

    // OOP: Copy Constructor
    Vehicle(const Vehicle& other)
        : vehicleId(other.vehicleId), brand(other.brand), model(other.model),
          rentPerDay(other.rentPerDay), isAvailable(other.isAvailable) {
        totalVehiclesCreated++;
    }

    // OOP: Virtual Destructor (essential for polymorphic base class)
    virtual ~Vehicle() {}

    // OOP: Pure Virtual Functions — makes Vehicle an Abstract Class
    virtual string getType()                 const = 0;
    virtual void   printExtra()              const = 0;
    virtual void   saveToFile(ofstream& out) const = 0;
    virtual int    getExtra()                const = 0;

    // OOP: Virtual Function (Polymorphism) — overridden in derived classes
    virtual float calculateRent(int days) const {
        return rentPerDay * days;
    }

    // OOP: Virtual display — overrideable
    virtual void display() const {
        cout << left
             << setw(5)  << vehicleId
             << setw(15) << brand
             << setw(15) << model
             << setw(10) << rentPerDay
             << setw(12) << (isAvailable ? "Available" : "Rented")
             << setw(8)  << getType();
        printExtra();
        cout << endl;
    }

    // OOP: Operator Overloading — compare two vehicles by ID
    bool operator==(const Vehicle& other) const {
        return vehicleId == other.vehicleId;
    }

    // OOP: Operator Overloading — stream output for Vehicle info
    friend ostream& operator<<(ostream& os, const Vehicle& v) {
        os << "[" << v.getType() << " #" << v.vehicleId << "] "
           << v.brand << " " << v.model
           << " | Rs." << v.rentPerDay << "/day"
           << " | " << (v.isAvailable ? "Available" : "Rented");
        return os;
    }

    // OOP: Static method — access static member
    static int getTotalCreated() { return totalVehiclesCreated; }

    // OOP: Encapsulation — Getters and Setters
    int    getId()         const { return vehicleId; }
    string getBrand()      const { return brand; }
    string getModel()      const { return model; }
    float  getRentPerDay() const { return rentPerDay; }
    bool   available()     const { return isAvailable; }
    void   setAvailability(bool status) { isAvailable = status; }
};

// OOP: Static member definition (required outside class)
int Vehicle::totalVehiclesCreated = 0;


/* ============================================================
   DERIVED CLASS: Car
   OOP: Inheritance from Vehicle
   ============================================================ */
class Car : public Vehicle {
private:
    int seats;  // OOP: Encapsulation — private data member

public:
    // OOP: Constructor calling Base class constructor (Constructor Chaining)
    Car(int id, const string& b, const string& m, float rent, bool avail, int s)
        : Vehicle(id, b, m, rent, avail), seats(s) {}

    // OOP: Copy Constructor
    Car(const Car& other) : Vehicle(other), seats(other.seats) {}

    // OOP: Destructor
    ~Car() {}

    // OOP: Operator Overloading — compare seats
    bool operator>(const Car& other) const {
        return seats > other.seats;
    }

    // OOP: Override — Runtime Polymorphism
    string getType()  const override { return "CAR"; }
    int    getExtra() const override { return seats; }

    // OOP: Polymorphism — Car adds AC surcharge on top of base rent
    float calculateRent(int days) const override {
        float acCharge = 200.0f * days;
        return (rentPerDay * days) + acCharge;
    }

    void printExtra() const override {
        cout << "Seats: " << seats;
    }

    void saveToFile(ofstream& out) const override {
        out << vehicleId  << " CAR "
            << brand      << " "
            << model      << " "
            << rentPerDay << " "
            << isAvailable << " "
            << seats      << "\n";
    }
};


/* ============================================================
   DERIVED CLASS: Bike
   OOP: Inheritance from Vehicle
   ============================================================ */
class Bike : public Vehicle {
private:
    int engineCC;  // OOP: Encapsulation — private data member

public:
    // OOP: Constructor calling Base class constructor (Constructor Chaining)
    Bike(int id, const string& b, const string& m, float rent, bool avail, int cc)
        : Vehicle(id, b, m, rent, avail), engineCC(cc) {}

    // OOP: Copy Constructor
    Bike(const Bike& other) : Vehicle(other), engineCC(other.engineCC) {}

    // OOP: Destructor
    ~Bike() {}

    // OOP: Operator Overloading — compare engine CC
    bool operator>(const Bike& other) const {
        return engineCC > other.engineCC;
    }

    // OOP: Override — Runtime Polymorphism
    string getType()  const override { return "BIKE"; }
    int    getExtra() const override { return engineCC; }

    // OOP: Polymorphism — Bike has no extra charge
    float calculateRent(int days) const override {
        return rentPerDay * days;
    }

    void printExtra() const override {
        cout << "CC: " << engineCC;
    }

    void saveToFile(ofstream& out) const override {
        out << vehicleId  << " BIKE "
            << brand      << " "
            << model      << " "
            << rentPerDay << " "
            << isAvailable << " "
            << engineCC   << "\n";
    }
};


/* ============================================================
   CLASS: Customer
   OOP: Encapsulation of customer data
   ============================================================ */
class Customer {
private:
    int    customerId;
    string name;
    string licenseNo;
    string phone;

public:
    // OOP: Constructor
    Customer(int id, const string& n, const string& lic, const string& ph)
        : customerId(id), name(n), licenseNo(lic), phone(ph) {}

    // OOP: Copy Constructor
    Customer(const Customer& other)
        : customerId(other.customerId), name(other.name),
          licenseNo(other.licenseNo), phone(other.phone) {}

    // OOP: Destructor
    ~Customer() {}

    // OOP: Operator Overloading — equality check by ID
    bool operator==(const Customer& other) const {
        return customerId == other.customerId;
    }

    // OOP: Operator Overloading — stream output
    friend ostream& operator<<(ostream& os, const Customer& c) {
        os << "[Customer #" << c.customerId << "] "
           << c.name << " | License: " << c.licenseNo
           << " | Phone: " << c.phone;
        return os;
    }

    // OOP: Getters — Encapsulation
    int    getId()      const { return customerId; }
    string getName()    const { return name; }
    string getLicense() const { return licenseNo; }
    string getPhone()   const { return phone; }

    void display() const {
        cout << left
             << setw(5)  << customerId
             << setw(20) << name
             << setw(20) << licenseNo
             << setw(15) << phone
             << "\n";
    }

    // OOP: File Handling — pipe-delimited to handle spaces in names
    void saveToFile(ofstream& out) const {
        out << customerId << "|" << name << "|" << licenseNo << "|" << phone << "\n";
    }
};


/* ============================================================
   CLASS: Rental
   OOP: Encapsulation — links Vehicle and Customer
   ============================================================ */
class Rental {
private:
    int    rentalId;
    int    customerId;
    int    vehicleId;
    int    days;
    float  totalCost;
    string status;

public:
    // OOP: Constructor
    Rental(int rid, int cid, int vid, int d, float cost, const string& s)
        : rentalId(rid), customerId(cid), vehicleId(vid),
          days(d), totalCost(cost), status(s) {}

    // OOP: Copy Constructor
    Rental(const Rental& other)
        : rentalId(other.rentalId), customerId(other.customerId),
          vehicleId(other.vehicleId), days(other.days),
          totalCost(other.totalCost), status(other.status) {}

    // OOP: Destructor
    ~Rental() {}

    // OOP: Operator Overloading — equality by rental ID
    bool operator==(const Rental& other) const {
        return rentalId == other.rentalId;
    }

    // OOP: Operator Overloading — stream output
    friend ostream& operator<<(ostream& os, const Rental& r) {
        os << "[Rental #" << r.rentalId << "] "
           << "Cust:" << r.customerId << " Veh:" << r.vehicleId
           << " Days:" << r.days << " Rs." << r.totalCost
           << " [" << r.status << "]";
        return os;
    }

    // OOP: Getters — Encapsulation
    int    getId()         const { return rentalId; }
    int    getCustomerId() const { return customerId; }
    int    getVehicleId()  const { return vehicleId; }
    int    getDays()       const { return days; }
    float  getTotalCost()  const { return totalCost; }
    string getStatus()     const { return status; }

    void setStatus(const string& s) { status = s; }

    void display() const {
        cout << left
             << setw(5)  << rentalId
             << setw(10) << customerId
             << setw(10) << vehicleId
             << setw(8)  << days
             << setw(12) << totalCost
             << setw(10) << status
             << "\n";
    }

    // OOP: File Handling — pipe-delimited save
    void saveToFile(ofstream& out) const {
        out << rentalId << "|" << customerId << "|" << vehicleId
            << "|" << days << "|" << totalCost << "|" << status << "\n";
    }
};


/* ============================================================
   CONTROLLER CLASS: RentalSystem
   OOP: Encapsulation of entire system logic
        Uses Polymorphism via Vehicle* pointers
   ============================================================ */
class RentalSystem {
private:
    vector<Vehicle*> vehicles;   // OOP: Polymorphism — stores Car and Bike via base pointer
    vector<Customer> customers;
    vector<Rental>   rentals;
    int nextVehicleId;
    int nextCustomerId;
    int nextRentalId;

public:
    // OOP: Constructor — loads all data from files on startup
    RentalSystem() : nextVehicleId(1), nextCustomerId(1), nextRentalId(1) {
        loadVehicles();
        loadCustomers();
        loadRentals();
    }

    // OOP: Destructor — cleans up dynamic memory (prevents memory leak)
    ~RentalSystem() {
        for (auto v : vehicles)
            delete v;
    }

    /* ─── ADD VEHICLE ─── */
    void addVehicle() {
        int choice;
        cout << "1. Car\n2. Bike\nChoose: ";
        cin >> choice;

        if (cin.fail() || (choice != 1 && choice != 2)) {
            resetInput();
            cout << "Invalid choice.\n";
            return;
        }

        string brand, model;
        float rent;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Brand: ";        getline(cin, brand);
        cout << "Model: ";        getline(cin, model);
        cout << "Rent per day: "; cin >> rent;

        if (cin.fail() || rent <= 0) { resetInput(); cout << "Invalid rent.\n"; return; }

        if (choice == 1) {
            int seats;
            cout << "Seats: "; cin >> seats;
            if (cin.fail() || seats <= 0) { resetInput(); cout << "Invalid.\n"; return; }
            vehicles.push_back(new Car(nextVehicleId++, brand, model, rent, true, seats));
        } else {
            int cc;
            cout << "Engine CC: "; cin >> cc;
            if (cin.fail() || cc <= 0) { resetInput(); cout << "Invalid.\n"; return; }
            vehicles.push_back(new Bike(nextVehicleId++, brand, model, rent, true, cc));
        }

        saveVehicles();
        // OOP: Using static method
        cout << "Vehicle added! Total vehicles ever created: " << Vehicle::getTotalCreated() << "\n";
    }

    /* ─── ADD CUSTOMER ─── */
    void addCustomer() {
        string name, license, phone;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Name: ";       getline(cin, name);
        cout << "License No: "; getline(cin, license);
        cout << "Phone: ";      getline(cin, phone);

        Customer c(nextCustomerId++, name, license, phone);
        customers.push_back(c);
        saveCustomers();

        // OOP: Using overloaded << operator
        cout << "Added: " << c << "\n";
    }

    /* ─── SHOW VEHICLES ─── */
    void showVehicles() const {
        cout << "\n" << left
             << setw(5)  << "ID"
             << setw(15) << "Brand"
             << setw(15) << "Model"
             << setw(10) << "Rent"
             << setw(12) << "Status"
             << setw(8)  << "Type"
             << "Extra\n";
        cout << string(80, '-') << "\n";

        // OOP: Polymorphism — calls correct display() for Car or Bike at runtime
        for (auto v : vehicles)
            v->display();
    }

    /* ─── SHOW CUSTOMERS ─── */
    void showCustomers() const {
        cout << "\n" << left
             << setw(5)  << "ID"
             << setw(20) << "Name"
             << setw(20) << "License"
             << setw(15) << "Phone" << "\n";
        cout << string(60, '-') << "\n";
        for (auto& c : customers)
            c.display();
    }

    /* ─── SHOW RENTALS ─── */
    void showRentals() const {
        cout << "\n" << left
             << setw(5)  << "ID"
             << setw(10) << "CustID"
             << setw(10) << "VehID"
             << setw(8)  << "Days"
             << setw(12) << "Cost"
             << setw(10) << "Status" << "\n";
        cout << string(60, '-') << "\n";
        for (auto& r : rentals)
            r.display();
    }

    /* ─── SHOW AVAILABLE VEHICLES ─── */
    void showAvailable() const {
        cout << "\n--- Currently Available Vehicles ---\n";
        cout << left
             << setw(5)  << "ID"
             << setw(15) << "Brand"
             << setw(15) << "Model"
             << setw(10) << "Rent"
             << setw(12) << "Status"
             << setw(8)  << "Type"
             << "Extra\n";
        cout << string(80, '-') << "\n";

        bool found = false;
        for (auto v : vehicles) {
            if (v->available()) {
                v->display();
                found = true;
            }
        }
        if (!found) cout << "No vehicles currently available.\n";
    }

    /* ─── RENT VEHICLE ─── */
    void rentVehicle() {
        if (customers.empty()) { cout << "No customers registered. Add a customer first.\n"; return; }
        if (vehicles.empty())  { cout << "No vehicles in system.\n"; return; }

        int custId, vehId, days;

        showCustomers();
        cout << "Enter Customer ID: "; cin >> custId;
        if (cin.fail()) { resetInput(); cout << "Invalid input.\n"; return; }

        showAvailable();
        cout << "Enter Vehicle ID: "; cin >> vehId;
        cout << "Number of Days: ";   cin >> days;

        if (cin.fail() || days <= 0) { resetInput(); cout << "Invalid input.\n"; return; }

        // Find customer using overloaded ==
        bool custFound = false;
        for (auto& c : customers) {
            if (c.getId() == custId) { custFound = true; break; }
        }
        if (!custFound) { cout << "Customer ID not found.\n"; return; }

        // Find vehicle and rent
        for (auto v : vehicles) {
            if (v->getId() == vehId && v->available()) {
                // OOP: Polymorphism — calculateRent() behaves differently for Car vs Bike
                float cost = v->calculateRent(days);

                // OOP: Using overloaded << to print vehicle info
                cout << "\nRenting: " << *v << "\n";
                cout << "Total Rent (incl. charges): Rs." << cost << "\n";

                v->setAvailability(false);
                rentals.push_back(Rental(nextRentalId++, custId, vehId, days, cost, "ACTIVE"));

                saveVehicles();
                saveRentals();
                cout << "Vehicle rented successfully!\n";
                return;
            }
        }
        cout << "Vehicle not available or ID not found.\n";
    }

    /* ─── RETURN VEHICLE ─── */
    void returnVehicle() {
        if (rentals.empty()) { cout << "No active rentals.\n"; return; }

        showRentals();
        int rentalId;
        cout << "Enter Rental ID to return: "; cin >> rentalId;
        if (cin.fail()) { resetInput(); cout << "Invalid input.\n"; return; }

        for (auto& r : rentals) {
            if (r.getId() == rentalId && r.getStatus() == "ACTIVE") {
                r.setStatus("RETURNED");

                for (auto v : vehicles) {
                    if (v->getId() == r.getVehicleId()) {
                        v->setAvailability(true);
                        break;
                    }
                }

                saveVehicles();
                saveRentals();
                cout << "Vehicle returned successfully!\n";
                return;
            }
        }
        cout << "Rental ID not found or already returned.\n";
    }

    /* ─── RENTAL HISTORY BY CUSTOMER ─── */
    void rentalHistory() {
        if (customers.empty()) { cout << "No customers in system.\n"; return; }

        showCustomers();
        int custId;
        cout << "Enter Customer ID to view history: "; cin >> custId;
        if (cin.fail()) { resetInput(); cout << "Invalid input.\n"; return; }

        // Find customer name
        string custName = "Unknown";
        for (auto& c : customers) {
            if (c.getId() == custId) { custName = c.getName(); break; }
        }

        cout << "\n--- Rental History for " << custName << " ---\n";
        cout << left
             << setw(5)  << "ID"
             << setw(10) << "VehID"
             << setw(8)  << "Days"
             << setw(12) << "Cost"
             << setw(10) << "Status"
             << "Vehicle\n";
        cout << string(70, '-') << "\n";

        bool found = false;
        for (auto& r : rentals) {
            if (r.getCustomerId() == custId) {
                // Print rental info
                cout << left
                     << setw(5)  << r.getId()
                     << setw(10) << r.getVehicleId()
                     << setw(8)  << r.getDays()
                     << setw(12) << r.getTotalCost()
                     << setw(10) << r.getStatus();

                // Find vehicle details using overloaded <<
                for (auto v : vehicles) {
                    if (v->getId() == r.getVehicleId()) {
                        cout << v->getBrand() << " " << v->getModel();
                        break;
                    }
                }
                cout << "\n";
                found = true;
            }
        }
        if (!found) cout << "No rental history found for this customer.\n";
    }

    /* ─── SYSTEM STATS ─── */
    void showStats() const {
        int totalVeh    = vehicles.size();
        int available   = 0, rented = 0;
        int totalCust   = customers.size();
        int activeRent  = 0, returned = 0;
        float totalRevenue = 0;

        for (auto v : vehicles) {
            if (v->available()) available++;
            else rented++;
        }
        for (auto& r : rentals) {
            if (r.getStatus() == "ACTIVE")    activeRent++;
            else                              returned++;
            totalRevenue += r.getTotalCost();
        }

        cout << "\n========= SYSTEM STATISTICS =========\n";
        cout << "Total Vehicles   : " << totalVeh   << " (" << available << " available, " << rented << " rented)\n";
        cout << "Total Customers  : " << totalCust  << "\n";
        cout << "Active Rentals   : " << activeRent << "\n";
        cout << "Completed Rentals: " << returned   << "\n";
        cout << "Total Revenue    : Rs." << totalRevenue << "\n";
        // OOP: Static member usage
        cout << "Vehicles ever created (incl. loaded): " << Vehicle::getTotalCreated() << "\n";
        cout << "=====================================\n";
    }

private:
    /* ============================================================
       FILE HANDLING — Save & Load all 3 data files
       ============================================================ */

    void saveVehicles() const {
        ofstream out("vehicles.txt");
        for (auto v : vehicles)
            v->saveToFile(out);
    }

    void saveCustomers() const {
        ofstream out("customers.txt");
        for (auto& c : customers)
            c.saveToFile(out);
    }

    void saveRentals() const {
        ofstream out("rentals.txt");
        for (auto& r : rentals)
            r.saveToFile(out);
    }

    // vehicles.txt format: space-separated (no spaces in brand/model)
    void loadVehicles() {
        ifstream in("vehicles.txt");
        if (!in) return;

        int id, extra;
        string type, brand, model;
        float rent;
        bool avail;

        while (in >> id >> type >> brand >> model >> rent >> avail >> extra) {
            if (type == "CAR")
                vehicles.push_back(new Car(id, brand, model, rent, avail, extra));
            else
                vehicles.push_back(new Bike(id, brand, model, rent, avail, extra));
            nextVehicleId = max(nextVehicleId, id + 1);
        }
        if (!vehicles.empty())
            cout << "Vehicles loaded: " << vehicles.size() << "\n";
    }

    // customers.txt format: pipe-delimited (supports spaces in name)
    void loadCustomers() {
        ifstream in("customers.txt");
        if (!in) return;

        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            istringstream ss(line);
            string idStr, name, license, phone;

            getline(ss, idStr,   '|');
            getline(ss, name,    '|');
            getline(ss, license, '|');
            getline(ss, phone,   '|');

            if (idStr.empty() || name.empty()) continue;
            int id = stoi(idStr);
            customers.push_back(Customer(id, name, license, phone));
            nextCustomerId = max(nextCustomerId, id + 1);
        }
        if (!customers.empty())
            cout << "Customers loaded: " << customers.size() << "\n";
    }

    // rentals.txt format: pipe-delimited
    void loadRentals() {
        ifstream in("rentals.txt");
        if (!in) return;

        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            istringstream ss(line);
            string ridS, cidS, vidS, daysS, costS, status;

            getline(ss, ridS,   '|');
            getline(ss, cidS,   '|');
            getline(ss, vidS,   '|');
            getline(ss, daysS,  '|');
            getline(ss, costS,  '|');
            getline(ss, status, '|');

            if (ridS.empty()) continue;
            int rid  = stoi(ridS);
            int cid  = stoi(cidS);
            int vid  = stoi(vidS);
            int days = stoi(daysS);
            float cost = stof(costS);

            rentals.push_back(Rental(rid, cid, vid, days, cost, status));
            nextRentalId = max(nextRentalId, rid + 1);
        }
        if (!rentals.empty())
            cout << "Rentals loaded:   " << rentals.size() << "\n";
    }

    void resetInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
};


/* ============================================================
   MAIN
   ============================================================ */
int main() {
    RentalSystem system;
    int choice;

    while (true) {
        cout << "\n==============================\n";
        cout << "   VEHICLE RENTAL SYSTEM\n";
        cout << "==============================\n";
        cout << " 1. Add Vehicle\n";
        cout << " 2. Add Customer\n";
        cout << " 3. Show All Vehicles\n";
        cout << " 4. Show All Customers\n";
        cout << " 5. Show Available Vehicles\n";
        cout << " 6. Rent Vehicle\n";
        cout << " 7. Return Vehicle\n";
        cout << " 8. Show All Rentals\n";
        cout << " 9. Customer Rental History\n";
        cout << "10. System Statistics\n";
        cout << "11. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        switch (choice) {
            case  1: system.addVehicle();    break;
            case  2: system.addCustomer();   break;
            case  3: system.showVehicles();  break;
            case  4: system.showCustomers(); break;
            case  5: system.showAvailable(); break;
            case  6: system.rentVehicle();   break;
            case  7: system.returnVehicle(); break;
            case  8: system.showRentals();   break;
            case  9: system.rentalHistory(); break;
            case 10: system.showStats();     break;
            case 11: cout << "Goodbye!\n"; return 0;
            default: cout << "Invalid option.\n";
        }
    }
}