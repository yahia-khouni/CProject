# 🏥 Hospital Management System

A comprehensive command-line Hospital/Clinic Appointment & Patient Records System written in C.

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Requirements](#requirements)
- [Building the Project](#building-the-project)
- [Running the Application](#running-the-application)
- [User Roles](#user-roles)
- [Data Storage](#data-storage)
- [Module Documentation](#module-documentation)

---

## Overview

This system provides a complete solution for managing hospital operations including:
- Patient registration and records management
- Doctor management and scheduling
- Appointment booking with conflict detection
- Visit history and medical records tracking
- Priority-based waiting room queue
- Administrative reporting and statistics

The application uses a modular architecture with linked lists for dynamic data management and file-based persistence using pipe-delimited text files.

---

## Features

### Patient Management
- ✅ Register new patients with complete information
- ✅ Search patients by ID, National ID, or name
- ✅ Update patient information
- ✅ View patient history and visit records
- ✅ Delete patient records

### Doctor Management
- ✅ Add/remove doctors from the system
- ✅ Manage doctor specialties and availability
- ✅ Assign room numbers
- ✅ Track doctor workload

### Appointment System
- ✅ Book appointments with available time slots
- ✅ Automatic conflict detection
- ✅ Reschedule and cancel appointments
- ✅ 16 time slots per day (08:00 - 16:00, 30-minute intervals)
- ✅ View daily appointment schedules

### Waiting Room Queue
- ✅ Priority-based queue (Emergency > Scheduled > Walk-in)
- ✅ Check-in patients with appointments
- ✅ Handle walk-in and emergency patients
- ✅ Call next patient functionality
- ✅ Real-time queue statistics

### Visit Records
- ✅ Create visit records from appointments
- ✅ Record diagnosis and treatment notes
- ✅ Track prescriptions and follow-up dates
- ✅ View complete patient medical history

### Reports & Statistics
- ✅ Daily appointment reports
- ✅ Patient summary reports
- ✅ Doctor workload analysis
- ✅ System-wide statistics
- ✅ Export reports to files

---

## Project Structure

```
cproject/
├── bin/                      # Compiled executable
│   └── hospital.exe
├── data/                     # Data storage
│   └── hospital_data/
│       ├── patients.txt      # Patient records
│       ├── doctors.txt       # Doctor records
│       ├── appointments.txt  # Appointment records
│       ├── visits.txt        # Visit records
│       ├── config.txt        # System configuration
│       ├── schedules/        # Daily doctor schedules
│       └── reports/          # Generated reports
├── include/                  # Header files
│   ├── constants.h           # System constants and limits
│   ├── structs.h             # Data structure definitions
│   ├── globals.h             # Global variable declarations
│   ├── utils.h               # Utility function declarations
│   ├── file_io.h             # File I/O declarations
│   ├── patient.h             # Patient module declarations
│   ├── doctor.h              # Doctor module declarations
│   ├── appointment.h         # Appointment module declarations
│   ├── visit.h               # Visit record declarations
│   ├── schedule.h            # Schedule module declarations
│   ├── queue.h               # Queue module declarations
│   ├── reports.h             # Reports module declarations
│   └── menu.h                # Menu system declarations
├── src/                      # Source files
│   ├── main.c                # Entry point
│   ├── utils.c               # Utility functions
│   ├── file_io.c             # File I/O operations
│   ├── patient.c             # Patient management
│   ├── doctor.c              # Doctor management
│   ├── appointment.c         # Appointment handling
│   ├── visit.c               # Visit record management
│   ├── schedule.c            # Schedule management
│   ├── queue.c               # Waiting queue operations
│   ├── reports.c             # Report generation
│   └── menu.c                # User interface menus
├── obj/                      # Object files (generated)
├── Makefile                  # Build configuration
├── README.md                 # This file
└── DATASTRUCTURES.md         # Data structures documentation
```

---

## Requirements

### Compiler
- GCC (MinGW on Windows, GCC on Linux/macOS)
- C99 or later standard

### Build Tools
- Make (optional, for using Makefile)
- Or direct GCC compilation

---

## Building the Project

### Using Make (if available)

```bash
# Build the project
make

# Clean build files
make clean

# Rebuild from scratch
make rebuild

# Build with debug symbols
make debug
```

### Manual Compilation (Windows PowerShell)

```powershell
# Create output directories
New-Item -ItemType Directory -Force -Path obj, bin

# Compile all source files
gcc -Wall -Wextra -g -Iinclude -c src/utils.c -o obj/utils.o
gcc -Wall -Wextra -g -Iinclude -c src/file_io.c -o obj/file_io.o
gcc -Wall -Wextra -g -Iinclude -c src/patient.c -o obj/patient.o
gcc -Wall -Wextra -g -Iinclude -c src/doctor.c -o obj/doctor.o
gcc -Wall -Wextra -g -Iinclude -c src/appointment.c -o obj/appointment.o
gcc -Wall -Wextra -g -Iinclude -c src/visit.c -o obj/visit.o
gcc -Wall -Wextra -g -Iinclude -c src/schedule.c -o obj/schedule.o
gcc -Wall -Wextra -g -Iinclude -c src/queue.c -o obj/queue.o
gcc -Wall -Wextra -g -Iinclude -c src/reports.c -o obj/reports.o
gcc -Wall -Wextra -g -Iinclude -c src/menu.c -o obj/menu.o
gcc -Wall -Wextra -g -Iinclude -c src/main.c -o obj/main.o

# Link all object files
gcc -o bin/hospital.exe obj/*.o
```

### Manual Compilation (Linux/macOS)

```bash
# Create output directories
mkdir -p obj bin

# Compile and link
gcc -Wall -Wextra -g -Iinclude src/*.c -o bin/hospital
```

---

## Running the Application

```bash
# Windows
.\bin\hospital.exe

# Linux/macOS
./bin/hospital
```

On first run, the system will:
1. Create necessary data directories
2. Initialize data files
3. Generate sample doctors and patients
4. Present the role selection menu

---

## User Roles

### 1. Receptionist
Primary responsibilities:
- Register new patients
- Book and cancel appointments
- Manage waiting room queue
- Check-in patients

### 2. Doctor
Primary responsibilities:
- View personal schedule
- Access patient history
- Add visit notes and diagnoses
- Mark appointments as completed or no-show

### 3. Administrator
Full system access including:
- All receptionist and doctor functions
- Doctor management (add/remove)
- Generate reports and statistics
- System configuration

---

## Data Storage

All data is stored in pipe-delimited (`|`) text files in the `data/hospital_data/` directory.

### File Formats

**patients.txt**
```
ID|NationalID|FirstName|LastName|DOB|Gender|Phone|Address|BloodType|EmergencyContact|RegDate
```

**doctors.txt**
```
ID|FirstName|LastName|Specialty|Phone|Email|RoomNumber|IsActive
```

**appointments.txt**
```
ID|PatientID|DoctorID|Date|TimeSlot|Status|Reason|Notes|CreatedDate
```

**visits.txt**
```
ID|AppointmentID|PatientID|DoctorID|Date|Diagnosis|Treatment|Prescription|Notes|FollowUpDate
```

---

## Module Documentation

| Module | File | Description |
|--------|------|-------------|
| **Main** | main.c | Entry point, system initialization/shutdown |
| **Utils** | utils.c | Date/time, string manipulation, input handling |
| **File I/O** | file_io.c | Load/save operations for all entities |
| **Patient** | patient.c | CRUD operations for patient records |
| **Doctor** | doctor.c | Doctor management and availability |
| **Appointment** | appointment.c | Booking with conflict detection |
| **Visit** | visit.c | Medical visit record management |
| **Schedule** | schedule.c | Daily time slot management |
| **Queue** | queue.c | Priority-based waiting room |
| **Reports** | reports.c | Statistics and report generation |
| **Menu** | menu.c | Role-based user interface |

---

## Time Slots

The system uses 16 time slots per day:

| Slot | Time | Slot | Time |
|------|------|------|------|
| 0 | 08:00 | 8 | 12:00 |
| 1 | 08:30 | 9 | 12:30 |
| 2 | 09:00 | 10 | 13:00 |
| 3 | 09:30 | 11 | 13:30 |
| 4 | 10:00 | 12 | 14:00 |
| 5 | 10:30 | 13 | 14:30 |
| 6 | 11:00 | 14 | 15:00 |
| 7 | 11:30 | 15 | 15:30 |

---

## Error Codes

| Code | Meaning |
|------|---------|
| 0 | SUCCESS |
| -1 | ERR_FILE_NOT_FOUND |
| -2 | ERR_FILE_WRITE |
| -3 | ERR_MEMORY_ALLOC |
| -4 | ERR_INVALID_INPUT |
| -5 | ERR_NOT_FOUND |
| -6 | ERR_DUPLICATE |
| -7 | ERR_SLOT_TAKEN |
| -8 | ERR_INVALID_DATE |
| -9 | ERR_INVALID_TIME |
| -10 | ERR_QUEUE_EMPTY |
| -11 | ERR_QUEUE_FULL |

---

## License

This project was created for educational purposes as part of a C programming course.

---

## Author

Hospital Management System - C Programming Project
