/**
 * @file globals.h
 * @brief Global variables and linked list head declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef GLOBALS_H
#define GLOBALS_H

#include "structs.h"

/* ==================== Linked List Heads ==================== */
extern Patient* patient_list_head;
extern Doctor* doctor_list_head;
extern Appointment* appointment_list_head;
extern VisitRecord* visit_list_head;

/* ==================== Waiting Queue ==================== */
extern WaitingQueue waiting_queue;

/* ==================== ID Counters ==================== */
extern int next_patient_id;
extern int next_doctor_id;
extern int next_appointment_id;
extern int next_visit_id;

/* ==================== Current User Role ==================== */
extern UserRole current_user_role;
extern int current_doctor_id;  // If logged in as doctor

/* ==================== System State ==================== */
extern int system_running;
extern char current_date[MAX_DATE_LEN];

/* ==================== Statistics ==================== */
extern Statistics system_stats;

#endif /* GLOBALS_H */
