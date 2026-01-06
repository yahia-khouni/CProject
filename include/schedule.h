/**
 * @file schedule.h
 * @brief Doctor schedule management function declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef SCHEDULE_H
#define SCHEDULE_H

#include "structs.h"

/* ==================== Schedule Initialization ==================== */

/**
 * Initialize a daily schedule with all slots free
 * @param schedule Schedule structure to initialize
 * @param doctor_id Doctor ID
 * @param date Date for the schedule
 */
void init_daily_schedule(DoctorSchedule* schedule, int doctor_id, const char* date);

/**
 * Initialize time slots with proper times
 * @param slots Array of time slots
 */
void init_time_slots(TimeSlot* slots);

/* ==================== Schedule Operations ==================== */

/**
 * Book a time slot
 * @param doctor_id Doctor ID
 * @param date Date
 * @param slot_index Slot index (0-15)
 * @param patient_id Patient ID
 * @param appointment_id Appointment ID
 * @return SUCCESS or error code
 */
int book_slot(int doctor_id, const char* date, int slot_index,
              int patient_id, int appointment_id);

/**
 * Free a time slot
 * @param doctor_id Doctor ID
 * @param date Date
 * @param slot_index Slot index
 * @return SUCCESS or error code
 */
int free_slot(int doctor_id, const char* date, int slot_index);

/**
 * Check if slot is available
 * @param doctor_id Doctor ID
 * @param date Date
 * @param slot_index Slot index
 * @return 1 if available, 0 if booked
 */
int is_slot_available(int doctor_id, const char* date, int slot_index);

/* ==================== Schedule Display ==================== */

/**
 * Display doctor's daily schedule
 * @param doctor_id Doctor ID
 * @param date Date
 */
void display_doctor_schedule(int doctor_id, const char* date);

/**
 * Display all doctors' schedules for a date
 * @param date Date
 */
void display_all_schedules(const char* date);

/**
 * Print schedule as a visual grid
 * @param schedule Schedule to display
 */
void print_schedule_grid(const DoctorSchedule* schedule);

/* ==================== Schedule Statistics ==================== */

/**
 * Get schedule occupancy for a doctor on a date
 * @param doctor_id Doctor ID
 * @param date Date
 * @return Percentage of slots booked (0-100)
 */
int get_schedule_occupancy(int doctor_id, const char* date);

/**
 * Count available slots
 * @param doctor_id Doctor ID
 * @param date Date
 * @return Number of available slots
 */
int count_available_slots(int doctor_id, const char* date);

/**
 * Count booked slots
 * @param doctor_id Doctor ID
 * @param date Date
 * @return Number of booked slots
 */
int count_booked_slots(int doctor_id, const char* date);

#endif /* SCHEDULE_H */
