/**
 * @file utils.h
 * @brief Utility function declarations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#ifndef UTILS_H
#define UTILS_H

#include "structs.h"

/* ==================== Date/Time Functions ==================== */

/**
 * Get current date in YYYY-MM-DD format
 * @param buffer Output buffer for date string
 */
void get_current_date(char* buffer);

/**
 * Get current time in HH:MM format
 * @param buffer Output buffer for time string
 */
void get_current_time(char* buffer);

/**
 * Get current datetime in YYYY-MM-DD HH:MM format
 * @param buffer Output buffer for datetime string
 */
void get_current_datetime(char* buffer);

/**
 * Validate date format (YYYY-MM-DD)
 * @param date Date string to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_date(const char* date);

/**
 * Validate time format (HH:MM)
 * @param time Time string to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_time(const char* time);

/**
 * Compare two dates
 * @param date1 First date (YYYY-MM-DD)
 * @param date2 Second date (YYYY-MM-DD)
 * @return -1 if date1 < date2, 0 if equal, 1 if date1 > date2
 */
int compare_dates(const char* date1, const char* date2);

/**
 * Get time slot string from slot index
 * @param slot_index Index (0-15)
 * @param start_time Output for start time
 * @param end_time Output for end time
 */
void get_slot_times(int slot_index, char* start_time, char* end_time);

/**
 * Get slot index from time string
 * @param time Time string (HH:MM)
 * @return Slot index (0-15) or -1 if invalid
 */
int get_slot_from_time(const char* time);

/* ==================== String Functions ==================== */

/**
 * Trim leading and trailing whitespace
 * @param str String to trim (modified in place)
 */
void trim_string(char* str);

/**
 * Convert string to uppercase
 * @param str String to convert (modified in place)
 */
void to_uppercase(char* str);

/**
 * Convert string to lowercase
 * @param str String to convert (modified in place)
 */
void to_lowercase(char* str);

/**
 * Safe string copy with length limit
 * @param dest Destination buffer
 * @param src Source string
 * @param max_len Maximum length (including null terminator)
 */
void safe_strcpy(char* dest, const char* src, int max_len);

/**
 * Check if string is empty or whitespace only
 * @param str String to check
 * @return 1 if empty/whitespace, 0 otherwise
 */
int is_empty_string(const char* str);

/* ==================== Validation Functions ==================== */

/**
 * Validate phone number format
 * @param phone Phone number string
 * @return 1 if valid, 0 if invalid
 */
int validate_phone(const char* phone);

/**
 * Validate email format
 * @param email Email string
 * @return 1 if valid, 0 if invalid
 */
int validate_email(const char* email);

/**
 * Validate gender character
 * @param gender Gender character
 * @return 1 if valid (M/F/O), 0 if invalid
 */
int validate_gender(char gender);

/**
 * Validate blood type string
 * @param blood_type Blood type string
 * @return 1 if valid, 0 if invalid
 */
int validate_blood_type(const char* blood_type);

/* ==================== Input Functions ==================== */

/**
 * Read a line from stdin safely
 * @param buffer Output buffer
 * @param max_len Maximum length
 */
void read_line(char* buffer, int max_len);

/**
 * Read an integer from stdin
 * @param prompt Prompt to display
 * @param min_val Minimum valid value
 * @param max_val Maximum valid value
 * @return The integer read, or -1 on error
 */
int read_int(const char* prompt, int min_val, int max_val);

/**
 * Read a character choice from stdin
 * @param prompt Prompt to display
 * @param valid_chars String of valid characters
 * @return The character read
 */
char read_char(const char* prompt, const char* valid_chars);

/**
 * Wait for user to press Enter
 */
void press_enter_to_continue(void);

/* ==================== Display Functions ==================== */

/**
 * Clear the console screen
 */
void clear_screen(void);

/**
 * Print a horizontal separator line
 */
void print_separator(void);

/**
 * Print a header with title
 * @param title Header title
 */
void print_header(const char* title);

/**
 * Print an error message
 * @param message Error message
 */
void print_error(const char* message);

/**
 * Print a success message
 * @param message Success message
 */
void print_success(const char* message);

/**
 * Get error message from error code
 * @param code Error code
 * @return Error message string
 */
const char* get_error_message(ErrorCode code);

/* ==================== Memory Functions ==================== */

/**
 * Free all memory used by patient list
 */
void free_patient_list(void);

/**
 * Free all memory used by doctor list
 */
void free_doctor_list(void);

/**
 * Free all memory used by appointment list
 */
void free_appointment_list(void);

/**
 * Free all memory used by visit list
 */
void free_visit_list(void);

/**
 * Free all memory used by waiting queue
 */
void free_waiting_queue(void);

/**
 * Free all allocated memory
 */
void free_all_memory(void);

#endif /* UTILS_H */
