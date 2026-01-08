/**
 * @file patient.h
 * @brief Patient management function declarations
 * 
 * Hospital Management System - Simplified Version
 */

#ifndef PATIENT_H
#define PATIENT_H

#include "structs.h"

/* Create/Register */
Patient* create_patient(const char* national_id, const char* first_name, 
                        const char* last_name, const char* dob, char gender,
                        const char* phone, const char* address,
                        const char* blood_type, const char* emergency);
void register_patient(void);

/* Search */
Patient* search_patient_by_id(int id);
Patient* search_patient_by_national_id(const char* national_id);
void search_patients_by_name(const char* name);

/* Display */
void display_patient(const Patient* patient);
void list_all_patients(void);

/* Update/Delete */
int update_patient(int id);
int delete_patient(int id);

/* Utility */
int get_patient_count(void);

#endif /* PATIENT_H */
