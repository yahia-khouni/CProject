/**
 * @file appointment.h
 * @brief Appointment management function declarations
 * 
 * Hospital Management System - Simplified Version
 */

#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include "structs.h"

/* Create/Book */
Appointment* create_appointment(int patient_id, int doctor_id, 
                                 const char* date, int time_slot,
                                 const char* reason);
void book_appointment(void);

/* Search */
Appointment* search_appointment_by_id(int id);
int is_slot_available(int doctor_id, const char* date, int slot);

/* Display */
void display_appointment(const Appointment* appt);
void list_all_appointments(void);
void list_doctor_appointments(int doctor_id, const char* date);
void list_patient_appointments(int patient_id);

/* Update/Cancel */
int cancel_appointment(int id);
int complete_appointment(int id);

/* Utility */
int get_appointment_count(void);
void display_available_slots(int doctor_id, const char* date);

#endif /* APPOINTMENT_H */
