#ifndef BILL_H
#define BILL_H

// ============================================================
// Bill.h
// ============================================================
#include <iostream>

class Bill
{
private:
    int   id;
    int   patientId;
    int   appointmentId;
    float amount;
    char  status[15];   // unpaid / paid / cancelled
    char  date[15];     // DD-MM-YYYY

public:
    Bill();
    Bill(int id, int patientId, int appointmentId,
        float amount, const char* status, const char* date);

    // Getters
    int         getId()            const;
    int         getPatientId()     const;
    int         getAppointmentId() const;
    float       getAmount()        const;
    const char* getStatus()        const;
    const char* getDate()          const;

    // Setters
    void setId(int id);
    void setStatus(const char* status);
    void setAmount(float amount);
    void setPatientId(int pid);
    void setAppointmentId(int aid);
    void setDate(const char* date);

    friend std::ostream& operator<<(std::ostream& os, const Bill& b);


};

#endif // BILL_H
