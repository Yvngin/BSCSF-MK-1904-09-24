#include <iostream>
#include <string>
#include <fstream>
#include <stdexcept>
using namespace std;

//  TASK 3: Global variable - accessible everywhere
string companyName = "AUTOMASTERS.Inc";

//  TASK 1: Base Vehicle class - the parent of all vehicles
class Vehicle
{
protected:
    string brand; // Each vehicle has its own brand
    string model; // Each vehicle has its own model

public:
    //  TASK 1: Static variable - shared by ALL vehicles
    static int count;

    Vehicle(string b, string m) : brand(b), model(m)
    {
        count++; // Every new vehicle increases the count
    }

    string getBrand() { return brand; }
    string getModel() { return model; }

    //  TASK 4: Update model using local variable
    void updateModel(string newModel)
    {
        string tempModel = newModel; // Local variable - exists only here
        model = tempModel;           // Update the vehicle's model
        cout << "Model updated to: " << model << endl;
    }

    // Virtual function - can be changed by child classes
    virtual void displayinfo()
    {
        cout << "Vehicle Brand: " << brand << ", Model: " << model;
    }

    // Pure virtual - children MUST provide their own version
    virtual string getType() = 0;
    virtual string getSpecificInfo() = 0;
};

//  TASK 1: Initialize static variable (MUST be done outside class)
int Vehicle::count = 0;

//  TASK 2: Car class - child of Vehicle
class Car : public Vehicle
{
private:
    int seats; // Only cars have seats

public:
    //  TASK 6: Check for invalid seats
    Car(string b, string m, int s) : Vehicle(b, m), seats(s)
    {
        if (s <= 0)
        {
            throw invalid_argument("Seats cannot be zero or negative!");
        }
    }

    //  TASK 2: Override display - cars show seat info
    void displayinfo() override
    {
        cout << "Car Brand: " << brand << ", Model: " << model << ", Seats: " << seats << endl;
    }

    string getType() override { return "Car"; }
    string getSpecificInfo() override { return "Seats: " + to_string(seats); }
};

//  TASK 2: MotorBike class - child of Vehicle
class MotorBike : public Vehicle
{
private:
    int engineCapacity; // Only bikes have engine capacity

public:
    //  TASK 6: Check for invalid engine size
    MotorBike(string b, string m, int ec) : Vehicle(b, m), engineCapacity(ec)
    {
        if (ec <= 0)
        {
            throw invalid_argument("Engine capacity cannot be zero or negative!");
        }
    }

    //  TASK 2: Override display - bikes show engine info
    void displayinfo() override
    {
        cout << "MotorBike Brand: " << brand << ", Model: " << model << ", Engine: " << engineCapacity << "cc" << endl;
    }

    string getType() override { return "MotorBike"; }
    string getSpecificInfo() override { return "Engine: " + to_string(engineCapacity) + "cc"; }
};

//  TASK 5: Save vehicles to file
void writeToFile(Vehicle *vehicles[], int size)
{
    ofstream outFile("vehicles.txt");

    outFile << "=== VEHICLE INVENTORY - " << companyName << " ===" << endl;
    outFile << "Total Vehicles: " << Vehicle::count << endl;
    outFile << "=================================" << endl
            << endl;

    for (int i = 0; i < size; i++)
    {
        outFile << "Vehicle " << (i + 1) << ":" << endl;
        outFile << "  Type: " << vehicles[i]->getType() << endl;
        outFile << "  Brand: " << vehicles[i]->getBrand() << endl;
        outFile << "  Model: " << vehicles[i]->getModel() << endl;
        outFile << "  " << vehicles[i]->getSpecificInfo() << endl;
        outFile << endl;
    }

    outFile.close();
    cout << "✓ All vehicles saved to file!" << endl;
}

//  TASK 5: Read vehicles from file
void readFromFile()
{
    ifstream inFile("vehicles.txt");

    string line;
    cout << "\n=== Reading from file ===" << endl;
    while (getline(inFile, line))
    {
        cout << line << endl;
    }

    inFile.close();
}

int main()
{
    //  TASK 6: Protect entire program with try-catch
    try
    {
        cout << "Welcome to " << companyName << endl
             << endl;

        // Create different vehicles
        Car car1("Toyota", "Land Cruiser", 8);
        Car car2("Nissan", "Skyline", 4);
        MotorBike bike1("Kawasaki", "Ninja", 1000);
        MotorBike bike2("Yamaha", "YZF-R15", 40);

        //  TASK 3: Store different types in same array
        Vehicle *vehicles[4];
        vehicles[0] = &car1;
        vehicles[1] = &car2;
        vehicles[2] = &bike1;
        vehicles[3] = &bike2;

        //  TASK 3: Polymorphism magic!
        cout << "=== Showing All Vehicles ===" << endl;
        for (int i = 0; i < 4; i++)
        {
            vehicles[i]->displayinfo(); // Calls correct version automatically!
        }

        //  TASK 4: Update model demonstration
        cout << "\n=== Updating Vehicle ===" << endl;
        vehicles[0]->updateModel("Land Cruiser 2024");

        //  TASK 1 & 3: Show total vehicles using static variable
        cout << "\nTotal vehicles in system: " << Vehicle::count << endl;

        //  TASK 5: File operations
        cout << "\n=== Saving to File ===" << endl;
        writeToFile(vehicles, 4);
        readFromFile();
    }
    //  TASK 6: Catch errors gracefully
    catch (const invalid_argument &e)
    {
        cout << " ERROR: " << e.what() << endl;
        cout << "Please check your vehicle data and try again." << endl;
        return 1;
    }

    cout << "\n All tasks completed successfully!" << endl;
    return 0;
}