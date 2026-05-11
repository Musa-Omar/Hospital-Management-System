// ============================================================
// Appointment.cpp
// ============================================================
#include "Appointment.h"
#include <iostream>
using namespace std;

static void copyField(char* dest, const char* src, int maxLen)
{
    if (!src) { dest[0] = '\0'; return; }
    int i = 0;
    while (i < maxLen - 1 && src[i]) { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

// Manual char comparison helper (local)
static bool charEq(const char* a, const char* b)
{
    int i = 0;
    while (a[i] && b[i] && a[i] == b[i]) i++;
    return a[i] == b[i];
}

Appointment::Appointment()
    : id(0), patientId(0), doctorId(0)
{
    date[0] = timeSlot[0] = status[0] = '\0';
}

Appointment::Appointment(int id, int patientId, int doctorId,
    const char* date, const char* timeSlot,
    const char* status)
{
    this->id = id;
    this->patientId = patientId;
    this->doctorId = doctorId;
    copyField(this->date, date, 15);
    copyField(this->timeSlot, timeSlot, 10);
    copyField(this->status, status, 15);
}

//  Getters 
int         Appointment::getId()        const { return id; }
int         Appointment::getPatientId() const { return patientId; }
int         Appointment::getDoctorId()  const { return doctorId; }
const char* Appointment::getDate()      const { return date; }
const char* Appointment::getTimeSlot()  const { return timeSlot; }
const char* Appointment::getStatus()    const { return status; }

//  Setters 
void Appointment::setId(int i) { id = i; }
void Appointment::setStatus(const char* s) { copyField(status, s, 15); }
void Appointment::setDate(const char* d) { copyField(date, d, 15); }
void Appointment::setTimeSlot(const char* t) { copyField(timeSlot, t, 10); }
void Appointment::setPatientId(int pid) { patientId = pid; }
void Appointment::setDoctorId(int did) { doctorId = did; }

//  Operator == — scheduling conflict 
// Two appointments conflict if: same doctor, same date, same time slot,
// and neither is cancelled.
bool Appointment::operator==(const Appointment& other) const
{
    if (doctorId != other.doctorId)          return false;
    if (!charEq(date, other.date))           return false;
    if (!charEq(timeSlot, other.timeSlot))   return false;
    if (charEq(status, "cancelled"))         return false;
    if (charEq(other.status, "cancelled"))   return false;
    return true;
}

//  Operator << 
ostream& operator<<(ostream& os, const Appointment& a)
{
    os << "Appointment ID: " << a.id
        << " | Patient ID: " << a.patientId
        << " | Doctor ID: " << a.doctorId
        << " | Date: " << a.date
        << " | Slot: " << a.timeSlot
        << " | Status: " << a.status;
    return os;
}