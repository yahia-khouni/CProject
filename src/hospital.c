/**
 * @file hospital.c
 * @brief Core functions - utilities, file I/O, menu system, queue
 * 
 * Hospital Management System - Simplified Version
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "hospital.h"
#include "patient.h"
#include "doctor.h"
#include "appointment.h"

#ifdef _WIN32
#include <windows.h>
#define CLEAR_CMD "cls"
#else
#define CLEAR_CMD "clear"
#endif

/* ==================== GLOBAL VARIABLE DEFINITIONS ==================== */

Patient* patient_list_head = NULL;
Doctor* doctor_list_head = NULL;
Appointment* appointment_list_head = NULL;

QueueNode* queue_front = NULL;
QueueNode* queue_rear = NULL;
int queue_count = 0;

int next_patient_id = PATIENT_ID_START;
int next_doctor_id = DOCTOR_ID_START;
int next_appointment_id = APPOINTMENT_ID_START;

UserRole current_user_role = ROLE_RECEPTIONIST;
int current_doctor_id = 0;

/* ==================== UTILITY FUNCTIONS ==================== */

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

void trim_string(char* str) {
    if (str == NULL) return;
    
    // Trim leading
    char* start = str;
    while (*start && isspace(*start)) start++;
    
    // Trim trailing
    char* end = start + strlen(start) - 1;
    while (end > start && isspace(*end)) end--;
    *(end + 1) = '\0';
    
    // Move trimmed string to start
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

int is_empty_string(const char* str) {
    if (str == NULL) return 1;
    while (*str) {
        if (!isspace(*str)) return 0;
        str++;
    }
    return 1;
}

void read_line(char* buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int read_int(const char* prompt, int min, int max) {
    char buffer[32];
    int value;
    
    while (1) {
        printf("%s", prompt);
        read_line(buffer, sizeof(buffer));
        
        if (sscanf(buffer, "%d", &value) == 1 && value >= min && value <= max) {
            return value;
        }
        printf("Please enter a number between %d and %d.\n", min, max);
    }
}

char read_char(const char* prompt, const char* valid_chars) {
    char buffer[32];
    
    while (1) {
        printf("%s", prompt);
        read_line(buffer, sizeof(buffer));
        
        if (strlen(buffer) == 1 && strchr(valid_chars, buffer[0])) {
            return buffer[0];
        }
        printf("Please enter one of: %s\n", valid_chars);
    }
}

int validate_date(const char* date) {
    if (strlen(date) != 10) return 0;
    if (date[4] != '-' || date[7] != '-') return 0;
    
    int year, month, day;
    if (sscanf(date, "%d-%d-%d", &year, &month, &day) != 3) return 0;
    
    return (year >= 1900 && year <= 2100 && month >= 1 && month <= 12 && day >= 1 && day <= 31);
}

int validate_phone(const char* phone) {
    if (is_empty_string(phone)) return 0;
    for (int i = 0; phone[i]; i++) {
        if (!isdigit(phone[i]) && phone[i] != '-' && phone[i] != ' ' && phone[i] != '+') {
            return 0;
        }
    }
    return 1;
}

void clear_screen(void) {
    system(CLEAR_CMD);
}

void print_header(const char* title) {
    printf("\n");
    print_separator();
    printf("  %s\n", title);
    print_separator();
}

void print_separator(void) {
    printf("========================================\n");
}

void print_success(const char* message) {
    printf("[OK] %s\n", message);
}

void print_error(const char* message) {
    printf("[ERROR] %s\n", message);
}

void press_enter_to_continue(void) {
    printf("\nPress Enter to continue...");
    getchar();
}

/* Time Slot Functions */
void slot_to_time(int slot, char* time_str) {
    int hour = 8 + (slot / 2);
    int minute = (slot % 2) * 30;
    sprintf(time_str, "%02d:%02d", hour, minute);
}

int time_to_slot(const char* time_str) {
    int hour, minute;
    if (sscanf(time_str, "%d:%d", &hour, &minute) != 2) return -1;
    if (hour < 8 || hour > 15) return -1;
    return (hour - 8) * 2 + (minute >= 30 ? 1 : 0);
}

const char* get_slot_time(int slot) {
    static char time_str[MAX_TIME_LEN];
    slot_to_time(slot, time_str);
    return time_str;
}

/* ==================== FILE I/O FUNCTIONS ==================== */

int init_data_files(void) {
    // Create data directory
    #ifdef _WIN32
    system("if not exist \"data\\hospital_data\" mkdir \"data\\hospital_data\"");
    #else
    system("mkdir -p data/hospital_data");
    #endif
    
    // Create empty files if they don't exist
    FILE* f;
    
    f = fopen(PATIENTS_FILE, "a");
    if (f) fclose(f);
    
    f = fopen(DOCTORS_FILE, "a");
    if (f) fclose(f);
    
    f = fopen(APPOINTMENTS_FILE, "a");
    if (f) fclose(f);
    
    return SUCCESS;
}

int load_patients(void) {
    FILE* file = fopen(PATIENTS_FILE, "r");
    if (!file) return 0;
    
    char line[MAX_LINE_LEN];
    int count = 0;
    
    while (fgets(line, sizeof(line), file)) {
        Patient* p = (Patient*)malloc(sizeof(Patient));
        if (!p) continue;
        
        char gender_str[4];
        int fields = sscanf(line, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%s",
            &p->patient_id, p->national_id, p->first_name, p->last_name,
            p->date_of_birth, gender_str, p->phone, p->address,
            p->blood_type, p->emergency_contact, p->registration_date);
        
        if (fields >= 7) {
            p->gender = gender_str[0];
            p->next = patient_list_head;
            patient_list_head = p;
            
            if (p->patient_id >= next_patient_id) {
                next_patient_id = p->patient_id + 1;
            }
            count++;
        } else {
            free(p);
        }
    }
    
    fclose(file);
    return count;
}

int save_patients(void) {
    FILE* file = fopen(PATIENTS_FILE, "w");
    if (!file) return ERR_FILE;
    
    Patient* p = patient_list_head;
    while (p) {
        fprintf(file, "%d|%s|%s|%s|%s|%c|%s|%s|%s|%s|%s\n",
            p->patient_id, p->national_id, p->first_name, p->last_name,
            p->date_of_birth, p->gender, p->phone, p->address,
            p->blood_type, p->emergency_contact, p->registration_date);
        p = p->next;
    }
    
    fclose(file);
    return SUCCESS;
}

int load_doctors(void) {
    FILE* file = fopen(DOCTORS_FILE, "r");
    if (!file) return 0;
    
    char line[MAX_LINE_LEN];
    int count = 0;
    
    while (fgets(line, sizeof(line), file)) {
        Doctor* d = (Doctor*)malloc(sizeof(Doctor));
        if (!d) continue;
        
        int fields = sscanf(line, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%d",
            &d->doctor_id, d->first_name, d->last_name, d->specialty,
            d->phone, d->email, d->room_number, &d->is_available);
        
        if (fields >= 7) {
            if (fields < 8) d->is_available = 1;
            d->next = doctor_list_head;
            doctor_list_head = d;
            
            if (d->doctor_id >= next_doctor_id) {
                next_doctor_id = d->doctor_id + 1;
            }
            count++;
        } else {
            free(d);
        }
    }
    
    fclose(file);
    return count;
}

int save_doctors(void) {
    FILE* file = fopen(DOCTORS_FILE, "w");
    if (!file) return ERR_FILE;
    
    Doctor* d = doctor_list_head;
    while (d) {
        fprintf(file, "%d|%s|%s|%s|%s|%s|%s|%d\n",
            d->doctor_id, d->first_name, d->last_name, d->specialty,
            d->phone, d->email, d->room_number, d->is_available);
        d = d->next;
    }
    
    fclose(file);
    return SUCCESS;
}

int load_appointments(void) {
    FILE* file = fopen(APPOINTMENTS_FILE, "r");
    if (!file) return 0;
    
    char line[MAX_LINE_LEN];
    int count = 0;
    
    while (fgets(line, sizeof(line), file)) {
        Appointment* a = (Appointment*)malloc(sizeof(Appointment));
        if (!a) continue;
        
        int fields = sscanf(line, "%d|%d|%d|%[^|]|%d|%[^|]|%[^\n]",
            &a->appointment_id, &a->patient_id, &a->doctor_id,
            a->date, &a->time_slot, a->status, a->reason);
        
        if (fields >= 6) {
            if (fields < 7) strcpy(a->reason, "");
            a->next = appointment_list_head;
            appointment_list_head = a;
            
            if (a->appointment_id >= next_appointment_id) {
                next_appointment_id = a->appointment_id + 1;
            }
            count++;
        } else {
            free(a);
        }
    }
    
    fclose(file);
    return count;
}

int save_appointments(void) {
    FILE* file = fopen(APPOINTMENTS_FILE, "w");
    if (!file) return ERR_FILE;
    
    Appointment* a = appointment_list_head;
    while (a) {
        fprintf(file, "%d|%d|%d|%s|%d|%s|%s\n",
            a->appointment_id, a->patient_id, a->doctor_id,
            a->date, a->time_slot, a->status, a->reason);
        a = a->next;
    }
    
    fclose(file);
    return SUCCESS;
}

int load_all_data(void) {
    load_patients();
    load_doctors();
    load_appointments();
    return SUCCESS;
}

int save_all_data(void) {
    int result = SUCCESS;
    if (save_patients() != SUCCESS) result = ERR_FILE;
    if (save_doctors() != SUCCESS) result = ERR_FILE;
    if (save_appointments() != SUCCESS) result = ERR_FILE;
    return result;
}

/* ==================== QUEUE FUNCTIONS (Simple FIFO) ==================== */

void init_queue(void) {
    queue_front = NULL;
    queue_rear = NULL;
    queue_count = 0;
}

int enqueue_patient(int patient_id, int doctor_id) {
    QueueNode* node = (QueueNode*)malloc(sizeof(QueueNode));
    if (!node) return ERR_MEMORY;
    
    node->patient_id = patient_id;
    node->doctor_id = doctor_id;
    get_current_time(node->arrival_time);
    node->next = NULL;
    
    if (queue_rear == NULL) {
        queue_front = queue_rear = node;
    } else {
        queue_rear->next = node;
        queue_rear = node;
    }
    
    queue_count++;
    return SUCCESS;
}

int dequeue_patient(int* patient_id, int* doctor_id) {
    if (queue_front == NULL) return ERR_NOT_FOUND;
    
    QueueNode* node = queue_front;
    *patient_id = node->patient_id;
    *doctor_id = node->doctor_id;
    
    queue_front = queue_front->next;
    if (queue_front == NULL) {
        queue_rear = NULL;
    }
    
    free(node);
    queue_count--;
    return SUCCESS;
}

int get_queue_length(void) {
    return queue_count;
}

void display_queue(void) {
    print_header("WAITING QUEUE");
    
    if (queue_front == NULL) {
        printf("No patients waiting.\n");
        return;
    }
    
    printf("%-5s %-20s %-20s %-10s\n", "Pos", "Patient", "Doctor", "Arrived");
    print_separator();
    
    QueueNode* node = queue_front;
    int pos = 1;
    
    while (node) {
        Patient* p = search_patient_by_id(node->patient_id);
        Doctor* d = search_doctor_by_id(node->doctor_id);
        
        printf("%-5d %-20s %-20s %-10s\n",
            pos++,
            p ? p->last_name : "Unknown",
            d ? d->last_name : "Unknown",
            node->arrival_time);
        
        node = node->next;
    }
    
    printf("\nTotal waiting: %d\n", queue_count);
}

void clear_queue(void) {
    while (queue_front) {
        QueueNode* temp = queue_front;
        queue_front = queue_front->next;
        free(temp);
    }
    queue_rear = NULL;
    queue_count = 0;
}

/* ==================== MEMORY MANAGEMENT ==================== */

void free_all_memory(void) {
    // Free patients
    Patient* p = patient_list_head;
    while (p) {
        Patient* next = p->next;
        free(p);
        p = next;
    }
    patient_list_head = NULL;
    
    // Free doctors
    Doctor* d = doctor_list_head;
    while (d) {
        Doctor* next = d->next;
        free(d);
        d = next;
    }
    doctor_list_head = NULL;
    
    // Free appointments
    Appointment* a = appointment_list_head;
    while (a) {
        Appointment* next = a->next;
        free(a);
        a = next;
    }
    appointment_list_head = NULL;
    
    // Free queue
    clear_queue();
}

/* ==================== MENU FUNCTIONS ==================== */

void display_welcome(void) {
    clear_screen();
    printf("\n");
    printf("  ========================================\n");
    printf("  |    HOSPITAL MANAGEMENT SYSTEM       |\n");
    printf("  |    Patient & Appointment System     |\n");
    printf("  ========================================\n");
    printf("\n");
    
    char date[MAX_DATE_LEN], time[MAX_TIME_LEN];
    get_current_date(date);
    get_current_time(time);
    printf("  Date: %s  Time: %s\n\n", date, time);
}

UserRole select_user_role(void) {
    display_welcome();
    
    printf("  Select Your Role:\n");
    printf("  1. Receptionist\n");
    printf("  2. Doctor\n");
    printf("  3. Administrator\n\n");
    
    int choice = read_int("  Enter choice (1-3): ", 1, 3);
    
    UserRole role = (UserRole)choice;
    current_user_role = role;
    
    if (role == ROLE_DOCTOR) {
        printf("\n");
        list_all_doctors();
        current_doctor_id = read_int("Enter your Doctor ID: ", 100, 9999);
        
        Doctor* doc = search_doctor_by_id(current_doctor_id);
        if (!doc) {
            print_error("Doctor not found. Switching to Receptionist.");
            role = ROLE_RECEPTIONIST;
            current_user_role = role;
        } else {
            printf("\nWelcome, Dr. %s %s!\n", doc->first_name, doc->last_name);
            press_enter_to_continue();
        }
    }
    
    return role;
}

const char* get_role_name(UserRole role) {
    switch (role) {
        case ROLE_RECEPTIONIST: return "Receptionist";
        case ROLE_DOCTOR: return "Doctor";
        case ROLE_ADMIN: return "Administrator";
        default: return "Unknown";
    }
}

int confirm_exit(void) {
    char c = read_char("Save and exit? (Y/N): ", "YNyn");
    return (c == 'Y' || c == 'y');
}

void run_main_menu(UserRole role) {
    switch (role) {
        case ROLE_RECEPTIONIST: receptionist_menu(); break;
        case ROLE_DOCTOR: doctor_menu(); break;
        case ROLE_ADMIN: admin_menu(); break;
    }
}

/* Receptionist Menu - 6 options */
void receptionist_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("RECEPTIONIST MENU");
        printf("1. Register New Patient\n");
        printf("2. Search Patient\n");
        printf("3. Book Appointment\n");
        printf("4. Cancel Appointment\n");
        printf("5. View Waiting Queue\n");
        printf("6. Call Next Patient\n");
        printf("0. Logout\n\n");
        
        int choice = read_int("Enter choice: ", 0, 6);
        
        switch (choice) {
            case 1:
                register_patient();
                press_enter_to_continue();
                break;
            case 2: {
                printf("Search by: 1) ID  2) Name\n");
                int opt = read_int("Choice: ", 1, 2);
                if (opt == 1) {
                    int id = read_int("Enter Patient ID: ", 1, 99999);
                    Patient* p = search_patient_by_id(id);
                    if (p) display_patient(p);
                    else print_error("Patient not found.");
                } else {
                    char name[MAX_NAME_LEN];
                    printf("Enter name: ");
                    read_line(name, sizeof(name));
                    search_patients_by_name(name);
                }
                press_enter_to_continue();
                break;
            }
            case 3:
                book_appointment();
                press_enter_to_continue();
                break;
            case 4: {
                int id = read_int("Enter Appointment ID to cancel: ", 1, 99999);
                if (cancel_appointment(id) == SUCCESS) {
                    print_success("Appointment cancelled.");
                } else {
                    print_error("Appointment not found.");
                }
                press_enter_to_continue();
                break;
            }
            case 5:
                display_queue();
                press_enter_to_continue();
                break;
            case 6: {
                int pid, did;
                if (dequeue_patient(&pid, &did) == SUCCESS) {
                    Patient* p = search_patient_by_id(pid);
                    Doctor* d = search_doctor_by_id(did);
                    printf("\n*** CALLING: %s %s ***\n", 
                           p ? p->first_name : "", p ? p->last_name : "");
                    printf("Please proceed to Room %s (Dr. %s)\n",
                           d ? d->room_number : "?", d ? d->last_name : "?");
                } else {
                    print_error("No patients in queue.");
                }
                press_enter_to_continue();
                break;
            }
            case 0:
                if (confirm_exit()) running = 0;
                break;
        }
    }
}

/* Doctor Menu - 4 options */
void doctor_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("DOCTOR MENU");
        Doctor* me = search_doctor_by_id(current_doctor_id);
        if (me) printf("Dr. %s %s | %s\n\n", me->first_name, me->last_name, me->specialty);
        
        printf("1. View Today's Appointments\n");
        printf("2. View Patient Info\n");
        printf("3. Complete Appointment\n");
        printf("4. View My Queue\n");
        printf("0. Logout\n\n");
        
        int choice = read_int("Enter choice: ", 0, 4);
        
        switch (choice) {
            case 1: {
                char today[MAX_DATE_LEN];
                get_current_date(today);
                list_doctor_appointments(current_doctor_id, today);
                press_enter_to_continue();
                break;
            }
            case 2: {
                int id = read_int("Enter Patient ID: ", 1, 99999);
                Patient* p = search_patient_by_id(id);
                if (p) {
                    display_patient(p);
                    list_patient_appointments(id);
                } else {
                    print_error("Patient not found.");
                }
                press_enter_to_continue();
                break;
            }
            case 3: {
                int id = read_int("Enter Appointment ID: ", 1, 99999);
                if (complete_appointment(id) == SUCCESS) {
                    print_success("Appointment marked as completed.");
                } else {
                    print_error("Appointment not found.");
                }
                press_enter_to_continue();
                break;
            }
            case 4:
                display_queue();
                press_enter_to_continue();
                break;
            case 0:
                if (confirm_exit()) running = 0;
                break;
        }
    }
}

/* Admin Menu - 5 options */
void admin_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("ADMINISTRATOR MENU");
        printf("1. Manage Patients\n");
        printf("2. Manage Doctors\n");
        printf("3. View Appointments\n");
        printf("4. System Statistics\n");
        printf("5. Save All Data\n");
        printf("0. Logout\n\n");
        
        int choice = read_int("Enter choice: ", 0, 5);
        
        switch (choice) {
            case 1: {
                printf("\n1) List All  2) Add  3) Delete\n");
                int opt = read_int("Choice: ", 1, 3);
                if (opt == 1) {
                    list_all_patients();
                } else if (opt == 2) {
                    register_patient();
                } else {
                    int id = read_int("Enter Patient ID to delete: ", 1, 99999);
                    if (delete_patient(id) == SUCCESS) {
                        print_success("Patient deleted.");
                    } else {
                        print_error("Patient not found.");
                    }
                }
                press_enter_to_continue();
                break;
            }
            case 2: {
                printf("\n1) List All  2) Add  3) Delete\n");
                int opt = read_int("Choice: ", 1, 3);
                if (opt == 1) {
                    list_all_doctors();
                } else if (opt == 2) {
                    add_doctor();
                } else {
                    int id = read_int("Enter Doctor ID to delete: ", 100, 9999);
                    if (delete_doctor(id) == SUCCESS) {
                        print_success("Doctor deleted.");
                    } else {
                        print_error("Doctor not found.");
                    }
                }
                press_enter_to_continue();
                break;
            }
            case 3:
                list_all_appointments();
                press_enter_to_continue();
                break;
            case 4: {
                print_header("SYSTEM STATISTICS");
                printf("Total Patients: %d\n", get_patient_count());
                printf("Total Doctors: %d\n", get_doctor_count());
                printf("Total Appointments: %d\n", get_appointment_count());
                printf("Patients in Queue: %d\n", get_queue_length());
                press_enter_to_continue();
                break;
            }
            case 5:
                if (save_all_data() == SUCCESS) {
                    print_success("All data saved successfully!");
                } else {
                    print_error("Error saving data.");
                }
                press_enter_to_continue();
                break;
            case 0:
                if (confirm_exit()) running = 0;
                break;
        }
    }
}
