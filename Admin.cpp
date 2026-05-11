// ============================================================
// Admin.cpp
// ============================================================
#include "Admin.h"
#include <iostream>
using namespace std;

Admin::Admin() : Person() {}

Admin::Admin(int id, const char* name, const char* password)
    : Person(id, name, "", password) {}

void Admin::displayMenu()
{
    cout << "\nAdmin Panel - MediCore\n";
    cout << "======================\n";
    cout << "1.  Add Doctor\n";
    cout << "2.  Remove Doctor\n";
    cout << "3.  View All Patients\n";
    cout << "4.  View All Doctors\n";
    cout << "5.  View All Appointments\n";
    cout << "6.  View Unpaid Bills\n";
    cout << "7.  Discharge Patient\n";
    cout << "8.  View Security Log\n";
    cout << "9.  Generate Daily Report\n";
    cout << "10. Logout\n";
}

void Admin::displayInfo() const
{
    cout << "Admin | ID: " << id << " | Name: " << name << "\n";
}