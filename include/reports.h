/**
 * @file reports.h
 * @brief Report generation function declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef REPORTS_H
#define REPORTS_H

#include "structs.h"

/* ==================== Daily Reports ==================== */

/**
 * Generate daily report for a specific date
 * @param date Date for report (YYYY-MM-DD)
 */
void generate_daily_report(const char* date);

/**
 * Generate today's report
 */
void generate_today_report(void);

/* ==================== Patient Reports ==================== */

/**
 * Export patient medical history to file
 * @param patient_id Patient ID
 * @return SUCCESS or error code
 */
int export_patient_history_report(int patient_id);

/**
 * Generate patient summary report
 * @param patient_id Patient ID
 */
void generate_patient_summary(int patient_id);

/* ==================== Doctor Reports ==================== */

/**
 * Generate doctor workload report
 * @param doctor_id Doctor ID
 * @param start_date Start date
 * @param end_date End date
 */
void generate_doctor_workload(int doctor_id, const char* start_date, const char* end_date);

/**
 * Generate all doctors workload summary
 */
void generate_doctors_summary(void);

/* ==================== Statistics Reports ==================== */

/**
 * Display overall system statistics
 */
void display_system_statistics(void);

/**
 * Display appointment statistics
 */
void display_appointment_statistics(void);

/**
 * Display patient statistics
 */
void display_patient_statistics(void);

/**
 * Display doctor statistics
 */
void display_doctor_statistics(void);

/* ==================== Specialized Reports ==================== */

/**
 * Generate upcoming appointments report
 * @param days Number of days to look ahead
 */
void generate_upcoming_appointments(int days);

/**
 * Generate pending follow-ups report
 */
void generate_followup_report(void);

/**
 * Generate no-show report for a date range
 * @param start_date Start date
 * @param end_date End date
 */
void generate_noshow_report(const char* start_date, const char* end_date);

/**
 * Generate cancellation report
 * @param start_date Start date
 * @param end_date End date
 */
void generate_cancellation_report(const char* start_date, const char* end_date);

/* ==================== Report Menu ==================== */

/**
 * Interactive reports menu
 */
void reports_menu(void);

#endif /* REPORTS_H */
