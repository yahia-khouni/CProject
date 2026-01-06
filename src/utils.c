/**
 * @file utils.c
 * @brief Utility function implementations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "utils.h"
#include "globals.h"

/* ==================== Date/Time Functions ==================== */

void get_current_date(char* buffer) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    sprintf(buffer, "%04d-%02d-%02d", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday);
}

void get_current_time(char* buffer) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    sprintf(buffer, "%02d:%02d", t->tm_hour, t->tm_min);
}

void get_current_datetime(char* buffer) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    sprintf(buffer, "%04d-%02d-%02d %02d:%02d", 
            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min);
}

int validate_date(const char* date) {
    if (date == NULL || strlen(date) != 10) return 0;
    
    // Check format YYYY-MM-DD
    if (date[4] != '-' || date[7] != '-') return 0;
    
    // Extract components
    int year, month, day;
    if (sscanf(date, "%d-%d-%d", &year, &month, &day) != 3) return 0;
    
    // Validate ranges
    if (year < 1900 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > 31) return 0;
    
    // Check days per month
    int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    // Leap year check
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        days_in_month[1] = 29;
    }
    
    if (day > days_in_month[month - 1]) return 0;
    
    return 1;
}

int validate_time(const char* time) {
    if (time == NULL || strlen(time) != 5) return 0;
    
    if (time[2] != ':') return 0;
    
    int hour, minute;
    if (sscanf(time, "%d:%d", &hour, &minute) != 2) return 0;
    
    if (hour < 0 || hour > 23) return 0;
    if (minute < 0 || minute > 59) return 0;
    
    return 1;
}

int compare_dates(const char* date1, const char* date2) {
    return strcmp(date1, date2);
}

void get_slot_times(int slot_index, char* start_time, char* end_time) {
    if (slot_index < 0 || slot_index >= MAX_TIME_SLOTS) {
        strcpy(start_time, "00:00");
        strcpy(end_time, "00:00");
        return;
    }
    
    int start_hour = CLINIC_OPEN_HOUR + (slot_index * SLOT_DURATION) / 60;
    int start_min = (slot_index * SLOT_DURATION) % 60;
    int end_hour = CLINIC_OPEN_HOUR + ((slot_index + 1) * SLOT_DURATION) / 60;
    int end_min = ((slot_index + 1) * SLOT_DURATION) % 60;
    
    sprintf(start_time, "%02d:%02d", start_hour, start_min);
    sprintf(end_time, "%02d:%02d", end_hour, end_min);
}

int get_slot_from_time(const char* time) {
    int hour, minute;
    if (sscanf(time, "%d:%d", &hour, &minute) != 2) return -1;
    
    int minutes_from_open = (hour - CLINIC_OPEN_HOUR) * 60 + minute;
    if (minutes_from_open < 0) return -1;
    
    int slot = minutes_from_open / SLOT_DURATION;
    if (slot >= MAX_TIME_SLOTS) return -1;
    
    return slot;
}

/* ==================== String Functions ==================== */

void trim_string(char* str) {
    if (str == NULL) return;
    
    // Trim leading whitespace
    char* start = str;
    while (isspace((unsigned char)*start)) start++;
    
    if (*start == '\0') {
        str[0] = '\0';
        return;
    }
    
    // Trim trailing whitespace
    char* end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
    
    // Shift string to beginning if needed
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

void to_uppercase(char* str) {
    if (str == NULL) return;
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

void to_lowercase(char* str) {
    if (str == NULL) return;
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void safe_strcpy(char* dest, const char* src, int max_len) {
    if (dest == NULL || src == NULL || max_len <= 0) return;
    strncpy(dest, src, max_len - 1);
    dest[max_len - 1] = '\0';
}

int is_empty_string(const char* str) {
    if (str == NULL) return 1;
    while (*str) {
        if (!isspace((unsigned char)*str)) return 0;
        str++;
    }
    return 1;
}

/* ==================== Validation Functions ==================== */

int validate_phone(const char* phone) {
    if (phone == NULL || strlen(phone) < 7 || strlen(phone) > 15) return 0;
    
    for (int i = 0; phone[i]; i++) {
        if (!isdigit((unsigned char)phone[i]) && phone[i] != '+' && 
            phone[i] != '-' && phone[i] != ' ' && phone[i] != '(' && phone[i] != ')') {
            return 0;
        }
    }
    return 1;
}

int validate_email(const char* email) {
    if (email == NULL || strlen(email) < 5) return 0;
    
    const char* at = strchr(email, '@');
    if (at == NULL || at == email) return 0;
    
    const char* dot = strchr(at, '.');
    if (dot == NULL || dot == at + 1 || *(dot + 1) == '\0') return 0;
    
    return 1;
}

int validate_gender(char gender) {
    gender = toupper((unsigned char)gender);
    return (gender == GENDER_MALE || gender == GENDER_FEMALE || gender == GENDER_OTHER);
}

int validate_blood_type(const char* blood_type) {
    if (blood_type == NULL) return 0;
    
    const char* valid_types[] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
    int num_types = sizeof(valid_types) / sizeof(valid_types[0]);
    
    char upper[MAX_BLOOD_TYPE_LEN];
    safe_strcpy(upper, blood_type, MAX_BLOOD_TYPE_LEN);
    to_uppercase(upper);
    
    for (int i = 0; i < num_types; i++) {
        if (strcmp(upper, valid_types[i]) == 0) return 1;
    }
    return 0;
}

/* ==================== Input Functions ==================== */

void read_line(char* buffer, int max_len) {
    if (fgets(buffer, max_len, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

int read_int(const char* prompt, int min_val, int max_val) {
    char buffer[32];
    int value;
    
    while (1) {
        printf("%s", prompt);
        read_line(buffer, sizeof(buffer));
        
        if (sscanf(buffer, "%d", &value) == 1) {
            if (value >= min_val && value <= max_val) {
                return value;
            }
            printf("Please enter a value between %d and %d.\n", min_val, max_val);
        } else {
            printf("Invalid input. Please enter a number.\n");
        }
    }
}

char read_char(const char* prompt, const char* valid_chars) {
    char buffer[32];
    
    while (1) {
        printf("%s", prompt);
        read_line(buffer, sizeof(buffer));
        
        if (strlen(buffer) == 1) {
            char c = toupper((unsigned char)buffer[0]);
            if (strchr(valid_chars, c) != NULL || strchr(valid_chars, tolower(c)) != NULL) {
                return c;
            }
        }
        printf("Invalid choice. Please enter one of: %s\n", valid_chars);
    }
}

void press_enter_to_continue(void) {
    printf("\nPress Enter to continue...");
    getchar();
}

/* ==================== Display Functions ==================== */

void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void print_separator(void) {
    printf("================================================================\n");
}

void print_header(const char* title) {
    clear_screen();
    print_separator();
    printf("  %s\n", title);
    print_separator();
    printf("\n");
}

void print_error(const char* message) {
    printf("\n[ERROR] %s\n", message);
}

void print_success(const char* message) {
    printf("\n[SUCCESS] %s\n", message);
}

const char* get_error_message(ErrorCode code) {
    switch (code) {
        case SUCCESS:               return "Operation completed successfully";
        case ERR_FILE_NOT_FOUND:    return "File not found";
        case ERR_FILE_WRITE:        return "Failed to write to file";
        case ERR_MEMORY_ALLOC:      return "Memory allocation failed";
        case ERR_INVALID_INPUT:     return "Invalid input provided";
        case ERR_NOT_FOUND:         return "Record not found";
        case ERR_DUPLICATE:         return "Duplicate record exists";
        case ERR_SLOT_UNAVAILABLE:  return "Time slot is not available";
        case ERR_CONFLICT:          return "Scheduling conflict detected";
        case ERR_INVALID_DATE:      return "Invalid date format";
        case ERR_INVALID_TIME:      return "Invalid time format";
        case ERR_QUEUE_EMPTY:       return "Queue is empty";
        case ERR_DOCTOR_UNAVAILABLE: return "Doctor is not available";
        default:                    return "Unknown error";
    }
}

/* ==================== Memory Functions ==================== */

void free_patient_list(void) {
    Patient* current = patient_list_head;
    while (current != NULL) {
        Patient* next = current->next;
        free(current);
        current = next;
    }
    patient_list_head = NULL;
}

void free_doctor_list(void) {
    Doctor* current = doctor_list_head;
    while (current != NULL) {
        Doctor* next = current->next;
        free(current);
        current = next;
    }
    doctor_list_head = NULL;
}

void free_appointment_list(void) {
    Appointment* current = appointment_list_head;
    while (current != NULL) {
        Appointment* next = current->next;
        free(current);
        current = next;
    }
    appointment_list_head = NULL;
}

void free_visit_list(void) {
    VisitRecord* current = visit_list_head;
    while (current != NULL) {
        VisitRecord* next = current->next;
        free(current);
        current = next;
    }
    visit_list_head = NULL;
}

void free_waiting_queue(void) {
    QueueNode* current = waiting_queue.front;
    while (current != NULL) {
        QueueNode* next = current->next;
        free(current);
        current = next;
    }
    waiting_queue.front = NULL;
    waiting_queue.rear = NULL;
    waiting_queue.count = 0;
}

void free_all_memory(void) {
    free_patient_list();
    free_doctor_list();
    free_appointment_list();
    free_visit_list();
    free_waiting_queue();
}
