#include <iostream>
#include <vector>
#include <string>
#include "vehicle.h"
#include "traffic.h"

using namespace std;

class SmartTrafficSystem {
private:
    TrafficGraph cityMap;
    VehicleRegistry registry;
    IncidentManager incidents;
    TrafficRules rules;
    vector<string> vehicleTypes;

public:
    SmartTrafficSystem(int intersections) : cityMap(intersections) {
        vehicleTypes = {"Car", "Truck", "Motorcycle", "Bus", "Emergency"};
    }

    void addVehicleToSystem() {
        string license, type, owner;
        cout << "Enter license plate: ";
        cin >> license;
        
        cout << "Available vehicle types:\n";
        for (int i = 0; i < vehicleTypes.size(); ++i) {
            cout << i+1 << ". " << vehicleTypes[i] << "\n";
        }
        cout << "Select vehicle type (1-" << vehicleTypes.size() << "): ";
        int typeChoice;
        cin >> typeChoice;
        if (typeChoice < 1 || typeChoice > vehicleTypes.size()) {
            cout << "Invalid choice. Defaulting to Car.\n";
            type = "Car";
        } else {
            type = vehicleTypes[typeChoice-1];
        }

        cout << "Enter owner name: ";
        cin.ignore();
        getline(cin, owner);

        Vehicle newVehicle(license, type, owner);
        registry.registerVehicle(newVehicle);
        cout << "Vehicle registered successfully!\n";
    }

    void manageTraffic() {
        cityMap.displayIntersections();
        cout << "Enter intersection ID to manage: ";
        int id;
        cin >> id;

        cout << "1. Add vehicle to queue\n";
        cout << "2. Process vehicle from queue\n";
        cout << "3. View traffic queue\n";
        cout << "Choice: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            string license;
            cout << "Enter vehicle license plate: ";
            cin >> license;
            
            Vehicle* v = registry.findVehicle(license);
            if (v) {
                cityMap.addVehicleToQueue(id, *v);
                cout << "Vehicle added to queue.\n";
            } else {
                cout << "Vehicle not found in registry.\n";
            }
        } else if (choice == 2) {
            Vehicle v = cityMap.processVehicleFromQueue(id);
            if (v.getLicensePlate() != "") {
                cout << "Processed vehicle: " << v.getLicensePlate() << "\n";
                
                cityMap.displayRoads();
                cout << "Enter destination intersection ID: ";
                int dest;
                cin >> dest;
                cityMap.addVehicleToRoad(id, dest, v);
            } else {
                cout << "No vehicles in queue.\n";
            }
        } else if (choice == 3) {
            cityMap.displayTrafficQueue(id);
        }
    }

    void findOptimalRoute() {
        cityMap.displayIntersections();
        cout << "Enter start intersection ID: ";
        int start;
        cin >> start;
        cout << "Enter end intersection ID: ";
        int end;
        cin >> end;

        vector<int> path = cityMap.findShortestPath(start, end);
        if (path.empty()) {
            cout << "No path exists between these intersections.\n";
        } else {
            cout << "Optimal route:\n";
            for (int i = 0; i < path.size(); ++i) {
                if (i > 0) cout << " -> ";
                cout << path[i];
            }
            cout << "\n";
        }
    }

    void reportIncident() {
        cout << "Enter incident description: ";
        string desc;
        cin.ignore();
        getline(cin, desc);
        incidents.reportIncident(desc);
    }

    void resolveIncident() {
        incidents.resolveLastIncident();
    }

    void viewIncidents() {
        incidents.displayRecentIncidents();
    }

    void viewVehicleRegistry() {
        cout << "1. View all vehicles\n";
        cout << "2. Search for a vehicle\n";
        cout << "Choice: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            registry.displayAllVehicles();
        } else if (choice == 2) {
            string license;
            cout << "Enter license plate: ";
            cin >> license;
            Vehicle* v = registry.findVehicle(license);
            if (v) {
                v->displayInfo();
            } else {
                cout << "Vehicle not found.\n";
            }
        }
    }

    void viewTrafficRules() {
        rules.displayRules();
        rules.displaySpeedLimits();
    }

    void initializeSampleData() {
        cityMap.addIntersection(0, "Downtown Square");
        cityMap.addIntersection(1, "Main Street & 1st Ave");
        cityMap.addIntersection(2, "Central Park Entrance");
        cityMap.addIntersection(3, "City Hospital");
        cityMap.addIntersection(4, "University Campus");

        cityMap.addRoad(0, 1, 5, "Main Street");
        cityMap.addRoad(0, 2, 7, "Park Avenue");
        cityMap.addRoad(1, 2, 3, "1st Avenue");
        cityMap.addRoad(1, 3, 8, "Health Street");
        cityMap.addRoad(2, 4, 10, "University Boulevard");
        cityMap.addRoad(3, 4, 6, "Campus Connector");

        registry.registerVehicle(Vehicle("ABC123", "Car", "Abdullah"));
        registry.registerVehicle(Vehicle("XYZ789", "Truck", "Jawad"));
        registry.registerVehicle(Vehicle("DEF456", "Motorcycle", "Malak"));
        registry.registerVehicle(Vehicle("GHI789", "Bus", "City Transit"));
        registry.registerVehicle(Vehicle("EMG911", "Emergency", "City Hospital"));

        rules.addRule("School buses must stop at all railway crossings");
        rules.addRule("Pedestrians have right of way at crosswalks");
        rules.setSpeedLimit("downtown", 20);
    }

    void displayCityMap() {
        cityMap.displayIntersections();
        cityMap.displayRoads();
    }

    void run() {
        initializeSampleData();

        while (true) {
            cout << "\n=== Smart City Traffic Management System ===\n";
            cout << "Developed by: Abdullah, Jawad, Malak\n";
            cout << "1. Register a new vehicle\n";
            cout << "2. Manage traffic at intersection\n";
            cout << "3. Find optimal route\n";
            cout << "4. Report traffic incident\n";
            cout << "5. Resolve last incident\n";
            cout << "6. View recent incidents\n";
            cout << "7. View vehicle registry\n";
            cout << "8. View traffic rules\n";
            cout << "9. View city map\n";
            cout << "0. Exit\n";
            cout << "Enter your choice: ";

            int choice;
            cin >> choice;

            switch (choice) {
                case 1: addVehicleToSystem(); break;
                case 2: manageTraffic(); break;
                case 3: findOptimalRoute(); break;
                case 4: reportIncident(); break;
                case 5: resolveIncident(); break;
                case 6: viewIncidents(); break;
                case 7: viewVehicleRegistry(); break;
                case 8: viewTrafficRules(); break;
                case 9: displayCityMap(); break;
                case 0: return;
                default: cout << "Invalid choice. Try again.\n";
            }
        }
    }
};

int main() {
    SmartTrafficSystem system(5);
    system.run();
    return 0;
}