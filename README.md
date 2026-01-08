# 🏥 Hospital Management System

A simplified command-line Hospital/Clinic Appointment & Patient Records System written in C.

## 📋 Features

- **Patient Management**: Register, search, update, delete patients
- **Doctor Management**: Add, list, delete doctors
- **Appointments**: Book, cancel, complete appointments with time slots
- **Waiting Queue**: Simple FIFO queue for patient check-in
- **Three User Roles**: Receptionist, Doctor, Administrator
- **Data Persistence**: Saves to text files automatically

## 📁 Project Structure

```
cproject/
├── include/
│   ├── structs.h        # Data structures (Patient, Doctor, Appointment, QueueNode)
│   ├── hospital.h       # Main header (constants, utilities, menus, file I/O)
│   ├── patient.h        # Patient functions
│   ├── doctor.h         # Doctor functions
│   └── appointment.h    # Appointment functions
├── src/
│   ├── main.c           # Entry point (~90 lines)
│   ├── hospital.c       # Core functions (~550 lines)
│   ├── patient.c        # Patient CRUD (~220 lines)
│   ├── doctor.c         # Doctor CRUD (~200 lines)
│   └── appointment.c    # Appointment CRUD (~250 lines)
├── data/hospital_data/  # Data files
├── Makefile
└── README.md
```

**Total: ~1,300 lines of C code** (10 files)

## 🔧 Building

### Using GCC directly (Windows PowerShell):

```powershell
# Create directories
mkdir obj, bin -Force

# Compile
gcc -Wall -Iinclude -c src/hospital.c -o obj/hospital.o
gcc -Wall -Iinclude -c src/patient.c -o obj/patient.o
gcc -Wall -Iinclude -c src/doctor.c -o obj/doctor.o
gcc -Wall -Iinclude -c src/appointment.c -o obj/appointment.o
gcc -Wall -Iinclude -c src/main.c -o obj/main.o

# Link
gcc -o bin/hospital.exe obj/*.o
```

### Using Make (if available):

```bash
make        # Build
make run    # Build and run
make clean  # Clean build files
```

## 🚀 Running

```bash
.\bin\hospital.exe
```

## 👤 User Roles

### Receptionist (6 options)
1. Register New Patient
2. Search Patient
3. Book Appointment
4. Cancel Appointment
5. View Waiting Queue
6. Call Next Patient

### Doctor (4 options)
1. View Today's Appointments
2. View Patient Info
3. Complete Appointment
4. View My Queue

### Administrator (5 options)
1. Manage Patients (List/Add/Delete)
2. Manage Doctors (List/Add/Delete)
3. View Appointments
4. System Statistics
5. Save All Data

## ⏰ Time Slots

16 slots per day (30 minutes each):

| Slot | Time  | Slot | Time  |
|------|-------|------|-------|
| 0    | 08:00 | 8    | 12:00 |
| 1    | 08:30 | 9    | 12:30 |
| 2    | 09:00 | 10   | 13:00 |
| 3    | 09:30 | 11   | 13:30 |
| 4    | 10:00 | 12   | 14:00 |
| 5    | 10:30 | 13   | 14:30 |
| 6    | 11:00 | 14   | 15:00 |
| 7    | 11:30 | 15   | 15:30 |

## 💾 Data Files

All data stored in `data/hospital_data/`:
- `patients.txt` - Patient records
- `doctors.txt` - Doctor records  
- `appointments.txt` - Appointment records

Format: Pipe-delimited (`|`) text files.

## 📝 License

Educational project for C programming course.
