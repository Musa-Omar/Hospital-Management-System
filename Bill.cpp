// ============================================================
// Bill.cpp
// ============================================================
#include "Bill.h"
#include <iostream>
using namespace std;

static void copyField(char* dest, const char* src, int maxLen) 
{
    if (!src) { dest[0] = '\0'; return; }
    int i = 0;
    while (i < maxLen - 1 && src[i]) { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

Bill::Bill()
    : id(0), patientId(0), appointmentId(0), amount(0.0f)
{
    status[0] = date[0] = '\0';
}

Bill::Bill(int id, int patientId, int appointmentId,
    float amount, const char* status, const char* date)
    : id(id), patientId(patientId), appointmentId(appointmentId), amount(amount)
{
    copyField(this->status, status, 15);
    copyField(this->date, date, 15);
}

int         Bill::getId()            const { return id; }
int         Bill::getPatientId()     const { return patientId; }
int         Bill::getAppointmentId() const { return appointmentId; }
float       Bill::getAmount()        const { return amount; }
const char* Bill::getStatus()        const { return status; }
const char* Bill::getDate()          const { return date; }

void Bill::setId(int i) { id = i; }
void Bill::setStatus(const char* s) { copyField(status, s, 15); }
void Bill::setAmount(float a) { amount = a; }
void Bill::setPatientId(int pid) { patientId = pid; }
void Bill::setAppointmentId(int aid) { appointmentId = aid; }
void Bill::setDate(const char* d) { copyField(date, d, 15); }

ostream& operator<<(ostream& os, const Bill& b)
{
    os << "Bill ID: " << b.id
        << " | Patient ID: " << b.patientId
        << " | Appt ID: " << b.appointmentId
        << " | Amount: PKR " << b.amount
        << " | Status: " << b.status
        << " | Date: " << b.date;
    return os;
}
