#ifndef HOSPITALEXCEPTION_H
#define HOSPITALEXCEPTION_H

// ============================================================
// HospitalException.h — Base and derived exception classes
// ============================================================

//  Base 
class HospitalException
{
protected:
    char message[200];

    // Internal helper: manual char copy (no std::string)
    void copyMsg(const char* src);

public:
    HospitalException();
    HospitalException(const char* msg);
    virtual ~HospitalException() {}

    virtual const char* what() const;
};

//  Derived Exceptions 

class FileNotFoundException : public HospitalException
{
public:
    FileNotFoundException(const char* filename);
};

class InsufficientFundsException : public HospitalException
{
public:
    InsufficientFundsException(float required, float available);
};

class InvalidInputException : public HospitalException
{
public:
    InvalidInputException(const char* detail);
};

class SlotUnavailableException : public HospitalException
{
public:
    SlotUnavailableException(const char* date, const char* slot);
};

#endif // HOSPITALEXCEPTION_H
