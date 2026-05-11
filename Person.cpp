
#include "Person.h"
#include <cstring>   // only for internal copy — we wrap it carefully

// Helper: safe manual char copy
static void safeCopy(char* dest, const char* src, int maxLen)
{
    if (!src) { dest[0] = '\0'; return; }
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0') { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

Person::Person() : id(0)
{
    name[0] = contact[0] = password[0] = '\0';
}

Person::Person(int id, const char* name, const char* contact, const char* password)
    : id(id)
{
    safeCopy(this->name, name, 100);
    safeCopy(this->contact, contact, 20);
    safeCopy(this->password, password, 50);
}

int         Person::getId()       const { return id; }
const char* Person::getName()     const { return name; }
const char* Person::getContact()  const { return contact; }
const char* Person::getPassword() const { return password; }

void Person::setId(int newId) { id = newId; }
void Person::setName(const char* n) { safeCopy(name, n, 100); }
void Person::setContact(const char* c) { safeCopy(contact, c, 20); }
void Person::setPassword(const char* p) { safeCopy(password, p, 50); }