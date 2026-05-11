#ifndef DOCTOR_H
#define DOCTOR_H

// ============================================================
// Doctor.h — Inherits from Person
// ============================================================
#include "Person.h"
#include <iostream>
using namespace std;

class Doctor : public Person
{
private:
    char  specialization[60];
    float fee;

public:
    Doctor();
    Doctor(int id, const char* name, const char* specialization,
        const char* contact, const char* password, float fee);

    // Getters
    const char* getSpecialization() const;
    float       getFee()            const;

    // Setters
    void setSpecialization(const char* spec);
    void setFee(float fee);

    // Operator overloads
    bool operator==(const Doctor& other) const;   // compare by ID

    // Overrides from Person
    void displayMenu()  override;
    void displayInfo()  const override;

    // << formatted output
    friend ostream& operator<<(ostream& os, const Doctor& d);
};

#endif // DOCTOR_H