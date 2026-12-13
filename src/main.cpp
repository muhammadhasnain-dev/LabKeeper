#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Maximum rows and columns for file tables
const int MAX_ROWS = 100;
const int MAX_COLS = 6;

// Struct for user accounts (makes login & register easy to read)
struct User {
    string id;
    string name;
    string email;
    string password;
    string role; // "Admin", "LabAssistant", or "Student"
};

// ============================================================
// Function Declarations (Prototypes)
// ============================================================

// Common File Handling & Validation (Member 4)
int getMenuChoice();
bool isValidEmail(string email);
bool loadFile(string filename, string table[][MAX_COLS], int &rowCount, int cols);
bool saveFile(string filename, string table[][MAX_COLS], int rowCount, int cols);
void loadUsers(User users[], int &userCount);
void saveUsers(User users[], int userCount);

// Authentication & Role Menus (Member 4)
void registerUser(User users[], int &userCount);
bool loginUser(User users[], int userCount, User &loggedInUser);
void showAdminMenu(User loggedInUser, User users[], int &userCount, string labs[][MAX_COLS], int &labCount, string equipment[][MAX_COLS], int &equipCount, string requests[][MAX_COLS], int &reqCount, string history[][MAX_COLS], int &histCount, string damages[][MAX_COLS], int &dmgCount);
void showAssistantMenu(User loggedInUser, string equipment[][MAX_COLS], int &equipCount, string requests[][MAX_COLS], int &reqCount, string history[][MAX_COLS], int &histCount, string damages[][MAX_COLS], int &dmgCount);
void showStudentMenu(User loggedInUser, string equipment[][MAX_COLS], int equipCount, string requests[][MAX_COLS], int &reqCount, string history[][MAX_COLS], int histCount);

// Member 1 Placeholders (Administrator)
void manageLaboratories(string labs[][MAX_COLS], int &labCount);
void manageEquipment(string equipment[][MAX_COLS], int &equipCount);
void manageUsers(User users[], int &userCount);
void viewAllBorrowingHistory(string history[][MAX_COLS], int histCount);
void generateReports(string equipment[][MAX_COLS], int equipCount, string history[][MAX_COLS], int histCount, string damages[][MAX_COLS], int dmgCount);

// Member 2 Placeholders (Lab Assistant)
void viewEquipmentAssistant(string equipment[][MAX_COLS], int equipCount);
void reviewRequests(string requests[][MAX_COLS], int &reqCount);
void issueAndReturnEquipment(string equipment[][MAX_COLS], int &equipCount, string requests[][MAX_COLS], int &reqCount, string history[][MAX_COLS], int &histCount);
void reportDamage(User loggedInUser, string equipment[][MAX_COLS], int &equipCount, string damages[][MAX_COLS], int &dmgCount);
void viewRecordsAssistant(string history[][MAX_COLS], int histCount);

// Member 3 Placeholders (Student)
void viewAvailableEquipment(string equipment[][MAX_COLS], int equipCount);
void requestEquipment(User loggedInUser, string equipment[][MAX_COLS], int equipCount, string requests[][MAX_COLS], int &reqCount);
void viewMyHistory(User loggedInUser, string requests[][MAX_COLS], int reqCount, string history[][MAX_COLS], int histCount);

// ============================================================
// Main Program (Entry Point)
// ============================================================
int main() {
    // Users array using the User struct
    User users[MAX_ROWS];
    int userCount = 0;

    // 2D string arrays for the other 5 data files
    string labs[MAX_ROWS][MAX_COLS];
    int labCount = 0;

    string equipment[MAX_ROWS][MAX_COLS];
    int equipCount = 0;

    string requests[MAX_ROWS][MAX_COLS];
    int reqCount = 0;

    string history[MAX_ROWS][MAX_COLS];
    int histCount = 0;

    string damages[MAX_ROWS][MAX_COLS];
    int dmgCount = 0;

    // Load all 6 files from data/ when the program starts
    loadUsers(users, userCount);
    loadFile("data/labs.txt", labs, labCount, 3);
    loadFile("data/equipment.txt", equipment, equipCount, 5);
    loadFile("data/requests.txt", requests, reqCount, 6);
    loadFile("data/history.txt", history, histCount, 6);
    loadFile("data/damages.txt", damages, dmgCount, 5);

    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "==============================" << endl;
        cout << "       LABKEEPER SYSTEM       " << endl;
        cout << "==============================" << endl;
        cout << "1. Login" << endl;
        cout << "2. Register" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        choice = getMenuChoice();

        switch (choice) {
            case 1: {
                User loggedInUser;
                if (loginUser(users, userCount, loggedInUser)) {
                    if (loggedInUser.role == "Admin") {
                        showAdminMenu(loggedInUser, users, userCount, labs, labCount, equipment, equipCount, requests, reqCount, history, histCount, damages, dmgCount);
                    } else if (loggedInUser.role == "LabAssistant") {
                        showAssistantMenu(loggedInUser, equipment, equipCount, requests, reqCount, history, histCount, damages, dmgCount);
                    } else if (loggedInUser.role == "Student") {
                        showStudentMenu(loggedInUser, equipment, equipCount, requests, reqCount, history, histCount);
                    } else {
                        cout << "Unknown user role." << endl;
                    }
                }
                break;
            }
            case 2:
                registerUser(users, userCount);
                break;
            case 0:
                cout << "Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice. Please enter 0, 1, or 2." << endl;
        }
    }

    return 0;
}

// ============================================================
// Member 4: Common File Handling & Input Helpers
// ============================================================

// Safely reads an integer choice so typing letters never breaks the loop
int getMenuChoice() {
    int choice;
    cin >> choice;

    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a number: ";
        cin >> choice;
    }

    cin.ignore(1000, '\n');
    return choice;
}

// Checks basic email rules: no spaces, one '@', and a '.' after '@'
bool isValidEmail(string email) {
    int atCount = 0;
    int atPos = -1;
    int dotAfterAt = -1;

    if (email == "") {
        return false;
    }

    for (int i = 0; i < (int)email.length(); i++) {
        if (email[i] == ' ') {
            return false;
        }
        if (email[i] == '@') {
            atCount++;
            atPos = i;
        } else if (atPos != -1 && email[i] == '.') {
            dotAfterAt = i;
        }
    }

    return (atCount == 1 && atPos > 0 && dotAfterAt > atPos + 1 && dotAfterAt < (int)email.length() - 1);
}

// Reads any '|' separated file into a 2D string array and skips blank lines
bool loadFile(string filename, string table[][MAX_COLS], int &rowCount, int cols) {
    rowCount = 0;
    ifstream inFile(filename);

    if (!inFile.is_open()) {
        return false;
    }

    while (rowCount < MAX_ROWS && getline(inFile, table[rowCount][0], '|')) {
        // Skip empty or stray newline-only rows
        if (table[rowCount][0] == "" || table[rowCount][0] == "\r") {
            continue;
        }

        for (int j = 1; j < cols - 1; j++) {
            getline(inFile, table[rowCount][j], '|');
        }
        getline(inFile, table[rowCount][cols - 1]);
        rowCount++;
    }

    inFile.close();
    return true;
}

// Writes any 2D string array back into a '|' separated file
bool saveFile(string filename, string table[][MAX_COLS], int rowCount, int cols) {
    ofstream outFile(filename);

    if (!outFile.is_open()) {
        cout << "Error: Could not open " << filename << endl;
        return false;
    }

    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < cols; j++) {
            outFile << table[i][j];
            if (j < cols - 1) {
                outFile << "|";
            }
        }
        outFile << endl;
    }

    outFile.close();
    return true;
}

// Loads data/users.txt using loadFile and copies rows into the User struct array
void loadUsers(User users[], int &userCount) {
    string tempTable[MAX_ROWS][MAX_COLS];
    loadFile("data/users.txt", tempTable, userCount, 5);

    for (int i = 0; i < userCount; i++) {
        users[i].id       = tempTable[i][0];
        users[i].name     = tempTable[i][1];
        users[i].email    = tempTable[i][2];
        users[i].password = tempTable[i][3];
        users[i].role     = tempTable[i][4];
    }
}

// Copies the User struct array into a 2D table and saves it using saveFile
void saveUsers(User users[], int userCount) {
    string tempTable[MAX_ROWS][MAX_COLS];

    for (int i = 0; i < userCount; i++) {
        tempTable[i][0] = users[i].id;
        tempTable[i][1] = users[i].name;
        tempTable[i][2] = users[i].email;
        tempTable[i][3] = users[i].password;
        tempTable[i][4] = users[i].role;
    }

    saveFile("data/users.txt", tempTable, userCount, 5);
}

// ============================================================
// Member 4: Registration, Login, and Role Menus
// ============================================================

void registerUser(User users[], int &userCount) {
    if (userCount >= MAX_ROWS) {
        cout << "User limit reached." << endl;
        return;
    }

    User newUser;
    cout << endl;
    cout << "--- Register New Account ---" << endl;
    cout << "Enter Full Name: ";
    getline(cin, newUser.name);

    cout << "Enter Email: ";
    getline(cin, newUser.email);

    if (newUser.name == "" || !isValidEmail(newUser.email)) {
        cout << "Invalid name or email format (example: name@domain.com)." << endl;
        return;
    }

    // Check if email is already registered
    for (int i = 0; i < userCount; i++) {
        if (users[i].email == newUser.email) {
            cout << "This email is already registered." << endl;
            return;
        }
    }

    cout << "Enter Password: ";
    getline(cin, newUser.password);

    if (newUser.password == "") {
        cout << "Password cannot be empty." << endl;
        return;
    }

    cout << "Select Role:" << endl;
    cout << "1. Admin" << endl;
    cout << "2. Lab Assistant" << endl;
    cout << "3. Student" << endl;
    cout << "Enter choice: ";
    int roleChoice = getMenuChoice();

    if (roleChoice == 1) {
        newUser.role = "Admin";
    } else if (roleChoice == 2) {
        newUser.role = "LabAssistant";
    } else if (roleChoice == 3) {
        newUser.role = "Student";
    } else {
        cout << "Invalid role choice. Registration cancelled." << endl;
        return;
    }

    newUser.id = "U" + to_string(userCount + 1);
    users[userCount] = newUser;
    userCount++;

    saveUsers(users, userCount);
    cout << "Account created! Your ID is " << newUser.id << endl;
}

bool loginUser(User users[], int userCount, User &loggedInUser) {
    string email;
    string password;

    cout << endl;
    cout << "--- Login ---" << endl;
    cout << "Enter Email: ";
    getline(cin, email);

    cout << "Enter Password: ";
    getline(cin, password);

    for (int i = 0; i < userCount; i++) {
        if (users[i].email == email && users[i].password == password) {
            loggedInUser = users[i];
            cout << endl;
            cout << "Welcome, " << loggedInUser.name << " (" << loggedInUser.role << ")!" << endl;
            return true;
        }
    }

    cout << "Invalid email or password." << endl;
    return false;
}

void showAdminMenu(User loggedInUser, User users[], int &userCount, string labs[][MAX_COLS], int &labCount, string equipment[][MAX_COLS], int &equipCount, string requests[][MAX_COLS], int &reqCount, string history[][MAX_COLS], int &histCount, string damages[][MAX_COLS], int &dmgCount) {
    int choice = -1;

    while (choice != 0) {
        cout << endl;
        cout << "=== ADMIN MENU (" << loggedInUser.name << ") ===" << endl;
        cout << "1. Manage Laboratories" << endl;
        cout << "2. Manage Equipment" << endl;
        cout << "3. Manage Users" << endl;
        cout << "4. View Borrowing History" << endl;
        cout << "5. Generate Reports" << endl;
        cout << "0. Logout" << endl;
        cout << "Enter choice: ";
        choice = getMenuChoice();

        switch (choice) {
            case 1:
                manageLaboratories(labs, labCount);
                break;
            case 2:
                manageEquipment(equipment, equipCount);
                break;
            case 3:
                manageUsers(users, userCount);
                break;
            case 4:
                viewAllBorrowingHistory(history, histCount);
                break;
            case 5:
                generateReports(equipment, equipCount, history, histCount, damages, dmgCount);
                break;
            case 0:
                cout << "Logged out." << endl;
                break;
            default:
                cout << "Invalid choice. Please choose 0 to 5." << endl;
        }
    }
}

void showAssistantMenu(User loggedInUser, string equipment[][MAX_COLS], int &equipCount, string requests[][MAX_COLS], int &reqCount, string history[][MAX_COLS], int &histCount, string damages[][MAX_COLS], int &dmgCount) {
    int choice = -1;

    while (choice != 0) {
        cout << endl;
        cout << "=== LAB ASSISTANT MENU (" << loggedInUser.name << ") ===" << endl;
        cout << "1. View Equipment" << endl;
        cout << "2. Approve / Reject Requests" << endl;
        cout << "3. Issue & Return Equipment" << endl;
        cout << "4. Report Damaged Equipment" << endl;
        cout << "5. View Borrowing Records" << endl;
        cout << "0. Logout" << endl;
        cout << "Enter choice: ";
        choice = getMenuChoice();

        switch (choice) {
            case 1:
                viewEquipmentAssistant(equipment, equipCount);
                break;
            case 2:
                reviewRequests(requests, reqCount);
                break;
            case 3:
                issueAndReturnEquipment(equipment, equipCount, requests, reqCount, history, histCount);
                break;
            case 4:
                reportDamage(loggedInUser, equipment, equipCount, damages, dmgCount);
                break;
            case 5:
                viewRecordsAssistant(history, histCount);
                break;
            case 0:
                cout << "Logged out." << endl;
                break;
            default:
                cout << "Invalid choice. Please choose 0 to 5." << endl;
        }
    }
}

void showStudentMenu(User loggedInUser, string equipment[][MAX_COLS], int equipCount, string requests[][MAX_COLS], int &reqCount, string history[][MAX_COLS], int histCount) {
    int choice = -1;

    while (choice != 0) {
        cout << endl;
        cout << "=== STUDENT MENU (" << loggedInUser.name << ") ===" << endl;
        cout << "1. View Available Equipment" << endl;
        cout << "2. Request Equipment" << endl;
        cout << "3. View My Borrowing History" << endl;
        cout << "0. Logout" << endl;
        cout << "Enter choice: ";
        choice = getMenuChoice();

        switch (choice) {
            case 1:
                viewAvailableEquipment(equipment, equipCount);
                break;
            case 2:
                requestEquipment(loggedInUser, equipment, equipCount, requests, reqCount);
                break;
            case 3:
                viewMyHistory(loggedInUser, requests, reqCount, history, histCount);
                break;
            case 0:
                cout << "Logged out." << endl;
                break;
            default:
                cout << "Invalid choice. Please choose 0 to 3." << endl;
        }
    }
}

// ============================================================
// Member 1 Section: Administrator (Teammate puts code here)
// ============================================================

void manageLaboratories(string labs[][MAX_COLS], int &labCount) {
    cout << "[Member 1] Manage Laboratories (Total labs: " << labCount << ")" << endl;
}

void manageEquipment(string equipment[][MAX_COLS], int &equipCount) {
    cout << "[Member 1] Manage Equipment (Total items: " << equipCount << ")" << endl;
}

void manageUsers(User users[], int &userCount) {
    cout << "[Member 1] Manage Users (Total users: " << userCount << ")" << endl;
}

void viewAllBorrowingHistory(string history[][MAX_COLS], int histCount) {
    cout << "[Member 1] View Borrowing History (Total records: " << histCount << ")" << endl;
}

void generateReports(string equipment[][MAX_COLS], int equipCount, string history[][MAX_COLS], int histCount, string damages[][MAX_COLS], int dmgCount) {
    cout << "[Member 1] Generate Reports (Equip: " << equipCount << ", History: " << histCount << ", Damages: " << dmgCount << ")" << endl;
}

// ============================================================
// Member 2 Section: Lab Assistant (Teammate puts code here)
// ============================================================

void viewEquipmentAssistant(string equipment[][MAX_COLS], int equipCount) {
    cout << "[Member 2] View Equipment (Total items: " << equipCount << ")" << endl;
}

void reviewRequests(string requests[][MAX_COLS], int &reqCount) {
    cout << "[Member 2] Approve / Reject Requests (Total requests: " << reqCount << ")" << endl;
}

void issueAndReturnEquipment(string equipment[][MAX_COLS], int &equipCount, string requests[][MAX_COLS], int &reqCount, string history[][MAX_COLS], int &histCount) {
    cout << "[Member 2] Issue & Return Equipment (History records: " << histCount << ")" << endl;
}

void reportDamage(User loggedInUser, string equipment[][MAX_COLS], int &equipCount, string damages[][MAX_COLS], int &dmgCount) {
    cout << "[Member 2] Report Damage by " << loggedInUser.email << " (Total damages: " << dmgCount << ")" << endl;
}

void viewRecordsAssistant(string history[][MAX_COLS], int histCount) {
    cout << "[Member 2] View Borrowing Records (Total records: " << histCount << ")" << endl;
}

// ============================================================
// Member 3 Section: Student (Teammate puts code here)
// ============================================================

void viewAvailableEquipment(string equipment[][MAX_COLS], int equipCount) {
    cout << "[Member 3] View Available Equipment (Total items: " << equipCount << ")" << endl;
}

void requestEquipment(User loggedInUser, string equipment[][MAX_COLS], int equipCount, string requests[][MAX_COLS], int &reqCount) {
    cout << "[Member 3] Request Equipment for " << loggedInUser.email << " (Total requests: " << reqCount << ")" << endl;
}

void viewMyHistory(User loggedInUser, string requests[][MAX_COLS], int reqCount, string history[][MAX_COLS], int histCount) {
    cout << "[Member 3] View Borrowing History for " << loggedInUser.email << endl;
}