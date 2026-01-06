/**
 * @file doctor.c
 * @brief Doctor management function implementations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "doctor.h"
#include "globals.h"
#include "utils.h"
#include "file_io.h"

/* ==================== Doctor CRUD Operations ==================== */

Doctor* add_doctor(void) {
    print_header("ADD NEW DOCTOR");
    
    char first_name[MAX_NAME_LEN];
    char last_name[MAX_NAME_LEN];
    char specialty[MAX_SPECIALTY_LEN];
    char phone[MAX_PHONE_LEN];
    char email[MAX_EMAIL_LEN];
    char room_number[MAX_ROOM_LEN];
    
    // First Name
    printf("Enter First Name: ");
    read_line(first_name, MAX_NAME_LEN);
    trim_string(first_name);
    
    if (is_empty_string(first_name)) {
        print_error("First name cannot be empty.");
        return NULL;
    }
    
    // Last Name
    printf("Enter Last Name: ");
    read_line(last_name, MAX_NAME_LEN);
    trim_string(last_name);
    
    if (is_empty_string(last_name)) {
        print_error("Last name cannot be empty.");
        return NULL;
    }
    
    // Specialty
    printf("Enter Specialty (e.g., Cardiology, Pediatrics, General): ");
    read_line(specialty, MAX_SPECIALTY_LEN);
    trim_string(specialty);
    
    if (is_empty_string(specialty)) {
        print_error("Specialty cannot be empty.");
        return NULL;
    }
    
    // Phone
    printf("Enter Phone Number: ");
    read_line(phone, MAX_PHONE_LEN);
    trim_string(phone);
    
    if (!validate_phone(phone)) {
        print_error("Invalid phone number format.");
        return NULL;
    }
    
    // Email
    printf("Enter Email: ");
    read_line(email, MAX_EMAIL_LEN);
    trim_string(email);
    
    if (!validate_email(email)) {
        print_error("Invalid email format.");
        return NULL;
    }
    
    // Room Number
    printf("Enter Room Number (e.g., R101): ");
    read_line(room_number, MAX_ROOM_LEN);
    trim_string(room_number);
    
    if (is_empty_string(room_number)) {
        print_error("Room number cannot be empty.");
        return NULL;
    }
    
    // Create doctor
    Doctor* doctor = create_doctor(first_name, last_name, specialty,
                                   phone, email, room_number);
    
    if (doctor != NULL) {
        print_success("Doctor added successfully!");
        printf("Doctor ID: %d\n", doctor->doctor_id);
        display_doctor(doctor);
    }
    
    return doctor;
}

Doctor* create_doctor(const char* first_name, const char* last_name,
                     const char* specialty, const char* phone,
                     const char* email, const char* room_number) {
    
    Doctor* doctor = (Doctor*)malloc(sizeof(Doctor));
    if (doctor == NULL) {
        print_error("Memory allocation failed.");
        return NULL;
    }
    
    doctor->doctor_id = next_doctor_id++;
    safe_strcpy(doctor->first_name, first_name, MAX_NAME_LEN);
    safe_strcpy(doctor->last_name, last_name, MAX_NAME_LEN);
    safe_strcpy(doctor->specialty, specialty, MAX_SPECIALTY_LEN);
    safe_strcpy(doctor->phone, phone, MAX_PHONE_LEN);
    safe_strcpy(doctor->email, email, MAX_EMAIL_LEN);
    safe_strcpy(doctor->room_number, room_number, MAX_ROOM_LEN);
    doctor->is_available = 1;  // Available by default
    doctor->next = NULL;
    
    add_doctor_to_list(doctor);
    
    // Save to file
    if (save_doctors() != SUCCESS) {
        print_error("Warning: Failed to save doctor to file.");
    }
    
    system_stats.total_doctors++;
    
    return doctor;
}

int update_doctor(int doctor_id) {
    Doctor* doctor = search_doctor_by_id(doctor_id);
    if (doctor == NULL) {
        print_error("Doctor not found.");
        return ERR_NOT_FOUND;
    }
    
    print_header("UPDATE DOCTOR INFORMATION");
    printf("Updating doctor: Dr. %s %s (ID: %d)\n\n",
           doctor->first_name, doctor->last_name, doctor->doctor_id);
    
    printf("Leave field empty to keep current value.\n\n");
    
    char buffer[MAX_ADDRESS_LEN];
    
    // Phone
    printf("Current Phone: %s\n", doctor->phone);
    printf("New Phone: ");
    read_line(buffer, MAX_PHONE_LEN);
    trim_string(buffer);
    if (!is_empty_string(buffer)) {
        if (validate_phone(buffer)) {
            safe_strcpy(doctor->phone, buffer, MAX_PHONE_LEN);
        } else {
            print_error("Invalid phone format. Keeping current value.");
        }
    }
    
    // Email
    printf("Current Email: %s\n", doctor->email);
    printf("New Email: ");
    read_line(buffer, MAX_EMAIL_LEN);
    trim_string(buffer);
    if (!is_empty_string(buffer)) {
        if (validate_email(buffer)) {
            safe_strcpy(doctor->email, buffer, MAX_EMAIL_LEN);
        } else {
            print_error("Invalid email format. Keeping current value.");
        }
    }
    
    // Room Number
    printf("Current Room: %s\n", doctor->room_number);
    printf("New Room: ");
    read_line(buffer, MAX_ROOM_LEN);
    trim_string(buffer);
    if (!is_empty_string(buffer)) {
        safe_strcpy(doctor->room_number, buffer, MAX_ROOM_LEN);
    }
    
    // Specialty
    printf("Current Specialty: %s\n", doctor->specialty);
    printf("New Specialty: ");
    read_line(buffer, MAX_SPECIALTY_LEN);
    trim_string(buffer);
    if (!is_empty_string(buffer)) {
        safe_strcpy(doctor->specialty, buffer, MAX_SPECIALTY_LEN);
    }
    
    // Save changes
    if (save_doctors() != SUCCESS) {
        print_error("Failed to save changes.");
        return ERR_FILE_WRITE;
    }
    
    print_success("Doctor information updated successfully!");
    display_doctor(doctor);
    
    return SUCCESS;
}

int delete_doctor(int doctor_id) {
    if (doctor_list_head == NULL) {
        return ERR_NOT_FOUND;
    }
    
    Doctor* current = doctor_list_head;
    Doctor* prev = NULL;
    
    while (current != NULL && current->doctor_id != doctor_id) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        return ERR_NOT_FOUND;
    }
    
    // Remove from list
    if (prev == NULL) {
        doctor_list_head = current->next;
    } else {
        prev->next = current->next;
    }
    
    free(current);
    system_stats.total_doctors--;
    
    return save_doctors();
}

/* ==================== Doctor Search Operations ==================== */

Doctor* search_doctor_by_id(int doctor_id) {
    Doctor* current = doctor_list_head;
    while (current != NULL) {
        if (current->doctor_id == doctor_id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int search_doctors_by_specialty(const char* specialty, Doctor** results, int max_results) {
    int count = 0;
    Doctor* current = doctor_list_head;
    
    char search_lower[MAX_SPECIALTY_LEN];
    safe_strcpy(search_lower, specialty, MAX_SPECIALTY_LEN);
    to_lowercase(search_lower);
    
    while (current != NULL && count < max_results) {
        char spec_lower[MAX_SPECIALTY_LEN];
        safe_strcpy(spec_lower, current->specialty, MAX_SPECIALTY_LEN);
        to_lowercase(spec_lower);
        
        if (strstr(spec_lower, search_lower) != NULL) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

int search_doctors_by_name(const char* name, Doctor** results, int max_results) {
    int count = 0;
    Doctor* current = doctor_list_head;
    
    char search_lower[MAX_NAME_LEN];
    safe_strcpy(search_lower, name, MAX_NAME_LEN);
    to_lowercase(search_lower);
    
    while (current != NULL && count < max_results) {
        char first_lower[MAX_NAME_LEN], last_lower[MAX_NAME_LEN];
        safe_strcpy(first_lower, current->first_name, MAX_NAME_LEN);
        safe_strcpy(last_lower, current->last_name, MAX_NAME_LEN);
        to_lowercase(first_lower);
        to_lowercase(last_lower);
        
        if (strstr(first_lower, search_lower) != NULL ||
            strstr(last_lower, search_lower) != NULL) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

/* ==================== Doctor Availability Operations ==================== */

int set_doctor_availability(int doctor_id, int available) {
    Doctor* doctor = search_doctor_by_id(doctor_id);
    if (doctor == NULL) {
        return ERR_NOT_FOUND;
    }
    
    doctor->is_available = available ? 1 : 0;
    return save_doctors();
}

int get_available_doctors(Doctor** results, int max_results) {
    int count = 0;
    Doctor* current = doctor_list_head;
    
    while (current != NULL && count < max_results) {
        if (current->is_available) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

int is_doctor_available(int doctor_id) {
    Doctor* doctor = search_doctor_by_id(doctor_id);
    return (doctor != NULL && doctor->is_available);
}

/* ==================== Doctor Display Operations ==================== */

void display_doctor(const Doctor* doctor) {
    if (doctor == NULL) return;
    
    print_separator();
    printf("Doctor ID:    %d\n", doctor->doctor_id);
    printf("Name:         Dr. %s %s\n", doctor->first_name, doctor->last_name);
    printf("Specialty:    %s\n", doctor->specialty);
    printf("Phone:        %s\n", doctor->phone);
    printf("Email:        %s\n", doctor->email);
    printf("Room:         %s\n", doctor->room_number);
    printf("Status:       %s\n", doctor->is_available ? "Available" : "On Leave");
    print_separator();
}

void display_doctor_short(const Doctor* doctor) {
    if (doctor == NULL) return;
    
    printf("ID: %-4d | Dr. %-10s %-10s | %-15s | Room: %-5s | %s\n",
           doctor->doctor_id,
           doctor->first_name,
           doctor->last_name,
           doctor->specialty,
           doctor->room_number,
           doctor->is_available ? "Available" : "On Leave");
}

void list_all_doctors(void) {
    print_header("ALL DOCTORS");
    
    if (doctor_list_head == NULL) {
        printf("No doctors registered.\n");
        return;
    }
    
    printf("%-5s | %-25s | %-15s | %-8s | %s\n",
           "ID", "Name", "Specialty", "Room", "Status");
    print_separator();
    
    Doctor* current = doctor_list_head;
    int count = 0;
    while (current != NULL) {
        char name[60];
        sprintf(name, "Dr. %s %s", current->first_name, current->last_name);
        printf("%-5d | %-25s | %-15s | %-8s | %s\n",
               current->doctor_id,
               name,
               current->specialty,
               current->room_number,
               current->is_available ? "Available" : "On Leave");
        count++;
        current = current->next;
    }
    
    print_separator();
    printf("Total doctors: %d\n", count);
}

void list_doctors_by_specialty(const char* specialty) {
    Doctor* results[MAX_DOCTORS];
    int count = search_doctors_by_specialty(specialty, results, MAX_DOCTORS);
    
    if (count == 0) {
        printf("No doctors found with specialty: %s\n", specialty);
        return;
    }
    
    printf("\nDoctors specializing in %s:\n", specialty);
    print_separator();
    
    for (int i = 0; i < count; i++) {
        display_doctor_short(results[i]);
    }
}

void doctor_management_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("DOCTOR MANAGEMENT");
        
        printf("1. Add New Doctor\n");
        printf("2. Update Doctor Information\n");
        printf("3. Set Doctor Availability\n");
        printf("4. View All Doctors\n");
        printf("5. Search Doctor by ID\n");
        printf("6. Search by Specialty\n");
        printf("7. Delete Doctor\n");
        printf("0. Back to Main Menu\n\n");
        
        int choice = read_int("Enter choice: ", 0, 7);
        
        switch (choice) {
            case 1:
                add_doctor();
                press_enter_to_continue();
                break;
                
            case 2: {
                int id = read_int("Enter Doctor ID to update: ", 1, 9999);
                update_doctor(id);
                press_enter_to_continue();
                break;
            }
            
            case 3: {
                int id = read_int("Enter Doctor ID: ", 1, 9999);
                Doctor* doc = search_doctor_by_id(id);
                if (doc != NULL) {
                    printf("Current status: %s\n", doc->is_available ? "Available" : "On Leave");
                    char c = read_char("Set to (A)vailable or (U)navailable? ", "AUau");
                    int avail = (c == 'A' || c == 'a') ? 1 : 0;
                    if (set_doctor_availability(id, avail) == SUCCESS) {
                        print_success("Doctor availability updated.");
                    }
                } else {
                    print_error("Doctor not found.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 4:
                list_all_doctors();
                press_enter_to_continue();
                break;
                
            case 5: {
                int id = read_int("Enter Doctor ID: ", 1, 9999);
                Doctor* doc = search_doctor_by_id(id);
                if (doc != NULL) {
                    display_doctor(doc);
                } else {
                    print_error("Doctor not found.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 6: {
                char specialty[MAX_SPECIALTY_LEN];
                printf("Enter specialty to search: ");
                read_line(specialty, MAX_SPECIALTY_LEN);
                trim_string(specialty);
                list_doctors_by_specialty(specialty);
                press_enter_to_continue();
                break;
            }
            
            case 7: {
                int id = read_int("Enter Doctor ID to delete: ", 1, 9999);
                char confirm = read_char("Are you sure? (Y/N): ", "YNyn");
                if (confirm == 'Y' || confirm == 'y') {
                    if (delete_doctor(id) == SUCCESS) {
                        print_success("Doctor deleted successfully.");
                    } else {
                        print_error("Failed to delete doctor.");
                    }
                }
                press_enter_to_continue();
                break;
            }
            
            case 0:
                running = 0;
                break;
        }
    }
}

/* ==================== Doctor Utility Operations ==================== */

int doctor_exists(int doctor_id) {
    return search_doctor_by_id(doctor_id) != NULL;
}

int get_doctor_count(void) {
    int count = 0;
    Doctor* current = doctor_list_head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void add_doctor_to_list(Doctor* doctor) {
    if (doctor == NULL) return;
    
    doctor->next = NULL;
    
    if (doctor_list_head == NULL) {
        doctor_list_head = doctor;
    } else {
        Doctor* current = doctor_list_head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = doctor;
    }
}

int get_specialties_list(char specialties[][MAX_SPECIALTY_LEN], int max_specialties) {
    int count = 0;
    Doctor* current = doctor_list_head;
    
    while (current != NULL && count < max_specialties) {
        // Check if specialty already in list
        int found = 0;
        for (int i = 0; i < count; i++) {
            if (strcmp(specialties[i], current->specialty) == 0) {
                found = 1;
                break;
            }
        }
        
        if (!found) {
            safe_strcpy(specialties[count], current->specialty, MAX_SPECIALTY_LEN);
            count++;
        }
        
        current = current->next;
    }
    
    return count;
}
