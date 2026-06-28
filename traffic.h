#ifndef TRAFFIC_H
#define TRAFFIC_H

#include <vector>
#include <queue>
#include <stack>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include <limits>
#include <ctime>
#include <iostream>
#include "vehicle.h"

using namespace std;

// Graph to represent city intersections and roads
class TrafficGraph {
private:
    struct Edge {
        int dest;
        int weight;
        string name;
        list<Vehicle> vehicles;
    };

    struct Intersection {
        int id;
        string name;
        queue<Vehicle> trafficQueue;
    };

    vector<Intersection> intersections;
    vector<vector<Edge>> adjacencyList;

public:
    TrafficGraph(int size) {
        adjacencyList.resize(size);
        intersections.resize(size);
        for (int i = 0; i < size; ++i) {
            intersections[i].id = i;
            intersections[i].name = "Intersection " + to_string(i);
        }
    }

    void addIntersection(int id, string name) {
        if (id >= 0 && id < intersections.size()) {
            intersections[id].name = name;
        }
    }

    void addRoad(int src, int dest, int weight, string name) {
        if (src >= 0 && src < intersections.size() && 
            dest >= 0 && dest < intersections.size()) {
            adjacencyList[src].push_back({dest, weight, name});
            adjacencyList[dest].push_back({src, weight, name});
        }
    }

    void addVehicleToQueue(int intersectionId, Vehicle vehicle) {
        if (intersectionId >= 0 && intersectionId < intersections.size()) {
            intersections[intersectionId].trafficQueue.push(vehicle);
        }
    }

    Vehicle processVehicleFromQueue(int intersectionId) {
        if (intersectionId >= 0 && intersectionId < intersections.size() && 
            !intersections[intersectionId].trafficQueue.empty()) {
            Vehicle v = intersections[intersectionId].trafficQueue.front();
            intersections[intersectionId].trafficQueue.pop();
            return v;
        }
        return Vehicle("", "", "");
    }

    void addVehicleToRoad(int src, int dest, Vehicle vehicle) {
        for (auto& edge : adjacencyList[src]) {
            if (edge.dest == dest) {
                edge.vehicles.push_back(vehicle);
                return;
            }
        }
    }

    void displayRoadVehicles(int src, int dest) {
        for (auto& edge : adjacencyList[src]) {
            if (edge.dest == dest) {
                cout << "Vehicles on road " << edge.name << " between " 
                     << intersections[src].name << " and " 
                     << intersections[dest].name << ":\n";
                
                for (const auto& vehicle : edge.vehicles) {
                    cout << "- " << vehicle.getLicensePlate() << " (" << vehicle.getType() << ")\n";
                }
                return;
            }
        }
        cout << "Road not found.\n";
    }

    void displayTrafficQueue(int intersectionId) {
        if (intersectionId >= 0 && intersectionId < intersections.size()) {
            cout << "Traffic queue at " << intersections[intersectionId].name << ":\n";
            
            queue<Vehicle> temp = intersections[intersectionId].trafficQueue;
            int position = 1;
            while (!temp.empty()) {
                Vehicle v = temp.front();
                cout << position++ << ". " << v.getLicensePlate() << " (" << v.getType() << ")\n";
                temp.pop();
            }
        }
    }

    vector<int> findShortestPath(int start, int end) {
        vector<int> dist(intersections.size(), numeric_limits<int>::max());
        vector<int> prev(intersections.size(), -1);
        vector<bool> visited(intersections.size(), false);

        dist[start] = 0;

        for (int i = 0; i < intersections.size(); ++i) {
            int u = -1;
            for (int j = 0; j < intersections.size(); ++j) {
                if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                    u = j;
                }
            }

            if (dist[u] == numeric_limits<int>::max()) break;
            visited[u] = true;

            for (const auto& edge : adjacencyList[u]) {
                int v = edge.dest;
                int alt = dist[u] + edge.weight;
                if (alt < dist[v]) {
                    dist[v] = alt;
                    prev[v] = u;
                }
            }
        }

        vector<int> path;
        if (dist[end] == numeric_limits<int>::max()) return path;

        for (int at = end; at != -1; at = prev[at]) {
            path.push_back(at);
        }
        reverse(path.begin(), path.end());

        return path;
    }

    void displayIntersections() {
        cout << "=== City Intersections ===\n";
        for (const auto& intersection : intersections) {
            cout << intersection.id << ": " << intersection.name << "\n";
        }
    }

    void displayRoads() {
        cout << "=== City Roads ===\n";
        for (int i = 0; i < intersections.size(); ++i) {
            for (const auto& edge : adjacencyList[i]) {
                if (i < edge.dest) {
                    cout << intersections[i].name << " <--(" << edge.weight << " min, " 
                         << edge.name << ")--> " << intersections[edge.dest].name << "\n";
                }
            }
        }
    }
};

// Incident management system
class IncidentManager {
private:
    stack<string> incidentStack;

public:
    void reportIncident(string description) {
        time_t now = time(nullptr);
        string timestamp = ctime(&now);
        timestamp.erase(timestamp.length() - 1);
        string fullReport = "[" + timestamp + "] " + description;
        incidentStack.push(fullReport);
        cout << "Incident reported: " << fullReport << "\n";
    }

    void resolveLastIncident() {
        if (!incidentStack.empty()) {
            string lastIncident = incidentStack.top();
            incidentStack.pop();
            cout << "Resolved incident: " << lastIncident << "\n";
        } else {
            cout << "No incidents to resolve.\n";
        }
    }

    void displayRecentIncidents() {
        if (incidentStack.empty()) {
            cout << "No recent incidents.\n";
            return;
        }

        cout << "=== Recent Incidents ===\n";
        stack<string> temp = incidentStack;
        int count = 1;
        while (!temp.empty()) {
            cout << count++ << ". " << temp.top() << "\n";
            temp.pop();
        }
    }
};

// Traffic rules and signals
class TrafficRules {
private:
    vector<string> rules;
    map<string, int> speedLimits;

public:
    TrafficRules() {
        rules = {
            "No parking during rush hours (7-9 AM, 4-6 PM)",
            "Right turns allowed on red after full stop",
            "Speed limits must be obeyed",
            "Emergency vehicles have right of way",
            "No cell phone use while driving"
        };

        speedLimits = {
            {"residential", 25},
            {"urban", 35},
            {"highway", 65},
            {"school", 15}
        };
    }

    void displayRules() {
        cout << "=== Traffic Rules ===\n";
        for (const auto& rule : rules) {
            cout << "- " << rule << "\n";
        }
    }

    void displaySpeedLimits() {
        cout << "=== Speed Limits ===\n";
        for (const auto& limit : speedLimits) {
            cout << limit.first << " area: " << limit.second << " mph\n";
        }
    }

    void addRule(string rule) {
        rules.push_back(rule);
    }

    void setSpeedLimit(string area, int limit) {
        speedLimits[area] = limit;
    }
};

#endif