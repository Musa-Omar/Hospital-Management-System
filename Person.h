#ifndef PERSON_H
#define PERSON_H
class Person
{
protected:
    int    id;
    char   name[100];
    char   contact[20];
    char   password[50];

public:
    // Constructor / Destructor
    Person();
    Person(int id, const char* name, const char* contact, const char* password);
    virtual ~Person() {}

    // Getters
    int         getId()      const;
    const char* getName()    const;
    const char* getContact() const;
    const char* getPassword()const;

    // Setters
    void setId(int id);
    void setName(const char* name);
    void setContact(const char* contact);
    void setPassword(const char* password);

    // Pure virtual methods — each subclass must implement
    virtual void displayMenu() = 0;
    virtual void displayInfo()   const = 0;
};

#endif