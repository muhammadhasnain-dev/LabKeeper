#include <iostream>
using namespace std;
// structures to store the data of lab requests and damage reports
struct LabRequest
{
    int StudentRollNo;
    int EquipmentID;
    string status;
};
struct DamageReport
{
    int StudentRollNo;
    int EquipmentID;
    string description;
};
// function to view pending requests
void viewPendingrequests(LabRequest requests[], int reqCount)
{
    if (reqCount == 0)
    {
        cout << "No requests stop" << endl;
        cout << "No requests in the system" << endl;
        return;
    }

    bool found = false;
    for (int i = 0; i < reqCount; i++)
    {
        if (requests[i].status == "Pending")
        {
            cout << requests[i].StudentRollNo << endl;
            cout << "EquipmentID" << requests[i].EquipmentID << endl;
            cout << "                                      " << endl;
            found = true;
        }
    }
    if (found == false)
    {
        cout << "No requests found at the moment:" << endl;
    }
}
// function to issue the equipments
void IssueEquipment(LabRequest requests[], int size)
{
    int SearchRollNo;
    cout << "Enter the RollNo to issue the Equipment:" << endl;
    cin >> SearchRollNo;
    bool found = false;

    for (int i = 0; i < size; i++)
    {
        if (requests[i].StudentRollNo == SearchRollNo && requests[i].status == "Pending")
        {
            requests[i].status = "Approved";
            cout << "Success!  EquipmentID : " << requests[i].EquipmentID << "issued to Student : " << SearchRollNo << endl;
            found = true;
            break;
        }
        if (found == false)
        {
            cout << "Error no pending request found for roll number:" << SearchRollNo << endl;
        }
    }
}
// functon to process the return of equipment
void ProcessReturn(LabRequest requests[], int size)
{
    int SearchRollNo;
    cout << "Enter the RollNo to process return:" << endl;
    cin >> SearchRollNo;
    bool found = false;
    for (int i = 0; i < size; i++)
    {
        if (requests[i].StudentRollNo == SearchRollNo && requests[i].status == "Approved")
        {
            requests[i].status = " Returned ";
            cout << "Success! EquipmentID :" << requests[i].EquipmentID << "returned by Student :" << SearchRollNo << endl;
            found = true;
            break;
        }
    }
    if (found == false)
    {
        cout << "Error: No approved equipment found for this roll no:" << SearchRollNo << endl;
    }
}
// function to report damages equipment;
void ReportDamage(DamageReport damages[], int &damageCount, int capacity)
{
    if (damageCount >= capacity)
    {
        ;
        cout << "Error! Damage DataBase is Full !" << endl;
        return;
    }

    int roll;
    cout << "Enter Roll Number of the student:" << endl;
    cin >> roll;
    int equipID;
    cout << "Enter Equipment ID : " << endl;
    cin >> equipID;
    string desc;
    cout << "Enter damaged disciption:" << endl;
    cin >> desc; // cin here means description must be one word
    // 3 save array at the current count index
    damages[damageCount].StudentRollNo = roll;
    damages[damageCount].EquipmentID = equipID;
    damages[damageCount].description = desc;
    // 4 // Increase the count
    damageCount++;
    cout << "Damaged report logged successfully:" << endl;
}
// function to view the damage log
void viewDamagelog(DamageReport damages[], int damageCount)
{
    if (damageCount == 0)
    {
        cout << "No damage report found:" << endl;
        return;
    }
    cout << "Damaged Report log:" << endl;
    for (int i = 0; i < damageCount; i++)
    {
        cout << "Student RollNo :" << damages[i].StudentRollNo << endl;
        cout << "Equipment ID : " << damages[i].EquipmentID << endl;
        cout << "Description : " << damages[i].description << endl;
    }
}

int main()
{
    LabRequest myrequests[3] = {
        {101, 5, "Pending"}, {102, 4, "Approved"}, {104, 7, "Pending"}};
    int total_requests = 3;
    // create damage array and count
    DamageReport myDamages[50]; // capacity of 50
    int total_damages = 0;      // current damages
    cout << "====================LAB ASSISTANT MENU=========================" << endl;
    int choice;
    do
    {
        cout << " 1.View Pending Requests:" << endl;
        cout << " 2.Issue Equipment to the student:" << endl;
        cout << " 3.Process Equipment return :" << endl;
        cout << " 4.Report Damaged Equipment:" << endl;
        cout << " 5.View Damaged log:" << endl;
        cout << " 6.logout : " << endl;
        cout << "Enter your Choice " << endl;
        cin >> choice;
        switch (choice)
        {
        case 1:
        {
            viewPendingrequests(myrequests, total_requests);

            break;
        }
        case 2:
        {
            cout << "issue function coming soon...." << endl;
            IssueEquipment(myrequests, total_requests);
            break;
        }
        case 3:
        {
            ProcessReturn(myrequests, total_requests);
            break;
        }
        case 4:
        {
            ReportDamage(myDamages, total_damages, 50);
            break;
        }
        case 5:
        {
            viewDamagelog(myDamages, total_damages);
            break;
        }
        case 6:
        {
            cout << "logging out" << endl;
            break;
        }
        default:
        {
            cout << "Invalid option:" << endl;
        }
        }
    } while (choice != 6);
    return 0;
}