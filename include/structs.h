/**
 * @file structs.h
 * @brief Data structure definitions for all system entities
 * 
 * Hospital Management System - Simplified Version
 */

#ifndef STRUCTS_H
#define STRUCTS_H

/* String Buffer Sizes (needed for struct definitions) */
#define MAX_NAME_LEN        50
#define MAX_PHONE_LEN       15
#define MAX_ADDRESS_LEN     100
#define MAX_NATIONAL_ID_LEN 20
#define MAX_BLOOD_TYPE_LEN  4
#define MAX_DATE_LEN        11
#define MAX_TIME_LEN        6
#define MAX_REASON_LEN      100
#define MAX_SPECIALTY_LEN   50
#define MAX_ROOM_LEN        10
#define MAX_EMAIL_LEN       50
#define MAX_STATUS_LEN      15
#define MAX_EMERGENCY_LEN   50
#define MAX_TIME_SLOTS      16

/* ==================== User Role Enum ==================== */
typedef enum {
    ROLE_RECEPTIONIST = 1,
    ROLE_DOCTOR = 2,
    ROLE_ADMIN = 3
} UserRole;

/* ==================== Patient Structure ==================== */
typedef struct Patient {
    int patient_id;                         // Unique auto-generated ID (1001, 1002...)
    char national_id[MAX_NATIONAL_ID_LEN];  // Government ID for uniqueness
    char first_name[MAX_NAME_LEN];          // Patient's first name
    char last_name[MAX_NAME_LEN];           // Patient's last name
    char date_of_birth[MAX_DATE_LEN];       // Format: YYYY-MM-DD
    char gender;                            // 'M' / 'F' / 'O'
    char phone[MAX_PHONE_LEN];              // Contact number
    char address[MAX_ADDRESS_LEN];          // Home address
    char blood_type[MAX_BLOOD_TYPE_LEN];    // A+, B-, O+, AB-, etc.
    char emergency_contact[MAX_EMERGENCY_LEN]; // Emergency contact info
    char registration_date[MAX_DATE_LEN];   // When patient was registered
    struct Patient* next;                   // Pointer to next patient (linked list)
} Patient;

/* ==================== Doctor Structure ==================== */
typedef struct Doctor {
    int doctor_id;                          // Unique ID (101, 102...)
    char first_name[MAX_NAME_LEN];          // Doctor's first name
    char last_name[MAX_NAME_LEN];           // Doctor's last name
    char specialty[MAX_SPECIALTY_LEN];      // Cardiology, Pediatrics, General, etc.
    char phone[MAX_PHONE_LEN];              // Contact number
    char email[MAX_EMAIL_LEN];              // Professional email
    char room_number[MAX_ROOM_LEN];         // Consultation room
    int is_available;                       // 1 = active, 0 = on leave
    struct Doctor* next;                    // Pointer to next doctor (linked list)
} Doctor;

/* ==================== Appointment Structure ==================== */
typedef struct Appointment {
    int appointment_id;                     // Unique auto-generated ID
    int patient_id;                         // Reference to patient
    int doctor_id;                          // Reference to doctor
    char date[MAX_DATE_LEN];                // Appointment date (YYYY-MM-DD)
    int time_slot;                          // Index of time slot (0-15)
    char status[MAX_STATUS_LEN];            // "Scheduled", "Completed", "Cancelled"
    char reason[MAX_REASON_LEN];            // Reason for visit
    struct Appointment* next;               // Pointer to next appointment (linked list)
} Appointment;

/* ==================== Waiting Queue Node (Simple FIFO) ==================== */
typedef struct QueueNode {
    int patient_id;                         // Patient in queue
    int doctor_id;                          // Which doctor they're waiting for
    char arrival_time[MAX_TIME_LEN];        // When they checked in
    struct QueueNode* next;                 // Next in queue
} QueueNode;

#endif /* STRUCTS_H */
