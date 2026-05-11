// ============================================================
// Validator.cpp
// ============================================================
#include "Validator.h"
#include <cctype>   // tolower, isdigit

//  strLen 
int Validator::strLen(const char* s)
{
    if (!s) return 0;
    int i = 0;
    while (s[i]) i++;
    return i;
}

//  toInt 
int Validator::toInt(const char* s)
{
    if (!s) return 0;
    int result = 0, i = 0;
    bool negative = false;
    if (s[i] == '-') { negative = true; i++; }
    while (s[i] >= '0' && s[i] <= '9')
    {
        result = result * 10 + (s[i] - '0');
        i++;
    }
    return negative ? -result : result;
}

//  toFloat 
float Validator::toFloat(const char* s)
{
    if (!s) return 0.0f;
    float result = 0.0f;
    int   i = 0;
    bool  neg = false;
    if (s[i] == '-') { neg = true; i++; }
    while (s[i] >= '0' && s[i] <= '9')
    {
        result = result * 10.0f + (s[i] - '0');
        i++;
    }
    if (s[i] == '.')
    {
        i++;
        float frac = 0.1f;
        while (s[i] >= '0' && s[i] <= '9')
        {
            result += (s[i] - '0') * frac;
            frac *= 0.1f;
            i++;
        }
    }
    return neg ? -result : result;
}

//  isValidId 
bool Validator::isValidId(const char* str)
{
    if (!str || !str[0]) return false;
    for (int i = 0; str[i]; i++)
        if (str[i] < '0' || str[i] > '9') return false;
    return toInt(str) > 0;
}

//  isValidDate — DD-MM-YYYY 
bool Validator::isValidDate(const char* date, int yearAtLeast)
{
    if (!date) return false;
    int len = strLen(date);
    if (len != 10) return false;
    // Check separators
    if (date[2] != '-' || date[5] != '-') return false;
    // All other chars must be digits
    for (int i = 0; i < 10; i++)
    {
        if (i == 2 || i == 5) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }
    int dd = (date[0] - '0') * 10 + (date[1] - '0');
    int mm = (date[3] - '0') * 10 + (date[4] - '0');
    int yyyy = (date[6] - '0') * 1000 + (date[7] - '0') * 100
        + (date[8] - '0') * 10 + (date[9] - '0');

    if (dd < 1 || dd > 31) return false;
    if (mm < 1 || mm > 12) return false;
    if (yyyy < yearAtLeast) return false;
    return true;
}

//  isValidTimeSlot 
bool Validator::isValidTimeSlot(const char* slot)
{
    const char* valid[8] = {
        "09:00","10:00","11:00","12:00",
        "13:00","14:00","15:00","16:00"
    };
    for (int i = 0; i < 8; i++)
    {
        int j = 0;
        bool match = true;
        while (valid[i][j] || slot[j])
        {
            if (valid[i][j] != slot[j]) { match = false; break; }
            j++;
        }
        if (match) return true;
    }
    return false;
}

//  isValidContact — exactly 11 numeric digits 
bool Validator::isValidContact(const char* contact)
{
    if (!contact) return false;
    int len = strLen(contact);
    if (len != 11) return false;
    for (int i = 0; i < 11; i++)
        if (contact[i] < '0' || contact[i] > '9') return false;
    return true;
}

//  isValidPassword — min 6 chars 
bool Validator::isValidPassword(const char* password)
{
    return password && strLen(password) >= 6;
}

//  isPositiveFloat
bool Validator::isPositiveFloat(const char* str, float& out)
{
    if (!str || !str[0]) return false;
    // Must have at least one digit; allow one decimal point
    bool hasDigit = false, hasDot = false;
    int  i = 0;
    if (str[i] == '-') return false;  // must be positive
    for (; str[i]; i++)
    {
        if (str[i] >= '0' && str[i] <= '9') { hasDigit = true; continue; }
        if (str[i] == '.' && !hasDot) { hasDot = true; continue; }
        return false;
    }
    if (!hasDigit) return false;
    out = toFloat(str);
    return out > 0.0f;
}

//  isValidMenuChoice 
bool Validator::isValidMenuChoice(int choice, int minChoice, int maxChoice)
{
    return choice >= minChoice && choice <= maxChoice;
}

//  strEqInsensitive — manual tolower compare 
bool Validator::strEqInsensitive(const char* a, const char* b)
{
    if (!a || !b) return false;
    int i = 0;
    while (a[i] && b[i])
    {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return false;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}