/**
 * @file queue.h
 * @brief Waiting queue management function declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef QUEUE_H
#define QUEUE_H

#include "structs.h"

/* ==================== Queue Initialization ==================== */

/**
 * Initialize the waiting queue
 */
void init_waiting_queue(void);

/**
 * Clear the waiting queue
 */
void clear_waiting_queue(void);

/* ==================== Queue Operations ==================== */

/**
 * Add patient to waiting queue (priority-based insertion)
 * @param patient_id Patient ID
 * @param doctor_id Doctor ID
 * @param appointment_id Appointment ID (0 for walk-ins)
 * @param priority Priority level (1=emergency, 2=appointment, 3=walk-in)
 * @return SUCCESS or error code
 */
int enqueue_patient(int patient_id, int doctor_id, int appointment_id, int priority);

/**
 * Remove next patient from queue
 * @param out_patient_id Output patient ID
 * @param out_doctor_id Output doctor ID
 * @return SUCCESS or error code
 */
int dequeue_patient(int* out_patient_id, int* out_doctor_id);

/**
 * Check in patient with appointment
 * @param appointment_id Appointment ID
 * @return SUCCESS or error code
 */
int check_in_patient(int appointment_id);

/**
 * Check in walk-in patient
 * @param patient_id Patient ID
 * @param doctor_id Doctor ID
 * @return SUCCESS or error code
 */
int check_in_walkin(int patient_id, int doctor_id);

/**
 * Check in emergency patient
 * @param patient_id Patient ID
 * @param doctor_id Doctor ID
 * @return SUCCESS or error code
 */
int check_in_emergency(int patient_id, int doctor_id);

/**
 * Remove patient from queue (left without being seen)
 * @param patient_id Patient ID
 * @return SUCCESS or error code
 */
int remove_from_queue(int patient_id);

/**
 * Move patient to front of queue (emergency upgrade)
 * @param patient_id Patient ID
 * @return SUCCESS or error code
 */
int prioritize_patient(int patient_id);

/* ==================== Queue Query Operations ==================== */

/**
 * Get patient's position in queue
 * @param patient_id Patient ID
 * @return Position (1-based) or -1 if not found
 */
int get_queue_position(int patient_id);

/**
 * Check if patient is in queue
 * @param patient_id Patient ID
 * @return 1 if in queue, 0 otherwise
 */
int is_patient_in_queue(int patient_id);

/**
 * Get queue length
 * @return Number of patients in queue
 */
int get_queue_length(void);

/**
 * Get queue for specific doctor
 * @param doctor_id Doctor ID
 * @param results Array to store results
 * @param max_results Maximum results
 * @return Number of patients waiting for this doctor
 */
int get_doctor_queue(int doctor_id, QueueNode** results, int max_results);

/**
 * Peek at front of queue without removing
 * @return Pointer to front node or NULL if empty
 */
QueueNode* peek_queue(void);

/* ==================== Queue Display Operations ==================== */

/**
 * Display waiting room status
 */
void display_waiting_room(void);

/**
 * Display queue for a specific doctor
 * @param doctor_id Doctor ID
 */
void display_doctor_queue(int doctor_id);

/**
 * Display queue summary statistics
 */
void display_queue_stats(void);

/**
 * Interactive waiting room menu
 */
void waiting_room_menu(void);

/* ==================== Queue Utility ==================== */

/**
 * Get priority name string
 * @param priority Priority level
 * @return Priority name
 */
const char* get_priority_name(int priority);

/**
 * Calculate estimated wait time
 * @param position Position in queue
 * @return Estimated wait time in minutes
 */
int estimate_wait_time(int position);

#endif /* QUEUE_H */
