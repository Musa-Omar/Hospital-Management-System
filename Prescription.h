#ifndef PRESCRIPTION_H
#define PRESCRIPTION_H

// ============================================================
// Prescription.h
// ============================================================
#include <iostream>
using namespace std;

class Prescription
{
private:
    int  id;
    int  appointmentId;
    int  patientId;
    int  doctorId;
    char date[15];
    char medicines[500];
    char notes[300];

public:
    Prescription();
    Prescription(int id, int appointmentId, int patientId, int doctorId,
        const char* date, const char* medicines, const char* notes);

    // Getters
    int         getId()            const;
    int         getAppointmentId() const;
    int         getPatientId()     const;
    int         getDoctorId()      const;
    const char* getDate()          const;
    const char* getMedicines()     const;
    const char* getNotes()         const;

    // Setters
    void setId(int id);
    void setAppointmentId(int aid);
    void setPatientId(int pid);
    void setDoctorId(int did);
    void setDate(const char* date);
    void setMedicines(const char* medicines);
    void setNotes(const char* notes);

    friend ostream& operator<<(ostream& os, const Prescription& p);


};

#endif // PRESCRIPTION_H
