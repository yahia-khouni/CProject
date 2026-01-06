/**
 * @file schedule.c
 * @brief Doctor schedule management function implementations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "schedule.h"
#include "globals.h"
#include "utils.h"
#include "file_io.h"
#include "doctor.h"
#include "patient.h"

/* ==================== Schedule Initialization ==================== */

void init_daily_schedule(DoctorSchedule* schedule, int doctor_id, const char* date) {
    schedule->doctor_id = doctor_id;
    safe_strcpy(schedule->date, date, MAX_DATE_LEN);
    init_time_slots(schedule->slots);
}

void init_time_slots(TimeSlot* slots) {
    for (int i = 0; i < MAX_TIME_SLOTS; i++) {
        slots[i].slot_index = i;
        get_slot_times(i, slots[i].start_time, slots[i].end_time);
        slots[i].is_booked = 0;
        slots[i].patient_id = 0;
        slots[i].appointment_id = 0;
    }
}

/* ==================== Schedule Operations ==================== */

int book_slot(int doctor_id, const char* date, int slot_index,
              int patient_id, int appointment_id) {
    
    if (slot_index < 0 || slot_index >= MAX_TIME_SLOTS) {
        return ERR_INVALID_INPUT;
    }
    
    DoctorSchedule schedule;
    load_schedule(doctor_id, date, &schedule);
    
    if (schedule.slots[slot_index].is_booked) {
        return ERR_SLOT_UNAVAILABLE;
    }
    
    schedule.slots[slot_index].is_booked = 1;
    schedule.slots[slot_index].patient_id = patient_id;
    schedule.slots[slot_index].appointment_id = appointment_id;
    
    return save_schedule(&schedule);
}

int free_slot(int doctor_id, const char* date, int slot_index) {
    if (slot_index < 0 || slot_index >= MAX_TIME_SLOTS) {
        return ERR_INVALID_INPUT;
    }
    
    DoctorSchedule schedule;
    load_schedule(doctor_id, date, &schedule);
    
    schedule.slots[slot_index].is_booked = 0;
    schedule.slots[slot_index].patient_id = 0;
    schedule.slots[slot_index].appointment_id = 0;
    
    return save_schedule(&schedule);
}

int is_slot_available(int doctor_id, const char* date, int slot_index) {
    if (slot_index < 0 || slot_index >= MAX_TIME_SLOTS) {
        return 0;
    }
    
    DoctorSchedule schedule;
    load_schedule(doctor_id, date, &schedule);
    
    return !schedule.slots[slot_index].is_booked;
}

/* ==================== Schedule Display ==================== */

void display_doctor_schedule(int doctor_id, const char* date) {
    Doctor* doctor = search_doctor_by_id(doctor_id);
    
    printf("\n");
    print_separator();
    printf("Schedule for Dr. %s %s on %s\n",
           doctor ? doctor->first_name : "Unknown",
           doctor ? doctor->last_name : "",
           date);
    if (doctor) {
        printf("Specialty: %s | Room: %s\n", doctor->specialty, doctor->room_number);
    }
    print_separator();
    
    DoctorSchedule schedule;
    load_schedule(doctor_id, date, &schedule);
    
    print_schedule_grid(&schedule);
}

void display_all_schedules(const char* date) {
    print_header("ALL DOCTOR SCHEDULES");
    printf("Date: %s\n", date);
    
    Doctor* current = doctor_list_head;
    while (current != NULL) {
        if (current->is_available) {
            display_doctor_schedule(current->doctor_id, date);
            printf("\n");
        }
        current = current->next;
    }
}

void print_schedule_grid(const DoctorSchedule* schedule) {
    printf("\n%-6s | %-6s | %-8s | %-20s\n", "Slot", "Time", "Status", "Patient");
    print_separator();
    
    for (int i = 0; i < MAX_TIME_SLOTS; i++) {
        const TimeSlot* slot = &schedule->slots[i];
        
        char patient_info[30] = "-";
        if (slot->is_booked && slot->patient_id > 0) {
            Patient* p = search_patient_by_id(slot->patient_id);
            if (p) {
                snprintf(patient_info, sizeof(patient_info), "%s %s", 
                        p->first_name, p->last_name);
            } else {
                snprintf(patient_info, sizeof(patient_info), "Patient #%d", 
                        slot->patient_id);
            }
        }
        
        printf("%-6d | %s | %-8s | %-20s\n",
               slot->slot_index,
               slot->start_time,
               slot->is_booked ? "BOOKED" : "FREE",
               patient_info);
    }
    
    print_separator();
    
    int booked = count_booked_slots(schedule->doctor_id, schedule->date);
    printf("Occupancy: %d/%d slots (%d%%)\n", 
           booked, MAX_TIME_SLOTS, 
           (booked * 100) / MAX_TIME_SLOTS);
}

/* ==================== Schedule Statistics ==================== */

int get_schedule_occupancy(int doctor_id, const char* date) {
    int booked = count_booked_slots(doctor_id, date);
    return (booked * 100) / MAX_TIME_SLOTS;
}

int count_available_slots(int doctor_id, const char* date) {
    DoctorSchedule schedule;
    load_schedule(doctor_id, date, &schedule);
    
    int count = 0;
    for (int i = 0; i < MAX_TIME_SLOTS; i++) {
        if (!schedule.slots[i].is_booked) {
            count++;
        }
    }
    
    return count;
}

int count_booked_slots(int doctor_id, const char* date) {
    DoctorSchedule schedule;
    load_schedule(doctor_id, date, &schedule);
    
    int count = 0;
    for (int i = 0; i < MAX_TIME_SLOTS; i++) {
        if (schedule.slots[i].is_booked) {
            count++;
        }
    }
    
    return count;
}
