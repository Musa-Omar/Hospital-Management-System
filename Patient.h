#ifndef PATIENT_H
#define PATIENT_H

// ============================================================
// Patient.h — Inherits from Person
// ============================================================
#include "Person.h"
#include <iostream>
using namespace std;

class Patient : public Person
{
private:
    int   age;
    char  gender[5];     // M / F / Other
    float balance;

public:
    Patient();
    Patient(int id, const char* name, int age, const char* gender,
        const char* contact, const char* password, float balance);

    // Getters
    int         getAge()     const;
    const char* getGender()  const;
    float       getBalance() const;

    // Setters
    void setAge(int age);
    void setGender(const char* gender);
    void setBalance(float balance);

    // Operator overloads
    Patient& operator+=(float amount);   // add to balance (top-up / refund)
    Patient& operator-=(float amount);   // deduct from balance (pay bill)
    bool     operator==(const Patient& other) const;   // compare by ID

    // Overrides from Person
    void displayMenu()  override;
    void displayInfo()  const override;

    // << formatted output
    friend ostream& operator<<(ostream& os, const Patient& p);
};

#endif // PATIENT_H