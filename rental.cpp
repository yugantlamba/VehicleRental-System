#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;


struct Vehicle {
    int id;
    string type;
    string model;
    bool available;
};


class RentalSystem {

public:

    
    bool login() {
        string username;
        string password;
        cout << "\n........ADMIN LOGIN........\n";
        cout << "Enter Username: ";
        cin >> username;
        cout << "Enter Password: ";
        cin >> password;
        if (username == "admin" && password == "123") {
            cout << "Login Successful!\n";
            return true;
        } else {
            cout << "Invalid Login!\n";
            return false;
        }
    }

    
    bool isDuplicateID(int searchID) {
        ifstream file("vehicles.txt");
        Vehicle v;
        while (true) {
            file >> v.id >> v.type >> v.model >> v.available;
            if (file.fail()) {
                break;
            }
            if (v.id == searchID) {
                file.close();
                return true;
            }
        }
        file.close();
        return false;
    }

    
    void addVehicle() {
        int id;
        string type;
        string model;
        cout << "Enter Type (Car/Bike): ";
        cin >> type;
        cout << "Enter ID: ";
        cin >> id;
        if (isDuplicateID(id) == true) {
            cout << "Error: ID already exists\n";
            return;
        }
        cout << "Enter Model: ";
        cin >> model;
        ofstream file("vehicles.txt", ios::app);
        file << id << " " << type << " " << model << " 1\n";
        file.close();
        cout << "Vehicle Added Successfully!\n";
    }

    void deleteVehicle() {
        int id;
        showVehicles();
        cout << "\nEnter Vehicle ID to delete: ";
        cin >> id;

        if (!isDuplicateID(id)) {
            cout << "Error: Vehicle ID not found\n";
            return;
        }

        ifstream file("vehicles.txt");
        ofstream temp("temp.txt");

        string line;
        bool deleted = false;

        while (getline(file, line)) {
            int fileId;
            istringstream ss(line);
            ss >> fileId;

            if (fileId == id) {
                deleted = true;
            } else {
                temp << line << "\n";
            }
        }

        file.close();
        temp.close();

        remove("vehicles.txt");
        rename("temp.txt", "vehicles.txt");

        if (deleted)
            cout << "Vehicle Deleted Successfully!\n";
    }

    
    void showVehicles() {
        ifstream file("vehicles.txt");
        Vehicle v;
        cout << "\n........All Vehicles........\n";
        while (true) {
            file >> v.id >> v.type >> v.model >> v.available;
            if (file.fail()) {
                break;
            }
            cout << "ID: " << v.id;
            cout << " | " << v.type;
            cout << " | " << v.model;
            cout << " | Available: ";
            if (v.available == true) {
                cout << "Yes";
            } else {
                cout << "No";
            }
            cout << endl;
        }
        file.close();
    }

    
    void showAvailableVehicles() {
        ifstream file("vehicles.txt");
        Vehicle v;
        bool found = false;
        cout << "\n........Available Vehicles........\n";
        while (true) {
            file >> v.id >> v.type >> v.model >> v.available;
            if (file.fail()) {
                break;
            }
            if (v.available == true) {
                cout << "ID: " << v.id;
                cout << " | " << v.type;
                cout << " | " << v.model << endl;
                found = true;
            }
        }
        if (found == false) {
            cout << "No vehicles available!\n";
        }
        file.close();
    }

    
    void showRentedVehicles() {
        ifstream file("vehicles.txt");
        Vehicle v;
        bool found = false;
        cout << "\n.......Rented Vehicles.......\n";
        while (true) {
            file >> v.id >> v.type >> v.model >> v.available;
            if (file.fail()) {
                break;}
            if (v.available == false) {
                cout << "ID: " << v.id;
                cout << " | " << v.type;
                cout << " | " << v.model << endl;
                found = true;
            }
        }
        if (found == false) {
            cout << "No vehicles are currently rented!\n";
        }
        file.close();
    }

    
    void rentVehicle() {
        showAvailableVehicles();
        int searchID;
        cout << "\nEnter Vehicle ID to rent: ";
        cin >> searchID;
        Vehicle arr[100];
        int count = 0;
        ifstream file("vehicles.txt");
        while (true) {
            file >> arr[count].id >> arr[count].type
                 >> arr[count].model >> arr[count].available;
            if (file.fail()) {
                break;
            }
            count = count + 1;
        }
        file.close();
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (arr[i].id == searchID && arr[i].available == true) {
                arr[i].available = false;
                found = true;
            }
        }

        if (found == false) {
            cout << "Vehicle not available!\n";
            return;
        }
        ofstream out("vehicles.txt");
        for (int i = 0; i < count; i++) {
            out << arr[i].id << " ";
            out << arr[i].type << " ";
            out << arr[i].model << " ";
            out << arr[i].available << endl;
        }
        out.close();
        ofstream rentFile("rentals.txt", ios::app);
        rentFile << "Vehicle ID " << searchID << " rented\n";
        rentFile.close();
        cout << "Vehicle Rented Successfully!\n";
    }

    
    void returnVehicle() {
        showRentedVehicles();
        int searchID;
        cout << "\nEnter Vehicle ID to return: ";
        cin >> searchID;
        Vehicle arr[100];
        int count = 0;
        ifstream file("vehicles.txt");
        while (true) {
            file >> arr[count].id >> arr[count].type
                 >> arr[count].model >> arr[count].available;
            if (file.fail()) {
                break;
            }
            count = count + 1;
        }
        file.close();
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (arr[i].id == searchID && arr[i].available == false) {
                arr[i].available = true;
                found = true;
            }
        }
        if (found == false) {
            cout << "Vehicle not found or already returned!\n";
            return;
        }
        ofstream out("vehicles.txt");
        for (int i = 0; i < count; i++) {
            out << arr[i].id << " ";
            out << arr[i].type << " ";
            out << arr[i].model << " ";
            out << arr[i].available << endl;
        }
        out.close();
        cout << "Vehicle Returned Successfully!\n";
    }

    
    void showRentals() {
        ifstream file("rentals.txt");
        string line;
        cout << "\n.......Rental Records.......\n";
        while (true) {
            getline(file, line);
            if (file.fail()) {
                break;
            }
            cout << line << endl;
        }
        file.close();
    }
};


int main() {
    RentalSystem system;
    bool loginStatus = system.login();
    if (loginStatus == false) {
        return 0;
    }
    int choice;
    do {
        cout << "\n===... Car Rental System ...===\n";
        cout << "1. Add Vehicle\n";
        cout << "2. Delete Vehicle\n";
        cout << "3. View Vehicles\n";
        cout << "4. Rent Vehicle\n";
        cout << "5. Return Vehicle\n";
        cout << "6. View Rentals\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1) {
            system.addVehicle();
        }
        else if (choice == 2) {
            system.deleteVehicle();
        }
        else if (choice == 3) {
            system.showVehicles();
        }
        else if (choice == 4) {
            system.rentVehicle();
        }
        else if (choice == 5) {
            system.returnVehicle();
        }
        else if (choice == 6) {
            system.showRentals();
        }
        else if (choice == 7) {
            cout << "Exiting...\n";
        }
        else {
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
