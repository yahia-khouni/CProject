/**
 * @file visit.h
 * @brief Visit record management function declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef VISIT_H
#define VISIT_H

#include "structs.h"

/* ==================== Visit Record CRUD Operations ==================== */

/**
 * Create a new visit record (interactive)
 * @param appointment_id Appointment ID to create visit for
 * @return Pointer to new visit record or NULL on error
 */
VisitRecord* create_visit_record(int appointment_id);

/**
 * Create visit record with provided data (non-interactive)
 * @param appointment_id Appointment ID
 * @param symptoms Symptoms
 * @param diagnosis Diagnosis
 * @param prescription Prescription
 * @param notes Doctor's notes
 * @param follow_up_needed Whether follow-up is needed
 * @param follow_up_date Follow-up date (if needed)
 * @return Pointer to new visit record or NULL on error
 */
VisitRecord* add_visit_record(int appointment_id, const char* symptoms,
                              const char* diagnosis, const char* prescription,
                              const char* notes, int follow_up_needed,
                              const char* follow_up_date);

/**
 * Update visit notes
 * @param visit_id Visit ID
 * @return SUCCESS or error code
 */
int update_visit_notes(int visit_id);

/**
 * Delete visit record
 * @param visit_id Visit ID
 * @return SUCCESS or error code
 */
int delete_visit_record(int visit_id);

/* ==================== Visit Record Search Operations ==================== */

/**
 * Search visit record by ID
 * @param visit_id Visit ID
 * @return Pointer to visit record or NULL
 */
VisitRecord* search_visit_by_id(int visit_id);

/**
 * Search visit by appointment ID
 * @param appointment_id Appointment ID
 * @return Pointer to visit record or NULL
 */
VisitRecord* search_visit_by_appointment(int appointment_id);

/**
 * Get patient's visit history
 * @param patient_id Patient ID
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of visits found
 */
int get_patient_history(int patient_id, VisitRecord** results, int max_results);

/**
 * Get visits by doctor
 * @param doctor_id Doctor ID
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of visits found
 */
int get_visits_by_doctor(int doctor_id, VisitRecord** results, int max_results);

/**
 * Get visits by date range
 * @param start_date Start date
 * @param end_date End date
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of visits found
 */
int get_visits_by_date_range(const char* start_date, const char* end_date,
                             VisitRecord** results, int max_results);

/**
 * Get visits needing follow-up
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of visits found
 */
int get_pending_followups(VisitRecord** results, int max_results);

/* ==================== Visit Record Display Operations ==================== */

/**
 * Display visit record details
 * @param visit Visit record to display
 */
void display_visit_record(const VisitRecord* visit);

/**
 * Display visit in short format
 * @param visit Visit record to display
 */
void display_visit_short(const VisitRecord* visit);

/**
 * Display full patient medical history
 * @param patient_id Patient ID
 */
void display_patient_history(int patient_id);

/**
 * Interactive visit record menu (for doctors)
 */
void visit_record_menu(void);

/* ==================== Visit Record Utility Operations ==================== */

/**
 * Check if visit ID exists
 * @param visit_id Visit ID
 * @return 1 if exists, 0 otherwise
 */
int visit_exists(int visit_id);

/**
 * Get total visit count
 * @return Number of visits
 */
int get_visit_count(void);

/**
 * Add visit to linked list
 * @param visit Visit to add
 */
void add_visit_to_list(VisitRecord* visit);

/**
 * Generate patient history report string
 * @param patient_id Patient ID
 * @param buffer Output buffer
 * @param buffer_size Buffer size
 * @return Length of generated report
 */
int generate_patient_history_report(int patient_id, char* buffer, int buffer_size);

#endif /* VISIT_H */
