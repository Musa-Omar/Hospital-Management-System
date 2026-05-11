#define _CRT_SECURE_NO_WARNINGS
#include "GUI.h"
#include "Storage.h"
#include "FileHandler.h"
#include "HospitalException.h"

Storage<Patient>      patients;
Storage<Doctor>       doctors;
Storage<Appointment>  appointments;
Storage<Bill>         bills;
Storage<Prescription> prescriptions;
Admin                 adminUser;

void loadAllData()
{
    try { FileHandler::loadPatients(patients); }
    catch (...) {}
    try { FileHandler::loadDoctors(doctors); }
    catch (...) {}
    try { FileHandler::loadAppointments(appointments); }
    catch (...) {}
    try { FileHandler::loadBills(bills); }
    catch (...) {}
    try { FileHandler::loadPrescriptions(prescriptions); }
    catch (...) {}
    try { FileHandler::loadAdmin(adminUser); }
    catch (...) {}
}

int main()
{
    loadAllData();
    MediCoreGUI gui(patients, doctors, appointments,
        bills, prescriptions, adminUser);
    gui.run();
    return 0;
}