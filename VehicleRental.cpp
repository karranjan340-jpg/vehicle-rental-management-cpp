// Vehicle Rental Management System (C++)
// OOP: Inheritance, Runtime Polymorphism, Abstraction, Encapsulation
// Compile: g++ -std=c++14 VehicleRental.cpp -o rental
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <limits>
using namespace std;

// ===================== Vehicle =====================

// Abstract base class (Abstraction)
class Vehicle {
protected:                       // Encapsulation: data hidden from outside
    int id;
    std::string brand;
    std::string model;
    double ratePerDay;
    bool available;

public:
    Vehicle(int id, const std::string& brand, const std::string& model, double rate)
        : id(id), brand(brand), model(model), ratePerDay(rate), available(true) {}

    virtual ~Vehicle() = default;

    // Pure virtual functions -> Abstraction + Runtime Polymorphism
    virtual double calculateRent(int days) const = 0;
    virtual std::string getType() const = 0;

    virtual void display() const {
        std::cout << std::left << std::setw(5) << id
                  << std::setw(8) << getType()
                  << std::setw(12) << brand
                  << std::setw(14) << model
                  << std::setw(10) << ratePerDay
                  << std::setw(11) << (available ? "Available" : "Rented");
    }

    // Getters / setters (Encapsulation)
    int getId() const { return id; }
    double getRate() const { return ratePerDay; }
    bool isAvailable() const { return available; }
    void rentOut() { available = false; }
    void giveBack() { available = true; }
};

// ===================== Car =====================

// Inheritance: Car IS-A Vehicle
class Car : public Vehicle {
    int seats;
public:
    Car(int id, const std::string& brand, const std::string& model, double rate, int seats)
        : Vehicle(id, brand, model, rate), seats(seats) {}

    // Rent = base + 10% insurance
    double calculateRent(int days) const override {
        double base = ratePerDay * days;
        return base + base * 0.10;
    }

    std::string getType() const override { return "Car"; }

    void display() const override {
        Vehicle::display();
        std::cout << "Seats: " << seats << "  (10% insurance included)\n";
    }
};

// ===================== Bike =====================

// Inheritance: Bike IS-A Vehicle
class Bike : public Vehicle {
    int engineCC;
public:
    Bike(int id, const std::string& brand, const std::string& model, double rate, int cc)
        : Vehicle(id, brand, model, rate), engineCC(cc) {}

    // Rent = base, 15% discount if rented for 7+ days
    double calculateRent(int days) const override {
        double base = ratePerDay * days;
        if (days >= 7) base -= base * 0.15;
        return base;
    }

    std::string getType() const override { return "Bike"; }

    void display() const override {
        Vehicle::display();
        std::cout << "Engine: " << engineCC << "cc  (15% off for 7+ days)\n";
    }
};

// ===================== RentalSystem =====================

class RentalSystem {
    struct Rental { std::string customer; int bookedDays; };

    std::vector<std::unique_ptr<Vehicle>> vehicles;
    std::map<int, Rental> activeRentals;   // vehicleId -> rental info

    Vehicle* find(int id) {
        for (auto& v : vehicles)
            if (v->getId() == id) return v.get();
        return nullptr;
    }

    static void header() {
        std::cout << std::left << std::setw(5) << "ID" << std::setw(8) << "Type"
                  << std::setw(12) << "Brand" << std::setw(14) << "Model"
                  << std::setw(10) << "Rate/Day" << std::setw(11) << "Status"
                  << "Details\n" << std::string(75, '-') << "\n";
    }

public:
    void addVehicle(std::unique_ptr<Vehicle> v) { vehicles.push_back(std::move(v)); }

    void showAll() const {
        header();
        for (const auto& v : vehicles) v->display();
    }

    void showAvailable() const {
        header();
        bool any = false;
        for (const auto& v : vehicles)
            if (v->isAvailable()) { v->display(); any = true; }
        if (!any) std::cout << "No vehicles available right now.\n";
    }

    bool checkAvailability(int id) {
        Vehicle* v = find(id);
        if (!v) { std::cout << "Vehicle not found.\n"; return false; }
        std::cout << "Vehicle " << id << (v->isAvailable() ? " is available.\n" : " is currently rented.\n");
        return v->isAvailable();
    }

    void rentVehicle(int id, const std::string& customer, int days) {
        Vehicle* v = find(id);
        if (!v)               { std::cout << "Vehicle not found.\n"; return; }
        if (!v->isAvailable()){ std::cout << "Sorry, vehicle already rented.\n"; return; }
        if (days <= 0)        { std::cout << "Days must be at least 1.\n"; return; }

        v->rentOut();
        activeRentals[id] = {customer, days};
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Rented " << v->getType() << " " << id << " to " << customer
                  << " for " << days << " day(s).\n"
                  << "Estimated rent: Rs. " << v->calculateRent(days) << "\n";
    }

    void returnVehicle(int id, int actualDays) {
        Vehicle* v = find(id);
        if (!v) { std::cout << "Vehicle not found.\n"; return; }
        auto it = activeRentals.find(id);
        if (it == activeRentals.end()) { std::cout << "This vehicle is not rented.\n"; return; }
        if (actualDays <= 0) { std::cout << "Days must be at least 1.\n"; return; }

        double total = v->calculateRent(actualDays);   // runtime polymorphism
        double lateFee = 0;
        if (actualDays > it->second.bookedDays)
            lateFee = (actualDays - it->second.bookedDays) * v->getRate() * 0.5;

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\n------ BILL ------\n"
                  << "Customer : " << it->second.customer << "\n"
                  << "Vehicle  : " << v->getType() << " (ID " << id << ")\n"
                  << "Days used: " << actualDays << " (booked " << it->second.bookedDays << ")\n"
                  << "Rent     : Rs. " << total << "\n"
                  << "Late fee : Rs. " << lateFee << "\n"
                  << "TOTAL    : Rs. " << total + lateFee << "\n"
                  << "------------------\n";

        v->giveBack();
        activeRentals.erase(it);
    }
};

// ===================== main =====================

static int readInt(const string& prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. " << prompt;
    }
    return x;
}

int main() {
    RentalSystem sys;

    // Sample data
    sys.addVehicle(make_unique<Car>(1, "Maruti", "Swift", 1500, 5));
    sys.addVehicle(make_unique<Car>(2, "Hyundai", "Creta", 2500, 5));
    sys.addVehicle(make_unique<Car>(3, "Toyota", "Innova", 3500, 7));
    sys.addVehicle(make_unique<Bike>(4, "Honda", "Activa", 500, 110));
    sys.addVehicle(make_unique<Bike>(5, "Royal Enfield", "Classic 350", 900, 350));
    sys.addVehicle(make_unique<Bike>(6, "Yamaha", "R15", 800, 155));

    int choice;
    do {
        cout << "\n===== Vehicle Rental Management System =====\n"
             << "1. Show all vehicles\n"
             << "2. Show available vehicles\n"
             << "3. Check availability\n"
             << "4. Rent a vehicle\n"
             << "5. Return a vehicle\n"
             << "0. Exit\n";
        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: sys.showAll(); break;
            case 2: sys.showAvailable(); break;
            case 3: sys.checkAvailability(readInt("Vehicle ID: ")); break;
            case 4: {
                int id = readInt("Vehicle ID: ");
                string name;
                cout << "Customer name: ";
                cin >> ws; getline(cin, name);
                int days = readInt("Number of days: ");
                sys.rentVehicle(id, name, days);
                break;
            }
            case 5: {
                int id = readInt("Vehicle ID: ");
                int days = readInt("Actual days used: ");
                sys.returnVehicle(id, days);
                break;
            }
            case 0: cout << "Thank you!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}
