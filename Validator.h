#ifndef VALIDATOR_H
#define VALIDATOR_H

// ============================================================
// Validator.h — All input validation logic lives here
// ============================================================

class Validator
{
public:
    // Returns true if str is a valid positive integer ID (> 0)
    static bool isValidId(const char* str);

    // Returns true if date matches DD-MM-YYYY and values are in range
    // yearAtLeast: minimum acceptable year
    static bool isValidDate(const char* date, int yearAtLeast = 2024);

    // Returns true if timeSlot is one of the 8 fixed slots
    static bool isValidTimeSlot(const char* slot);

    // Returns true if contact is exactly 11 numeric digits
    static bool isValidContact(const char* contact);

    // Returns true if password length >= 6
    static bool isValidPassword(const char* password);

    // Returns true if str represents a positive float > 0
    static bool isPositiveFloat(const char* str, float& out);

    // Returns true if choice is in [minChoice, maxChoice]
    static bool isValidMenuChoice(int choice, int minChoice, int maxChoice);

    // Case-insensitive manual comparison (uses tolower on each char)
    static bool strEqInsensitive(const char* a, const char* b);

    // Returns the length of a char array (manual strlen)
    static int  strLen(const char* s);

    // Manual atoi
    static int  toInt(const char* s);

    // Manual atof
    static float toFloat(const char* s);

private:
    Validator() {} // static-only class, not instantiable
};

#endif // VALIDATOR_H
