#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

// ==========================================
// 1. INITIAL SETUP (Default Admin Account)
// ==========================================
void setupDefaultFiles() {
    ifstream checkUsers("users.txt");
    if (!checkUsers.is_open()) {
        ofstream createUsers("users.txt");
        createUsers << "admin|1234|Admin\n";
        createUsers.close();
    } else {
        checkUsers.close();
    }
}

// Helper function: String ko '|' se todne ke liye
vector<string> splitLine(const string& line, char delimiter = '|') {
    vector<string> parts;
    stringstream ss(line);
    string item;
    while (getline(ss, item, delimiter)) {
        parts.push_back(item);
    }
    return parts;
}

// ==========================================
// 2. MANAGE LABS (Add, View, Delete)
// ==========================================
void addLab() {
    string id, name, location;
    cout << "\n--- Add New Lab ---\n";
    cout << "Enter Lab ID (e.g., L01): ";
    cin >> id;
    cin.ignore();
    cout << "Enter Lab Name (e.g., Physics Lab): ";
    getline(cin, name);
    cout << "Enter Location/Room (e.g., Block A - 102): ";
    getline(cin, location);

    ofstream file("labs.txt", ios::app);
    file << id << "|" << name << "|" << location << "\n";
    file.close();
    cout << "Lab added successfully!\n";
}

void viewLabs() {
    ifstream file("labs.txt");
    if (!file.is_open()) {
        cout << "No lab has been added yet."<<endl;
        return;
    }
    cout << "\n------------------------------------------------------------\n";
    cout << left << setw(12) << "Lab ID" << setw(25) << "Lab Name" << setw(20) << "Location" << "\n";
    cout << "------------------------------------------------------------\n";

    string line;
    bool found = false;
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> p = splitLine(line);
        if (p.size() >= 3) {
            cout << left << setw(12) << p[0] << setw(25) << p[1] << setw(20) << p[2] << "\n";
            found = true;
        }
    }
    if (!found) cout << "No any record found."<<endl;
    cout << "------------------------------------------------------------\n";
    file.close();
}

void deleteLab() {
    string targetID;
    cout << "\nEnter Lab ID to delete: ";
    cin >> targetID;

    ifstream inFile("labs.txt");
    if (!inFile.is_open()) {
        cout << "labs.txt file is not available.\n";
        return;
    }

    vector<string> remainingLines;
    string line;
    bool deleted = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        vector<string> p = splitLine(line);
        if (!p.empty() && p[0] == targetID) {
            deleted = true;
        } else {
            remainingLines.push_back(line);
        }
    }
    inFile.close();

    if (deleted) {
        ofstream outFile("labs.txt");
        for (const string& l : remainingLines) outFile << l << "\n";
        outFile.close();
        cout << "Lab (" << targetID << ") has been deleted!\n";
    } else {
        cout << "Lab ID not found!\n";
    }
}

void manageLabs() {
    int choice;
    do {
        cout << "\n--- MANAGE LABS ---\n";
        cout << "1. Add Lab\n";
        cout << "2. View All Labs\n";
        cout << "3. Delete Lab\n";
        cout << "4. Back to Admin Dashboard\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addLab(); break;
            case 2: viewLabs(); break;
            case 3: deleteLab(); break;
            case 4: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);
}

// ==========================================
// 3. MANAGE EQUIPMENT (Add, View, Update Qty, Delete)
// ==========================================
void addEquipment() {
    string eqID, eqName, labID;
    int qty;
    cout << "\n--- Add New Equipment ---\n";
    cout << "Enter Equipment ID (e.g., E01): ";
    cin >> eqID;
    cin.ignore();
    cout << "Enter Equipment Name (e.g., Oscilloscope): ";
    getline(cin, eqName);
    cout << "Enter Assigned Lab ID (e.g., L01): ";
    cin >> labID;
    cout << "Enter Total Quantity: ";
    cin >> qty;

    // Shuru mein totalQty aur availableQty barabar hongi
    ofstream file("equipment.txt", ios::app);
    file << eqID << "|" << eqName << "|" << labID << "|" << qty << "|" << qty << "\n";
    file.close();
    cout << "Equipment successfully added!\n";
}

void viewEquipment() {
    ifstream file("equipment.txt");
    if (!file.is_open()) {
        cout << "\nNo equipment has been added yet.\n";
        return;
    }
    cout << "\n--------------------------------------------------------------------------\n";
    cout << left << setw(10) << "ID" << setw(25) << "Equipment Name" << setw(12) << "Lab ID"
         << setw(12) << "Total" << setw(12) << "Available" << "\n";
    cout << "--------------------------------------------------------------------------\n";

    string line;
    bool found = false;
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> p = splitLine(line);
        if (p.size() >= 5) {
            cout << left << setw(10) << p[0] << setw(25) << p[1] << setw(12) << p[2]
                 << setw(12) << p[3] << setw(12) << p[4] << "\n";
            found = true;
        }
    }
    if (!found) cout << "No record is found.\n";
    cout << "--------------------------------------------------------------------------\n";
    file.close();
}

void deleteEquipment() {
    string targetID;
    cout << "\nEnter Equipment ID to delete: ";
    cin >> targetID;

    ifstream inFile("equipment.txt");
    if (!inFile.is_open()) {
        cout << "equipment.txt file is not available.\n";
        return;
    }

    vector<string> remainingLines;
    string line;
    bool deleted = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        vector<string> p = splitLine(line);
        if (!p.empty() && p[0] == targetID) {
            deleted = true;
        } else {
            remainingLines.push_back(line);
        }
    }
    inFile.close();

    if (deleted) {
        ofstream outFile("equipment.txt");
        for (const string& l : remainingLines) outFile << l << "\n";
        outFile.close();
        cout << "Equipment (" << targetID << ") has been deleted!\n";
    } else {
        cout << "Equipment ID not found!\n";
    }
}

void manageEquipment() {
    int choice;
    do {
        cout << "\n--- MANAGE EQUIPMENT ---\n";
        cout << "1. Add Equipment\n";
        cout << "2. View All Equipment\n";
        cout << "3. Delete Equipment\n";
        cout << "4. Back to Admin Dashboard\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addEquipment(); break;
            case 2: viewEquipment(); break;
            case 3: deleteEquipment(); break;
            case 4: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);
}

// ==========================================
// 4. MANAGE USERS (Add, View, Delete)
// ==========================================
void addUser() {
    string username, password, role;
    int roleOpt;
    cout << "\n--- Create New User ---\n";
    
    cin.ignore(1000, '\n'); // Purana Enter buffer saaf karne ke liye
    
    cout << "Enter Username: ";
    getline(cin, username);
    
    cout << "Enter Password: ";
    getline(cin, password);
    
    cout << "Select Role (1. Admin, 2. LabAssistant, 3. Student): ";
    cin >> roleOpt;

    if (roleOpt == 1) role = "Admin";
    else if (roleOpt == 2) role = "LabAssistant";
    else if (roleOpt == 3) role = "Student";
    else {
        cout << "Invalid role selected!\n";
        return;
    }

    ofstream file("users.txt", ios::app);
    file << username << "|" << password << "|" << role << "\n";
    file.close();
    cout << "User '" << username << "' (" << role << ") successfully created!\n";
}
void viewUsers() {
    ifstream file("users.txt");
    if (!file.is_open()) {
        cout << "users.txt not found.\n";
        return;
    }
    cout << "\n---------------------------------------------\n";
    cout << left << setw(20) << "Username" << setw(18) << "Role" << "\n";
    cout << "---------------------------------------------\n";

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> p = splitLine(line);
        if (p.size() >= 3) {
            cout << left << setw(20) << p[0] << setw(18) << p[2] << "\n";
        }
    }
    cout << "---------------------------------------------\n";
    file.close();
}

void deleteUser() {
    string targetUser;
    cout << "\nEnter Username to delete: ";
    cin >> targetUser;

    if (targetUser == "admin") {
        cout << "Default 'admin' account cannot be deleted!\n";
        return;
    }

    ifstream inFile("users.txt");
    vector<string> remainingLines;
    string line;
    bool deleted = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        vector<string> p = splitLine(line);
        if (!p.empty() && p[0] == targetUser) {
            deleted = true;
        } else {
            remainingLines.push_back(line);
        }
    }
    inFile.close();

    if (deleted) {
        ofstream outFile("users.txt");
        for (const string& l : remainingLines) outFile << l << "\n";
        outFile.close();
        cout << "User '" << targetUser << "' has been deleted!\n";
    } else {
        cout << "Username not found!\n";
    }
}

void manageUsers() {
    int choice;
    do {
        cout << "\n--- MANAGE USERS ---\n";
        cout << "1. Add User (Admin / Lab Assistant / Student)\n";
        cout << "2. View All Users\n";
        cout << "3. Delete User\n";
        cout << "4. Back to Admin Dashboard\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addUser(); break;
            case 2: viewUsers(); break;
            case 3: deleteUser(); break;
            case 4: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);
}

// ==========================================
// 5. VIEW REPORTS (Summary of System Files)
// ==========================================
void viewReports() {
    int labCount = 0, userCount = 0, totalItems = 0, availableItems = 0, damageCount = 0;
    string line;

    // Count Labs
    ifstream fLabs("labs.txt");
    while (getline(fLabs, line)) if (!line.empty()) labCount++;
    fLabs.close();

    // Count Users
    ifstream fUsers("users.txt");
    while (getline(fUsers, line)) if (!line.empty()) userCount++;
    fUsers.close();

    // Calculate Equipment Totals
    ifstream fEquip("equipment.txt");
    while (getline(fEquip, line)) {
        if (line.empty()) continue;
        vector<string> p = splitLine(line);
        if (p.size() >= 5) {
            totalItems += stoi(p[3]);
            availableItems += stoi(p[4]);
        }
    }
    fEquip.close();

    // Count Damages (Member 2 ki file se)
    ifstream fDamages("damages.txt");
    while (getline(fDamages, line)) if (!line.empty()) damageCount++;
    fDamages.close();

    cout << "\n========================================\n";
    cout << "         SYSTEM SUMMARY REPORT          \n";
    cout << "========================================\n";
    cout << "Total Registered Labs       : " << labCount << "\n";
    cout << "Total System Users          : " << userCount << "\n";
    cout << "Total Equipment Quantity    : " << totalItems << "\n";
    cout << "Available Equipment Quantity: " << availableItems << "\n";
    cout << "Currently Borrowed Items    : " << (totalItems - availableItems) << "\n";
    cout << "Reported Damage Cases       : " << damageCount << "\n";
    cout << "========================================\n";
}

// ==========================================
// 6. ADMIN DASHBOARD (Member 1 Main Entry)
// ==========================================
void adminMenu() {
    int choice;
    do {
        cout << "\n==============================\n";
        cout << "        ADMIN DASHBOARD       \n";
        cout << "==============================\n";
        cout << "1. Manage Labs\n";
        cout << "2. Manage Equipment\n";
        cout << "3. Manage Users\n";
        cout << "4. View Reports\n";
        cout << "5. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: manageLabs(); break;
            case 2: manageEquipment(); break;
            case 3: manageUsers(); break;
            case 4: viewReports(); break;
            case 5: cout << "Logging out...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);
}

// ==========================================
// 7. LOGIN & MAIN MENU
// ==========================================
bool verifyAdminLogin(string inputUser, string inputPass) {
    ifstream file("users.txt");
    if (!file.is_open()) return false;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> p = splitLine(line);
        if (p.size() >= 3 && p[0] == inputUser && p[1] == inputPass && p[2] == "Admin") {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

int main() {
    setupDefaultFiles();
    int roleChoice;
    string username, password;

    while (true) {
        cout << "\n=== LAB EQUIPMENT MANAGEMENT SYSTEM ===\n";
        cout << "1. Admin\n";
        cout << "2. Lab Assistant\n";
        cout << "3. Student\n";
        cout << "4. Exit\n";
        cout << "Select Role: ";
        cin >> roleChoice;

        if (roleChoice == 1) {
            cout << "\n--- Admin Login ---\n";
            cout << "Username: ";
            cin >> username;
            cout << "Password: ";
            cin >> password;

            if (verifyAdminLogin(username, password)) {
                cout << "\nLogin Successful! Welcome, " << username << ".\n";
                adminMenu();
            } else {
                cout << "\nInvalid Username or Password!\n";
            }
        } else if (roleChoice == 4) {
            cout << "Program is getting closed.Bye!\n";
            break;
        } else {
            cout << "Yeh option Member 2 / Member 3 ke module se jurega.\n";
        }
    }
    return 0;
}
