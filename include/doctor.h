/**
 * @file doctor.h
 * @brief Doctor management function declarations
 * 
 * Hospital Management System - Simplified Version
 */

#ifndef DOCTOR_H
#define DOCTOR_H

#include "structs.h"

/* Create */
Doctor* create_doctor(const char* first_name, const char* last_name,
                      const char* specialty, const char* phone,
                      const char* email, const char* room);
void add_doctor(void);

/* Search */
Doctor* search_doctor_by_id(int id);
void search_doctors_by_specialty(const char* specialty);

/* Display */
void display_doctor(const Doctor* doctor);
void list_all_doctors(void);

/* Update/Delete */
int update_doctor(int id);
int delete_doctor(int id);

/* Utility */
int get_doctor_count(void);

#endif /* DOCTOR_H */
