/**
 * @file appointment.c
 * @brief Appointment management function implementations
 * 
 * Hospital Management System - Simplified Version
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hospital.h"
#include "patient.h"
#include "doctor.h"
#include "appointment.h"

/* ==================== CREATE/BOOK ==================== */

Appointment* create_appointment(int patient_id, int doctor_id, 
                                 const char* date, int time_slot,
                                 const char* reason) {
    
    // Validate patient exists
    if (!search_patient_by_id(patient_id)) {
        print_error("Patient not found.");
        return NULL;
    }
    
    // Validate doctor exists
    if (!search_doctor_by_id(doctor_id)) {
        print_error("Doctor not found.");
        return NULL;
    }
    
    // Check slot availability
    if (!is_slot_available(doctor_id, date, time_slot)) {
        print_error("Time slot is not available.");
        return NULL;
    }
    
    Appointment* a = (Appointment*)malloc(sizeof(Appointment));
    if (!a) {
        print_error("Memory allocation failed.");
        return NULL;
    }
    
    a->appointment_id = next_appointment_id++;
    a->patient_id = patient_id;
    a->doctor_id = doctor_id;
    strncpy(a->date, date, MAX_DATE_LEN - 1);
    a->time_slot = time_slot;
    strcpy(a->status, STATUS_SCHEDULED);
    strncpy(a->reason, reason, MAX_REASON_LEN - 1);
    
    // Add to list
    a->next = appointment_list_head;
    appointment_list_head = a;
    
    return a;
}

void book_appointment(void) {
    print_header("BOOK APPOINTMENT");
    
    // Get patient
    int patient_id = read_int("Patient ID: ", 1, 99999);
    Patient* p = search_patient_by_id(patient_id);
    if (!p) {
        print_error("Patient not found.");
        return;
    }
    printf("Patient: %s %s\n\n", p->first_name, p->last_name);
    
    // Show doctors
    list_all_doctors();
    int doctor_id = read_int("\nDoctor ID: ", 100, 9999);
    Doctor* d = search_doctor_by_id(doctor_id);
    if (!d) {
        print_error("Doctor not found.");
        return;
    }
    
    // Get date
    char date[MAX_DATE_LEN];
    printf("Date (YYYY-MM-DD): ");
    read_line(date, sizeof(date));
    trim_string(date);
    
    if (!validate_date(date)) {
        print_error("Invalid date format.");
        return;
    }
    
    // Show available slots
    display_available_slots(doctor_id, date);
    
    int slot = read_int("Select time slot (0-15): ", 0, 15);
    
    if (!is_slot_available(doctor_id, date, slot)) {
        print_error("Slot not available.");
        return;
    }
    
    // Get reason
    char reason[MAX_REASON_LEN];
    printf("Reason for visit: ");
    read_line(reason, sizeof(reason));
    trim_string(reason);
    
    // Create appointment
    Appointment* a = create_appointment(patient_id, doctor_id, date, slot, reason);
    
    if (a) {
        printf("\n");
        print_success("Appointment booked successfully!");
        printf("Appointment ID: %d\n", a->appointment_id);
        printf("Date: %s at %s\n", date, get_slot_time(slot));
        printf("Doctor: Dr. %s %s (Room %s)\n", d->first_name, d->last_name, d->room_number);
    }
}

/* ==================== SEARCH ==================== */

Appointment* search_appointment_by_id(int id) {
    Appointment* a = appointment_list_head;
    while (a) {
        if (a->appointment_id == id) return a;
        a = a->next;
    }
    return NULL;
}

int is_slot_available(int doctor_id, const char* date, int slot) {
    Appointment* a = appointment_list_head;
    while (a) {
        if (a->doctor_id == doctor_id &&
            strcmp(a->date, date) == 0 &&
            a->time_slot == slot &&
            strcmp(a->status, STATUS_SCHEDULED) == 0) {
            return 0;  // Not available
        }
        a = a->next;
    }
    return 1;  // Available
}

/* ==================== DISPLAY ==================== */

void display_appointment(const Appointment* a) {
    if (!a) return;
    
    Patient* p = search_patient_by_id(a->patient_id);
    Doctor* d = search_doctor_by_id(a->doctor_id);
    
    print_header("APPOINTMENT DETAILS");
    printf("Appointment ID: %d\n", a->appointment_id);
    printf("Patient:        %s %s (ID: %d)\n", 
           p ? p->first_name : "?", p ? p->last_name : "?", a->patient_id);
    printf("Doctor:         Dr. %s %s (ID: %d)\n",
           d ? d->first_name : "?", d ? d->last_name : "?", a->doctor_id);
    printf("Date:           %s\n", a->date);
    printf("Time:           %s\n", get_slot_time(a->time_slot));
    printf("Status:         %s\n", a->status);
    printf("Reason:         %s\n", a->reason);
}

void list_all_appointments(void) {
    print_header("ALL APPOINTMENTS");
    
    if (!appointment_list_head) {
        printf("No appointments.\n");
        return;
    }
    
    printf("%-6s %-12s %-8s %-15s %-15s %-12s\n", 
           "ID", "Date", "Time", "Patient", "Doctor", "Status");
    print_separator();
    
    Appointment* a = appointment_list_head;
    int count = 0;
    
    while (a) {
        Patient* p = search_patient_by_id(a->patient_id);
        Doctor* d = search_doctor_by_id(a->doctor_id);
        
        printf("%-6d %-12s %-8s %-15s %-15s %-12s\n",
               a->appointment_id, a->date, get_slot_time(a->time_slot),
               p ? p->last_name : "?", d ? d->last_name : "?", a->status);
        
        a = a->next;
        count++;
    }
    
    printf("\nTotal: %d appointment(s)\n", count);
}

void list_doctor_appointments(int doctor_id, const char* date) {
    printf("\nAppointments for %s:\n", date);
    print_separator();
    
    Appointment* a = appointment_list_head;
    int found = 0;
    
    while (a) {
        if (a->doctor_id == doctor_id && strcmp(a->date, date) == 0) {
            Patient* p = search_patient_by_id(a->patient_id);
            printf("%s - %s %s (ID: %d) - %s\n",
                   get_slot_time(a->time_slot),
                   p ? p->first_name : "?", p ? p->last_name : "?",
                   a->appointment_id, a->status);
            found++;
        }
        a = a->next;
    }
    
    if (found == 0) {
        printf("No appointments for this date.\n");
    }
}

void list_patient_appointments(int patient_id) {
    printf("\nAppointment History:\n");
    print_separator();
    
    Appointment* a = appointment_list_head;
    int found = 0;
    
    while (a) {
        if (a->patient_id == patient_id) {
            Doctor* d = search_doctor_by_id(a->doctor_id);
            printf("%s %s - Dr. %s - %s\n",
                   a->date, get_slot_time(a->time_slot),
                   d ? d->last_name : "?", a->status);
            found++;
        }
        a = a->next;
    }
    
    if (found == 0) {
        printf("No appointments found.\n");
    }
}

/* ==================== UPDATE/CANCEL ==================== */

int cancel_appointment(int id) {
    Appointment* a = search_appointment_by_id(id);
    if (!a) return ERR_NOT_FOUND;
    
    strcpy(a->status, STATUS_CANCELLED);
    return SUCCESS;
}

int complete_appointment(int id) {
    Appointment* a = search_appointment_by_id(id);
    if (!a) return ERR_NOT_FOUND;
    
    strcpy(a->status, STATUS_COMPLETED);
    return SUCCESS;
}

/* ==================== UTILITY ==================== */

int get_appointment_count(void) {
    int count = 0;
    Appointment* a = appointment_list_head;
    while (a) {
        count++;
        a = a->next;
    }
    return count;
}

void display_available_slots(int doctor_id, const char* date) {
    printf("\nAvailable Time Slots for %s:\n", date);
    print_separator();
    
    for (int slot = 0; slot < MAX_TIME_SLOTS; slot++) {
        char time_str[MAX_TIME_LEN];
        slot_to_time(slot, time_str);
        
        int available = is_slot_available(doctor_id, date, slot);
        printf("  [%2d] %s %s\n", slot, time_str, available ? "" : "(BOOKED)");
    }
    printf("\n");
}
