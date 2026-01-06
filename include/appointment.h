/**
 * @file appointment.h
 * @brief Appointment management function declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include "structs.h"

/* ==================== Appointment CRUD Operations ==================== */

/**
 * Book a new appointment (interactive)
 * @return Pointer to new appointment or NULL on error
 */
Appointment* book_appointment(void);

/**
 * Create an appointment with provided data (non-interactive)
 * @param patient_id Patient ID
 * @param doctor_id Doctor ID
 * @param date Appointment date
 * @param time_slot Time slot index
 * @param reason Reason for visit
 * @return Pointer to new appointment or NULL on error
 */
Appointment* create_appointment(int patient_id, int doctor_id, 
                                const char* date, int time_slot,
                                const char* reason);

/**
 * Reschedule an existing appointment
 * @param appointment_id Appointment ID
 * @return SUCCESS or error code
 */
int reschedule_appointment(int appointment_id);

/**
 * Cancel an appointment
 * @param appointment_id Appointment ID
 * @return SUCCESS or error code
 */
int cancel_appointment(int appointment_id);

/**
 * Mark appointment as completed
 * @param appointment_id Appointment ID
 * @return SUCCESS or error code
 */
int complete_appointment(int appointment_id);

/**
 * Mark appointment as no-show
 * @param appointment_id Appointment ID
 * @return SUCCESS or error code
 */
int mark_no_show(int appointment_id);

/**
 * Update appointment status
 * @param appointment_id Appointment ID
 * @param status New status
 * @return SUCCESS or error code
 */
int update_appointment_status(int appointment_id, const char* status);

/* ==================== Appointment Search Operations ==================== */

/**
 * Search appointment by ID
 * @param appointment_id Appointment ID
 * @return Pointer to appointment or NULL
 */
Appointment* search_appointment_by_id(int appointment_id);

/**
 * Get appointments by date
 * @param date Date to search
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of appointments found
 */
int get_appointments_by_date(const char* date, Appointment** results, int max_results);

/**
 * Get appointments by patient
 * @param patient_id Patient ID
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of appointments found
 */
int get_appointments_by_patient(int patient_id, Appointment** results, int max_results);

/**
 * Get appointments by doctor
 * @param doctor_id Doctor ID
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of appointments found
 */
int get_appointments_by_doctor(int doctor_id, Appointment** results, int max_results);

/**
 * Get appointments by doctor and date
 * @param doctor_id Doctor ID
 * @param date Date to search
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of appointments found
 */
int get_appointments_by_doctor_date(int doctor_id, const char* date, 
                                    Appointment** results, int max_results);

/**
 * Get today's appointments
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of appointments found
 */
int get_todays_appointments(Appointment** results, int max_results);

/* ==================== Slot Availability Operations ==================== */

/**
 * Check if a time slot is available
 * @param doctor_id Doctor ID
 * @param date Date to check
 * @param time_slot Time slot index
 * @return 1 if available, 0 if booked
 */
int check_slot_availability(int doctor_id, const char* date, int time_slot);

/**
 * Get available slots for a doctor on a date
 * @param doctor_id Doctor ID
 * @param date Date to check
 * @param available_slots Array to store available slot indices
 * @param max_slots Maximum slots
 * @return Number of available slots
 */
int get_available_slots(int doctor_id, const char* date, 
                       int* available_slots, int max_slots);

/**
 * Find next available slot for a doctor
 * @param doctor_id Doctor ID
 * @param date Starting date
 * @param out_date Output date of next available slot
 * @param out_slot Output slot index
 * @return SUCCESS if found, ERR_NOT_FOUND otherwise
 */
int find_next_available_slot(int doctor_id, const char* date,
                            char* out_date, int* out_slot);

/**
 * Detect scheduling conflicts
 * @param patient_id Patient ID
 * @param date Date to check
 * @param time_slot Time slot
 * @return 1 if conflict exists, 0 otherwise
 */
int detect_conflict(int patient_id, const char* date, int time_slot);

/* ==================== Appointment Display Operations ==================== */

/**
 * Display appointment details
 * @param appointment Appointment to display
 */
void display_appointment(const Appointment* appointment);

/**
 * Display appointment in short format
 * @param appointment Appointment to display
 */
void display_appointment_short(const Appointment* appointment);

/**
 * Display available time slots
 * @param doctor_id Doctor ID
 * @param date Date to display
 */
void display_available_slots(int doctor_id, const char* date);

/**
 * List appointments for a patient
 * @param patient_id Patient ID
 */
void list_patient_appointments(int patient_id);

/**
 * List appointments for a doctor on a date
 * @param doctor_id Doctor ID
 * @param date Date
 */
void list_doctor_appointments(int doctor_id, const char* date);

/**
 * Interactive appointment booking menu
 */
void appointment_booking_menu(void);

/**
 * Interactive appointment management menu
 */
void appointment_management_menu(void);

/* ==================== Appointment Utility Operations ==================== */

/**
 * Check if appointment ID exists
 * @param appointment_id Appointment ID
 * @return 1 if exists, 0 otherwise
 */
int appointment_exists(int appointment_id);

/**
 * Get total appointment count
 * @return Number of appointments
 */
int get_appointment_count(void);

/**
 * Add appointment to linked list
 * @param appointment Appointment to add
 */
void add_appointment_to_list(Appointment* appointment);

/**
 * Get appointment statistics
 * @param total Output total appointments
 * @param scheduled Output scheduled count
 * @param completed Output completed count
 * @param cancelled Output cancelled count
 * @param no_show Output no-show count
 */
void get_appointment_stats(int* total, int* scheduled, int* completed,
                          int* cancelled, int* no_show);

#endif /* APPOINTMENT_H */
