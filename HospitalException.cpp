// ============================================================
// HospitalException.cpp
// ============================================================
#define _CRT_SECURE_NO_WARNINGS
#include "HospitalException.h"
#include <cstdio>   // sprintf

//  internal helper
void HospitalException::copyMsg(const char* src)
{
    if (!src) { message[0] = '\0'; return; }
    int i = 0;
    while (i < 199 && src[i] != '\0') { message[i] = src[i]; i++; }
    message[i] = '\0';
}

//  Base 
HospitalException::HospitalException() { message[0] = '\0'; }
HospitalException::HospitalException(const char* m) { copyMsg(m); }
const char* HospitalException::what() const { return message; }

//  FileNotFoundException
FileNotFoundException::FileNotFoundException(const char* filename)
{
    char buf[200];
    // Build message manually
    const char* prefix = "File not found: ";
    int i = 0, j = 0;
    while (i < 199 && prefix[i]) { buf[i] = prefix[i]; i++; }
    while (i < 199 && filename[j]) { buf[i++] = filename[j++]; }
    buf[i] = '\0';
    copyMsg(buf);
}

//  InsufficientFundsException 
InsufficientFundsException::InsufficientFundsException(float required, float available)
{
    char buf[200];
    sprintf(buf,
        "Insufficient funds. Required: PKR %.2f | Available: PKR %.2f",
        required, available);
    copyMsg(buf);
}

//  InvalidInputException 
InvalidInputException::InvalidInputException(const char* detail)
{
    char buf[200];
    const char* prefix = "Invalid input: ";
    int i = 0, j = 0;
    while (i < 199 && prefix[i]) { buf[i] = prefix[i]; i++; }
    while (i < 199 && detail[j]) { buf[i++] = detail[j++]; }
    buf[i] = '\0';
    copyMsg(buf);
}

//  SlotUnavailableException 
SlotUnavailableException::SlotUnavailableException(const char* date, const char* slot)
{
    char buf[200];
    sprintf(buf, "Slot %s on %s is already booked.", slot, date);
    copyMsg(buf);
}