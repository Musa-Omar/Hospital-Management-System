# MediCore Hospital Management System

## Course
Object Oriented Programming (OOP) — Spring 2026
Section: BCS-2G

## Description
A Hospital Management System built in C++ using OOP principles.
Supports three user roles: Patient, Doctor, and Admin.
Features appointment booking, billing, prescriptions, and SFML GUI.

## How to Compile and Run

### Requirements
- Visual Studio 2022
- SFML 2.5.1 (64-bit)

### Steps
1. Open `OOP-Project.sln` in Visual Studio
2. Make sure SFML is linked in Project Properties
3. Press Ctrl + F5 to build and run

### Login Credentials (default)
- Admin  → ID: 1  Password: admin123
- Doctor → ID: 1  Password: doc123
- Patient→ ID: 1  Password: pass123

## Features
- Patient: Book/Cancel appointments, Pay bills, Top up balance
- Doctor: View today's appointments, Write prescriptions
- Admin: Add/Remove doctors, Daily reports, Security log
- SFML GUI: Blue/White hospital themed interface
- File persistence: All data saved in .txt files

## GitHub Repository
[Paste your GitHub link here after uploading]

## Classes Implemented
- Person (abstract base)
- Patient, Doctor, Admin
- Appointment, Bill, Prescription
- Storage<T> (template)
- FileHandler, Validator
- HospitalException hierarchy