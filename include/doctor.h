/**
 * @file doctor.h
 * @brief Doctor management function declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef DOCTOR_H
#define DOCTOR_H

#include "structs.h"

/* ==================== Doctor CRUD Operations ==================== */

/**
 * Add a new doctor (interactive)
 * @return Pointer to new doctor or NULL on error
 */
Doctor* add_doctor(void);

/**
 * Create a doctor with provided data (non-interactive)
 * @param first_name First name
 * @param last_name Last name
 * @param specialty Specialty
 * @param phone Phone number
 * @param email Email
 * @param room_number Room number
 * @return Pointer to new doctor or NULL on error
 */
Doctor* create_doctor(const char* first_name, const char* last_name,
                     const char* specialty, const char* phone,
                     const char* email, const char* room_number);

/**
 * Update doctor information
 * @param doctor_id Doctor ID to update
 * @return SUCCESS or error code
 */
int update_doctor(int doctor_id);

/**
 * Delete doctor by ID
 * @param doctor_id Doctor ID to delete
 * @return SUCCESS or error code
 */
int delete_doctor(int doctor_id);

/* ==================== Doctor Search Operations ==================== */

/**
 * Search doctor by ID
 * @param doctor_id Doctor ID
 * @return Pointer to doctor or NULL if not found
 */
Doctor* search_doctor_by_id(int doctor_id);

/**
 * Search doctors by specialty
 * @param specialty Specialty to search
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of doctors found
 */
int search_doctors_by_specialty(const char* specialty, Doctor** results, int max_results);

/**
 * Search doctors by name
 * @param name Name to search
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of doctors found
 */
int search_doctors_by_name(const char* name, Doctor** results, int max_results);

/* ==================== Doctor Availability Operations ==================== */

/**
 * Set doctor availability status
 * @param doctor_id Doctor ID
 * @param available 1 for available, 0 for unavailable
 * @return SUCCESS or error code
 */
int set_doctor_availability(int doctor_id, int available);

/**
 * Get all available doctors
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of available doctors
 */
int get_available_doctors(Doctor** results, int max_results);

/**
 * Check if doctor is available
 * @param doctor_id Doctor ID
 * @return 1 if available, 0 otherwise
 */
int is_doctor_available(int doctor_id);

/* ==================== Doctor Display Operations ==================== */

/**
 * Display doctor details
 * @param doctor Doctor to display
 */
void display_doctor(const Doctor* doctor);

/**
 * Display doctor in short format
 * @param doctor Doctor to display
 */
void display_doctor_short(const Doctor* doctor);

/**
 * List all doctors
 */
void list_all_doctors(void);

/**
 * List doctors by specialty
 * @param specialty Specialty to filter
 */
void list_doctors_by_specialty(const char* specialty);

/**
 * Interactive doctor management menu
 */
void doctor_management_menu(void);

/* ==================== Doctor Utility Operations ==================== */

/**
 * Check if doctor ID exists
 * @param doctor_id Doctor ID
 * @return 1 if exists, 0 otherwise
 */
int doctor_exists(int doctor_id);

/**
 * Get total doctor count
 * @return Number of doctors
 */
int get_doctor_count(void);

/**
 * Add doctor to linked list
 * @param doctor Doctor to add
 */
void add_doctor_to_list(Doctor* doctor);

/**
 * Get unique specialties list
 * @param specialties Array to store specialties
 * @param max_specialties Maximum specialties
 * @return Number of unique specialties
 */
int get_specialties_list(char specialties[][MAX_SPECIALTY_LEN], int max_specialties);

#endif /* DOCTOR_H */
