// ============================================================
// GUI.h — SFML GUI for MediCore Hospital Management System
// ============================================================

#ifndef GUI_H
#define GUI_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Storage.h"
#include "FileHandler.h"
#include "Validator.h"
#include "HospitalException.h"

namespace MediColor
{
    const sf::Color BG = sf::Color(240, 245, 255);   // light blue-white
    const sf::Color PRIMARY = sf::Color(30, 100, 180);   // deep blue
    const sf::Color PRIMARY_HOV = sf::Color(20, 80, 150);   // darker blue hover
    const sf::Color SECONDARY = sf::Color(255, 255, 255);   // white
    const sf::Color ACCENT = sf::Color(0, 180, 140);   // teal accent
    const sf::Color ACCENT_HOV = sf::Color(0, 150, 110);   // teal hover
    const sf::Color TEXT_DARK = sf::Color(20, 30, 60);    // dark navy text
    const sf::Color TEXT_LIGHT = sf::Color(255, 255, 255);   // white text
    const sf::Color TEXT_GRAY = sf::Color(120, 130, 150);   // gray text
    const sf::Color ERROR_RED = sf::Color(200, 50, 50);    // error messages
    const sf::Color SUCCESS_GRN = sf::Color(30, 160, 80);    // success messages
    const sf::Color CARD_BG = sf::Color(255, 255, 255);   // card background
    const sf::Color BORDER = sf::Color(200, 215, 235);   // border color
    const sf::Color INPUT_BG = sf::Color(248, 250, 255);   // input background
    const sf::Color HEADER_BG = sf::Color(25, 80, 160);   // header background
    const sf::Color ROW_ALT = sf::Color(235, 242, 255);   // alternate row
}

struct Button
{
    sf::RectangleShape shape;
    sf::Text           label;
    sf::Color          normalColor;
    sf::Color          hoverColor;
    bool               hovered;

    Button() : hovered(false) {}

    void setup(float x, float y, float w, float h,
        const std::string& text, sf::Font& font,
        sf::Color normal, sf::Color hover,
        unsigned int fontSize = 16)
    {
        normalColor = normal;
        hoverColor = hover;
        shape.setPosition(x, y);
        shape.setSize(sf::Vector2f(w, h));
        shape.setFillColor(normal);
        shape.setOutlineThickness(0);

        label.setFont(font);
        label.setString(text);
        label.setCharacterSize(fontSize);
        label.setFillColor(MediColor::TEXT_LIGHT);

        // Center text in button
        sf::FloatRect tb = label.getLocalBounds();
        label.setPosition(x + (w - tb.width) / 2 - tb.left,
            y + (h - tb.height) / 2 - tb.top);
    }

    void update(sf::Vector2f mousePos)
    {
        hovered = shape.getGlobalBounds().contains(mousePos);
        shape.setFillColor(hovered ? hoverColor : normalColor);
    }

    bool isClicked(sf::Vector2f mousePos, sf::Event& event)
    {
        return event.type == sf::Event::MouseButtonReleased &&
            event.mouseButton.button == sf::Mouse::Left &&
            shape.getGlobalBounds().contains(mousePos);
    }

    void draw(sf::RenderWindow& win)
    {
        win.draw(shape);
        win.draw(label);
    }
};

struct InputBox
{
    sf::RectangleShape box;
    sf::Text           text;
    sf::Text           placeholder;
    std::string        content;
    bool               active;
    bool               isPassword;

    InputBox() : active(false), isPassword(false) {}

    void setup(float x, float y, float w, float h,
        const std::string& hint, sf::Font& font,
        bool password = false)
    {
        isPassword = password;
        box.setPosition(x, y);
        box.setSize(sf::Vector2f(w, h));
        box.setFillColor(MediColor::INPUT_BG);
        box.setOutlineThickness(2);
        box.setOutlineColor(MediColor::BORDER);

        text.setFont(font);
        text.setCharacterSize(15);
        text.setFillColor(MediColor::TEXT_DARK);
        text.setPosition(x + 12, y + (h - 20) / 2);

        placeholder.setFont(font);
        placeholder.setString(hint);
        placeholder.setCharacterSize(15);
        placeholder.setFillColor(MediColor::TEXT_GRAY);
        placeholder.setPosition(x + 12, y + (h - 20) / 2);
    }

    void handleEvent(sf::Event& event)
    {
        if (event.type == sf::Event::TextEntered && active)
        {
            if (event.text.unicode == 8) // backspace
            {
                if (!content.empty()) content.pop_back();
            }
            else if (event.text.unicode < 128 && event.text.unicode >= 32)
            {
                if (content.size() < 50)
                    content += static_cast<char>(event.text.unicode);
            }
            text.setString(isPassword ? std::string(content.size(), '*') : content);
        }
    }

    void handleClick(sf::Vector2f mousePos)
    {
        active = box.getGlobalBounds().contains(mousePos);
        box.setOutlineColor(active ? MediColor::PRIMARY : MediColor::BORDER);
    }

    void clear()
    {
        content.clear();
        text.setString("");
    }

    void draw(sf::RenderWindow& win)
    {
        win.draw(box);
        if (content.empty() && !active)
            win.draw(placeholder);
        else
            win.draw(text);
    }
};

class MediCoreGUI
{
private:
    sf::RenderWindow window;
    sf::Font         font;

    // Storages (shared with console)
    Storage<Patient>& patients;
    Storage<Doctor>& doctors;
    Storage<Appointment>& appointments;
    Storage<Bill>& bills;
    Storage<Prescription>& prescriptions;
    Admin& adminUser;

    // Current logged in user
    Patient* currentPatient;
    Doctor* currentDoctor;
    bool     adminLoggedIn;

    // Screens
    enum Screen {
        SCREEN_MAIN_MENU,
        SCREEN_PATIENT_LOGIN,
        SCREEN_DOCTOR_LOGIN,
        SCREEN_ADMIN_LOGIN,
        SCREEN_PATIENT_MENU,
        SCREEN_DOCTOR_MENU,
        SCREEN_ADMIN_MENU,
        SCREEN_BOOK_APPOINTMENT,
        SCREEN_VIEW_APPOINTMENTS,
        SCREEN_VIEW_BILLS,
        SCREEN_VIEW_RECORDS,
        SCREEN_TOPUP,
        SCREEN_CANCEL_APPOINTMENT,
        SCREEN_PAY_BILL,
        SCREEN_DOCTOR_TODAY,
        SCREEN_WRITE_PRESCRIPTION,
        SCREEN_ADMIN_VIEW_PATIENTS,
        SCREEN_ADMIN_VIEW_DOCTORS,
        SCREEN_ADMIN_VIEW_APPOINTMENTS,
        SCREEN_ADMIN_ADD_DOCTOR,
        SCREEN_ADMIN_UNPAID_BILLS,
        SCREEN_ADMIN_DAILY_REPORT,
        SCREEN_ADMIN_SECURITY_LOG,
        SCREEN_MESSAGE
    };

    Screen currentScreen;

    // Message screen
    std::string messageText;
    sf::Color   messageColor;
    Screen      messageReturnScreen;

    // Login attempts
    int loginAttempts;

    // Scrolling
    float scrollOffset;

    // Input boxes
    InputBox inputId;
    InputBox inputPass;
    InputBox inputSearch;
    InputBox inputAmount;
    InputBox inputDate;
    InputBox inputSlot;
    InputBox inputMedicines;
    InputBox inputNotes;
    InputBox inputDocName;
    InputBox inputDocSpec;
    InputBox inputDocContact;
    InputBox inputDocPass;
    InputBox inputDocFee;

    // Buttons
    Button btnPatient, btnDoctor, btnAdmin, btnExit;
    Button btnLogin, btnBack;
    Button btnBook, btnCancel, btnViewAppts, btnViewRecords;
    Button btnViewBills, btnPayBill, btnTopUp, btnLogout;
    Button btnToday, btnComplete, btnNoShow, btnWritePresc;
    Button btnViewHistory;
    Button btnAddDoc, btnRemoveDoc, btnViewPatients, btnViewDoctors;
    Button btnViewAllAppts, btnUnpaidBills, btnDischarge;
    Button btnSecLog, btnDailyReport, btnAdminLogout;
    Button btnConfirm;

    // Selected IDs for operations
    int selectedDoctorId;
    int selectedAppointmentId;
    int selectedBillId;
    std::string selectedDate;
    std::string selectedSlot;

    // Table data for display
    std::vector<std::string> tableRows;
    std::string              tableTitle;
    std::vector<std::string> tableHeaders;

    // Error / info message
    std::string statusMessage;
    sf::Color   statusColor;

    // Login field for add doctor
    int addDoctorStep;

public:
    MediCoreGUI(Storage<Patient>& p, Storage<Doctor>& d,
        Storage<Appointment>& a, Storage<Bill>& b,
        Storage<Prescription>& pr, Admin& admin)
        : window(sf::VideoMode(900, 650), "MediCore Hospital Management System",
            sf::Style::Close | sf::Style::Titlebar),
        patients(p), doctors(d), appointments(a),
        bills(b), prescriptions(pr), adminUser(admin),
        currentPatient(nullptr), currentDoctor(nullptr),
        adminLoggedIn(false), currentScreen(SCREEN_MAIN_MENU),
        loginAttempts(0), scrollOffset(0), selectedDoctorId(0),
        selectedAppointmentId(0), selectedBillId(0), addDoctorStep(0)
    {
        window.setFramerateLimit(60);
        setupFont();
        setupAllWidgets();
    }

    void run()
    {
        while (window.isOpen())
        {
            sf::Vector2f mousePos = sf::Vector2f(sf::Mouse::getPosition(window));
            sf::Event    event;

            while (window.pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                    window.close();

                handleEvent(event, mousePos);
            }

            updateHovers(mousePos);
            render();
        }
    }

private:
    bool strEq(const char* a, const char* b)
    {
        int i = 0;
        while (a[i] && b[i] && a[i] == b[i]) i++;
        return a[i] == b[i];
    }

    void getToday(char* buf)
    {
        time_t now = time(nullptr);
        tm     lt = {};
        localtime_s(&lt, &now);
        strftime(buf, 15, "%d-%m-%Y", &lt);
    }

    int dateToInt(const char* date)
    {
        int dd = (date[0] - '0') * 10 + (date[1] - '0');
        int mm = (date[3] - '0') * 10 + (date[4] - '0');
        int yyyy = (date[6] - '0') * 1000 + (date[7] - '0') * 100
            + (date[8] - '0') * 10 + (date[9] - '0');
        return yyyy * 10000 + mm * 100 + dd;
    }

    void showMessage(const std::string& msg, sf::Color color, Screen returnTo)
    {
        messageText = msg;
        messageColor = color;
        messageReturnScreen = returnTo;
        currentScreen = SCREEN_MESSAGE;
        statusMessage = "";
    }

    void setupFont()
    {
        if (!font.loadFromFile("data/Roboto-Regular.ttf"))
            font.loadFromFile("data/arial.ttf");
    }

    void drawHeader(const std::string& title, const std::string& subtitle = "")
    {
        // Header bar
        sf::RectangleShape header(sf::Vector2f(900, 80));
        header.setFillColor(MediColor::HEADER_BG);
        window.draw(header);

        // Logo circle
        sf::CircleShape logo(25);
        logo.setFillColor(MediColor::ACCENT);
        logo.setPosition(20, 15);
        window.draw(logo);

        sf::Text logoText;
        logoText.setFont(font);
        logoText.setString("M+");
        logoText.setCharacterSize(22);
        logoText.setFillColor(sf::Color::White);
        logoText.setStyle(sf::Text::Bold);
        logoText.setPosition(28, 22);
        window.draw(logoText);

        // Title
        sf::Text t;
        t.setFont(font);
        t.setString(title);
        t.setCharacterSize(22);
        t.setFillColor(sf::Color::White);
        t.setStyle(sf::Text::Bold);
        t.setPosition(80, subtitle.empty() ? 28 : 18);
        window.draw(t);

        if (!subtitle.empty())
        {
            sf::Text s;
            s.setFont(font);
            s.setString(subtitle);
            s.setCharacterSize(13);
            s.setFillColor(sf::Color(180, 210, 255));
            s.setPosition(80, 48);
            window.draw(s);
        }
    }

    void drawCard(float x, float y, float w, float h)
    {
        sf::RectangleShape card(sf::Vector2f(w, h));
        card.setPosition(x, y);
        card.setFillColor(MediColor::CARD_BG);
        card.setOutlineThickness(1);
        card.setOutlineColor(MediColor::BORDER);
        window.draw(card);
    }

    void drawLabel(const std::string& text, float x, float y,
        unsigned int size = 14,
        sf::Color color = MediColor::TEXT_DARK)
    {
        sf::Text t;
        t.setFont(font);
        t.setString(text);
        t.setCharacterSize(size);
        t.setFillColor(color);
        t.setPosition(x, y);
        window.draw(t);
    }

    void drawStatusMessage()
    {
        if (!statusMessage.empty())
        {
            sf::RectangleShape bg(sf::Vector2f(860, 35));
            bg.setPosition(20, 600);
            bg.setFillColor(statusColor == MediColor::ERROR_RED ?
                sf::Color(255, 235, 235) : sf::Color(235, 255, 245));
            bg.setOutlineThickness(1);
            bg.setOutlineColor(statusColor);
            window.draw(bg);
            drawLabel(statusMessage, 30, 608, 13, statusColor);
        }
    }

    void drawTableRow(const std::string& row, float x, float y,
        float w, bool alternate)
    {
        sf::RectangleShape bg(sf::Vector2f(w, 28));
        bg.setPosition(x, y);
        bg.setFillColor(alternate ? MediColor::ROW_ALT : MediColor::CARD_BG);
        window.draw(bg);
        drawLabel(row, x + 8, y + 6, 12, MediColor::TEXT_DARK);
    }

    void setupAllWidgets()
    {
        // Main menu buttons
        btnPatient.setup(300, 230, 300, 50, "Patient Login",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnDoctor.setup(300, 300, 300, 50, "Doctor Login",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnAdmin.setup(300, 370, 300, 50, "Admin Login",
            font, MediColor::ACCENT, MediColor::ACCENT_HOV);
        btnExit.setup(300, 440, 300, 50, "Exit",
            font, sf::Color(180, 60, 60), sf::Color(150, 40, 40));

        // Login buttons
        btnLogin.setup(300, 420, 300, 45, "Login",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV, 17);
        btnBack.setup(20, 95, 80, 30, "< Back",
            font, MediColor::TEXT_GRAY, sf::Color(100, 110, 130), 13);

        // Input boxes — login
        inputId.setup(250, 300, 400, 42, "Enter ID", font);
        inputPass.setup(250, 360, 400, 42, "Enter Password", font, true);

        // Patient menu buttons
        btnBook.setup(50, 130, 380, 45, "Book Appointment",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnCancel.setup(470, 130, 380, 45, "Cancel Appointment",
            font, sf::Color(180, 60, 60), sf::Color(150, 40, 40));
        btnViewAppts.setup(50, 195, 380, 45, "View My Appointments",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnViewRecords.setup(470, 195, 380, 45, "View Medical Records",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnViewBills.setup(50, 260, 380, 45, "View My Bills",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnPayBill.setup(470, 260, 380, 45, "Pay Bill",
            font, MediColor::ACCENT, MediColor::ACCENT_HOV);
        btnTopUp.setup(50, 325, 380, 45, "Top Up Balance",
            font, MediColor::ACCENT, MediColor::ACCENT_HOV);
        btnLogout.setup(470, 325, 380, 45, "Logout",
            font, sf::Color(180, 60, 60), sf::Color(150, 40, 40));

        // Doctor menu buttons
        btnToday.setup(50, 130, 380, 45, "View Today's Appointments",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnComplete.setup(470, 130, 380, 45, "Mark Appointment Complete",
            font, MediColor::ACCENT, MediColor::ACCENT_HOV);
        btnNoShow.setup(50, 195, 380, 45, "Mark No-Show",
            font, sf::Color(180, 60, 60), sf::Color(150, 40, 40));
        btnWritePresc.setup(470, 195, 380, 45, "Write Prescription",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnViewHistory.setup(50, 260, 380, 45, "View Patient History",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);

        // Admin menu buttons
        btnAddDoc.setup(50, 130, 380, 45, "Add Doctor",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnRemoveDoc.setup(470, 130, 380, 45, "Remove Doctor",
            font, sf::Color(180, 60, 60), sf::Color(150, 40, 40));
        btnViewPatients.setup(50, 195, 380, 45, "View All Patients",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnViewDoctors.setup(470, 195, 380, 45, "View All Doctors",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnViewAllAppts.setup(50, 260, 380, 45, "View All Appointments",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnUnpaidBills.setup(470, 260, 380, 45, "View Unpaid Bills",
            font, MediColor::ACCENT, MediColor::ACCENT_HOV);
        btnDischarge.setup(50, 325, 380, 45, "Discharge Patient",
            font, sf::Color(180, 60, 60), sf::Color(150, 40, 40));
        btnSecLog.setup(470, 325, 380, 45, "View Security Log",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV);
        btnDailyReport.setup(50, 390, 380, 45, "Generate Daily Report",
            font, MediColor::ACCENT, MediColor::ACCENT_HOV);
        btnAdminLogout.setup(470, 390, 380, 45, "Logout",
            font, sf::Color(180, 60, 60), sf::Color(150, 40, 40));

        // Confirm button
        btnConfirm.setup(300, 500, 300, 45, "Confirm",
            font, MediColor::ACCENT, MediColor::ACCENT_HOV, 17);

        // Extra inputs
        inputSearch.setup(100, 200, 500, 42, "Enter Specialization", font);
        inputAmount.setup(250, 340, 400, 42, "Enter Amount (PKR)", font);
        inputDate.setup(250, 300, 400, 42, "Enter Date (DD-MM-YYYY)", font);
        inputSlot.setup(250, 360, 400, 42, "Enter Time Slot (e.g. 09:00)", font);
        inputMedicines.setup(100, 280, 700, 42, "Medicines (e.g. Paracetamol 500mg;...)", font);
        inputNotes.setup(100, 340, 700, 42, "Notes", font);
        inputDocName.setup(250, 180, 400, 42, "Doctor Name", font);
        inputDocSpec.setup(250, 240, 400, 42, "Specialization", font);
        inputDocContact.setup(250, 300, 400, 42, "Contact (11 digits)", font);
        inputDocPass.setup(250, 360, 400, 42, "Password (min 6 chars)", font, true);
        inputDocFee.setup(250, 420, 400, 42, "Consultation Fee (PKR)", font);
    }

    void handleEvent(sf::Event& event, sf::Vector2f mousePos)
    {
        // Handle input boxes
        handleInputEvents(event, mousePos);

        if (event.type == sf::Event::MouseButtonReleased)
            handleClicks(mousePos, event);

        // Scroll
        if (event.type == sf::Event::MouseWheelScrolled)
            scrollOffset -= event.mouseWheelScroll.delta * 20;
        if (scrollOffset < 0) scrollOffset = 0;
    }

    void handleInputEvents(sf::Event& event, sf::Vector2f mousePos)
    {
        if (event.type == sf::Event::MouseButtonPressed)
        {
            inputId.handleClick(mousePos);
            inputPass.handleClick(mousePos);
            inputSearch.handleClick(mousePos);
            inputAmount.handleClick(mousePos);
            inputDate.handleClick(mousePos);
            inputSlot.handleClick(mousePos);
            inputMedicines.handleClick(mousePos);
            inputNotes.handleClick(mousePos);
            inputDocName.handleClick(mousePos);
            inputDocSpec.handleClick(mousePos);
            inputDocContact.handleClick(mousePos);
            inputDocPass.handleClick(mousePos);
            inputDocFee.handleClick(mousePos);
        }

        inputId.handleEvent(event);
        inputPass.handleEvent(event);
        inputSearch.handleEvent(event);
        inputAmount.handleEvent(event);
        inputDate.handleEvent(event);
        inputSlot.handleEvent(event);
        inputMedicines.handleEvent(event);
        inputNotes.handleEvent(event);
        inputDocName.handleEvent(event);
        inputDocSpec.handleEvent(event);
        inputDocContact.handleEvent(event);
        inputDocPass.handleEvent(event);
        inputDocFee.handleEvent(event);
    }

    void handleClicks(sf::Vector2f mousePos, sf::Event& event)
    {
        switch (currentScreen)
        {
        case SCREEN_MAIN_MENU:       handleMainMenu(mousePos, event);       break;
        case SCREEN_PATIENT_LOGIN:   handlePatientLogin(mousePos, event);   break;
        case SCREEN_DOCTOR_LOGIN:    handleDoctorLogin(mousePos, event);    break;
        case SCREEN_ADMIN_LOGIN:     handleAdminLogin(mousePos, event);     break;
        case SCREEN_PATIENT_MENU:    handlePatientMenu(mousePos, event);    break;
        case SCREEN_DOCTOR_MENU:     handleDoctorMenu(mousePos, event);     break;
        case SCREEN_ADMIN_MENU:      handleAdminMenu(mousePos, event);      break;
        case SCREEN_BOOK_APPOINTMENT:handleBookAppt(mousePos, event);       break;
        case SCREEN_VIEW_APPOINTMENTS:handleViewAppts(mousePos, event);     break;
        case SCREEN_VIEW_BILLS:      handleViewBills(mousePos, event);      break;
        case SCREEN_VIEW_RECORDS:    handleViewRecords(mousePos, event);    break;
        case SCREEN_TOPUP:           handleTopUp(mousePos, event);          break;
        case SCREEN_CANCEL_APPOINTMENT:handleCancelAppt(mousePos, event);   break;
        case SCREEN_PAY_BILL:        handlePayBill(mousePos, event);        break;
        case SCREEN_DOCTOR_TODAY:    handleDoctorToday(mousePos, event);    break;
        case SCREEN_WRITE_PRESCRIPTION:handleWritePresc(mousePos, event);   break;
        case SCREEN_ADMIN_VIEW_PATIENTS:handleAdminPatients(mousePos, event); break;
        case SCREEN_ADMIN_VIEW_DOCTORS: handleAdminDoctors(mousePos, event); break;
        case SCREEN_ADMIN_ADD_DOCTOR:   handleAddDoctor(mousePos, event);   break;
        case SCREEN_ADMIN_UNPAID_BILLS: handleAdminUnpaid(mousePos, event); break;
        case SCREEN_ADMIN_DAILY_REPORT: handleDailyReport(mousePos, event); break;
        case SCREEN_ADMIN_SECURITY_LOG: handleSecLog(mousePos, event);      break;
        case SCREEN_MESSAGE:            handleMessageScreen(mousePos, event); break;
        default: break;
        }
    }

    void handleMainMenu(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnPatient.isClicked(mp, ev))
        {
            loginAttempts = 0;
            inputId.clear(); inputPass.clear();
            statusMessage = "";
            currentScreen = SCREEN_PATIENT_LOGIN;
        }
        if (btnDoctor.isClicked(mp, ev))
        {
            loginAttempts = 0;
            inputId.clear(); inputPass.clear();
            statusMessage = "";
            currentScreen = SCREEN_DOCTOR_LOGIN;
        }
        if (btnAdmin.isClicked(mp, ev))
        {
            loginAttempts = 0;
            inputId.clear(); inputPass.clear();
            statusMessage = "";
            currentScreen = SCREEN_ADMIN_LOGIN;
        }
        if (btnExit.isClicked(mp, ev))
            window.close();
    }

    void handlePatientLogin(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
        {
            currentScreen = SCREEN_MAIN_MENU; statusMessage = ""; return;
        }

        if (btnLogin.isClicked(mp, ev))
        {
            int      id = Validator::toInt(inputId.content.c_str());
            Patient* p = patients.findById(id);

            if (p && strEq(p->getPassword(), inputPass.content.c_str()))
            {
                currentPatient = p;
                statusMessage = "";
                currentScreen = SCREEN_PATIENT_MENU;
                loginAttempts = 0;
            }
            else
            {
                loginAttempts++;
                FileHandler::logSecurityEvent("Patient",
                    inputId.content.c_str(), "FAILED");

                if (loginAttempts >= 3)
                {
                    FileHandler::logSecurityEvent("Patient",
                        inputId.content.c_str(), "LOCKED");
                    showMessage("Account locked. Contact admin.",
                        MediColor::ERROR_RED, SCREEN_MAIN_MENU);
                }
                else
                {
                    statusMessage = "Invalid ID or password. Attempts: "
                        + std::to_string(loginAttempts) + "/3";
                    statusColor = MediColor::ERROR_RED;
                }
                inputPass.clear();
            }
        }
    }

    void handleDoctorLogin(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
        {
            currentScreen = SCREEN_MAIN_MENU; statusMessage = ""; return;
        }

        if (btnLogin.isClicked(mp, ev))
        {
            int     id = Validator::toInt(inputId.content.c_str());
            Doctor* d = doctors.findById(id);

            if (d && strEq(d->getPassword(), inputPass.content.c_str()))
            {
                currentDoctor = d;
                statusMessage = "";
                currentScreen = SCREEN_DOCTOR_MENU;
                loginAttempts = 0;
            }
            else
            {
                loginAttempts++;
                FileHandler::logSecurityEvent("Doctor",
                    inputId.content.c_str(), "FAILED");

                if (loginAttempts >= 3)
                {
                    FileHandler::logSecurityEvent("Doctor",
                        inputId.content.c_str(), "LOCKED");
                    showMessage("Account locked. Contact admin.",
                        MediColor::ERROR_RED, SCREEN_MAIN_MENU);
                }
                else
                {
                    statusMessage = "Invalid ID or password. Attempts: "
                        + std::to_string(loginAttempts) + "/3";
                    statusColor = MediColor::ERROR_RED;
                }
                inputPass.clear();
            }
        }
    }

    void handleAdminLogin(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
        {
            currentScreen = SCREEN_MAIN_MENU; statusMessage = ""; return;
        }

        if (btnLogin.isClicked(mp, ev))
        {
            int id = Validator::toInt(inputId.content.c_str());

            if (id == adminUser.getId() &&
                strEq(adminUser.getPassword(), inputPass.content.c_str()))
            {
                adminLoggedIn = true;
                statusMessage = "";
                currentScreen = SCREEN_ADMIN_MENU;
                loginAttempts = 0;
            }
            else
            {
                loginAttempts++;
                FileHandler::logSecurityEvent("Admin",
                    inputId.content.c_str(), "FAILED");

                if (loginAttempts >= 3)
                {
                    FileHandler::logSecurityEvent("Admin",
                        inputId.content.c_str(), "LOCKED");
                    showMessage("Account locked. Contact admin.",
                        MediColor::ERROR_RED, SCREEN_MAIN_MENU);
                }
                else
                {
                    statusMessage = "Invalid ID or password. Attempts: "
                        + std::to_string(loginAttempts) + "/3";
                    statusColor = MediColor::ERROR_RED;
                }
                inputPass.clear();
            }
        }
    }

    void handlePatientMenu(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBook.isClicked(mp, ev))
        {
            inputSearch.clear(); inputDate.clear();
            inputSlot.clear(); scrollOffset = 0;
            statusMessage = ""; selectedDoctorId = 0;
            currentScreen = SCREEN_BOOK_APPOINTMENT;
        }
        if (btnCancel.isClicked(mp, ev))
        {
            buildCancelTable();
            scrollOffset = 0;
            currentScreen = SCREEN_CANCEL_APPOINTMENT;
        }
        if (btnViewAppts.isClicked(mp, ev))
        {
            buildAppointmentsTable();
            scrollOffset = 0;
            currentScreen = SCREEN_VIEW_APPOINTMENTS;
        }
        if (btnViewRecords.isClicked(mp, ev))
        {
            buildRecordsTable();
            scrollOffset = 0;
            currentScreen = SCREEN_VIEW_RECORDS;
        }
        if (btnViewBills.isClicked(mp, ev))
        {
            buildBillsTable();
            scrollOffset = 0;
            currentScreen = SCREEN_VIEW_BILLS;
        }
        if (btnPayBill.isClicked(mp, ev))
        {
            buildUnpaidBillsTable();
            scrollOffset = 0;
            currentScreen = SCREEN_PAY_BILL;
        }
        if (btnTopUp.isClicked(mp, ev))
        {
            inputAmount.clear();
            statusMessage = "";
            currentScreen = SCREEN_TOPUP;
        }
        if (btnLogout.isClicked(mp, ev))
        {
            currentPatient = nullptr;
            currentScreen = SCREEN_MAIN_MENU;
        }
    }

    void handleDoctorMenu(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnToday.isClicked(mp, ev))
        {
            buildDoctorTodayTable();
            scrollOffset = 0;
            currentScreen = SCREEN_DOCTOR_TODAY;
        }
        if (btnComplete.isClicked(mp, ev))
        {
            buildDoctorTodayTable();
            scrollOffset = 0;
            statusMessage = "Click an appointment ID row, then confirm";
            statusColor = MediColor::PRIMARY;
            currentScreen = SCREEN_DOCTOR_TODAY;
        }
        if (btnNoShow.isClicked(mp, ev))
        {
            buildDoctorTodayTable();
            scrollOffset = 0;
            currentScreen = SCREEN_DOCTOR_TODAY;
        }
        if (btnWritePresc.isClicked(mp, ev))
        {
            inputId.clear(); inputMedicines.clear(); inputNotes.clear();
            statusMessage = "";
            currentScreen = SCREEN_WRITE_PRESCRIPTION;
        }
        if (btnViewHistory.isClicked(mp, ev))
        {
            inputId.clear();
            statusMessage = "";
            tableRows.clear();
            currentScreen = SCREEN_VIEW_RECORDS;
        }
        if (btnLogout.isClicked(mp, ev))
        {
            currentDoctor = nullptr;
            currentScreen = SCREEN_MAIN_MENU;
        }
    }

    void handleAdminMenu(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnAddDoc.isClicked(mp, ev))
        {
            inputDocName.clear(); inputDocSpec.clear();
            inputDocContact.clear(); inputDocPass.clear();
            inputDocFee.clear(); statusMessage = "";
            currentScreen = SCREEN_ADMIN_ADD_DOCTOR;
        }
        if (btnViewPatients.isClicked(mp, ev))
        {
            buildAdminPatientsTable();
            scrollOffset = 0;
            currentScreen = SCREEN_ADMIN_VIEW_PATIENTS;
        }
        if (btnViewDoctors.isClicked(mp, ev))
        {
            buildAdminDoctorsTable();
            scrollOffset = 0;
            currentScreen = SCREEN_ADMIN_VIEW_DOCTORS;
        }
        if (btnViewAllAppts.isClicked(mp, ev))
        {
            buildAdminApptsTable();
            scrollOffset = 0;
            currentScreen = SCREEN_ADMIN_VIEW_APPOINTMENTS;
        }
        if (btnUnpaidBills.isClicked(mp, ev))
        {
            buildAdminUnpaidTable();
            scrollOffset = 0;
            currentScreen = SCREEN_ADMIN_UNPAID_BILLS;
        }
        if (btnDailyReport.isClicked(mp, ev))
        {
            buildDailyReport();
            scrollOffset = 0;
            currentScreen = SCREEN_ADMIN_DAILY_REPORT;
        }
        if (btnSecLog.isClicked(mp, ev))
        {
            buildSecurityLog();
            scrollOffset = 0;
            currentScreen = SCREEN_ADMIN_SECURITY_LOG;
        }
        if (btnAdminLogout.isClicked(mp, ev))
        {
            adminLoggedIn = false;
            currentScreen = SCREEN_MAIN_MENU;
        }
    }

    void handleBookAppt(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
        {
            currentScreen = SCREEN_PATIENT_MENU; statusMessage = ""; return;
        }

        if (btnConfirm.isClicked(mp, ev))
        {
            // Step 1: search doctors by spec
            if (selectedDoctorId == 0 && selectedDate.empty())
            {
                tableRows.clear();
                for (int i = 0; i < doctors.size(); i++)
                {
                    if (Validator::strEqInsensitive(
                        doctors.get(i).getSpecialization(),
                        inputSearch.content.c_str()))
                    {
                        std::string row = "ID:" +
                            std::to_string(doctors.get(i).getId()) +
                            "  " + doctors.get(i).getName() +
                            "  PKR " +
                            std::to_string((int)doctors.get(i).getFee());
                        tableRows.push_back(row);
                    }
                }
                if (tableRows.empty())
                {
                    statusMessage = "No doctors found for that specialization.";
                    statusColor = MediColor::ERROR_RED;
                }
                else
                {
                    statusMessage = "Doctors found! Enter Doctor ID below.";
                    statusColor = MediColor::SUCCESS_GRN;
                }
                return;
            }

            // Step 2: select doctor by ID
            if (selectedDoctorId == 0 && !inputId.content.empty())
            {
                int     did = Validator::toInt(inputId.content.c_str());
                Doctor* d = doctors.findById(did);
                if (!d)
                {
                    statusMessage = "Doctor not found.";
                    statusColor = MediColor::ERROR_RED;
                    return;
                }
                selectedDoctorId = did;
                statusMessage = "Doctor selected! Enter date and time slot.";
                statusColor = MediColor::SUCCESS_GRN;
                return;
            }

            // Step 3: book
            if (selectedDoctorId != 0)
            {
                Doctor* doc = doctors.findById(selectedDoctorId);
                if (!doc) return;

                if (!Validator::isValidDate(inputDate.content.c_str(), 2024))
                {
                    statusMessage = "Invalid date. Use DD-MM-YYYY.";
                    statusColor = MediColor::ERROR_RED;
                    return;
                }

                if (!Validator::isValidTimeSlot(inputSlot.content.c_str()))
                {
                    statusMessage = "Invalid time slot.";
                    statusColor = MediColor::ERROR_RED;
                    return;
                }

                // Check slot taken
                for (int i = 0; i < appointments.size(); i++)
                {
                    Appointment& a = appointments.get(i);
                    if (a.getDoctorId() == selectedDoctorId &&
                        strEq(a.getDate(), inputDate.content.c_str()) &&
                        strEq(a.getTimeSlot(), inputSlot.content.c_str()) &&
                        !strEq(a.getStatus(), "cancelled"))
                    {
                        statusMessage = "Slot already booked!";
                        statusColor = MediColor::ERROR_RED;
                        return;
                    }
                }

                if (currentPatient->getBalance() < doc->getFee())
                {
                    statusMessage = "Insufficient balance! Need PKR "
                        + std::to_string((int)doc->getFee());
                    statusColor = MediColor::ERROR_RED;
                    return;
                }

                // Book it
                int newId = appointments.maxId() + 1;
                Appointment newA(newId, currentPatient->getId(),
                    selectedDoctorId,
                    inputDate.content.c_str(),
                    inputSlot.content.c_str(), "pending");
                appointments.add(newA);
                FileHandler::appendAppointment(newA);

                int newBId = bills.maxId() + 1;
                Bill newB(newBId, currentPatient->getId(), newId,
                    doc->getFee(), "unpaid",
                    inputDate.content.c_str());
                bills.add(newB);
                FileHandler::appendBill(newB);

                *currentPatient -= doc->getFee();
                FileHandler::updatePatient(patients);

                showMessage("Appointment booked! ID: " + std::to_string(newId),
                    MediColor::SUCCESS_GRN, SCREEN_PATIENT_MENU);
                selectedDoctorId = 0;
            }
        }
    }

    void handleViewAppts(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
            currentScreen = SCREEN_PATIENT_MENU;
    }

    void handleViewBills(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
            currentScreen = SCREEN_PATIENT_MENU;
    }

    void handleViewRecords(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
        {
            currentScreen = currentDoctor ?
                SCREEN_DOCTOR_MENU : SCREEN_PATIENT_MENU;
        }
    }

    void handleTopUp(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
        {
            currentScreen = SCREEN_PATIENT_MENU; statusMessage = ""; return;
        }

        if (btnConfirm.isClicked(mp, ev))
        {
            float amount = 0.0f;
            if (!Validator::isPositiveFloat(inputAmount.content.c_str(), amount))
            {
                statusMessage = "Invalid amount. Must be a positive number.";
                statusColor = MediColor::ERROR_RED;
                return;
            }
            *currentPatient += amount;
            FileHandler::updatePatient(patients);
            showMessage("Balance updated! New balance: PKR " +
                std::to_string((int)currentPatient->getBalance()),
                MediColor::SUCCESS_GRN, SCREEN_PATIENT_MENU);
        }
    }

    void handleCancelAppt(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
        {
            currentScreen = SCREEN_PATIENT_MENU; return;
        }

        if (btnConfirm.isClicked(mp, ev))
        {
            int          aid = Validator::toInt(inputId.content.c_str());
            Appointment* appt = appointments.findById(aid);

            if (!appt || appt->getPatientId() != currentPatient->getId()
                || !strEq(appt->getStatus(), "pending"))
            {
                statusMessage = "Invalid appointment ID.";
                statusColor = MediColor::ERROR_RED;
                return;
            }

            Doctor* doc = doctors.findById(appt->getDoctorId());
            float   fee = doc ? doc->getFee() : 0.0f;

            appt->setStatus("cancelled");
            FileHandler::updateAppointment(appointments);

            *currentPatient += fee;
            FileHandler::updatePatient(patients);

            for (int i = 0; i < bills.size(); i++)
                if (bills.get(i).getAppointmentId() == aid)
                {
                    bills.get(i).setStatus("cancelled"); break;
                }
            FileHandler::updateBill(bills);

            showMessage("Appointment cancelled. PKR " +
                std::to_string((int)fee) + " refunded.",
                MediColor::SUCCESS_GRN, SCREEN_PATIENT_MENU);
        }
    }

    void handlePayBill(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
        {
            currentScreen = SCREEN_PATIENT_MENU; return;
        }

        if (btnConfirm.isClicked(mp, ev))
        {
            int   bid = Validator::toInt(inputId.content.c_str());
            Bill* bill = bills.findById(bid);

            if (!bill || bill->getPatientId() != currentPatient->getId()
                || !strEq(bill->getStatus(), "unpaid"))
            {
                statusMessage = "Invalid bill ID.";
                statusColor = MediColor::ERROR_RED;
                return;
            }

            if (currentPatient->getBalance() < bill->getAmount())
            {
                statusMessage = "Insufficient balance!";
                statusColor = MediColor::ERROR_RED;
                return;
            }

            *currentPatient -= bill->getAmount();
            bill->setStatus("paid");
            FileHandler::updateBill(bills);
            FileHandler::updatePatient(patients);

            showMessage("Bill paid! Remaining balance: PKR " +
                std::to_string((int)currentPatient->getBalance()),
                MediColor::SUCCESS_GRN, SCREEN_PATIENT_MENU);
        }
    }

    void handleDoctorToday(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
            currentScreen = SCREEN_DOCTOR_MENU;

        if (btnComplete.isClicked(mp, ev))
        {
            int          aid = Validator::toInt(inputId.content.c_str());
            Appointment* appt = appointments.findById(aid);
            char         today[15]; getToday(today);

            if (!appt || appt->getDoctorId() != currentDoctor->getId()
                || !strEq(appt->getStatus(), "pending")
                || !strEq(appt->getDate(), today))
            {
                statusMessage = "Invalid appointment ID.";
                statusColor = MediColor::ERROR_RED;
                return;
            }
            appt->setStatus("completed");
            FileHandler::updateAppointment(appointments);
            showMessage("Appointment marked as completed.",
                MediColor::SUCCESS_GRN, SCREEN_DOCTOR_MENU);
        }

        if (btnNoShow.isClicked(mp, ev))
        {
            int          aid = Validator::toInt(inputId.content.c_str());
            Appointment* appt = appointments.findById(aid);
            char         today[15]; getToday(today);

            if (!appt || appt->getDoctorId() != currentDoctor->getId()
                || !strEq(appt->getStatus(), "pending")
                || !strEq(appt->getDate(), today))
            {
                statusMessage = "Invalid appointment ID.";
                statusColor = MediColor::ERROR_RED;
                return;
            }
            appt->setStatus("no-show");
            FileHandler::updateAppointment(appointments);

            for (int i = 0; i < bills.size(); i++)
                if (bills.get(i).getAppointmentId() == aid)
                {
                    bills.get(i).setStatus("cancelled"); break;
                }
            FileHandler::updateBill(bills);

            showMessage("Appointment marked as no-show.",
                MediColor::SUCCESS_GRN, SCREEN_DOCTOR_MENU);
        }
    }

    void handleWritePresc(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
        {
            currentScreen = SCREEN_DOCTOR_MENU; return;
        }

        if (btnConfirm.isClicked(mp, ev))
        {
            int          aid = Validator::toInt(inputId.content.c_str());
            Appointment* appt = appointments.findById(aid);

            if (!appt || appt->getDoctorId() != currentDoctor->getId()
                || !strEq(appt->getStatus(), "completed"))
            {
                statusMessage = "Invalid or incomplete appointment.";
                statusColor = MediColor::ERROR_RED;
                return;
            }

            for (int i = 0; i < prescriptions.size(); i++)
                if (prescriptions.get(i).getAppointmentId() == aid)
                {
                    statusMessage = "Prescription already written.";
                    statusColor = MediColor::ERROR_RED;
                    return;
                }

            int newId = prescriptions.maxId() + 1;
            Prescription newP(newId, aid, appt->getPatientId(),
                currentDoctor->getId(), appt->getDate(),
                inputMedicines.content.c_str(),
                inputNotes.content.c_str());
            prescriptions.add(newP);
            FileHandler::appendPrescription(newP);

            showMessage("Prescription saved successfully!",
                MediColor::SUCCESS_GRN, SCREEN_DOCTOR_MENU);
        }
    }

    void handleAdminPatients(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
            currentScreen = SCREEN_ADMIN_MENU;
    }

    void handleAdminDoctors(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
            currentScreen = SCREEN_ADMIN_MENU;
    }

    void handleAddDoctor(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
        {
            currentScreen = SCREEN_ADMIN_MENU; return;
        }

        if (btnConfirm.isClicked(mp, ev))
        {
            if (!Validator::isValidContact(inputDocContact.content.c_str()))
            {
                statusMessage = "Contact must be exactly 11 digits.";
                statusColor = MediColor::ERROR_RED;
                return;
            }
            if (!Validator::isValidPassword(inputDocPass.content.c_str()))
            {
                statusMessage = "Password must be at least 6 characters.";
                statusColor = MediColor::ERROR_RED;
                return;
            }
            float fee = 0.0f;
            if (!Validator::isPositiveFloat(inputDocFee.content.c_str(), fee))
            {
                statusMessage = "Fee must be a positive number.";
                statusColor = MediColor::ERROR_RED;
                return;
            }

            int newId = doctors.maxId() + 1;
            Doctor newDoc(newId,
                inputDocName.content.c_str(),
                inputDocSpec.content.c_str(),
                inputDocContact.content.c_str(),
                inputDocPass.content.c_str(),
                fee);
            doctors.add(newDoc);
            FileHandler::appendDoctor(newDoc);

            showMessage("Doctor added! ID: " + std::to_string(newId),
                MediColor::SUCCESS_GRN, SCREEN_ADMIN_MENU);
        }
    }

    void handleAdminUnpaid(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
            currentScreen = SCREEN_ADMIN_MENU;
    }

    void handleDailyReport(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
            currentScreen = SCREEN_ADMIN_MENU;
    }

    void handleSecLog(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnBack.isClicked(mp, ev))
            currentScreen = SCREEN_ADMIN_MENU;
    }

    void handleMessageScreen(sf::Vector2f mp, sf::Event& ev)
    {
        if (btnConfirm.isClicked(mp, ev))
            currentScreen = messageReturnScreen;
    }

    void buildAppointmentsTable()
    {
        tableRows.clear();
        tableTitle = "My Appointments";
        for (int i = 0; i < appointments.size(); i++)
        {
            Appointment& a = appointments.get(i);
            if (a.getPatientId() != currentPatient->getId()) continue;
            char docName[100];
            Doctor* d = doctors.findById(a.getDoctorId());
            if (d) { int j = 0; while (d->getName()[j]) { docName[j] = d->getName()[j]; j++; } docName[j] = '\0'; }
            else { docName[0] = '?'; docName[1] = '\0'; }
            std::string row = std::to_string(a.getId()) + "  |  " +
                docName + "  |  " + a.getDate() +
                "  |  " + a.getTimeSlot() +
                "  |  " + a.getStatus();
            tableRows.push_back(row);
        }
        if (tableRows.empty()) tableRows.push_back("No appointments found.");
    }

    void buildBillsTable()
    {
        tableRows.clear();
        tableTitle = "My Bills";
        float total = 0.0f;
        for (int i = 0; i < bills.size(); i++)
        {
            Bill& b = bills.get(i);
            if (b.getPatientId() != currentPatient->getId()) continue;
            std::string row = "Bill#" + std::to_string(b.getId()) +
                "  Appt#" + std::to_string(b.getAppointmentId()) +
                "  PKR " + std::to_string((int)b.getAmount()) +
                "  " + b.getStatus() + "  " + b.getDate();
            tableRows.push_back(row);
            if (strEq(b.getStatus(), "unpaid")) total += b.getAmount();
        }
        if (tableRows.empty()) tableRows.push_back("No bills found.");
        else tableRows.push_back("Total Outstanding: PKR " + std::to_string((int)total));
    }

    void buildUnpaidBillsTable()
    {
        tableRows.clear();
        tableTitle = "Unpaid Bills";
        for (int i = 0; i < bills.size(); i++)
        {
            Bill& b = bills.get(i);
            if (b.getPatientId() != currentPatient->getId()) continue;
            if (!strEq(b.getStatus(), "unpaid")) continue;
            std::string row = "Bill#" + std::to_string(b.getId()) +
                "  PKR " + std::to_string((int)b.getAmount()) +
                "  " + b.getDate();
            tableRows.push_back(row);
        }
        if (tableRows.empty()) tableRows.push_back("No unpaid bills.");
    }

    void buildRecordsTable()
    {
        tableRows.clear();
        tableTitle = "Medical Records";
        for (int i = 0; i < prescriptions.size(); i++)
        {
            Prescription& p = prescriptions.get(i);
            int pid = currentPatient ? currentPatient->getId() : 0;
            if (p.getPatientId() != pid) continue;

            std::string row = std::string(p.getDate()) + "  |  " +
                std::string(p.getMedicines()) + "  |  " +
                std::string(p.getNotes());
            tableRows.push_back(row);
        }
        if (tableRows.empty()) tableRows.push_back("No medical records found.");
    }

    void buildCancelTable()
    {
        tableRows.clear();
        tableTitle = "Pending Appointments";
        for (int i = 0; i < appointments.size(); i++)
        {
            Appointment& a = appointments.get(i);
            if (a.getPatientId() != currentPatient->getId()) continue;
            if (!strEq(a.getStatus(), "pending")) continue;
            char docName[100] = "Unknown";
            Doctor* d = doctors.findById(a.getDoctorId());
            if (d) { int j = 0; while (d->getName()[j]) { docName[j] = d->getName()[j]; j++; } docName[j] = '\0'; }
            std::string row = "ID:" + std::to_string(a.getId()) +
                "  " + docName + "  " + a.getDate() +
                "  " + a.getTimeSlot();
            tableRows.push_back(row);
        }
        if (tableRows.empty()) tableRows.push_back("No pending appointments.");
    }

    void buildDoctorTodayTable()
    {
        tableRows.clear();
        tableTitle = "Today's Appointments";
        char today[15]; getToday(today);
        for (int i = 0; i < appointments.size(); i++)
        {
            Appointment& a = appointments.get(i);
            if (a.getDoctorId() != currentDoctor->getId()) continue;
            if (!strEq(a.getDate(), today)) continue;
            char patName[100] = "Unknown";
            Patient* p = patients.findById(a.getPatientId());
            if (p) { int j = 0; while (p->getName()[j]) { patName[j] = p->getName()[j]; j++; } patName[j] = '\0'; }
            std::string row = "ID:" + std::to_string(a.getId()) +
                "  " + patName +
                "  " + a.getTimeSlot() +
                "  " + a.getStatus();
            tableRows.push_back(row);
        }
        if (tableRows.empty()) tableRows.push_back("No appointments today.");
    }

    void buildAdminPatientsTable()
    {
        tableRows.clear();
        tableTitle = "All Patients";
        for (int i = 0; i < patients.size(); i++)
        {
            Patient& p = patients.get(i);
            int unpaid = 0;
            for (int j = 0; j < bills.size(); j++)
                if (bills.get(j).getPatientId() == p.getId() &&
                    strEq(bills.get(j).getStatus(), "unpaid")) unpaid++;
            std::string row = std::to_string(p.getId()) + "  " +
                p.getName() + "  Age:" +
                std::to_string(p.getAge()) + "  " +
                p.getGender() + "  PKR" +
                std::to_string((int)p.getBalance()) +
                "  Unpaid:" + std::to_string(unpaid);
            tableRows.push_back(row);
        }
        if (tableRows.empty()) tableRows.push_back("No patients found.");
    }

    void buildAdminDoctorsTable()
    {
        tableRows.clear();
        tableTitle = "All Doctors";
        for (int i = 0; i < doctors.size(); i++)
        {
            Doctor& d = doctors.get(i);
            std::string row = std::to_string(d.getId()) + "  " +
                d.getName() + "  " +
                d.getSpecialization() + "  PKR" +
                std::to_string((int)d.getFee());
            tableRows.push_back(row);
        }
        if (tableRows.empty()) tableRows.push_back("No doctors found.");
    }

    void buildAdminApptsTable()
    {
        tableRows.clear();
        tableTitle = "All Appointments";
        for (int i = 0; i < appointments.size(); i++)
        {
            Appointment& a = appointments.get(i);
            char pn[100] = "?", dn[100] = "?";
            Patient* p = patients.findById(a.getPatientId());
            Doctor* d = doctors.findById(a.getDoctorId());
            if (p) { int j = 0; while (p->getName()[j]) { pn[j] = p->getName()[j]; j++; }pn[j] = '\0'; }
            if (d) { int j = 0; while (d->getName()[j]) { dn[j] = d->getName()[j]; j++; }dn[j] = '\0'; }
            std::string row = std::to_string(a.getId()) + "  " +
                pn + "  " + dn + "  " +
                a.getDate() + "  " + a.getTimeSlot() +
                "  " + a.getStatus();
            tableRows.push_back(row);
        }
        if (tableRows.empty()) tableRows.push_back("No appointments found.");
    }

    void buildAdminUnpaidTable()
    {
        tableRows.clear();
        tableTitle = "Unpaid Bills";
        char today[15]; getToday(today);
        for (int i = 0; i < bills.size(); i++)
        {
            Bill& b = bills.get(i);
            if (!strEq(b.getStatus(), "unpaid")) continue;
            char pn[100] = "?";
            Patient* p = patients.findById(b.getPatientId());
            if (p) { int j = 0; while (p->getName()[j]) { pn[j] = p->getName()[j]; j++; }pn[j] = '\0'; }
            double diff = 0;
            // simple day diff
            std::string row = "Bill#" + std::to_string(b.getId()) +
                "  " + pn + "  PKR" +
                std::to_string((int)b.getAmount()) +
                "  " + b.getDate();
            if (dateToInt(today) - dateToInt(b.getDate()) > 70000)
                row += "  [OVERDUE]";
            tableRows.push_back(row);
        }
        if (tableRows.empty()) tableRows.push_back("No unpaid bills.");
    }

    void buildDailyReport()
    {
        tableRows.clear();
        tableTitle = "Daily Report";
        char today[15]; getToday(today);
        int p = 0, c = 0, n = 0, ca = 0, tot = 0;
        float rev = 0;
        for (int i = 0; i < appointments.size(); i++) {
            Appointment& a = appointments.get(i);
            if (!strEq(a.getDate(), today)) continue;
            tot++;
            if (strEq(a.getStatus(), "pending"))   p++;
            if (strEq(a.getStatus(), "completed")) c++;
            if (strEq(a.getStatus(), "no-show"))   n++;
            if (strEq(a.getStatus(), "cancelled")) ca++;
        }
        for (int i = 0; i < bills.size(); i++) {
            Bill& b = bills.get(i);
            if (strEq(b.getDate(), today) && strEq(b.getStatus(), "paid"))
                rev += b.getAmount();
        }
        tableRows.push_back("Date: " + std::string(today));
        tableRows.push_back("Total Appointments: " + std::to_string(tot));
        tableRows.push_back("  Pending: " + std::to_string(p));
        tableRows.push_back("  Completed: " + std::to_string(c));
        tableRows.push_back("  No-show: " + std::to_string(n));
        tableRows.push_back("  Cancelled: " + std::to_string(ca));
        tableRows.push_back("Revenue Today: PKR " + std::to_string((int)rev));
        tableRows.push_back("--- Patients with unpaid bills ---");
        for (int i = 0; i < patients.size(); i++) {
            float owed = 0;
            for (int j = 0; j < bills.size(); j++)
                if (bills.get(j).getPatientId() == patients.get(i).getId()
                    && strEq(bills.get(j).getStatus(), "unpaid"))
                    owed += bills.get(j).getAmount();
            if (owed > 0)
                tableRows.push_back(std::string(patients.get(i).getName())
                    + "  PKR " + std::to_string((int)owed));
        }
    }

    void buildSecurityLog()
    {
        tableRows.clear();
        tableTitle = "Security Log";
        FILE* f = fopen("data/security_log.txt", "r");
        if (!f) { tableRows.push_back("No security events logged."); return; }
        char line[256];
        bool empty = true;
        while (fgets(line, sizeof(line), f))
        {
            // strip newline
            int i = 0;
            while (line[i] && line[i] != '\n' && line[i] != '\r') i++;
            line[i] = '\0';
            tableRows.push_back(std::string(line));
            empty = false;
        }
        fclose(f);
        if (empty) tableRows.push_back("No security events logged.");
    }

    void updateHovers(sf::Vector2f mp)
    {
        btnPatient.update(mp); btnDoctor.update(mp);
        btnAdmin.update(mp);   btnExit.update(mp);
        btnLogin.update(mp);   btnBack.update(mp);
        btnBook.update(mp);    btnCancel.update(mp);
        btnViewAppts.update(mp); btnViewRecords.update(mp);
        btnViewBills.update(mp); btnPayBill.update(mp);
        btnTopUp.update(mp);   btnLogout.update(mp);
        btnToday.update(mp);   btnComplete.update(mp);
        btnNoShow.update(mp);  btnWritePresc.update(mp);
        btnViewHistory.update(mp);
        btnAddDoc.update(mp);  btnRemoveDoc.update(mp);
        btnViewPatients.update(mp); btnViewDoctors.update(mp);
        btnViewAllAppts.update(mp); btnUnpaidBills.update(mp);
        btnDischarge.update(mp); btnSecLog.update(mp);
        btnDailyReport.update(mp); btnAdminLogout.update(mp);
        btnConfirm.update(mp);
    }

    void render()
    {
        window.clear(MediColor::BG);

        switch (currentScreen)
        {
        case SCREEN_MAIN_MENU:          renderMainMenu();       break;
        case SCREEN_PATIENT_LOGIN:      renderLogin("Patient Login"); break;
        case SCREEN_DOCTOR_LOGIN:       renderLogin("Doctor Login");  break;
        case SCREEN_ADMIN_LOGIN:        renderLogin("Admin Login");   break;
        case SCREEN_PATIENT_MENU:       renderPatientMenu();    break;
        case SCREEN_DOCTOR_MENU:        renderDoctorMenu();     break;
        case SCREEN_ADMIN_MENU:         renderAdminMenu();      break;
        case SCREEN_BOOK_APPOINTMENT:   renderBookAppt();       break;
        case SCREEN_VIEW_APPOINTMENTS:  renderTable("< Back to Menu"); break;
        case SCREEN_VIEW_BILLS:         renderTable("< Back to Menu"); break;
        case SCREEN_VIEW_RECORDS:       renderTable("< Back to Menu"); break;
        case SCREEN_CANCEL_APPOINTMENT: renderCancelAppt();     break;
        case SCREEN_PAY_BILL:           renderPayBill();        break;
        case SCREEN_TOPUP:              renderTopUp();          break;
        case SCREEN_DOCTOR_TODAY:       renderDoctorToday();    break;
        case SCREEN_WRITE_PRESCRIPTION: renderWritePresc();     break;
        case SCREEN_ADMIN_VIEW_PATIENTS:renderTable("< Back to Menu"); break;
        case SCREEN_ADMIN_VIEW_DOCTORS: renderTable("< Back to Menu"); break;
        case SCREEN_ADMIN_VIEW_APPOINTMENTS:renderTable("< Back to Menu"); break;
        case SCREEN_ADMIN_ADD_DOCTOR:   renderAddDoctor();      break;
        case SCREEN_ADMIN_UNPAID_BILLS: renderTable("< Back to Menu"); break;
        case SCREEN_ADMIN_DAILY_REPORT: renderTable("< Back to Menu"); break;
        case SCREEN_ADMIN_SECURITY_LOG: renderTable("< Back to Menu"); break;
        case SCREEN_MESSAGE:            renderMessage();        break;
        default: break;
        }

        window.display();
    }

    void renderMainMenu()
    {
        drawHeader("MediCore Hospital Management System",
            "Your health, our priority");

        // Welcome card
        drawCard(200, 130, 500, 80);
        drawLabel("Welcome to MediCore", 320, 148, 20, MediColor::PRIMARY);
        drawLabel("Please select your role to continue",
            265, 178, 13, MediColor::TEXT_GRAY);

        btnPatient.draw(window);
        btnDoctor.draw(window);
        btnAdmin.draw(window);
        btnExit.draw(window);

        drawLabel("MediCore v1.0  |  OOP Spring 2026",
            300, 610, 12, MediColor::TEXT_GRAY);
    }

    void renderLogin(const std::string& title)
    {
        drawHeader("MediCore Hospital Management System", title);
        btnBack.draw(window);

        drawCard(200, 200, 500, 280);
        drawLabel(title, 330, 218, 18, MediColor::PRIMARY);

        drawLabel("ID", 255, 285, 13, MediColor::TEXT_GRAY);
        inputId.draw(window);

        drawLabel("Password", 255, 345, 13, MediColor::TEXT_GRAY);
        inputPass.draw(window);

        btnLogin.draw(window);
        drawStatusMessage();
    }

    void renderPatientMenu()
    {
        std::string sub = "Welcome, " + std::string(currentPatient->getName()) +
            "  |  Balance: PKR " +
            std::to_string((int)currentPatient->getBalance());
        drawHeader("Patient Portal", sub);
        btnBack.draw(window);

        drawCard(30, 110, 840, 280);
        btnBook.draw(window);
        btnCancel.draw(window);
        btnViewAppts.draw(window);
        btnViewRecords.draw(window);
        btnViewBills.draw(window);
        btnPayBill.draw(window);
        btnTopUp.draw(window);
        btnLogout.draw(window);
    }

    void renderDoctorMenu()
    {
        std::string sub = "Dr. " + std::string(currentDoctor->getName()) +
            "  |  " + currentDoctor->getSpecialization();
        drawHeader("Doctor Portal", sub);

        drawCard(30, 110, 840, 240);
        btnToday.draw(window);
        btnComplete.draw(window);
        btnNoShow.draw(window);
        btnWritePresc.draw(window);
        btnViewHistory.draw(window);
        btnLogout.draw(window);
    }

    void renderAdminMenu()
    {
        drawHeader("Admin Panel", "MediCore Administration");

        drawCard(30, 110, 840, 350);
        btnAddDoc.draw(window);
        btnRemoveDoc.draw(window);
        btnViewPatients.draw(window);
        btnViewDoctors.draw(window);
        btnViewAllAppts.draw(window);
        btnUnpaidBills.draw(window);
        btnDischarge.draw(window);
        btnSecLog.draw(window);
        btnDailyReport.draw(window);
        btnAdminLogout.draw(window);
    }

    void renderTable(const std::string& backLabel)
    {
        drawHeader(tableTitle);
        btnBack.draw(window);

        // Table area
        drawCard(20, 95, 860, 490);

        float y = 100 - scrollOffset;
        for (int i = 0; i < (int)tableRows.size(); i++)
        {
            if (y + 28 > 95 && y < 585)
                drawTableRow(tableRows[i], 20, y, 860, i % 2 == 0);
            y += 30;
        }

        // Scroll hint
        if (tableRows.size() > 16)
            drawLabel("Scroll with mouse wheel", 360, 595, 12, MediColor::TEXT_GRAY);
    }

    void renderBookAppt()
    {
        drawHeader("Book Appointment", "Search for a doctor");
        btnBack.draw(window);

        drawCard(20, 95, 860, 490);

        drawLabel("Step 1: Search by specialization", 40, 110, 14, MediColor::PRIMARY);
        inputSearch.draw(window);

        drawLabel("Step 2: Enter Doctor ID", 40, 260, 14, MediColor::PRIMARY);
        inputId.setup(100, 280, 300, 42, "Doctor ID", font);
        inputId.draw(window);

        drawLabel("Step 3: Enter date and time slot", 40, 345, 14, MediColor::PRIMARY);
        inputDate.draw(window);
        inputSlot.draw(window);

        // Show available slots
        drawLabel("Available slots: 09:00  10:00  11:00  12:00  13:00  14:00  15:00  16:00",
            40, 420, 12, MediColor::TEXT_GRAY);

        // Show search results
        float y = 430;
        for (int i = 0; i < (int)tableRows.size() && i < 4; i++)
        {
            drawTableRow(tableRows[i], 40, y, 820, i % 2 == 0);
            y += 28;
        }

        btnConfirm.draw(window);
        drawStatusMessage();
    }

    void renderCancelAppt()
    {
        drawHeader("Cancel Appointment");
        btnBack.draw(window);
        drawCard(20, 95, 860, 490);

        // Show pending appointments
        float y = 100;
        drawLabel("Your Pending Appointments:", 40, y, 14, MediColor::PRIMARY);
        y += 30;
        for (int i = 0; i < (int)tableRows.size() && i < 10; i++)
        {
            drawTableRow(tableRows[i], 20, y, 860, i % 2 == 0);
            y += 28;
        }

        drawLabel("Enter Appointment ID to cancel:", 40, 430, 14, MediColor::TEXT_DARK);
        inputId.setup(40, 455, 300, 42, "Appointment ID", font);
        inputId.draw(window);
        btnConfirm.draw(window);
        drawStatusMessage();
    }

    void renderPayBill()
    {
        drawHeader("Pay Bill");
        btnBack.draw(window);
        drawCard(20, 95, 860, 490);

        float y = 100;
        drawLabel("Your Unpaid Bills:", 40, y, 14, MediColor::PRIMARY);
        y += 30;
        for (int i = 0; i < (int)tableRows.size() && i < 10; i++)
        {
            drawTableRow(tableRows[i], 20, y, 860, i % 2 == 0);
            y += 28;
        }

        drawLabel("Enter Bill ID to pay:", 40, 430, 14, MediColor::TEXT_DARK);
        inputId.setup(40, 455, 300, 42, "Bill ID", font);
        inputId.draw(window);
        btnConfirm.draw(window);
        drawStatusMessage();
    }

    void renderTopUp()
    {
        drawHeader("Top Up Balance", "Add funds to your account");
        btnBack.draw(window);

        drawCard(200, 200, 500, 250);
        drawLabel("Current Balance: PKR " +
            std::to_string((int)currentPatient->getBalance()),
            240, 225, 16, MediColor::PRIMARY);
        drawLabel("Enter amount to add:", 255, 310, 13, MediColor::TEXT_GRAY);
        inputAmount.draw(window);
        btnConfirm.draw(window);
        drawStatusMessage();
    }

    void renderDoctorToday()
    {
        drawHeader("Today's Appointments");
        btnBack.draw(window);
        drawCard(20, 95, 860, 380);

        float y = 100;
        for (int i = 0; i < (int)tableRows.size() && i < 12; i++)
        {
            drawTableRow(tableRows[i], 20, y, 860, i % 2 == 0);
            y += 28;
        }

        drawLabel("Enter Appointment ID:", 40, 490, 13, MediColor::TEXT_DARK);
        inputId.setup(40, 510, 250, 38, "Appointment ID", font);
        inputId.draw(window);
        btnComplete.draw(window);
        btnNoShow.draw(window);
        drawStatusMessage();
    }

    void renderWritePresc()
    {
        drawHeader("Write Prescription");
        btnBack.draw(window);
        drawCard(20, 95, 860, 490);

        drawLabel("Appointment ID (must be completed):", 40, 115, 13, MediColor::TEXT_DARK);
        inputId.setup(40, 138, 300, 38, "Appointment ID", font);
        inputId.draw(window);

        drawLabel("Medicines:", 40, 195, 13, MediColor::TEXT_DARK);
        inputMedicines.draw(window);

        drawLabel("Notes:", 40, 255, 13, MediColor::TEXT_DARK);
        inputNotes.draw(window);

        btnConfirm.draw(window);
        drawStatusMessage();
    }

    void renderAddDoctor()
    {
        drawHeader("Add New Doctor");
        btnBack.draw(window);
        drawCard(20, 95, 860, 490);

        drawLabel("Doctor Name:", 255, 162, 13, MediColor::TEXT_DARK);
        inputDocName.draw(window);
        drawLabel("Specialization:", 255, 222, 13, MediColor::TEXT_DARK);
        inputDocSpec.draw(window);
        drawLabel("Contact (11 digits):", 255, 282, 13, MediColor::TEXT_DARK);
        inputDocContact.draw(window);
        drawLabel("Password (min 6 chars):", 255, 342, 13, MediColor::TEXT_DARK);
        inputDocPass.draw(window);
        drawLabel("Consultation Fee (PKR):", 255, 402, 13, MediColor::TEXT_DARK);
        inputDocFee.draw(window);

        btnConfirm.draw(window);
        drawStatusMessage();
    }

    void renderMessage()
    {
        drawHeader("MediCore");

        drawCard(150, 180, 600, 250);

        // Icon
        sf::CircleShape icon(40);
        icon.setFillColor(messageColor == MediColor::SUCCESS_GRN ?
            MediColor::SUCCESS_GRN : MediColor::ERROR_RED);
        icon.setPosition(410, 200);
        window.draw(icon);

        drawLabel(messageColor == MediColor::SUCCESS_GRN ? "?" : "!",
            428, 212, 30, sf::Color::White);

        drawLabel(messageText, 200, 290, 15, messageColor);

        btnConfirm.setup(300, 370, 300, 45, "OK",
            font, MediColor::PRIMARY, MediColor::PRIMARY_HOV, 17);
        btnConfirm.draw(window);
    }
};

#endif // GUI_H
