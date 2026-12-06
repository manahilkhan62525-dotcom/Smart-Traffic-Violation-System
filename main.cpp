#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
using namespace std;

class Driver {
public:
    string driverName;
    int licenseNo;

    void inputDriver() {
        cout << "Enter driver name: ";
        getline(cin, driverName);
        cout << "Enter license number: ";
        cin >> licenseNo;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
};

class Vehicle {
public:
    string vehicleNo;
    string vehicleType;

    void inputVehicle() {
        cout << "Enter vehicle number: ";
        getline(cin, vehicleNo);
        cout << "Enter vehicle type (Car/Bike): ";
        getline(cin, vehicleType);
    }
};

class Violation {
public:
    string violationType;
    int fine;

    bool selectViolation(const string& type, int choice) {
        if (choice == 1) {
            violationType = "Signal Break";
            fine = 1000;
            return true;
        }
        if (choice == 2 && type == "car") {
            violationType = "Over Speed";
            fine = 3000;
            return true;
        }
        if (choice == 3 && type == "bike") {
            violationType = "No Helmet";
            fine = 1500;
            return true;
        }
        if (choice == 4 && type == "car") {
            violationType = "Illegal Parking";
            fine = 2000;
            return true;
        }
        if (choice == 5 && type == "car") {
            violationType = "No Seat Belt";
            fine = 2500;
            return true;
        }
        return false;
    }
};

class Challan : public Driver, public Vehicle, public Violation {
public:
    int challanID;
    string status;

    Challan() {
        challanID = 0;
        fine = 0;
        status = "UNPAID";
    }

    void showReceipt() const {
        cout << "\n========== TRAFFIC CHALLAN ==========" << endl;
        cout << "Challan ID   : " << challanID << endl;
        cout << "Driver Name  : " << driverName << endl;
        cout << "License No   : " << licenseNo << endl;
        cout << "Vehicle No   : " << vehicleNo << endl;
        cout << "Vehicle Type : " << vehicleType << endl;
        cout << "Violation    : " << violationType << endl;
        cout << "Fine         : Rs. " << fine << endl;
        cout << "Status       : " << status << endl;
        cout << "=====================================\n";
    }
};

vector<Challan> history;

string lowerCase(string value) {
    for (int i = 0; i < (int)value.length(); i++) {
        if (value[i] >= 'A' && value[i] <= 'Z')
            value[i] = char(value[i] + 32);
    }
    return value;
}

bool idExists(int id) {
    for (int i = 0; i < (int)history.size(); i++) {
        if (history[i].challanID == id)
            return true;
    }
    return false;
}

void saveAllToFile() {
    ofstream file("challan.txt");
    for (int i = 0; i < (int)history.size(); i++) {
        Challan c = history[i];
        file << c.challanID << "|" << c.driverName << "|" << c.licenseNo << "|"
            << c.vehicleNo << "|" << c.vehicleType << "|" << c.violationType
            << "|" << c.fine << "|" << c.status << endl;
    }
    file.close();
}

void loadFromFile() {
    ifstream file("challan.txt");
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string part;
        vector<string> data;
        while (getline(ss, part, '|'))
            data.push_back(part);

        if (data.size() == 8) {
            Challan c;
            try {
                c.challanID = stoi(data[0]);
                c.driverName = data[1];
                c.licenseNo = stoi(data[2]);
                c.vehicleNo = data[3];
                c.vehicleType = data[4];
                c.violationType = data[5];
                c.fine = stoi(data[6]);
                c.status = data[7];
                history.push_back(c);
            }
            catch (...) {
                // Ignore an incomplete or invalid record.
            }
        }
    }
    file.close();
}

void generateChallan() {
    Challan c;
    cout << "\nEnter a new challan ID: ";
    cin >> c.challanID;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (idExists(c.challanID)) {
        cout << "This challan ID already exists. Try another ID.\n";
        return;
    }

    c.inputDriver();
    c.inputVehicle();
    string type = lowerCase(c.vehicleType);

    if (type != "car" && type != "bike") {
        cout << "Invalid vehicle type. Please enter Car or Bike.\n";
        return;
    }

    cout << "\nSelect violation:\n";
    cout << "1. Signal Break (Car/Bike) - Rs. 1000\n";
    cout << "2. Over Speed (Car)       - Rs. 3000\n";
    cout << "3. No Helmet (Bike)       - Rs. 1500\n";
    cout << "4. Illegal Parking (Car)  - Rs. 2000\n";
    cout << "5. No Seat Belt (Car)     - Rs. 2500\n";
    cout << "Choice: ";
    int choice;
    cin >> choice;

    if (!c.selectViolation(type, choice)) {
        cout << "Invalid choice or this violation does not apply to this vehicle.\n";
        return;
    }

    cout << "\n1. Pay now\n2. Pay later\nChoice: ";
    int paymentChoice;
    cin >> paymentChoice;
    if (paymentChoice == 1)
        c.status = "PAID";

    history.push_back(c);
    saveAllToFile();
    cout << "\nChallan generated successfully!\n";
    c.showReceipt();
}

void viewAllChallans() {
    if (history.empty()) {
        cout << "\nNo challan records found.\n";
        return;
    }
    for (int i = 0; i < (int)history.size(); i++)
        history[i].showReceipt();
}

void searchChallan() {
    int id;
    cout << "Enter challan ID to search: ";
    cin >> id;
    for (int i = 0; i < (int)history.size(); i++) {
        if (history[i].challanID == id) {
            history[i].showReceipt();
            return;
        }
    }
    cout << "Challan not found.\n";
}

void payChallan() {
    int id;
    cout << "Enter challan ID to pay: ";
    cin >> id;
    for (int i = 0; i < (int)history.size(); i++) {
        if (history[i].challanID == id) {
            if (history[i].status == "PAID") {
                cout << "This challan is already paid.\n";
            }
            else {
                history[i].status = "PAID";
                saveAllToFile();
                cout << "Payment successful!\n";
                history[i].showReceipt();
            }
            return;
        }
    }
    cout << "Challan not found.\n";
}

void driverHistory() {
    int license;
    bool found = false;
    cout << "Enter driver's license number: ";
    cin >> license;
    for (int i = 0; i < (int)history.size(); i++) {
        if (history[i].licenseNo == license) {
            history[i].showReceipt();
            found = true;
        }
    }
    if (!found)
        cout << "No history found for this license number.\n";
}

int main() {
    loadFromFile();
    int choice;

    do {
        cout << "\n======================================\n";
        cout << "       SMART TRAFFIC VIOLATION SYSTEM\n";
        cout << "======================================\n";
        cout << "1. Generate New Challan\n";
        cout << "2. View All Challans\n";
        cout << "3. Search Challan by ID\n";
        cout << "4. Pay Challan\n";
        cout << "5. View Driver History\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: generateChallan(); break;
        case 2: viewAllChallans(); break;
        case 3: searchChallan(); break;
        case 4: payChallan(); break;
        case 5: driverHistory(); break;
        case 0: cout << "\nSystem closed. Thank you!\n"; break;
        default: cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}