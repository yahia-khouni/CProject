/**
 * @file patient.c
 * @brief Patient management function implementations
 * 
 * Hospital Management System - Simplified Version
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hospital.h"
#include "patient.h"

/* ==================== CREATE ==================== */

Patient* create_patient(const char* national_id, const char* first_name, 
                        const char* last_name, const char* dob, char gender,
                        const char* phone, const char* address,
                        const char* blood_type, const char* emergency) {
    
    // Check for duplicate national ID
    if (search_patient_by_national_id(national_id) != NULL) {
        print_error("Patient with this National ID already exists.");
        return NULL;
    }
    
    Patient* p = (Patient*)malloc(sizeof(Patient));
    if (!p) {
        print_error("Memory allocation failed.");
        return NULL;
    }
    
    p->patient_id = next_patient_id++;
    strncpy(p->national_id, national_id, MAX_NATIONAL_ID_LEN - 1);
    strncpy(p->first_name, first_name, MAX_NAME_LEN - 1);
    strncpy(p->last_name, last_name, MAX_NAME_LEN - 1);
    strncpy(p->date_of_birth, dob, MAX_DATE_LEN - 1);
    p->gender = gender;
    strncpy(p->phone, phone, MAX_PHONE_LEN - 1);
    strncpy(p->address, address, MAX_ADDRESS_LEN - 1);
    strncpy(p->blood_type, blood_type, MAX_BLOOD_TYPE_LEN - 1);
    strncpy(p->emergency_contact, emergency, MAX_EMERGENCY_LEN - 1);
    get_current_date(p->registration_date);
    
    // Add to list
    p->next = patient_list_head;
    patient_list_head = p;
    
    return p;
}

void register_patient(void) {
    print_header("REGISTER NEW PATIENT");
    
    char national_id[MAX_NATIONAL_ID_LEN];
    char first_name[MAX_NAME_LEN];
    char last_name[MAX_NAME_LEN];
    char dob[MAX_DATE_LEN];
    char gender_str[4];
    char phone[MAX_PHONE_LEN];
    char address[MAX_ADDRESS_LEN];
    char blood_type[MAX_BLOOD_TYPE_LEN];
    char emergency[MAX_EMERGENCY_LEN];
    
    printf("National ID: ");
    read_line(national_id, sizeof(national_id));
    trim_string(national_id);
    
    if (is_empty_string(national_id)) {
        print_error("National ID is required.");
        return;
    }
    
    printf("First Name: ");
    read_line(first_name, sizeof(first_name));
    trim_string(first_name);
    
    printf("Last Name: ");
    read_line(last_name, sizeof(last_name));
    trim_string(last_name);
    
    if (is_empty_string(first_name) || is_empty_string(last_name)) {
        print_error("Name is required.");
        return;
    }
    
    printf("Date of Birth (YYYY-MM-DD): ");
    read_line(dob, sizeof(dob));
    trim_string(dob);
    
    printf("Gender (M/F): ");
    read_line(gender_str, sizeof(gender_str));
    char gender = (gender_str[0] == 'f' || gender_str[0] == 'F') ? 'F' : 'M';
    
    printf("Phone: ");
    read_line(phone, sizeof(phone));
    trim_string(phone);
    
    printf("Address: ");
    read_line(address, sizeof(address));
    trim_string(address);
    
    printf("Blood Type (A+, B-, O+, etc.): ");
    read_line(blood_type, sizeof(blood_type));
    trim_string(blood_type);
    
    printf("Emergency Contact (Name-Phone): ");
    read_line(emergency, sizeof(emergency));
    trim_string(emergency);
    
    Patient* p = create_patient(national_id, first_name, last_name, dob, gender,
                                phone, address, blood_type, emergency);
    
    if (p) {
        printf("\n");
        print_success("Patient registered successfully!");
        printf("Patient ID: %d\n", p->patient_id);
    }
}

/* ==================== SEARCH ==================== */

Patient* search_patient_by_id(int id) {
    Patient* p = patient_list_head;
    while (p) {
        if (p->patient_id == id) return p;
        p = p->next;
    }
    return NULL;
}

Patient* search_patient_by_national_id(const char* national_id) {
    Patient* p = patient_list_head;
    while (p) {
        if (strcmp(p->national_id, national_id) == 0) return p;
        p = p->next;
    }
    return NULL;
}

void search_patients_by_name(const char* name) {
    print_header("SEARCH RESULTS");
    
    Patient* p = patient_list_head;
    int found = 0;
    
    while (p) {
        if (strstr(p->first_name, name) || strstr(p->last_name, name)) {
            printf("ID: %d | %s %s | Phone: %s\n",
                   p->patient_id, p->first_name, p->last_name, p->phone);
            found++;
        }
        p = p->next;
    }
    
    if (found == 0) {
        printf("No patients found matching '%s'.\n", name);
    } else {
        printf("\nFound %d patient(s).\n", found);
    }
}

/* ==================== DISPLAY ==================== */

void display_patient(const Patient* p) {
    if (!p) return;
    
    print_header("PATIENT DETAILS");
    printf("Patient ID:    %d\n", p->patient_id);
    printf("National ID:   %s\n", p->national_id);
    printf("Name:          %s %s\n", p->first_name, p->last_name);
    printf("Date of Birth: %s\n", p->date_of_birth);
    printf("Gender:        %c\n", p->gender);
    printf("Phone:         %s\n", p->phone);
    printf("Address:       %s\n", p->address);
    printf("Blood Type:    %s\n", p->blood_type);
    printf("Emergency:     %s\n", p->emergency_contact);
    printf("Registered:    %s\n", p->registration_date);
}

void list_all_patients(void) {
    print_header("ALL PATIENTS");
    
    if (!patient_list_head) {
        printf("No patients registered.\n");
        return;
    }
    
    printf("%-6s %-15s %-20s %-15s\n", "ID", "National ID", "Name", "Phone");
    print_separator();
    
    Patient* p = patient_list_head;
    int count = 0;
    
    while (p) {
        printf("%-6d %-15s %-10s %-9s %-15s\n",
               p->patient_id, p->national_id, 
               p->first_name, p->last_name, p->phone);
        p = p->next;
        count++;
    }
    
    printf("\nTotal: %d patient(s)\n", count);
}

/* ==================== UPDATE/DELETE ==================== */

int update_patient(int id) {
    Patient* p = search_patient_by_id(id);
    if (!p) return ERR_NOT_FOUND;
    
    print_header("UPDATE PATIENT");
    display_patient(p);
    
    printf("\nLeave blank to keep current value:\n\n");
    
    char buffer[MAX_ADDRESS_LEN];
    
    printf("Phone [%s]: ", p->phone);
    read_line(buffer, sizeof(buffer));
    trim_string(buffer);
    if (!is_empty_string(buffer)) strncpy(p->phone, buffer, MAX_PHONE_LEN - 1);
    
    printf("Address [%s]: ", p->address);
    read_line(buffer, sizeof(buffer));
    trim_string(buffer);
    if (!is_empty_string(buffer)) strncpy(p->address, buffer, MAX_ADDRESS_LEN - 1);
    
    printf("Emergency Contact [%s]: ", p->emergency_contact);
    read_line(buffer, sizeof(buffer));
    trim_string(buffer);
    if (!is_empty_string(buffer)) strncpy(p->emergency_contact, buffer, MAX_EMERGENCY_LEN - 1);
    
    print_success("Patient updated.");
    return SUCCESS;
}

int delete_patient(int id) {
    if (!patient_list_head) return ERR_NOT_FOUND;
    
    // Delete head
    if (patient_list_head->patient_id == id) {
        Patient* temp = patient_list_head;
        patient_list_head = patient_list_head->next;
        free(temp);
        return SUCCESS;
    }
    
    // Find and delete
    Patient* prev = patient_list_head;
    while (prev->next && prev->next->patient_id != id) {
        prev = prev->next;
    }
    
    if (!prev->next) return ERR_NOT_FOUND;
    
    Patient* temp = prev->next;
    prev->next = temp->next;
    free(temp);
    return SUCCESS;
}

/* ==================== UTILITY ==================== */

int get_patient_count(void) {
    int count = 0;
    Patient* p = patient_list_head;
    while (p) {
        count++;
        p = p->next;
    }
    return count;
}
