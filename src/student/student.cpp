#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

// Helper function: splits one line from a file into pieces using '|'
vector<string> splitStudentLine(const string& line, char delimiter = '|') {
    vector<string> parts;
    stringstream ss(line);
    string item;
    while (getline(ss, item, delimiter)) {
        parts.push_back(item);
    }
    return parts;
}

// ==========================================
// 1. SEARCH EQUIPMENT (reads from equipment.txt)
// expected line format: ID|Name|LabID|Total|Available
// ==========================================
void searchEquipmentStudent() {
    ifstream file("equipment.txt");
    if (!file.is_open()) {
        cout << "\nequipment.txt was not found. Please add equipment from Admin first.\n";
        return;
    }

    string query;
    cout << "\n--- Search Equipment ---\n";
    cout << "Enter Equipment ID or Name: ";
    cin.ignore(1000, '\n');
    getline(cin, query);

    cout << "\n--------------------------------------------------------------------------\n";
    cout << left << setw(10) << "ID" << setw(25) << "Equipment Name" << setw(12) << "Lab ID"
         << setw(12) << "Available" << setw(12) << "Status" << "\n";
    cout << "--------------------------------------------------------------------------\n";

    string line;
    bool found = false;

    // Check each line to see if the ID or name matches what the student typed
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> p = splitStudentLine(line);
        if (p.size() >= 5) {
            string id = p[0];
            string name = p[1];
            string labId = p[2];
            int available = stoi(p[4]);
            string status = (available > 0) ? "Available" : "Out of Stock";

            bool matchId = (id.find(query) != string::npos);
            bool matchName = (name.find(query) != string::npos);

            if (matchId || matchName) {
                cout << left << setw(10) << id << setw(25) << name << setw(12) << labId
                     << setw(12) << available << setw(12) << status << "\n";
                found = true;
            }
        }
    }

    if (!found) {
        cout << "No matching equipment found.\n";
    }
    cout << "--------------------------------------------------------------------------\n";
    file.close();
}

// ==========================================
// 2. REQUEST EQUIPMENT
// lowers available stock in equipment.txt and logs the request in requests.txt & history.txt
// requests.txt format: ReqID | StudentUsername | EquipID | Qty | Status
// history.txt format : ReqID |  StudentUsername |  EquipID  | Qty |  Record
// ==========================================
void requestEquipmentStudent(const string& studentUsername) {
    ifstream inEquip("equipment.txt");
    if (!inEquip.is_open()) {
        cout << "\nequipment.txt was not found.\n";
        return;
    }

    // Load all lines first so we can update stock and write the file back cleanly
    vector<string> equipLines;
    string line;
    while (getline(inEquip, line)) {
        if (!line.empty()) {
            equipLines.push_back(line);
        }
    }
    inEquip.close();

    if (equipLines.empty()) {
        cout << "\nNo equipment is available right now.\n";
        return;
    }

    string targetId;
    int qtyNeeded;

    cout << "\n--- Request Equipment ---\n";
    cout << "Enter Equipment ID: ";
    cin >> targetId;

    cout << "Enter Quantity Needed: ";
    cin >> qtyNeeded;

    // Stop early if the user enters non-numeric text or zero/negative quantity
    if (cin.fail() || qtyNeeded <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a valid positive quantity.\n";
        return;
    }

    bool itemFound = false;
    bool updated = false;
    string eqName = "";

    for (size_t i = 0; i < equipLines.size(); i++) {
        vector<string> p = splitStudentLine(equipLines[i]);
        if (p.size() >= 5 && p[0] == targetId) {
            itemFound = true;
            eqName = p[1];
            int totalQty = stoi(p[3]);
            int availableQty = stoi(p[4]);

            if (availableQty < qtyNeeded) {
                cout << "Only " << availableQty << " items available. Request could not be placed.\n";
                return;
            }

            // Subtract requested quantity from available stock
            int newAvailable = availableQty - qtyNeeded;
            equipLines[i] = p[0] + "|" + p[1] + "|" + p[2] + "|" + to_string(totalQty) + "|" + to_string(newAvailable);
            updated = true;
            break;
        }
    }

    if (!itemFound) {
        cout << "Equipment ID not found.\n";
        return;
    }

    if (updated) {
        // Save updated equipment list back to equipment.txt
        ofstream outEquip("equipment.txt");
        for (const string& l : equipLines) {
            outEquip << l << "\n";
        }
        outEquip.close();

        // Count existing requests to assign the next request ID
        int nextReqId = 1;
        ifstream countReq("requests.txt");
        string rLine;
        while (getline(countReq, rLine)) {
            if (!rLine.empty()) nextReqId++;
        }
        countReq.close();

        // Append the new request without wiping earlier entries
        ofstream outReq("requests.txt", ios::app);
        outReq << nextReqId << "|" << studentUsername << "|" << targetId << "|" << qtyNeeded << "|PENDING\n";
        outReq.close();

        // Record the same action in history.txt
        ofstream outHist("history.txt", ios::app);
        outHist << nextReqId << "|" << studentUsername << "|" << targetId << "|" << qtyNeeded << "|REQUESTED (PENDING)\n";
        outHist.close();

        cout << "Request #" << nextReqId << " submitted for " << eqName << " (Qty: " << qtyNeeded << ").\n";
    }
}

// ==========================================
// 3. VIEW REQUEST STATUS (from requests.txt)
// ==========================================
void viewRequestStatusStudent(const string& studentUsername) {
    ifstream file("requests.txt");
    if (!file.is_open()) {
        cout << "\nNo requests have been made yet.\n";
        return;
    }

    cout << "\n------------------------------------------------------------\n";
    cout << "Request Status for: " << studentUsername << "\n";
    cout << "------------------------------------------------------------\n";
    cout << left << setw(10) << "Req ID" << setw(15) << "Equip ID" << setw(10) << "Qty" << setw(18) << "Status" << "\n";
    cout << "------------------------------------------------------------\n";

    string line;
    bool found = false;
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> p = splitStudentLine(line);
        // Show only records belonging to the logged-in student
        if (p.size() >= 5 && p[1] == studentUsername) {
            cout << left << setw(10) << p[0] << setw(15) << p[2] << setw(10) << p[3] << setw(18) << p[4] << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No requests found for your account.\n";
    }
    cout << "------------------------------------------------------------\n";
    file.close();
}

// ==========================================
// 4. VIEW HISTORY (from history.txt)
// ==========================================
void viewHistoryStudent(const string& studentUsername) {
    ifstream file("history.txt");
    
    if (!file.is_open()) {
        cout << "\nNo history records found yet.\n";
        return;
    }

    cout << "\n----------------------------------------------------------------------\n";
    cout << "History for: " << studentUsername << "\n";
    cout << "----------------------------------------------------------------------\n";
    cout << left << setw(10) << "Req ID" << setw(15) << "Equip ID" << setw(10) << "Qty" << setw(25) << "Record" << "\n";
    cout << "----------------------------------------------------------------------\n";

    string line;
    bool found = false;
    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> p = splitStudentLine(line);

        if (p.size() >= 5 && p[1] == studentUsername) {
            cout << left << setw(10) << p[0] << setw(15) << p[2] << setw(10) << p[3] << setw(25) << p[4] << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No history records found for your account.\n";
    }
    cout << "----------------------------------------------------------------------\n";
    file.close();
}

// ==========================================
// 5. STUDENT MENU (Member 3 Entry Point)
// ==========================================
void studentMenu(const string& studentUsername) {
    int choice;
    do {
        cout << "\n==============================\n";
        cout << "       STUDENT DASHBOARD      \n";
        cout << "==============================\n";
        cout << "Logged in as: " << studentUsername << "\n";
        cout << "1. Search Equipment\n";
        cout << "2. Request Equipment\n";
        cout << "3. View Request Status\n";
        cout << "4. View History\n";
        cout << "5. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: searchEquipmentStudent(); break;
            case 2: requestEquipmentStudent(studentUsername); break;
            case 3: viewRequestStatusStudent(studentUsername); break;
            case 4: viewHistoryStudent(studentUsername); break;
            case 5: cout << "Logging out of Student Dashboard...\n"; break;
            default: cout << "Invalid choice. Please enter a number from 1 to 5.\n";
        }
    } while (choice != 5);
}

    int main ()
    {
        string studentUsername="student";
        studentMenu(studentUsername);
        return 0;
    }
