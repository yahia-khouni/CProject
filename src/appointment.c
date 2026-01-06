/**
 * @file appointment.c
 * @brief Appointment management function implementations
 * 
 * Hospital/Clinic Appointment & Patient Records System
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "appointment.h"
#include "globals.h"
#include "utils.h"
#include "file_io.h"
#include "patient.h"
#include "doctor.h"

/* ==================== Appointment CRUD Operations ==================== */

Appointment* book_appointment(void) {
    print_header("BOOK NEW APPOINTMENT");
    
    // Get patient
    int patient_id = read_int("Enter Patient ID: ", 1, 99999);
    Patient* patient = search_patient_by_id(patient_id);
    if (patient == NULL) {
        print_error("Patient not found. Please register the patient first.");
        return NULL;
    }
    printf("Patient: %s %s\n\n", patient->first_name, patient->last_name);
    
    // Show available doctors
    printf("Available Doctors:\n");
    print_separator();
    Doctor* available_docs[MAX_DOCTORS];
    int doc_count = get_available_doctors(available_docs, MAX_DOCTORS);
    
    if (doc_count == 0) {
        print_error("No doctors available at this time.");
        return NULL;
    }
    
    for (int i = 0; i < doc_count; i++) {
        display_doctor_short(available_docs[i]);
    }
    printf("\n");
    
    // Get doctor
    int doctor_id = read_int("Enter Doctor ID: ", 1, 9999);
    Doctor* doctor = search_doctor_by_id(doctor_id);
    if (doctor == NULL || !doctor->is_available) {
        print_error("Doctor not found or not available.");
        return NULL;
    }
    printf("Doctor: Dr. %s %s (%s)\n\n", doctor->first_name, doctor->last_name, doctor->specialty);
    
    // Get date
    char date[MAX_DATE_LEN];
    printf("Enter Appointment Date (YYYY-MM-DD): ");
    read_line(date, MAX_DATE_LEN);
    trim_string(date);
    
    if (!validate_date(date)) {
        print_error("Invalid date format.");
        return NULL;
    }
    
    // Check if date is not in the past
    char today[MAX_DATE_LEN];
    get_current_date(today);
    if (compare_dates(date, today) < 0) {
        print_error("Cannot book appointments in the past.");
        return NULL;
    }
    
    // Show available slots
    display_available_slots(doctor_id, date);
    
    // Get time slot
    int time_slot = read_int("Enter Time Slot Number (0-15): ", 0, MAX_TIME_SLOTS - 1);
    
    // Check availability
    if (!check_slot_availability(doctor_id, date, time_slot)) {
        print_error("This time slot is not available.");
        return NULL;
    }
    
    // Check for patient conflict
    if (detect_conflict(patient_id, date, time_slot)) {
        print_error("Patient already has an appointment at this time.");
        return NULL;
    }
    
    // Get reason
    char reason[MAX_REASON_LEN];
    printf("Enter Reason for Visit: ");
    read_line(reason, MAX_REASON_LEN);
    trim_string(reason);
    
    // Create appointment
    Appointment* appointment = create_appointment(patient_id, doctor_id, 
                                                  date, time_slot, reason);
    
    if (appointment != NULL) {
        char start_time[MAX_TIME_LEN], end_time[MAX_TIME_LEN];
        get_slot_times(time_slot, start_time, end_time);
        
        print_success("Appointment booked successfully!");
        printf("\nAppointment ID: %d\n", appointment->appointment_id);
        printf("Date: %s\n", date);
        printf("Time: %s - %s\n", start_time, end_time);
        printf("Doctor: Dr. %s %s (Room %s)\n", 
               doctor->first_name, doctor->last_name, doctor->room_number);
    }
    
    return appointment;
}

Appointment* create_appointment(int patient_id, int doctor_id,
                                const char* date, int time_slot,
                                const char* reason) {
    
    Appointment* appointment = (Appointment*)malloc(sizeof(Appointment));
    if (appointment == NULL) {
        print_error("Memory allocation failed.");
        return NULL;
    }
    
    appointment->appointment_id = next_appointment_id++;
    appointment->patient_id = patient_id;
    appointment->doctor_id = doctor_id;
    safe_strcpy(appointment->date, date, MAX_DATE_LEN);
    appointment->time_slot = time_slot;
    safe_strcpy(appointment->status, STATUS_SCHEDULED, MAX_STATUS_LEN);
    safe_strcpy(appointment->reason, reason, MAX_REASON_LEN);
    get_current_datetime(appointment->created_at);
    appointment->next = NULL;
    
    add_appointment_to_list(appointment);
    
    // Update schedule
    DoctorSchedule schedule;
    load_schedule(doctor_id, date, &schedule);
    schedule.slots[time_slot].is_booked = 1;
    schedule.slots[time_slot].patient_id = patient_id;
    schedule.slots[time_slot].appointment_id = appointment->appointment_id;
    save_schedule(&schedule);
    
    // Save to file
    if (save_appointments() != SUCCESS) {
        print_error("Warning: Failed to save appointment to file.");
    }
    
    system_stats.total_appointments++;
    
    return appointment;
}

int reschedule_appointment(int appointment_id) {
    Appointment* appointment = search_appointment_by_id(appointment_id);
    if (appointment == NULL) {
        print_error("Appointment not found.");
        return ERR_NOT_FOUND;
    }
    
    if (strcmp(appointment->status, STATUS_SCHEDULED) != 0) {
        print_error("Can only reschedule scheduled appointments.");
        return ERR_INVALID_INPUT;
    }
    
    print_header("RESCHEDULE APPOINTMENT");
    display_appointment(appointment);
    
    // Get new date
    char new_date[MAX_DATE_LEN];
    printf("Enter New Date (YYYY-MM-DD): ");
    read_line(new_date, MAX_DATE_LEN);
    trim_string(new_date);
    
    if (!validate_date(new_date)) {
        print_error("Invalid date format.");
        return ERR_INVALID_DATE;
    }
    
    char today[MAX_DATE_LEN];
    get_current_date(today);
    if (compare_dates(new_date, today) < 0) {
        print_error("Cannot reschedule to a past date.");
        return ERR_INVALID_DATE;
    }
    
    // Show available slots
    display_available_slots(appointment->doctor_id, new_date);
    
    int new_slot = read_int("Enter New Time Slot (0-15): ", 0, MAX_TIME_SLOTS - 1);
    
    if (!check_slot_availability(appointment->doctor_id, new_date, new_slot)) {
        print_error("This time slot is not available.");
        return ERR_SLOT_UNAVAILABLE;
    }
    
    // Free old slot
    DoctorSchedule old_schedule;
    load_schedule(appointment->doctor_id, appointment->date, &old_schedule);
    old_schedule.slots[appointment->time_slot].is_booked = 0;
    old_schedule.slots[appointment->time_slot].patient_id = 0;
    old_schedule.slots[appointment->time_slot].appointment_id = 0;
    save_schedule(&old_schedule);
    
    // Book new slot
    DoctorSchedule new_schedule;
    load_schedule(appointment->doctor_id, new_date, &new_schedule);
    new_schedule.slots[new_slot].is_booked = 1;
    new_schedule.slots[new_slot].patient_id = appointment->patient_id;
    new_schedule.slots[new_slot].appointment_id = appointment->appointment_id;
    save_schedule(&new_schedule);
    
    // Update appointment
    safe_strcpy(appointment->date, new_date, MAX_DATE_LEN);
    appointment->time_slot = new_slot;
    
    if (save_appointments() != SUCCESS) {
        print_error("Failed to save changes.");
        return ERR_FILE_WRITE;
    }
    
    print_success("Appointment rescheduled successfully!");
    display_appointment(appointment);
    
    return SUCCESS;
}

int cancel_appointment(int appointment_id) {
    Appointment* appointment = search_appointment_by_id(appointment_id);
    if (appointment == NULL) {
        print_error("Appointment not found.");
        return ERR_NOT_FOUND;
    }
    
    if (strcmp(appointment->status, STATUS_SCHEDULED) != 0) {
        print_error("Can only cancel scheduled appointments.");
        return ERR_INVALID_INPUT;
    }
    
    // Free the slot
    DoctorSchedule schedule;
    load_schedule(appointment->doctor_id, appointment->date, &schedule);
    schedule.slots[appointment->time_slot].is_booked = 0;
    schedule.slots[appointment->time_slot].patient_id = 0;
    schedule.slots[appointment->time_slot].appointment_id = 0;
    save_schedule(&schedule);
    
    // Update status
    safe_strcpy(appointment->status, STATUS_CANCELLED, MAX_STATUS_LEN);
    system_stats.cancelled_appointments++;
    
    if (save_appointments() != SUCCESS) {
        return ERR_FILE_WRITE;
    }
    
    print_success("Appointment cancelled successfully.");
    return SUCCESS;
}

int complete_appointment(int appointment_id) {
    return update_appointment_status(appointment_id, STATUS_COMPLETED);
}

int mark_no_show(int appointment_id) {
    return update_appointment_status(appointment_id, STATUS_NO_SHOW);
}

int update_appointment_status(int appointment_id, const char* status) {
    Appointment* appointment = search_appointment_by_id(appointment_id);
    if (appointment == NULL) {
        return ERR_NOT_FOUND;
    }
    
    // Track stats
    if (strcmp(status, STATUS_COMPLETED) == 0) {
        system_stats.completed_appointments++;
    } else if (strcmp(status, STATUS_NO_SHOW) == 0) {
        system_stats.no_show_appointments++;
    }
    
    safe_strcpy(appointment->status, status, MAX_STATUS_LEN);
    return save_appointments();
}

/* ==================== Appointment Search Operations ==================== */

Appointment* search_appointment_by_id(int appointment_id) {
    Appointment* current = appointment_list_head;
    while (current != NULL) {
        if (current->appointment_id == appointment_id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int get_appointments_by_date(const char* date, Appointment** results, int max_results) {
    int count = 0;
    Appointment* current = appointment_list_head;
    
    while (current != NULL && count < max_results) {
        if (strcmp(current->date, date) == 0) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

int get_appointments_by_patient(int patient_id, Appointment** results, int max_results) {
    int count = 0;
    Appointment* current = appointment_list_head;
    
    while (current != NULL && count < max_results) {
        if (current->patient_id == patient_id) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

int get_appointments_by_doctor(int doctor_id, Appointment** results, int max_results) {
    int count = 0;
    Appointment* current = appointment_list_head;
    
    while (current != NULL && count < max_results) {
        if (current->doctor_id == doctor_id) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

int get_appointments_by_doctor_date(int doctor_id, const char* date,
                                    Appointment** results, int max_results) {
    int count = 0;
    Appointment* current = appointment_list_head;
    
    while (current != NULL && count < max_results) {
        if (current->doctor_id == doctor_id && strcmp(current->date, date) == 0) {
            results[count++] = current;
        }
        current = current->next;
    }
    
    return count;
}

int get_todays_appointments(Appointment** results, int max_results) {
    char today[MAX_DATE_LEN];
    get_current_date(today);
    return get_appointments_by_date(today, results, max_results);
}

/* ==================== Slot Availability Operations ==================== */

int check_slot_availability(int doctor_id, const char* date, int time_slot) {
    if (time_slot < 0 || time_slot >= MAX_TIME_SLOTS) {
        return 0;
    }
    
    DoctorSchedule schedule;
    load_schedule(doctor_id, date, &schedule);
    
    return !schedule.slots[time_slot].is_booked;
}

int get_available_slots(int doctor_id, const char* date,
                       int* available_slots, int max_slots) {
    DoctorSchedule schedule;
    load_schedule(doctor_id, date, &schedule);
    
    int count = 0;
    for (int i = 0; i < MAX_TIME_SLOTS && count < max_slots; i++) {
        if (!schedule.slots[i].is_booked) {
            available_slots[count++] = i;
        }
    }
    
    return count;
}

int find_next_available_slot(int doctor_id, const char* date,
                            char* out_date, int* out_slot) {
    // Check current date first
    int slots[MAX_TIME_SLOTS];
    int count = get_available_slots(doctor_id, date, slots, MAX_TIME_SLOTS);
    
    if (count > 0) {
        safe_strcpy(out_date, date, MAX_DATE_LEN);
        *out_slot = slots[0];
        return SUCCESS;
    }
    
    // Check next 30 days
    // For simplicity, increment date manually
    // In a real system, use proper date arithmetic
    
    return ERR_NOT_FOUND;
}

int detect_conflict(int patient_id, const char* date, int time_slot) {
    Appointment* current = appointment_list_head;
    
    while (current != NULL) {
        if (current->patient_id == patient_id &&
            strcmp(current->date, date) == 0 &&
            current->time_slot == time_slot &&
            strcmp(current->status, STATUS_SCHEDULED) == 0) {
            return 1;  // Conflict found
        }
        current = current->next;
    }
    
    return 0;  // No conflict
}

/* ==================== Appointment Display Operations ==================== */

void display_appointment(const Appointment* appointment) {
    if (appointment == NULL) return;
    
    Patient* patient = search_patient_by_id(appointment->patient_id);
    Doctor* doctor = search_doctor_by_id(appointment->doctor_id);
    
    char start_time[MAX_TIME_LEN], end_time[MAX_TIME_LEN];
    get_slot_times(appointment->time_slot, start_time, end_time);
    
    print_separator();
    printf("Appointment ID:  %d\n", appointment->appointment_id);
    printf("Patient:         %s %s (ID: %d)\n",
           patient ? patient->first_name : "Unknown",
           patient ? patient->last_name : "",
           appointment->patient_id);
    printf("Doctor:          Dr. %s %s (ID: %d)\n",
           doctor ? doctor->first_name : "Unknown",
           doctor ? doctor->last_name : "",
           appointment->doctor_id);
    if (doctor) {
        printf("Room:            %s\n", doctor->room_number);
    }
    printf("Date:            %s\n", appointment->date);
    printf("Time:            %s - %s (Slot %d)\n", 
           start_time, end_time, appointment->time_slot);
    printf("Status:          %s\n", appointment->status);
    printf("Reason:          %s\n", appointment->reason);
    printf("Created:         %s\n", appointment->created_at);
    print_separator();
}

void display_appointment_short(const Appointment* appointment) {
    if (appointment == NULL) return;
    
    char start_time[MAX_TIME_LEN], end_time[MAX_TIME_LEN];
    get_slot_times(appointment->time_slot, start_time, end_time);
    
    Patient* patient = search_patient_by_id(appointment->patient_id);
    
    printf("ID: %-5d | %s %s-%s | Patient: %-10s | %s\n",
           appointment->appointment_id,
           appointment->date,
           start_time, end_time,
           patient ? patient->last_name : "Unknown",
           appointment->status);
}

void display_available_slots(int doctor_id, const char* date) {
    printf("\nAvailable Time Slots for %s:\n", date);
    print_separator();
    
    DoctorSchedule schedule;
    load_schedule(doctor_id, date, &schedule);
    
    int available_count = 0;
    for (int i = 0; i < MAX_TIME_SLOTS; i++) {
        char status = schedule.slots[i].is_booked ? 'X' : 'O';
        printf("Slot %2d: %s - %s [%c]\n",
               i,
               schedule.slots[i].start_time,
               schedule.slots[i].end_time,
               status);
        if (!schedule.slots[i].is_booked) {
            available_count++;
        }
    }
    
    print_separator();
    printf("Legend: [O] = Available, [X] = Booked\n");
    printf("Available slots: %d / %d\n\n", available_count, MAX_TIME_SLOTS);
}

void list_patient_appointments(int patient_id) {
    Appointment* results[100];
    int count = get_appointments_by_patient(patient_id, results, 100);
    
    if (count == 0) {
        printf("No appointments found for this patient.\n");
        return;
    }
    
    Patient* patient = search_patient_by_id(patient_id);
    printf("\nAppointments for %s %s:\n",
           patient ? patient->first_name : "Unknown",
           patient ? patient->last_name : "");
    print_separator();
    
    for (int i = 0; i < count; i++) {
        display_appointment_short(results[i]);
    }
    
    printf("\nTotal: %d appointment(s)\n", count);
}

void list_doctor_appointments(int doctor_id, const char* date) {
    Appointment* results[MAX_TIME_SLOTS];
    int count = get_appointments_by_doctor_date(doctor_id, date, results, MAX_TIME_SLOTS);
    
    Doctor* doctor = search_doctor_by_id(doctor_id);
    printf("\nAppointments for Dr. %s %s on %s:\n",
           doctor ? doctor->first_name : "Unknown",
           doctor ? doctor->last_name : "",
           date);
    print_separator();
    
    if (count == 0) {
        printf("No appointments scheduled.\n");
        return;
    }
    
    // Sort by time slot
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (results[j]->time_slot > results[j + 1]->time_slot) {
                Appointment* temp = results[j];
                results[j] = results[j + 1];
                results[j + 1] = temp;
            }
        }
    }
    
    for (int i = 0; i < count; i++) {
        display_appointment_short(results[i]);
    }
    
    printf("\nTotal: %d appointment(s)\n", count);
}

void appointment_booking_menu(void) {
    book_appointment();
}

void appointment_management_menu(void) {
    int running = 1;
    
    while (running) {
        print_header("APPOINTMENT MANAGEMENT");
        
        printf("1. Book New Appointment\n");
        printf("2. View Appointment Details\n");
        printf("3. Reschedule Appointment\n");
        printf("4. Cancel Appointment\n");
        printf("5. View Patient's Appointments\n");
        printf("6. View Doctor's Schedule\n");
        printf("7. Today's Appointments\n");
        printf("0. Back to Main Menu\n\n");
        
        int choice = read_int("Enter choice: ", 0, 7);
        
        switch (choice) {
            case 1:
                book_appointment();
                press_enter_to_continue();
                break;
                
            case 2: {
                int id = read_int("Enter Appointment ID: ", 1, 99999);
                Appointment* appt = search_appointment_by_id(id);
                if (appt != NULL) {
                    display_appointment(appt);
                } else {
                    print_error("Appointment not found.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 3: {
                int id = read_int("Enter Appointment ID to reschedule: ", 1, 99999);
                reschedule_appointment(id);
                press_enter_to_continue();
                break;
            }
            
            case 4: {
                int id = read_int("Enter Appointment ID to cancel: ", 1, 99999);
                Appointment* appt = search_appointment_by_id(id);
                if (appt != NULL) {
                    display_appointment(appt);
                    char confirm = read_char("Are you sure you want to cancel? (Y/N): ", "YNyn");
                    if (confirm == 'Y' || confirm == 'y') {
                        cancel_appointment(id);
                    }
                } else {
                    print_error("Appointment not found.");
                }
                press_enter_to_continue();
                break;
            }
            
            case 5: {
                int patient_id = read_int("Enter Patient ID: ", 1, 99999);
                list_patient_appointments(patient_id);
                press_enter_to_continue();
                break;
            }
            
            case 6: {
                int doctor_id = read_int("Enter Doctor ID: ", 1, 9999);
                char date[MAX_DATE_LEN];
                printf("Enter Date (YYYY-MM-DD) or press Enter for today: ");
                read_line(date, MAX_DATE_LEN);
                trim_string(date);
                
                if (is_empty_string(date)) {
                    get_current_date(date);
                }
                
                if (!validate_date(date)) {
                    print_error("Invalid date.");
                } else {
                    display_available_slots(doctor_id, date);
                    list_doctor_appointments(doctor_id, date);
                }
                press_enter_to_continue();
                break;
            }
            
            case 7: {
                Appointment* results[100];
                int count = get_todays_appointments(results, 100);
                
                char today[MAX_DATE_LEN];
                get_current_date(today);
                printf("\nToday's Appointments (%s):\n", today);
                print_separator();
                
                if (count == 0) {
                    printf("No appointments scheduled for today.\n");
                } else {
                    for (int i = 0; i < count; i++) {
                        display_appointment_short(results[i]);
                    }
                    printf("\nTotal: %d appointment(s)\n", count);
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

/* ==================== Appointment Utility Operations ==================== */

int appointment_exists(int appointment_id) {
    return search_appointment_by_id(appointment_id) != NULL;
}

int get_appointment_count(void) {
    int count = 0;
    Appointment* current = appointment_list_head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void add_appointment_to_list(Appointment* appointment) {
    if (appointment == NULL) return;
    
    appointment->next = NULL;
    
    if (appointment_list_head == NULL) {
        appointment_list_head = appointment;
    } else {
        Appointment* current = appointment_list_head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = appointment;
    }
}

void get_appointment_stats(int* total, int* scheduled, int* completed,
                          int* cancelled, int* no_show) {
    *total = 0;
    *scheduled = 0;
    *completed = 0;
    *cancelled = 0;
    *no_show = 0;
    
    Appointment* current = appointment_list_head;
    while (current != NULL) {
        (*total)++;
        
        if (strcmp(current->status, STATUS_SCHEDULED) == 0) {
            (*scheduled)++;
        } else if (strcmp(current->status, STATUS_COMPLETED) == 0) {
            (*completed)++;
        } else if (strcmp(current->status, STATUS_CANCELLED) == 0) {
            (*cancelled)++;
        } else if (strcmp(current->status, STATUS_NO_SHOW) == 0) {
            (*no_show)++;
        }
        
        current = current->next;
    }
}
