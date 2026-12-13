// #include "auth.h"
// #include <iostream>
// using namespace std;

// void registerUser(string users[][MAX_COLS], int &userCount) {
//     string name, email, pass, role;
//     int roleChoice;

//     cout << "\n--- Register ---\n";
//     cout << "Name: ";     getline(cin, name);
//     cout << "Email: ";    getline(cin, email);

//     // Check if email already exists
//     for (int i = 0; i < userCount; i++) {
//         if (users[i][2] == email) {
//             cout << "Email already exists!\n";
//             return;
//         }
//     }

//     cout << "Password: "; getline(cin, pass);
//     cout << "Role (1 = Admin, 2 = LabAssistant, 3 = Student): ";
//     cin >> roleChoice;
//     cin.ignore();

//     if (roleChoice == 1)      role = "Admin";
//     else if (roleChoice == 2) role = "LabAssistant";
//     else if (roleChoice == 3) role = "Student";
//     else {
//         cout << "Invalid role!\n";
//         return;
//     }

//     users[userCount][0] = "U" + to_string(userCount + 1);
//     users[userCount][1] = name;
//     users[userCount][2] = email;
//     users[userCount][3] = pass;
//     users[userCount][4] = role;
//     userCount++;

//     saveFile("data/users.txt", users, userCount, 5);
//     cout << "Registered successfully!\n";
// }

// bool loginUser(string users[][MAX_COLS], int userCount, string &name, string &email, string &role) {
//     string inputEmail, inputPass;

//     cout << "\n--- Login ---\n";
//     cout << "Email: ";    getline(cin, inputEmail);
//     cout << "Password: "; getline(cin, inputPass);

//     for (int i = 0; i < userCount; i++) {
//         if (users[i][2] == inputEmail && users[i][3] == inputPass) {
//             name  = users[i][1];
//             email = users[i][2];
//             role  = users[i][4];
//             cout << "Welcome, " << name << " (" << role << ")!\n";
//             return true;
//         }
//     }

//     cout << "Invalid email or password!\n";
//     return false;
// }

// void showMenu(string name, string role) {
//     int choice = -1;

//     while (choice != 0) {
//         if (role == "Admin") {
//             cout << "\n=== ADMIN MENU (" << name << ") ===\n";
//             cout << "1. Manage Labs\n2. Manage Equipment\n3. Manage Users\n4. Borrowing History\n5. Reports\n0. Logout\nChoice: ";
//         } else if (role == "LabAssistant") {
//             cout << "\n=== LAB ASSISTANT MENU (" << name << ") ===\n";
//             cout << "1. View Equipment\n2. Approve/Reject Requests\n3. Issue/Return\n4. Report Damage\n5. Borrowing Records\n0. Logout\nChoice: ";
//         } else {
//             cout << "\n=== STUDENT MENU (" << name << ") ===\n";
//             cout << "1. View Equipment\n2. Request Equipment\n3. My History\n0. Logout\nChoice: ";
//         }

//         cin >> choice;
//         cin.ignore();

//         if (choice == 0) {
//             cout << "Logged out.\n";
//         } else {
//             cout << "Selected option " << choice << " for " << role << " (teammate function goes here).\n";
//         }
//     }
// }