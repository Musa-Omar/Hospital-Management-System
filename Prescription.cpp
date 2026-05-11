// ============================================================
// Prescription.cpp
// ============================================================
#include "Prescription.h"
#include <iostream>

static void copyField(char* dest, const char* src, int maxLen) 
{
    if (!src) { dest[0] = '\0'; return; }
    int i = 0;
    while (i < maxLen - 1 && src[i]) { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

Prescription::Prescription()
    : id(0), appointmentId(0), patientId(0), doctorId(0)
{
    date[0] = medicines[0] = notes[0] = '\0';
}

Prescription::Prescription(int id, int appointmentId, int patientId, int doctorId,
    const char* date, const char* medicines, const char* notes)
    : id(id), appointmentId(appointmentId), patientId(patientId), doctorId(doctorId)
{
    copyField(this->date, date, 15);
    copyField(this->medicines, medicines, 500);
    copyField(this->notes, notes, 300);
}

int         Prescription::getId()            const { return id; }
int         Prescription::getAppointmentId() const { return appointmentId; }
int         Prescription::getPatientId()     const { return patientId; }
int         Prescription::getDoctorId()      const { return doctorId; }
const char* Prescription::getDate()          const { return date; }
const char* Prescription::getMedicines()     const { return medicines; }
const char* Prescription::getNotes()         const { return notes; }

void Prescription::setId(int i) { id = i; }
void Prescription::setAppointmentId(int aid) { appointmentId = aid; }
void Prescription::setPatientId(int pid) { patientId = pid; }
void Prescription::setDoctorId(int did) { doctorId = did; }
void Prescription::setDate(const char* d) { copyField(date, d, 15); }
void Prescription::setMedicines(const char* m) { copyField(medicines, m, 500); }
void Prescription::setNotes(const char* n) { copyField(notes, n, 300); }

std::ostream& operator<<(std::ostream& os, const Prescription& p)
{
    os << "Prescription ID: " << p.id
        << " | Appt ID: " << p.appointmentId
        << " | Date: " << p.date
        << "\n  Medicines: " << p.medicines
        << "\n  Notes: " << p.notes;
    return os;
}