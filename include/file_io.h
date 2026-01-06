/**
 * @file file_io.h
 * @brief File I/O function declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef FILE_IO_H
#define FILE_IO_H

#include "structs.h"

/* ==================== Patient File Operations ==================== */

/**
 * Load all patients from file into linked list
 * @return Number of patients loaded, or negative error code
 */
int load_patients(void);

/**
 * Save all patients from linked list to file
 * @return SUCCESS or error code
 */
int save_patients(void);

/**
 * Append a single patient to file
 * @param patient Patient to append
 * @return SUCCESS or error code
 */
int append_patient(const Patient* patient);

/* ==================== Doctor File Operations ==================== */

/**
 * Load all doctors from file into linked list
 * @return Number of doctors loaded, or negative error code
 */
int load_doctors(void);

/**
 * Save all doctors from linked list to file
 * @return SUCCESS or error code
 */
int save_doctors(void);

/**
 * Append a single doctor to file
 * @param doctor Doctor to append
 * @return SUCCESS or error code
 */
int append_doctor(const Doctor* doctor);

/* ==================== Appointment File Operations ==================== */

/**
 * Load all appointments from file into linked list
 * @return Number of appointments loaded, or negative error code
 */
int load_appointments(void);

/**
 * Save all appointments from linked list to file
 * @return SUCCESS or error code
 */
int save_appointments(void);

/**
 * Append a single appointment to file
 * @param appointment Appointment to append
 * @return SUCCESS or error code
 */
int append_appointment(const Appointment* appointment);

/* ==================== Visit Record File Operations ==================== */

/**
 * Load all visit records from file into linked list
 * @return Number of records loaded, or negative error code
 */
int load_visits(void);

/**
 * Save all visit records from linked list to file
 * @return SUCCESS or error code
 */
int save_visits(void);

/**
 * Append a single visit record to file
 * @param visit Visit record to append
 * @return SUCCESS or error code
 */
int append_visit(const VisitRecord* visit);

/* ==================== Schedule File Operations ==================== */

/**
 * Load doctor schedule for a specific date
 * @param doctor_id Doctor ID
 * @param date Date (YYYY-MM-DD)
 * @param schedule Output schedule structure
 * @return SUCCESS or error code
 */
int load_schedule(int doctor_id, const char* date, DoctorSchedule* schedule);

/**
 * Save doctor schedule for a specific date
 * @param schedule Schedule to save
 * @return SUCCESS or error code
 */
int save_schedule(const DoctorSchedule* schedule);

/* ==================== Report File Operations ==================== */

/**
 * Write daily report to file
 * @param date Date for report
 * @param content Report content
 * @return SUCCESS or error code
 */
int write_daily_report(const char* date, const char* content);

/**
 * Export patient history to file
 * @param patient_id Patient ID
 * @param content History content
 * @return SUCCESS or error code
 */
int export_patient_history(int patient_id, const char* content);

/* ==================== Utility File Operations ==================== */

/**
 * Check if file exists
 * @param filepath Path to file
 * @return 1 if exists, 0 if not
 */
int file_exists(const char* filepath);

/**
 * Create file if it doesn't exist
 * @param filepath Path to file
 * @return SUCCESS or error code
 */
int ensure_file_exists(const char* filepath);

/**
 * Create directory if it doesn't exist
 * @param dirpath Path to directory
 * @return SUCCESS or error code
 */
int ensure_directory_exists(const char* dirpath);

/**
 * Initialize all data files (create if not exist)
 * @return SUCCESS or error code
 */
int init_data_files(void);

/**
 * Load all data from files
 * @return SUCCESS or error code
 */
int load_all_data(void);

/**
 * Save all data to files
 * @return SUCCESS or error code
 */
int save_all_data(void);

/* ==================== ID Counter Management ==================== */

/**
 * Update ID counters after loading data
 */
void update_id_counters(void);

#endif /* FILE_IO_H */
