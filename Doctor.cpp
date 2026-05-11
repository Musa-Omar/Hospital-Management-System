// ============================================================
// Doctor.cpp
// ============================================================
#include "Doctor.h"
#include <iostream>
using namespace std;

static void safeCopy(char* dest, const char* src, int maxLen)
{
    if (!src) { dest[0] = '\0'; return; }
    int i = 0;
    while (i < maxLen - 1 && src[i]) { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

Doctor::Doctor()
    : Person(), fee(0.0f)
{
    specialization[0] = '\0';
}

Doctor::Doctor(int id, const char* name, const char* specialization,
    const char* contact, const char* password, float fee)
    : Person(id, name, contact, password), fee(fee)
{
    safeCopy(this->specialization, specialization, 60);
}

const char* Doctor::getSpecialization() const { return specialization; }
float       Doctor::getFee()            const { return fee; }

void Doctor::setSpecialization(const char* s) { safeCopy(specialization, s, 60); }
void Doctor::setFee(float f) { fee = f; }

// == : compare by doctor ID
bool Doctor::operator==(const Doctor& other) const
{
    return id == other.id;
}

void Doctor::displayMenu()
{
    cout << "\nWelcome, Dr. " << name
        << " | Specialization: " << specialization << "\n";
    cout << "===============================================\n";
    cout << "1. View Today's Appointments\n";
    cout << "2. Mark Appointment Complete\n";
    cout << "3. Mark Appointment No-Show\n";
    cout << "4. Write Prescription\n";
    cout << "5. View Patient Medical History\n";
    cout << "6. Logout\n";
}

void Doctor::displayInfo() const
{
    cout << *this;
}

ostream& operator<<(ostream& os, const Doctor& d)
{
    os << "ID: " << d.id
        << " | Name: " << d.name
        << " | Specialization: " << d.specialization
        << " | Contact: " << d.contact
        << " | Fee: PKR " << d.fee;
    return os;
}