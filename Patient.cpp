// ============================================================
// Patient.cpp
// ============================================================
#include "Patient.h"
#include <iostream>
using namespace std;

static void safeCopy(char* dest, const char* src, int maxLen)
{
    if (!src) { dest[0] = '\0'; return; }
    int i = 0;
    while (i < maxLen - 1 && src[i]) { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

Patient::Patient()
    : Person(), age(0), balance(0.0f)
{
    gender[0] = '\0';
}

Patient::Patient(int id, const char* name, int age, const char* gender,
    const char* contact, const char* password, float balance)
    : Person(id, name, contact, password), age(age), balance(balance)
{
    safeCopy(this->gender, gender, 5);
}

int         Patient::getAge()     const { return age; }
const char* Patient::getGender()  const { return gender; }
float       Patient::getBalance() const { return balance; }

void Patient::setAge(int a) { age = a; }
void Patient::setGender(const char* g) { safeCopy(gender, g, 5); }
void Patient::setBalance(float b) { balance = b; }

// += : add to balance (top-up or refund)
Patient& Patient::operator+=(float amount)
{
    balance += amount;
    return *this;
}

// -= : deduct from balance (pay bill / booking)
Patient& Patient::operator-=(float amount)
{
    balance -= amount;
    return *this;
}

// == : compare by patient ID
bool Patient::operator==(const Patient& other) const
{
    return id == other.id;
}

// displayMenu — stub (full implementation in PatientSession)
void Patient::displayMenu()
{
    std::cout << "\nWelcome, " << name << "\nBalance: PKR " << balance << "\n";
    std::cout << "========================\n";
    std::cout << "1. Book Appointment\n";
    std::cout << "2. Cancel Appointment\n";
    std::cout << "3. View My Appointments\n";
    std::cout << "4. View My Medical Records\n";
    std::cout << "5. View My Bills\n";
    std::cout << "6. Pay Bill\n";
    std::cout << "7. Top Up Balance\n";
    std::cout << "8. Logout\n";
}

// displayInfo
void Patient::displayInfo() const
{
    std::cout << *this;
}

// << operator
std::ostream& operator<<(std::ostream& os, const Patient& p)
{
    os << "ID: " << p.id
        << " | Name: " << p.name
        << " | Age: " << p.age
        << " | Gender: " << p.gender
        << " | Contact: " << p.contact
        << " | Balance: PKR " << p.balance;
    return os;
}