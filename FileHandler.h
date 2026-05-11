#ifndef FILEHANDLER_H
#define FILEHANDLER_H

// ============================================================
// FileHandler.h — ONLY class permitted to perform file I/O
// ============================================================
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"

class FileHandler
{
public:
    //  Load all records into Storage containers
    static void loadPatients(Storage<Patient>& storage);
    static void loadDoctors(Storage<Doctor>& storage);
    static void loadAppointments(Storage<Appointment>& storage);
    static void loadBills(Storage<Bill>& storage);
    static void loadPrescriptions(Storage<Prescription>& storage);
    static bool loadAdmin(Admin& admin);   // single admin record

    //  Append a new record 
    static void appendPatient(const Patient& p);
    static void appendDoctor(const Doctor& d);
    static void appendAppointment(const Appointment& a);
    static void appendBill(const Bill& b);
    static void appendPrescription(const Prescription& p);

    //  Update a record by ID (rewrites entire file) 
    static void updatePatient(const Storage<Patient>& storage);
    static void updateDoctor(const Storage<Doctor>& storage);
    static void updateAppointment(const Storage<Appointment>& storage);
    static void updateBill(const Storage<Bill>& storage);
    static void updatePrescription(const Storage<Prescription>& storage);

    //  Delete a record by ID (rewrites entire file) 
    // Convenience: calls updateXxx after removing from storage externally
    // These helpers write the storage state to file
    static void writePatients(const Storage<Patient>& storage);
    static void writeDoctors(const Storage<Doctor>& storage);
    static void writeAppointments(const Storage<Appointment>& storage);
    static void writeBills(const Storage<Bill>& storage);
    static void writePrescriptions(const Storage<Prescription>& storage);

    //  Security log
    static void logSecurityEvent(const char* role, const char* enteredId,
        const char* result);

    //  Discharged patients archive
    static void archivePatient(const Patient& p,
        const Storage<Appointment>& appts,
        const Storage<Bill>& bills,
        const Storage<Prescription>& prescs);

    //  Read security log into a char buffer 
    static void printSecurityLog();

private:
    // File paths
    static const char* PATIENTS_FILE;
    static const char* DOCTORS_FILE;
    static const char* APPOINTMENTS_FILE;
    static const char* BILLS_FILE;
    static const char* PRESCRIPTIONS_FILE;
    static const char* ADMIN_FILE;
    static const char* SECURITY_LOG_FILE;
    static const char* DISCHARGED_FILE;

    // Internal: parse a single CSV line into tokens
    // Returns number of tokens found (max maxTokens)
    static int parseLine(const char* line, char tokens[][600], int maxTokens);

    FileHandler() {} // static-only
};

#endif // FILEHANDLER_H