#ifndef APPOINTMENT_H
#define APPOINTMENT_H

// ============================================================
// Appointment.h
// ============================================================
#include <iostream>
using namespace std;

class Appointment
{
private:
    int  id;
    int  patientId;
    int  doctorId;
    char date[15];       // DD-MM-YYYY
    char timeSlot[10];   // HH:MM
    char status[15];     // pending / completed / cancelled / no-show

public:
    Appointment();
    Appointment(int id, int patientId, int doctorId,
        const char* date, const char* timeSlot,
        const char* status);

    // Getters
    int         getId()        const;
    int         getPatientId() const;
    int         getDoctorId()  const;
    const char* getDate()      const;
    const char* getTimeSlot()  const;
    const char* getStatus()    const;

    // Setters
    void setId(int id);
    void setStatus(const char* status);
    void setDate(const char* date);
    void setTimeSlot(const char* slot);
    void setPatientId(int pid);
    void setDoctorId(int did);

    // Overloaded operators
    // == detects scheduling conflict (same doctor, same date, same slot, neither cancelled)
    bool operator==(const Appointment& other) const;

    // << formatted console output
    friend ostream& operator<<(ostream& os, const Appointment& a);


};

#endif // APPOINTMENT_H
