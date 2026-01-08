/**
 * @file hospital.h
 * @brief Main header - Constants, globals, utilities, menu, queue, file I/O
 * 
 * Hospital Management System - Simplified Version
 */

#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "structs.h"

/* ==================== CONSTANTS ==================== */

/* String Buffer Sizes */
#define MAX_NAME_LEN        50
#define MAX_PHONE_LEN       15
#define MAX_ADDRESS_LEN     100
#define MAX_NATIONAL_ID_LEN 20
#define MAX_BLOOD_TYPE_LEN  4
#define MAX_DATE_LEN        11
#define MAX_TIME_LEN        6
#define MAX_REASON_LEN      100
#define MAX_SPECIALTY_LEN   50
#define MAX_ROOM_LEN        10
#define MAX_EMAIL_LEN       50
#define MAX_LINE_LEN        512

/* System Limits */
#define MAX_TIME_SLOTS      16
#define MAX_DOCTORS         50

/* ID Starting Values */
#define PATIENT_ID_START    1001
#define DOCTOR_ID_START     101
#define APPOINTMENT_ID_START 5001

/* File Paths */
#define DATA_DIR            "data/hospital_data/"
#define PATIENTS_FILE       "data/hospital_data/patients.txt"
#define DOCTORS_FILE        "data/hospital_data/doctors.txt"
#define APPOINTMENTS_FILE   "data/hospital_data/appointments.txt"

/* Appointment Status Strings */
#define STATUS_SCHEDULED    "Scheduled"
#define STATUS_COMPLETED    "Completed"
#define STATUS_CANCELLED    "Cancelled"
#define STATUS_NO_SHOW      "No-Show"

/* Error Codes */
#define SUCCESS         0
#define ERR_NOT_FOUND   -1
#define ERR_FILE        -2
#define ERR_MEMORY      -3
#define ERR_INVALID     -4
#define ERR_DUPLICATE   -5

/* Boolean */
#define TRUE    1
#define FALSE   0

/* ==================== GLOBAL VARIABLES ==================== */

/* Linked List Heads */
extern Patient* patient_list_head;
extern Doctor* doctor_list_head;
extern Appointment* appointment_list_head;

/* Waiting Queue */
extern QueueNode* queue_front;
extern QueueNode* queue_rear;
extern int queue_count;

/* ID Counters */
extern int next_patient_id;
extern int next_doctor_id;
extern int next_appointment_id;

/* Current User */
extern UserRole current_user_role;
extern int current_doctor_id;

/* ==================== UTILITY FUNCTIONS ==================== */

/* Date/Time */
void get_current_date(char* buffer);
void get_current_time(char* buffer);

/* String Utilities */
void trim_string(char* str);
int is_empty_string(const char* str);

/* Input Functions */
void read_line(char* buffer, int size);
int read_int(const char* prompt, int min, int max);
char read_char(const char* prompt, const char* valid_chars);

/* Validation */
int validate_date(const char* date);
int validate_phone(const char* phone);

/* Display Helpers */
void clear_screen(void);
void print_header(const char* title);
void print_separator(void);
void print_success(const char* message);
void print_error(const char* message);
void press_enter_to_continue(void);

/* Memory Management */
void free_all_memory(void);

/* ==================== FILE I/O FUNCTIONS ==================== */

/* Initialize */
int init_data_files(void);

/* Load Operations */
int load_patients(void);
int load_doctors(void);
int load_appointments(void);
int load_all_data(void);

/* Save Operations */
int save_patients(void);
int save_doctors(void);
int save_appointments(void);
int save_all_data(void);

/* ==================== QUEUE FUNCTIONS (Simple FIFO) ==================== */

void init_queue(void);
int enqueue_patient(int patient_id, int doctor_id);
int dequeue_patient(int* patient_id, int* doctor_id);
int get_queue_length(void);
void display_queue(void);
void clear_queue(void);

/* ==================== MENU FUNCTIONS ==================== */

/* Role Selection */
UserRole select_user_role(void);
void display_welcome(void);

/* Main Menus */
void run_main_menu(UserRole role);
void receptionist_menu(void);
void doctor_menu(void);
void admin_menu(void);

/* Helpers */
const char* get_role_name(UserRole role);
int confirm_exit(void);

/* ==================== TIME SLOT FUNCTIONS ==================== */

void slot_to_time(int slot, char* time_str);
int time_to_slot(const char* time_str);
const char* get_slot_time(int slot);

#endif /* HOSPITAL_H */
