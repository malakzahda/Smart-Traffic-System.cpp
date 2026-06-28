#ifndef VEHICLE_H
#define VEHICLE_H

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

// Vehicle class to store vehicle information
class Vehicle {
private:
    string licensePlate;
    string type;
    string owner;
    time_t registrationDate;

public:
    Vehicle(string lp, string t, string o) : licensePlate(lp), type(t), owner(o) {
        registrationDate = time(nullptr);
    }

    string getLicensePlate() const { return licensePlate; }
    string getType() const { return type; }
    string getOwner() const { return owner; }
    time_t getRegistrationDate() const { return registrationDate; }

    void displayInfo() const {
        cout << "License Plate: " << licensePlate << "\n";
        cout << "Type: " << type << "\n";
        cout << "Owner: " << owner << "\n";
        cout << "Registration Date: " << ctime(&registrationDate);
    }
};

// BST Node for vehicle registration
class VehicleBSTNode {
public:
    Vehicle vehicle;
    VehicleBSTNode* left;
    VehicleBSTNode* right;

    VehicleBSTNode(Vehicle v) : vehicle(v), left(nullptr), right(nullptr) {}
};

// BST for vehicle registration
class VehicleRegistry {
private:
    VehicleBSTNode* root;

    VehicleBSTNode* insert(VehicleBSTNode* node, Vehicle vehicle) {
        if (node == nullptr) {
            return new VehicleBSTNode(vehicle);
        }

        if (vehicle.getLicensePlate() < node->vehicle.getLicensePlate()) {
            node->left = insert(node->left, vehicle);
        } else if (vehicle.getLicensePlate() > node->vehicle.getLicensePlate()) {
            node->right = insert(node->right, vehicle);
        }

        return node;
    }

    VehicleBSTNode* search(VehicleBSTNode* node, string licensePlate) const {
        if (node == nullptr || node->vehicle.getLicensePlate() == licensePlate) {
            return node;
        }

        if (licensePlate < node->vehicle.getLicensePlate()) {
            return search(node->left, licensePlate);
        } else {
            return search(node->right, licensePlate);
        }
    }

    void inOrderTraversal(VehicleBSTNode* node) const {
        if (node != nullptr) {
            inOrderTraversal(node->left);
            node->vehicle.displayInfo();
            cout << "------------------------\n";
            inOrderTraversal(node->right);
        }
    }

public:
    VehicleRegistry() : root(nullptr) {}

    void registerVehicle(Vehicle vehicle) {
        root = insert(root, vehicle);
    }

    Vehicle* findVehicle(string licensePlate) const {
        VehicleBSTNode* node = search(root, licensePlate);
        return node ? &node->vehicle : nullptr;
    }

    void displayAllVehicles() const {
        cout << "=== Vehicle Registry ===\n";
        inOrderTraversal(root);
    }
};

#endif