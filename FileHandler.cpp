// ============================================================
// FileHandler.cpp — All file I/O in one place
// ============================================================
#define _CRT_SECURE_NO_WARNINGS
#include "FileHandler.h"
#include "HospitalException.h"
#include "Validator.h"
#include <cstdio>
#include <ctime>

// --- File path constants --------------------------------
const char* FileHandler::PATIENTS_FILE = "data/patients.txt";
const char* FileHandler::DOCTORS_FILE = "data/doctors.txt";
const char* FileHandler::APPOINTMENTS_FILE = "data/appointments.txt";
const char* FileHandler::BILLS_FILE = "data/bills.txt";
const char* FileHandler::PRESCRIPTIONS_FILE = "data/prescriptions.txt";
const char* FileHandler::ADMIN_FILE = "data/admin.txt";
const char* FileHandler::SECURITY_LOG_FILE = "data/security_log.txt";
const char* FileHandler::DISCHARGED_FILE = "data/discharged.txt";

// -- parseLine: split CSV line into tokens -------------------
// Returns count of tokens. Each token stored in tokens[i].
int FileHandler::parseLine(const char* line, char tokens[][600], int maxTokens)
{
    int  tIdx = 0;  // token index
    int  cIdx = 0;  // char index within current token
    int  i = 0;

    while (line[i] != '\0' && line[i] != '\n' && line[i] != '\r')
    {
        if (line[i] == ',')
        {
            tokens[tIdx][cIdx] = '\0';
            tIdx++;
            cIdx = 0;
            if (tIdx >= maxTokens) break;
        }
        else
        {
            if (cIdx < 599) tokens[tIdx][cIdx++] = line[i];
        }
        i++;
    }
    // last token
    tokens[tIdx][cIdx] = '\0';
    if (cIdx > 0 || tIdx > 0) tIdx++;
    return tIdx;
}

// -- loadPatients --------------------------------------
void FileHandler::loadPatients(Storage<Patient>& storage)
{
    FILE* f = fopen(PATIENTS_FILE, "r");
    if (!f) throw FileNotFoundException(PATIENTS_FILE);

    char line[1024];
    while (fgets(line, sizeof(line), f))
    {
        char tok[7][600];
        int n = parseLine(line, tok, 7);
        if (n < 7) continue;

        int   id = Validator::toInt(tok[0]);
        int   age = Validator::toInt(tok[2]);
        float balance = Validator::toFloat(tok[6]);

        Patient p(id, tok[1], age, tok[3], tok[4], tok[5], balance);
        storage.add(p);
    }
    fclose(f);
}

// -- loadDoctors ------------------------------------------
void FileHandler::loadDoctors(Storage<Doctor>& storage)
{
    FILE* f = fopen(DOCTORS_FILE, "r");
    if (!f) throw FileNotFoundException(DOCTORS_FILE);

    char line[512];
    while (fgets(line, sizeof(line), f))
    {
        char tok[6][600];
        int n = parseLine(line, tok, 6);
        if (n < 6) continue;

        int   id = Validator::toInt(tok[0]);
        float fee = Validator::toFloat(tok[5]);

        Doctor d(id, tok[1], tok[2], tok[3], tok[4], fee);
        storage.add(d);
    }
    fclose(f);
}

// -- loadAppointments --------------------------------------------
void FileHandler::loadAppointments(Storage<Appointment>& storage)
{
    FILE* f = fopen(APPOINTMENTS_FILE, "r");
    if (!f) throw FileNotFoundException(APPOINTMENTS_FILE);

    char line[256];
    while (fgets(line, sizeof(line), f))
    {
        char tok[6][600];
        int n = parseLine(line, tok, 6);
        if (n < 6) continue;

        int id = Validator::toInt(tok[0]);
        int patientId = Validator::toInt(tok[1]);
        int doctorId = Validator::toInt(tok[2]);

        Appointment a(id, patientId, doctorId, tok[3], tok[4], tok[5]);
        storage.add(a);
    }
    fclose(f);
}

// -- loadBills ----------------------------------------------
void FileHandler::loadBills(Storage<Bill>& storage)
{
    FILE* f = fopen(BILLS_FILE, "r");
    if (!f) throw FileNotFoundException(BILLS_FILE);

    char line[256];
    while (fgets(line, sizeof(line), f))
    {
        char tok[6][600];
        int n = parseLine(line, tok, 6);
        if (n < 6) continue;

        int   id = Validator::toInt(tok[0]);
        int   pid = Validator::toInt(tok[1]);
        int   aid = Validator::toInt(tok[2]);
        float amount = Validator::toFloat(tok[3]);

        Bill b(id, pid, aid, amount, tok[4], tok[5]);
        storage.add(b);
    }
    fclose(f);
}

// -- loadPrescriptions -----------------------------------------------
void FileHandler::loadPrescriptions(Storage<Prescription>& storage)
{
    FILE* f = fopen(PRESCRIPTIONS_FILE, "r");
    if (!f) throw FileNotFoundException(PRESCRIPTIONS_FILE);

    char line[1200];
    while (fgets(line, sizeof(line), f))
    {
        char tok[7][600];
        int n = parseLine(line, tok, 7);
        if (n < 7) continue;

        int id = Validator::toInt(tok[0]);
        int apId = Validator::toInt(tok[1]);
        int patId = Validator::toInt(tok[2]);
        int docId = Validator::toInt(tok[3]);

        Prescription p(id, apId, patId, docId, tok[4], tok[5], tok[6]);
        storage.add(p);
    }
    fclose(f);
}

// -- loadAdmin -----------------------------------------
bool FileHandler::loadAdmin(Admin& admin)
{
    FILE* f = fopen(ADMIN_FILE, "r");
    if (!f) return false;

    char line[256];
    if (fgets(line, sizeof(line), f))
    {
        char tok[3][600];
        int n = parseLine(line, tok, 3);
        if (n >= 3)
        {
            int id = Validator::toInt(tok[0]);
            admin = Admin(id, tok[1], tok[2]);
            fclose(f);
            return true;
        }
    }
    fclose(f);
    return false;
}

// -- appendPatient -------------------------------------------
void FileHandler::appendPatient(const Patient& p)
{
    FILE* f = fopen(PATIENTS_FILE, "a");
    if (!f) return;
    fprintf(f, "%d,%s,%d,%s,%s,%s,%.2f\n",
        p.getId(), p.getName(), p.getAge(), p.getGender(),
        p.getContact(), p.getPassword(), p.getBalance());
    fclose(f);
}

// -- appendDoctor ------------------------------------------------
void FileHandler::appendDoctor(const Doctor& d)
{
    FILE* f = fopen(DOCTORS_FILE, "a");
    if (!f) return;
    fprintf(f, "%d,%s,%s,%s,%s,%.2f\n",
        d.getId(), d.getName(), d.getSpecialization(),
        d.getContact(), d.getPassword(), d.getFee());
    fclose(f);
}

// -- appendAppointment ---------------------------------------------
void FileHandler::appendAppointment(const Appointment& a)
{
    FILE* f = fopen(APPOINTMENTS_FILE, "a");
    if (!f) return;
    fprintf(f, "%d,%d,%d,%s,%s,%s\n",
        a.getId(), a.getPatientId(), a.getDoctorId(),
        a.getDate(), a.getTimeSlot(), a.getStatus());
    fclose(f);
}

// -- appendBill-------------------------------------------------------
void FileHandler::appendBill(const Bill& b)
{
    FILE* f = fopen(BILLS_FILE, "a");
    if (!f) return;
    fprintf(f, "%d,%d,%d,%.2f,%s,%s\n",
        b.getId(), b.getPatientId(), b.getAppointmentId(),
        b.getAmount(), b.getStatus(), b.getDate());
    fclose(f);
}

// -- appendPrescription ---------------------------------------------
void FileHandler::appendPrescription(const Prescription& p)
{
    FILE* f = fopen(PRESCRIPTIONS_FILE, "a");
    if (!f) return;
    fprintf(f, "%d,%d,%d,%d,%s,%s,%s\n",
        p.getId(), p.getAppointmentId(), p.getPatientId(),
        p.getDoctorId(), p.getDate(), p.getMedicines(), p.getNotes());
    fclose(f);
}

// -- writePatients ---------------------------------------------------
void FileHandler::writePatients(const Storage<Patient>& storage)
{
    FILE* f = fopen(PATIENTS_FILE, "w");
    if (!f) return;
    for (int i = 0; i < storage.size(); i++)
    {
        const Patient& p = storage.get(i);
        fprintf(f, "%d,%s,%d,%s,%s,%s,%.2f\n",
            p.getId(), p.getName(), p.getAge(), p.getGender(),
            p.getContact(), p.getPassword(), p.getBalance());
    }
    fclose(f);
}

// --- writeDoctors ----------------------------------------------
void FileHandler::writeDoctors(const Storage<Doctor>& storage)
{
    FILE* f = fopen(DOCTORS_FILE, "w");
    if (!f) return;
    for (int i = 0; i < storage.size(); i++)
    {
        const Doctor& d = storage.get(i);
        fprintf(f, "%d,%s,%s,%s,%s,%.2f\n",
            d.getId(), d.getName(), d.getSpecialization(),
            d.getContact(), d.getPassword(), d.getFee());
    }
    fclose(f);
}

// -- writeAppointments ----------------------------------------------
void FileHandler::writeAppointments(const Storage<Appointment>& storage)
{
    FILE* f = fopen(APPOINTMENTS_FILE, "w");
    if (!f) return;
    for (int i = 0; i < storage.size(); i++)
    {
        const Appointment& a = storage.get(i);
        fprintf(f, "%d,%d,%d,%s,%s,%s\n",
            a.getId(), a.getPatientId(), a.getDoctorId(),
            a.getDate(), a.getTimeSlot(), a.getStatus());
    }
    fclose(f);
}

// -- writeBills -------------------------------------------------
void FileHandler::writeBills(const Storage<Bill>& storage)
{
    FILE* f = fopen(BILLS_FILE, "w");
    if (!f) return;
    for (int i = 0; i < storage.size(); i++)
    {
        const Bill& b = storage.get(i);
        fprintf(f, "%d,%d,%d,%.2f,%s,%s\n",
            b.getId(), b.getPatientId(), b.getAppointmentId(),
            b.getAmount(), b.getStatus(), b.getDate());
    }
    fclose(f);
}

// --- writePrescriptions ------------------------------------------
void FileHandler::writePrescriptions(const Storage<Prescription>& storage)
{
    FILE* f = fopen(PRESCRIPTIONS_FILE, "w");
    if (!f) return;
    for (int i = 0; i < storage.size(); i++)
    {
        const Prescription& p = storage.get(i);
        fprintf(f, "%d,%d,%d,%d,%s,%s,%s\n",
            p.getId(), p.getAppointmentId(), p.getPatientId(),
            p.getDoctorId(), p.getDate(), p.getMedicines(), p.getNotes());
    }
    fclose(f);
}

// --- updatePatient / Doctor / etc. — alias to writeXxx ----------
void FileHandler::updatePatient(const Storage<Patient>& s) { writePatients(s); }
void FileHandler::updateDoctor(const Storage<Doctor>& s) { writeDoctors(s); }
void FileHandler::updateAppointment(const Storage<Appointment>& s) { writeAppointments(s); }
void FileHandler::updateBill(const Storage<Bill>& s) { writeBills(s); }
void FileHandler::updatePrescription(const Storage<Prescription>& s) { writePrescriptions(s); }

// -- logSecurityEvent --------------------------------------------
void FileHandler::logSecurityEvent(const char* role,
    const char* enteredId,
    const char* result)
{
    FILE* f = fopen(SECURITY_LOG_FILE, "a");
    if (!f) return;

    // Get current timestamp
    time_t now = time(nullptr);
    char   buf[30];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M:%S", localtime(&now));

    fprintf(f, "%s,%s,%s,%s\n", buf, role, enteredId, result);
    fclose(f);
}

// -- printSecurityLog ------------------------------------------
void FileHandler::printSecurityLog()
{
    FILE* f = fopen(SECURITY_LOG_FILE, "r");
    if (!f) { printf("No security events logged.\n"); return; }

    char line[256];
    bool empty = true;
    while (fgets(line, sizeof(line), f))
    {
        printf("%s", line);
        empty = false;
    }
    if (empty) printf("No security events logged.\n");
    fclose(f);
}

// --- archivePatient ----------------------------------------
void FileHandler::archivePatient(const Patient& p,
    const Storage<Appointment>& appts,
    const Storage<Bill>& bills,
    const Storage<Prescription>& prescs)
{
    FILE* f = fopen(DISCHARGED_FILE, "a");
    if (!f) return;

    // Write patient record
    fprintf(f, "%d,%s,%d,%s,%s,%s,%.2f\n",
        p.getId(), p.getName(), p.getAge(), p.getGender(),
        p.getContact(), p.getPassword(), p.getBalance());

    // Write appointments
    for (int i = 0; i < appts.size(); i++)
    {
        const Appointment& a = appts.get(i);
        if (a.getPatientId() == p.getId())
            fprintf(f, "%d,%d,%d,%s,%s,%s\n",
                a.getId(), a.getPatientId(), a.getDoctorId(),
                a.getDate(), a.getTimeSlot(), a.getStatus());
    }

    // Write bills
    for (int i = 0; i < bills.size(); i++)
    {
        const Bill& b = bills.get(i);
        if (b.getPatientId() == p.getId())
            fprintf(f, "%d,%d,%d,%.2f,%s,%s\n",
                b.getId(), b.getPatientId(), b.getAppointmentId(),
                b.getAmount(), b.getStatus(), b.getDate());
    }

    // Write prescriptions
    for (int i = 0; i < prescs.size(); i++)
    {
        const Prescription& pr = prescs.get(i);
        if (pr.getPatientId() == p.getId())
            fprintf(f, "%d,%d,%d,%d,%s,%s,%s\n",
                pr.getId(), pr.getAppointmentId(), pr.getPatientId(),
                pr.getDoctorId(), pr.getDate(),
                pr.getMedicines(), pr.getNotes());
    }

    fclose(f);
}