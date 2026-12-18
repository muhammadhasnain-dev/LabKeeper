#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

const int MAX_ROWS = 100;
const int MAX_COLS = 6;

// One account in the system. The role decides which dashboard the user sees.
struct User {
    string id, name, email, password, role;
};

// All arrays and their record counts are kept together in one structure.
// This makes it easier to pass project data to the functions.
struct ProjectData {
    User users[MAX_ROWS];             // Accounts for admin, lab assistant and student
    int userCount;                    // Number of registered accounts

    string labs[MAX_ROWS][MAX_COLS];  // Only one record: Physics Lab (PH01)
    int labCount;                     // Always 1 in this project

    string equipment[MAX_ROWS][MAX_COLS]; // ID, name, PH Lab ID, total quantity, available quantity
    int equipmentCount;

    string requests[MAX_ROWS][MAX_COLS]; // Request ID, student ID, equipment ID, quantity, status
    int requestCount;

    string history[MAX_ROWS][MAX_COLS]; // Request ID, student ID, equipment ID, quantity, action, status
    int historyCount;

    string damages[MAX_ROWS][MAX_COLS]; // Damage ID, assistant ID, equipment ID, description, status
    int damageCount;
};

int getChoice();
bool loadFile(string fileName, string table[][MAX_COLS], int &rowCount, int columns);
void saveFile(string fileName, string table[][MAX_COLS], int rowCount, int columns);
void loadUsers(ProjectData &data);
void saveUsers(ProjectData &data);
void loadAllData(ProjectData &data);
void saveAllData(ProjectData &data);
void addHistory(ProjectData &data, string requestID, string studentID, string equipID, string qty, string action, string status);
int findEquipment(ProjectData &data, string equipID);
int findRequest(ProjectData &data, string requestID);
int findUser(ProjectData &data, string userID);
string makeID(string prefix, int number);
bool hasBar(string text);                              // FIX: detect the | separator inside a field
bool userIDUsedInRecords(ProjectData &data, string userID); // FIX: stop deleted user IDs from being reused

void registerUser(ProjectData &data, bool byAdmin = false); // FIX: byAdmin allows creating privileged roles
bool loginUser(ProjectData &data, User &loggedInUser);
void adminMenu(ProjectData &data, User &loggedInUser);
void assistantMenu(ProjectData &data, User &loggedInUser);
void studentMenu(ProjectData &data, User &loggedInUser);

void manageLabs(ProjectData &data);
void manageEquipment(ProjectData &data);
void manageUsers(ProjectData &data, User &loggedInUser);
void viewReports(ProjectData &data);
void viewEquipment(ProjectData &data);
void reviewRequests(ProjectData &data, User &assistant);
void returnEquipment(ProjectData &data, User &assistant);
void reportDamage(ProjectData &data, User &assistant);
void viewDamageReports(ProjectData &data);
void requestEquipment(ProjectData &data, User &student);
void viewMyRequests(ProjectData &data, User &student);
void viewMyHistory(ProjectData &data, User &student);

// Program starts here. First load saved records, then show the main menu.
int main() {
    ProjectData data = {};
    loadAllData(data);

    int choice;
    do {
        cout << endl << "========== LABKEEPER ==========" << endl;
        cout << "1. Login" << endl;
        cout << "2. Register" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: ";
        choice = getChoice();

        if (choice == 1) {
            User loggedInUser;
            if (loginUser(data, loggedInUser)) {
                if (loggedInUser.role == "Admin")
                    adminMenu(data, loggedInUser);
                else if (loggedInUser.role == "LabAssistant")
                    assistantMenu(data, loggedInUser);
                else if (loggedInUser.role == "Student")
                    studentMenu(data, loggedInUser);
            }
        } else if (choice == 2) {
            registerUser(data);
        } else if (choice == 3) {
            saveAllData(data);
            cout << "Thank you for using LabKeeper." << endl;
        } else {
            cout << "Invalid choice. Try again." << endl;
        }
    } while (choice != 3);

    return 0;
}

// Read a menu number and handle invalid input.
int getChoice() {
    int choice;
    while (!(cin >> choice)) {
        cout << "Please enter a number: ";
        cin.clear();
        cin.ignore(1000, 10);
    }
    cin.ignore(1000, 10);
    return choice;
}

// FIX: the | symbol separates fields in the data files, so it cannot appear inside a field.
bool hasBar(string text) {
    return text.find('|') != string::npos;
}

// FIX: true if this user ID still appears in requests, history or damage reports.
bool userIDUsedInRecords(ProjectData &data, string userID) {
    for (int i = 0; i < data.requestCount; i++)
        if (data.requests[i][1] == userID) return true;
    for (int i = 0; i < data.historyCount; i++)
        if (data.history[i][1] == userID) return true;
    for (int i = 0; i < data.damageCount; i++)
        if (data.damages[i][1] == userID) return true;
    return false;
}

// Read records from a text file. The | symbol separates the fields.
bool loadFile(string fileName, string table[][MAX_COLS], int &rowCount, int columns) {
    ifstream file(fileName.c_str());
    rowCount = 0;
    if (!file) return false;

    string line;
    while (getline(file, line) && rowCount < MAX_ROWS) {
        stringstream ss(line);
        string field;
        int col = 0;
        while (col < columns && getline(ss, field, '|')) {
            table[rowCount][col] = field;
            col++;
        }
        if (col == columns) rowCount++;
    }
    file.close();
    return true;
}

// Save the current table into a text file so the data remains after exit.
void saveFile(string fileName, string table[][MAX_COLS], int rowCount, int columns) {
    ofstream file(fileName.c_str());
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < columns; j++) {
            file << table[i][j];
            if (j < columns - 1) file << "|";
        }
        file << endl;
    }
    file.close();
}

// Load user details from the file and copy them into the User array.
void loadUsers(ProjectData &data) {
    string temp[MAX_ROWS][MAX_COLS];
    int count = 0;
    loadFile("data/users.txt", temp, count, 5);
    data.userCount = count;
    for (int i = 0; i < count; i++) {
        data.users[i].id = temp[i][0];
        data.users[i].name = temp[i][1];
        data.users[i].email = temp[i][2];
        data.users[i].password = temp[i][3];
        data.users[i].role = temp[i][4];
    }

    // First-time login details for the project demonstration.
    if (data.userCount == 0) {
        data.users[0].id = "U1";
        data.users[0].name = "System Admin";
        data.users[0].email = "admin@labkeeper.com";
        data.users[0].password = "1234";
        data.users[0].role = "Admin";
        data.userCount = 1;
        saveUsers(data);
    }
}

// Copy user details into a table and save them in users.txt.
void saveUsers(ProjectData &data) {
    string temp[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < data.userCount; i++) {
        temp[i][0] = data.users[i].id;
        temp[i][1] = data.users[i].name;
        temp[i][2] = data.users[i].email;
        temp[i][3] = data.users[i].password;
        temp[i][4] = data.users[i].role;
    }
    saveFile("data/users.txt", temp, data.userCount, 5);
}

// Load users, PH Lab details, equipment, requests, history and damage reports.
void loadAllData(ProjectData &data) {
    loadUsers(data);
    loadFile("data/labs.txt", data.labs, data.labCount, 3);

    // LabKeeper always uses this one Physics Lab, even if an old file has extra labs.
    data.labs[0][0] = "PH01";
    data.labs[0][1] = "Physics Lab";
    data.labs[0][2] = "GIKI";
    data.labCount = 1;
    saveFile("data/labs.txt", data.labs, data.labCount, 3);

    loadFile("data/equipment.txt", data.equipment, data.equipmentCount, 5);
    loadFile("data/requests.txt", data.requests, data.requestCount, 5);
    loadFile("data/history.txt", data.history, data.historyCount, 6);
    loadFile("data/damages.txt", data.damages, data.damageCount, 5);
}

// Save all project records before leaving a dashboard or closing the program.
void saveAllData(ProjectData &data) {
    saveUsers(data);
    saveFile("data/labs.txt", data.labs, data.labCount, 3);
    // Save both files because the available quantity and request list have changed.
    saveFile("data/equipment.txt", data.equipment, data.equipmentCount, 5);
    saveFile("data/requests.txt", data.requests, data.requestCount, 5);
    saveFile("data/history.txt", data.history, data.historyCount, 6);
    saveFile("data/damages.txt", data.damages, data.damageCount, 5);
}

// Generate IDs such as U1 for users, R1 for requests and D1 for damage reports.
string makeID(string prefix, int number) {
    return prefix + to_string(number);
}

// Search for an equipment ID. Return its array position, or -1 if not found.
int findEquipment(ProjectData &data, string equipID) {
    for (int i = 0; i < data.equipmentCount; i++)
        if (data.equipment[i][0] == equipID) return i;
    return -1;
}

// Search for a request ID and return the position of that request.
int findRequest(ProjectData &data, string requestID) {
    for (int i = 0; i < data.requestCount; i++)
        if (data.requests[i][0] == requestID) return i;
    return -1;
}

// Search for a user ID and return the position of that user.
int findUser(ProjectData &data, string userID) {
    for (int i = 0; i < data.userCount; i++)
        if (data.users[i].id == userID) return i;
    return -1;
}

// Add an activity such as request, issue, rejection or return to history.txt.
void addHistory(ProjectData &data, string requestID, string studentID, string equipID, string qty, string action, string status) {
    // FIX: tell the user instead of silently dropping the record.
    // (The functions that call this check for space first, so this is only a safety net.)
    if (data.historyCount >= MAX_ROWS) {
        cout << "Warning: history is full. This action was not logged." << endl;
        return;
    }

    // The next free row is where the new history record will be stored.
    int i = data.historyCount;
    data.history[i][0] = requestID;
    data.history[i][1] = studentID;
    data.history[i][2] = equipID;
    data.history[i][3] = qty;
    data.history[i][4] = action;
    data.history[i][5] = status;
    data.historyCount++;
    saveFile("data/history.txt", data.history, data.historyCount, 6);
}

// Take the new user details, check them and save the account.
// FIX: public registration creates Students only. An admin can create other roles.
void registerUser(ProjectData &data, bool byAdmin) {
    if (data.userCount >= MAX_ROWS) {
        cout << "User limit reached." << endl;
        return;
    }

    User user;
    cout << "Enter full name: ";
    getline(cin, user.name);
    cout << "Enter email: ";
    getline(cin, user.email);
    cout << "Enter password: ";
    getline(cin, user.password);

    // All three fields are required to create an account.
    if (user.name == "" || user.email == "" || user.password == "") {
        cout << "Fields cannot be empty." << endl;
        return;
    }
    // FIX: the | symbol would break the users.txt file format.
    if (hasBar(user.name) || hasBar(user.email) || hasBar(user.password)) {
        cout << "Fields cannot contain the | symbol." << endl;
        return;
    }
    // Do not allow two accounts to use the same email address.
    for (int i = 0; i < data.userCount; i++) {
        if (data.users[i].email == user.email) {
            cout << "This email is already registered." << endl;
            return;
        }
    }

    if (byAdmin) {
        cout << "Select role:" << endl << "1. Admin" << endl << "2. Lab Assistant" << endl << "3. Student" << endl << "Choice: ";
        int roleChoice = getChoice();
        if (roleChoice == 1) user.role = "Admin";
        else if (roleChoice == 2) user.role = "LabAssistant";
        else if (roleChoice == 3) user.role = "Student";
        else {
            cout << "Invalid role. Registration cancelled." << endl;
            return;
        }
    } else {
        user.role = "Student";
    }

    // Find the next unused user ID. FIX: also skip IDs that old records still refer to,
    // so a new account can never inherit the requests of a deleted user.
    int nextID = 1;
    user.id = makeID("U", nextID);
    while (findUser(data, user.id) != -1 || userIDUsedInRecords(data, user.id)) {
        nextID++;
        user.id = makeID("U", nextID);
    }
    data.users[data.userCount] = user;
    data.userCount++;
    saveUsers(data);
    cout << "Registration successful. The user ID is " << user.id << "." << endl;
}

// Check the entered email and password against the saved user accounts.
bool loginUser(ProjectData &data, User &loggedInUser) {
    string email, password;
    cout << "Email: ";
    getline(cin, email);
    cout << "Password: ";
    getline(cin, password);

    // Check each saved account until both details match.
    for (int i = 0; i < data.userCount; i++) {
        if (data.users[i].email == email && data.users[i].password == password) {
            loggedInUser = data.users[i];
            cout << "Welcome, " << loggedInUser.name << "!" << endl;
            return true;
        }
    }
    cout << "Incorrect email or password." << endl;
    return false;
}

// Display admin options for the Physics Lab equipment and project records.
void adminMenu(ProjectData &data, User &loggedInUser) {
    int choice;
    do {
        cout << endl << "--- ADMIN DASHBOARD ---" << endl;
        cout << "1. View PH Lab details" << endl;
        cout << "2. Manage equipment" << endl;
        cout << "3. Manage users" << endl;
        cout << "4. View borrowing history" << endl;
        cout << "5. Generate reports" << endl;
        cout << "6. Logout" << endl;
        cout << "Choice: ";
        choice = getChoice();
        if (choice == 1) manageLabs(data);
        else if (choice == 2) manageEquipment(data);
        else if (choice == 3) manageUsers(data, loggedInUser);
        else if (choice == 4) {
            cout << endl << "Request ID | Student ID | Equipment ID | Qty | Action | Status" << endl;
            for (int i = 0; i < data.historyCount; i++) {
                for (int j = 0; j < 6; j++) {
                    cout << data.history[i][j];
                    if (j == 5) cout << endl;
                    else cout << " | ";
                }
            }
        }
        else if (choice == 5) viewReports(data);
        else if (choice != 6) cout << "Invalid choice." << endl;
    } while (choice != 6);
    saveAllData(data);
}

// This project manages only one laboratory: the Physics (PH) Lab.
// Its details are fixed, so the admin can view them but cannot add other labs.
void manageLabs(ProjectData &data) {
    cout << endl << "--- PHYSICS LAB DETAILS ---" << endl;
    cout << "PH Lab ID: " << data.labs[0][0] << endl;
    cout << "Lab Name: " << data.labs[0][1] << endl;
    cout << "Location: " << data.labs[0][2] << endl;
    cout << "All equipment in LabKeeper belongs to this PH Lab." << endl;
}

// Add, display or delete equipment that belongs to the Physics Lab.
void manageEquipment(ProjectData &data) {
    int choice;
    do {
        cout << endl << "--- EQUIPMENT ---" << endl << "1. Add equipment" << endl << "2. View equipment" << endl << "3. Delete equipment" << endl << "4. Back" << endl << "Choice: ";
        choice = getChoice();
        if (choice == 1) {
            if (data.equipmentCount >= MAX_ROWS) { cout << "Equipment limit reached." << endl; continue; }
            string id, name, totalText;
            cout << "Equipment ID: "; getline(cin, id);
            cout << "Equipment name: "; getline(cin, name);
            cout << "Total quantity: "; getline(cin, totalText);
            // FIX: start total at 0, check the parse result first, and reject extra text like "5abc".
            stringstream ss(totalText); int total = 0; string extra;
            ss >> total;
            if (ss.fail() || (ss >> extra)) total = 0;
            if (id == "" || name == "" || total <= 0) { cout << "Invalid details." << endl; continue; }
            // FIX: the | symbol would break the equipment.txt file format.
            if (hasBar(id) || hasBar(name)) { cout << "Equipment ID and name cannot contain the | symbol." << endl; continue; }
            if (findEquipment(data, id) != -1) { cout << "Equipment ID already exists." << endl; continue; }
            // Store the new equipment in the next empty row.
            data.equipment[data.equipmentCount][0] = id;
            data.equipment[data.equipmentCount][1] = name;
            data.equipment[data.equipmentCount][2] = "PH01";
            data.equipment[data.equipmentCount][3] = to_string(total);
            data.equipment[data.equipmentCount][4] = to_string(total);
            data.equipmentCount++;
            saveFile("data/equipment.txt", data.equipment, data.equipmentCount, 5);
            cout << "Equipment added." << endl;
        } else if (choice == 2) viewEquipment(data);
        else if (choice == 3) {
            string id; cout << "Enter equipment ID to delete: "; getline(cin, id);
            int index = findEquipment(data, id);
            if (index == -1) cout << "Equipment not found." << endl;
            else {
                // FIX: block deletion if ANY request or damage report refers to this equipment,
                // not just pending/approved ones. Otherwise history and reports would point to nothing.
                bool inUse = false;
                for (int i = 0; i < data.requestCount; i++)
                    if (data.requests[i][2] == id) inUse = true;
                for (int i = 0; i < data.damageCount; i++)
                    if (data.damages[i][2] == id) inUse = true;
                if (inUse) cout << "Cannot delete equipment that has requests or damage reports." << endl;
                else {
                    for (int i = index; i < data.equipmentCount - 1; i++)
                        for (int j = 0; j < 5; j++) data.equipment[i][j] = data.equipment[i + 1][j];
                    data.equipmentCount--;
                    saveFile("data/equipment.txt", data.equipment, data.equipmentCount, 5);
                    cout << "Equipment deleted." << endl;
                }
            }
        }
    } while (choice != 4);
}

// Display each equipment item with its total and available quantity.
void viewEquipment(ProjectData &data) {
    cout << endl << "ID | Equipment | PH Lab ID | Total | Available" << endl;
    for (int i = 0; i < data.equipmentCount; i++)
        cout << data.equipment[i][0] << " | " << data.equipment[i][1] << " | " << data.equipment[i][2] << " | " << data.equipment[i][3] << " | " << data.equipment[i][4] << endl;
    if (data.equipmentCount == 0) cout << "No equipment has been added yet." << endl;
}

// Let the admin view registered users, add a user, or delete another user.
void manageUsers(ProjectData &data, User &loggedInUser) {
    int choice;
    do {
        cout << endl << "--- USERS ---" << endl << "1. View users" << endl << "2. Delete user" << endl << "3. Add user" << endl << "4. Back" << endl << "Choice: ";
        choice = getChoice();
        if (choice == 1) {
            cout << endl << "ID | Name | Email | Role" << endl;
            for (int i = 0; i < data.userCount; i++)
                cout << data.users[i].id << " | " << data.users[i].name << " | " << data.users[i].email << " | " << data.users[i].role << endl;
        } else if (choice == 2) {
            string id; cout << "Enter user ID to delete: "; getline(cin, id);
            int index = findUser(data, id);
            if (index == -1) cout << "User not found." << endl;
            else if (data.users[index].id == loggedInUser.id) cout << "You cannot delete your own account while logged in." << endl;
            else {
                // FIX: do not delete a user who still has pending or borrowed equipment.
                bool active = false;
                for (int i = 0; i < data.requestCount; i++)
                    if (data.requests[i][1] == id && (data.requests[i][4] == "PENDING" || data.requests[i][4] == "APPROVED")) active = true;
                if (active) cout << "Cannot delete a user with pending or borrowed requests." << endl;
                else {
                    for (int i = index; i < data.userCount - 1; i++) data.users[i] = data.users[i + 1];
                    data.userCount--;
                    saveUsers(data);
                    cout << "User deleted." << endl;
                }
            }
        } else if (choice == 3) {
            registerUser(data, true);   // FIX: only an admin can create Admin / Lab Assistant accounts
        }
    } while (choice != 4);
}

// Calculate totals from the saved arrays and display a project report.
void viewReports(ProjectData &data) {
    int total = 0, available = 0, borrowed = 0, pending = 0;
    for (int i = 0; i < data.equipmentCount; i++) {
        stringstream a(data.equipment[i][3]), b(data.equipment[i][4]);
        int t = 0, av = 0; a >> t; b >> av;
        total += t; available += av;
    }
    for (int i = 0; i < data.requestCount; i++) {
        if (data.requests[i][4] == "APPROVED") borrowed += 1;
        if (data.requests[i][4] == "PENDING") pending += 1;
    }
    cout << endl << "========== PROJECT REPORT ==========" << endl;
    cout << "Total users: " << data.userCount << endl;
    cout << "Total laboratories: " << data.labCount << endl;
    cout << "Equipment types: " << data.equipmentCount << endl;
    cout << "Total equipment units: " << total << endl;
    cout << "Available units: " << available << endl;
    cout << "Borrowed requests: " << borrowed << endl;
    cout << "Pending requests: " << pending << endl;
    cout << "Damage reports: " << data.damageCount << endl;
}

// The lab assistant processes requests, returns and damage reports.
void assistantMenu(ProjectData &data, User &loggedInUser) {
    int choice;
    do {
        cout << endl << "--- LAB ASSISTANT DASHBOARD ---" << endl << "1. View equipment" << endl << "2. Review pending requests" << endl << "3. Record equipment return" << endl << "4. Report damage" << endl << "5. View damage reports" << endl << "6. View borrowing records" << endl << "7. Logout" << endl << "Choice: ";
        choice = getChoice();
        if (choice == 1) viewEquipment(data);
        else if (choice == 2) reviewRequests(data, loggedInUser);
        else if (choice == 3) returnEquipment(data, loggedInUser);
        else if (choice == 4) reportDamage(data, loggedInUser);
        else if (choice == 5) viewDamageReports(data);
        else if (choice == 6) {
            cout << endl << "Request ID | Student ID | Equipment ID | Qty | Action | Status" << endl;
            for (int i = 0; i < data.historyCount; i++)
                for (int j = 0; j < 6; j++) {
                    cout << data.history[i][j];
                    if (j == 5) cout << endl;
                    else cout << " | ";
                }
        }
        else if (choice != 7) cout << "Invalid choice." << endl;
    } while (choice != 7);
    saveAllData(data);
}

// Display pending student requests and let the assistant approve or reject one.
void reviewRequests(ProjectData &data, User &assistant) {
    // FIX: every decision adds a history row, so stop here if the log is full.
    if (data.historyCount >= MAX_ROWS) { cout << "History log is full. Cannot process requests." << endl; return; }
    cout << endl << "--- PENDING REQUESTS ---" << endl;
    bool found = false;
    for (int i = 0; i < data.requestCount; i++) {
        if (data.requests[i][4] == "PENDING") {
            cout << data.requests[i][0] << " | Student: " << data.requests[i][1]
                 << " | Equipment: " << data.requests[i][2] << " | Qty: " << data.requests[i][3] << endl;
            found = true;
        }
    }
    if (!found) { cout << "No pending requests." << endl; return; }

    string id; cout << "Enter request ID to process (or 0 to go back): "; getline(cin, id);
    if (id == "0") return;
    int index = findRequest(data, id);
    if (index == -1 || data.requests[index][4] != "PENDING") { cout << "Pending request not found." << endl; return; }

    cout << "1. Approve" << endl << "2. Reject" << endl << "Choice: ";
    int choice = getChoice();
    if (choice == 1) {
        // The quantity was reserved when the student made the request.
        // Do not subtract it again when the assistant approves the request.
        data.requests[index][4] = "APPROVED";
        addHistory(data, data.requests[index][0], data.requests[index][1], data.requests[index][2], data.requests[index][3], "ISSUED by " + assistant.id, "APPROVED");
        cout << "Request approved and equipment issued." << endl;
    } else if (choice == 2) {
        int eq = findEquipment(data, data.requests[index][2]);
        if (eq != -1) {
            int available = 0; stringstream ss(data.equipment[eq][4]); ss >> available;
            int qty = 0; stringstream qs(data.requests[index][3]); qs >> qty;
            data.equipment[eq][4] = to_string(available + qty);
            saveFile("data/equipment.txt", data.equipment, data.equipmentCount, 5);
        }
        data.requests[index][4] = "REJECTED";
        addHistory(data, data.requests[index][0], data.requests[index][1], data.requests[index][2], data.requests[index][3], "REQUEST", "REJECTED");
        cout << "Request rejected. Reserved quantity has been released." << endl;
    } else cout << "Invalid choice." << endl;
    saveFile("data/requests.txt", data.requests, data.requestCount, 5);
}

// Mark borrowed equipment as returned and increase its available quantity.
void returnEquipment(ProjectData &data, User &assistant) {
    // FIX: a return adds a history row, so stop here if the log is full.
    if (data.historyCount >= MAX_ROWS) { cout << "History log is full. Cannot record returns." << endl; return; }
    cout << endl << "--- APPROVED / BORROWED REQUESTS ---" << endl;
    bool found = false;
    for (int i = 0; i < data.requestCount; i++) {
        if (data.requests[i][4] == "APPROVED") {
            cout << data.requests[i][0] << " | Student: " << data.requests[i][1]
                 << " | Equipment: " << data.requests[i][2] << " | Qty: " << data.requests[i][3] << endl;
            found = true;
        }
    }
    if (!found) { cout << "No equipment is currently borrowed." << endl; return; }
    string id; cout << "Enter request ID to mark as returned: "; getline(cin, id);
    int index = findRequest(data, id);
    if (index == -1 || data.requests[index][4] != "APPROVED") { cout << "Borrowed request not found." << endl; return; }

    int eq = findEquipment(data, data.requests[index][2]);
    if (eq != -1) {
        int available = 0, qty = 0;
        stringstream a(data.equipment[eq][4]), q(data.requests[index][3]);
        a >> available; q >> qty;
        data.equipment[eq][4] = to_string(available + qty);
        saveFile("data/equipment.txt", data.equipment, data.equipmentCount, 5);
    }
    // Update the request status after adding the returned quantity to stock.
    data.requests[index][4] = "RETURNED";
    addHistory(data, data.requests[index][0], data.requests[index][1], data.requests[index][2], data.requests[index][3], "RETURN by " + assistant.id, "RETURNED");
    saveFile("data/requests.txt", data.requests, data.requestCount, 5);
    cout << "Return recorded. Available quantity updated." << endl;
}

// Record damaged Physics Lab equipment and save the report.
void reportDamage(ProjectData &data, User &assistant) {
    if (data.damageCount >= MAX_ROWS) { cout << "Damage report limit reached." << endl; return; }
    string equipID, description;
    cout << "Equipment ID: "; getline(cin, equipID);
    if (findEquipment(data, equipID) == -1) { cout << "Equipment not found." << endl; return; }
    cout << "Describe the damage: "; getline(cin, description);
    if (description == "" || description.find('|') != string::npos) { cout << "Description cannot be empty or contain |." << endl; return; }
    int i = data.damageCount;
    // FIX: find an unused damage ID instead of assuming it is count + 1.
    int nextID = i + 1;
    bool taken = true;
    while (taken) {
        taken = false;
        for (int k = 0; k < data.damageCount; k++)
            if (data.damages[k][0] == makeID("D", nextID)) taken = true;
        if (taken) nextID++;
    }
    // Store the report details in one row of the damage table.
    data.damages[i][0] = makeID("D", nextID);
    data.damages[i][1] = assistant.id;
    data.damages[i][2] = equipID;
    data.damages[i][3] = description;
    data.damages[i][4] = "REPORTED";
    data.damageCount++;
    saveFile("data/damages.txt", data.damages, data.damageCount, 5);
    cout << "Damage report saved." << endl;
}

// Display damage reports that have already been saved.
void viewDamageReports(ProjectData &data) {
    cout << endl << "Damage ID | Assistant ID | Equipment ID | Description | Status" << endl;
    for (int i = 0; i < data.damageCount; i++)
        for (int j = 0; j < 5; j++) {
            cout << data.damages[i][j];
            if (j == 4) cout << endl;
            else cout << " | ";
        }
    if (data.damageCount == 0) cout << "No damage reports." << endl;
}

// Display the options available to a student after login.
void studentMenu(ProjectData &data, User &loggedInUser) {
    int choice;
    do {
        cout << endl << "--- STUDENT DASHBOARD ---" << endl << "1. View available equipment" << endl << "2. Request equipment" << endl << "3. View my request status" << endl << "4. View my borrowing history" << endl << "5. Logout" << endl << "Choice: ";
        choice = getChoice();
        if (choice == 1) viewEquipment(data);
        else if (choice == 2) requestEquipment(data, loggedInUser);
        else if (choice == 3) viewMyRequests(data, loggedInUser);
        else if (choice == 4) viewMyHistory(data, loggedInUser);
        else if (choice != 5) cout << "Invalid choice." << endl;
    } while (choice != 5);
    saveAllData(data);
}

// Check stock, reserve the quantity and save a new pending request.
void requestEquipment(ProjectData &data, User &student) {
    if (data.requestCount >= MAX_ROWS) { cout << "Request limit reached." << endl; return; }
    // FIX: every request adds a history row, so refuse new requests when the log is full.
    if (data.historyCount >= MAX_ROWS) { cout << "History log is full. Cannot accept new requests." << endl; return; }
    viewEquipment(data);
    string equipID, qtyText;
    cout << "Enter equipment ID: "; getline(cin, equipID);
    int index = findEquipment(data, equipID);
    if (index == -1) { cout << "Equipment not found." << endl; return; }
    cout << "Enter quantity: "; getline(cin, qtyText);
    stringstream ss(qtyText); int qty = 0; ss >> qty;
    if (ss.fail() || qty <= 0) { cout << "Enter a valid positive quantity." << endl; return; }
    int available = 0; stringstream av(data.equipment[index][4]); av >> available;
    if (qty > available) { cout << "Not enough equipment is available." << endl; return; }

    // Keep the requested quantity reserved while the assistant makes a decision.
    data.equipment[index][4] = to_string(available - qty);
    // FIX: find an unused request ID instead of assuming it is count + 1.
    int nextID = data.requestCount + 1;
    while (findRequest(data, makeID("R", nextID)) != -1) nextID++;
    string requestID = makeID("R", nextID);
    int i = data.requestCount;
    // Store the request ID, student, equipment, quantity and current status.
    data.requests[i][0] = requestID;
    data.requests[i][1] = student.id;
    data.requests[i][2] = equipID;
    data.requests[i][3] = to_string(qty);
    data.requests[i][4] = "PENDING";
    data.requestCount++;
    // Save both files because the available quantity and request list have changed.
    saveFile("data/equipment.txt", data.equipment, data.equipmentCount, 5);
    saveFile("data/requests.txt", data.requests, data.requestCount, 5);
    addHistory(data, requestID, student.id, equipID, to_string(qty), "REQUEST", "PENDING");
    cout << "Request submitted. Your request ID is " << requestID << "." << endl;
}

// Display only the requests made by the currently logged-in student.
void viewMyRequests(ProjectData &data, User &student) {
    cout << endl << "Request ID | Equipment ID | Qty | Status" << endl;
    bool found = false;
    for (int i = 0; i < data.requestCount; i++) {
        if (data.requests[i][1] == student.id) {
            cout << data.requests[i][0] << " | " << data.requests[i][2] << " | " << data.requests[i][3] << " | " << data.requests[i][4] << endl;
            found = true;
        }
    }
    if (!found) cout << "You have not made any requests." << endl;
}

// Display only the borrowing activity of the currently logged-in student.
void viewMyHistory(ProjectData &data, User &student) {
    cout << endl << "Request ID | Equipment ID | Qty | Action | Status" << endl;
    bool found = false;
    for (int i = 0; i < data.historyCount; i++) {
        if (data.history[i][1] == student.id) {
            cout << data.history[i][0] << " | " << data.history[i][2] << " | " << data.history[i][3]
                 << " | " << data.history[i][4] << " | " << data.history[i][5] << endl;
            found = true;
        }
    }
    if (!found) cout << "No borrowing history found." << endl;
}