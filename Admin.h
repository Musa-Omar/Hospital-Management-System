#ifndef ADMIN_H
#define ADMIN_H

// ============================================================
// Admin.h — Inherits from Person
// ============================================================
#include "Person.h"

class Admin : public Person
{
public:
    Admin();
    Admin(int id, const char* name, const char* password);

    // Overrides from Person
    void displayMenu()  override;
    void displayInfo()  const override;
};

#endif // ADMIN_H