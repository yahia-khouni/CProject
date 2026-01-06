/**
 * @file constants.h
 * @brief System constants, limits, and error codes
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef CONSTANTS_H
#define CONSTANTS_H

/* ==================== System Limits ==================== */
#define MAX_TIME_SLOTS      16      // 8 hours / 30 min = 16 slots
#define MAX_DOCTORS         50
#define SLOT_DURATION       30      // minutes

/* ==================== String Buffer Sizes ==================== */
#define MAX_NAME_LEN        50
#define MAX_PHONE_LEN       15
#define MAX_EMAIL_LEN       50
#define MAX_ADDRESS_LEN     100
#define MAX_NATIONAL_ID_LEN 20
#define MAX_BLOOD_TYPE_LEN  4
#define MAX_EMERGENCY_LEN   50
#define MAX_DATE_LEN        11      // YYYY-MM-DD + null
#define MAX_TIME_LEN        6       // HH:MM + null
#define MAX_DATETIME_LEN    20      // YYYY-MM-DD HH:MM + null
#define MAX_STATUS_LEN      15
#define MAX_REASON_LEN      100
#define MAX_SPECIALTY_LEN   50
#define MAX_ROOM_LEN        10
#define MAX_SYMPTOMS_LEN    200
#define MAX_DIAGNOSIS_LEN   200
#define MAX_PRESCRIPTION_LEN 300
#define MAX_NOTES_LEN       500
#define MAX_LINE_LEN        1024
#define MAX_PATH_LEN        256

/* ==================== ID Ranges ==================== */
#define PATIENT_ID_START    1001
#define DOCTOR_ID_START     101
#define APPOINTMENT_ID_START 5001
#define VISIT_ID_START      8001

/* ==================== File Paths ==================== */
#define DATA_DIR            "data/hospital_data/"
#define PATIENTS_FILE       "data/hospital_data/patients.txt"
#define DOCTORS_FILE        "data/hospital_data/doctors.txt"
#define APPOINTMENTS_FILE   "data/hospital_data/appointments.txt"
#define VISITS_FILE         "data/hospital_data/visits.txt"
#define CONFIG_FILE         "data/hospital_data/config.txt"
#define SCHEDULES_DIR       "data/hospital_data/schedules/"
#define REPORTS_DIR         "data/hospital_data/reports/"

/* ==================== Operating Hours ==================== */
#define CLINIC_OPEN_HOUR    8
#define CLINIC_OPEN_MIN     0
#define CLINIC_CLOSE_HOUR   16
#define CLINIC_CLOSE_MIN    0

/* ==================== Priority Levels (Queue) ==================== */
#define PRIORITY_EMERGENCY  1
#define PRIORITY_APPOINTMENT 2
#define PRIORITY_WALKIN     3

/* ==================== Appointment Status ==================== */
#define STATUS_SCHEDULED    "Scheduled"
#define STATUS_COMPLETED    "Completed"
#define STATUS_CANCELLED    "Cancelled"
#define STATUS_NO_SHOW      "No-Show"

/* ==================== Gender Codes ==================== */
#define GENDER_MALE         'M'
#define GENDER_FEMALE       'F'
#define GENDER_OTHER        'O'

/* ==================== User Roles ==================== */
typedef enum {
    ROLE_RECEPTIONIST = 1,
    ROLE_DOCTOR = 2,
    ROLE_ADMIN = 3
} UserRole;

/* ==================== Error Codes ==================== */
typedef enum {
    SUCCESS = 0,
    ERR_FILE_NOT_FOUND = -1,
    ERR_FILE_WRITE = -2,
    ERR_MEMORY_ALLOC = -3,
    ERR_INVALID_INPUT = -4,
    ERR_NOT_FOUND = -5,
    ERR_DUPLICATE = -6,
    ERR_SLOT_UNAVAILABLE = -7,
    ERR_CONFLICT = -8,
    ERR_INVALID_DATE = -9,
    ERR_INVALID_TIME = -10,
    ERR_QUEUE_EMPTY = -11,
    ERR_DOCTOR_UNAVAILABLE = -12
} ErrorCode;

/* ==================== Boolean Values ==================== */
#define TRUE    1
#define FALSE   0

/* ==================== Menu Options ==================== */
#define MENU_EXIT           0

/* Receptionist Menu */
#define MENU_REGISTER_PATIENT   1
#define MENU_SEARCH_PATIENT     2
#define MENU_BOOK_APPOINTMENT   3
#define MENU_CANCEL_APPOINTMENT 4
#define MENU_CHECK_IN_PATIENT   5
#define MENU_VIEW_QUEUE         6

/* Doctor Menu */
#define MENU_VIEW_SCHEDULE      1
#define MENU_VIEW_PATIENT_HIST  2
#define MENU_ADD_VISIT_NOTES    3
#define MENU_COMPLETE_APPT      4

/* Admin Menu */
#define MENU_MANAGE_DOCTORS     1
#define MENU_GENERATE_REPORTS   2
#define MENU_VIEW_STATISTICS    3
#define MENU_MANAGE_PATIENTS    4
#define MENU_MANAGE_APPOINTMENTS 5

#endif /* CONSTANTS_H */
