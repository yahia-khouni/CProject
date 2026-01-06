/**
 * @file patient.h
 * @brief Patient management function declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef PATIENT_H
#define PATIENT_H

#include "structs.h"

/* ==================== Patient CRUD Operations ==================== */

/**
 * Register a new patient
 * @return Pointer to new patient or NULL on error
 */
Patient* register_patient(void);

/**
 * Create a patient with provided data (non-interactive)
 * @param national_id National ID
 * @param first_name First name
 * @param last_name Last name
 * @param dob Date of birth
 * @param gender Gender (M/F/O)
 * @param phone Phone number
 * @param address Address
 * @param blood_type Blood type
 * @param emergency_contact Emergency contact
 * @return Pointer to new patient or NULL on error
 */
Patient* create_patient(const char* national_id, const char* first_name, 
                       const char* last_name, const char* dob, char gender,
                       const char* phone, const char* address, 
                       const char* blood_type, const char* emergency_contact);

/**
 * Update patient information
 * @param patient_id Patient ID to update
 * @return SUCCESS or error code
 */
int update_patient(int patient_id);

/**
 * Delete patient by ID
 * @param patient_id Patient ID to delete
 * @return SUCCESS or error code
 */
int delete_patient(int patient_id);

/* ==================== Patient Search Operations ==================== */

/**
 * Search patient by ID
 * @param patient_id Patient ID
 * @return Pointer to patient or NULL if not found
 */
Patient* search_patient_by_id(int patient_id);

/**
 * Search patient by national ID
 * @param national_id National ID
 * @return Pointer to patient or NULL if not found
 */
Patient* search_patient_by_national_id(const char* national_id);

/**
 * Search patients by name (partial match)
 * @param name Name to search for
 * @param results Array to store results
 * @param max_results Maximum number of results
 * @return Number of patients found
 */
int search_patients_by_name(const char* name, Patient** results, int max_results);

/* ==================== Patient Display Operations ==================== */

/**
 * Display patient details
 * @param patient Patient to display
 */
void display_patient(const Patient* patient);

/**
 * Display patient details in short format (one line)
 * @param patient Patient to display
 */
void display_patient_short(const Patient* patient);

/**
 * List all patients
 */
void list_all_patients(void);

/**
 * Interactive patient search menu
 */
void patient_search_menu(void);

/* ==================== Patient Utility Operations ==================== */

/**
 * Check if patient ID exists
 * @param patient_id Patient ID to check
 * @return 1 if exists, 0 otherwise
 */
int patient_exists(int patient_id);

/**
 * Check if national ID is already registered
 * @param national_id National ID to check
 * @return 1 if exists, 0 otherwise
 */
int national_id_exists(const char* national_id);

/**
 * Get total patient count
 * @return Number of patients
 */
int get_patient_count(void);

/**
 * Add patient to linked list
 * @param patient Patient to add
 */
void add_patient_to_list(Patient* patient);

#endif /* PATIENT_H */
