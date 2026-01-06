/**
 * @file patient.c
 * @brief Patient management function implementations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "patient.h"
#include "globals.h"
#include "utils.h"
#include "file_io.h"

/* ==================== Patient CRUD Operations ==================== */

Patient* register_patient(void) {
    print_header("REGISTER NEW PATIENT");
    
    char national_id[MAX_NATIONAL_ID_LEN];
    char first_name[MAX_NAME_LEN];
    char last_name[MAX_NAME_LEN];
    char dob[MAX_DATE_LEN];
    char gender_str[10];
    char phone[MAX_PHONE_LEN];
    char address[MAX_ADDRESS_LEN];
    char blood_type[MAX_BLOOD_TYPE_LEN];
    char emergency_contact[MAX_EMERGENCY_LEN];
    
    // National ID
    printf("Enter National ID: ");
    read_line(national_id, MAX_NATIONAL_ID_LEN);
    trim_string(national_id);
    
    if (is_empty_string(national_id)) {
        print_error("National ID cannot be empty.");
        return NULL;
    }
    
    if (national_id_exists(national_id)) {
        print_error("A patient with this National ID already exists.");
        return NULL;
    }
    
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
    
    // Date of Birth
    printf("Enter Date of Birth (YYYY-MM-DD): ");
    read_line(dob, MAX_DATE_LEN);
    trim_string(dob);
    
    if (!validate_date(dob)) {
        print_error("Invalid date format. Use YYYY-MM-DD.");
        return NULL;
    }
    
    // Gender
    printf("Enter Gender (M/F/O): ");
    read_line(gender_str, sizeof(gender_str));
    trim_string(gender_str);
    char gender = toupper((unsigned char)gender_str[0]);
    
    if (!validate_gender(gender)) {
        print_error("Invalid gender. Use M, F, or O.");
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
    
    // Address
    printf("Enter Address: ");
    read_line(address, MAX_ADDRESS_LEN);
    trim_string(address);
    
    // Blood Type
    printf("Enter Blood Type (A+, A-, B+, B-, AB+, AB-, O+, O-): ");
    read_line(blood_type, MAX_BLOOD_TYPE_LEN);
    trim_string(blood_type);
    to_uppercase(blood_type);
    
    if (!validate_blood_type(blood_type)) {
        print_error("Invalid blood type.");
        return NULL;
    }
    
    // Emergency Contact
    printf("Enter Emergency Contact (Name-Phone): ");
    read_line(emergency_contact, MAX_EMERGENCY_LEN);
    trim_string(emergency_contact);
    
    // Create patient
    Patient* patient = create_patient(national_id, first_name, last_name, dob,
                                      gender, phone, address, blood_type, 
                                      emergency_contact);
    
    if (patient != NULL) {
        print_success("Patient registered successfully!");
        printf("Patient ID: %d\n", patient->patient_id);
        display_patient(patient);
    }
    
    return patient;
}

Patient* create_patient(const char* national_id, const char* first_name,
                       const char* last_name, const char* dob, char gender,
                       const char* phone, const char* address,
                       const char* blood_type, const char* emergency_contact) {
    
    Patient* patient = (Patient*)malloc(sizeof(Patient));
    if (patient == NULL) {
        print_error("Memory allocation failed.");
        return NULL;
    }
    
    patient->patient_id = next_patient_id++;
    safe_strcpy(patient->national_id, national_id, MAX_NATIONAL_ID_LEN);
    safe_strcpy(patient->first_name, first_name, MAX_NAME_LEN);
    safe_strcpy(patient->last_name, last_name, MAX_NAME_LEN);
    safe_strcpy(patient->date_of_birth, dob, MAX_DATE_LEN);
    patient->gender = gender;
    safe_strcpy(patient->phone, phone, MAX_PHONE_LEN);
    safe_strcpy(patient->address, address, MAX_ADDRESS_LEN);
    safe_strcpy(patient->blood_type, blood_type, MAX_BLOOD_TYPE_LEN);
    safe_strcpy(patient->emergency_contact, emergency_contact, MAX_EMERGENCY_LEN);
    get_current_date(patient->registration_date);
    patient->next = NULL;
    
    add_patient_to_list(patient);
    
    // Save to file
    if (save_patients() != SUCCESS) {
        print_error("Warning: Failed to save patient to file.");
    }
    
    system_stats.total_patients++;
    
    return patient;
}

int update_patient(int patient_id) {
    Patient* patient = search_patient_by_id(patient_id);
    if (patient == NULL) {
        print_error("Patient not found.");
        return ERR_NOT_FOUND;
    }
    
    print_header("UPDATE PATIENT INFORMATION");
    printf("Updating patient: %s %s (ID: %d)\n\n", 
           patient->first_name, patient->last_name, patient->patient_id);
    
    printf("Leave field empty to keep current value.\n\n");
    
    char buffer[MAX_ADDRESS_LEN];
    
    // Phone
    printf("Current Phone: %s\n", patient->phone);
    printf("New Phone: ");
    read_line(buffer, MAX_PHONE_LEN);
    trim_string(buffer);
    if (!is_empty_string(buffer)) {
        if (validate_phone(buffer)) {
            safe_strcpy(patient->phone, buffer, MAX_PHONE_LEN);
        } else {
            print_error("Invalid phone format. Keeping current value.");
        }
    }
    
    // Address
    printf("Current Address: %s\n", patient->address);
    printf("New Address: ");
    read_line(buffer, MAX_ADDRESS_LEN);
    trim_string(buffer);
    if (!is_empty_string(buffer)) {
        safe_strcpy(patient->address, buffer, MAX_ADDRESS_LEN);
    }
    
    // Emergency Contact
    printf("Current Emergency Contact: %s\n", patient->emergency_contact);
    printf("New Emergency Contact: ");
    read_line(buffer, MAX_EMERGENCY_LEN);
    trim_string(buffer);
    if (!is_empty_string(buffer)) {
        safe_strcpy(patient->emergency_contact, buffer, MAX_EMERGENCY_LEN);
    }
    
    // Save changes
    if (save_patients() != SUCCESS) {
        print_error("Failed to save changes.");
        return ERR_FILE_WRITE;
    }
    
    print_success("Patient information updated successfully!");
    display_patient(patient);
    
    return SUCCESS;
}

int delete_patient(int patient_id) {
    if (patient_list_head == NULL) {
        return ERR_NOT_FOUND;
    }
    
    Patient* current = patient_list_head;
    Patient* prev = NULL;
    
    while (current != NULL && current->patient_id != patient_id) {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) {
        return ERR_NOT_FOUND;
    }
    
    // Remove from list
    if (prev == NULL) {
        patient_list_head = current->next;
    } else {
        prev->next = current->next;
    }
    
    free(current);
    system_stats.total_patients--;
    
    // Save changes
    return save_patients();
}

/* ==================== Patient Search Operations ==================== */

Patient* search_patient_by_id(int patient_id) {
    Patient* current = patient_list_head;
    while (current != NULL) {
        if (current->patient_id == patient_id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

Patient* search_patient_by_national_id(const char* national_id) {
    Patient* current = patient_list_head;
    while (current != NULL) {
        if (strcmp(current->national_id, national_id) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int search_patients_by_name(const char* name, Patient** results, int max_results) {
    int count = 0;
    Patient* current = patient_list_head;
    
    // Convert search term to lowercase for comparison
    char search_lower[MAX_NAME_LEN];
    safe_strcpy(search_lower, name, MAX_NAME_LEN);
    to_lowercase(search_lower);
    
    while (current != NULL && count < max_results) {
        // Check first name
        char first_lower[MAX_NAME_LEN];
        safe_strcpy(first_lower, current->first_name, MAX_NAME_LEN);
        to_lowercase(first_lower);
        
        // Check last name
        char last_lower[MAX_NAME_LEN];
        safe_strcpy(last_lower, current->last_name, MAX_NAME_LEN);
        to_lowercase(last_lower);
        
        if (strstr(first_lower, search_lower) != NULL || 
            strstr(last_lower, search_lower) != NULL) {
            results[count++] = current;
        }
        
        current = current->next;
    }
    
    return count;
}

/* ==================== Patient Display Operations ==================== */

void display_patient(const Patient* patient) {
    if (patient == NULL) return;
    
    print_separator();
    printf("Patient ID:         %d\n", patient->patient_id);
    printf("National ID:        %s\n", patient->national_id);
    printf("Name:               %s %s\n", patient->first_name, patient->last_name);
    printf("Date of Birth:      %s\n", patient->date_of_birth);
    printf("Gender:             %c\n", patient->gender);
    printf("Phone:              %s\n", patient->phone);
    printf("Address:            %s\n", patient->address);
    printf("Blood Type:         %s\n", patient->blood_type);
    printf("Emergency Contact:  %s\n", patient->emergency_contact);
    printf("Registration Date:  %s\n", patient->registration_date);
    print_separator();
}

void display_patient_short(const Patient* patient) {
    if (patient == NULL) return;
    
    printf("ID: %-5d | %-15s %-15s | Phone: %-12s | Blood: %-3s\n",
           patient->patient_id,
           patient->first_name,
           patient->last_name,
           patient->phone,
           patient->blood_type);
}

void list_all_patients(void) {
    print_header("ALL REGISTERED PATIENTS");
    
    if (patient_list_head == NULL) {
        printf("No patients registered.\n");
        return;
    }
    
    printf("%-6s | %-15s %-15s | %-12s | %-5s | %-10s\n",
           "ID", "First Name", "Last Name", "Phone", "Blood", "Reg. Date");
    print_separator();
    
    Patient* current = patient_list_head;
    int count = 0;
    while (current != NULL) {
        printf("%-6d | %-15s %-15s | %-12s | %-5s | %-10s\n",
               current->patient_id,
               current->first_name,
               current->last_name,
               current->phone,
               current->blood_type,
               current->registration_date);
        count++;
        current = current->next;
    }
    
    print_separator();
    printf("Total patients: %d\n", count);
}

void patient_search_menu(void) {
    print_header("SEARCH PATIENT");
    
    printf("Search by:\n");
    printf("1. Patient ID\n");
    printf("2. National ID\n");
    printf("3. Name\n");
    printf("0. Back\n\n");
    
    int choice = read_int("Enter choice: ", 0, 3);
    
    switch (choice) {
        case 1: {
            int id = read_int("Enter Patient ID: ", 1, 99999);
            Patient* patient = search_patient_by_id(id);
            if (patient != NULL) {
                display_patient(patient);
            } else {
                print_error("Patient not found.");
            }
            break;
        }
        case 2: {
            char national_id[MAX_NATIONAL_ID_LEN];
            printf("Enter National ID: ");
            read_line(national_id, MAX_NATIONAL_ID_LEN);
            trim_string(national_id);
            
            Patient* patient = search_patient_by_national_id(national_id);
            if (patient != NULL) {
                display_patient(patient);
            } else {
                print_error("Patient not found.");
            }
            break;
        }
        case 3: {
            char name[MAX_NAME_LEN];
            printf("Enter name to search: ");
            read_line(name, MAX_NAME_LEN);
            trim_string(name);
            
            Patient* results[50];
            int count = search_patients_by_name(name, results, 50);
            
            if (count == 0) {
                print_error("No patients found.");
            } else {
                printf("\nFound %d patient(s):\n", count);
                print_separator();
                for (int i = 0; i < count; i++) {
                    display_patient_short(results[i]);
                }
            }
            break;
        }
        case 0:
        default:
            break;
    }
}

/* ==================== Patient Utility Operations ==================== */

int patient_exists(int patient_id) {
    return search_patient_by_id(patient_id) != NULL;
}

int national_id_exists(const char* national_id) {
    return search_patient_by_national_id(national_id) != NULL;
}

int get_patient_count(void) {
    int count = 0;
    Patient* current = patient_list_head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void add_patient_to_list(Patient* patient) {
    if (patient == NULL) return;
    
    patient->next = NULL;
    
    if (patient_list_head == NULL) {
        patient_list_head = patient;
    } else {
        // Add to end of list
        Patient* current = patient_list_head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = patient;
    }
}
