/**
 * @file structs.h
 * @brief Data structure definitions for all system entities
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef STRUCTS_H
#define STRUCTS_H

#include "constants.h"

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
    char emergency_contact[MAX_EMERGENCY_LEN]; // Name and phone of emergency contact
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

/* ==================== Time Slot Structure ==================== */
typedef struct TimeSlot {
    int slot_index;                         // 0-15 (representing time slots)
    char start_time[MAX_TIME_LEN];          // "08:00", "08:30", etc.
    char end_time[MAX_TIME_LEN];            // "08:30", "09:00", etc.
    int is_booked;                          // 0 = free, 1 = booked
    int patient_id;                         // ID of patient (if booked)
    int appointment_id;                     // ID of appointment (if booked)
} TimeSlot;

/* ==================== Doctor Schedule (for a single day) ==================== */
typedef struct DoctorSchedule {
    int doctor_id;
    char date[MAX_DATE_LEN];
    TimeSlot slots[MAX_TIME_SLOTS];
} DoctorSchedule;

/* ==================== Appointment Structure ==================== */
typedef struct Appointment {
    int appointment_id;                     // Unique auto-generated ID
    int patient_id;                         // Reference to patient
    int doctor_id;                          // Reference to doctor
    char date[MAX_DATE_LEN];                // Appointment date (YYYY-MM-DD)
    int time_slot;                          // Index of time slot (0-15)
    char status[MAX_STATUS_LEN];            // "Scheduled", "Completed", "Cancelled", "No-Show"
    char reason[MAX_REASON_LEN];            // Reason for visit
    char created_at[MAX_DATETIME_LEN];      // Timestamp of booking
    struct Appointment* next;               // Pointer to next appointment (linked list)
} Appointment;

/* ==================== Visit Record Structure ==================== */
typedef struct VisitRecord {
    int visit_id;                           // Unique ID
    int appointment_id;                     // Reference to appointment
    int patient_id;                         // Reference to patient
    int doctor_id;                          // Reference to doctor
    char visit_date[MAX_DATE_LEN];          // Date of visit
    char symptoms[MAX_SYMPTOMS_LEN];        // Patient's reported symptoms
    char diagnosis[MAX_DIAGNOSIS_LEN];      // Doctor's diagnosis
    char prescription[MAX_PRESCRIPTION_LEN]; // Medications prescribed
    char notes[MAX_NOTES_LEN];              // Additional doctor notes
    int follow_up_needed;                   // 1 = yes, 0 = no
    char follow_up_date[MAX_DATE_LEN];      // Recommended follow-up date
    struct VisitRecord* next;               // Pointer to next record (linked list)
} VisitRecord;

/* ==================== Waiting Queue Node Structure ==================== */
typedef struct QueueNode {
    int patient_id;                         // Patient in queue
    int doctor_id;                          // Which doctor they're waiting for
    int appointment_id;                     // Associated appointment (0 if walk-in)
    char arrival_time[MAX_TIME_LEN];        // When they checked in
    int priority;                           // 1 = emergency, 2 = appointment, 3 = walk-in
    struct QueueNode* next;                 // Next in queue
} QueueNode;

/* ==================== Waiting Queue Structure ==================== */
typedef struct WaitingQueue {
    QueueNode* front;                       // Front of queue
    QueueNode* rear;                        // Rear of queue
    int count;                              // Number of patients in queue
} WaitingQueue;

/* ==================== Statistics Structure ==================== */
typedef struct Statistics {
    int total_patients;
    int total_doctors;
    int total_appointments;
    int completed_appointments;
    int cancelled_appointments;
    int no_show_appointments;
    int total_visits;
} Statistics;

#endif /* STRUCTS_H */
