/**
 * @file doctor.c
 * @brief Doctor management function implementations
 * 
 * Hospital Management System - Simplified Version
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hospital.h"
#include "doctor.h"

/* ==================== CREATE ==================== */

Doctor* create_doctor(const char* first_name, const char* last_name,
                      const char* specialty, const char* phone,
                      const char* email, const char* room) {
    
    Doctor* d = (Doctor*)malloc(sizeof(Doctor));
    if (!d) {
        print_error("Memory allocation failed.");
        return NULL;
    }
    
    d->doctor_id = next_doctor_id++;
    strncpy(d->first_name, first_name, MAX_NAME_LEN - 1);
    strncpy(d->last_name, last_name, MAX_NAME_LEN - 1);
    strncpy(d->specialty, specialty, MAX_SPECIALTY_LEN - 1);
    strncpy(d->phone, phone, MAX_PHONE_LEN - 1);
    strncpy(d->email, email, MAX_EMAIL_LEN - 1);
    strncpy(d->room_number, room, MAX_ROOM_LEN - 1);
    d->is_available = 1;
    
    // Add to list
    d->next = doctor_list_head;
    doctor_list_head = d;
    
    return d;
}

void add_doctor(void) {
    print_header("ADD NEW DOCTOR");
    
    char first_name[MAX_NAME_LEN];
    char last_name[MAX_NAME_LEN];
    char specialty[MAX_SPECIALTY_LEN];
    char phone[MAX_PHONE_LEN];
    char email[MAX_EMAIL_LEN];
    char room[MAX_ROOM_LEN];
    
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
    
    printf("Specialty: ");
    read_line(specialty, sizeof(specialty));
    trim_string(specialty);
    
    printf("Phone: ");
    read_line(phone, sizeof(phone));
    trim_string(phone);
    
    printf("Email: ");
    read_line(email, sizeof(email));
    trim_string(email);
    
    printf("Room Number: ");
    read_line(room, sizeof(room));
    trim_string(room);
    
    Doctor* d = create_doctor(first_name, last_name, specialty, phone, email, room);
    
    if (d) {
        printf("\n");
        print_success("Doctor added successfully!");
        printf("Doctor ID: %d\n", d->doctor_id);
    }
}

/* ==================== SEARCH ==================== */

Doctor* search_doctor_by_id(int id) {
    Doctor* d = doctor_list_head;
    while (d) {
        if (d->doctor_id == id) return d;
        d = d->next;
    }
    return NULL;
}

void search_doctors_by_specialty(const char* specialty) {
    print_header("DOCTORS BY SPECIALTY");
    
    Doctor* d = doctor_list_head;
    int found = 0;
    
    while (d) {
        if (strstr(d->specialty, specialty)) {
            printf("ID: %d | Dr. %s %s | %s | Room %s\n",
                   d->doctor_id, d->first_name, d->last_name,
                   d->specialty, d->room_number);
            found++;
        }
        d = d->next;
    }
    
    if (found == 0) {
        printf("No doctors found for '%s'.\n", specialty);
    }
}

/* ==================== DISPLAY ==================== */

void display_doctor(const Doctor* d) {
    if (!d) return;
    
    print_header("DOCTOR DETAILS");
    printf("Doctor ID:  %d\n", d->doctor_id);
    printf("Name:       Dr. %s %s\n", d->first_name, d->last_name);
    printf("Specialty:  %s\n", d->specialty);
    printf("Phone:      %s\n", d->phone);
    printf("Email:      %s\n", d->email);
    printf("Room:       %s\n", d->room_number);
    printf("Available:  %s\n", d->is_available ? "Yes" : "No");
}

void list_all_doctors(void) {
    print_header("ALL DOCTORS");
    
    if (!doctor_list_head) {
        printf("No doctors registered.\n");
        return;
    }
    
    printf("%-5s %-25s %-20s %-8s\n", "ID", "Name", "Specialty", "Room");
    print_separator();
    
    Doctor* d = doctor_list_head;
    int count = 0;
    
    while (d) {
        printf("%-5d Dr. %-19s %-20s %-8s\n",
               d->doctor_id, d->last_name, d->specialty, d->room_number);
        d = d->next;
        count++;
    }
    
    printf("\nTotal: %d doctor(s)\n", count);
}

/* ==================== UPDATE/DELETE ==================== */

int update_doctor(int id) {
    Doctor* d = search_doctor_by_id(id);
    if (!d) return ERR_NOT_FOUND;
    
    print_header("UPDATE DOCTOR");
    display_doctor(d);
    
    printf("\nLeave blank to keep current value:\n\n");
    
    char buffer[MAX_SPECIALTY_LEN];
    
    printf("Phone [%s]: ", d->phone);
    read_line(buffer, sizeof(buffer));
    trim_string(buffer);
    if (!is_empty_string(buffer)) strncpy(d->phone, buffer, MAX_PHONE_LEN - 1);
    
    printf("Email [%s]: ", d->email);
    read_line(buffer, sizeof(buffer));
    trim_string(buffer);
    if (!is_empty_string(buffer)) strncpy(d->email, buffer, MAX_EMAIL_LEN - 1);
    
    printf("Room [%s]: ", d->room_number);
    read_line(buffer, sizeof(buffer));
    trim_string(buffer);
    if (!is_empty_string(buffer)) strncpy(d->room_number, buffer, MAX_ROOM_LEN - 1);
    
    print_success("Doctor updated.");
    return SUCCESS;
}

int delete_doctor(int id) {
    if (!doctor_list_head) return ERR_NOT_FOUND;
    
    // Delete head
    if (doctor_list_head->doctor_id == id) {
        Doctor* temp = doctor_list_head;
        doctor_list_head = doctor_list_head->next;
        free(temp);
        return SUCCESS;
    }
    
    // Find and delete
    Doctor* prev = doctor_list_head;
    while (prev->next && prev->next->doctor_id != id) {
        prev = prev->next;
    }
    
    if (!prev->next) return ERR_NOT_FOUND;
    
    Doctor* temp = prev->next;
    prev->next = temp->next;
    free(temp);
    return SUCCESS;
}

/* ==================== UTILITY ==================== */

int get_doctor_count(void) {
    int count = 0;
    Doctor* d = doctor_list_head;
    while (d) {
        count++;
        d = d->next;
    }
    return count;
}
